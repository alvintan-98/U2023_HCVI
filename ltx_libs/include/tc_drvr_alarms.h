/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
**  include/tc_drvr_alarms.h    ---     Header file for TC-based driver alarm
**                                      Routines.
**
**  NOTE:   needs "include/tm_types.h"
**
** Revision History:
**
**  05-16-02    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros in struct defs
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
*/

/* Alarm Status Structure.
 *
 *      Each TM must have the following structure to keep track of its alarms.
 *      Each bit (32 all together) in 'current_alarms' corresponds to a status
 *      code where the lower 16 bits of the status code indicate the bit number
 *      (starting from 1).
 */

#ifndef TC_DRVR_ALARMS_H_INCLUDED 
#define TC_DRVR_ALARMS_H_INCLUDED 

#include "include/ltx_std.h"

typedef struct
    {
    COUNT tmid ;                /* tmid */
    LWORD tm_mask ;             /* bit position for tm (see below) */
    LWORD fault_flag ;          /* set if fault */
    LWORD perm_flag ;           /* set if permanent alarm */
    LWORD down_ok ;             /* whether down-gradeable */
    LWORD up_ok ;               /* whether up-gradeable */
    LWORD mask_ok ;             /* whether it can be masked */
    LWORD mask_flag ;           /* set if masked */
    LWORD current_alarms ;      /* set if alarm generated */
    }  TCTM_ALM_STATUS ;


#define ERR_CODE                0xffff      /* error code field in the status code */


/* TM Masks.
 *
 *      Each TM is represented by a bit position which corresponds to its tmid,
 *      starting with bit 1.
 */
#define TCTM_CBITS              (1 << (TM_CBITS-1))
#define TCTM_PACEMAKER          (1 << (TM_PACEMAKER-1))
#define TCTM_RS232              (1 << (TM_RS232-1))
#define TCTM_USER_GPIB          (1 << (TM_USER_GPIB-1))
#define TCTM_SYS_GPIB           (1 << (TM_SYS_GPIB-1))
#define TCTM_PM_DUT_MUX         (1 << (TM_PM_DUT_MUX-1))
#define TCTM_SYNC_PANEL         (1 << (TM_SYNC_PANEL-1))
#define TCTM_TH_MATRIX          (1 << (TM_TH_MATRIX-1))
#define TCTM_TC_GLOBAL          (1 << (TM_TC_GLOBAL-1))


/*  General masks.
 */
#define ALM_ALL_CLEAR           0
#define CLEAR_ALARMS            0xffffffff

#endif

