/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SDUI2cBus.h" // Assure can compile standalone.

#include "registers/SDU.h"

using namespace LTXC;
using Phoenix::SDUI2cBus;

//-----------------------------------------------------------------------------
SDUI2cBus::SDUI2cBus(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus):
	CpiI2c(mu, pId, name, bus)
{
	if ((pId < 0) || (pId > 1))
		COSMOS_THROW(Cosmos::RuntimeError, "SDUI2cBus Illegal port", "");
}

SDUI2cBus::~SDUI2cBus()
{
}

unsigned int SDUI2cBus::_calcFunc(unsigned int func)
{
	return func + SDU::SEG1::SDU::I2C_CSR - SDU::SEG1::CPIN::I2C_CSR;
}

//-----------------------------------------------------------------------------
