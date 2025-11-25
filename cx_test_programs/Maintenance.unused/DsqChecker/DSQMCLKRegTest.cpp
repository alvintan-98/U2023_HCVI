/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkMCLKRegTest ( int slot )
{
  bool				testPassed = true;
  BOOL				status;
  unsigned short    write_val, read_val, initial_value;
  int               channel = 0, offset = 0;

	ddp->Reset ();	// Reset DSQ and all DPCs present
	// Master Clock Reference Divider Register
	initial_value = GETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV );	//	Save register content
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV, write_val );
    read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV );
    
    ++offset;
    status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 1", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
    if (!status) {
		testPassed = TEST_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
    ++offset;
    for (write_val = 0x0002; write_val != 0x0020; write_val *= 2) {
        SETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV, write_val );
        read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV );
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 2", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
        if ( !status ) {
			testPassed = TEST_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
			write_val <<= 1;
        }
    }
    SETDSQREG( dsq, slot, DSQ_MCLOCK_REFDIV, initial_value );	//	Restore register content
	// Master Clock Divider Register
	initial_value = GETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV );	//	Save register content - SPR130758
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV, write_val );
    read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV );
    ++offset;
    status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 3", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
    if (!status) {
		testPassed = TEST_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
    ++offset;
    for (write_val = 0x0002; write_val != 0x0020; write_val <<= 1) {
        SETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV, write_val );
        read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV );
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 4", (read_val & 0x001F), write_val, write_val, U_HEX16, NULL, slot, channel);
        if ( !status ) {
			testPassed = TEST_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
			write_val <<= 1;
		}
    }
	SETDSQREG( dsq, slot, DSQ_MCLOCK_CLKDIV, initial_value);	//	Restore register content
	// Master Clock Filter Select Register
	initial_value = GETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL );	//	Save register content
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL, write_val );
    read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL );
    ++offset;
    status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 5", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
    if (!status) {
		testPassed = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
    ++offset;
    for (write_val = 0x0001; write_val != 0x0004; write_val <<= 1) {
		SETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL, write_val );
		read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL );
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMCLKRegTest 6",(read_val & 0x001F), write_val, write_val, U_HEX16, NULL, slot, channel);
		if ( !status ) {
			testPassed = CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
			write_val <<= 1;
		}
	}
	SETDSQREG( dsq, slot, DSQ_MCLOCK_FILTSEL, initial_value);	//	Restore register content
	//******** set MClk running at 100 MHz *********
	ddp->MasterClock( DDP_INTERNAL_CLOCK, 100*1e6 );
	ddp->WaitmSec(100); // SPR 130758

	return testPassed;
}

