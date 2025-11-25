/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
extern BOOL CheckDigitalCrossTalk(int g_firstBoardSlot);

// Utilities
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );
extern void dd_init (void);
extern void level_func_setup (void);
extern void delay_func_setup (void);
extern double periods_mclk (const int mclk_periods);
extern void safe_burst( char *label, double maxtime );

extern double		MCLK_FREQ;



#define DIGITAL_CROSSTALK_PATTERN_NAME "digital_crosstalk_pattern.do"
#define CAL_DC_FLAG             false
#define CAL_AC_FLAG             false
#define PATTERN_BURST_TIME_OUT       0.2  // 200ms seconds


#define ALLPINS      "Allpins"
#define AFRPINS      "AFRpins"
#define INPUTS       "Inputs"
#define OUTPUTS      "Outputs"
#define ODD          "Odd"
#define EVEN         "Even"
#define TSET1        "TSET1"
#define TSET2        "TSET2"
#define TSET3        "TSET3"
#define TSET4        "TSET4"
#define TSET5        "TSET5"
#define TSET6        "TSET6"
#define TSET7        "TSET7"
#define TSET8        "TSET8"
#define TSET9        "TSET9"
#define TSET10       "TSET10"
#define TSET11       "TSET11"
#define TSET12       "TSET12"
#define TSET13       "TSET13"
#define TSET14       "TSET14"
#define TSET15       "TSET15"
#define TSET16       "TSET16"

