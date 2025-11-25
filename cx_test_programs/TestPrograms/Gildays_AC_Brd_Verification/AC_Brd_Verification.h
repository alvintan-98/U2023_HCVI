/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#define AC_BRD_VERIFICATION_VERSION_NUMBER	"1.0.0"
//#define DBLSTARTEDGE	((1*(16.0 / 76)) * 1e-9)
#define DBLSTARTEDGE	0.0*1e-9
//#define DBLSTARTEDGE	6.0*1e-9
#define DBLENDEDGE		50.0*1e-9
#define DBLTIMEBASE		2.0*1e-9  // use if record length set to 2500
//#define DBLTIMEBASE		5.0*1e-9
#define INTADDRGPIB		27
#define	SLOT_10			10
#define	SLOT_11			11
#define jumper			2.3*1e-9  //delay of 12 inch length of unshielded jumper wire & built-in delay
//#define jumper			1.55*1e-9  //delay of 12 inch length of unshielded jumper wire & built-in delay
//#define jumper			3.09*1e-9  //delay of 12 inch length of unshielded jumper wire & built-in delay
//#define jumper			1.6*1e-9  //delay of 12 inch length of unshielded jumper wire
#define REG_POINTS_ON_EDGE		120
#define POINTS_ON_EDGE			60
#define CMP_COARSE_START		0.6
#define STOP_EDGE_DELAY_INCR	(10.0 * 1e-9)
#define VERNIER_LSB_VALUE		((16.0 / 76) * 1e-9)
#define MAX_NUM_FAIL_TRIALS		10
#define PATTERN_TIME_OUT		5000				// 5 seconds

// Flags
#define APPLY_AC_CAL_FACTORS	"Apply_AC_Cal_Factors"
#define APPLY_LOGIC_ANALYZER_OFFSETS "Apply_Logic_Analyzer_Offsets"

//error code table
#define	intBurstTimeOutErr 15
#define	intAcquireErr 16
#define	intNoSigDetect 20

typedef enum {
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

#define	SN_CMP_THRESH_LEVEL			1.08
#define MAX_xPOINTS_ON_EDGE		800
#define MAX_yPOINTS_ON_EDGE		400
typedef enum
		{FORWARD = 1,
		BACKWARD = -1}
		EDGE_SEARCH_DIRECTION;
#define	COMPARE_WINDOW			(10.0 * 1e-9)
#define	COARSE_EDGE_MOVEMENT	(1.0 * 1e-9)
#define	FINE_EDGE_MOVEMENT		((VERNLSBNSEC * (1.0 * 1e-9))/10.0)


