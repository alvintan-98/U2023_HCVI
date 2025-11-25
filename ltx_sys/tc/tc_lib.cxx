/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988-1998, LTX Corporation, Westwood, MA.
**
**  tc_lib.c  ---   Library of routines shared by both the TCOS, SUN_TCOS, and the SIMULATOR.
**
**  Revision History:
**
**  02-12-04    son     ALIGNMENT: removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  01-11-29    jaz     Added pr and associated routines
**  98-10-15    bkd     Added tm_generic_load_file() generic TM file load func
**  93-05-13    JHP     Added string_to_text() and changed tc_dump_bytes() to
**                      accept a void pointer rather than a BYTE pointer
**  93-03-19    JHP     Added comments to tm_send_buffer and added changed 
**                      the debug printouts.  Added tc_dump_bytes()
**  92/08/05    pk      use FAST VOLATILE WORD *hs for polling TM status register
**  91-11-15    FLB     Moved routine set_freq from here to tc_line_freq.c where its
**                          exports could be isolated from DSP and RRT information.
**  91-08-28    SKIP    Moved ld_drvr() to here from tcos_lib.c. Added 2 new functions
**                      init_tm() and tm_init_routine() as part of changed to initialize
**                      tm only after loading is complete.
**  90-04-17    FLB     New definition MAX_TM_WAIT was created so that this
**                          number could be changed, and it use found, easily.
**  89-11-22    FLB     Changed routines load_tm_data and tm_send_buffer to handle
**                          tm_status returning TM_BAD_BIT when the TM is not being
**                          simulated.
**  89-06-27    FLB     Created this module.
**                          Routines in this module were moved here from tm_lib.c and
**                          ttc_lib.c.  The history below is from tm_lib.c.  Only four
**                          routines were taken from ttc_lib.c (sys_head_count, 
**                          set_head_number, switch_heads, and ld_tm_seq).
**                          Routines tm_load_single, tm_load_multiple, tm_wake,
**                          tm_send_reset, tm_set_sleep_reg, tm_set_addr, tm_set_int_addr,
**                          tm_read_int_addr and tm_get_fault can be found in file tcos_lib.c.
**                      Routines ld_tm_sebq, load_tm_data and tm_send_buffer required merging of
**                          the code from sim_tm_lib with that of ttc_lib and tm_lib using
**                          conditional compilation to select the appropriate interfaces
**                          for the routines they use.  It is hoped that this will be
**                          eliminated in the near future.
***************************************************************************************
**  89-06-20    FLB     Altered routines tm_present and load_tm_data to accept a 
**                          pointer to the TM's DEV_ENT rather than a tmid.
**                      Altered routine load_tm_data to call the TM's ckdisp routine
**                          rather than ckdisp, and pass the TM's DEV_ENT rather
**                          than tm->base.
**  89-05-23    JTM     Added tm_send_buffer to send a buffer via DMA
**  88-11-27    CAH     Added tm_present
**  88-10-26    CBC     Added "time out" counters to load single and multiple.
**  88-08-08    Sumi    Fixed bug in TM Resets.
**  88-07-27    Sumi    Original Code extracted and revised from ttc_lib.c
*/

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "include/tc_runtimes.ph"

#include <sys/types.h>



#define MAX_TM_WAIT     3.84    /* seconds */
#define TC_EVEN(x) (((x)&1)?((x)+1):(x))

extern BOOL using_sim;


