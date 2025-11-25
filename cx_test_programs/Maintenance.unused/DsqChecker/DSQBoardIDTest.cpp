/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkBoardIDTest(int slot)
{
  char              buff[128];
  unsigned short    reg_val, id, rev;
  BOOL              testPassed = true;
  int               channel = 0;

    reg_val = GETDSQREG(dsq, slot, DSQ_SBI_BDID);
    id = (reg_val & 0x00FF);
	reg_val = GETDSQREG(dsq, slot, DSQ_SBI_PPROM);
	rev = (reg_val & 0xFF00);
    rev = (reg_val >> 8);
    sprintf(buff,"Board ID = %d Board Rev. = %d",id, rev);
	testPassed &= tester->DLog(DSQCK_AUTONUM, "DSQ Board ID Test", id, 194, 194, U_INT, buff, slot, channel);

    if (!testPassed) {
       return false;
	}

	tester->DLog(DSQCK_AUTONUM, "DSQ Checker", rev, 3, TR_NO_INT, U_INT, "Bus Interface FPGA Revision", slot, channel);
	reg_val = GETDSQREG(dsq, slot, DSQ_REVISION);

	// SPR 122265: The new FPGA firmware is already shipped to customers,
	// but has the wrong number in the DSQ_REVISION register.
	// New firmware part number 806P0060-02 has revision 1, but should be 3;
	// the old firmware (806P0060-01) has revision 2 (correct).
	// Setting the Factory-mode revision limit to 1 (= the field limit)
	// effectively disables the test.

	int minRev = 1;
	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
		// minRev = LATEST_SEQ_FPGA_REVISION;
		minRev = 1; // SPR 122265
	}
	testPassed &= tester->DLog(DSQCK_AUTONUM, "DSQ Checker", reg_val, minRev, TR_NO_INT, U_INT, "Sequencer FPGA Revision", slot, channel);

	return testPassed;

} // end DSQChkBoardIDTest()
