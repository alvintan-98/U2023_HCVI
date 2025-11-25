#ifndef RFP_FCTTAB_H
#define RFP_FCTTAB_H

/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997, LTX Corporation
 *
 *
 *  RFP_FCTTAB.H -- Opcodes for the RFP, to be processed into a
 *                   branch table by "offset_functab"
 *
 *                   In global_opcodes.h,    TM_MAX_GLOBAL_OP defined as 63
 *
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  03-02-28   jvf   SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  00-11-06   dlr   Added RFP_ADD_CAL_EMBEDDED
 *  00-06-15   dlr   Added local_var for rfp measure
 *  00-01-05   dlr   Added modulation ltx_only support
 *  99-02-08   rjn   Removed RFP_RESET_GEN opcode
 *  98-11-30   rjn   File Created.
 */


#define RFP_EOAP                      TM_MAX_GLOBAL_OP +   1  /* eoap */
#define RFP_PORT_WORD                 TM_MAX_GLOBAL_OP +   2  /* rfp_port_wd */
#define RFP_PORT_SET                  TM_MAX_GLOBAL_OP +   3  /* rfp_port_set */
#define RFP_PORT_LIST_C               TM_MAX_GLOBAL_OP +   4  /* rfp_port_list_c */
#define RFP_PORT_LIST_V               TM_MAX_GLOBAL_OP +   5  /* rfp_port_list_v */
#define RFP_PIN                       TM_MAX_GLOBAL_OP +   6  /* rfp_pin */
#define RFP_PIN_LIST_C                TM_MAX_GLOBAL_OP +   7  /* rfp_pin_list_c */
#define RFP_PIN_LIST_V                TM_MAX_GLOBAL_OP +   8  /* rfp_pin_list_v */
#define RFP_RESET                     TM_MAX_GLOBAL_OP +   9  /* rfp_reset */
#define RFP_WAIT                      TM_MAX_GLOBAL_OP +  10  /* rfp_wait */
#define RFP_SETTLED                   TM_MAX_GLOBAL_OP +  11  /* rfp_settled */
#define RFP_ENABLE_LO_SRC             TM_MAX_GLOBAL_OP +  12  /* rfp_lo_src */
#define RFP_ENABLE_LO_MEAS            TM_MAX_GLOBAL_OP +  13  /* rfp_lo_meas */
#define RFP_CONN_SRC                  TM_MAX_GLOBAL_OP +  14  /* rfp_connect_src */
#define RFP_CONN_MEAS                 TM_MAX_GLOBAL_OP +  15  /* rfp_connect_meas */
#define RFP_DISCONNECT_ALL            TM_MAX_GLOBAL_OP +  16  /* rfp_disconnect_all */
#define RFP_DISCONNECT_PORTS          TM_MAX_GLOBAL_OP +  17  /* rfp_disconnect_ports */
#define RFP_SET_SRC_FAST              TM_MAX_GLOBAL_OP +  18  /* rfp_set_src_fast */
#define RFP_SET_SRC_FAST_TT           TM_MAX_GLOBAL_OP +  19  /* rfp_set_src_fast_tt */
#define RFP_SET_SRC_STD               TM_MAX_GLOBAL_OP +  20  /* rfp_set_src_std */
#define RFP_SET_SRC_STD_MAX           TM_MAX_GLOBAL_OP +  21  /* rfp_set_src_std_max */
#define RFP_SET_SRC_STD_TT            TM_MAX_GLOBAL_OP +  22  /* rfp_set_src_std_tt */
#define RFP_SET_SRC_GEN               TM_MAX_GLOBAL_OP +  23  /* rfp_set_src_gen */
#define RFP_SET_SRC_GEN_TT            TM_MAX_GLOBAL_OP +  24  /* rfp_set_src_gen_tt */
#define RFP_SHIFT_SRC                 TM_MAX_GLOBAL_OP +  25  /* rfp_shift_src */
#define RFP_SHIFT_SRC_TT              TM_MAX_GLOBAL_OP +  26  /* rfp_shift_src_tt */
#define RFP_SET_MEAS_SCAL             TM_MAX_GLOBAL_OP +  27  /* rfp_set_meas_scal */
#define RFP_SET_MEAS_FREQ             TM_MAX_GLOBAL_OP +  28  /* rfp_set_meas_freq */
#define RFP_SET_MEAS_NOISE            TM_MAX_GLOBAL_OP +  29  /* rfp_set_meas_noise */
#define RFP_SET_MEAS_WBIF             TM_MAX_GLOBAL_OP +  30  /* rfp_set_meas_wbif */
#define RFP_READ_WBIF_GAIN            TM_MAX_GLOBAL_OP +  31  /* rfp_read_wbif_gain */
#define RFP_MEAS_SCALAR               TM_MAX_GLOBAL_OP +  33  /* rfp_meas_scalar */
#define RFP_MEAS_RAW                  TM_MAX_GLOBAL_OP +  34  /* rfp_meas_raw */
#define RFP_MEAS_SCAL_SPEC            TM_MAX_GLOBAL_OP +  35  /* rfp_meas_scal_spec */
#define RFP_MEAS_SCAL_SPEC_TD         TM_MAX_GLOBAL_OP +  36  /* rfp_meas_scal_spec_td */
#define RFP_MEAS_NOISE                TM_MAX_GLOBAL_OP +  37  /* rfp_meas_scal_noise */
#define RFP_MEAS_NOISE_TD             TM_MAX_GLOBAL_OP +  38  /* rfp_meas_scal_noise_td */
#define RFP_MEAS_FREQ                 TM_MAX_GLOBAL_OP +  39  /* rfp_meas_scal_freq */
#define RFP_MEAS_FREQ_LEVEL           TM_MAX_GLOBAL_OP +  40  /* rfp_meas_scal_freq_level */
#define RFP_DISCONNECT_PM             TM_MAX_GLOBAL_OP +  41  /* rfp_disconnect_pm */
#define RFP_READ_CAL                  TM_MAX_GLOBAL_OP +  42  /* rfp_read_cal_factor */
#define RFP_WRITE_CAL                 TM_MAX_GLOBAL_OP +  43  /* rfp_write_cals */
#define RFP_STORE_CAL                 TM_MAX_GLOBAL_OP +  44  /* rfp_store_cal_factor */
#define RFP_STORE_STATE               TM_MAX_GLOBAL_OP +  45  /* store_state */
#define RFP_LOAD_STATE                TM_MAX_GLOBAL_OP +  46  /* restore_state */
#define RFP_LOAD_CAL                  TM_MAX_GLOBAL_OP +  47  /* rfp_load_cals */
#define RFP_RD_STATUS                 TM_MAX_GLOBAL_OP +  48  /* rfp_read_status */
#define RFP_LTX_RD_REG                TM_MAX_GLOBAL_OP +  49  /* rfp_ltx_rd_reg */
#define RFP_LTX_SET_GEN               TM_MAX_GLOBAL_OP +  50  /* rfp_ltx_set_gen */
#define RFP_LTX_SET_REG               TM_MAX_GLOBAL_OP +  51  /* rfp_ltx_set_reg */
#define RFP_GP_TALK                   TM_MAX_GLOBAL_OP +  52  /* rfp_gp_talk */
#define RFP_LTX_SET_PATH              TM_MAX_GLOBAL_OP +  53  /* rfp_ltx_set_path */
#define RFP_LTX_SET_FIFO              TM_MAX_GLOBAL_OP +  54  /* rfp_ltx_set_fifo */
#define RFP_GET_TIME_DOM              TM_MAX_GLOBAL_OP +  55  /* rfp_get_time_domain */
#define RFP_NO_OP                     TM_MAX_GLOBAL_OP +  56  /* rfp_nop */
#define RFP_GATE                      TM_MAX_GLOBAL_OP +  57  /* rfp_gate */
#define RFP_CLEAR_CAL                 TM_MAX_GLOBAL_OP +  58  /* rfp_clear_cals */
#define RFP_ADD_CAL                   TM_MAX_GLOBAL_OP +  59  /* rfp_add_cals */
#define RFP_PREPARE_CAL               TM_MAX_GLOBAL_OP +  60  /* rfp_prepare_cals */
#define RFP_ENABLE_CAL_MODE           TM_MAX_GLOBAL_OP +  61  /* rfp_enable_cal_mode */
#define RFP_ENABLE_CAL                TM_MAX_GLOBAL_OP +  62  /* rfp_enable_cals */
#define RFP_GP_LISTEN                 TM_MAX_GLOBAL_OP +  63  /* rfp_gp_listen */
#define RFP_GP_DEV_CLR                TM_MAX_GLOBAL_OP +  64  /* rfp_gp_dev_clear */
#define RFP_GP_UNTALK_UNL             TM_MAX_GLOBAL_OP +  65  /* rfp_gp_untalk_unl */
#define RFP_GP_REMOTE_ENABLE          TM_MAX_GLOBAL_OP +  66  /* rfp_gp_remote_enable */
#define RFP_GP_TIMEOUT                TM_MAX_GLOBAL_OP +  67  /* rfp_gp_timeout */
#define RFP_LTX_ONLY_GATE             TM_MAX_GLOBAL_OP +  68  /* rfp_ltx_only_gate */
#define RFP_GET_SCALAR_PHASE          TM_MAX_GLOBAL_OP +  69  /* rfp_get_scalar_phase */
#define RFP_GET_INVENTORY             TM_MAX_GLOBAL_OP +  70  /* rfp_get_inventory */
#define RFP_LTX_ONLY_SET_RESBW        TM_MAX_GLOBAL_OP +  71  /* rfp_ltx_only_set_resbw */
#define RFP_READ_CALPATH              TM_MAX_GLOBAL_OP +  72  /* rfp_read_calpath */
#define RFP_MEAS_NOISE_SCAL           TM_MAX_GLOBAL_OP +  73  /* rfp_meas_noise_scalar */
#define RFP_MEAS_NOISE_SPEC           TM_MAX_GLOBAL_OP +  74  /* rfp_meas_noise_spec */
#define RFP_ADD_GEN_CAL               TM_MAX_GLOBAL_OP +  75  /* rfp_add_gen_calfactor */
#define RFP_READ_GEN_CAL              TM_MAX_GLOBAL_OP +  76  /* rfp_read_gen_calfactor */
#define RFP_READ_ERR_BUF              TM_MAX_GLOBAL_OP +  77  /* rfp_read_err_buf */
#define RFP_MEAS_ONEPORT_VECT         TM_MAX_GLOBAL_OP +  78  /* rfp_meas_oneport_vector */
#define RFP_SET_ONEPORT_VECT          TM_MAX_GLOBAL_OP +  79  /* rfp_set_oneport_vector */
#define RFP_ADD_CAL_COMMENT           TM_MAX_GLOBAL_OP +  80  /* rfp_add_cal_comment */
#define RFP_GET_CAL_COMMENT           TM_MAX_GLOBAL_OP +  81  /* rfp_get_cal_comment */
#define RFP_SAVE_CHAN_LIST            TM_MAX_GLOBAL_OP +  82  /* rfp_save_chan_list */
#define RFP_SET_TWOPORT_VECT          TM_MAX_GLOBAL_OP +  83  /* rfp_set_twoport_vector */
#define RFP_MEAS_TWOPORT_VECT         TM_MAX_GLOBAL_OP +  84  /* rfp_meas_twoport_vector */
#define RFP_LTX_MOD_TYPE              TM_MAX_GLOBAL_OP +  85  /* rfp_ltx_mod_type */
#define RFP_LTX_MOD_INPUT             TM_MAX_GLOBAL_OP +  86  /* rfp_ltx_mod_input */
#define RFP_LTX_MOD_POWER_INPUT       TM_MAX_GLOBAL_OP +  87  /* rfp_ltx_mod_power_input */
#define RFP_GET_CARRIER_LEVEL         TM_MAX_GLOBAL_OP +  88  /* rfp_get_carrier_level */
#define RFP_MEAS_PHASE_NOISE_SCAL     TM_MAX_GLOBAL_OP +  89  /* rfp_meas_phase_noise_scalar */
#define RFP_MEAS_PHASE_NOISE_SPEC     TM_MAX_GLOBAL_OP +  90  /* rfp_meas_phase_noise_spec */
#define RFP_LOAD_USER_WINDOW          TM_MAX_GLOBAL_OP +  91  /* rfp_load_user_window */
#define RFP_GET_LO_FREQ               TM_MAX_GLOBAL_OP +  92  /* rfp_get_lo_freq */
#define RFP_SET_MEAS_PHASE_NOISE      TM_MAX_GLOBAL_OP +  93  /* rfp_set_meas_phase_noise */
#define RFP_MEAS_PHASE_NOISE          TM_MAX_GLOBAL_OP +  94  /* rfp_meas_phase_noise */
#define RFP_ENABLE_TWOPORT_CAL_TYPE   TM_MAX_GLOBAL_OP +  95  /* rfp_enable_twoport_cal_type */
#define RFP_READ_TWOPORT_CAL_TYPE     TM_MAX_GLOBAL_OP +  96  /* rfp_read_twoport_cal_type   */
#define RFP_LTX_READ_LAST_TWOPORT     TM_MAX_GLOBAL_OP +  97  /* rfp_ltx_read_last_twoport   */
#define RFP_LTX_READ_LAST_ONEPORT     TM_MAX_GLOBAL_OP +  98  /* rfp_ltx_read_last_oneport   */
#define RFP_SET_USER_RESBW            TM_MAX_GLOBAL_OP +  99  /* rfp_set_user_resbw */
#define RFP_SET_MODULATON_MODE        TM_MAX_GLOBAL_OP +  100 /* rfp_set_modulaton_mode    */
#define RFP_ADD_MODULATON_MODE        TM_MAX_GLOBAL_OP +  101 /* rfp_add_modulaton_mode */
#define RFP_SET_AM_MODULATION         TM_MAX_GLOBAL_OP +  102 /* rfp_set_am_modulation     */
#define RFP_MEAS_OVERFLOW             TM_MAX_GLOBAL_OP +  103 /* rfp_meas_overflow */
#define RFP_LOAD_USER_WIN             TM_MAX_GLOBAL_OP +  104 /* rfp_load_user_win */
#define RFP_READ_LOCAL_VAR            TM_MAX_GLOBAL_OP +  105 /* rfp_read_local_var */
#define RFP_GET_WBIF_OUTPUT_LEVEL     TM_MAX_GLOBAL_OP +  106 /* rfp_get_wbif_output_level */
#define RFP_ADD_CAL_EMBEDDED          TM_MAX_GLOBAL_OP +  107 /* rfp_add_cals_embedded */
#define RFP_EMBEDDED_TWOPORT          TM_MAX_GLOBAL_OP +  108 /* rfp_embedded_twoport */
#define RFP_EMBEDDED_ONEPORT          TM_MAX_GLOBAL_OP +  109 /* rfp_embedded_oneport */
#define RFP_LOAD_CONN_GEN_STATE       TM_MAX_GLOBAL_OP +  110 /* rfp_restore_conn_gen_state */
#define RFP_SET_CLK_MODULATION        TM_MAX_GLOBAL_OP +  111 /* rfp_set_clk_modulation */
#define RFP_SET_CLK_LVL_FREQ          TM_MAX_GLOBAL_OP +  112 /* rfp_set_clk_lvl_freq   */
#define RFP_SET_SRC_PHASE             TM_MAX_GLOBAL_OP +  113 /* rfp_set_src_phase */
#define RFP_SET_CLK_PA                TM_MAX_GLOBAL_OP +  114 /* rfp_set_clk_pa */
#define RFP_INIT_DRIVER               TM_MAX_GLOBAL_OP +  115 /* rfp_init_driver */

#define LAST_RFP_OPCODE               TM_MAX_GLOBAL_OP +  115

/*
** Define symbols so functab routine can process file.
 */
#define FIRST_RFP_OPCODE   TM_MAX_GLOBAL_OP +  1
#define DUMMY_RFP_OPCODE    LAST_RFP_OPCODE +  1

#endif  /* RFP_FCTTAB_H */














