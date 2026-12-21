# hul-trigger

Control programs for the trigger firmware of a HUL board.

They write the trigger settings (delays, widths, coincidences, prescale factors) and the selection of the NIM outputs from text files, and read the firmware version.
The firmware itself is not kept here.

The programs and the signal names (BH1, BAC, TOF, ...) come from the trigger software of earlier J-PARC hadron experiments.
The J-PARC E88 experiment uses them unchanged.


## Words used on this page

- **HUL** (Hadron Universal Logic module): an FPGA board used for trigger logic.

- **FPGA**: the programmable chip on the board. Its program is called the firmware.

- **RBCP**: the protocol with which the programs read and write the registers of the board over the network (UDP).

- **Register**: a setting or a counter inside the board.

- **NIM**: a standard for logic signals. The board has four NIM outputs on its front panel.

- **Region**: one stage of the trigger logic of the firmware.
  Region 1 selects TOF segments, regions 2A to 2F make beam and scattering coincidences, region 3 combines the triggers and applies the prescale factors, and region 4 holds the clock and the reserved inputs.


## What is here

| Path | What it is |
|---|---|
| `software/src/User*.cc` | the four programs (see below) |
| `software/src/`, `software/include/` | the code they share: RBCP, register map, parameter-file reader |
| `software/include/TargetIP.hh` | the address of the board, compiled into the programs |
| `software/param/example.txt` | an example of the trigger settings, with the allowed values in comments |
| `software/nim_param/nimio.txt` | an example of the NIM output selection, with the list of signals |
| `software/script/` | helper scripts from the earlier experiments (`display.py` shows a written settings file) |

The programs built from them:

| Program | Arguments | What it does | Touches the board |
|---|---|---|---|
| `Register` | `<param file>` | writes the trigger settings, and records the written values in `last.log` | **writes** |
| `NimIO` | `<param file>` | selects the signals of the four NIM outputs, and records them in `nimio.log` | **writes** |
| `Debug` | none | prints the firmware version | reads |
| `ReconfigFPGA` | none | reloads the FPGA from its flash memory | **writes** |

The programs stop at the first key that is missing in the parameter file.
The registers before that key are already written then.


## Quick start

This builds the programs. Building does not contact the board.

You need Linux, `make`, a C++17 compiler (for example GCC 11) and the zlib development package.

1. Get the code.

   ```bash
   git clone https://github.com/jparc-saphire/hul-trigger.git
   cd hul-trigger/software
   ```

2. Put the address of your board in `include/TargetIP.hh`, in the line `const std::string kFpgaIp = "...";`.

   The programs talk only to this address. Never commit your real address.

3. Build.

   ```bash
   make
   ```

   **Expected:** the four programs `Register`, `NimIO`, `Debug` and `ReconfigFPGA` in `bin/`.

   **If it fails:** an error `cannot find -lz` means the zlib development package is missing (`zlib-devel` on RHEL-compatible systems).

4. Check that a program starts, without contacting the board.

   ```bash
   bin/Register
   ```

   **Expected:** `Usage Register [param file]`. Without an argument, `Register` and `NimIO` only print this line.

From here on, the programs contact the board.
Use them only when you are allowed to change the trigger.

5. Read the firmware version (read only).

   ```bash
   bin/Debug
   ```

   **Expected:** one hexadecimal number, the firmware version.

6. Write the settings (writes to the board).

   Copy `param/example.txt` and `nim_param/nimio.txt`, change the values, and write them:

   ```bash
   bin/Register <your trigger settings file>
   bin/NimIO <your NIM output file>
   ```

   **Expected:** `Successfully finished!` at the end.
   `last.log` and `nimio.log` in the current directory list what was written.


## Parameter files

Each line holds a key and a value, for example `RGN2A::COIN_BH2   1`.

- Lines starting with `#` are comments.
- The comment after each value in `param/example.txt` gives the allowed values, for example `1-255` for a delay or `0: Veto, 1: On, 2: Off` for a coincidence input.
- `nim_param/nimio.txt` lists the number of every signal that a NIM output can show.

Keep your own parameter files with the configuration of your experiment, not in this repository.


## Use in E88

The E88 DAQ software [e88daq](https://github.com/jparc-saphire/e88daq) includes this repository as a submodule at a fixed commit, in `hul/trigger/hul-trigger`.
It builds the programs with the board address taken from the host settings, so `TargetIP.hh` is not edited there.
It also checks every parameter file before writing and reads every value back afterwards.
See `hul/trigger/README.md` in e88daq.
