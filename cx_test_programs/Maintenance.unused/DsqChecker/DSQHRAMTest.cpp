/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkHRAMTest ( int slot )
{
  bool				testPassed = true;
  BOOL				status;
  char				buff[128];
  unsigned short	i, j, addr_val, hram_wr_dat[8], hram_rd_dat[8], total_errors;
  unsigned short	address_increment;
  int               offset = 0, channel = 0;


	//******** setup for CPU access *************
	SETDSQREG( dsq, slot, DSQ_CONTROL_1, DSQ_CONTROL_1_IDLE_MODE );		// puts seq in idle state
	SETDSQREG( dsq, slot, DSQ_CONTROL_2, DSQ_CONTROL_2_FAST_TO_EN );
	//****************** Data Line Test ********************
	for (i = 0; i <= 7; i++)
		hram_wr_dat[i] = 0x0000;
    ++offset;
	for (i = 0; i <= 7; i++) {		// walk a one across 128 bits (8 x 16)
		for (hram_wr_dat[i] = 0x0001, j = 0; hram_wr_dat[i] != 0x0000; (hram_wr_dat[i] <<= 1), j++) {
			hram_write( slot, 0x2AA0, hram_wr_dat );
			hram_read( slot, 0x2AA0, hram_rd_dat );
			sprintf( buff, "Data Bus Bit (0..127): %d",(i * 16) + j );
            status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 1", hram_rd_dat[i], hram_wr_dat[i], hram_wr_dat[i], U_HEX16, buff, slot, channel);

			if ( !status ) {
				testPassed = FALSE;
				if (tester->GetModeVarBool (STOP_ON_ERROR))
					return false;
			}
		}
		hram_wr_dat[i] = 0x0000;
	}
	hram_write( slot, 0x0000, hram_wr_dat );		  //*** all zeroes check
	hram_read( slot, 0x0000, hram_rd_dat );
    ++offset;
	for (i=0;i<=7;i++) {
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 2", hram_rd_dat[i], 0x0000, 0x0000, U_HEX16, buff, slot, channel);
		if ( !status) {
			testPassed = FALSE;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}
	for (i = 0; i <= 7; i++)
		hram_wr_dat[i] = 0xFFFF;				//*** all ones check
	hram_write( slot, 0x0000, hram_wr_dat );
	hram_read( slot, 0x0000, hram_rd_dat );
    ++offset;
	for (i = 0; i <= 7; i++) {
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 3", hram_rd_dat[i], 0xFFFF, 0xFFFF, U_HEX16, buff, slot, channel);
		if ( !status ) {
			testPassed = FALSE;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}
	//*** now walk a one down address ***
	hram_wr_dat[0] = 0x0000;				//*** dat[0] = 0, make all others unique
	for (i = 1; i <= 7; i++)
		hram_wr_dat[i] = (0x0020 + i);		// 0x21, 0x22,...0x27
	hram_write( slot, 0x0000, hram_wr_dat );						  // address 0
	for (addr_val = 0x0001; addr_val <= 0x4000; (addr_val <<= 1)) {
		hram_wr_dat[0] = addr_val;			// gives unique data at unique address
		hram_write( slot, addr_val, hram_wr_dat );
	}
	addr_val = 0x0000;
	hram_read( slot, addr_val, hram_rd_dat );
    ++offset;
    status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 4", hram_rd_dat[0], addr_val, addr_val, U_HEX16, buff, slot, channel);
	if (!status) {
		testPassed = FALSE;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
    ++offset;
	for (addr_val = 0x0001; addr_val <= 0x4000; (addr_val <<= 1)) {
		hram_read( slot, addr_val, hram_rd_dat );
        status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 5", hram_rd_dat[0], addr_val, addr_val, U_HEX16, buff, slot, channel);
		if ( !status ) {
			testPassed = FALSE;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	}
	//***** HRAM address uniqueness test ******
	hram_zero( slot, 0, 0x7FFF );				// zero fill all memory
	for (i = 0; i <= 7; i++)					// set up for all ones write
		hram_wr_dat[i] = 0xFFFF;
	// read zeros, write ones
	total_errors = 0;
	address_increment = 0x0001;
    ++offset;
	for (addr_val = 0x0000; addr_val <= 0x7FFF; addr_val+=address_increment) {
		// Check previously written ZEROs
		hram_read( slot, addr_val, hram_rd_dat );		// Read them back
		sprintf (buff, "at Address 0x%04x", addr_val);
		for (i = 0; i <= 7; i++) {						// Check All 8 WORDS
			if (hram_rd_dat[i] != 0) {
                tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 6", hram_rd_dat[i], 0x0000, 0x0000, U_HEX16, buff, slot, channel);
				testPassed = FALSE;
				if (tester->GetModeVarBool (STOP_ON_ERROR))
					return false;
				total_errors++;
				if (total_errors >= MaxErrors) {
					break;
				}
			}
		}
		if (total_errors >= MaxErrors)
			break;
		// Write/Read all 1's Test 
		hram_write( slot, addr_val, hram_wr_dat );		// Write All 8 WORDS
		hram_read( slot, addr_val, hram_rd_dat );		// Read them back
		sprintf (buff, "at Address 0x%04x", addr_val);
		for (i = 0; i <= 7; i++) {						// Check All 8 WORDS
			if (hram_rd_dat[i] != hram_wr_dat[i]) {
                tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQHRAMTest 6", hram_rd_dat[i], hram_wr_dat[i], hram_wr_dat[i], U_HEX16, buff, slot, channel);
				testPassed = FALSE;
				if (tester->GetModeVarBool (STOP_ON_ERROR))
					return false;
				total_errors++;
				if (total_errors >= MaxErrors) {
					break;
				}
			}
		}
		if (total_errors >= MaxErrors)
			break;
	}
	hram_zero( slot, 0, 0x7FFF );				// zero fill all memory
	return testPassed;
}

void hram_write( int slot, unsigned short address, unsigned short data[8] )
{
  unsigned short	i, regnum, write_word, read_word;

	SETDSQREG( dsq, slot, DSQ_HRAM_ADDR, address );
	reg_clearbits( slot, DSQ_CONTROL_2, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD) );
	write_word = DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_TESTMODE;
	reg_setbits( slot, DSQ_CONTROL_2, write_word );
	read_word = GETDSQREG( dsq, slot, DSQ_CONTROL_2 );
	read_word = GETDSQREG( dsq, slot, DSQ_HRAM_ADDR );
	for (i = 0, regnum = DSQ_HRAM_DATA_0; i <= 7; i++, regnum++)
		SETDSQREG( dsq, slot, regnum, data[i] );		// i=7 write strobes HRAM busses
	reg_clearbits( slot, DSQ_CONTROL_2, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD) );
	return;
}	// hram_write

void hram_read( int slot, unsigned short address, unsigned short data[8] )
{
  unsigned short	i, regnum, write_word, read_word;

	reg_clearbits( slot, DSQ_CONTROL_2, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD) );
	SETDSQREG( dsq, slot, DSQ_HRAM_ADDR, address );
	write_word = DSQ_CONTROL_2_HRAM_CPU_RD;
	reg_setbits( slot, DSQ_CONTROL_2, write_word );
	read_word = GETDSQREG( dsq, slot, DSQ_CONTROL_2 );
	read_word = GETDSQREG( dsq, slot, DSQ_HRAM_ADDR );
	for (i = 0, regnum = DSQ_HRAM_DATA_0; i <= 7; i++, regnum++)
		data[i] = GETDSQREG( dsq, slot, regnum );
	reg_clearbits( slot, DSQ_CONTROL_2, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD) );
	return;
}	// hram_read

void hram_zero( int slot, unsigned short start_addr, unsigned short numloc)
{
  int				i;
  unsigned short	addr_val, end_addr,hram_wr_dat[8];

	for (i = 0; i <= 7; i++)
		hram_wr_dat[i] = 0x0000;
	end_addr = start_addr + numloc;
	for (addr_val = start_addr; addr_val <= end_addr; addr_val++)
		hram_write( slot, addr_val, hram_wr_dat );
}	// hram_zero

void reg_clearbits( int slot, int regnum, unsigned short which_bits )
{
  unsigned short	readword, not_bits;

	readword = GETDSQREG(dsq, slot, regnum);
	not_bits = which_bits ^ 0xFFFF;
	readword &= not_bits;
	SETDSQREG( dsq, slot, regnum, readword );
}

void reg_setbits( int slot, int regnum, unsigned short which_bits )
{
  unsigned short	readword;

	readword  = GETDSQREG(dsq, slot, regnum);
	readword |= which_bits;
	SETDSQREG( dsq, slot, regnum, readword );
}	//reg_setbits

