/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#define FEDEX_CHARACTERIZATION_VERSION_NUMBER	"1.0.0"
//DBLSTARTEDGE is the time which all drivers fire their start edge
	#define DBLSTARTEDGE	0.0*1e-9
//DBLENDEDGE is the time which all drivers fire their end edge
	#define DBLENDEDGE		100.0*1e-9
#define	SLOT_10			10
#define	SLOT_11			11
#define REG_POINTS_ON_EDGE		400
#define POINTS_ON_EDGE			200
#define MAX_NUM_FAIL_TRIALS		1

// Flags
#define APPLY_AC_CAL_FACTORS	"Apply_AC_Cal_Factors"

typedef struct
{
  double    CmpStartRise;
  double    CmpStartFall;
  double    CmpEndRise;
  double    CmpEndFall;

} all_delays;	// one set for each channel

#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
#define MCLOCK_FREQ		100e6

#define TSET1        "TSET1"
#define ALLPINS      "Allpins"
#define NUM_FAILS       1000
#define CAL_ERROR_VAL   -0.001
#define FEDEX_CHARACTERIZATION_PATTERN_NAME	"Fedex_pattern.do"
#define MAX_CHAN        16


typedef enum	{FORWARD = 1,
				BACKWARD = -1}
				EDGE_SEARCH_DIRECTION;

//The SN_CMP_THRESH_LEVEL is the comparator threshold during a SuperNode(SN) measurement. The 15 drivers which combine to form the SN
//are set to a Voh = 2.4V. The comparator threshold is set to 50%(1.2V) minus 10% due to a 5 ohm
//resistance in the receiver path.

#define			SN_CMP_THRESH_LEVEL		1.08

#define			COARSE_EDGE_MOVEMENT	(1.0 * 1e-9)
#define			FINE_EDGE_MOVEMENT		((VERNLSBNSEC * (1.0 * 1e-9))/10.0)
#define			COMPARE_WINDOW			(10.0 * 1e-9)
#define			PATTERN_TIME_OUT		5000	// 5 seconds

