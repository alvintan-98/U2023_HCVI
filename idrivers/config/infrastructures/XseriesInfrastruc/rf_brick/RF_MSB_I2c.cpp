/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RF_MSB_I2c.h" // Assure can compile standalone.
#include "core/testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using Xseries::RF_MsbI2c;

//-----------------------------------------------------------------------------
RF_MsbI2c::RF_MsbI2c(Cosmos::Mutex &mu, int ioReg, const std::string &name, Core::RegisterBus &bus )
	:	SoftwareI2c( mu, ioReg, name, bus )
{
}

RF_MsbI2c::~RF_MsbI2c()
{
}

//-----------------------------------------------------------------------------
