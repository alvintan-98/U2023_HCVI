#ifndef DSQEXTERN_H
#define DSQEXTERN_H

/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

// Macro Definitions DpcSys * Dpc::GetDpcBoard(UINT slot)
#define GETDPCREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
#define GETDSQADDR(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetRegAddr ((address));
#define GETDSQMEMREG(board,slot,address,preread) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address),(preread));

// Constants
#define SEQ_BOARD_ID	0x00C2
#define LATEST_SEQ_FPGA_REVISION	0x0002
#define LATEST_BI_FPGA_REVISION		0x0001
#define TEST_SUCCESS	TRUE
#define TEST_FAILED		FALSE
#define MCLOCK_FREQ		100.0e6
#define MCLOCK_FREQ_LO	75.0e6
#define FRAM			1
#define MRAM			2
#define LAST_LVM_ADDR	0x0000FFF8

#define CAL_COARSE_ONLY
#define NUM_VERNIERS    4
#define NUM_FAILS       100
#define CAL_ERROR_VAL   -0.001
#define	ERROR_1PPM_LO	-10.0
#define ERROR_1PPM_HI	10.0
#define NUM_FAILS_TMU   2

// Files Used By Check/Cal/Verify Programs
#define SEQ_PATTERN_NAME	"SeqPattern.do"
#define SEQ_PATTERN2_NAME	"SeqPattern2.do"
#define BIG_PATTERN_NAME	"bigPattern.do"
#define CALAC_PATTERN_NAME	"calac_pattern.do"
#define TMU_PATTERN_FILE	"tmu_pattern.do"

// Value provided by TESTSCAPE
#define GetDSQTestCount 	"GetDSQTestCount"

// Flags
#define FACTORY_TEST_MODE		"FactoryTestMode"
#define SYSTEM_TEST				"SystemTestMode"
#define VERBOSE_MODE			"VerboseMode"
#define STOP_ON_ERROR			"StopOnError"
#define SKIP_MEMORY_TEST		"SkipMemoryTest"
#define SKIP_TMU_TEST		    "SkipTMUTest"
#define ERROR_HANDLER_ON		"OnErrorHandler"
#define DSQ_STAND_ALONE_MODE	"DSQStandAlone"
#define LONGHRAMTEST			"LongHRAMTest"
#define LONGFRAMTEST			"LongFRAMTest"

// Global Variables

extern int				MaxErrors;
extern unsigned short	Dsq_FPGA_Rev_Number;
extern unsigned short	Dsq_SEQ_FPGA_Rev_Number;
extern BOOL				g_passFlag;

// Functions
extern CCV_STATE CheckDSQ(int slot);

// Tests return true on pass, false on fail
extern BOOL DSQChkBoardIDTest ( int slot );
extern BOOL DSQChkEEPROMTest ( int slot );
extern BOOL DSQChkThermometerTest ( int slot );
extern BOOL DSQChkMCLKRegTest ( int slot );
extern BOOL DSQChkRegTest ( int slot );
extern BOOL DSQChkFRAMTest ( int slot );
extern BOOL DSQChkMRAMTest ( int slot );
extern BOOL DSQChkLVMTest ( int slot );
extern BOOL DSQChkHRAMTest ( int slot );
extern BOOL DSQChkPatternTest ( int slot );
extern BOOL DSQChkRoughClockTest ( int slot );
extern BOOL DSQChkMCLKCounterTest ( int slot );
extern BOOL DSQChkClocksCounterTest ( int slot );
extern BOOL DSQChkWGENDigTest (int slot );
extern BOOL DSQChkTMUTest ( int slot );
extern BOOL DSQChkSyncBusTest (int slot);

// Utilities
extern "C" TESTAPP_API CCV_STATE InitializeDSQChecker ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkBoardIDTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkEEPROMTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkThermometerTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkMCLKRegTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkRegTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkFRAMTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkMRAMTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkLVMTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkHRAMTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkPatternTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkRoughClockTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkMCLKCounterTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkClocksCounterTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkWGENDigTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkTMUTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkSyncBusTest ( void );
extern "C" TESTAPP_API CCV_STATE DSQChkDUTIOTest ( void );
extern "C" TESTAPP_API CCV_STATE FinishDSQChecker( void );


extern void init_vars(void);
extern BOOL sram_wr_check( int offset, int test_nbr, int slot, int which_ram, unsigned address, unsigned short data_word );
extern void lvm_write( int slot, int address, int data[8] );
extern BOOL lvm_read( int slot, int address, int data[8] );
extern void hram_read( int slot, unsigned short address, unsigned short data[8] );
extern void hram_write( int slot, unsigned short address, unsigned short data[8] );
extern void hram_zero( int slot, unsigned short start_addr, unsigned short numloc);
extern void reg_clearbits( int slot, int regnum, unsigned short which_bits );
extern void reg_setbits( int slot, int regnum, unsigned short which_bits );
extern BOOL safe_burst( int slot, const char *label, double maxtime, bool terminate = true );
extern void DSQ_Display_Setup ( void );

extern	unsigned short		Dsq_FPGA_Rev_Number;
extern	unsigned short		Dsq_SEQ_FPGA_Rev_Number;
extern	int 				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
extern	StiDpcBoard					dpcBoard;

#endif //DSQEXTERN_H

