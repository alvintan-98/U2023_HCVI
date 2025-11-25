/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Constants, error code table
#include <Ddp/DdpPinList.h>


// Mode Variables
#define PER_SEMI_SPEC							"per_SEMI_Spec"
#define VERBOSE_MODE							"Verbose_Mode"
#define MAX_NUM_ERRORS							"Max_Num_Errors"
#define PASSIVE_OR_FET_PROBES					"Passive(true)_or_FET(false)_Probes"
#define SKIP_DRIVE_EDGE_PLACEMENT_TEST			"Skip_Drive_Edge_Placement_Test"
#define SKIP_COMPARE_EDGE_CALCULATION_TEST		"Skip_Compare_Edge_Calculation_Test"
#define SKIP_DRIVE_TO_COMPARE_EDGE_PLACEMENT	"Skip_Drive_To_Compare_Edge_Placement"

// Constants, numerical
	#define DDP_AC_VERIFICATION_VERSION_NUMBER	"2.0.0"
	#define INTADDRGPIB		27
//	#define DBLSTARTEDGE	0.0*1e-9
//	#define DBLENDEDGE		50.0*1e-9
	#define ERROR_VAL		-0.001
//	#define	CMP_THRESH_LEVEL			0.6
//	#define	CMP_THRESH_LEVEL			1.2
	#define	SN_CMP_THRESH_LEVEL			1.08
	#define MAX_POINTS_ON_EDGE			500
	#define MCLOCK_FREQ		100.0e6
	#define MCLOCK_PERIOD	1/MCLOCK_FREQ
	#define	SEARCH_START	0
	#define SEARCH_STOP		25
	#define TSET_ADDRESS	0

	#define	COMPARE_WINDOW			(3.0 * 1e-9)
	#define NUM_FAILS       1000.0
	#define	COARSE_EDGE_MOVEMENT	(1.0 * 1e-9)
	#define	DIVIDER					10.0
	#define	FINE_EDGE_MOVEMENT		((VERNLSBNSEC * (1.0 * 1e-9))/DIVIDER)
	#define PATTERN_TIME_OUT			5000					// 5 seconds
	#define MAX_DPC         8
	#define MAX_CHAN        (MAX_DPC * 16)

	#define TEST_FAILED 			0
	#define TEST_PASSED				1
	#define TEST_ABORTED			2
	#define TEST_SKIPPED			3

// #define DRV DLog limits
	#define DRV_LO_LIMIT_RAW	10.0*1e-9
	#define DRV_HI_LIMIT_RAW	25.0*1e-9
	#define DRV_LO_LIMIT_REF   -1.5*1e-9
	#define DRV_HI_LIMIT_REF	1.5*1e-9
	#define DRV_LO_LIMIT_SKEW	0.0*1e-9
	#define DRV_HI_LIMIT_SKEW	3.0*1e-9

// #define CMP DLog limits
	#define CMP_LO_LIMIT_RAW	   -1.0*1e-9
	#define CMP_HI_LIMIT_RAW		1.0*1e-9
	#define CMP_LO_LIMIT_REF	   -3.0*1e-9
	#define CMP_HI_LIMIT_REF		3.0*1e-9
	#define CMP_LO_LIMIT_SKEW		0.0*1e-9
	#define CMP_HI_LIMIT_SKEW		2.0*1e-9

// #define DRV to CMP DLog limits
	#define DRV_CMP_LO_LIMIT_RAW   -2.0*1e-9
	#define DRV_CMP_HI_LIMIT_RAW    2.0*1e-9

	typedef enum {
		Drv_RAW,
	 	Drv_REF,
		Drv_STAT,
	 	Drv_SKEW,
	 	Cmp_RAW,
	 	Cmp_REF,
	 	Cmp_SKEW,
		DrvToCmp_RAW
	} LIMIT_TYPE;

// Constants
	#define TSET1							"TSET1"
	#define ALLPINS							"Allpins"
	#define	VERIFICATION_PATTERN_NAME		"Verification_pattern.do"

	// global variables
	extern	int data_log_number;
	extern	int g_max_channel;
	extern	short test_status;
	extern	int gpib_address;
	extern	int g_num_errors;
	extern	bool g_test_aborted;
	extern	int g_passFlag;
	extern	bool measure_cmp_end_edges;
	extern	double g_tester_path_delay;
	extern	bool use_Offset_DLog;
	extern	int g_DLogNumber;
	extern	double drv_system_mean;
	extern	double drv_system_min;
	extern	double drv_system_max;
	extern	double cmp_system_mean;
	extern	double cmp_system_min;
	extern	double cmp_system_max;


	typedef enum {
	 	Channel_1_T0,
	 	Channel_1,
	 	Channel_2
	} SCOPE_CHANNEL;

	typedef enum {
		EDGE_INCREMENT = 1,
		EDGE_DECREMENT = -1
	} EDGE_INCR_DECR;

	typedef enum {
		DRIVE_PV,
		AC_CAL_LOAD,
		CHAN_JMP
	} DUT_BOARD;

	typedef struct
	{
	  char		DrvMinName[15];
	  double	DrvMinValue;
	  int		DrvMinSlot;
	  int		DrvMinChannel;

	  char		DrvMaxName[15];
	  double	DrvMaxValue;
	  int		DrvMaxSlot;
	  int		DrvMaxChannel;

	  double	DrvMeanValue;

	  char		CmpMinName[15];
	  double	CmpMinValue;
	  int		CmpMinSlot;
	  int		CmpMinChannel;

	  char		CmpMaxName[15];
	  double	CmpMaxValue;
	  int		CmpMaxSlot;
	  int		CmpMaxChannel;

	  double	CmpMeanValue;

	} edge_skew;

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
	} all_delays;           // one set for each channel

	typedef struct
	{
	  double	num_fails_array[MAX_POINTS_ON_EDGE];
	} pts_on_edge;


	extern	all_delays		gDelays[MAX_CHAN];
	extern	edge_skew		edges;
	extern	pts_on_edge		perChan_num_fails_array[MAX_CHAN/2];
	
	typedef enum {
	 		all_passing = 0,
	 		all_failing = 1,
			starting_to_fail = 2
	} PASSING_FAILING;


	typedef enum {
		startRise	= 0,
		startFall	= 1,
		endRise		= 2,
		endFall		= 3
	} EDGE_TRANSITION;

	#define STARTRISE	(1<<0)
	#define STARTFALL	(1<<1)
	#define ENDRISE		(1<<2)
	#define ENDFALL		(1<<3)


	typedef enum {
		rtz_format	= 0,
		rto_format	= 1,
		manc_format	= 2,
		nr_format	= 3
	} FORMAT_TYPE;

	typedef enum {
		_1V = 0,
		_3V = 1,
		_5V = 2
	} AMPLITUDE;

	typedef enum {
		B_Group_drv_and_A_Group_cmp = 0,
		A_Group_drv_and_B_Group_cmp = 1
	} PIN_DIRECTION;

	typedef struct
	{
	  double	transition[4];
	} TRANSITION;
	
	typedef struct
	{
	  TRANSITION	format[4];
	} FORMAT;
	
	typedef struct
	{
	  FORMAT	testCycle[503];
	} TEST_CYCLE;
	
	typedef struct {
	  TEST_CYCLE	voltage_swing[3];
	} VOLTAGE_SWING;

	typedef struct
	{
	  VOLTAGE_SWING		channel[MAX_CHAN];
	} CHANNEL;

// Local Utilities
	extern void dd_init (void);
	extern int Init_AC_Verification (void);
	extern void Init_AC_Verification_arrays (void);
	extern void getTesterPathDelay(void);
	extern int load_board_present (DUT_BOARD load_board);
	extern void delay_func_setup (void);
	extern void level_func_setup (void);
	extern BOOL edge_find( VPinList valid_pin_list, unsigned long num_valid_channels, const double cmp_thresh,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, const char *strCmpPinList, double *found_edge );
	extern BOOL search_start_level_detection(int all_passing_or_failing, const char *strCmpPinList, const char *edge_type);
	extern BOOL edge_detection(VPinList valid_pin_list, unsigned long num_valid_channels, int starting_to_pass_or_fail, const char *strCmpPinList, bool *first_edge_detected, double *fine_search_start_location, bool *all_edges_detected);
	extern BOOL search_stop_level_detection(int all_passing_or_failing, const char *strCmpPinList, const char *edge_type);
	extern BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *strCmpPinList, bool AC_Cmp_Cal_Factors);
	extern int 	DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
	extern BOOL edge_interpolation(unsigned long num_valid_channels, int data_range, pts_on_edge *perChan_num_fails_array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge);
	extern int	Move_Scope_Probe (SCOPE_CHANNEL scope_channel, short DPC_channel);
	extern int	DPCThermtest (int slot, int dlogNumber);
	extern BOOL cal_find_edges_Cmp( const short chan_0base, const char *strCmpPinList, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location );
	extern BOOL find_edge_transitions(unsigned short voltage_swing, unsigned short direction, unsigned int test_cycle, unsigned short format, CHANNEL* edge_Measure);
	extern BOOL Ddp_DrvToCmp_Edge_Placement_Statisics(CHANNEL* edge_Measure);

	extern	int acquire_edge_transitions(int dlogNumber, short channel_to_test, unsigned short voltage_swing, unsigned int test_cycle, unsigned short format, CHANNEL* edge_Measure);
			int process_acquire_status(int acquire_status, short channel_to_test, BOOL *measurement_no_good, double *dblMeasDelay);
	extern	int dlog_edge(short channel_to_test, int dlogNumber, double value, const char* value_name, LIMIT_TYPE value_type);
	extern	int Ddp_Drive_Edge_Placement_Statistics(int dlogNumber, CHANNEL* edge_Measure);
	extern	int Ddp_Compare_Edge_Placement_Statistics( int dlogNumber );
	extern	double Calculate_AC_Cmp_Skew ( int channel_to_test, bool system );

// External Tests
	extern	int Ddp_Drive_Edge_Placement(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure_drv);
	extern	int Ddp_Compare_Edge_Placement(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure);
	extern	int Ddp_Compare_Edge_Calculation(int dlogNumber, CHANNEL* edge_Measure_drv, CHANNEL* edge_Measure_drvtocmp, CHANNEL* edge_Measure_cmp);
	extern	int Ddp_Drive_Input_To_Compare_Output_Accuracy(int dlogNumber, CHANNEL* edge_Measure_drvtocmp);

	#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
	#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
