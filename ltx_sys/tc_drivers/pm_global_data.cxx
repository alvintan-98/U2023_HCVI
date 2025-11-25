/*
 * pm_drvr.c    -- PaceMaker driver
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  99-06-09    jlogan  Added pm_reg_log and pm_sqa_mode_enabled
 *  96-07-15    rjn     SPR 8974: Added em_clk_sts and em_gate_sts for emulator
 *  12-09-91    FLB     Created file to cause this data to be privately exported to the
 *                          PM driver.
 *                      Changed apptr to pm_apk_ptr to avoid confusion in the future
 *                          when looking at symbol tables.
 */
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/tm_types.h"
#include "include/rrt.h"

#include "include/pm_global_data.ph"

/*  The following are used to indicate location of the PM hardware and the data area
 *  to be used while processing an action packet.  They are meant to be valid
 *  only while an action packet is being processed.  They should be maintained as
 *  NULL at all other times.
 */
PM_STRING               *cur_pm_ptr      = NULL;
PM_DATA_SPACE_TYPE   *cur_pm_data_ptr = NULL;
DEV_ENT              *cur_pm_dev_ptr  = NULL;

/*  The following is used to keep track of the next location in the action packet to
 *  be processed.  It is initialized at the start of the main action packet dispatch
 *  routine, and updated by the action packet processing routines as they use the data
 *  in the action packet.  It is valid only while an action packet is being processed.
 */
BYTE     *pm_apk_ptr  = NULL;

/* #if ! defined( SUN_TCOS ) */
/* The following is used to keep track of the status of the clocks and gates
 * when running in the emulator so we can determine if the clocks are running
 * in the status page. Needed for device tool
 */

EM_CLK  em_clk_sts;
EM_GATE em_gate_sts;

/*
 * The following are used to determine if the user would like to be in an sqa mode
 * in which pm register activity is logged to pm_reg_log.
 *
 */


WORD pm_sqa_mode_enabled = NO;
FILE *pm_reg_log = NULL;

/* #endif */
