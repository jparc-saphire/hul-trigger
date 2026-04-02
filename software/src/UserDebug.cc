// -*- C++ -*-

#include <iostream>
#include <string>

#include "FPGAModule.hh"
#include "RegisterMap.hh"
#include "TargetIP.hh"

//_____________________________________________________________________________
int
main( int argc, char* argv[] )
{
  FPGAModule module( config::kFpgaIp );
  // FPGAModule module( "172.25.27.163" );
  int v = module.ReadModule( BCT::mid, BCT::Version, BCT::kVersionLen );
  std::cout << std::hex << v << std::endl;
  return 0;
}
