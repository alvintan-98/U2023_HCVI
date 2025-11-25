/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkThermometerTest ( int slot )
{
 char		buff[16];
 double     temperature = 0.0;

	sprintf (buff,"%d",slot);
	temperature = ddp->ReadTemperature(slot);

	BOOL testPassed = tester->DLog(DSQCK_AUTONUM, "DSQ Temperature", temperature, 10.0, 85.0, U_deg_C, NULL, slot, 0);

	return testPassed;
}
