#ifndef RFMP_FCTTAB_H
#define RFMP_FCTTAB_H

/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997, LTX Corporation
 *
 *
 *  rfmp_FCTTAB.H -- Opcodes for the RFMP, to be processed into a
 *                   branch table by "offset_functab"
 *
 *                   In global_opcodes.h,    TM_MAX_GLOBAL_OP defined as 63
 *
 *
 *  REVISION HISTORY:   (Most Recent First)
 * 
 *  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  00-11-06    dlr     Added RFMP_ADD_CAL_EMBEDDED
 *  00-08-07    dlr     Created from rfp_fcttab.h
 *
 */



/* RFP compatibility opcodes - These must be the same as the rfp opcodes */
#define RFMP_RFP_EOAP                      TM_MAX_GLOBAL_OP +   1  /* eoap */
#define RFMP_RFP_PORT_WORD                 TM_MAX_GLOBAL_OP +   2  /* rfp_port_wd */
#define RFMP_RFP_PORT_SET                  TM_MAX_GLOBAL_OP +   3  /* rfp_port_set */
#define RFMP_RFP_PORT_LIST_C               TM_MAX_GLOBAL_OP +   4  /* rfp_port_list_c */
#define RFMP_RFP_PORT_LIST_V               TM_MAX_GLOBAL_OP +   5  /* rfp_port_list_v */
#define RFMP_RFP_PIN                       TM_MAX_GLOBAL_OP +   6  /* rfp_pin */
#define RFMP_RFP_PIN_LIST_C                TM_MAX_GLOBAL_OP +   7  /* rfp_pin_list_c */
#define RFMP_RFP_PIN_LIST_V                TM_MAX_GLOBAL_OP +   8  /* rfp_pin_list_v */
#define RFMP_RFP_RESET                     TM_MAX_GLOBAL_OP +   9  /* rfp_reset */
#define RFMP_RFP_WAIT                      TM_MAX_GLOBAL_OP +  10  /* rfp_wait */
#define RFMP_RFP_SETTLED                   TM_MAX_GLOBAL_OP +  11  /* rfp_settled */
#define RFMP_RFP_ENABLE_LO_SRC             TM_MAX_GLOBAL_OP +  12  /* rfp_lo_src */
#define RFMP_RFP_ENABLE_LO_MEAS            TM_MAX_GLOBAL_OP +  13  /* rfp_lo_meas */
#define RFMP_RFP_CONN_SRC                  TM_MAX_GLOBAL_OP +  14  /* rfp_connect_src */
#define RFMP_RFP_CONN_MEAS                 TM_MAX_GLOBAL_OP +  15  /* rfp_connect_meas */
#define RFMP_RFP_DISCONNECT_ALL            TM_MAX_GLOBAL_OP +  16  /* rfp_disconnect_all */
#define RFMP_RFP_DISCONNECT_PORTS          TM_MAX_GLOBAL_OP +  17  /* rfp_disconnect_ports */
#define RFMP_RFP_SET_SRC_FAST              TM_MAX_GLOBAL_OP +  18  /* rfp_set_src_fast */
#define RFMP_RFP_SET_SRC_FAST_TT           TM_MAX_GLOBAL_OP +  19  /* rfp_set_src_fast_tt */
#define RFMP_RFP_SET_SRC_STD               TM_MAX_GLOBAL_OP +  20  /* rfp_set_src_std */
#define RFMP_RFP_SET_SRC_STD_MAX           TM_MAX_GLOBAL_OP +  21  /* rfp_set_src_std_max */
#define RFMP_RFP_SET_SRC_STD_TT            TM_MAX_GLOBAL_OP +  22  /* rfp_set_src_std_tt */
#define RFMP_RFP_SET_SRC_GEN               TM_MAX_GLOBAL_OP +  23  /* rfp_set_src_gen */
#define RFMP_RFP_SET_SRC_GEN_TT            TM_MAX_GLOBAL_OP +  24  /* rfp_set_src_gen_tt */
#define RFMP_RFP_SHIFT_SRC                 TM_MAX_GLOBAL_OP +  25  /* rfp_shift_src */
#define RFMP_RFP_SHIFT_SRC_TT              TM_MAX_GLOBAL_OP +  26  /* rfp_shift_src_tt */
#define RFMP_RFP_SET_MEAS_SCAL             TM_MAX_GLOBAL_OP +  27  /* rfp_set_meas_scal */
#define RFMP_RFP_SET_MEAS_FREQ             TM_MAX_GLOBAL_OP +  28  /* rfp_set_meas_freq */
#define RFMP_RFP_SET_MEAS_NOISE            TM_MAX_GLOBAL_OP +  29  /* rfp_set_meas_noise */
#define RFMP_RFP_SET_MEAS_WBIF             TM_MAX_GLOBAL_OP +  30  /* rfp_set_meas_wbif */
#define RFMP_RFP_READ_WBIF_GAIN            TM_MAX_GLOBAL_OP +  31  /* rfp_read_wbif_gain */
#define RFMP_RFP_MEAS_SCALAR               TM_MAX_GLOBAL_OP +  33  /* rfp_meas_scalar */
#define RFMP_RFP_MEAS_RAW                  TM_MAX_GLOBAL_OP +  34  /* rfp_meas_raw */
#define RFMP_RFP_MEAS_SCAL_SPEC            TM_MAX_GLOBAL_OP +  35  /* rfp_meas_scal_spec */
#define RFMP_RFP_MEAS_SCAL_SPEC_TD         TM_MAX_GLOBAL_OP +  36  /* rfp_meas_scal_spec_td */
#define RFMP_RFP_MEAS_NOISE                TM_MAX_GLOBAL_OP +  37  /* rfp_meas_scal_noise */
#define RFMP_RFP_MEAS_NOISE_TD             TM_MAX_GLOBAL_OP +  38  /* rfp_meas_scal_noise_td */
#define RFMP_RFP_MEAS_FREQ                 TM_MAX_GLOBAL_OP +  39  /* rfp_meas_scal_freq */
#define RFMP_RFP_MEAS_FREQ_LEVEL           TM_MAX_GLOBAL_OP +  40  /* rfp_meas_scal_freq_level */
#define RFMP_RFP_DISCONNECT_PM             TM_MAX_GLOBAL_OP +  41  /* rfp_disconnect_pm */
#define RFMP_RFP_READ_CAL                  TM_MAX_GLOBAL_OP +  42  /* rfp_read_cal_factor */
#define RFMP_RFP_WRITE_CAL                 TM_MAX_GLOBAL_OP +  43  /* rfp_write_cals */
#define RFMP_RFP_STORE_CAL                 TM_MAX_GLOBAL_OP +  44  /* rfp_store_cal_factor */
#define RFMP_RFP_STORE_STATE               TM_MAX_GLOBAL_OP +  45  /* store_state */
#define RFMP_RFP_LOAD_STATE                TM_MAX_GLOBAL_OP +  46  /* restore_state */
#define RFMP_RFP_LOAD_CAL                  TM_MAX_GLOBAL_OP +  47  /* rfp_load_cals */
#define RFMP_RFP_RD_STATUS                 TM_MAX_GLOBAL_OP +  48  /* rfp_read_status */
#define RFMP_RFP_LTX_RD_REG                TM_MAX_GLOBAL_OP +  49  /* rfp_ltx_rd_reg */
#define RFMP_RFP_LTX_SET_GEN               TM_MAX_GLOBAL_OP +  50  /* rfp_ltx_set_gen */
#define RFMP_RFP_LTX_SET_REG               TM_MAX_GLOBAL_OP +  51  /* rfp_ltx_set_reg */
#define RFMP_RFP_GP_TALK                   TM_MAX_GLOBAL_OP +  52  /* rfp_gp_talk */
#define RFMP_RFP_LTX_SET_PATH              TM_MAX_GLOBAL_OP +  53  /* rfp_ltx_set_path */
#define RFMP_RFP_LTX_SET_FIFO              TM_MAX_GLOBAL_OP +  54  /* rfp_ltx_set_fifo */
#define RFMP_RFP_GET_TIME_DOM              TM_MAX_GLOBAL_OP +  55  /* rfp_get_time_domain */
#define RFMP_RFP_NO_OP                     TM_MAX_GLOBAL_OP +  56  /* rfp_nop */
#define RFMP_RFP_GATE                      TM_MAX_GLOBAL_OP +  57  /* rfp_gate */
#define RFMP_RFP_CLEAR_CAL                 TM_MAX_GLOBAL_OP +  58  /* rfp_clear_cals */
#define RFMP_RFP_ADD_CAL                   TM_MAX_GLOBAL_OP +  59  /* rfp_add_cals */
#define RFMP_RFP_PREPARE_CAL               TM_MAX_GLOBAL_OP +  60  /* rfp_prepare_cals */
#define RFMP_RFP_ENABLE_CAL_MODE           TM_MAX_GLOBAL_OP +  61  /* rfp_enable_cal_mode */
#define RFMP_RFP_ENABLE_CAL                TM_MAX_GLOBAL_OP +  62  /* rfp_enable_cals */
#define RFMP_RFP_GP_LISTEN                 TM_MAX_GLOBAL_OP +  63  /* rfp_gp_listen */
#define RFMP_RFP_GP_DEV_CLR                TM_MAX_GLOBAL_OP +  64  /* rfp_gp_dev_clear */
#define RFMP_RFP_GP_UNTALK_UNL             TM_MAX_GLOBAL_OP +  65  /* rfp_gp_untalk_unl */
#define RFMP_RFP_GP_REMOTE_ENABLE          TM_MAX_GLOBAL_OP +  66  /* rfp_gp_remote_enable */
#define RFMP_RFP_GP_TIMEOUT                TM_MAX_GLOBAL_OP +  67  /* rfp_gp_timeout */
#define RFMP_RFP_LTX_ONLY_GATE             TM_MAX_GLOBAL_OP +  68  /* rfp_ltx_only_gate */
#define RFMP_RFP_GET_SCALAR_PHASE          TM_MAX_GLOBAL_OP +  69  /* rfp_get_scalar_phase */
#define RFMP_RFP_GET_INVENTORY             TM_MAX_GLOBAL_OP +  70  /* rfp_get_inventory */
#define RFMP_RFP_LTX_ONLY_SET_RESBW        TM_MAX_GLOBAL_OP +  71  /* rfp_ltx_only_set_resbw */
#define RFMP_RFP_READ_CALPATH              TM_MAX_GLOBAL_OP +  72  /* rfp_read_calpath */
#define RFMP_RFP_MEAS_NOISE_SCAL           TM_MAX_GLOBAL_OP +  73  /* rfp_meas_noise_scalar */
#define RFMP_RFP_MEAS_NOISE_SPEC           TM_MAX_GLOBAL_OP +  74  /* rfp_meas_noise_spec */
#define RFMP_RFP_ADD_GEN_CAL               TM_MAX_GLOBAL_OP +  75  /* rfp_add_gen_calfactor */
#define RFMP_RFP_READ_GEN_CAL              TM_MAX_GLOBAL_OP +  76  /* rfp_read_gen_calfactor */
#define RFMP_RFP_READ_ERR_BUF              TM_MAX_GLOBAL_OP +  77  /* rfp_read_err_buf */
#define RFMP_RFP_MEAS_ONEPORT_VECT         TM_MAX_GLOBAL_OP +  78  /* rfp_meas_oneport_vector */
#define RFMP_RFP_SET_ONEPORT_VECT          TM_MAX_GLOBAL_OP +  79  /* rfp_set_oneport_vector */
#define RFMP_RFP_ADD_CAL_COMMENT           TM_MAX_GLOBAL_OP +  80  /* rfp_add_cal_comment */
#define RFMP_RFP_GET_CAL_COMMENT           TM_MAX_GLOBAL_OP +  81  /* rfp_get_cal_comment */
#define RFMP_RFP_SAVE_CHAN_LIST            TM_MAX_GLOBAL_OP +  82  /* rfp_save_chan_list */
#define RFMP_RFP_SET_TWOPORT_VECT          TM_MAX_GLOBAL_OP +  83  /* rfp_set_twoport_vector */
#define RFMP_RFP_MEAS_TWOPORT_VECT         TM_MAX_GLOBAL_OP +  84  /* rfp_meas_twoport_vector */
#define RFMP_RFP_LTX_MOD_TYPE              TM_MAX_GLOBAL_OP +  85  /* rfp_ltx_mod_type */
#define RFMP_RFP_LTX_MOD_INPUT             TM_MAX_GLOBAL_OP +  86  /* rfp_ltx_mod_input */
#define RFMP_RFP_LTX_MOD_POWER_INPUT       TM_MAX_GLOBAL_OP +  87  /* rfp_ltx_mod_power_input */
#define RFMP_RFP_GET_CARRIER_LEVEL         TM_MAX_GLOBAL_OP +  88  /* rfp_get_carrier_level */
#define RFMP_RFP_MEAS_PHASE_NOISE_SCAL     TM_MAX_GLOBAL_OP +  89  /* rfp_meas_phase_noise_scalar */
#define RFMP_RFP_MEAS_PHASE_NOISE_SPEC     TM_MAX_GLOBAL_OP +  90  /* rfp_meas_phase_noise_spec */
#define RFMP_RFP_LOAD_USER_WINDOW          TM_MAX_GLOBAL_OP +  91  /* rfp_load_user_window */
#define RFMP_RFP_GET_LO_FREQ               TM_MAX_GLOBAL_OP +  92  /* rfp_get_lo_freq */
#define RFMP_RFP_SET_MEAS_PHASE_NOISE      TM_MAX_GLOBAL_OP +  93  /* rfp_set_meas_phase_noise */
#define RFMP_RFP_MEAS_PHASE_NOISE          TM_MAX_GLOBAL_OP +  94  /* rfp_meas_phase_noise */
#define RFMP_RFP_ENABLE_TWOPORT_CAL_TYPE   TM_MAX_GLOBAL_OP +  95  /* rfp_enable_twoport_cal_type */
#define RFMP_RFP_READ_TWOPORT_CAL_TYPE     TM_MAX_GLOBAL_OP +  96  /* rfp_read_twoport_cal_type   */
#define RFMP_RFP_LTX_READ_LAST_TWOPORT     TM_MAX_GLOBAL_OP +  97  /* rfp_ltx_read_last_twoport   */
#define RFMP_RFP_LTX_READ_LAST_ONEPORT     TM_MAX_GLOBAL_OP +  98  /* rfp_ltx_read_last_oneport   */
#define RFMP_RFP_SET_USER_RESBW            TM_MAX_GLOBAL_OP +  99  /* rfp_set_user_resbw */
#define RFMP_RFP_SET_MODULATON_MODE        TM_MAX_GLOBAL_OP +  100 /* rfp_set_modulaton_mode    */
#define RFMP_RFP_ADD_MODULATON_MODE        TM_MAX_GLOBAL_OP +  101 /* rfp_add_modulaton_mode */
#define RFMP_RFP_SET_AM_MODULATION         TM_MAX_GLOBAL_OP +  102 /* rfp_set_am_modulation     */
#define RFMP_RFP_MEAS_OVERFLOW             TM_MAX_GLOBAL_OP +  103 /* rfp_meas_overflow */
#define RFMP_RFP_LOAD_USER_WIN             TM_MAX_GLOBAL_OP +  104 /* rfp_load_user_win */
#define RFMP_RFP_READ_LOCAL_VAR            TM_MAX_GLOBAL_OP +  105 /* rfp_read_local_var */
#define RFMP_RFP_GET_WBIF_OUTPUT_LEVEL     TM_MAX_GLOBAL_OP +  106 /* rfp_get_wbif_output_level */
#define RFMP_RFP_ADD_CAL_EMBEDDED          TM_MAX_GLOBAL_OP +  107 /* rfp_add_cals_embedded */
#define RFMP_RFP_EMBEDDED_TWOPORT          TM_MAX_GLOBAL_OP +  108 /* rfp_embedded_twoport */
#define RFMP_RFP_EMBEDDED_ONEPORT          TM_MAX_GLOBAL_OP +  109 /* rfp_embedded_oneport */
#define RFMP_RFP_LOAD_CONN_GEN_STATE       TM_MAX_GLOBAL_OP +  110 /* rfp_restore_conn_gen_state */
#define RFMP_RFP_SET_CLK_MODULATION        TM_MAX_GLOBAL_OP +  111 /* rfp_set_clk_modulation */
#define RFMP_RFP_CLK_LVL_FREQ              TM_MAX_GLOBAL_OP +  112 /* rfp_set_clk_lvl_freq   */
#define RFMP_RFP_SET_SRC_PHASE             TM_MAX_GLOBAL_OP +  113 /* rfp_set_src_phase */
#define RFMP_RFP_SET_CLK_PA                TM_MAX_GLOBAL_OP +  114 /* rfp_set_clk_pa */
#define RFMP_RFP_INIT_DRIVER               TM_MAX_GLOBAL_OP +  115 /* rfp_init_driver */
#define RFMP_RFP_SPARE_OPCODE_6            TM_MAX_GLOBAL_OP +  116 /* rfp_nop */
#define RFMP_RFP_SPARE_OPCODE_7            TM_MAX_GLOBAL_OP +  117 /* rfp_nop */
#define RFMP_RFP_SPARE_OPCODE_8            TM_MAX_GLOBAL_OP +  118 /* rfp_nop */
#define RFMP_RFP_SPARE_OPCODE_9            TM_MAX_GLOBAL_OP +  119 /* rfp_nop */

/* RFMP actual opcodes */
#define RFMP_EOAP                      TM_MAX_GLOBAL_OP +  120 /* eoap */
#define RFMP_PORT_WORD                 TM_MAX_GLOBAL_OP +  121 /* rfmp_port_wd */
#define RFMP_PORT_SET                  TM_MAX_GLOBAL_OP +  122 /* rfmp_port_set */
#define RFMP_PORT_LIST_C               TM_MAX_GLOBAL_OP +  123 /* rfmp_port_list_c */
#define RFMP_PORT_LIST_V               TM_MAX_GLOBAL_OP +  124 /* rfmp_port_list_v */
#define RFMP_PIN                       TM_MAX_GLOBAL_OP +  125 /* rfmp_pin */
#define RFMP_PIN_LIST_C                TM_MAX_GLOBAL_OP +  126 /* rfmp_pin_list_c */
#define RFMP_PIN_LIST_V                TM_MAX_GLOBAL_OP +  127 /* rfmp_pin_list_v */
#define RFMP_RESET                     TM_MAX_GLOBAL_OP +  128 /* rfmp_reset */
#define RFMP_WAIT                      TM_MAX_GLOBAL_OP +  129 /* rfmp_wait */
#define RFMP_SETTLED                   TM_MAX_GLOBAL_OP +  130 /* rfmp_settled */
#define RFMP_ENABLE_LO_SRC             TM_MAX_GLOBAL_OP +  131 /* rfmp_lo_src */
#define RFMP_ENABLE_LO_MEAS            TM_MAX_GLOBAL_OP +  132 /* rfmp_lo_meas */
#define RFMP_CONN_SRC                  TM_MAX_GLOBAL_OP +  133 /* rfmp_connect_src */
#define RFMP_CONN_MEAS                 TM_MAX_GLOBAL_OP +  134 /* rfmp_connect_meas */
#define RFMP_DISCONNECT_ALL            TM_MAX_GLOBAL_OP +  135 /* rfmp_disconnect_all */
#define RFMP_DISCONNECT_PORTS          TM_MAX_GLOBAL_OP +  136 /* rfmp_disconnect_ports */
#define RFMP_SET_SRC_FAST              TM_MAX_GLOBAL_OP +  137 /* rfmp_set_src_fast */
#define RFMP_SET_SRC_FAST_TT           TM_MAX_GLOBAL_OP +  138 /* rfmp_set_src_fast_tt */
#define RFMP_SET_SRC_STD               TM_MAX_GLOBAL_OP +  139 /* rfmp_set_src_std */
#define RFMP_SET_SRC_STD_MAX           TM_MAX_GLOBAL_OP +  140 /* rfmp_set_src_std_max */
#define RFMP_SET_SRC_STD_TT            TM_MAX_GLOBAL_OP +  141 /* rfmp_set_src_std_tt */
#define RFMP_SET_SRC_GEN               TM_MAX_GLOBAL_OP +  142 /* rfmp_set_src_gen */
#define RFMP_SET_SRC_GEN_TT            TM_MAX_GLOBAL_OP +  143 /* rfmp_set_src_gen_tt */
#define RFMP_SHIFT_SRC                 TM_MAX_GLOBAL_OP +  144 /* rfmp_shift_src */
#define RFMP_SHIFT_SRC_TT              TM_MAX_GLOBAL_OP +  145 /* rfmp_shift_src_tt */
#define RFMP_SET_MEAS_SCAL             TM_MAX_GLOBAL_OP +  146 /* rfmp_set_meas_scal */
#define RFMP_SET_MEAS_FREQ             TM_MAX_GLOBAL_OP +  147 /* rfmp_set_meas_freq */
#define RFMP_SET_MEAS_NOISE            TM_MAX_GLOBAL_OP +  148 /* rfmp_set_meas_noise */
#define RFMP_SET_MEAS_WBIF             TM_MAX_GLOBAL_OP +  149 /* rfmp_set_meas_wbif */
#define RFMP_READ_WBIF_GAIN            TM_MAX_GLOBAL_OP +  150 /* rfmp_read_wbif_gain */
#define RFMP_MEAS_SCALAR               TM_MAX_GLOBAL_OP +  151 /* rfmp_meas_scalar */
#define RFMP_MEAS_RAW                  TM_MAX_GLOBAL_OP +  152 /* rfmp_meas_raw */
#define RFMP_MEAS_SCAL_SPEC            TM_MAX_GLOBAL_OP +  153 /* rfmp_meas_scal_spec */
#define RFMP_MEAS_SCAL_SPEC_TD         TM_MAX_GLOBAL_OP +  154 /* rfmp_meas_scal_spec_td */
#define RFMP_MEAS_NOISE                TM_MAX_GLOBAL_OP +  155 /* rfmp_meas_scal_noise */
#define RFMP_MEAS_NOISE_TD             TM_MAX_GLOBAL_OP +  156 /* rfmp_meas_scal_noise_td */
#define RFMP_MEAS_FREQ                 TM_MAX_GLOBAL_OP +  157 /* rfmp_meas_scal_freq */
#define RFMP_MEAS_FREQ_LEVEL           TM_MAX_GLOBAL_OP +  158 /* rfmp_meas_scal_freq_level */
#define RFMP_DISCONNECT_PM             TM_MAX_GLOBAL_OP +  159 /* rfmp_disconnect_pm */
#define RFMP_READ_CAL                  TM_MAX_GLOBAL_OP +  160 /* rfmp_read_cal_factor */
#define RFMP_WRITE_CAL                 TM_MAX_GLOBAL_OP +  161 /* rfmp_write_cals */
#define RFMP_STORE_CAL                 TM_MAX_GLOBAL_OP +  162 /* rfmp_store_cal_factor */
#define RFMP_STORE_STATE               TM_MAX_GLOBAL_OP +  163 /* store_state */
#define RFMP_LOAD_STATE                TM_MAX_GLOBAL_OP +  164 /* restore_state */
#define RFMP_LOAD_CAL                  TM_MAX_GLOBAL_OP +  165 /* rfmp_load_cals */
#define RFMP_RD_STATUS                 TM_MAX_GLOBAL_OP +  166 /* read_status */
#define RFMP_LTX_RD_REG                TM_MAX_GLOBAL_OP +  167 /* rfmp_ltx_rd_reg */
#define RFMP_LTX_SET_GEN               TM_MAX_GLOBAL_OP +  168 /* rfmp_ltx_set_gen */
#define RFMP_LTX_SET_REG               TM_MAX_GLOBAL_OP +  169 /* rfmp_ltx_set_reg */
#define RFMP_GP_TALK                   TM_MAX_GLOBAL_OP +  170 /* rfmp_gp_talk */
#define RFMP_LTX_SET_PATH              TM_MAX_GLOBAL_OP +  171 /* rfmp_ltx_set_path */
#define RFMP_LTX_SET_FIFO              TM_MAX_GLOBAL_OP +  172 /* rfmp_ltx_set_fifo */
#define RFMP_GET_TIME_DOM              TM_MAX_GLOBAL_OP +  173 /* rfmp_get_time_domain */
#define RFMP_NO_OP                     TM_MAX_GLOBAL_OP +  174 /* rfmp_nop */
#define RFMP_GATE                      TM_MAX_GLOBAL_OP +  175 /* rfmp_gate */
#define RFMP_CLEAR_CAL                 TM_MAX_GLOBAL_OP +  176 /* rfmp_clear_cals */
#define RFMP_ADD_CAL                   TM_MAX_GLOBAL_OP +  177 /* rfmp_add_cals */
#define RFMP_PREPARE_CAL               TM_MAX_GLOBAL_OP +  178 /* rfmp_prepare_cals */
#define RFMP_ENABLE_CAL_MODE           TM_MAX_GLOBAL_OP +  179 /* rfmp_enable_cal_mode */
#define RFMP_ENABLE_CAL                TM_MAX_GLOBAL_OP +  180 /* rfmp_enable_cals */
#define RFMP_GP_LISTEN                 TM_MAX_GLOBAL_OP +  181 /* rfmp_gp_listen */
#define RFMP_GP_DEV_CLR                TM_MAX_GLOBAL_OP +  182 /* rfmp_gp_dev_clear */
#define RFMP_GP_UNTALK_UNL             TM_MAX_GLOBAL_OP +  183 /* rfmp_gp_untalk_unl */
#define RFMP_GP_REMOTE_ENABLE          TM_MAX_GLOBAL_OP +  184 /* rfmp_gp_remote_enable */
#define RFMP_GP_TIMEOUT                TM_MAX_GLOBAL_OP +  185 /* rfmp_gp_timeout */
#define RFMP_LTX_ONLY_GATE             TM_MAX_GLOBAL_OP +  186 /* rfmp_ltx_only_gate */
#define RFMP_GET_SCALAR_PHASE          TM_MAX_GLOBAL_OP +  187 /* rfmp_get_scalar_phase */
#define RFMP_GET_INVENTORY             TM_MAX_GLOBAL_OP +  188 /* rfmp_get_inventory */
#define RFMP_LTX_ONLY_SET_RESBW        TM_MAX_GLOBAL_OP +  189 /* rfmp_ltx_only_set_resbw */
#define RFMP_READ_CALPATH              TM_MAX_GLOBAL_OP +  190 /* rfmp_read_calpath */
#define RFMP_MEAS_NOISE_SCAL           TM_MAX_GLOBAL_OP +  191 /* rfmp_meas_noise_scalar */
#define RFMP_MEAS_NOISE_SPEC           TM_MAX_GLOBAL_OP +  192 /* rfmp_meas_noise_spec */
#define RFMP_ADD_GEN_CAL               TM_MAX_GLOBAL_OP +  193 /* rfmp_add_gen_calfactor */
#define RFMP_READ_GEN_CAL              TM_MAX_GLOBAL_OP +  194 /* rfmp_read_gen_calfactor */
#define RFMP_READ_ERR_BUF              TM_MAX_GLOBAL_OP +  195 /* rfmp_read_err_buf */
#define RFMP_MEAS_ONEPORT_VECT         TM_MAX_GLOBAL_OP +  196 /* rfmp_meas_oneport_vector */
#define RFMP_SET_ONEPORT_VECT          TM_MAX_GLOBAL_OP +  197 /* rfmp_set_oneport_vector */
#define RFMP_ADD_CAL_COMMENT           TM_MAX_GLOBAL_OP +  198 /* rfmp_add_cal_comment */
#define RFMP_GET_CAL_COMMENT           TM_MAX_GLOBAL_OP +  199 /* rfmp_get_cal_comment */
#define RFMP_SAVE_CHAN_LIST            TM_MAX_GLOBAL_OP +  200 /* rfmp_save_chan_list */
#define RFMP_SET_TWOPORT_VECT          TM_MAX_GLOBAL_OP +  201 /* rfmp_set_twoport_vector */
#define RFMP_MEAS_TWOPORT_VECT         TM_MAX_GLOBAL_OP +  202 /* rfmp_meas_twoport_vector */
#define RFMP_LTX_MOD_TYPE              TM_MAX_GLOBAL_OP +  203 /* rfmp_ltx_mod_type */
#define RFMP_LTX_MOD_INPUT             TM_MAX_GLOBAL_OP +  204 /* rfmp_ltx_mod_input */
#define RFMP_LTX_MOD_POWER_INPUT       TM_MAX_GLOBAL_OP +  205 /* rfmp_ltx_mod_power_input */
#define RFMP_GET_CARRIER_LEVEL         TM_MAX_GLOBAL_OP +  206 /* rfmp_get_carrier_level */
#define RFMP_MEAS_PHASE_NOISE_SCAL     TM_MAX_GLOBAL_OP +  207 /* rfmp_meas_phase_noise_scalar */
#define RFMP_MEAS_PHASE_NOISE_SPEC     TM_MAX_GLOBAL_OP +  208 /* rfmp_meas_phase_noise_spec */
#define RFMP_LOAD_USER_WINDOW          TM_MAX_GLOBAL_OP +  209 /* rfmp_load_user_window */
#define RFMP_GET_LO_FREQ               TM_MAX_GLOBAL_OP +  210 /* rfmp_get_lo_freq */
#define RFMP_SET_MEAS_PHASE_NOISE      TM_MAX_GLOBAL_OP +  211 /* rfmp_set_meas_phase_noise */
#define RFMP_MEAS_PHASE_NOISE          TM_MAX_GLOBAL_OP +  212 /* rfmp_meas_phase_noise */
#define RFMP_ENABLE_TWOPORT_CAL_TYPE   TM_MAX_GLOBAL_OP +  213 /* rfmp_enable_twoport_cal_type */
#define RFMP_READ_TWOPORT_CAL_TYPE     TM_MAX_GLOBAL_OP +  214 /* rfmp_read_twoport_cal_type   */
#define RFMP_LTX_READ_LAST_TWOPORT     TM_MAX_GLOBAL_OP +  215 /* rfmp_ltx_read_last_twoport   */
#define RFMP_LTX_READ_LAST_ONEPORT     TM_MAX_GLOBAL_OP +  216 /* rfmp_ltx_read_last_oneport   */
#define RFMP_SET_USER_RESBW            TM_MAX_GLOBAL_OP +  217 /* rfmp_set_user_resbw */
#define RFMP_SET_MODULATON_MODE        TM_MAX_GLOBAL_OP +  218 /* rfmp_set_modulaton_mode    */
#define RFMP_ADD_MODULATON_MODE        TM_MAX_GLOBAL_OP +  219 /* rfmp_add_modulaton_mode */
#define RFMP_SET_AM_MODULATION         TM_MAX_GLOBAL_OP +  220 /* rfmp_set_am_modulation     */
#define RFMP_MEAS_OVERFLOW             TM_MAX_GLOBAL_OP +  221 /* rfmp_meas_overflow */
#define RFMP_LOAD_USER_WIN             TM_MAX_GLOBAL_OP +  222 /* rfmp_load_user_win */
#define RFMP_READ_LOCAL_VAR            TM_MAX_GLOBAL_OP +  223 /* rfmp_read_local_var */
#define RFMP_GET_WBIF_OUTPUT_LEVEL     TM_MAX_GLOBAL_OP +  224 /* rfmp_get_wbif_output_level */
#define RFMP_ADD_CAL_EMBEDDED          TM_MAX_GLOBAL_OP +  225 /* rfmp_add_cals_embedded */
#define RFMP_EMBEDDED_TWOPORT          TM_MAX_GLOBAL_OP +  226 /* rfmp_embedded_twoport */
#define RFMP_EMBEDDED_ONEPORT          TM_MAX_GLOBAL_OP +  227 /* rfmp_embedded_oneport */
#define RFMP_READ_QUAD_MEASURE         TM_MAX_GLOBAL_OP +  228 /* rfmp_read_quad_measure */
#define RFMP_LOAD_CONN_GEN_STATE       TM_MAX_GLOBAL_OP +  229 /* rfmp_restore_conn_gen_state */
#define RFMP_SET_SETTLE_TIME           TM_MAX_GLOBAL_OP +  230 /* rfmp_set_settle_time */
#define RFMP_CLEAR_SERIAL_BUF          TM_MAX_GLOBAL_OP +  231 /* rfmp_clear_serial_buf */
#define RFMP_GET_OFFSET_FROM_DBGAIN    TM_MAX_GLOBAL_OP +  232 /* rfmp_get_offset_from_dbgain */
#define RFMP_SET_CLK_MODULATION        TM_MAX_GLOBAL_OP +  233 /* rfmp_set_clk_modulation */
#define RFMP_SET_CLK_LVL_FREQ          TM_MAX_GLOBAL_OP +  234 /* rfmp_set_clk_lvl_freq   */
#define RFMP_SET_SRC_PHASE             TM_MAX_GLOBAL_OP +  235 /* rfmp_set_src_phase */
#define RFMP_SET_CLK_PA                TM_MAX_GLOBAL_OP +  236 /* rfmp_set_clk_pa */
#define RFMP_INIT_DRIVER               TM_MAX_GLOBAL_OP +  237 /* rfmp_init_driver */

#define LAST_RFMP_OPCODE               TM_MAX_GLOBAL_OP + 237

/*
** Define symbols so functab routine can process file.
 */
#define FIRST_RFMP_OPCODE    TM_MAX_GLOBAL_OP +  1
#define DUMMY_RFMP_OPCODE    LAST_RFMP_OPCODE +  1

#endif  /* RFMP_FCTTAB_H */





