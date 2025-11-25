/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

#include "CheckHvdp.h"
#include "LbSupport.h"      // For LbLogHeader()

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		HVDP TestEEPROM
//
// PARAMETERS:		Slot Number  
//              
// RETURN VALUE:	None
//
// PURPOSE:			This module verifies the EEPROM by simply reading the EEPROM
//					and displaying the following information
//					- Board Serial Number
//					- Part Number
//					- Version
//					- Revision
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
CCV_STATE TestEEProm (UINT slot)
{
	StiFlashHeader eeprom;

	STISTATUS readStatus = hvdp->ReadEEPromHeader(slot, eeprom);
	LbLogHeader(slot, "HVDP", eeprom);
	bool testPassed = tester->DLog(0, "TestEEProm", readStatus, STISTATUS_OK, STISTATUS_OK,
			U_INT, "HVDP EEPROM read status", slot, 0);

	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
