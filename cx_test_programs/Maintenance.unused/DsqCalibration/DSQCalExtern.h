/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Macro Definitions DpcSys * Dpc::GetDpcBoard(UINT slot)
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));

// Constants
#define MCLOCK_FREQ		100.0e6
#define C0_DIV_1_MHZ	100
#define T0_VIV_10KHZ	100
#define C0_DIV_5		(double)5
#define T0_DIV_4		(double)4

#define C0_T0_DRIVER_DISABLE	(double) C0_DIV_5*T0_DIV_4*5

#define NUM_ITERATIONS			4
#define PATTERN_TIME_OUT		5000					// 5 seconds
#define MAX_xPOINTS_ON_EDGE		1000
#define MAX_yPOINTS_ON_EDGE		500

typedef enum
		{FORWARD = 1,
		BACKWARD = -1}
		EDGE_SEARCH_DIRECTION;

typedef enum
		{CX,
		POKY,
		DMX}
		BACKPLANE;

#define	COMPARE_WINDOW			(10.0 * 1e-9)
#define	COARSE_EDGE_MOVEMENT	(1.0 * 1e-9)
#define	FINE_EDGE_MOVEMENT		((VERNLSBNSEC * (1.0 * 1e-9))/10.0)

#define	CMP_SEARCH_START_VAL		10.0 * 1e-9
#define	CMP_SEARCH_END_VAL			25.0 * 1e-9

#define	DMX_CMP_SEARCH_END_VAL		30.0 * 1e-9

#define DRV_SEARCH_START_VAL		35.0 * 1e-9
#define DRV_SEARCH_START_FALL_VAL	135.0 * 1e-9

#define DMX_DRV_SEARCH_START_VAL		40.0 * 1e-9
#define DMX_DRV_SEARCH_START_FALL_VAL	140.0 * 1e-9

#define	SN_CMP_THRESH_LEVEL			1.08
#define	TDR_CMP_POS_THRESH_LEVEL	0.78
#define	DMX_TDR_CMP_POS_THSH_LEVEL	0.89
#define	TDR_CMP_NEG_THRESH_LEVEL   -0.54

#define ZERO_V				0.0

#define NUM_FAILS			1000

#define EDGE_SEARCH_LIMIT		25
#define DMX_EDGE_SEARCH_LIMIT	30
#define CAL_ERROR_VAL   -1.0
#define NUM_TMU_AVG		50
#define TMU_LO_LIMIT	0.0             // Updated value to have good Cpk. Previous value was 17.5e-9
#define TMU_HI_LIMIT	40.0e-9

#define CMP_START_RAW_LO_LIMIT	0.0     // Updated value to have good Cpk. Previous value was 15e-9
#define CMP_STOP_RAW_LO_LIMIT	CMP_START_RAW_LO_LIMIT
#define CMP_START_RAW_HI_LIMIT	40e-9
#define CMP_STOP_RAW_HI_LIMIT	CMP_START_RAW_HI_LIMIT

#define CMP_START_LO_LIMIT	0.0         // Updated value to have good Cpk. Previous value was 15e-9
#define CMP_STOP_LO_LIMIT	CMP_START_LO_LIMIT
#define CMP_START_HI_LIMIT	40e-9
#define CMP_STOP_HI_LIMIT	CMP_START_HI_LIMIT

#define DRV_START_RAW_LO_LIMIT	0.0     // Updated value to have good Cpk. Previous value was 15e-9
#define DRV_STOP_RAW_LO_LIMIT	DRV_START_RAW_LO_LIMIT
#define DRV_START_RAW_HI_LIMIT	40e-9
#define DRV_STOP_RAW_HI_LIMIT	DRV_START_RAW_HI_LIMIT

#define DRV_START_LO_LIMIT	-8e-9
#define DRV_STOP_LO_LIMIT	DRV_START_LO_LIMIT
#define DRV_START_HI_LIMIT	8e-9
#define DRV_STOP_HI_LIMIT	DRV_START_HI_LIMIT

#define POKY_CORRECTION			4e-9
#define CABLE_LIMIT_CORRECTION	5e-9

// Files Used By Check/Cal/Verify Programs
#define CALAC_PATTERN_NAME	"DSQCal_calac_pattern.do"

// Value provided by TESTSCAPE
#define GetDSQTestCount		"GetDSQTestCount"

// Global Variables

// Functions

// Tests

// Utilities

#define MAX_DPC         10
#define MAX_CHAN        (MAX_DPC * 16)
#define MEASURE_CMP_END_EDGES	FALSE	// Set MEASURE_CMP_END_EDGES to TRUE for debugging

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

#define TSET1        "TSET1"

#define ALLPINS      "Allpins"
