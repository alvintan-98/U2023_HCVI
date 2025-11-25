// Constants, numerical
	#define AC_BRD_VERIFICATION_VERSION_NUMBER	"1.0.0"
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

	#define RISE_LO_LIMIT_3			 2.7*1e-9
	#define RISE_HI_LIMIT_3			 4.8*1e-9
	#define FALL_LO_LIMIT_3			 2.7*1e-9
	#define FALL_HI_LIMIT_3			 4.8*1e-9

	#define RISE_LO_LIMIT_5			 3.2*1e-9
	#define RISE_HI_LIMIT_5			 6.3*1e-9
	#define FALL_LO_LIMIT_5			 3.2*1e-9
	#define FALL_HI_LIMIT_5			 6.3*1e-9

	#define PULSE_WIDTH_LIMIT_1		7.0*1e-9
	#define PULSE_WIDTH_LIMIT_3		8.0*1e-9
	#define PULSE_WIDTH_LIMIT_5		9.0*1e-9

	#define	PULSE_WIDTH_START		10.0*1e-9
// Constants, alpha
	#define TSET1					"TSET1"
	#define ALLPINS					"Allpins"
	#define	TMU_REPEATABILITY_PATTERN_NAME		"tmu_repeatability_pattern_test.do"

// Mode Variables for test control
	#define FACTORY_TEST_MODE	"FactoryTestMode"
	#define MASTER_CLOCK_FREQ	"Master_Clock_Freq"
	#define MAX_ERRORS			"MaxErrors"
	#define SKIP_TMU_REPEATABILITY_TEST	"Skip_TMU_Repeatability_Test"

// Global Struct'ss & Typedef's
	struct TESTCONTROL {
		char		   *f_name;						// Test name
		int 			dlogNumber; 				// DataLog test number
		int (*test)(int data_log_number); // Test (pointer) to invoke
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

// External Tests
	extern	int TMU_Repeatability_Measurements(int dlogNumber);
