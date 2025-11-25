/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "resource.h"
// 05-25-04 Fixed DX logic busted in adaptation to EX
// 03-18-04 EX - removed dependency on DDP driver global variables dpc_count, dpc_cards[]
// 10-15-03 DX - fixed array size - num_fails_array[MAX_yPOINTS_ON_EDGE*2]
// 08-12-2003 RX AC Cal Load Board Related changes
// 04/02/2003 DX related changes added
// 10/26/2002 Started new and improved algorithm

#define DSQ_CAL_VERSION_NUMBER	__DATE__

// Globals

// Mode Variables
extern UINT	g_cageDpcCount;
#define FACTORY_TEST_MODE    "FactoryTestMode"
#define VERBOSE_MODE         "VerboseMode"
#define SKIP_TMU_TEST        "SkipTMUTest"
#define SKIP_DSQ_TEST        "SkipDSQTest"
#define NO_STOP_ON_ERROR     "NoStopOnError"

// TestID offset from base value
#define DSQCAL_TESTNUM       10000

