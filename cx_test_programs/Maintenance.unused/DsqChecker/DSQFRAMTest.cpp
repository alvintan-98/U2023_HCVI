/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkFRAMTest ( int slot )
{
  BOOL              testPassed = true;         // Default to success
  char              buff[128];
  unsigned short    i, read_val, addr_val, Address_Increment, Address_Limit, write_val, total_errors;
  unsigned int		value_32;
    int channel = 0, offset = 0, offset1, offset2, offset3;
    int test_nbr9 = 9, test_nbr10 = 10, test_nbr11 = 11;

	// Set Up
	read_val = GETDSQREG( dsq, slot, DSQ_SBI_LCR );
    SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, 0x0000 );
    SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, 0x0000);
	//********* Data line test ************
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000 ); 	// Zero the counter
	// Walk 1 - FRAM Data Low = 15..0
    ++offset;
	for (write_val = 0x0001, i = 0; write_val != 0x0000; write_val <<= 1, i++) {
		SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, write_val );
		// Update Memory at location CR
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 1", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);

		if (!testPassed) {
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 2", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);

	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0xFFFF;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 3", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 4", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	// FRAM Data High = 1..0; 15..2 not used
    ++offset;
	for (write_val = 0x0001, i = 16; write_val <= 0x0002; (write_val <<= 1), i++) {
		SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, write_val );
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
		read_val &= 0x0003; 								//mask lower 2 bits
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 5", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
		if (!testPassed) {
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 6", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0xFFFF;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
    ++offset;
	if (Dsq_SEQ_FPGA_Rev_Number >= 2)
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 7", read_val, (write_val&0x0007), (write_val&0x0007), U_HEX16, NULL, slot, channel);
	else
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 7", read_val, (write_val&0x0003), (write_val&0x0003), U_HEX16, NULL, slot, channel);
	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, write_val );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
	read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 8", read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
	if (!testPassed) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//***** FRAM address line test ******
	// FRAM address bits 15..0, Pattern 0 - 1 -0 test at each location
    offset1 = ++offset;
    offset2 = ++offset;
    offset3 = ++offset;
	for (addr_val = 0x0001; addr_val != 0x0000; (addr_val <<= 1)) {
        // DSQFRAMTest 9
		testPassed &= sram_wr_check( offset1, test_nbr9, slot, FRAM, addr_val, 0x0000 );
		if (!testPassed) {
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
        // DSQFRAMTest 10
		testPassed &= sram_wr_check( offset2, test_nbr10, slot, FRAM, addr_val, 0xFFFF );
		if (!testPassed) {
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
        // DSQFRAMTest 11
		testPassed &= sram_wr_check( offset3, test_nbr11, slot, FRAM, addr_val, 0x0000 );
		if (!testPassed) {
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
	}
	//***** FRAM address uniqueness test ******
	total_errors = 0;
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000 ); 			// initial address = 0000
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, 0x0000 );
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, 0x0000 );
	for (i = 0x0000; i < 0xFFFF; i++)						// zero fill
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR );
	// read zeros, write ones
	Address_Increment = 0x0001;
	Address_Limit = 0x3FFF;
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );	// Write, No AutoIncrement
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000 );
    ++offset;
	for (addr_val = 0x0000; addr_val < Address_Limit; addr_val+=Address_Increment) {
		SETDSQREG( dsq, slot, DSQ_SVM_CR, addr_val );					// Set Address
		// Make sure data start as ZERO
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
		value_32 = read_val << 16;
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
		value_32 += read_val;
        if (value_32 != 0) {
            sprintf (buff, "at Address 0x%04x", addr_val);
            testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQFRAMTest 12", value_32, 0, 0, U_HEX32, buff, slot, channel);
			total_errors++;
			if (total_errors >= MaxErrors)
				break;
		}
		else {
			// Write/Read all F's
			SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, 0xFFFF );
			SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, 0xFFFF );
		}
	}

	// ZERO Fill - clear FRAM
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, 0x0000 );
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, 0x0000 );
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000);	// Zero Address Counter
	for (i = 0x0000; i < 0xFFFF; i++)						// zero fill
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR );
        
	return testPassed;
}

