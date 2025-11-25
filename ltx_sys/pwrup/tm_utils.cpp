//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_utils.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "include/tm_utils.hxx"
#include "include/tm_types.h"

const char *tm_sim_names[] =
{
    "ap",
    "dps",
    "ms",
    "ppc603",
    "pps",
    "pvi",
    "rf3g",
    "sms",
    "tmu",
    "rfp",
    "rfmp",
    "dsp_rcv",
    "dsp_rcv_plus",
    "" //last one
};

WORD tm_id_nums[] =
{
    TM_ANALOG_PIN,
    TM_DPS,
    TM_MS,
    TM_PPC603,
    TM_PPS,
    TM_PVI,
    TM_RF3G,
    TM_SMS,
    TM_TMU,
    TM_RFP,
    TM_RFMP,
    TM_DPRO,
    TM_DPRO, //note: dpro-plus shares one TMID with dpro-lite, so be careful
    0
};

//
// Local Variables:
// c-file-style: "ltx"
// End:
//

