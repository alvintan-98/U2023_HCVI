#ifndef PARAM_ENUMS_H
#define PARAM_ENUMS_H

/* *****************************************************************************

  COPYRIGHT (C) Trillium A Division of LTX 1989.  All rights reserved.

  CREATED BY:  Mark Deome,  Nov 1989

  PURPOSE:  PARAM_ENUMS.H contains the RTLS parameter enumeration extensions for
		the reg_limits array used in the RTLS parameter checking software.

	NOTE: The entries in the enum rtls_param_names_t must match the list in
	      the file 'param_c_struct.h' (which is "included" at the end of the
	      reg_limits array).

  HISTORY:
	3-26-90 .MED.	Moved from within param_limits.h (changed to rtls_params.h).
	10-30-92 vas    Added EVp_DRIVE_FORMAT_EFM
	1-07-93 .KG.    Added enums to support cal align points to non-tester hardware section.
    2-04-93 .KG.    Added declarations for cal align voltage limit checking.
        3-24-93  vas    Revised for Delta Series
       12-15-93  vas    Added EVp_FLT_VAL
        5-17-94  vas    Added EVp_SIG_PIN_DEF and EVp_PWR_PIN_DEF
	6-13-94  vas    Added evP_sig_pin_check() and evP_pwr_pin_check()
	9-13-94  vas    Added EVp_AVERAGES
       11-18-98  vas    Added EVp_DP_NUM, EVp_DP_FLAG and EVp_DP_TIMEOUT (SPR LTXun01304)
       06-14-04   ss    Added EVp_FREQ_LIM

   ***************************************************************************** */

#ifndef TR_TYPEDEFS
#include "tr_typedefs.h"
#endif

#include "reg_arrays.h"


/* ***************************************************************************** */
/* Delta-Series  parameter enumeration */
/* ***************************************************************************** */

enum  rtls_param_names_t {
  EVp_PARAM_START = LAST_REG+1,		/* start of add on parameters */
  EVp_PS_RNG1,
  EVp_UNIT_C,
  EVp_DLY,
  EVp_PIN_DEF,				/* pin_groups */
  EVp_REG_NAME,				/* primitives */
  EVp_MULTI_VAL,			/* pin_groups */
  EVp_PIN_GROUP_MNG,
  EVp_PIN_GROUP_SIZE,
  EVp_PIN_MAP_CHECK,
  EVp_RESOURCE_CNTL,			/* system_reset */
  EVp_RTTS_ERRORS,			/* returned error processor */
  EVp_TEST_RSLT,			/* test result processor */
  EVp_INIT_CRATES,			/* initialize_tester crate map */
  EVp_INIT_MODE,			/* initialize_tester mode */
  EVp_PIN_TYPE,				/* pin_type check */
  EVp_PIN_MODE,				/* pin_mode check */
  EVp_PT_FLAGS,				/* pin_type flag check */
  EVp_PIN_DIR,				/* pin_dir check */
  EVp_PIN_NUMBER,			/* valid pin_number check */
  EVp_AUX_RELAY,			/* valid channel that contains an aux relay */
  EVp_TESTER_PIN,			/* valid tester_pin check */
  EVp_DPS_DEF,				/* valid dps_number check */
  EVp_HCOVI_DEF,                        /* valid HCOVI check */
  EVp_LIMIT_FAIL,			/* failure on limit relationship check */
  EVp_RANGE_FAIL,			/* failure on range relationship check */
  EVp_CH_CONT,				/* PPMU channel control check */
  EVp_MUX_PIN,				/* Mux pair check */
  EVp_PIN_STATE,			/* set_pins pin_state control */
  EVp_RELAY_CNTL,			/* connect - disconnect relay control */
  EVp_PATT_C,				/* pattern control */
  EVp_DRIVER_MODE,			/* driver mode check */
  EVp_STROBE_MODE,			/* strobe mode check */
  EVp_CBITS_DEF,			/* cbits check */
  EVp_DRIVE_FORMAT_EFM,                 /* EFM drive format check */
  EVp_SIG_PIN_DEF,                      /* signal pins only pin group check */
  EVp_PWR_PIN_DEF,                      /* power pins only pin group check */
  
  EVp_DP_NUM,                           /* Digital Pins Controller instance check */
  EVp_DP_FLAG,                          /* Digital Pins Controller flag number check */
  EVp_DP_TIMEOUT,                       /* Digital Pins Controller time out value check */

	/****** Non-tester hardware related enums **********/
  EVp_PIN_FILT,				/* Do Pin Filter CAR dispatch */
  EVp_PIN_UNFILT,			/* Undo Pin Filter CAR dispatch */
  EVp_SETBFT,				/* Set the current working BFT */

  EVp_SET_ZID,				/* Enable zipper map table */
  EVp_NOP,				/* stuff for Waco to WidManager */
  EVp_NOP_DT1,
  EVp_NOP_DT2,
  EVp_NOP_DT3,
  EVp_NOP_DT4,
  EVp_NOP_CT1,
  EVp_NOP_CT2,

  EVp_SS_EXEC,				/* execute a stored state */
  EVp_FLOWNODE_ID,			/* communicate present FlowNode to TPA */

  EVp_CP_VREF_VIH,                      /* cal point between vref and vih */
  EVp_CP_VREF_VIL,                      /* cal point between vref and vil */
  EVp_CP_VIH_VREF,                      /* cal point between vih and vref */
  EVp_CP_VIL_VREF,                      /* cal point between vil and vref */
  EVp_CP_VIL_VIH,                       /* cal point between vil and vih */
  EVp_CP_VIH_VIL,                       /* cal point between vih and vil */
  EVp_FLT_VAL,                          /* floating point value check */
  EVp_AVERAGES,                         /* number of samples to average for a measurement */

	/* The following are marker combinations used to identify formats to the Object Interpretters */
  EVp_T13_RZ,				/* T1 / T3 RZ format */
  EVp_T13_RO,				/* T1 / T3 RO format */
  EVp_T13_SBC,				/* T1 / T3 SBC format */
  EVp_T13_NRZ,				/* T1 / T3 NRZ format */
  EVp_T23_RZ,				/* T2 / T3 RZ format */
  EVp_T23_RO,				/* T2 / T3 RO format */
  EVp_T23_SBC,				/* T2 / T3 SBC format */
  EVp_T23_NRZ,				/* T2 / T3 NRZ format */
  EVp_T24_NC,				/* T2 / T4 No IO */
  EVp_T24_ARZ,				/* T2 / T4 ARZ IO */
  EVp_T24_FRZ,				/* T2 / T4 FRZ IO */
  EVp_T24_ANRZ,				/* T2 / T4 ANRZ IO */
  EVp_T14_RZ_NC,			/* T1 / T1 - RZ / NC */
  EVp_T14_RO_NC,			/* T1 / T1 - RO / NC */
  EVp_T14_SBC_NC,			/* T1 / T1 - SBC / NC */
  EVp_T14_NRZ_NC,			/* T1 / T1 - NRZ / NC */
  EVp_T14_RZ_ARZ,			/* T1 / T1 - RZ / ARZ */
  EVp_T14_RO_ARZ,			/* T1 / T1 - RO / ARZ */
  EVp_T14_SBC_ARZ,			/* T1 / T1 - SBC / ARZ */
  EVp_T14_NRZ_ARZ,			/* T1 / T1 - NRZ / ARZ */
  EVp_T14_RZ_FRZ,			/* T1 / T1 - RZ / FRZ */
  EVp_T14_RO_FRZ,			/* T1 / T1 - RO / FRZ */
  EVp_T14_SBC_FRZ,			/* T1 / T1 - SBC / FRZ */
  EVp_T14_NRZ_FRZ,			/* T1 / T1 - NRZ / FRZ */
  EVp_T14_RZ_ANRZ,			/* T1 / T1 - RZ / ANRZ */
  EVp_T14_RO_ANRZ,			/* T1 / T1 - RO / ANRZ */
  EVp_T14_SBC_ANRZ,			/* T1 / T1 - SBC / ANRZ */
  EVp_T14_NRZ_ANRZ,			/* T1 / T1 - NRZ / ANRZ */

  EVp_SUSPEND,				/* set up the pin state during multisite suspend */
  EVp_PIN_VOLTAGE,			/* Dummy register for PinVoltage constraint checking */
  EVp_PIN_CURRENT,			/* Dummy register for PinCurrent constraint checking */
  EVp_FREQ_LIM,                         /* Dummy register for Frequency constraint checking */
  EVp_FREQ_GATETIME,                    /* Dummy register for Frequency constraint checking */
  EVp_SYNCBUS_TRIG,                     /* used to setup sync bus */
  EVp_VX_TRIGGER,                       /* used to setup the vx trigger by the mcl */

  EVp_SEQ_DUMMY,                        /* Dummy place holder for cps power sequence */
                                        
  EVp_VIL_HSIO,				/* used for HSIO Vil level. */
  EVp_FREQ_HSIO,			/* used for HSIO Frequency parameter checking. */

  EVp_MASTER_CLOCK,			/* used to convey master clock setting to system driver */
  EVp_LEVELS_ID,			/* used to convey start of Levels object in MCL */

  EVp_PARAM_END			/* should always be last functional enumeration */

	/***** Non-effective enumerations used as tokens ****/


};

/* ***************************************************************************** */
/* Delta-Series routine declarations */
/* ***************************************************************************** */



#ifdef ENVISION_TC
/* ***************************************************************************** */
/* non-system dependant routine declarations */
/* ***************************************************************************** */

#if defined __STDC__  || defined C_PLUSPLUS

  tr_error_codes_t evP_ps_name(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pin_def(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_CalID_Limits(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_reg_name(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_multi_value(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pg_manager(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_sig_pin_check(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pwr_pin_check(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pg_size(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pin_map_check(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_aux_relay(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_SDIRNG(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_SCIRNG(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_rtts_errors(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_iol_range(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_ioh_range(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pin_number(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_tpin_number(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_dps_def(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_hcovi_def(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_limit_fail(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_range_fail(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_mux_pair(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_cbits_def(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_pin_mode(ev_param_union_t value, reg_names *param, int32 unit);

  tr_error_codes_t evP_cal_io_levels(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_cal_data_levels(ev_param_union_t value, reg_names *param, int32 unit);

  tr_error_codes_t evP_marker_combos(ev_param_union_t value, reg_names *param, int32 unit);

  tr_error_codes_t evD_pg_manager(int32 unit, ev_param_union_t value);
  tr_error_codes_t evD_sys_reset(int32 unit, ev_param_union_t value);
  tr_error_codes_t evD_test_rslt(int32 unit, ev_param_union_t value);
  tr_error_codes_t evD_iol_range(int32 unit, ev_param_union_t value);
  tr_error_codes_t evD_ioh_range(int32 unit, ev_param_union_t value);

  tr_error_codes_t evP_hsio_levels(ev_param_union_t value, reg_names *param, int32 unit);
  tr_error_codes_t evP_hsio_freq(ev_param_union_t value, reg_names *param, int32 unit);



#endif 			/* if defined ... */

#endif			/* ifdef ENVISION_TC */

#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif

#endif		/* ifndef PARAM_ENUMS_H */
