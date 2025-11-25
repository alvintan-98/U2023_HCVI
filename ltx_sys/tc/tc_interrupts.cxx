/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988, LTX Corporation, Westwood, MA.
**
**
**  tc_interrupts.c  ---  Routines called by exception handlers to handle
**                        interrupts.
**
**  Revision History:
**
**  03-25-02    phud    Added CAST_OK to pointer conversions.
**  01-28-00    dlr     Disabled TH Interrupts, due to conflict with GLBIF and Ultra AXMP NIC. 
**  08-05-94    rjn     Added line in set_exc to install CSPI vp interrupt handler
**  01-22-92    FLB     Moved routines tm_nmi and tm_maskable from here to new file
**                          tm_interrupts.c so that this file can be used by SERVICE.
**                      Removed all unnecessary include files.
**  10-21-91    FLB     Converted code to be ANSI compliant.
**                      Changed object nmi_counter since it is only needed here.
**  10-02-91    FLB     Deleted IMPORT of tc_type since it was not used here.
**                      Obsoleted routine invalidate_tm since it has been moved to
**                          the new tm_setup.c file.
**  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  08-16-90    FLB     Moved object 'LWORD pm_stop     = NO ;' from here to 
**                          tc_drivers/pm_intr_srv.c where in now belongs since the 
**                          interrupt service routine is there.
**  03-13-90    FLB     Changed routine tm_nmi to call new routine tc_driver_int_svc
**                          to handle interrupts from TC based TMs similar to how
**                          they are handled for other TMs.  Previously laser_int
**                          was called directly without going through the remainder
**                          of the multiheaded logic.
**                      Changed routine tm_maskable to call new routine tc_driver_int_svc
**                          to handle interrupts from TC based TMs similar to how
**                          they are handled for other TMs.  Previously pm_int_svc
**                          was called directly without going through the remainder
**                          of the logic.
**  02-02-90    JFS     Changed tc_in_exc to set_exc, which does only processor-
**                          independent installations.  Others are now done in
**                          board-specific "vector_setup" in tc_comm_lib.c
**  01-23-90    FLB     Changed routine level4_int to turn on debug_msg when
**                          stuck_nmi is being set so that the problem may be diagnosable.
**                          The powerup is going to fail anyway, so there should be
**                          no problem caused by this.
**  01-11-90    FLB     Moved logic for multiheaded TM removal from the tm_nmi routine
**                          into the invalidate_tm routine since the logic which uses
**                          the same_tm routine does not work after the TM has been
**                          invalidated because the first is invalid and the remaining
**                          entried for that TM are not yet invalid.
**  01-10-90    blk     Added NMI handler call for laser.
**  11-25-89    JFS     Added call to gen_fault for level6 when it detects
**                          DMA error.
**  11-14-89    FLB     Changed routines tm_nmi and tm_maskable to use tm_status_gotten
**                          rather than tm_status_avail so that the purpose of this 
**                          object would be clearer.
**  10-30-89    JFS     Enhanced tm_nmi routine to recognize "dead" tm's and
**                          not generate continuous NMIs from them.
**  09-13-89    yur     Transfered event sequencer interrupt stuff from tm_maskable()
**                          to ../tc_drivers/pm_intr_srv.c.
**  07-13-89    FLB     Changed routines tm_nmi and tm_maskable to use new routine
**                          cctm_to_tmid rather than dev_ptr so that all DEV_ENTs for 
**                          all heads can be accessed.  This required the additional 
**                          logic to search the resources for all the TM's with the 
**                          responding cctm.
**                          This required the use of macro TM_Base_To_CCTM which
**                          required the addition of includes for files
**                          cctm_conv.h and rrt_conv.h.
**  06-22-89    FLB     Changed routine tm_nmi to call gen_mc_resources rather than
**                          routines gen_hw_all and gen_sys_all.
**  06-06-89    FLB     Added include file head_util.h and moved include of tm_types.h
**                          from after busses.h since they are now both needed by rrt.h.
**  10-19-88    Dean    special-case maskable interrupt from pacemaker
**  08-15-88    Sumi    Original code.
*/
#include <stdio.h>
#ifdef LINUX_TARGET
#include <sys/ioctl.h>
#endif
#include "include/ltx_std.h"



extern	 VOID tm_maskable ( VOID );

#include <signal.h>
#include <sys/types.h>


#define  MAX_NMI_INTERRUPTS            100

/* Set when MAX_NMI_INTERRUPTS exceeded.
 */

VOLATILE WORD  stuck_nmi   = NO ;

/* Used to count NMI interrupts.
 */

static WORD  nmi_counter = 0  ;

