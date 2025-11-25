/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988, LTX Corporation, Westwood, MA.
**
**
**  tc_global_tm_lib.c  --  Global Driver Library Routines
**
**  Revision History:
**
**  02-12-04    son     Alignment project: removed TCOS-related codes
**  99-08-25    dlr     Changed build_mc_list() so that the SMS_DIST TM will be
**                          added to the tm_list last, in order for system stored
**                          states to work properly, SPR 05454.
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  96-03-27    bkd     Changed make_tm_list() and make_tm_list_add_tmux() to check
**                          whether the tm is loaded before adding it to the tm list
**                          passed to build_mc_list, for spr 4693
**  96-02-13    bkd     Added make_tm_list_add_tmux() to work like make_tm_list(), but
**                          also scan for TM_TMU, and if it finds it, to add TM_TMUX to
**                          the tm list as well.  This is because the TMUX driver needs
**                          to get the system commands (ie load/store system state X on
**                          <tm_list>" that are sent to the TMU, because we want the
**                          TMUX to appear to the user as completely integrated into
**                          the TMU.
**  11-20-91    FLB     Created file by copying ../tc_drivers/global_lib.c;
**                          all history below from that file.
**                      **************************************************************
**  11-20-91    FLB     Moved routine global_error from here to global_drvr.c because
**                          it is purely a global driver function.
**  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  04-17-90    FLB     Changed routine join to tm_join and its last argument from
**                          a number of loops to a number of milliseconds so that
**                          it can be used in a processing speed independent manner.
**                          Changed the routine to get the number of loops using
**                          new routine tc_loops_to_wait.
**  08-30-89    FLB     Added and additional mc_list->tc_tm = NULL to the end of
**                          routine build_mc_list in order to NULL terminate the 
**                          list of TC-based TMs.
**  07-14-89    FLB     Altered routine join's debug output to use
**                              tmid_to_tmname (cctm_to_tmid (vr_get_tm (NO)))
**                          in place of
**                              tm_name (dev_ptr (vr_get_tm (NO)))
**                          since routine dev_ptr no longer exists.
**  06-27-89    FLB     Added 'ifdef TCOS' to routines global_error and join to
**                          allow the simulator to function.
**  06-21-89    FLB     Added routine build_mc_list so that a multicast list can
**                          be created independent of the head which the TMs it must
**                          be built from are attached to.  Some of the code was taken
**                          from routines make_mc_mask and make_tm_list.
**                      Obsoleted routines gen_hw_all, make_mc_mask and make_tctm_list
**                          because the form of a multicast list has changed slightly,
**                          and the new routine, build_mc_list, can do both jobs
**                          in a manner which is better optimized for both the TCOS
**                          and the simulator.
**                      Moved routine make_tm_list from between gen_hw_all and make_mc_mask
**                          so that they could more easily be obsoleted as indicated above.
**                      Altered make_tm_list to use the new structures and routine
**                          build_mc_list.
**                      Changed the type of the first argument to routine join (tm_list)
**                          from (WORD *) to (MC_LIST_MEMBER *) so that it will remain
**                          consistant with future changes.
**  06-08-89    FLB     Added the include of file rrt_conv.h so that the new rrt
**                          conversion macros would be available.
**                      Changed routine make_mc_mask
**                          to use new macros TM_Base_To_CC, TM_Base_To_TM_En
**                          in place of the routines which they obsoleted.
**  06-07-89    FLB     Added include of head_util.h and moved tm_types.h from after
**                          rrt.h since they are now both needed by rrt.h.
**                      Changed routine make_tm_list to use MAX_CRATE_NUM rather than
**                          MAX_CRATE.
**                      Added include of file cctm_conv.h to obtain the definition
**                          of MAX_CRATE_NUM.
**  11-23-88    Dean    make TM wakeup masks by shifting, not using global bit[]
**  10-19-88    Dean    make_tm_list, make_mc_mask and make_tctm_list expect
**                          lists headed by count, not null-terminated; gen_hw_all
**                          sets up arg to make_tm_list that way.
**  07-28-88    Sumi    Original code extracted from global_drvr.c
*/
#include <stdio.h>

#include "include/tc_runtimes.ph"



extern BOOL using_sim;



