/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "resource.h"

// Variables
extern UINT		g_firstBoardSlot;
extern UINT		g_firstDsqBoard;
extern bool     g_loadboard_and_power_ok;

extern BOOL		multiplex;
extern int 		DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
extern int		dlogNumber;
extern BOOL		poky;
extern double	cmp_start_lo_limit,cmp_start_hi_limit,cmp_stop_lo_limit,cmp_stop_hi_limit;
extern double	cmp_start_raw_lo_limit,cmp_start_raw_hi_limit,cmp_stop_raw_lo_limit,cmp_stop_raw_hi_limit;
extern double	drv_start_lo_limit,drv_start_hi_limit,drv_stop_lo_limit,drv_stop_hi_limit;
extern double	drv_start_raw_lo_limit,drv_start_raw_hi_limit,drv_stop_raw_lo_limit,drv_stop_raw_hi_limit;
extern double	rise_rise_lim,fall_fall_lim,rise_fall_lim;
extern double	fall_rise_lim,pos_pw_lim,neg_pw_lim,jitter_lim,freq_acc_lim,freq_ppm_lim;

extern DpcSys	*pDPC[ACTUAL_TESTHEAD_SLOTS];

// Functions
extern  bool VerifyDSQ (int slot);
extern  bool VerifyAC  (int slot);
extern  bool VerifyTMU (int slot);

extern	BOOL DSQ_AC_Test_init (int slot);
extern	bool Test_1 ( BOOL Rise_Fall );
extern	bool Test_2 ( BOOL Rise_Fall );
extern	bool Test_3 ( BOOL Rise_Fall );
extern	bool Test_4 ( BOOL Rise_Fall );
extern	bool Test_5 ( BOOL Rise_Fall );
extern	bool Test_6 ( BOOL Rise_Fall );
extern	bool Test_7 ( BOOL Rise_Fall );
extern	bool Test_8 ( BOOL Rise_Fall );

// Added check for DSQ Cal PASSED due to latest changes in DPC cal status
// May 2004 Fixed CXd logic busted in adaptation to CXe
// April 08, 2003 Adapted for DMX Backplane
#define DSQ_VER_VERSION_NUMBER	__DATE__

#define DSQ_VERIFY_PATTERN_NAME "DSQVerify_pattern.do"
#define TMU_VERIFY_PATTERN_NAME "TMUVerify_pattern.do"
#define FACTORY_TEST_MODE		"FactoryTestMode"
#define VERBOSE_MODE			"VerboseMode"
#define SYSTEM_TEST				"SystemTestMode"
#define STOP_ON_ERROR			"StopOnError"
#define SKIP_TMU_TEST			"SkipTMUVerify"
#define SKIP_DSQ_TEST			"SkipDSQVerify"
#define SKIP_TMU_EDGE_TEST		"SkipTMUEdgeTest"

#define RISE_RISE_LIMIT		1.0
#define FALL_FALL_LIMIT		1.5
#define RISE_FALL_LIMIT		2.5
#define FALL_RISE_LIMIT		2.5
#define POS_PW_LIMIT		2.5
#define NEG_PW_LIMIT		2.5
#define JITTER_LIMIT		0.7
#define FREQ_ACC_LIMIT		0.7
#define FREQ_PPM_LIMIT		100.0

#define C0_DIV_1_MHZ	100
#define T0_VIV_10KHZ	100
#define C0_DIV_5		(double)5
#define T0_DIV_4		(double)4

#define C0_T0_DRIVER_DISABLE	(double) C0_DIV_5*T0_DIV_4*5

#define COMPLEVEL_INIT		0.9

#define DDP_VOL_REF			1.06
#define	DDP_VOH_REF			1.06
#define	ZERO_V				0.0

#define NEGATIVE_TMU_MEASURE_LIMIT	-0.75
#define FACTORY_MODE_CORRECTION		0.95

#define MEASURE_TIME_OUT	5000		// 5 Seconds Time Out

#define DSQVRF_AUTONUM      -10000

