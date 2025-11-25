/*
//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfmp_wrappers.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
*
*   03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
*   00-08-07    dlr     Created from rfp_wrappers.h
*
*/
#ifndef RFMP_WRAPPERS_HXX
#define RFMP_WRAPPERS_HXX

#include "rfmp_local.hxx"

#ifdef _LTX_CXX
extern "C" 
    {
#endif
 
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_phase( VOID );
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE call_tm_done_hd_baseline ( VOID );
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_clear_serial_buf(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_err_buf(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_add_gen_calfactor(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_gen_calfactor(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gate(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_only_gate(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_clear_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_add_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_add_cals_embedded(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_prepare_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_enable_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_enable_cal_mode(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_nop(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_reset(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_port_wd(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_port_set(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_port_list_c(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_port_list_v(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_pin(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_pin_list_c(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_pin_list_v(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_reset(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_reset_gen(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_wait(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_settled(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_lo_src(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_lo_meas(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_connect_src(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_connect_meas(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_disconnect_all(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_disconnect_ports(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_fast(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_fast_tt(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_std(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_std_max(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_std_tt(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_gen(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_src_gen_tt(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_shift_src(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_shift_src_tt(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_meas_scal(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_meas_freq(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_meas_noise(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_meas_wbif(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_wbif_gain(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scalar(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_noise_scalar(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_scalar_phase(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_time_domain(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_raw(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_spec(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_noise_spec(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_spec_td(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_noise(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_noise_td(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_freq(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_scal_freq_level(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_clk_modulation(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_clk_lvl_freq(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_clk_pa(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_disconnect_pm(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_add_cal_comment(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_cal_comment(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_calpath(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_cal_factor(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_write_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_store_cal_factor(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_load_cals(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_register(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_rd_reg(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_set_gen(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_set_path(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_set_fifo(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_set_reg(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_talk(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE read_status(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE load_pinmap(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_listen(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_dev_clear(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_untalk_unl(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_remote_enable(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_gp_timeout(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_inventory(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_only_set_resbw(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_oneport_vector(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_oneport_vector(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_save_chan_list(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_twoport_vector(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_twoport_vector(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_mod_type(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_mod_input(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_mod_power_input(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_carrier_level (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_phase_noise_scalar (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_phase_noise_spec (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_load_user_window (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_lo_freq (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_meas_phase_noise (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_phase_noise (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_enable_twoport_cal_type(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_twoport_cal_type  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_read_last_twoport  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_ltx_read_last_oneport  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_user_resbw  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE store_state  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE restore_state  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE activate_head  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE deactivate_head  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_modulaton_mode (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_add_modulaton_mode (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_am_modulation  (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_meas_overflow (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_load_user_win (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_local_var (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_wbif_output_level (VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_embedded_twoport(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_embedded_oneport(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_read_quad_measure(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_restore_conn_gen_state(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_set_settle_time(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_get_offset_from_dbgain(VOID);
IMPORT(rfmp_wrappers.c)   APK_RET_TYPE rfmp_init_driver(VOID);
    
IMPORT(rfmp_wrappers.c)   VOID dyn_default_alloc   (VOID);
IMPORT(rfmp_wrappers.c)   VOID rfmp_set_ptrs        (VOID);
    
#ifdef _LTX_CXX
    }
#endif


#endif  /* RFMP_WRAPPERS_HXX*/

