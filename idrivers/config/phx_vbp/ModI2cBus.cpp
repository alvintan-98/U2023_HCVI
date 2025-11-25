/*************************************************************************\    
* (c) Copyright 2002-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ModI2cBus.h" // Assure can compile standalone.

#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"

using namespace LTXC;
using Phoenix::ModI2cBus;

//-----------------------------------------------------------------------------
ModI2cBus::ModI2cBus(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus, unsigned int regOffset):
  CpiI2c(mu, pId, name, bus),
  _regOffset(regOffset)
{
	if ((pId < 0) || (pId > 2))
		COSMOS_THROW(Cosmos::RuntimeError, "ModI2cBus Illegal port", "");
}

ModI2cBus::~ModI2cBus()
{
}

unsigned int ModI2cBus::_calcFunc(unsigned int func)
{
	return func + _regOffset - PHX_VTAP::SEG1::VTMC::I2C_CSR;
}

//-----------------------------------------------------------------------------
