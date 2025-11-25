//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_utils.hxx  --  
//
// This header file has some TM related utility variables
//////////////////////////////////////////////////////////////////////
#ifndef TM_UTILS_HXX
#define TM_UTILS_HXX

#include "include/ltx_std.h"

//this is a list of TMs that have simulators
#define TM_AP_INDEX     0
#define TM_DPS_INDEX    1
#define TM_MS_INDEX     2
#define TM_PPC603_INDEX 3
#define TM_PPS_INDEX    4
#define TM_PVI_INDEX    5
#define TM_RF3G_INDEX   6
#define TM_SMS_INDEX    7
#define TM_TMU_INDEX    8
#define TM_RFP_INDEX    9
#define TM_RFMP_INDEX   10
#define TM_DPROL_INDEX  11
#define TM_DPROPL_INDEX 12
#define TM_LAST_INDEX   13

//given the TM id of TMs that have simulator
extern WORD tm_id_nums[];

//the simulator program name for these TMs
extern const char *tm_sim_names[];

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

