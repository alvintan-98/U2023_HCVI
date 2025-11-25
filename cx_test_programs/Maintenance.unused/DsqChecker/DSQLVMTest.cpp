/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkLVMTest ( int slot )
{
  BOOL				testPassed = true;
  char				buff[128];
  unsigned short	i, j, readword, total_errors;
  int               laddr_val, lvm_wr_dat[8], lvm_rd_dat[8];
  int               channel = 0, offset = 0;

	for (i = 0; i < 8; i++)
		lvm_wr_dat[i] = i;
	SETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI,	0x0000 );
	SETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO,	0x0000 );

	// Initialization sequence for LVM Controller
	SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, (DSQ_LVM_RF_DISABLE + DSQ_LVM_CLR_CONFLICT) );
	readword = GETDSQREG( dsq, slot, DSQ_LVM_STATUS );
	if (readword != 0) {
		SETDSQREG( dsq, slot, DSQ_LVM_CONTROL,	0x0008 );	// Reset LVM Controller
	}
	WaitmSec (5);
	readword = GETDSQREG( dsq, slot, DSQ_LVM_STATUS );
	sprintf (buff, "LVM Initialization");
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 1", readword, 0x0000, 0x0000, U_HEX16, buff, slot, channel);
	if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
		return false;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, 0x0002 );		// refresh disabled
	SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, 0x0003 );		// LVM init (toggle LSB)
	SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, 0x0000 );
	// End of Initialization sequence for LVM Controller

	for (i = 0; i < 0x7FFF; i++) {					// wait until LVM controller idle
		readword = GETDSQREG( dsq, slot, DSQ_LVM_STATUS );
		if (readword == 0x0000)
			break;
	}
	sprintf( buff, "LVM  TimeOut" );
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 2", readword, 0x0000, 0x0000, U_HEX16, buff, slot, channel);
	if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
		return false;
    }

	// LVM Data = 30..0, Walking 1 Test
	//for (lvm_wr_dat[0] = 0x00000001; lvm_wr_dat[0] <= 0x40000000; (lvm_wr_dat[0] <<= 1)) {
    ++offset;
	for (lvm_wr_dat[0] = 0x00000001, i = 0; i<=30; lvm_wr_dat[0] <<= 1, i++) {
		for (j=1; j<8; j++)
			lvm_wr_dat[j] = (lvm_wr_dat[0] * 3) + j;
		for (j=0; j<8; j++)
			lvm_rd_dat[j] = 0;
		lvm_write( slot, 0x00000000, lvm_wr_dat );
		lvm_read( slot, 0x00000000, lvm_rd_dat );
		sprintf( buff, "LVM Data Bus Walking Bit Test, write data at address 0: 0x%x", lvm_wr_dat[0] );
		for (j=0; j<8; j++)
        {
            testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 3", lvm_rd_dat[j] , lvm_wr_dat[j], lvm_wr_dat[j], U_HEX32, buff, slot, channel);
        }
        if ( !testPassed)
		{
			SETDSQREG( dsq, slot, DSQ_SVM_CR,		0x0000 );	//Trigger for debug
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}

	// Pattern Data Line Test
	lvm_wr_dat[0] = 0x00000000;
	lvm_write( slot, 0x00000000, lvm_wr_dat );
	lvm_read( slot, 0x00000000, lvm_rd_dat );
	sprintf( buff, "LVM Pattern Data Bus");
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 4", lvm_rd_dat[0] , lvm_wr_dat[0], lvm_wr_dat[0], U_HEX32, buff, slot, channel);
	if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
		return false;
	}

	lvm_wr_dat[0] = 0xFFFFFFFF;
	lvm_write( slot, 0x00000000, lvm_wr_dat );
	lvm_read( slot, 0x00000000, lvm_rd_dat );
	sprintf( buff, "LVM Pattern Data Bus");
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 5", lvm_rd_dat[0] , lvm_wr_dat[0], lvm_wr_dat[0], U_HEX32, buff, slot, channel);
	if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
		return false;
	}

	lvm_wr_dat[0] = 0x00000000;
	lvm_write( slot, 0x00000000, lvm_wr_dat );
	lvm_read( slot, 0x00000000, lvm_rd_dat );
	sprintf( buff, "Data Bus");
    ++offset;
    testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 6", lvm_rd_dat[0] , lvm_wr_dat[0], lvm_wr_dat[0], U_HEX32, buff, slot, channel);
	if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
		return false;
	}

	//***** LVM address line test ******
	//***** LVM MEMORY SIZE IS 8 MByte, last address = 0x7FFFFF ******
	//*** first check locations 0..7 ***
	for (i = 0; i <= 7; i++)
		lvm_wr_dat[i] = i;
	lvm_write( slot, 0x00000000, lvm_wr_dat );		  // addr 0..7
	lvm_read ( slot, 0x00000000, lvm_rd_dat );
    ++offset;
	for (i = 0; i <= 7; i++) {
		sprintf( buff, "Address line, addr: 0x%x",i);
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 7", lvm_rd_dat[i] , lvm_wr_dat[i], lvm_wr_dat[i], U_HEX32, buff, slot, channel);
        if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
            return false;
        }
	}

	//*** now walk a one down address ***
	lvm_wr_dat[0] = 0x00000000; 			// zero fill
	for (laddr_val = 0x00000008; laddr_val <= 0x00800000; (laddr_val <<= 1))
		lvm_write( slot, laddr_val, lvm_wr_dat );
	lvm_wr_dat[0] = 0x7FFFFFFF; 			// get ready for ones fill
    ++offset;
	for (laddr_val = 0x00000008; laddr_val <= 0x00200000; (laddr_val <<= 1)) {
		sprintf( buff, "Addr line test, initial zero read, addr: 0x%x", laddr_val );
		lvm_read( slot, laddr_val, lvm_rd_dat );
        testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 8", lvm_rd_dat[0] , 0x00000000, 0x00000000, U_HEX32, buff, slot, channel);
        if ( !testPassed && tester->GetModeVarBool(STOP_ON_ERROR)) {
            return false;
        }
		lvm_write( slot, laddr_val, lvm_wr_dat );
	}

	//***** LVM address uniqueness test ******
	// zero fill all memory
	for (i = 0; i <= 7; i++)
		lvm_wr_dat[i] = 0x00000000;
	total_errors = 0;
	for (laddr_val = 0x00000000; laddr_val <= LAST_LVM_ADDR; (laddr_val += 8))
		lvm_write( slot, laddr_val, lvm_wr_dat );
	// read zeros, write ones
	for (i = 0; i <= 7; i++)
		lvm_wr_dat[i] = 0x7FFFFFFF;
    ++offset;
	for (laddr_val = 0x00000000; laddr_val <= LAST_LVM_ADDR; (laddr_val += 8)) {
		lvm_read( slot, laddr_val, lvm_rd_dat );
		for (i = 0; i <= 7; i++) {
            if (lvm_rd_dat[i] != 0) {
			    sprintf( buff, "LVM addr: 0x%x  write: 0x%x  read: 0x%x", (laddr_val + i), lvm_wr_dat[i], lvm_rd_dat[i] );
                testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 9", lvm_rd_dat[i] , 0x00000000, 0x00000000, U_HEX32, buff, slot, channel);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					return FALSE;
				}
				total_errors++;
			}
		}

		lvm_write( slot, laddr_val, lvm_wr_dat );		// 8 consecutive words
		lvm_read( slot, laddr_val, lvm_rd_dat );
		for (i = 0; i <= 7; i++) {
            if (lvm_rd_dat[i] != 0x7FFFFFFF) {
			    sprintf( buff, "LVM addr: 0x%x  write: 0x%x  read: 0x%x", (laddr_val + i), lvm_wr_dat[i], lvm_rd_dat[i] );
                testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQLVMTest 10", lvm_rd_dat[i] , 0x7FFFFFFF, 0x7FFFFFFF, U_HEX32, buff, slot, channel);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					return FALSE;
				}
				total_errors++;
			}
		}
		if (total_errors >= MaxErrors) {
			break;
		}
	}

	for (i = 0; i <= 7; i++)
		lvm_wr_dat[i] = 0x00000000;
	for (laddr_val = 0x00000000; laddr_val <= LAST_LVM_ADDR; (laddr_val += 8))
		lvm_write( slot, laddr_val, lvm_wr_dat );

	return testPassed;
}

void lvm_write( int slot, int address, int data[8] )
{
  unsigned short	i, write_word, global_cmd;

	SETDSQREG( dsq, slot,DSQ_SBI_LCR, (DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_MODE_WRITE));
	write_word = (unsigned)(address >> 16); 			// upper bits of 24-bit address
	SETDSQREG( dsq, slot,DSQ_LVM_ADDR_HI, write_word );
	write_word = (unsigned)(address & 0x0000FFFF);		// lower address
	SETDSQREG( dsq, slot,DSQ_LVM_ADDR_LO, write_word );
	SETDSQREG( dsq, slot,DSQ_SVM_CR, 0xFFFF );			// trigger for debug
	global_cmd = DSQ_SBI_CR_LVM_WRITE_ALL | DSQ_SBI_CR_LVM_INCR
				| DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_MODE_WRITE;
	for (i = 0; i < 8; i++) {
		write_word = (unsigned)(data[i] >> 16);
		SETDSQREG( dsq, slot,DSQ_LVM_DATA_1, write_word );
		write_word = (unsigned)(data[i] & 0x0000FFFF);
		SETDSQREG( dsq, slot,DSQ_LVM_DATA_0, write_word );
		SETDSQREG( dsq, slot,DSQ_SBI_LCR, global_cmd );
	}
	SETDSQREG( dsq, slot,DSQ_SVM_CR, 0x0000);
}	// lvm_write

BOOL lvm_read( int slot, int address, int data[8] )
{
  unsigned short	i, read_word, write_word, global_cmd;

	SETDSQREG( dsq, slot,DSQ_SBI_LCR, (DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_MODE_READ));
	write_word = (unsigned)(address >> 16); 	// upper 4 bits of 24-bit address
	SETDSQREG( dsq, slot,DSQ_LVM_ADDR_HI, write_word );
	write_word = (unsigned)(address & 0x0000FFFF);		// lower 8 address bits
	SETDSQREG( dsq, slot,DSQ_LVM_ADDR_LO, write_word );
	global_cmd = DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_INCR
					| DSQ_SBI_CR_LVM_MODE_READ;
	for (i = 0; i < 8; i++) {
		data[i] = GETDSQREG( dsq, slot,DSQ_LVM_DATA_0 );
		read_word = GETDSQREG( dsq, slot,DSQ_LVM_DATA_1 );
		data[i] |= (read_word << 16);
		SETDSQREG( dsq, slot,DSQ_SBI_LCR, global_cmd );
	}
	SETDSQREG( dsq, slot,DSQ_SVM_CR, 0x0000);
	return true;
}	// lvm_read

