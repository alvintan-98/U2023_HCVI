#ifdef UNUSED_CADENCE
/* tc_debuglib.c -- source file for routines implementing commands
 *                  for the debugger.
 * Copyright 1985, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *
 *  07-22-02    ming    ALIGNMENT: Changed to use tc_msg.
 *  04-18-02    phu     Added CAST_OK to LWORD* pointer casts.
 */ 

#include <stdio.h>

#include "include/ltx_std.h"
#include "include/tc_main.ph"
#include "include/status.h"
#include "include/tc_sts.h"  
#include "include/cmds.h"
#include "include/dbg_cmds.h"
#include "unistd.h"
#include "include/tp.h"
#include "stdlib.h"
#include "include/symbol_defs.h"
#include "include/intp.h"
#include "pthread.h"
#include "include/vp_utils.h"
#include "include/bif.h"
#include "include/tc_dbg_macros.h"
#include "include/dsp_msg.h" 
#include "include/tc_debuglib.ph"
#include "include/tc_loaders.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_mm.h"
#include "include/tc_pr.h"
#include "mtplib/tc_wrappers.hxx"


#define Btxt(b)     ( (b) ? "Yes" : "No" )


VOID get_active_site_list (DSP_HDR* command)
    {
    LWORD  active_site_bitmask = 1;

    evx_get_active_sites(active_site_bitmask);
    tc_msg.reply_nodata_msg (active_site_bitmask, command, TC_R_GET_ACTIVE_SITE_LIST);
    }


VOID get_selected_site_list (DSP_HDR* command)
    {
    LWORD  selected_site_bitmask = 1;

    evx_get_selected_sites(selected_site_bitmask);
    tc_msg.reply_nodata_msg (selected_site_bitmask, command, TC_R_GET_SELECTED_SITE_LIST);
    }
#endif // UNUSED_CADENCE
