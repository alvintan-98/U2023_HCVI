/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// Constants, numerical
	#define AC_BRD_VERIFICATION_VERSION_NUMBER	"1.0.0"
	#define INTADDRGPIB		27
	#define HP53131_GPIB	3
	#define	SLOT_11			11
	#define DBLTIMEBASE		2.0*1e-9  // use if record length set to 2500
	#define MCLOCK_FREQ		100.0*1e+6
	#define MAX_DPC         10
	#define NUM_SWINGS		3
	#define MAX_CHAN        (MAX_DPC * 16)
	#define FACTORY_MODE_CORRECTION 0.05	// 5%
	#define TEST_SKIPPED	3
	#define TEST_ABORTED	2
	#define TEST_PASSED		1
	#define TEST_FAILED 	0
// Constants, Test Limits
	#define UN_CAL_RISE_LO_LIMIT   20.0*1e-9
	#define UN_CAL_RISE_HI_LIMIT   30.0*1e-9
	#define UN_CAL_FALL_LO_LIMIT   20.0*1e-9
	#define UN_CAL_FALL_HI_LIMIT   30.0*1e-9
	#define UN_CAL_POS_WIDTH_LO_LIMIT   20.0*1e-9
	#define UN_CAL_POS_WIDTH_HI_LIMIT   30.0*1e-9
	#define UN_CAL_NEG_WIDTH_LO_LIMIT   20.0*1e-9
	#define UN_CAL_NEG_WIDTH_HI_LIMIT   30.0*1e-9

	#define NPW_ERROR_LIMIT			 2.0*1e-9

	#define RISE_LO_LIMIT_1			 1.6*1e-9
	#define RISE_HI_LIMIT_1			 3.7*1e-9
	#define FALL_LO_LIMIT_1			 1.6*1e-9
	#define FALL_HI_LIMIT_1			 3.7*1e-9

	#define RISE_LO_LIMIT_3			 0.6*1e-9		// was 2.7
	#define RISE_HI_LIMIT_3			 2.3*1e-9		// was 4.8
	#define FALL_LO_LIMIT_3			 0.6*1e-9		// was 2.7
	#define FALL_HI_LIMIT_3			 2.3*1e-9		// was 4.8

	#define RISE_LO_LIMIT_5			 1.0*1e-9		// was 3.2
	#define RISE_HI_LIMIT_5			 2.8*1e-9		// was 6.3
	#define FALL_LO_LIMIT_5			 1.0*1e-9		// was 3.2
	#define FALL_HI_LIMIT_5			 2.8*1e-9		// was 6.3

	#define PULSE_WIDTH_LIMIT_1		7.0*1e-9
	#define PULSE_WIDTH_LIMIT_3		8.0*1e-9
	#define PULSE_WIDTH_LIMIT_5		9.0*1e-9

	#define	PULSE_WIDTH_START		10.0*1e-9
// Constants, alpha
	#define TSET1					"TSET1"
	#define ALLPINS					"Allpins"
	#define	DPC_WAVESHAPE_PATTERN_TEST_NAME		"DPC_waveshape_pattern_test.do"

// Constants, error code table
	#define	intBurstTimeOutErr	15
	#define	intAcquireErr		16
	#define	intNoSigDetect		20
	#define CAL_ERROR_VAL   -0.001

// Mode Variables for test control
	#define FACTORY_TEST_MODE	"FactoryTestMode"
	#define VERBOSE_MODE		"VerboseMode"
	#define MASTER_CLOCK_FREQ	"Master_Clock_Freq"
	#define STOP_ON_ERROR		"StopOnError"
	#define MAX_ERRORS			"MaxErrors"
	#define SKIP_WAVESHAPE_TEST	"Skip_Waveshape_Test"
	#define	TMU_AVERAGE_NUM		"TMU_Average_Num"

// Global Struct'ss & Typedef's
	struct TESTCONTROL {
		char		   *f_name;						// Test name
		int 			dlogNumber; 				// DataLog test number
		int (*test)(int slot, int data_log_number); // Test (pointer) to invoke
	};


	typedef enum {
		POS_PULSE_WIDTH, 
		NEG_PULSE_WIDTH,
		RISE_TIME,
		FALL_TIME,
	} dpc_measurements;

	typedef enum {
		one_volt, 
		three_volt,
		five_volt
	} voltage_swing;

	typedef struct
	{
	  double    PosNarrowPulseWidth[NUM_SWINGS];
	  double    NegNarrowPulseWidth[NUM_SWINGS];
	  double    RiseTime[NUM_SWINGS];
	  double    FallTime[NUM_SWINGS];
	  double    Overshoot[NUM_SWINGS];
	  double    Undershoot[NUM_SWINGS];
	} all_waveshapes;           // one set for each channel

// global variables
	extern int	dlogNumber;
	extern int	g_maxChannel;
	extern int	g_maxErrors;
	extern all_waveshapes	gWaveShapes[MAX_CHAN];

// Local Utilities
	extern void dd_init (void);
	extern void delay_func_setup (void);
	extern void level_func_setup (void);
	extern int	DPCThermtest (int slot, int dlogNumber);
//	extern bool HP53132A_Init ( void );
//	extern void HP53132A_NPW_Setup( void );
//	extern void HP53132A_PPW_Setup( void );
//	extern void HP53132A_Freq_Setup( void );
//	extern void HP53132A_Read_Mean( double *result);
//	extern void HP53132A_Read( double *result );


// External Tests
	extern	int DPC_Driver_Waveshape(int slot, int dlogNumber);
