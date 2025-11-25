#ifndef Q_DIAG_DAT_H
#define Q_DIAG_DAT_H

/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: q_diag_dat.h

    Created:  Todd Kemmerling,  Date: 7-30-91

    Purpose: Quick diagnostic data structures.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	 8/22/91 -mpb- Added structs for PMU, DPS, and PINREF.
	 8/29/91 -trk- Added defines for subsets and return data struct for
                      levels tests.
	 9/04/91 -mpb- Added levels struct and modified DPS struct.
	 9/05/91 -mpb- Changed levels struct.
	 9/17/91 -mpb- Added High/Low current ranges to #defines.
	10/20/92 -mpb- Removed testhead 2 stuff.
   ***************************************************************************** */

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#define Q_ANALOG 0
#define DVL_TEST 1
#define DVH_TEST 2
#define CVL_TEST 3
#define CVH_TEST 4
#define ISRC_LO_TEST 5
#define ISRC_HI_TEST 6 
#define ISNK_LO_TEST 7 
#define ISNK_HI_TEST 8 
#define VREF_TEST 9 
#define FUNC_TEST 10
#define NO_TEST 11

static struct evq_cal_value_t
  {
    tr_float_t range;
    tr_float_t test_limit;
  } amux_cal_value[8] =
     {
       {  32.0,   0.3    },
       { -32.0,   0.3    },
       {   8.0,   100e-3 },
       {  -8.0,   100e-3 },
       {   2.0,   20e-3  },
       {  -2.0,   20e-3  },
       {  500e-3, 5e-3   },
       { -500e-3, 5e-3   }
     };

typedef struct q_diag_PMU_rstruct
  {
    tr_float_t vi_FV_MV[16];
    tr_float_t vi_FV_MI[15];
    tr_float_t vi_FI_MI[14];
    tr_float_t vi_FI_MV[14];
    tr_float_t vi_VCLAMP[16];
    tr_float_t vi_ICLAMP[14];
  } q_diag_PMU_rstruct;


typedef struct q_diag_DPS_rstruct
  {
    tr_float_t ps_FV[17];
    tr_float_t ps_FI[16];
    tr_float_t ps_ICLAMP[34];
  } q_diag_DPS_rstruct;


typedef struct q_diag_rstruct // analog return struct
{
    tr_float_t amux[8];
    q_diag_PMU_rstruct vi[PMU_PER_TPA];
    q_diag_DPS_rstruct ps[DPS_PER_TPA_ARRAYSIZE];
    int32 ps_config[DPS_PER_TPA_ARRAYSIZE];
}q_diag_rstruct;


typedef struct q_diag_l_rstruct // levels data return struct 
{
    tr_float_t plev[PINS_PER_TPA][3];
}q_diag_l_rstruct;

typedef struct q_diag_c_rstruct // levels data return struct 
{
    boolean pass[PINS_PER_TPA][4];
}q_diag_c_rstruct;

#endif
