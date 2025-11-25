/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

// GLOBALs

unsigned short		Dsq_FPGA_Rev_Number;
unsigned short		Dsq_SEQ_FPGA_Rev_Number;
int 				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
BOOL				g_passFlag;
//DpcSys				*pDPC[ACTUAL_TESTHEAD_SLOTS];
StiDpcBoard			dpcBoard;
BOOL				isCCV = FALSE;

extern "C" {
typedef struct {
	const char			*f_name;
	int				TestNum;
    unsigned short	flags;						// Local control flags
	CCV_STATE (*func)( void );		// Function (pointer) to invoke
} CHKFUN;
}

static const CHKFUN dsq_check_array[] =        // Function Name, Test Number, Flag, Function Pointer
{
	{"InitializeDSQChecker",   0, 0, InitializeDSQChecker},
	{"DSQBoardIDTest",      1000, 0, DSQChkBoardIDTest},
	{"DSQEEPROMTest",       2000, 0, DSQChkEEPROMTest},
	{"DSQThermometerTest",  3000, 0, DSQChkThermometerTest},
	{"DSQMCLKRegTest",      4000, 0, DSQChkMCLKRegTest},
	{"DSQRegTest",		    5000, 0, DSQChkRegTest},
	{"DSQSyncBusTest",      7000, 0, DSQChkSyncBusTest},
	{"DSQMCLKCounterTest",  8000, 0, DSQChkMCLKCounterTest},
	{"DSQFRAMTest",         9000, 0, DSQChkFRAMTest},
	{"DSQMRAMTest",         10000,0, DSQChkMRAMTest},
	{"DSQLVMTest",          11000,0, DSQChkLVMTest},
	{"DSQHRAMTest",         12000,0, DSQChkHRAMTest},
	{"DSQPatternTest",      13000,0, DSQChkPatternTest},
	{"DSQTMUTest",          14000,0, DSQChkTMUTest},
	{"DSQDUTIOTest",        15000,0, DSQChkDUTIOTest},
//	{"DSQRoughClockTest",   1400, 0, DSQChkRoughClockTest},
//	{"DSQClocksCounterTest",1500, 0, DSQChkClocksCounterTest},
//	{"DSQWGENDigTest",      1600, 0, DSQChkWGENDigTest},
	{"Finish_DSQ_Checker",	0,	  0, FinishDSQChecker},
	{0,0,0,0}
}; // End of function array

CCV_STATE CheckDSQ(int slot)
{
	CCV_STATE  ccv_status = CCV_PASSED;

	isCCV = TRUE;
	// "Control Loop"
	for (int i = 0; dsq_check_array[i].f_name; i++)
	{
		g_passFlag = true;
		(*dsq_check_array[i].func)();
		if (!g_passFlag)
			ccv_status = CCV_FAILED; 
	}
	isCCV = FALSE;
	return ccv_status;
}
// Tests

void init_vars(void)
{
}

BOOL sram_wr_check( int offset, int test_nbr, int slot, int which_ram, unsigned address, unsigned short data_word )
{
  char				buff[128];
  char				testname[128];
  unsigned short    reading;
  BOOL              testPassed = true;
  int channel = 0;

    SETDSQREG( dsq, slot, DSQ_SVM_CR, address );
    if (which_ram == FRAM) {
		sprintf (testname,"DSQFRAMTest %d", test_nbr);
		sprintf (buff,"at Address 0x%04x", address);
        SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, data_word );
        SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
        reading = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
    }
    else {
		sprintf (testname,"DSQMRAMTest %d", test_nbr);
		sprintf (buff,"at Address 0x%04x", address);
        SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, data_word );
        SETDSQREG( dsq, slot, DSQ_SBI_LCR, DSQ_SBI_CR_SVM_WRITE_ALL );
        reading = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
    }

	testPassed = tester->DLog (abs(DSQCK_AUTONUM) * offset, testname, reading, data_word, data_word, U_HEX32, buff, slot, channel);
	return testPassed;
}

