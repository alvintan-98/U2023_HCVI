#ifndef PPS_FCTTAB_H
#define PPS_FCTTAB_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998 LTX Corporation
 *
 *
 *  PPS_FCTTAB.H -- Opcodes for the PPS, to be processed into a
 *                  branch table by "offset_functab"
 *
 *                  In global_opcodes.h, TM_MAX_GLOBAL_OP defined as 63
 *
 *  Revision:
 *           
 *  98-02-16    rtp Created from pvi_fcttab.h and the design spec.
 *
 */

#define PPS_EOAP                     TM_MAX_GLOBAL_OP + 1      /* eoap */

#define PPS_PN_WORD                  TM_MAX_GLOBAL_OP + 2      /* set_pps_pin */
#define PPS_PN_CLIST                 TM_MAX_GLOBAL_OP + 3      /* set_pps_pin */
#define PPS_PN_VLIST                 TM_MAX_GLOBAL_OP + 4      /* set_pps_pin */

#define PPS_CH_WORD                  TM_MAX_GLOBAL_OP + 5      /* set_chan */
#define PPS_CH_SET                   TM_MAX_GLOBAL_OP + 6      /* set_chan */
#define PPS_CH_CLIST                 TM_MAX_GLOBAL_OP + 7      /* set_chan */
#define PPS_CH_VLIST                 TM_MAX_GLOBAL_OP + 8      /* set_chan */

#define PPS_PN_WORD_NGRP             TM_MAX_GLOBAL_OP + 9      /* set_pps_pin */
#define PPS_PN_CLIST_NGRP            TM_MAX_GLOBAL_OP + 10     /* set_pps_pin */
#define PPS_PN_VLIST_NGRP            TM_MAX_GLOBAL_OP + 11     /* set_pps_pin */

#define PPS_CH_WORD_NGRP             TM_MAX_GLOBAL_OP + 12     /* set_chan */
#define PPS_CH_SET_NGRP              TM_MAX_GLOBAL_OP + 13     /* set_chan */
#define PPS_CH_CLIST_NGRP            TM_MAX_GLOBAL_OP + 14     /* set_chan */
#define PPS_CH_VLIST_NGRP            TM_MAX_GLOBAL_OP + 15     /* set_chan */

#define PPS_CLEAR_SEQUENCE_N         TM_MAX_GLOBAL_OP + 16     /* pps_clr_sequence_n */

#define PPS_CPS_PN_WORD              TM_MAX_GLOBAL_OP + 17     /* set_pps_pin */
#define PPS_CPS_PN_CLIST             TM_MAX_GLOBAL_OP + 18     /* set_pps_pin */
#define PPS_CPS_PN_VLIST             TM_MAX_GLOBAL_OP + 19     /* set_pps_pin */

#define PPS_CPS_PN_WORD_NGRP         TM_MAX_GLOBAL_OP + 20     /* set_pps_pin */
#define PPS_CPS_PN_CLIST_NGRP        TM_MAX_GLOBAL_OP + 21     /* set_pps_pin */
#define PPS_CPS_PN_VLIST_NGRP        TM_MAX_GLOBAL_OP + 22     /* set_pps_pin */

#define PPS_SET_CHAN_CLAMPS          TM_MAX_GLOBAL_OP + 23     /* set_chan_clamps */
#define PPS_SET_CHAN_CONTROL         TM_MAX_GLOBAL_OP + 24     /* set_chan_control */
#define PPS_SET_CHAN_VLOOP           TM_MAX_GLOBAL_OP + 25     /* set_chan_vloop_wr */
#define PPS_SET_CHAN_VLOOP_WITH_CAPL TM_MAX_GLOBAL_OP + 26     /* set_chan_vloop_wr */

#define PPS_READ_BUILD_INFO          TM_MAX_GLOBAL_OP + 27     /* pps_read_build_info */
#define PPS_READ_SEQ_FLAG            TM_MAX_GLOBAL_OP + 28     /* pps_read_seq_flag */

#define PPS_SET_CHAN_ILOOP           TM_MAX_GLOBAL_OP + 29     /* set_chan_iloop_wr */

#define PPS_SET_CHAN_V_CLAMPS        TM_MAX_GLOBAL_OP + 30     /* set_chan_v_clamps */
#define PPS_SET_CHAN_I_CLAMPS        TM_MAX_GLOBAL_OP + 31     /* set_chan_i_clamps */

#define PPS_MEAS_CHAN_ADC            TM_MAX_GLOBAL_OP + 32     /* meas_chan_adc */

#define PPS_SET_SEQ_WAIT_TRIG        TM_MAX_GLOBAL_OP + 33     /* pps_set_seq_wait */
#define PPS_SET_FLAG                 TM_MAX_GLOBAL_OP + 34     /* pps_set_flag */
#define PPS_SET_CBITS                TM_MAX_GLOBAL_OP + 35     /* pps_set_cbits */
#define PPS_SET_SEQ_WAIT             TM_MAX_GLOBAL_OP + 36     /* pps_set_seq_wait */

#define PPS_CONN_CHAN                TM_MAX_GLOBAL_OP + 37     /* conn_chan */
#define PPS_CONN_SEQ_CLK             TM_MAX_GLOBAL_OP + 38     /* pps_conn_seq_clk */
#define PPS_CONN_FLAG                TM_MAX_GLOBAL_OP + 39     /* pps_conn_flag */

#define PPS_DISCONN_CHAN             TM_MAX_GLOBAL_OP + 41     /* disconn_chan_wr */
#define PPS_DISCONN_SEQ_CLK          TM_MAX_GLOBAL_OP + 42     /* pps_disconn_seq_clk */
#define PPS_DISCONN_FLAG             TM_MAX_GLOBAL_OP + 43     /* pps_disconn_flag */

#define PPS_OPEN_CBITS               TM_MAX_GLOBAL_OP + 44     /* pps_open_cbits */
#define PPS_CLOSE_CBITS              TM_MAX_GLOBAL_OP + 45     /* pps_close_cbits */

#define PPS_READ_CAL_FACTS           TM_MAX_GLOBAL_OP + 46     /* read_chan_cal_facts */

#define PPS_CPS_START_SEQUENCE       TM_MAX_GLOBAL_OP + 48     /* pps_start_seq */

#define PPS_READ_C_ALARMS            TM_MAX_GLOBAL_OP + 49     /* read_chan_alarms */
#define PPS_READ_ALARMS              TM_MAX_GLOBAL_OP + 50     /* read_chan_alarms */

#define PPS_RESET                    TM_MAX_GLOBAL_OP + 51     /* pps_reset */
#define PPS_BEGIN_SEQUENCE           TM_MAX_GLOBAL_OP + 52     /* pps_begin_seq */
#define PPS_END_SEQUENCE             TM_MAX_GLOBAL_OP + 53     /* pps_end_seq */
#define PPS_CLEAR_SEQUENCER          TM_MAX_GLOBAL_OP + 54     /* pps_clr_sequencer */

#define PPS_START_SEQUENCE           TM_MAX_GLOBAL_OP + 55     /* pps_start_seq */
#define PPS_STOP_SEQUENCE            TM_MAX_GLOBAL_OP + 56     /* pps_stop_seq */
#define PPS_ABORT_SEQUENCE           TM_MAX_GLOBAL_OP + 57     /* pps_abort_seq */
#define PPS_WAIT_TIMEOUT             TM_MAX_GLOBAL_OP + 58     /* pps_wait_timeout */
#define PPS_READ_SEQ_MEM_SIZE        TM_MAX_GLOBAL_OP + 59     /* pps_read_seq_mem */

#define PPS_RD_STATUS                TM_MAX_GLOBAL_OP + 60     /* read_status */
#define PPS_AT_EVENT                 TM_MAX_GLOBAL_OP + 61     /* at_event */

#define PPS_SET_REGISTERS            TM_MAX_GLOBAL_OP + 62     /* pps_set_registers */
#define PPS_READ_REGISTERS           TM_MAX_GLOBAL_OP + 63     /* pps_read_registers */

#define PPS_RESET_LCL_VAR            TM_MAX_GLOBAL_OP + 64     /* pps_reset_lcl_var */

#define PPS_ENERGY_READ              TM_MAX_GLOBAL_OP + 65     /* pps_energy_read */
#define PPS_ENABLE_DISABLE           TM_MAX_GLOBAL_OP + 66     /* pps_enable_disable */
#define PPS_ENERGY_WAIT              TM_MAX_GLOBAL_OP + 67     /* pps_energy_wait */

#define PPS_SET_MAX_LCL_VAR          TM_MAX_GLOBAL_OP + 68     /* pps_set_max_lcl_var */
#define PPS_SET_LCL_VAR_DEPTH        TM_MAX_GLOBAL_OP + 69     /* pps_set_lcl_var_depth */
#define PPS_SET_GLOBAL_LIMITS        TM_MAX_GLOBAL_OP + 70     /* pps_set_global_limits */

#define PPS_LOAD_CALS                TM_MAX_GLOBAL_OP + 71     /* pps_load_cals */
#define PPS_RD_CAL_FACTOR            TM_MAX_GLOBAL_OP + 72     /* pps_read_cal_factor    */
#define PPS_STORE_CAL_FACTOR         TM_MAX_GLOBAL_OP + 73     /* pps_store_cal_factor */
#define PPS_WRITE_CAL_FACTORS        TM_MAX_GLOBAL_OP + 74     /* pps_write_cals */ 

#define PPS_GATE_CHAN                TM_MAX_GLOBAL_OP + 75     /* gate_chan_wr */

#define PPS_SET_SEQ_TRACE            TM_MAX_GLOBAL_OP + 76     /* pps_set_seq_trace */
#define PPS_SET_SEQ_DATA             TM_MAX_GLOBAL_OP + 77     /* pps_set_seq_data */

#define PPS_SET_STATUS_GROUP_MODE    TM_MAX_GLOBAL_OP + 78     /* pps_set_group_mode */

#define PPS_CONN_GROUP               TM_MAX_GLOBAL_OP + 79     /* pps_conn_group */

#define PPS_DEFINE_PIN_LIST          TM_MAX_GLOBAL_OP + 80     /* pps_def_pin_list */
#define PPS_DEFINE_SITE_SIZE         TM_MAX_GLOBAL_OP + 81     /* pps_def_site_size */
#define PPS_DEFINE_ACTIVE_SITE_LIST  TM_MAX_GLOBAL_OP + 82     /* pps_def_active_site_list */
#define PPS_DEFINE_MAX_PIN_SIZE      TM_MAX_GLOBAL_OP + 83     /* pps_def_max_pin_size */

#define PPS_RD_CHANNEL_SET           TM_MAX_GLOBAL_OP + 84     /* pps_read_channel_set */
#define PPS_READ_PIN_LIST            TM_MAX_GLOBAL_OP + 85     /* pps_read_pin_list */

#define PPS_SET_PULS_CONT_MODE       TM_MAX_GLOBAL_OP + 86     /* pps_set_puls_cont_mode */
#define PPS_SET_CHAN_FVI_MODE        TM_MAX_GLOBAL_OP + 87     /* set_chan_fvi_mode_wr_ap */

#define PPS_MEAS_CHAN_X              TM_MAX_GLOBAL_OP + 88     /* meas_chan_x */
#define PPS_READ_CHAN_X              TM_MAX_GLOBAL_OP + 89     /* read_chan_x_from_lcl */

#define PPS_SET_CHANNEL_SET          TM_MAX_GLOBAL_OP + 90     /* pps_set_channel_set */

#define PPS_SET_CHAN_MVI_MODE        TM_MAX_GLOBAL_OP + 91     /* set_chan_mvi_mode_wr_ap */

#define PPS_MSK_ALARMS               TM_MAX_GLOBAL_OP + 93     /* mask_alarms      */
#define PPS_UNMSK_ALARMS             TM_MAX_GLOBAL_OP + 94     /* unmask_alarms    */
#define PPS_UPGRD_ALARMS             TM_MAX_GLOBAL_OP + 95     /* upgrade_alarms   */
#define PPS_DNGRD_ALARMS             TM_MAX_GLOBAL_OP + 96     /* downgrade_alarms */

#define PPS_SET_SPEC_FCTS            TM_MAX_GLOBAL_OP + 98     /* pps_set_spec_func_flgs */
#define PPS_CLR_SPEC_FCTS            TM_MAX_GLOBAL_OP + 99     /* pps_clr_spec_func_flgs */

#define PPS_START_TRIG_MEAS_CHAN_X   TM_MAX_GLOBAL_OP + 100    /* start_trig_meas_chan_x */
#define PPS_READ_TRIG_MEAS_CHAN_X    TM_MAX_GLOBAL_OP + 101    /* read_trig_meas_chan_x_from_lcl */

#define PPS_INTERNAL_WAIT            TM_MAX_GLOBAL_OP + 102    /* pps_internal_wait_wr */
#define PPS_WAIT_FOR_TM              TM_MAX_GLOBAL_OP + 103    /* pps_wait_for_tm */
#define PPS_RD_PMPC_ID_EEPROMS       TM_MAX_GLOBAL_OP + 104    /* pps_rd_pmpc_id_eeproms */

#define PPS_POWER_DOWN               TM_MAX_GLOBAL_OP + 105    /* pps_power_down */
#define PPS_SET_ALRM_FLT_RDY_MSK     TM_MAX_GLOBAL_OP + 106    /* pps_set_alarm_fault_ready_mask */
#define PPS_SET_HA_CABLE_INTERLCK    TM_MAX_GLOBAL_OP + 107    /* pps_set_ha_cable_interlock */
#define PPS_SET_CNTRL_CABLE_INTERLCK TM_MAX_GLOBAL_OP + 108    /* pps_set_cntrl_cable_interlock */
#define PPS_SET_GAS_GAUGE            TM_MAX_GLOBAL_OP + 109    /* pps_set_gas_gauge */

#define PPS_SPARE_OPCODE             TM_MAX_GLOBAL_OP + 110    /* pps_spare_opcode */
#define PPS_SET_FILTER_MODE          TM_MAX_GLOBAL_OP + 111    /* pps_set_filter_mode_wr */
#define PPS_SET_FI_COMP_TABLE        TM_MAX_GLOBAL_OP + 112    /* pps_set_fi_comp_table */
#define PPS_SET_FORCE_BASE           TM_MAX_GLOBAL_OP + 113    /* pps_set_force_base */

#define PPS_MEAS_CHAN_X2             TM_MAX_GLOBAL_OP + 114    /* meas_chan_x2 */
#define PPS_READ_CHAN_X2             TM_MAX_GLOBAL_OP + 115    /* read_chan_x_from_lcl2 */
#define PPS_READ_TRIG_MEAS_CHAN_X2   TM_MAX_GLOBAL_OP + 116    /* read_trig_meas_chan_x_from_lcl2 */

#define PPS_WR_PMPC_ID_EEPROMS       TM_MAX_GLOBAL_OP + 117    /* pps_wr_pmpc_id_eeproms */

#define PPS_VOLTAGE_READ             TM_MAX_GLOBAL_OP + 118    /* pps_voltage_read */

#define PPS_SET_CHAN_SW_PS_PARAM     TM_MAX_GLOBAL_OP + 119    /* pps_set_chan_sw_ps_param */
#define PPS_RUN_CHAN_SW_SEQUENCE     TM_MAX_GLOBAL_OP + 120    /* pps_run_chan_sw_sequence */

#define PPS_SET_LOGMSG               TM_MAX_GLOBAL_OP + 121    /* pps_set_logmsg */

#define PPS_SET_NOMINAL_ISINK        TM_MAX_GLOBAL_OP + 122    /* pps_set_nominal_isink */

#define PPS_SET_CHAN_FI              TM_MAX_GLOBAL_OP + 123    /* pps_set_chan_fi_wr_ap */

#define PPS_SET_CHAN_FV              TM_MAX_GLOBAL_OP + 124    /* pps_set_chan_fv_wr_ap */

#define PPS_SET_CHAN_ECPS_LOAD_COMP  TM_MAX_GLOBAL_OP + 125    /* pps_set_chan_load_comp_wr */

#define PPS_ABORT_SEQUENCE_SOFT		 TM_MAX_GLOBAL_OP + 126    /* pps_abort_seq_soft */

#define PPS_RD_ECPS_TEMP		 TM_MAX_GLOBAL_OP + 127    /* pps_read_ecps_temp */

#define LAST_PPS_OPCODE              TM_MAX_GLOBAL_OP + 128
#define DUMMY_PPS_OPCODE             LAST_PPS_OPCODE  + 1  

#endif  /* PPS_FCTTAB_H */
