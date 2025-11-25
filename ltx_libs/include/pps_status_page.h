#ifndef PPS_STATUS_PAGE_H
#define PPS_STATUS_PAGE_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998 LTX Corporation
 *
 * PPS_STATUS_PAGE.H -- defines for the User TM driver
 *
 *  Revision:
 *
 *      09-02-18 rtp   Created this file from pvi_status_page.h and the design spec.
 *
 */
#include "include/pps.h"

/* ---- Structures ---- */


/*   NOTE:  if you make any changes to these structures, make sure to update
 *   the endian conversion done in ev_TM_cps.cxx
 */

/* PPS_RAIL_STATUS */
typedef struct
    {
    FLOAT global_vmax;        /* Volts */
    FLOAT global_vmin;        /* Volts */
    } PPS_RAIL_STATUS;


/* PPS_SEQ_STATUS */
typedef struct
    {
    FLOAT seq_mem_used;    /* %2.1F */
    FLOAT seq_mem_left;    /* %2.1F */
    LWORD seq_mem_size;    /* Kbytes */
    LWORD seq_state;

    LWORD pulse_enabled_chan_set;
    LWORD actual_pulse_chan_set;
    } PPS_SEQ_STATUS;


/* PPS_CHAN_STATUS */
typedef struct
    {
    FLOAT cap_comp;    /* uf */
    FLOAT timeout;
    FLOAT inv_cap_comp; /* 1/cap_comp used for FV in series */
    FLOAT inv_r_load;   /* 1/r_load, used for FI in parallel */

    FLOAT frc_value;   /* Volts, or Amps */
    FLOAT frc_vrange;  /* Volts */
    FLOAT frc_irange;  /* Amps */
    FLOAT meas_v_val;  /* Volts */

    FLOAT meas_i_val;  /* Amps */
    FLOAT meas_vrange; /* Volts */
    FLOAT meas_irange; /* Amps */
    FLOAT pmpc_temp;   /* Degrees Centigrade */

    FLOAT head_temp;   /* Degrees Centigrade */
    FLOAT r_load;
    FLOAT low_energy;
    FLOAT vmax_clamp;  /* clamps */

    FLOAT vmin_clamp;
    FLOAT imax_clamp;
    FLOAT imin_clamp;
    LWORD chan_group_set;

    LWORD site_number;
    LWORD misc_lword;

    WORD  cal_calbus_hf;
    WORD  cal_calbus_lf;
    WORD  cal_hf;
    WORD  cal_lf;

    WORD  cal_hs;
    WORD  cal_ls;
    WORD  cal_ms;
    WORD  cal_amm_hs;

    WORD  cal_amm_lf;
    WORD  cal_amm_ls;
    WORD  cal_value;
    WORD /* ePPS_RELAY      */ out_rly; /* open/closed */

    WORD /* ePPS_CONTROL    */ control; /* internal, external, ext_int, or gnd */
    WORD /* ePPS_MEAS_MODE  */ meas_mode; /* V, I, or V_I */
    WORD /* ePPS_RAIL_GATE  */ rail_gate; /* on/off */
    WORD /* ePPS_CBIT       */ cbit_state; /* Open/Closed */

    WORD /* ePPS_CBIT       */ cbit_rd_back; /* Open/Closed */
    WORD /* ePPS_VLOOP_COMP */ mode; /* min_settling, min_overshoot, min_risetime */
    WORD /* ePPS_FORCE_MODE */ frc_v_not_a; /* print V not A */
    WORD                       frc_unknown; /* V, I, or UNKNOWN */

    WORD /* ePPS_SENSE      */ low;
    WORD /* ePPS_SENSE      */ high;
    WORD /* ePPS_SENSE      */ measure;
    WORD /* ePPS_AMP_GATE   */ amplifier_gate;

    WORD /* ePPS_MULTI_CHAN */ chan_group_type;
    WORD /* eSITE_DISABLE   */ site_disable;
    WORD                       pps_enabled;
    WORD                       even_up; /* make it modulo 8 bytes */

    WORD  test0;
    WORD  test1;
    WORD  test2;
    WORD  test3;

    WORD  test4;
    WORD  test5;
    WORD  test6;
    WORD  test7;
    } PPS_CHAN_STATUS;

/* PPS_STATUS */
/*
This structure contains the data necessary to drive the PPS Status Page Display.
*/
typedef struct
    {
    PPS_CHAN_STATUS    chan_status[PPS_MAX_CHAN+2];/* must be first in struct */
    PPS_SEQ_STATUS     seq_status;
    PPS_RAIL_STATUS    rail_status;
    LWORD              actual_chan_set;
    LWORD              number_of_sites;
    LWORD              valid_status; /* cleared by sd_hw_status.c, set by pps_status.c */
    LWORD              spare_lwords[3];
    WORD               flag_conn;
    WORD               seq_clk_conn;
    WORD               seq_flag_state;
    WORD               spare_words[4];
    } PPS_STATUS;

#endif  /* PPS_STATUS_PAGE_H */
