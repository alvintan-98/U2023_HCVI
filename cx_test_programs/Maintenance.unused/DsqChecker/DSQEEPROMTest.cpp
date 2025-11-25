/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkEEPROMTest (int slot)
{
 BOOL			testPassed = true;
 StiFlashHeader eeprom;

	STISTATUS readStatus = ddp->ReadEEPromHeader(slot,eeprom);
	LbLogHeader(slot, "DSQ", eeprom);

	testPassed = tester->DLog(DSQCK_AUTONUM, "DSQ EEPROM READ Test", readStatus,
		STISTATUS_OK, STISTATUS_OK, U_INT, "", slot, 0);

	return testPassed;
}

