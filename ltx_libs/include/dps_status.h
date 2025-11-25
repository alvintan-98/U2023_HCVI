#ifndef DPS_STATUS_H
#define DPS_STATUS_H
/*
 *  dps_status.h
 *
 *  Revision History:
 *      03/11/95    pk  SPR 6152 - created from dps.h to split status page info
 *                          from other DPS internal defines, etc:
 *                              1) change DPS_STATE -> DPS_STATUS
 *                              2) add DPS output relay info  to DPS_STATUS for
 *                                  display on status page
 */ 
 
#include "include/tm_util.h"

/*
 * NOTE:  
 * if you change this structure, make sure and update the endian conversion
 * done in ev_TM_dps.cxx
 */

typedef struct
    {
    BYTE    chan_no;            /* 1-12                           */
    BYTE    gate;               /* 0 = off, 1 = on                */
    BYTE    force_mode;         /* 0 = voltage, 1 = current       */
    BYTE    meas_mode;          /* 0 = voltage, 1 = current       */
    FLIEEE   force_val;         /* Value being forced, force_mode */
                                /*    determines units [I or V]   */
    FLIEEE   v_range;           /* Range of voltage force/meas    */
    FLIEEE   i_range;           /* Range of current force/meas    */
    FLIEEE   max_lim;           /* compare to limits max val      */
    FLIEEE   min_lim;           /* compare to limits min val      */
    FLIEEE   max_clmp;          /* High vclamp                    */
    FLIEEE   min_clmp;          /* Low vclamp                     */
    FLIEEE   i_clmp;            /* Current Clamp                  */
    FLIEEE   cap;               /* Cap Load range                 */
    FLIEEE   meas_val;          /* Measured Value                 */
    BYTE    meas_unit;          /* Units of measure 0 = V 1 = I   */
    BYTE    loop_response;      /* Loop response configuration    */
    WORD    hs_ls_lf;           /* HS, LS, LF relay info          */
    WORD    hf;                 /* HF relay info                  */
    WORD    ripple_mux;         /* Ripple Mux info                */
    FLIEEE  ripple_gain;        /* Ripple Mux gain factor         */
    } DPS_STATUS;

#define DPS_OUT_RLY_RHH     1   /* HS Remote, LS to head,  LF to head  */
#define DPS_OUT_RLY_RHC     2   /* HS Remote, LS to head,  LF to crate */
#define DPS_OUT_RLY_RCH     3   /* HS Remote, LS to crate, LF to head  */
#define DPS_OUT_RLY_RCC     4   /* HS Remote, LS to crate, LF to crate */
#define DPS_OUT_RLY_LHH     5   /* HS Local,  LS to head,  LF to head  */
#define DPS_OUT_RLY_LHC     6   /* HS Local,  LS to head,  LF to crate */
#define DPS_OUT_RLY_LCH     7   /* HS Local,  LS to crate, LF to head  */
#define DPS_OUT_RLY_LCC     8   /* HS Local,  LS to crate, LF to crate */

typedef struct
    {
    WORD r_sense;
    WORD lo_ctrl;
    WORD out_rly_value;
    } DPS_OUT_RLY;

#endif  /* DPS_STATUS_H */
