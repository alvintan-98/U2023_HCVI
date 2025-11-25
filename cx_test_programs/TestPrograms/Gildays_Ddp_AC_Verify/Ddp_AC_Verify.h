/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */

// Constants, numerical
	#define DDP_AC_VERIFY_VERSION_NUMBER	"1.0.0"
	#define DBLSTARTEDGE	0.0*1e-9
	#define DBLENDEDGE		50.0*1e-9
	#define DBLTIMEBASE		5.0*1e-9  // use if record length set to 1000
	//#define DBLTIMEBASE		2.0*1e-9  // use if record length set to 2500
	#define INTADDRGPIB		27
	#define	SLOT_11			11
	#define jumper			1.55*1e-9  //delay of 12 inch length of unshielded jumper wire & built-in delay
	//#define jumper			3.09*1e-9		//delay of 12 inch length of unshielded jumper wire & built-in delay
	//#define jumper			1.6*1e-9		//delay of 12 inch length of unshielded jumper wire
	#define MCLOCK_FREQ		100.0e6
	#define NUM_VERNIERS    4
	#define NUM_FAILS       100
	#define CAL_ERROR_VAL   -0.001
	#define MAX_DPC         10
	#define MAX_CHAN        (MAX_DPC * 16)
	#define TEST_SKIPPED			3
	#define TEST_ABORTED			2
	#define TEST_PASSED				1
	#define TEST_FAILED 			0
	// #define DRV DLog limits
	#define DRV_LO_LIMIT_RAW_CAL	10.0*1e-9
	#define DRV_HI_LIMIT_RAW_CAL	21.0*1e-9
	#define DRV_LO_LIMIT_RAW		17.0*1e-9
	#define DRV_HI_LIMIT_RAW		21.0*1e-9
	#define DRV_LO_LIMIT_SKEW_CAL	0.0*1e-9
	#define DRV_HI_LIMIT_SKEW_CAL	2.0*1e-9
	#define DRV_LO_LIMIT_SKEW		0.0*1e-9
	#define DRV_HI_LIMIT_SKEW		4.0*1e-9
	#define DRV_LO_LIMIT_REF_CAL   -1.0*1e-9
	#define DRV_HI_LIMIT_REF_CAL	1.0*1e-9
	#define DRV_LO_LIMIT_REF	   -4.0*1e-9
	#define DRV_HI_LIMIT_REF		0.0*1e-9
	// #define CMP DLog limits
	#define CMP_LO_LIMIT_RAW_CAL   -3.0*1e-9
	#define CMP_HI_LIMIT_RAW_CAL	3.0*1e-9
	#define CMP_LO_LIMIT_RAW		21.0*1e-9
	#define CMP_HI_LIMIT_RAW		25.0*1e-9
	#define CMP_LO_LIMIT_SKEW_CAL	0.0*1e-9
	#define CMP_HI_LIMIT_SKEW_CAL	3.0*1e-9
	#define CMP_LO_LIMIT_SKEW		0.0*1e-9
	#define CMP_HI_LIMIT_SKEW		4.0*1e-9
	#define CMP_LO_LIMIT_REF_CAL   -3.0*1e-9
	#define CMP_HI_LIMIT_REF_CAL	3.0*1e-9
	#define CMP_LO_LIMIT_REF		20.0*1e-9
	#define CMP_HI_LIMIT_REF		24.0*1e-9
	// #define NPW DLog limits
	#define NPW_LO_LIMIT_CAL		3.0*1e-9
	#define NPW_HI_LIMIT_CAL		10.0*1e-9
	#define NPW_LO_LIMIT			3.0*1e-9
	#define NPW_HI_LIMIT			10.0*1e-9

	#define dblNPW_Error_Limit		1.0*1e-9

#define	SN_CMP_THRESH_LEVEL			1.08
#define PATTERN_TIME_OUT			5000					// 5 seconds
#define MAX_xPOINTS_ON_EDGE			400
#define MAX_yPOINTS_ON_EDGE			200

typedef enum
		{FORWARD = 1,
		BACKWARD = -1}
		EDGE_SEARCH_DIRECTION;

#define	COMPARE_WINDOW			(10.0 * 1e-9)
#define	COARSE_EDGE_MOVEMENT	(1.0 * 1e-9)
#define	FINE_EDGE_MOVEMENT		((VERNLSBNSEC * (1.0 * 1e-9))/10.0)


// Macro Definitions DpcSys * Dpc::GetDpcBoard(UINT slot)
//#define GETDPCREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
//#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
//#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
//#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
//#define GETDSQADDR(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetRegAddr ((address));






// Constants, alpha
	#define TSET1					"TSET1"
	#define ALLPINS					"Allpins"
	#define	VERIFY_PATTERN_NAME		"Verify_pattern.do"
//"C:\TestScape\TestPrograms\Ddp_AC_Verify\calac_pattern.do"

// Constants, error code table
	#define	intBurstTimeOutErr	15
	#define	intAcquireErr		16
	#define	intNoSigDetect		20

// Flags
	#define APPLY_AC_CAL_FACTORS	"Apply_AC_Cal_Factors"

// Macro's
	#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));

// Global Struct'ss & Typedef's
	struct TESTCONTROL {
		char		   *f_name;						// Test name
		int 			dlogNumber; 				// DataLog test number
		int (*test)(int data_log_number, short channel_to_test); // Test (pointer) to invoke
	};

	typedef enum {
	 		Channel_1_T0,
	 		Channel_1,
	 		Channel_2,
	 		Jumper_1,
			Jumper_2
	} PROBE_SIGNAL;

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
	  double    PosNarrowPulseWidth;
	  double    NegNarrowPulseWidth;
	  double    RiseTime;
	  double    FallTime;
	  double    Overshoot;
	  double    Undershoot;

	} all_waveshapes;           // one set for each channel

// global variables
	extern int	dlogNumber;
	extern int	g_passFlag;
	extern int	g_max_channel;
	extern int	DSQSlot;


// Local Utilities
	extern BOOL skip_all_level2_tests (void);
	extern BOOL skip_all_level1_tests (void);
	extern int init_scope_and_find_load_board (void);
	extern void dd_init (void);
	extern void delay_func_setup (void);
	extern void level_func_setup (void);
	extern int Init_AC_Verify (void);
	extern void Init_AC_Verify_arrays (void);
	extern void Align_To_Channel1(void);
//	extern void Align_To_Slowest_Drv_Edge(void);
	extern void Summary_Math(void);
	extern void DataLog_The_Results(void);
	extern BOOL cal_find_edges_Cmp( const short chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location );
	extern BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, double *found_edge );
	extern BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool use_Cmp_Cal_Factors);
	extern BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge);
	extern int	Move_Channel_Probe (PROBE_SIGNAL Scope_Channel, short Channel);
	extern int	DPCThermtest (int slot, int dlogNumber);
	extern int 	DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
	extern double Calculate_AC_Drv_Skew (void);
	extern double Calculate_AC_Cmp_Skew (void);
	extern edge_skew		edges;
	extern all_delays		gDelays[MAX_CHAN];
	extern all_waveshapes	gWaveShapes[MAX_CHAN];


// External Tests
	extern	int Ddp_Drive_Edge_Placement(int dlogNumber, short channel_to_test);
	extern	int Ddp_Driver_WaveShape(int dlogNumber, short channel_to_test);
	extern	int Ddp_Compare_Edge_Placement(int dlogNumber, short channel_to_test);
