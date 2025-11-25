/*
//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfp_wrappers.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
*
*    2003-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
*    2000-06-15    dlr    Added local_var to rfp measure
*    2000-01-05    dlr    Added modulation ltx_only support
*
*/
#ifndef RFP_WRAPPERS_HXX
#define RFP_WRAPPERS_HXX

#include "rfmp_local.hxx"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_phase( VOID );
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_err_buf(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_add_gen_calfactor(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_gen_calfactor(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gate(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_only_gate(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_clear_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_add_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_add_cals_embedded(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_prepare_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_enable_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_enable_cal_mode(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_nop(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_reset(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_port_wd(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_port_set(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_port_list_c(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_port_list_v(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_pin(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_pin_list_c(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_pin_list_v(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_reset(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_reset_gen(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_wait(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_settled(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_lo_src(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_lo_meas(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_connect_src(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_connect_meas(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_disconnect_all(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_disconnect_ports(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_fast(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_fast_tt(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_std(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_std_max(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_std_tt(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_gen(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_src_gen_tt(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_shift_src(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_shift_src_tt(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_meas_scal(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_meas_freq(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_meas_noise(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_meas_wbif(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_wbif_gain(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scalar(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_noise_scalar(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_scalar_phase(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_time_domain(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_raw(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_spec(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_noise_spec(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_spec_td(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_noise(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_noise_td(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_freq(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_scal_freq_level(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_clk_modulation(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_clk_lvl_freq(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_clk_pa(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_disconnect_pm(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_add_cal_comment(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_cal_comment(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_calpath(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_cal_factor(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_write_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_store_cal_factor(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_load_cals(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_register(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_rd_reg(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_set_gen(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_set_path(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_set_fifo(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_set_reg(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_talk(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_status(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE load_pinmap(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_listen(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_dev_clear(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_untalk_unl(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_remote_enable(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_gp_timeout(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_inventory(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_only_set_resbw(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_oneport_vector(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_oneport_vector(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_save_chan_list(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_twoport_vector(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_twoport_vector(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_mod_type(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_mod_input(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_mod_power_input(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_carrier_level (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_phase_noise_scalar (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_phase_noise_spec (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_load_user_window (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_lo_freq (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_meas_phase_noise (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_phase_noise (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_enable_twoport_cal_type(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_twoport_cal_type  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_read_last_twoport  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_ltx_read_last_oneport  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_user_resbw  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE store_state  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE restore_state  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE activate_head  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE deactivate_head  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_modulaton_mode (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_add_modulaton_mode (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_set_am_modulation  (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_meas_overflow (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_load_user_win (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_read_local_var (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_get_wbif_output_level (VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_embedded_twoport(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_embedded_oneport(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_restore_conn_gen_state(VOID);
IMPORT(rfp_wrappers.c)   APK_RET_TYPE rfp_init_driver(VOID);

IMPORT(rfp_wrappers.c)   VOID dyn_default_alloc   (VOID);
IMPORT(rfp_wrappers.c)   VOID rfp_set_ptrs        (VOID);

#ifdef _LTX_CXX
    }
#endif

/* Allow name mangling here */
IMPORT(rfmp_wrappers.c)  VOID set_global_lo_src( WORD hd, BOOL is_sourcing );
IMPORT(rfmp_wrappers.c)  BOOL get_global_lo_is_src( WORD hd );
    
    

#endif  /* RFP_WRAPPERS_HXX*/

