/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986-1995, LTX Corporation, Westwood, MA.
**                 
**  tm_setup.c  --  Routines to handle TM setup modifications.
**
** Revision History:
**  
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  95-08-01    bkd     Added TC_BAD_TMUX_TM_ID fault to fault_bad_tm().
**  94-07-27    RTP     SPR # 5421  Add faults in ill_tm_apk
**  11-19-91    FLB     Moved routines tm_set_sleep_reg, ld_drvr, tm_set_head,
**                          tm_unload_pgm, init_tm and all static routines
**                          (tm_load_single, tm_load_multiple, tm_assign_banks,
**                          tm_set_line_freq, tm_assign_hd_set, tm_init_routine,
**                          setup_sgl_tm_dev and setup_mult_tm_dev) to new module
**                          tm_setup_cmds.c where DEV_ENT knowledge can be hidden from
**                          the callers.
**                      Changed routine tm_wake from static to so that it can
**                          be used by tm_setup_cmds.c
**                      Added routines ill_tm_apdisp, ill_tm_ckdisp, ignore_tm_apk and
**                           ignore_tm_cky so that the proper prototype for these 
**                           routines would be available.
**                      Deleted ignore_tm_use since it is replaced by ignore_tm_apk.
**                      Changed ill_tm to ill_tm_init to match the prototype.
**                      Changed ill_rd to accept a (DEV_ENT *) to match the prototype.
**  10-21-91    FLB     Converted code to be ANSI compliant.
**  10-14-91    FLB     Modified routine init_tm to keep track of the prev_tm
**  10-02-91    FLB     Original Code.
**                      Routine invalidate_tm was taken from tc_interrupts.c since it
**                          is more sensibly packaged here.
**                      Routines setup_sgl_tm_dev and setup_mult_tm_dev are new routines
**                          created to allow the ld_drvr routine to undo the alterations
**                          made by the invalidate_tm routine.
**                      Routines tm_load_single, tm_load_multiple, tm_wake, 
**                          tm_send_reset and tm_set_sleep_reg (<<< crate_data!!)
**                          were taken from tcos_lib.c since they are more sensibly
**                          packaged here.
**                      Routines ill_rd and dummy_ra were taken from tc_resources.c
**                          without modification.  They are more sensibly packaged here.
**                      Routines tm_null_readback and ignore_tm_use were taken from tc_fixrrt.c
**                          without modification.  They are more sensibly packaged here.
**                      Routines ill_tm, tm_init_routine, tm_assign_banks, 
**                          tm_set_line_freq, tm_assign_hd_set, tm_set_head, 
**                          tm_unload_pgm and tm_mark_loaded
**                          were taken from tc_lib.c without modification since it makes 
**                          more sense to package them here.
**                      Routine ld_drvr and init_tm were taken from tc_lib.c and 
**                          extensively modified to handle loading 
**                          multiple controllers for multiple heads simultaneously.
**                      Altered routines tm_load_single and tm_load_multiple to return
**                          an LWORD status rather than a BOOL.
*/

#include <stdio.h>


#include "include/rrt_conv.h"

#include "include/global_opcodes.h"

#include "include/tc_sts.h"  
#include "include/intp_sts.h"   /* needed for illegal tm routines */


#include "include/tc_runtimes.ph"
#include "include/apdisp.ph"
#include "include/tc_pr.h"


        /* null_data is also used by the tc_drivers for ? */
LWORD null_data = {0} ; /* used only by ill_rd and tm_null_readback */

static VOID fault_bad_tm ( DEV_ENT *tm );

extern BOOL using_sim;


/*-h-VOID tm_mark_loaded (tm, loaded)
**
**      DEV_ENT *tm ;       - TM entry in resource table
**      BOOL    loaded ;    - whether to mark loaded or not
*/
VOID tm_mark_loaded(DEV_ENT *tm, BOOL loaded)
    {
#ifdef DEBUG_ON
    if (debug_pwrup)
        pr (P_LOG,">Marking tm %d", tm->tmid) ;
#endif
    tm->loaded = loaded ;

    if (tm->multiple)
        {
        for (tm = tm->next ; tm ; tm = tm->next)
            {
#ifdef DEBUG_ON
            if (debug_pwrup)
                pr (P_LOG,", %d", tm->tmid) ;
#endif
            tm->loaded = loaded ;
            }
        }
#ifdef DEBUG_ON
    if (debug_pwrup)
        pr (P_LOG,"%sloaded.\n", (loaded ? " " : " not ")) ;
#endif
    }


/*-h- COUNT get_tm_list (tmid, head_set, tm_list)
**      WORD    tmid;
**      DEV_ENT        *tm_list[];
**  
**  Scans resource tables for all TMs indicated by the tmid,head_set pair.
**  Lists pointers to these TMs in the tm_list and NULL terminates it.
**  Returns the number of TMs placed in the list.
*/
COUNT get_tm_list(WORD tmid, DEV_ENT *tm_list[])
    {
    FAST COUNT           cnt;
    FAST DEV_ENT        *tm;

    cnt      = 0 ;
        {
        tm = &(resources.restab[tmid]) ;
        if (tm->here)
            {
            tm_list[cnt++] = tm ;
            }
#ifdef DEBUG_ON
        else if (debug_msg)
            {
            pr (P_LOG,"*** tm %s (%d) not present on head %d\n", 
                                    tmid_to_tmname (tmid), tmid, 1) ;
            }
#endif
        }
    tm_list[cnt] = NULL ; /* terminate the list */
    return (cnt);
    }




/*-h-LWORD *ill_rd (tm)
**
**  Default readback routine for undefined TMs.
*/
#ifdef DEBUG_ON
LWORD *ill_rd(DEV_ENT *tm)
    {
    pr (P_LOG,"*** Illegal read from %s (%d) ignored ***\n",
                                        tmid_to_tmname (tm->tmid), tm->tmid) ;
#else
LWORD *ill_rd(DEV_ENT * )
    {
#endif
    gen_fault (INTP_BAD_TM_ID, NO) ;
    return (&null_data) ;
    }




/*-h-VOID ill_tm_init (tm)
**
**  Default entry in the resource table.
*/
VOID ill_tm_init(DEV_ENT *tm)
    {
#ifdef DEBUG_ON
    pr (P_LOG,"*** Illegal attempt to initialize %s (%d) ***\n",
                                        tmid_to_tmname (tm->tmid), tm->tmid) ;
#endif
    fault_bad_tm ( tm );
    }


/*-h-VOID ill_tm_apk (apk,tm)
**
**  Default entry in the resource table.
*/
#ifdef DEBUG_ON
VOID ill_tm_apk(WORD *apk, DEV_ENT *tm)
    {
    pr (P_LOG,"*** Illegal APK sent to %s (%d, %0*p) ***\n",
                                        tmid_to_tmname (tm->tmid), tm->tmid, 2+int(sizeof(WORD*)<<1) ,apk ) ;
#else
VOID ill_tm_apk(WORD *, DEV_ENT *tm)
    {
#endif
    fault_bad_tm ( tm );
    }


/*-h-VOID ill_tm_cky (cky,tm)
**
**  Default entry in the resource table.
*/
#ifdef DEBUG_ON
VOID ill_tm_cky(WORD cky, DEV_ENT *tm)
    {
    pr (P_LOG,"*** Illegal CKY sent to %s (%d, 0x%04x) ***\n",
                                        tmid_to_tmname (tm->tmid), tm->tmid, cky) ;
#else
    VOID ill_tm_cky(WORD , DEV_ENT *tm)
    {
#endif
    fault_bad_tm ( tm );
    }


/*-h-BOOL tm_set_head (head_num, tm_list)
**
**      HEAD_ID_TYPE head_num ;     - head number
**      WORD         *tm_list ;     - global tm list (includes TC-based TMs)
*/
BOOL tm_set_head(HEAD_ID_TYPE head_num, MC_LIST_MEMBER *tm_list)
    {
    static WORD ap [4] = {4, TM_SET_ACTIVE_HEAD, 0, TM_EOAP} ;

    ap [2] = head_num ;
    global_apdisp (ap, tm_list) ;
    return (tc_glb_err ? NO : YES) ;
    }


/*-h-static VOID fault_bad_tm(DEV_ENT *tm)
**
**  generate the appropriate fault based on the tmid
*/
static VOID fault_bad_tm(DEV_ENT *tm)
    {
    switch (tm->tmid)
        {
        case TM_SYS_GPIB:
        case TM_USER_GPIB:
            gen_fault (TC_BAD_GPIB_TM_ID, NO);
            break;

        case TM_PACEMAKER:
            gen_fault (TC_BAD_PM_TM_ID, NO);
            break;

        case TM_SYNC_PANEL:
            gen_fault (TC_BAD_SYNC_TM_ID, NO);
            break;

        case TM_CBITS:
            gen_fault (TC_BAD_CBITS_TM_ID, NO);
            break;

        case TM_TMUX:
            gen_fault(TC_BAD_TMUX_TM_ID, NO);
            break;

        case TM_TH_MATRIX:
            gen_fault (TC_BAD_TH_TM_ID, NO);
            break;

        case TM_LASER:
            gen_fault (TC_BAD_LASER_TM_ID, NO);
            break;

        case TM_RS232:
            gen_fault (TC_BAD_RS232_TM_ID, NO);
            break;

        case TM_TM_MATRIX:
            gen_fault (TC_BAD_TM_TM_ID, NO);
            break;

        case TM_ANALOG_PIN:
        case TM_ANALOG_PIN_1:
        case TM_ANALOG_PIN_2:
        case TM_ANALOG_PIN_3:
        case TM_ANALOG_PIN_4:
        case TM_ANALOG_PIN_5:
        case TM_ANALOG_PIN_6:
        case TM_ANALOG_PIN_7:
        case TM_ANALOG_PIN_8:
        case TM_ANALOG_PIN_9:
        case TM_ANALOG_PIN_10:
        case TM_ANALOG_PIN_11:
        case TM_ANALOG_PIN_12:
        case TM_ANALOG_PIN_13:
        case TM_ANALOG_PIN_14:
        case TM_ANALOG_PIN_15:
        case TM_ANALOG_PIN_16:
            gen_fault (TC_BAD_AP_TM_ID, NO);
            break;

        case TM_DPS:
        case TM_DPS_1:
        case TM_DPS_2:
            gen_fault (TC_BAD_DPS_TM_ID, NO);
            break;

        case TM_MS:
        case TM_MS_1:
        case TM_MS_2:
            gen_fault (TC_BAD_MS_TM_ID, NO);
            break;

        case TM_TMU:
        case TM_TMU_1:
        case TM_TMU_2:
            gen_fault (TC_BAD_TMU_TM_ID, NO);
            break;

        case TM_PH_CONTROL:
            gen_fault (TC_BAD_PH_TM_ID, NO);
            break;

        case TM_USER_TM:
        case TM_USER_TM_1:
        case TM_USER_TM_2:
        case TM_USER_TM_3:
        case TM_USER_TM_4:
        case TM_USER_TM_5:
        case TM_USER_TM_6:
        case TM_USER_TM_7:
        case TM_USER_TM_8:
            gen_fault (TC_BAD_UTM_TM_ID, NO);
            break;

        case TM_WBS:
            gen_fault (TC_BAD_WBS_TM_ID, NO);
            break;

        case TM_RF01:
        case TM_RF01_1:
        case TM_RF01_2:
            gen_fault (TC_BAD_RF01_TM_ID, NO);
            break;

        case TM_RF02:
        case TM_RF02_1:
        case TM_RF02_2:
            gen_fault (TC_BAD_RF02_TM_ID, NO);
            break;

        case TM_CPS:
            gen_fault (TC_BAD_CPS_TM_ID, NO);
            break;

        case TM_PPS:
            gen_fault (TC_BAD_PPS_TM_ID, NO);
            break;

        case TM_PVI:
            gen_fault (TC_BAD_PVI_TM_ID, NO);
            break;

        case TM_TVIF01:
            gen_fault (TC_BAD_TVIF_TM_ID, NO);
            break;

        case TM_DPC:
            gen_fault (TC_BAD_DP_TM_ID, NO);
            break;

        case TM_SMS_DIST:
            gen_fault (TC_BAD_SMS_DIST_TM_ID, NO);
            break;
 
        case TM_SMS:
        case TM_SMS_1:
        case TM_SMS_2:
        case TM_SMS_3:
        case TM_SMS_4:
        case TM_SMS_5:
        case TM_SMS_6:
        case TM_SMS_7:
        case TM_SMS_8:
        case TM_SMS_9:
        case TM_SMS_10:
        case TM_SMS_11:
        case TM_SMS_12:
        case TM_SMS_13:
        case TM_SMS_14:
        case TM_SMS_15:
        case TM_SMS_16:
            gen_fault (TC_BAD_SMS_TM_ID, NO);
            break;

        case TM_RFP:
            gen_fault (TC_BAD_RFP_TM_ID, NO);
            break;
 
        case TM_RFMP:
            gen_fault (TC_BAD_RFMP_TM_ID, NO);
            break;
 
        case TM_RFMP_QUAD_PORT:
            gen_fault (TC_BAD_RFMP_QUAD_PORT_TM_ID, NO);
            break;
             
        default:
            gen_fault (TC_BAD_TM_ID, NO);
            break;
        }
    }

