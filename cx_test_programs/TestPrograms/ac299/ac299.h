/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
	
#define MCLK_FREQ		80.0e6
#define MCLK_PERIOD 	1.0 / MCLK_FREQ
#define NUM_SUB_TESTS	7

#define AC299_PATTERN_NAME			"AC299_pattern.do"
//#define AC299_LOGFILE				"_nt\\users\\lists\\AC299\\AC299_log.txt"

//******* setup & hold times, MIN

#define CLK_DELAY_MIN		5.0e-9						// equals longest setup time

#define S1S0_SETUP_MIN		(CLK_DELAY_MIN - 5.0e-9)
#define S1S0_HOLD_MIN		(CLK_DELAY_MIN + 1.0e-9)

#define IO_SETUP_MIN		(CLK_DELAY_MIN - 3.5e-9)
#define IO_HOLD_MIN			(CLK_DELAY_MIN + 1.0e-9)
#define IO_PROPDELAY_MIN	(CLK_DELAY_MIN + 6.0e-9)

#define DS_SETUP_MIN		(CLK_DELAY_MIN - 4.0e-9)
#define DS_HOLD_MIN			(CLK_DELAY_MIN + 1.0e-9)

//***** setup & hold for NOMINAL, add 2ns to MIN

#define CLK_DELAY_NOM		7.0e-9

#define S1S0_SETUP_NOM		(CLK_DELAY_NOM - 7.0e-9)
#define S1S0_HOLD_NOM		(CLK_DELAY_NOM + 3.0e-9)

#define IO_SETUP_NOM		(CLK_DELAY_NOM - 5.5e-9)
#define IO_HOLD_NOM			(CLK_DELAY_NOM + 3.0e-9)
#define IO_PROPDELAY_NOM	(CLK_DELAY_NOM + 8.0e-9)

#define DS_SETUP_NOM		(CLK_DELAY_NOM - 6.0e-9)
#define DS_HOLD_NOM			(CLK_DELAY_NOM + 3.0e-9)


enum ddpParam{NOMINAL, MIN_LIMIT,SLOW};

extern void dtime_delay( double delay_sec );
extern float dtime( float *t );

extern void delaySetup( ddpParam mode );
extern void levelSetup( ddpParam mode );
extern void ddpSetup( ddpParam mode );

extern char icc_test ( void );
extern char pin_sout_pat_test ( void );
extern char sin_pout_pat_test ( void );
extern char pin_sout_dsar_test ( void );
extern char sin_pout_dsar_test ( void );
extern char pmu_test ( void );
extern char tmu_test ( void );
