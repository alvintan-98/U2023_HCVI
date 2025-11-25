/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkMRAMTest ( int slot )
{
  char              buff[128];
  BOOL				testPassed = true;
  unsigned short    write_val, read_val, addr_val,total_errors,i,Address_Increment, Address_Limit;
  int		        value_32, write_val_24, temp;
  int               channel = 0, offset = 0, offset1, offset2, offset3;
  int               test_nbr4 = 4, test_nbr5 = 5, test_nbr6 = 6;

    //********** Data Line Test *************
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000 );		// Zero the address counter
    ++offset;
	for (write_val_24 = 0x00000001; write_val_24 != 0; (write_val_24 <<= 1)) {
		write_val = (write_val_24 &= 0x00FFFFFF);
        SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, write_val );
		temp = write_val_24;
		temp = (write_val_24 &= 0x003FFFFF);
		write_val = (temp >> 16);
		SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, write_val );
        SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
        read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );
		value_32 = (read_val << 16);
        read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
        
		value_32 += read_val;
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMRAMTest 1", value_32, write_val_24, write_val_24, U_HEX32, NULL, slot, channel);
        if ( !testPassed ){
			return FALSE;
        }
    }
    write_val = 0x5555;
    SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, write_val );
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, write_val );
    SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
    read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );
	value_32 = (read_val << 16);
    read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
	value_32 += read_val;
	value_32 &= 0x00FFFFFF;
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMRAMTest 2", value_32, 0x00555555, 0x00555555, U_HEX32, NULL, slot, channel);
    if ( !testPassed ) {
		return FALSE;
    }
    write_val = 0xAAAA;
    SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, write_val );
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, write_val );
    SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
    read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );
	value_32 = (read_val << 16);
    read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
	value_32 += read_val;
	value_32 &= 0x00FFFFFF;
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMRAMTest 3", value_32, 0x00AAAAAA, 0x00AAAAAA, U_HEX32, NULL, slot, channel);
    if ( !testPassed ) {
		return false;
    }
    //***** MRAM address line test ******
    // MRAM address 15..0
    offset1 = ++offset;
    offset2 = ++offset;
    offset3 = ++offset;
    for (addr_val = 0x0001; addr_val != 0x0000; (addr_val <<= 1)) {
        // DSQMRAMTest 4
		testPassed &= sram_wr_check( offset1, test_nbr4, slot, MRAM, addr_val, 0x0000 );
		if ( !testPassed ) {
			return false;
		}
        // DSQMRAMTest 5
		testPassed &= sram_wr_check( offset2, test_nbr5, slot, MRAM, addr_val, 0xFFFF );
		if ( !testPassed ) {
			return false;
		}
        // DSQMRAMTest 6
		testPassed &= sram_wr_check( offset3, test_nbr6, slot, MRAM, addr_val, 0x0000 );
		if ( !testPassed ) {
			return false;
		}
    }
	//***** MRAM address uniqueness test ******
	total_errors = 0;
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000 ); 			// initial address = 0000
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, 0x0000 );
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, 0x0000 );
	for (i = 0x0000; i < 0x3FFF; i++)						// zero fill
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR );
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );	// Set Control to Write
	// read zeros, write ones
	Address_Increment = 0x0001;
	Address_Limit = 0x3FFF;									// SVM Address Field - 12 bit wide
    ++offset;
	for (addr_val = 0x0000; addr_val < Address_Limit; addr_val+=Address_Increment) {
		SETDSQREG( dsq, slot, DSQ_SVM_CR, addr_val );					// Set Address
		// Make sure data start as ZERO
		read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );
		value_32 = read_val << 16;
		read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
		value_32 += read_val;
        if (value_32 != 0) {
            sprintf (buff, "at Address 0x%04x", addr_val);
            testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQMRAMTest 7", value_32, 0x00000000, 0x00000000, U_HEX32, buff, slot, channel);
			total_errors++;
			if (total_errors >= MaxErrors)
				break;
		}
		else {
			// Write all F's
			SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );	// Set Control to Write
			SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, 0xFFFF );
			SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, 0xFFFF );
		}
	}

	// ZERO Fill - clear MRAM
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, 0x0000 );
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, 0x0000 );
	for (i = 0x0000; i < 0xFFFF; i++)						// zero fill
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR );
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x0000);	// Zero Address Counter

	return testPassed;
}

