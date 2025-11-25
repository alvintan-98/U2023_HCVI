/*******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	handlers.h 

	Maintenance Information:
                This file is included in tpa_lib/common/enum_names.c 
                only ( at the time of this writing)

	Created: Todd Kemmerling, July 14, 1992

	Purpose: This file is for Global tester types, rpc handlers.
    
	History:
          7-14-92   TRK  Creation. 
	  3-18-93   vas  Moved RTLS call back routines common to MM and DS from 'MM_hndlrs.h' to here
	 10-05-93   vas  Added hndlr_set_bid_array
	 3-30-94    vas  Added hndlr_write_i_tpa and hndlr_write_f_tpa
	 3-31-94    bs   Added hndlr_diag_rw_tpa
	  4-6-94    vas  Added hndlr_blk_wr_tpa
	  5-4-94    vas  Added hndlr_tr_resetkey
	 6-21-95    vas  Added hndlr_ld_reg_blk()
        12-17-96    vas  Revised for Delta NT (SPR LTXtr08407).
	 7-23-97    vas  Deleted obsolete functional test RTLSs (SPR LTXtr12059)
	 6-17-98    vas  Deleted obsolete load reg block handler (SPR LTXsj21499)
	 3-09-99    glt  Added support for ev_PT_scan_pins

********************************************************************************************************/

#include "fifo.h"

#if ENVISION_TC && !PHASE_EV_LIB

#include <stdarg.h>
#include "trigger.h"

/* EXTERN_CXX_FUNCTIONS go here */
#define OLD_RTLS_CXX_FUNCTION( rtn, args )  rtn args { return ("Old RTLS called "); }



char *evC_connect (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_disconnect (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_connect (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_float (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_int (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_pin_type (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_mod_pin_type (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_pin_type_mix (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_pin_type (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_block_write (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_read_float (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_read_int (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_system_reset (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_write_float (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_write_int (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_set_default_mode (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_set_default_power (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_set_default_relay (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_voltage_adc (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_voltage_adc (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_voltage_ps (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_current_ps (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_current_ps_pattern (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_current_ps (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_current_ps_pattern (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_voltage_ps (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_levels (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_levels (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_voltage_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_current_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_current_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_voltage_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_set_pins (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_set_pins (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_pin_mode (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_pin_mode (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_set_cbits (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_cbits (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);


#endif    /* #if ENVISION_TC && !PHASE_EV_LIB */

#ifdef cc_3      /* C++3.0 specific codes  */
rtts_handler (hndlr_bus_blast);
rtts_handler (hndlr_tpat_tim);
rtts_handler (hndlr_diag_rw);
rtts_handler (hndlr_diag_mem);
rtts_handler (hndlr_diag_loop);
rtts_handler (hndlr_diag_log);
rtts_handler (hndlr_diag_dma);
rtts_handler (hndlr_diag_rd);
rtts_handler (hndlr_write_i);
rtts_handler (hndlr_read_i);
rtts_handler (hndlr_write_i_sim);
rtts_handler (hndlr_metric_stuff);
rtts_handler (hndlr_write_f);
rtts_handler (hndlr_write_f_sim);
rtts_handler (hndlr_read_f);
rtts_handler (hndlr_ld_pt);
rtts_handler (hndlr_t_start);
rtts_handler (hn_ev_ss_create);
rtts_handler (hn_ev_ss_open);
rtts_handler (hn_ev_ss_close);
rtts_handler (hn_ev_ss_execute);
rtts_handler (hn_ev_ss_par_exec);
rtts_handler (hn_ev_ss_delete);
rtts_handler (hn_ev_ss_recreate);
rtts_handler (hn_ev_ss_dump);
rtts_handler (hndlr_grp_al);
rtts_handler (hndlr_grp_ch);
rtts_handler (hndlr_grp_chl);
rtts_handler (hndlr_grp_deal);
rtts_handler (hndlr_pin_map);
rtts_handler (hndlr_sys_rst);
rtts_handler (hndlr_ld_sys_t);
rtts_handler (hndlr_tpa_sync);
rtts_handler (hn_ev_fifo_sync);
rtts_handler (hn_ev_bft_get);
rtts_handler (hn_ev_bft_set);
rtts_handler (hn_ev_bft_alloc);
rtts_handler (hn_ev_bft_dealloc);
rtts_handler (hn_ev_bft_stuff);
rtts_handler (hn_ev_bft_create_composite);
rtts_handler (hndlr_get_v_ps);
rtts_handler (hndlr_get_markers);
rtts_handler (hndlr_v_ps);
rtts_handler (hndlr_measi_ps);
rtts_handler (hndlr_measi_psp);
rtts_handler (hndlr_init_t);
rtts_handler (hndlr_set_bid_array);
rtts_handler (hndlr_g_bid);
rtts_handler (hndlr_tpa_cf);
rtts_handler (hndlr_lvls);
rtts_handler (hndlr_g_lvls);
rtts_handler (hndlr_mod_pt);
rtts_handler (hndlr_get_pt);
rtts_handler (hndlr_v_ppmu);
rtts_handler (hndlr_get_v_ppmu);
rtts_handler (hndlr_measi_ppmu);
rtts_handler (hndlr_testi_ppmu);
rtts_handler (hndlr_conn);
rtts_handler (hndlr_disconn);
rtts_handler (hndlr_getconn);
rtts_handler (hndlr_setp);
rtts_handler (hndlr_gsetp);
rtts_handler (hndlr_measv_adc);
rtts_handler (hndlr_testv_adc);
rtts_handler (hndlr_test_pins);
rtts_handler (hndlr_test_pins_seq);
rtts_handler (hndlr_pt_alloc);
rtts_handler (hndlr_al_contig);
rtts_handler (hndlr_pt_dealloc);
rtts_handler (hndlr_deal_contig);
rtts_handler (ev_PT_cpm_overlay_size_check);
rtts_handler (hndlr_pt_reconf);
rtts_handler (hndlr_pt_clear_pm_exceptions);
rtts_handler (hndlr_pt_reset);
rtts_handler (hndlr_pt_dump);
rtts_handler (hndlr_pt_size);
rtts_handler (hndlr_ld_flat);
rtts_handler (hndlr_pt_pins);
rtts_handler (hndlr_pt_scan_pins);
rtts_handler (hndlr_pt_load_shift_hw);
rtts_handler (hndlr_mod_flat);
rtts_handler (hndlr_get_flat);
rtts_handler (hndlr_ucode);
rtts_handler (hndlr_q_diag);
rtts_handler (hndlr_ptmove);
rtts_handler (hndlr_cpm_auto);
rtts_handler (hndlr_exec_load);
rtts_handler (hndlr_focus_cal);
rtts_handler (hndlr_ld_attr);
rtts_handler (hndlr_ld_bytes_h);
rtts_handler (hndlr_del_zid);
rtts_handler (hndlr_ld_ltsmap);
rtts_handler (hn_ev_bft_adjust);
rtts_handler (hn_ev_bft_finished);
rtts_handler (hn_ev_bft_mindriver);
rtts_handler (hn_ev_bft_mincompare);
rtts_handler (hndlr_get_pli);
rtts_handler (hndlr_get_gpl);
rtts_handler (hndlr_patt_trans);
rtts_handler (hndlr_cap_levels);
rtts_handler (hndlr_fire_cap);
rtts_handler (hndlr_calc_trans);
rtts_handler (hndlr_wf_capt);
rtts_handler (hndlr_msd_alloc_overlay_id);
rtts_handler (hndlr_msd_dealloc_overlay_id);
rtts_handler (hndlr_msd_create_overlay);
rtts_handler (hndlr_msd_restore_overlay);
rtts_handler (hndlr_msd_create_timing_ss);
rtts_handler (hndlr_msd_create_lowspeed_ss);
rtts_handler (hndlr_msd_execute_ss);
rtts_handler (hndlr_msd_delete_ss);
rtts_handler (hndlr_power_status_query);
rtts_handler (hndlr_msd_vlsi_context);
rtts_handler (hndlr_vlsi_noaction_upper_timesets);
rtts_handler (hndlr_syncref_ctpatgen_timing_load);
rtts_handler (hndlr_hfm_update_fail_register_cache);
rtts_handler (hndlr_hfm_get_site_fails);
rtts_handler (hndlr_pin_mode);
rtts_handler (hndlr_get_pm);
rtts_handler (hndlr_set_cbits);
rtts_handler (hndlr_get_cbits);
rtts_handler (hndlr_get_errlog);
rtts_handler (hndlr_blk_wr);
rtts_handler (hndlr_blk_wr_tpa);
rtts_handler (hn_ev_caldata_save);
rtts_handler (hn_ev_caldata_restore);
rtts_handler (hndlr_get_segment_result_info);
rtts_handler (hndlr_write_i_tpa);
rtts_handler (hndlr_write_f_tpa);
rtts_handler (hndlr_diag_rw_tpa);
rtts_handler (hndlr_tr_resetkey);
rtts_handler (hndlr_TimeSearch_apps);

/*   The following c_rtts_handler functions are defined externally as C function
s   Neela 3/10/94 */

c_rtts_handler (hndlr_cxt_init);
c_rtts_handler (hndlr_cxt_set);
c_rtts_handler (hndlr_cxt_delete);
c_rtts_handler (hndlr_tpa_quit);
c_rtts_handler (car_dispatch);
c_rtts_handler (tpa_echo_handler);
c_rtts_handler (car_dispatch);
c_rtts_handler (hndlr_grp_c);
c_rtts_handler (hndlr_grp_d);
c_rtts_handler (hndlr_grp_del);
c_rtts_handler (hndlr_grp_ins);
c_rtts_handler (hndlr_grp_loc);
c_rtts_handler (ev_PT_load_vectors);
c_rtts_handler (ev_load_std_cal);
c_rtts_handler (hndlr_fire_sync_restart_vec);

#else   /* not cc_3 */

rtts_handler (hndlr_bus_blast);
rtts_handler (hndlr_tpat_tim);
rtts_handler (hndlr_diag_rw);
rtts_handler (hndlr_diag_mem);
rtts_handler (hndlr_diag_loop);
rtts_handler (hndlr_diag_log);
rtts_handler (hndlr_diag_dma);
rtts_handler (hndlr_diag_rd);
rtts_handler (hndlr_write_i);
rtts_handler (hndlr_write_i_sim);
rtts_handler (hndlr_read_i);
rtts_handler (hndlr_cxt_init);
rtts_handler (hndlr_cxt_set);
rtts_handler (hndlr_cxt_delete);
rtts_handler (hndlr_tpa_quit);
rtts_handler (hndlr_metric_stuff);
rtts_handler (hndlr_write_f);
rtts_handler (hndlr_write_f_sim);
rtts_handler (hndlr_read_f);
rtts_handler (car_dispatch);
rtts_handler (tpa_echo_handler);
rtts_handler (hndlr_ld_pt);
rtts_handler (hndlr_t_start);
rtts_handler (hn_ev_ss_create);
rtts_handler (hn_ev_ss_open);
rtts_handler (hn_ev_ss_close);
rtts_handler (hn_ev_ss_execute);
rtts_handler (hn_ev_ss_par_exec);
rtts_handler (hn_ev_ss_delete);
rtts_handler (hn_ev_ss_recreate);
rtts_handler (hn_ev_ss_dump);

rtts_handler (car_dispatch);

rtts_handler (hndlr_grp_al);
rtts_handler (hndlr_grp_ch);
rtts_handler (hndlr_grp_chl);
rtts_handler (hndlr_grp_deal);
rtts_handler (hndlr_pin_map);

rtts_handler (hndlr_sys_rst);
rtts_handler (hndlr_ld_sys_t);
rtts_handler (hndlr_tpa_sync);



rtts_handler (hn_ev_fifo_sync);
rtts_handler (hn_ev_bft_get);
rtts_handler (hn_ev_bft_set);
rtts_handler (hn_ev_bft_alloc);
rtts_handler (hn_ev_bft_dealloc);
rtts_handler (hn_ev_bft_stuff);
rtts_handler (hn_ev_bft_create_composite);
rtts_handler (hndlr_get_v_ps);
rtts_handler (hndlr_get_markers);
rtts_handler (hndlr_v_ps);
rtts_handler (hndlr_measi_ps);
rtts_handler (hndlr_measi_psp);
rtts_handler (hndlr_grp_c);
rtts_handler (hndlr_grp_d);

rtts_handler (hndlr_grp_del);
rtts_handler (hndlr_grp_ins);
rtts_handler (hndlr_grp_loc);

rtts_handler (hndlr_init_t);
rtts_handler (hndlr_set_bid_array);
rtts_handler (hndlr_g_bid);
rtts_handler (hndlr_tpa_cf);
rtts_handler (hndlr_lvls);
rtts_handler (hndlr_g_lvls);
rtts_handler (hndlr_mod_pt);
rtts_handler (hndlr_get_pt);
rtts_handler (hndlr_v_ppmu);
rtts_handler (hndlr_get_v_ppmu);
rtts_handler (hndlr_measi_ppmu);
rtts_handler (hndlr_testi_ppmu);
rtts_handler (hndlr_conn);
rtts_handler (hndlr_disconn);
rtts_handler (hndlr_getconn);
rtts_handler (hndlr_setp);
rtts_handler (hndlr_gsetp);
rtts_handler (hndlr_measv_adc);
rtts_handler (hndlr_testv_adc);
rtts_handler (hndlr_test_pins);
rtts_handler (hndlr_test_pins_seq);
rtts_handler (hndlr_pt_alloc);
rtts_handler (hndlr_al_contig);
rtts_handler (hndlr_pt_dealloc);
rtts_handler (hndlr_deal_contig);
rtts_handler (ev_PT_cpm_overlay_size_check);
rtts_handler (hndlr_pt_reconf);
rtts_handler (hndlr_pt_clear_pm_exceptions);
rtts_handler (hndlr_pt_reset);
rtts_handler (hndlr_pt_dump);
rtts_handler (hndlr_pt_size);
rtts_handler (hndlr_ld_flat);
rtts_handler (hndlr_pt_pins);
rtts_handler (hndlr_pt_scan_pins);
rtts_handler (hndlr_pt_load_shift_hw);
rtts_handler (hndlr_mod_flat);
rtts_handler (hndlr_get_flat);
rtts_handler (hndlr_ucode);
rtts_handler (ev_PT_load_vectors);
rtts_handler (hndlr_q_diag);
rtts_handler (hndlr_ptmove);
rtts_handler (hndlr_t4gl_patt);
rtts_handler (hndlr_e4gl_patt);
rtts_handler (hndlr_cpm_auto);
rtts_handler (hndlr_exec_load);
rtts_handler (hndlr_focus_cal);
rtts_handler (ev_load_std_cal);
rtts_handler (hndlr_ld_attr);
rtts_handler (hndlr_ld_bytes_h);
rtts_handler (hndlr_del_zid);
rtts_handler (hndlr_ld_ltsmap);
rtts_handler (hn_ev_bft_adjust);
rtts_handler (hn_ev_bft_finished);
rtts_handler (hn_ev_bft_mindriver);
rtts_handler (hn_ev_bft_mincompare);
rtts_handler (hndlr_get_pli);
rtts_handler (hndlr_get_gpl);
rtts_handler (hndlr_patt_trans);
rtts_handler (hndlr_cap_levels);
rtts_handler (hndlr_fire_cap);
rtts_handler (hndlr_calc_trans);
rtts_handler (hndlr_wf_capt);
rtts_handler (hndlr_msd_alloc_overlay_id);
rtts_handler (hndlr_msd_dealloc_overlay_id);
rtts_handler (hndlr_msd_create_overlay);
rtts_handler (hndlr_msd_restore_overlay);
rtts_handler (hndlr_msd_create_timing_ss);
rtts_handler (hndlr_msd_create_lowspeed_ss);
rtts_handler (hndlr_msd_execute_ss);
rtts_handler (hndlr_msd_delete_ss);
rtts_handler (hndlr_power_status_query);
rtts_handler (hndlr_msd_vlsi_context);
rtts_handler (hndlr_vlsi_noaction_upper_timesets);
rtts_handler (hndlr_syncref_ctpatgen_timing_load);
rtts_handler (hndlr_hfm_update_fail_register_cache);
rtts_handler (hndlr_hfm_get_site_fails);
rtts_handler (hndlr_pin_mode);
rtts_handler (hndlr_get_pm);
rtts_handler (hndlr_set_cbits);
rtts_handler (hndlr_get_cbits);
rtts_handler (hndlr_get_errlog);
rtts_handler (hndlr_blk_wr);
rtts_handler (hndlr_blk_wr_tpa);
rtts_handler (MemoryDiagInTPA_hndlr);
rtts_handler (hn_ev_caldata_save);
rtts_handler (hn_ev_caldata_restore);
rtts_handler (hndlr_get_segment_result_info);
rtts_handler (hndlr_write_i_tpa);
rtts_handler (hndlr_write_f_tpa);
rtts_handler (hndlr_diag_rw_tpa);
rtts_handler (hndlr_tr_resetkey);
rtts_handler (hndlr_TimeSearch_apps);
rtts_handler (hndlr_fire_sync_restart_vec);
rtts_handler (hndlr_hsio_set_lapis_clocks);
rtts_handler (hndlr_hsio_load_sequence);

#endif  /* cc_3 */


