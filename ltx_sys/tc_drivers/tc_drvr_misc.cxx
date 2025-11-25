/*
**      This source file is the property of LTX Corporation.
**          Copyright 1998, LTX Corporation, Westwood, MA.
**
**  tc_drvr_misc.c  --  Miscellaneous routines for TC-based Drivers.
**  
** Revision History:
**
**  02-12-04    son     Alignment project: removed TCOS-related codes
**  00-03-01    bkd     put in conditional cpw's for set/read when address not on native boundary
**  99-05-19    aday    Cadence / Envision speedup project
**  98-05-01    cheil   Added mclk_init() to init_tc_driver()
**  96-10-01    ctucker Added init_aws() to init_tc_driver()
**  95-08-01    bkd     Added case TM_TMUX to init_tc_driver().
**  12-11-91    FLB     Changed from using sgp_init to using new routine sgp_pwrup_init
**                          which properly matches expected prototype.
**  12-10-91    FLB     Changed init sys gpib case entry to assume the apdisp and
**                          read fields of DEV_ENT will be set by the init routine.
**  12-06-91    HCM     ANSI Conversion
**  11-20-91    FLB     Made ANSI compliant.
**  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-17-90    FLB     Removed references to TM_PM_DUT_MUX since it has been removed
**                          as a separate TM and merged with the PM driver.
**  08-16-90    AMM     Changed gpib information to reflect the changes in the driver
**                          in the DEV_ENT dev information.  Driver should now mux.
**  03-09-90    FLB     Added the tc_driver_int_svc routine to centralize the
**                          interrupt servicing for tc_drivers.  At this time only
**                          the PaceMaker and LASER have interrupts, but this
**                          provides a simple mechanism for adding new ones without
**                          having to change the TC code.
**                      Changed init_tc_driver to account for the fact that the 
**                          PaceMaker's init routine now knows how to initialize
**                          its own DEV_ENT.
**                          Its name has also changed from pm_init to pm_pwrup_init.
**                      Deleted OBSOLETE routine tc_drivers since the information
**                          it contains is no longer needed.
**                      Added include of exc_sts.h since it is now needed for the
**                          interrupt service routine.
**  11-10-89    FLB     Changed init_tc_driver to know how to initialize the drivers for
**                          TM_TH_MATRIX_03, TM_TH_MATRIX_04, TM_TH_MATRIX_05,
**                          TM_TH_MATRIX_06, TM_TH_MATRIX_07, TM_TH_MATRIX_08,
**                          TM_TH_MATRIX_09, TM_TH_MATRIX_10, TM_TH_MATRIX_11,
**                          TM_TH_MATRIX_12, TM_TH_MATRIX_13, TM_TH_MATRIX_14,
**                          TM_TH_MATRIX_15, and TM_TH_MATRIX_16 since they are now
**                          needed for HMS.
**  10-24-89    FLB     Added comment to init_tc_driver to indicate that there is
**                          a kluge in tc_resources' gen_mc_resources routine
**                          which prevents some TMs from being placed in multicast
**                          lists until they have been converted to know about 
**                          global opcodes.
**  09-01-89    FLB     Altered init_tc_driver for TMs TM_USER_GPIB, TM_PACEMAKER,
**                          TM_RS232, and TM_SYS_GPIB to also assign
**                                  dev->ckdisp    = tctm_ckdisp ;
**                          until they are converted to perform this assignment
**                          themselves in their 'init' routine.
**  08-28-89    blk     Added laser calls
**  06-28-89    FLB     OBSOLETEd routine tc_drivers since it has been replaced by
**                          the init_tc_driver routine.
**  06-21-89    FLB     Changed routine init_tc_driver to install and call the
**                          init routing for the global driver since it has been
**                          converted to the new design.
**  06-07-89    FLB     Added include of head_util.h since it is now needed by rrt.h.
**                      Altered include of ltx_std.h from <ltx_std.h> so that it
**                          meets the new standard to allow proper configuration control.
**                      Added the includes of status.h and tc_sts.h so that the init_tc_driver
**                          routine can properly set the device's fault code field.
**  05-19-89    FLB     Added routine init_tc_driver to take the place of the
**                          routine tc_drivers.  The current routine is being
**                          called when a resource table is allocated.  The
**                          new routine will be called for each tc based TM
**                          as it is added to the resource table.  There is no
**                          longer a need to mark TMs as TC based when the table
**                          is allocated since only the TCIF knows if the hardware
**                          the driver needs is available in the system.  The
**                          init routines for the individual drivers now know
**                          what action packet and cookie dispatchers to use
**                          so all this can be done at init time.  The routine
**                          tc_drivers should be removed at a later date once
**                          this method has proven itself.
*/

#include <stdio.h>
#include "include/rrt.h"
#include "include/tc_pr.h"

extern    		VOID extm_init     ( DEV_ENT *dev);
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;



