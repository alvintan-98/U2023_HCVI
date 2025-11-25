/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Macro Definitions DpcSys * Dpc::GetDpcBoard(UINT slot)
#define GETDPCREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
#define GETDSQADDR(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetRegAddr ((address));

// Constants
#define SEQ_BOARD_ID	0x00C2
#define TEST_SKIPPED	3
#define TEST_SUCCESS	1
#define TEST_FAILED		-1
#define MCLOCK_FREQ		100e6
#define MCLOCK_FREQ_LO	75e6
#define C0_DIV_1_MHZ	100
#define T0_VIV_10KHZ	100
#define FRAM			1
#define MRAM			2
#define LAST_LVM_ADDR	0x0000FFF8

#define CAL_COARSE_ONLY
#define NUM_VERNIERS    4
#define NUM_FAILS       1000
#define CAL_ERROR_VAL   -0.001
#define NUM_TMU_AVG		10
#define TMU_LO_LIMIT	2e-8
#define TMU_HI_LIMIT	4e-8

// Files Used By Check/Cal/Verify Programs
#define CHECKER_LOG_FILE	"DSQ_Test_Log.txt"
#define SEQ_PATTERN_NAME	"SeqPattern.do"
#define SEQ_PATTERN2_NAME	"SeqPattern2.do"
#define BIG_PATTERN_NAME	"bigPattern.do"
#define CALAC_PATTERN_NAME	"calac_pattern.do"
#define TMU_PATTERN_FILE	"tmu_pattern.do"

// Flags
#define FACTORY_TEST_MODE    "FactoryTestMod"
#define VERBOSE_MODE         "VerboseMode"
#define SKIP_TMU_TEST        "SkipTMUTest"
#define SKIP_DSQ_TEST        "SkipDSQTest"
#define STOP_ON_ERROR        "StopOnError"

// Value provided by TESTSCAPE
#define GetDSQTestCount		"GetDSQTestCount"

struct CHKFUN {
     char           *f_name;
     unsigned short flags;                  // Local control flags
     int (*func)(int slot, int test_num);   // Function (pointer) to invoke
 };

// Global Variables
extern int	MaxErrors;
// Functions
extern BOOL CheckDSQ(int slot);
// Tests
extern int DSQBoardIDTtest ( int slot, int test_num );
extern int DSQEEPROMTest ( int slot, int test_num );
extern int DSQThermometerTest ( int slot, int test_num );
extern int DSQMCLKRegTest ( int slot, int test_num );
extern int DSQRegTest ( int slot, int test_num );
extern int DSQFRAMTest ( int slot, int test_num );
extern int DSQMRAMTest ( int slot, int test_num );
extern int DSQLVMTest ( int slot, int test_num );
extern int DSQHRAMTest ( int slot, int test_num );
extern int DSQPatternTest ( int slot, int test_num );
extern int DSQRoughClockTest ( int slot, int test_num );
extern int DSQMCLKCounterTest ( int slot, int test_num );
extern int DSQClocksCounterTest ( int slot, int test_num );
extern int DSQWGENDigTest (int slot, int test_num );
extern int DSQTMUTest ( int slot, int test_num );
extern int DSQSyncBusTest (int slot, int test_num);
// Utilities
extern void init_vars(void);
extern bool sram_wr_check( int slot, int which_ram, unsigned address, unsigned short data_word );
extern bool lvm_write( int slot, unsigned long address, unsigned long data[8] );
extern bool lvm_read( int slot, unsigned long address, unsigned long data[8] );
extern void hram_read( int slot, unsigned short address, unsigned short data[8] );
extern void hram_write( int slot, unsigned short address, unsigned short data[8] );
extern void hram_zero( int slot, unsigned short start_addr, unsigned short numloc);
extern void reg_clearbits( int slot, int regnum, unsigned short which_bits );
extern void reg_setbits( int slot, int regnum, unsigned short which_bits );
extern bool safe_burst( int slot, char *label, double maxtime, bool terminate = true );

// System
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );


#define MAX_DPC         10
#define MAX_CHAN        (MAX_DPC * 16)

typedef struct
{
  double    DrvStartRise;
  double    DrvStartFall;
  double    DrvEndRise;
  double    DrvEndFall;
  double    DrvEnable;
  double    DrvDisable;
  double    CmpStartRise;
  double    CmpStartFall;
  double    CmpEndRise;
  double    CmpEndFall;

  double    DrvStartRise2;      // 2nd set only used by odd channels (zero-base)
  double    DrvStartFall2;
  double    DrvEndRise2;
  double    DrvEndFall2;
  double    DrvEnable2;
  double    DrvDisable2;
  double    CmpStart2;
  double    CmpEnd2;

} all_delays;           // one set for each channel

typedef struct
{
  double    RiseTime;
  double    FallTime;
} all_edge_rates;           // one set for each channel

#define TSET1        "TSET1"
#define TSET2        "TSET2"

#define ALLPINS      "Allpins"

#define MASTER_CLOCK_FREQ	"Master_Clock_Freq"
#define CAL_DC_FLAG             false
#define CAL_AC_FLAG             false
#define INPUTS       "Inputs"
#define OUTPUTS      "Outputs"

extern char    *gTsetNames[16];
extern char    *gChanNames[81];
extern bool cal_safe_burst( int slot, char *label, double maxtime );


