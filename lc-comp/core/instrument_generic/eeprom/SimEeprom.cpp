/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SimEeprom.h" // Assure can build standalone

using namespace LTXC;
using Core::SimEeprom;

//-----------------------------------------------------------------------------
SimEeprom::SimEeprom(const Core::InstrumentInfo &iInfo, const std::string &name, int size):
	HwEeprom(iInfo, name, size)
{
}

SimEeprom::~SimEeprom()
{
}

//-----------------------------------------------------------------------------
int SimEeprom::eRead(Core::HWContext&, int addr, unsigned char dtbl[], int size)
{
	return 0;
}

int SimEeprom::eWrite(Core::HWContext&, int addr, const unsigned char dtbl[], int size, bool,bool)
{
	return 0;
}

//-----------------------------------------------------------------------------
