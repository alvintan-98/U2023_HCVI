/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TailorSpi.h" // 1st include to assure can compile standalone.

using namespace LTXC;
using Tailor::TailorSpi;

TailorSpi::TailorSpi(Cosmos::Mutex &mutex, int portId, const std::string &name, Core::RegisterBus &regBus, unsigned int funcCsr) :
  CpiSpi(mutex, portId, name, regBus, funcCsr)
{
}

unsigned int TailorSpi::_calcSpeed(int speed)
{
  int rval(0); // Default to 3.125MHz
  _speed = 390625; // Save speed (in bytes/sec) for block operations
  if      (speed >= 25) {
    rval = 3;  // Select 25.0MHz
    _speed <<= rval; // Save speed (in bytes/sec) for block operations
  }
  else if (speed >= 12.5) {
    rval = 2;  // Select 12.5MHz
    _speed <<= rval; // Save speed (in bytes/sec) for block operations
  }
  else if (speed >= 6.25) {
    rval = 1;  // Select 6.25MHz
    _speed <<= rval; // Save speed (in bytes/sec) for block operations
  }
  return rval;
}
