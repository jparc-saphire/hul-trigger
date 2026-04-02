// -*- C++ -*-

#include "FPGAModule.hh"
#include "RegisterMap.hh"
#include "TargetIP.hh"

//_____________________________________________________________________________
int
main( int argc, char* argv[] )
{
  FPGAModule module( config::kFpgaIp );
  int ret = module.WriteModule( BCT::mid, BCT::ReConfig, 0 );
  return ret;
}
