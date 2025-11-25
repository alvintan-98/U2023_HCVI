#ifndef PARAM_C_STRUCT_H
#define PARAM_C_STRUCT_H
/* **************************************************************************
	Module: param_c_struct.h.
	Purpose: To supply parameter checking limits and function call pointers
		 for parameters in the RTLS routines.

	History:
	  1-17-90 .MED. Added ifdefs for Micromaster port.
	  2-16-90 .MED. Added dynamic config pointer (sp_config) to c-struct.
	  3-12-90 .MED. Added pin_def and register name checking routines.
	  3-26-90 .MED. Changed file name from reg_parameter_limits.c to param_c_struct.h.
	  10-29-92 vas  Added "drive_format_efm"
	  1-07-93 .KG.  Added support for cal align points to tester non-hardware support. 
      2-04-93 .KG.  Added better parameter checking instead of hard coded values. 
          3-30-93  vas  Revised for Delta Series
	  5-4-93   vas  Uncommented and revised EVp_PS_RNG1 for Delta Series
	  5-5-93   vas  Revised EVp_PS_RNG1 for Delta Series one more time
	 12-15-93  vas  Added EVp_FLT_VAL
	  5-17-94  vas  Added EVp_DEV_PIN_DEF and EVp_PWR_PIN_DEF
	  6-13-94  vas  Revised functions called for EVp_DEV_PIN_DEF and EVp_PWR_PIN_DEF
	  9-13-94  vas  Added EVp_AVERAGES
	  9-29-94  vas  Revised max limit for EVp_AVERAGES
	  9-09-96  vas  Revised EVp_UNIT_C for new enum RSEQ_SWAP_FROM
	 11-21-96  vas  Added special callback function column
	 01-05-98  vas  Added second special callback function column
	 01-29-98  bs   Deleted dtempnt
         06-12-98  jmd  Replaced PS1 with DPS1 for DNT
         11-24-98  vas  Added checks for Cadence VX250 Control ETICs (SPR LTXun01304)
         06-11-99  vas  Deleted unused evD_sys_reset (SPR LTXun04682)
         11-16-99  vas  Revised enum limit for EVp_DRIVER_MODE (SPR LTXun07741)
          5- 6-00  vas  Removed upper limit for EVp_AVERAGES (SPR LTXun10025)
        

   ************************************************************************** */


 EVx_SELECT( "param_start" , EVp_PARAM_START    , evP_std_int       , NULL            , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "i_range"     , EVp_PS_RNG1        , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -5.0           , 5.0           , "A" 	,0	,EVt_INVALID_REG),
 EVx_SELECT( "state"       , EVp_UNIT_C         , evP_std_int       , NULL            , NULL             , NULL             , EVe_UNIT_CONTROL , REMOVE         , RSEQ_SWAP_FROM, NULL 	,0	,EVt_INVALID_REG),
 EVx_SELECT( "delay"       , EVp_DLY            , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0		, 1.0           , "S" 	,0	,EVt_INVALID_REG),
 EVx_SELECT( "pin_def"     , EVp_PIN_DEF        , evP_pin_def       , NULL            , NULL             , NULL             , EVe_PG_NOT_ALLOC , 0.0            , EV_GROUP_END  , NULL 	,0	,EVt_INVALID_REG),
 EVx_SELECT( "reg_name"    , EVp_REG_NAME       , evP_reg_name      , NULL            , NULL             , NULL             , EVe_BAD_REG_NAME , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG),
 EVx_SELECT( "mutiples"    , EVp_MULTI_VAL      , evP_multi_value   , NULL            , NULL             , NULL             , EVe_MULTI_VALUES , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "pin_group"   , EVp_PIN_GROUP_MNG  , evP_pg_manager    , evD_pg_manager  , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG),
 EVx_SELECT( "size"        , EVp_PIN_GROUP_SIZE , evP_pg_size       , NULL            , NULL             , NULL             , EVe_PG_SMALL_SIZE, 0.0            , 1.0           , NULL	,0	, EVt_INVALID_REG),
 EVx_SELECT( "pin_map"     , EVp_PIN_MAP_CHECK  , evP_pin_map_check , NULL            , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "resource"    , EVp_RESOURCE_CNTL  , evP_std_int       , NULL            , NULL             , NULL             , EVe_BAD_RESOURCE , 0.0            , RESET_ALL     , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "result"      , EVp_RTTS_ERRORS    , evP_rtts_errors   , NULL            , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "result"      , EVp_TEST_RSLT      , evP_rtts_errors   , NULL            , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "crate"       , EVp_INIT_CRATES    , evP_std_int       , NULL            , NULL             , NULL             , EVe_BAD_CRATE    , HEAD_1         , ALL_CRATES    , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "init_control", EVp_INIT_MODE      , evP_std_int       , NULL            , NULL             , NULL             , EVe_INIT_MODE    , POWER_ON       , INIT_ONLY     , NULL	,0	,EVt_INVALID_REG ),
 EVx_SELECT( "pin_type"    , EVp_PIN_TYPE       , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , NORMAL_PIN     , NULL_PIN  , NULL	,0	, EVt_INVALID_REG),

 EVx_SELECT( "pin_mode"    , EVp_PIN_MODE       , evP_pin_mode      , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , NO_TERMINATION , ZRTD_PULL_DOWN_PIN , NULL ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "pin_type_flags", EVp_PT_FLAGS     , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0       , PT_MAX_FLAG , NULL	,0    	,EVt_INVALID_REG ),
 EVx_SELECT( "pin_dir"     , EVp_PIN_DIR        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , INPUT_PIN      , INHIBIT_CLOCK  , NULL     ,0	,EVt_INVALID_REG),
 EVx_SELECT( "pin_number"  , EVp_PIN_NUMBER     , evP_pin_number    , NULL            , NULL             , NULL             , EVe_BAD_PIN_NUMBER, 0.0           , 32767         , NULL    ,0		,EVt_INVALID_REG ),
 EVx_SELECT( "aux_relay"   , EVp_AUX_RELAY      , evP_aux_relay     , NULL            , NULL             , NULL             , EVe_NO_AUX_RELAY  , 0.0           , 0.0           , NULL    ,0		,EVt_INVALID_REG ),
 EVx_SELECT( "tester_pin"  , EVp_TESTER_PIN     , evP_tpin_number   , NULL            , NULL             , NULL             , EVe_BAD_TESTER_PIN, 0.0           , EVr_MAX_HWR   , NULL    ,0		,EVt_INVALID_REG ),
 EVx_SELECT( "dps_def"     , EVp_DPS_DEF        , evP_dps_def       , NULL            , NULL             , NULL             , EVe_DPS_NAME      , ev_FIRST_PS    , ev_LAST_PS   , NULL    ,0		,EVt_INVALID_REG),
 EVx_SELECT( "hcovi_def"   , EVp_HCOVI_DEF      , evP_hcovi_def     , NULL            , NULL             , NULL             , EVe_HCOVI_PINS_ERROR     , ev_FIRST_FX_PS    , ev_LAST_FX_PS   , NULL    ,0		,EVt_INVALID_REG),
 EVx_SELECT( "limit_check" , EVp_LIMIT_FAIL     , evP_limit_fail    , NULL            , NULL             , NULL             , EVe_LIMIT_FAIL    , 0.0           , 0.0           , NULL    ,0		,EVt_INVALID_REG ),
 EVx_SELECT( "range_check" , EVp_RANGE_FAIL     , evP_range_fail    , NULL            , NULL             , NULL             , EVe_RANGE_FAIL    , 0.0           , 0.0           , NULL    ,0		,EVt_INVALID_REG ),
 EVx_SELECT( "ch_control"  , EVp_CH_CONT        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , EV_CH_A       , EV_CH_ALL     , NULL	    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "mux_pair"    , EVp_MUX_PIN        , evP_mux_pair      , NULL            , NULL             , NULL             , EVe_UNKNOWN       , 0.0           , 0.0           , NULL	    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "pin_state"   , EVp_PIN_STATE      , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , LS_OFF        , LS_VALID_LEVEL       , NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "relay_cntl"  , EVp_RELAY_CNTL     , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , 0.0           , CALBUSHI , NULL	    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "patt_control" , EVp_PATT_C        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , EV_PATT_NORM  , EV_PATT_ALL , NULL    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "driver_mode" , EVp_DRIVER_MODE    , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , EV_DRIVER_ANRZ, EV_DRIVER_STATIC_HIZ , NULL    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "strobe_mode" , EVp_STROBE_MODE    , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , EV_STROBE_NORM, EV_STROBE_LEVEL , NULL    ,0	 ,EVt_INVALID_REG),
 EVx_SELECT( "cbits_def"     , EVp_CBITS_DEF    , evP_cbits_def     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , FIRST_CBIT    , FIRST_CBIT+MAX_CBIT-1, NULL    ,0	,EVt_INVALID_REG),
 EVx_SELECT( "drive_format_efm", EVp_DRIVE_FORMAT_EFM , evP_std_int , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , EV_DRIVE_EFM_RZ, EV_DRIVE_EFM_RTC , NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "sig_pin_def" , EVp_SIG_PIN_DEF    , evP_sig_pin_check , NULL            , NULL             , NULL             , EVe_PG_NOT_SIG   , 0.0            , EV_GROUP_END  , NULL    ,0		,EVt_INVALID_REG),
 EVx_SELECT( "pwr_pin_def" , EVp_PWR_PIN_DEF    , evP_pwr_pin_check , NULL            , NULL             , NULL             , EVe_PG_NOT_PWR   , 0.0            , EV_GROUP_END  , NULL    ,0		, EVt_INVALID_REG),

 EVx_SELECT( "VX_DP_number" , EVp_DP_NUM        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , 0             , 3       , NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "VX_DP_flag  " , EVp_DP_FLAG       , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , 1             , 3       , NULL    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "VX_DP_timeout" , EVp_DP_TIMEOUT   , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR   , 0.0           , 30.0    , "S"     ,0	,EVt_INVALID_REG ),

	/******** Non-Tester Hardware type enums **********/
 EVx_SELECT( "pin_filter"  , EVp_PIN_FILT       , evP_pin_def       , NULL            , NULL             , NULL             , EVe_PG_NOT_ALLOC , 0.0            , EV_GROUP_END, NULL    ,0	,EVt_INVALID_REG),
 EVx_SELECT( "pin_unfilter", EVp_PIN_UNFILT     , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, NULL ,0        ,EVt_INVALID_REG ),
 EVx_SELECT( "SetBFT", 	     EVp_SETBFT         , evP_CalID_Limits  , NULL            , NULL             , NULL             , EVe_UNRESOLVED_CAL, 0.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),

 EVx_SELECT( "SetZID", 	     EVp_SET_ZID        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP",          EVp_NOP            , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP_DT1",      EVp_NOP_DT1        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP_DT2",      EVp_NOP_DT2        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP_DT3",      EVp_NOP_DT3        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP_DT4",      EVp_NOP_DT4        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "NOP_CT1",      EVp_NOP_CT1        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "NOP_CT2",      EVp_NOP_CT2        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "S"    ,0	,EVt_INVALID_REG),

 EVx_SELECT( "Stored_State", EVp_SS_EXEC        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "FlowNodeID",   EVp_FLOWNODE_ID    , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , TR_MIN_PARAM_LIMIT, TR_MAX_PARAM_LIMIT, NULL    ,0	,EVt_INVALID_REG ),

 EVx_SELECT( "CalPtVrefVih", EVp_CP_VREF_VIH    , evP_cal_io_levels , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG), 
 EVx_SELECT( "CalPtVrefVil", EVp_CP_VREF_VIL    , evP_cal_io_levels , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG),
 EVx_SELECT( "CalPtVihVref", EVp_CP_VIH_VREF    , evP_cal_io_levels , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "CalPtVilVref", EVp_CP_VIL_VREF    , evP_cal_io_levels , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "CalPtVilVih",  EVp_CP_VIL_VIH     , evP_cal_data_levels,NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "CalPtVihVil",  EVp_CP_VIH_VIL     , evP_cal_data_levels,NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "V"    ,0	,EVt_INVALID_REG ),

 EVx_SELECT( "float_val",    EVp_FLT_VAL        , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -BAD_FLOAT_NUMBER, BAD_FLOAT_NUMBER, NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "averages"    , EVp_AVERAGES       , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 1              , TR_NO_INT, NULL    ,0	, EVt_INVALID_REG),

 EVx_SELECT( "T13_Rz",       EVp_T13_RZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T13_Ro",       EVp_T13_RO 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T13_Sbc",      EVp_T13_SBC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "T13_Nrz",      EVp_T13_NRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T23_Rz",       EVp_T23_RZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	 ,EVt_INVALID_REG),
 EVx_SELECT( "T23_Ro",       EVp_T23_RO 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T23_Sbc",      EVp_T23_SBC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T23_Nrz",      EVp_T23_NRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "T24_Dc",       EVp_T24_NC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T24_Arz",      EVp_T24_ARZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T24_Frz",      EVp_T24_FRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T24_Anrz",     EVp_T24_ANRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Rz_Dc",    EVp_T14_RZ_NC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T14_Ro_Dc",    EVp_T14_RO_NC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T14_Sbc_Dc",   EVp_T14_SBC_NC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG),
 EVx_SELECT( "T14_Nrz_Dc",   EVp_T14_NRZ_NC 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "T14_Rz_Arz",   EVp_T14_RZ_ARZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "T14_Ro_Arz",   EVp_T14_RO_ARZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Sbc_Arz",  EVp_T14_SBC_ARZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Nrz_Arz",  EVp_T14_NRZ_ARZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	 ,EVt_INVALID_REG),
 EVx_SELECT( "T14_Rz_Frz",   EVp_T14_RZ_FRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Ro_Frz",   EVp_T14_RO_FRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Sbc_Frz",  EVp_T14_SBC_FRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG),
 EVx_SELECT( "T14_Nrz_Frz",  EVp_T14_NRZ_FRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG	 ),
 EVx_SELECT( "T14_Rz_ANrz",  EVp_T14_RZ_ANRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Ro_ANrz",  EVp_T14_RO_ANRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "T14_Sbc_ANrz", EVp_T14_SBC_ANRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	, EVt_INVALID_REG),
 EVx_SELECT( "T14_Nrz_ANrz", EVp_T14_NRZ_ANRZ 	, evP_marker_combos , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0, "S"    ,0	,EVt_INVALID_REG ),


 EVx_SELECT( "suspend"     , EVp_SUSPEND        , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 1.0            , 6.0, NULL    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "PinVoltage"  , EVp_PIN_VOLTAGE    , evP_std_levels    , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -15.99         , 15.99, "V"   ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "PinCurrent"  , EVp_PIN_CURRENT    , evP_std_levels    , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -1.00           ,1.00 , "A"   ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "FREQ_limit"  , EVp_FREQ_LIM       , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 1.0,   "Hz"  ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "GateTime(SampleSize/FrequencyRange)",
                             EVp_FREQ_GATETIME  , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0    , TR_NO_FLOAT, "S"     ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "SyncBus_Trig", EVp_SYNCBUS_TRIG   , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -1.0           , 1.0, "S"     ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "Vx_Trigger",   EVp_VX_TRIGGER     , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , TR_MIN_PARAM_LIMIT, TR_MAX_PARAM_LIMIT, NULL ,0 ,EVt_INVALID_REG ),

 EVx_SELECT( "SeqDummy",     EVp_SEQ_DUMMY      , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),
 
 EVx_SELECT( "vil",          EVp_VIL_HSIO       , evP_hsio_levels   , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , TR_NO_INT, "V"    ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "HsioFrequency",EVp_FREQ_HSIO      , evP_hsio_freq     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 100.0e+6       , 6.4e+9,    "Hz"   ,0	,EVt_INVALID_REG ),

 EVx_SELECT( "MasterClock",  EVp_MASTER_CLOCK   , evP_std_float     , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , 0.0            , 2.25e15,    NULL   ,0	,EVt_INVALID_REG ),
 EVx_SELECT( "LevelsID",     EVp_LEVELS_ID      , evP_std_int       , NULL            , NULL             , NULL             , EVe_LIMIT_ERROR  , -1.0            , TR_NO_INT, NULL    ,0	,EVt_INVALID_REG ),
 
 EVx_SELECT( "param_end"   , EVp_PARAM_END      , evP_std_int       , NULL            , NULL             , NULL             , EVe_UNKNOWN      , 0.0            , 1.0           , NULL    ,0	,EVt_INVALID_REG )

#endif		/* ifndef PARAM_C_STRUCT_H */
