/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "CheckHvdp.h"

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		HVDP TestThermometer
//
// PARAMETERS:		Slot Number
//
// PURPOSE:			Reads and verifies that the board Temperature 
//					 is within 10 and 70 Degrees
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
CCV_STATE TestThermometer (UINT slot)
{
	double temp = hvdp->ReadTemperature(slot);
	bool testPassed = tester->DLog(AUTONUM, "HVDP Thermo Test", temp, HVDP_TEMP_LOW, HVDP_TEMP_HIGH, U_deg_C, NULL, slot, 0);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
