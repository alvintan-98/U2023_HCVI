/*******************************************************************************
**  This header file is the property of LTX Corporation.
**
**      Copyright 1986 - 1995 LTX Corporation
**
**  TMU_FCTTAB.H -- Opcodes for the TMU, to be processed into a
**                  branch table by "offset_functab"
**
**                  In global_opcodes.h, TM_MAX_GLOBAL_OP defined as 63
**
** REVISION HISTORY:
**  97-04-01   ctucker  added tmu plus functions
**  95-07-25   bkd      Added TMU_TMUX_CONN_SA and TMU_TMUX_DCONN_SA
**  03-31-92    pk      add TMU_START_AVERAGE, TMU_START_NO_AVERAGE *      
**  11-06-90    pk      add TMU_ST_PERIOD
**  10-04-90    pk      add TMU_COMP_DISCONN
**  09-28-90    pk      add TMU_PM_CLK_DISCONN
**  02-26-90    DRE     Changed "TMU_PREP_FAST_MEAS" to "prep_fast" routine
**  01-16-90    ALEX    Added "TMU_PREP_FAST_MEAS" as "ill_opcode".
**  11-02-87    DB      use TM library set, read routines
**  10-20-87    DB      use TM library set_debug
**  10-14-87    DB      removing tmu_manst & tmu_msman
**  10-06-87    DB      make everything hang off TM_MAX_GLOBAL_OP.
**                      that means EVERYTHING has to for
**                      offset_functab to work properly.
**  06-30-87    DB      opcodes for manual start, measure
**  02-13-87    DB      add opcodes for debugging hardware 
**  11-21-86    DB      create file from old tmu_opcodes.h
********************************************************************************
*/

#define TMU_EOAP                     TM_MAX_GLOBAL_OP + 1      /* eoap */
#define TMU_ST_LADR                  TM_MAX_GLOBAL_OP + 2      /* tm_set_lword */
#define TMU_ST_WADR                  TM_MAX_GLOBAL_OP + 3      /* tm_set_word */ 
#define TMU_ST_FADR                  TM_MAX_GLOBAL_OP + 4      /* tm_set_lword */ 
#define TMU_RD_LADR                  TM_MAX_GLOBAL_OP + 5      /* read_lword */ 
#define TMU_RD_WADR                  TM_MAX_GLOBAL_OP + 6      /* read_word */ 
#define TMU_RD_FADR                  TM_MAX_GLOBAL_OP + 7      /* read_lword */ 
#define TMU_LEFT_HEAD_CONN           TM_MAX_GLOBAL_OP + 8      /* left_head_tmu_conn */ 
#define TMU_RIGHT_HEAD_CONN          TM_MAX_GLOBAL_OP + 9      /* right_head_tmu_conn */ 
#define TMU_PRT_RELAY               TM_MAX_GLOBAL_OP + 10      /* prt_relay_tmu */ 
#define TMU_COMP_CONN               TM_MAX_GLOBAL_OP + 11      /* comp_tmu_conn */ 
#define TMU_FILT_CONN               TM_MAX_GLOBAL_OP + 14      /* filt_tmu_conn */ 
#define TMU_INP_CH_CONN             TM_MAX_GLOBAL_OP + 17      /* inp_ch_tmu_conn */ 
#define TMU_MAX_CH_CONN             TM_MAX_GLOBAL_OP + 18      /* max_ch_tmu_conn */ 
#define TMU_HYST_CONN               TM_MAX_GLOBAL_OP + 19      /* hyst_tmu_conn */ 
#define TMU_LEVEL_CONN              TM_MAX_GLOBAL_OP + 20      /* level_tmu_conn */
#define TMU_NO_LEVEL_CONN           TM_MAX_GLOBAL_OP + 21      /* no_level_tmu_conn */ 
#define TMU_SSG_CONN                TM_MAX_GLOBAL_OP + 22      /* ssg_tmu_conn */ 
#define TMU_SSG_SLOPE_CONN          TM_MAX_GLOBAL_OP + 23      /* ssg_slope_tmu_conn */
#define TMU_HW_CLK_CONN             TM_MAX_GLOBAL_OP + 26      /* hw_clk_tmu_conn */ 
#define TMU_HW_CLK_SLOPE_CONN       TM_MAX_GLOBAL_OP + 27      /* hw_clk_slope_tmu_conn */ 
#define TMU_HW_CLK_HCOUNT_CONN      TM_MAX_GLOBAL_OP + 28      /* hw_clk_hcount_tmu_conn */ 
#define TMU_HW_CLK_WCOUNT_CONN      TM_MAX_GLOBAL_OP + 29      /* hw_clk_wcount_tmu_conn */ 
#define TMU_HW_CLK_REPEAT_CONN      TM_MAX_GLOBAL_OP + 30      /* hw_clk_repeat_tmu_conn */ 
#define TMU_HW_HTIME_CONN           TM_MAX_GLOBAL_OP + 31      /* hw_htime_tmu_conn */ 
#define TMU_SET_INTERVAL_MODE       TM_MAX_GLOBAL_OP + 33      /* int_tmu_mode */ 
#define TMU_SET_NEG_TIME_MODE       TM_MAX_GLOBAL_OP + 34      /* neg_time_tmu_mode */ 
#define TMU_SET_COUNT_MODE          TM_MAX_GLOBAL_OP + 35      /* count_tmu_mode */ 
#define TMU_SET_DIGITIZE_MODE       TM_MAX_GLOBAL_OP + 36      /* digitize_tmu_mode */ 
#define TMU_SET_TIMEOUT             TM_MAX_GLOBAL_OP + 37      /* timeout_tmu_mode */ 
#define TMU_START                   TM_MAX_GLOBAL_OP + 38      /* start_tmu */ 
#define TMU_ST_HW                   TM_MAX_GLOBAL_OP + 39      /* st_hw_tmu */ 
#define TMU_ST_GATED                TM_MAX_GLOBAL_OP + 40      /* st_gated_tmu */ 
#define TMU_ST_HW_GATED             TM_MAX_GLOBAL_OP + 41      /* st_hw_gated_tmu */ 
#define TMU_MEAS                    TM_MAX_GLOBAL_OP + 42      /* meas_tmu */ 
#define TMU_STATUS                  TM_MAX_GLOBAL_OP + 43      /* display_tmu */ 
#define TMU_DIG_TRIG_CONN           TM_MAX_GLOBAL_OP + 44      /* dig_trig_tmu_conn */ 
#define TMU_DIG_CLK_CONN            TM_MAX_GLOBAL_OP + 45      /* dig_clk_tmu_conn */ 
#define TMU_DIG_CLK_SLOPE_CONN      TM_MAX_GLOBAL_OP + 46      /* dig_cl_slope_conn */
#define TMU_SOFT_INIT               TM_MAX_GLOBAL_OP + 47      /* soft_init_tmu */ 
#define TMU_SOFT_CAL                TM_MAX_GLOBAL_OP + 48      /* soft_cal_tmu */ 
#define TMU_IN_RELAY_CONN           TM_MAX_GLOBAL_OP + 49      /* in_relay_tmu_conn */ 
#define TMU_STORE_STATE             TM_MAX_GLOBAL_OP + 50      /* store_state */ 
#define TMU_RESTORE_STATE           TM_MAX_GLOBAL_OP + 51      /* restore_state */ 
#define TMU_DRV_CLK_CONN            TM_MAX_GLOBAL_OP + 52      /* drv_clk_tmu_conn */ 
#define TMU_MSK_ALARMS              TM_MAX_GLOBAL_OP + 53      /* mask_alarms */ 
#define TMU_UNMSK_ALARMS            TM_MAX_GLOBAL_OP + 54      /* unmask_alarms */ 
#define TMU_UPGRD_ALARMS            TM_MAX_GLOBAL_OP + 55      /* upgrade_alarms */ 
#define TMU_DNGRD_ALARMS            TM_MAX_GLOBAL_OP + 56      /* downgrade_alarms */ 
#define TMU_RD_ALARMS               TM_MAX_GLOBAL_OP + 57      /* tm_rd_alarms */
#define TMU_NOM_CAL                 TM_MAX_GLOBAL_OP + 58      /* soft_nom_ld_cal */
#define TMU_LOAD_CAL                TM_MAX_GLOBAL_OP + 59      /* soft_ld_cal */
#define TMU_STOP                    TM_MAX_GLOBAL_OP + 62      /* stop_tmu_counter */
#define TMU_DIG_CLEAR               TM_MAX_GLOBAL_OP + 63      /* dig_clear */
#define TMU_PREP_FAST_MEAS          TM_MAX_GLOBAL_OP + 64      /* prep_fast */
#define TMU_SET_DEBUG               TM_MAX_GLOBAL_OP + 67      /* set_debug */
#define TMU_PM_CLK_DISCONN          TM_MAX_GLOBAL_OP + 68      /* tmu_pm_disconn */
#define TMU_COMP_DISCONN            TM_MAX_GLOBAL_OP + 69      /* tmu_comp_disconn */
#define TMU_ST_PERIOD               TM_MAX_GLOBAL_OP + 70      /* tmu_st_period */
#define TMU_START_AVERAGE           TM_MAX_GLOBAL_OP + 71      /* tmu_st_average */
#define TMU_START_NO_AVERAGE        TM_MAX_GLOBAL_OP + 72      /* tmu_st_average */
#define TMU_TMUX_CONN_SA            TM_MAX_GLOBAL_OP + 73      /* tmu_tmux_conn_sa */ 
#define TMU_TMUX_DCONN_OUT          TM_MAX_GLOBAL_OP + 74      /* tmu_tmux_dconn_out */

#define TMU_GP_INIT                 TM_MAX_GLOBAL_OP + 75      /* tmuplus_not_yet */
#define TMU_GP_UNT_UNL              TM_MAX_GLOBAL_OP + 76      /* tmuplus_not_yet */
#define TMU_GP_TRIGGER              TM_MAX_GLOBAL_OP + 77      /* tmuplus_not_yet */
#define TMU_GP_SDCL                 TM_MAX_GLOBAL_OP + 78      /* tmuplus_not_yet */
#define TMU_GP_DCL                  TM_MAX_GLOBAL_OP + 79      /* tmuplus_not_yet */
#define TMU_GP_TALK                 TM_MAX_GLOBAL_OP + 80      /* tmuplus_not_yet */
#define TMU_GP_LISTEN               TM_MAX_GLOBAL_OP + 81      /* tmuplus_not_yet */
#define TMU_GP_RD_SRQ               TM_MAX_GLOBAL_OP + 82      /* tmuplus_not_yet */

#define TMU_PLUS_MEAS_TIME             TM_MAX_GLOBAL_OP + 83      /* tmuplus_meas_time */
#define TMU_PLUS_FILTER_MIN             TM_MAX_GLOBAL_OP + 84      /* tmuplus_filter_min */
#define TMU_PLUS_FILTER_MAX             TM_MAX_GLOBAL_OP + 85      /* tmuplus_filter_max */
#define TMU_PLUS_SAMPLE_SIZE           TM_MAX_GLOBAL_OP + 86      /* tmuplus_sample_size */
#define TMU_PLUS_CHAN_ID               TM_MAX_GLOBAL_OP + 87      /* tmuplus_chan_id */

#define TMU_PLUS_MEAS_STROBE_V        TM_MAX_GLOBAL_OP + 88      /* tmuplus_meas_strobe_v */
#define TMU_PLUS_STROBE_V_START      TM_MAX_GLOBAL_OP + 89     /* tmuplus_strobe_v_start */
#define TMU_PLUS_STROBE_V_STOP       TM_MAX_GLOBAL_OP + 90     /* tmuplus_strobe_v_stop */
#define TMU_PLUS_STROBE_V_STEP     TM_MAX_GLOBAL_OP + 91     /* tmuplus_strobe_v_step */

#define TMU_PLUS_START                 TM_MAX_GLOBAL_OP + 92     /* tmuplus_start */
#define TMU_PLUS_STORE_STATE           TM_MAX_GLOBAL_OP + 93     /* tmuplus_store_ss */
#define TMU_PLUS_LOAD_STATE            TM_MAX_GLOBAL_OP + 94     /* tmuplus_load_ss */

#define TMU_PLUS_CONNECT               TM_MAX_GLOBAL_OP + 95     /* tmuplus_dtsrx_connection */
#define TMU_PLUS_START_LEVEL           TM_MAX_GLOBAL_OP + 96     /* tmuplus_set_start_level */
#define TMU_PLUS_STOP_LEVEL            TM_MAX_GLOBAL_OP + 97     /* tmuplus_set_stop_level */

#define TMU_PLUS_SET_TIMEOUT               TM_MAX_GLOBAL_OP + 98     /* tmuplus_set_timeout */  

#define TMU_PLUS_GET_TIME_AVE          TM_MAX_GLOBAL_OP + 99     /* tmuplus_get_time_ave */
#define TMU_PLUS_GET_TIME_JITTER       TM_MAX_GLOBAL_OP + 100     /* tmuplus_get_time_jitter */
#define TMU_PLUS_GET_TIME_MIN          TM_MAX_GLOBAL_OP + 101     /* tmuplus_get_time_min */
#define TMU_PLUS_GET_TIME_MAX          TM_MAX_GLOBAL_OP + 102     /* tmuplus_get_time_max */
#define TMU_PLUS_GET_TIME_STD_DEV      TM_MAX_GLOBAL_OP + 103     /* tmuplus_get_time_jitter */
#define TMU_PLUS_GET_TIME_RANGE        TM_MAX_GLOBAL_OP + 104     /* tmuplus_get_time_range */
#define TMU_PLUS_GET_VOLTAGE_MAX       TM_MAX_GLOBAL_OP + 106     /* tmuplus_get_strobe_v_max */
#define TMU_PLUS_GET_VOLTAGE_MIN       TM_MAX_GLOBAL_OP + 107     /* tmuplus_get_strobe_v_min */
#define TMU_PLUS_GET_VOLTAGE_STD_DEV   TM_MAX_GLOBAL_OP + 108 /* tmuplus_get_strobe_v_std_dev */
#define TMU_PLUS_GET_VOLTAGE_AVE       TM_MAX_GLOBAL_OP + 109     /* tmuplus_get_strobe_v_ave */
#define TMU_PLUS_GET_VOLTAGE_DATA    TM_MAX_GLOBAL_OP + 110 /* tmuplus_get_strobe_v_all_data */
#define TMU_PLUS_GET_TIME_DATA         TM_MAX_GLOBAL_OP + 111 /* tmuplus_get_time_all_data */
#define TMU_PLUS_GET_UNCAL_TIME_DATA   TM_MAX_GLOBAL_OP + 112 /* tmuplus_not_yet */
#define TMU_PLUS_GET_TIME_CAL_FACTOR   TM_MAX_GLOBAL_OP + 113 /* tmuplus_get_time_all_data */

#define TMU_PLUS_ARM_MODE              TM_MAX_GLOBAL_OP + 114    /* tmuplus_arming_mode */
#define TMU_PLUS_ARM_SEQ               TM_MAX_GLOBAL_OP + 115    /* tmuplus_arming_seq */
#define TMU_PLUS_ARM_START_CHAN        TM_MAX_GLOBAL_OP + 116    /* tmuplus_arm_start_chan */
#define TMU_PLUS_ARM_STOP_CHAN         TM_MAX_GLOBAL_OP + 117    /* tmuplus_arm_stop_chan */
#define TMU_PLUS_ARM1_EDGE             TM_MAX_GLOBAL_OP + 118    /* tmuplus_arm1_edge */
#define TMU_PLUS_ARM2_EDGE             TM_MAX_GLOBAL_OP + 119    /* tmuplus_arm2_edge */
#define TMU_PLUS_STOP_COUNT            TM_MAX_GLOBAL_OP + 120    /* tmuplus_stop_count */
#define TMU_PLUS_START_COUNT           TM_MAX_GLOBAL_OP + 121    /* tmuplus_start_count */
#define TMU_PLUS_ARM_GATING            TM_MAX_GLOBAL_OP + 122    /* tmuplus_gating */ 

#define TMU_PLUS_INIT             TM_MAX_GLOBAL_OP + 123         /* tmuplus_init */
#define TMU_PLUS_LTXMON           TM_MAX_GLOBAL_OP + 124         /* tmuplus_trap_2_ltxmon */
#define TMU_PLUS_GET_BUG_BUF      TM_MAX_GLOBAL_OP + 125         /* tmuplus_get_bug_buf */
#define TMU_PLUS_STATUS             TM_MAX_GLOBAL_OP + 126   /* tmuplus_status */ 

#define TMU_PLUS_GET_SAMPLE_COUNT       TM_MAX_GLOBAL_OP + 127   /* tmuplus_get_time_sample_size */ 
#define TMU_PLUS_SET_DELAY_REG    TM_MAX_GLOBAL_OP + 129   /* tmuplus_set_muxed_delay_reg */
#define TMU_PLUS_SET_MUXED_CHAN_DELAY    TM_MAX_GLOBAL_OP + 130   /* tmuplus_set_muxed_delay_float */ 
#define TMU_PLUS_SET_OSC    TM_MAX_GLOBAL_OP + 131   /* tmuplus_set_muxed_osc */ 

#define TMU_PLUS_FIND_PULSE  TM_MAX_GLOBAL_OP + 132   /* tmuplus_find_pulse */ 
#define TMU_PLUS_PULSE_TYPE  TM_MAX_GLOBAL_OP + 133   /* tmuplus_pulse_type */ 


#define TMU_PLUS_START_INT_CAL  TM_MAX_GLOBAL_OP + 134   /* tmuplus_internal_cal */ 
#define TMU_PLUS_START_EXT_CAL  TM_MAX_GLOBAL_OP + 135   /* tmuplus_external_cal */

#define TMU_PLUS_INPUT1_LOW_PEAK  TM_MAX_GLOBAL_OP + 136   /* tmuplus_input1_lower_peak */
#define TMU_PLUS_INPUT1_HIGH_PEAK  TM_MAX_GLOBAL_OP + 137   /* tmuplus_input1_upper_peak */
#define TMU_PLUS_INPUT2_LOW_PEAK  TM_MAX_GLOBAL_OP + 138  /* tmuplus_input2_lower_peak */
#define TMU_PLUS_INPUT2_HIGH_PEAK  TM_MAX_GLOBAL_OP + 139   /* tmuplus_input2_upper_peak */
#define TMU_PLUS_INPUT1_LOW_FLAT  TM_MAX_GLOBAL_OP + 140   /* tmuplus_input1_lower_flat */
#define TMU_PLUS_INPUT1_HIGH_FLAT  TM_MAX_GLOBAL_OP + 141   /* tmuplus_input1_upper_flat */
#define TMU_PLUS_INPUT2_LOW_FLAT  TM_MAX_GLOBAL_OP + 142  /* tmuplus_input2_lower_flat */
#define TMU_PLUS_INPUT2_HIGH_FLAT  TM_MAX_GLOBAL_OP + 143   /* tmuplus_input2_upper_flat */ 

#define TMU_PLUS_STROBE_V_ARM_CHAN TM_MAX_GLOBAL_OP + 144   /* tmuplus_strobe_v_arm_chan */
#define TMU_PLUS_STROBE_V_ARM_EDGE TM_MAX_GLOBAL_OP + 145   /* tmuplus_strobe_v_arm_edge */
#define TMU_PLUS_SET_DEFAULT_LEVELS TM_MAX_GLOBAL_OP + 146   /* tmuplus_set_default_levels */
#define TMU_PLUS_GET_EXT_CAL_STS TM_MAX_GLOBAL_OP + 147 /* tmuplus_get_external_cal_status */
#define TMU_PLUS_GET_INT_CAL_STS TM_MAX_GLOBAL_OP + 148 /* tmuplus_get_internal_cal_status */

#define TMU_PLUS_SET_CAL_PATH TM_MAX_GLOBAL_OP + 149 /* tmuplus_set_cal_path */
#define TMU_PLUS_INVENTORY TM_MAX_GLOBAL_OP + 150 /* tmuplus_inventory */
#define TMU_PLUS_FILTER             TM_MAX_GLOBAL_OP + 151      /* tmuplus_filter */


#define LAST_TMU_OPCODE             TM_MAX_GLOBAL_OP + 151  /* maintain this! */
#define DUMMY_TMU_OPCODE            LAST_TMU_OPCODE + 1  /* must be 1 more than last in table! */








