/* 
**  This header file is the property of LTX Corporation.
**
**          Copyright 1987-1994, LTX Corporation
**
**  AP_STATUS_PAGE.H --  contains constants for the Analog Pin
**
**  Revision:
**
**  08-18-94    jfs     Forced alignment of AP_STATUS et al to get compatible size
**                        between APOLLO and SUN.
**  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
**  03-29-94    alski   Added ALIGN_WORD to structs.
**  02-23-89    pbr     Created File from ap.h's status structure
*/

#ifndef AP_STATUS_PAGE_H
#define AP_STATUS_PAGE_H

#include "ltx_std.h"

/**************************************************************/
/**************    STATUS PAGE CONSTANTS      *****************/
/**************************************************************/

#define     AP_ST_OFF       0
#define     AP_ST_ON        1

#define     AP_ST_OPEN      0
#define     AP_ST_CLOSE     1

#define     AP_ST_VOLTAGE   0
#define     AP_ST_CURRENT   1

#define     AP_ST_DISCON    0
#define     AP_ST_LOCAL     1
#define     AP_ST_REMOTE    2
#define     AP_ST_GUARD     3
#define     AP_ST_NO_GUARD  4
#define     AP_ST_ALTERNATE 5


/**************************************************************/
/**************    STATUS PAGE STRUCTURE       ****************/
/**************************************************************/

/*-----  Structure for AP state to return for status display  -----*/

/* NOTE:  if you make any changes to this structure, make sure and
 * update the endian conversion that is done in ev_TM_ap.cxx
 */



typedef struct
{
    FLOAT   force_val ; /* Value being forced, force_mode offset -  0 */
                                  /*    determines units [I or V]               */
    FLOAT   v_range ;   /* Range of voltage force/meas    offset -  4 */
    FLOAT   i_range ;   /* Range of current force/meas    offset -  8 */
    FLOAT   int_time ;  /* integration time               offset - 12 */
    FLOAT   max_lim ;   /* compare to limits max val      offset - 16 */
    FLOAT   min_lim ;   /* compare to limits min val      offset - 20 */
    FLOAT   vhi_val ;   /* VHI rail value                 offset - 24 */
    FLOAT   vlo_val ;   /* VLO rail value                 offset - 28 */
    FLOAT   max_clmp ;  /* High clamp                     offset - 32 */
    FLOAT   min_clmp ;  /* Low clamp                      offset - 36 */
    FLOAT   i_clmp ;    /* Current Clamp                  offset - 40 */
    FLOAT   meas_val ;  /* Measured Value                 offset - 44 */
    BYTE    meas_unit ; /* Units of measure:              offset - 48 */
                                  /* AP_ST_VOLTAGE, AP_ST_CURRENT               */

    BYTE    chan_no ;   /* 1 - 24  Pin number             offset - 49 */
    BYTE    cbit_set ;  /* AP_ST_OPEN, AP_ST_CLOSE        offset - 50 */
    BYTE    cbit_rd ;   /* binary value                   offset - 51 */

    BYTE    relay_mode ;/* AP_ST_DISCON     = 'discon'    offset - 52 */
                                  /* AP_ST_LOCAL      = 'local'                 */
                                  /* AP_ST_REMOTE     = 'remote'                */
                                  /* AP_ST_GUARD      = 'guard'                 */
                                  /* AP_ST_NO_GUARD   = 'no guard'              */
                                  /* AP_ST_ALTERNATE  = 'altern'                */
    BYTE    out_rly ;   /* AP_ST_OPEN, AP_ST_CLOSE        offset - 53 */
    BYTE    guard_rly ; /* AP_ST_OPEN, AP_ST_CLOSE        offset - 54 */
    BYTE    local_rly ; /* AP_ST_OPEN, AP_ST_CLOSE        offset - 55 */
    BYTE    sense_rly ; /* AP_ST_OPEN, AP_ST_CLOSE        offset - 56 */
    BYTE    l1s_rly ;   /* AP_ST_OPEN, AP_ST_CLOSE        offset - 57 */
    BYTE    l1f_rly ;   /* AP_ST_OPEN, AP_ST_CLOSE        offset - 58 */
    BYTE    l2s_rly ;   /* AP_ST_OPEN, AP_ST_CLOSE        offset - 59 */
    BYTE    l2f_rly ;   /* AP_ST_OPEN, AP_ST_CLOSE        offset - 60 */
    BYTE    matrix_rly ;/* AP_ST_OPEN, AP_ST_CLOSE        offset - 61 */
    BYTE    gate ;      /* AP_ST_OFF, AP_ST_ON            offset - 62 */
    BYTE    force_mode ;/* AP_ST_VOLTAGE, AP_ST_CURRENT   offset - 63 */
    BYTE    meas_mode ; /* AP_ST_VOLTAGE, AP_ST_CURRENT   offset - 64 */

    BYTE    pin_type ;  /* 1 - 5 Pin Card Type            offset - 65 */
}  AP_STAT, *AP_STAT_PTR;



#endif /* AP_STATUS_PAGE_H */
