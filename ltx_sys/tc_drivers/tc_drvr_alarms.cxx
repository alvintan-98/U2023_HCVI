/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1988, LTX Corporation, Westwood, MA.
 */

/*
 *  tc_drvr_alarms.c    ---    Alarm handling routines for all TC-based drivers.
 *  
 *  Revision History:
 *  
 *  12-09-91    FLB     Modified routines tctm_read_alms_status and tctm_get_alarms
 *                          to stop using the bit array in tc_util because it has
 *                          been obsoleted and there are now too many TC-based TMs for
 *                          this method to work.  The method installed is incomplete
 *                          until TC-based TMs have alarm logic installed in them.tctm_get_alarms
 *  12-06-91    HCM     ANSI Conversion
 *  11-20-91    FLB     Moved objects alms, nc_alms and clr_alms from here
 *                          to new file ../tc/tc_tm_alarms where they now logically belong.
 *  09-21-90    FLB     Changed routine tctm_which_tm such that it no longer includes
 *                          DUT_STS in its case statement since it is being deleted
 *                          from the system as a separate driver.
 *  09-17-90    FLB     Altered routine tctm_module_mask to not include TM_PM_DUT_MUX
 *                          in its case statement since its driver is being
 *                          merged with that of the PM.
 *                      Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per new standards.
 *  06-21-89    FLB     Note that the code in this module has not yet been placed
 *                          in use.  It does not support the functionality required
 *                          by the new system design for muxed heads.  A redesign
 *                          is required.  It has been decided that this is beyond
 *                          the scope of the muxed heads project so the redesign and
 *                          alteration of this module is being postponed until alarms
 *                          and faults becomes a project for tc-based drivers.
 *                      Moved objects alms, nc_alms and clr_alms from global_drvr.c
 *                          to here where they more logically belong.
 */
#include <stdio.h>
#include "include/tm_types.h"
#include "include/tc_drvr_alarms.h"
                            
#include "include/tc_pr.h"


/*************************************************************************************
 *  Globals:    ALARMS
 *************************************************************************************
 */
/* 12-09-91 FLB
 * The implementation described below has not yet been implemented in any TC-based TMs.
 * Furthermore there are now 63 TC-based TMs allowed which prevents the implementation
 * described without extending it to multiple LWORDs.  For this reason, the two
 * globals tctm_????_alarms are being changed from a bit pattern to a simple count of
 * the total number of alarms posted by all TC-based TMs.  This will speed processing
 * where the count or existance of alarms is determined because only these two need be
 * checked without the need for masking and calling individualk drivers.  Some other
 * implementation will have to be used where the alarms need be read from the drivers.
 */

/*  The following globals indicate the status of alarms for all TC-based TMs.
 *  Each bit in each global is assigned to a TM as described in 
 *  "include/tc_drvr_alarms.h".
 */
LWORD tctm_alarms_cleared = {0} ;
LWORD tctm_perm_alarms    = {0} ;
LWORD tctm_temp_alarms    = {0} ;

/*
 * Alarm Status Table.
 *      The table is indexed by the TM id.  It is the responsibility of each 
 *      driver to declare an alarm status structure and to put its address in
 *      the table in its initialization routine.
 */
TCTM_ALM_STATUS   *tctm_alm_status [MAX_TC_TM + 1] = {0} ;


