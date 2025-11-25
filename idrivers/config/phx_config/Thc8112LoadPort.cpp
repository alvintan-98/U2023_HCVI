/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Thc8112LoadPort.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include <sstream>

using namespace LTXC;
using Phoenix::Thc8112LoadPort;

//-----------------------------------------------------------------------------
Thc8112LoadPort::Thc8112LoadPort(Core::Plx8112 &par):
	_par(par), _spi(par, true)
{
}

Thc8112LoadPort::~Thc8112LoadPort()
{
  if (_hwc)
    _spi.disable(*_hwc);
}

void Thc8112LoadPort::triggerLoad(Core::HWContext &hwc)
{
	_par.writeGPIO(hwc, 0x04, 0x0); // Set the mux to CPI access
	_par.readGPIO (hwc, 0x04);	// Assure data gets to register.
	_par.writeGPIO(hwc, 0x08, 0x0); // Write the program pin active.
	_par.readGPIO (hwc, 0x08);	// Assure data gets to register.
	Cosmos::MicroSecDelay::wait(100); // Hold the program pin for 100us.
	_par.writeGPIO(hwc, 0x08, 0x08); // Write the program pin off.
}

void Thc8112LoadPort::reserveLoad()
{
//        if (_hwc) {
//	  _par.writeGPIO(*_hwc, 0x08, 0x0); // Write the program pin active.
//	  _par.readGPIO (*_hwc, 0x08);	// Assure data gets to register.
//	}
}

//-----------------------------------------------------------------------------
Thc8112LoadPort::SpiBus::SpiBus(Core::Plx8112 &par, bool accessCpi):
	_par(par), _accCpi(accessCpi)
{
	setParent(par);
}

Thc8112LoadPort::SpiBus::~SpiBus()
{
}

void Thc8112LoadPort::SpiBus::init(Core::HWContext &cxt, int speed, SpiMode mode)
{
	_par.getSpiBus().init(cxt, speed, mode);
	_par.writeGPIO(cxt, 0x04, (_accCpi?0x04:0x00));
}

void Thc8112LoadPort::SpiBus::disable(Core::HWContext &cxt)
{
	_par.getSpiBus().disable(cxt); 		// Assure ChipSelect is disabled.
	_par.writeGPIO(cxt, 0x0C, 0x8); 	// Assure program pin and mux select are default
}

//-----------------------------------------------------------------------------
