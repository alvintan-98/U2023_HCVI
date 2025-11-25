/* include file for hsd_tables.c for ansi and C++ 
 *
 * Copyright 1987,88,89,90,91,92,93 LTX Corporation
 *
 *  Revision:
 *
 *  05-03-15    mrl     Added support for EXTM26 (DIGHSB)
 *  05-03-15    mrl     Added support for EXTM25 (HCOVI)
 *  00-08-02    dlr     Added rfmp_tab
 *  98-05-07    cheil   Added mclk_tab.
 *  97-09-03    rice    Added RF3G support.
 *  97-03-17    rtp     HSDP/MCLK added dp_clk_hs_source_tab
 *  95-08-11    jfs     SPR6975 - rf0x status added tables rf01_tab and rf02_tab.
 *  03/11/95    pk      SPR #6152 - DPS_STAT -> DPS_STATUS
 *  94-Mar-28   RTP     SPR 4939 Added a_b_ab_tab
 *  01/25/94    pk      add declarations for new TMU status pge tables
 *  12/03/93    Dan     Consolidated the HSC/SSD format tables into one table called
 *                      dp_chan_hsx_format_tab[]. The DP driver now sends up an index into
 *                      this table. Since the stop bit was added to the format (BIT 7),
 *                      using the straight format value would have required too large of a table. 
 *                      The format was changed to prevent a recompile in the future. (spr 4793) 
 *  11/18/93    pk      SPR #2807 - add alrm_chan_tab
 *  08-23-93    JEC     Added flt_2f_7_rng and flt_m3_1f_rng for signal guards.
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  05-03-93    Dan     Changed names of HSC tables from hsc to hsx to
 *                      use for both the HSC and the SSD.
 *  02-17-93    JEC     added low_high_tab
 *  93-Apr-15   RTP     SPR 4005   Added RNGS z_35_rng
 *  93-Jan-12   RTP     added dp_vms_resolution_tab, dp_vms_gaussian_tab,
 *                            dp_vms_src_filter_tab, dp_vms_mea_filter_tab,
 *                            dp_vms_misc_filter_tab, dp_vms_misc_filter_tab,
 *                            dp_vms_mix_bus_tab
 *  10-30-92    Wendy   added dp_dsp_error_tab
 *  07-15-92    Wendy   added dp_vms_src_rng_tab
 *  04-01-92    Wendy   added HSC related tables
 *  03-25-92    Wendy   added dp_vms20_ipg_tab
 *  03-18-92    Wendy   Finished adding vms tables 
 *  02-12-92    Wendy   Added new vms8 tables
 *  01/20/92    Wendy   Added dp_spg_tab
 *  11/18/91    Ruth    TASK FORCE ANSI
 *  08/03/91    pk      add PVI structures
 *  01/31/91    Ruth    created
*/

#ifndef HSD_TABLES_H
#define HSD_TABLES_H

#include <util/ltx_trans_path.h>
#include "include/pr_hw_rtns.h"
#include "include/ap_status_page.h"
#include "include/ms_status_page.h"
#include "include/dps_status.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
extern RNGS         z_1_rng;
extern RNGS         z_2_rng;
extern RNGS         z_3_rng;
extern RNGS         z_4_rng;
extern RNGS         z_5_rng;
extern RNGS         z_6_rng;
extern RNGS         z_7_rng;
extern RNGS         z_8_rng;
extern RNGS         z_10_rng; 
extern RNGS         z_11_rng;
extern RNGS         z_13_rng;
extern RNGS         z_14_rng;
extern RNGS         z_15_rng;
extern RNGS         z_17_rng;
extern RNGS         z_18_rng;
extern RNGS         z_20_rng;
extern RNGS         z_31_rng;
extern RNGS         z_35_rng;
extern RNGS         z_39_rng;
extern RNGS         z_100_rng;
extern RNGS         z_120_rng;
extern RNGS         z_8191_rng;
extern RNGS         z_64k_rng;
extern RNGS         wrd_rng;
extern RNGS         one_1_rng;
extern RNGS         one_2_rng;
extern RNGS         one_3_rng;
extern RNGS         one_4_rng;
extern RNGS         one_5_rng;
extern RNGS         one_8_rng;
extern RNGS         one_9_rng;
extern RNGS         dp_chan_rng;
extern RNGS         one_127_rng;
extern RNGS         two_6_rng;
extern RNGS         two_19_rng;
extern RNGS         two_256_rng;
extern RNGS         three_5_rng;
extern RNGS         five_8_rng;
extern RNGS         six_8_rng;
extern RNGS         baud_rng;
extern RNGS         six_bit_rng;
extern RNGS         int_16_rng;
extern RNGS         flt_30_rng;
extern RNGS         flt_32_rng;
extern RNGS         flt_z1_rng;
extern RNGS         flt_8_rng;
extern RNGS         ws_range_rng;
extern RNGS         flt_z1000_rng;
extern RNGS         flt_2_6_half_rng;
extern RNGS         flt_2_21_half_rng;
extern RNGS         flt_2f_7_rng;
extern RNGS         flt_m3_1f_rng;
extern HTFMT        flt_11_form;
extern HTFMT        flt_15_form;
extern HTFMT        enum_2_form;
extern HTFMT        enum_4_form;
extern HTFMT        enum_5_form;
extern HTFMT        enum_6_form;
extern HTFMT        enum_7_form;
extern HTFMT        enum_8_form;
extern HTFMT        enum_9_form;
extern HTFMT        enum_10_form;
extern HTFMT        enum_11_form;
extern HTFMT        enum_12_form;
extern HTFMT        enum_15_form;
extern HTFMT        enum_16_form;
extern HTFMT        enum_18_form;
extern HTFMT        enum_20_form;
extern HTFMT        enum_22_form;
extern HTFMT        int_4_form;
extern HTFMT        int_5_form;
extern HTFMT        int_6_form;
extern HTFMT        int_7_form;
extern HTFMT        int_8_form;
extern HTFMT        int_9_form;
extern HTFMT        int_11_form;
extern HTFMT        int_15_form;
extern HTFMT        hex_9_form;
extern HTFMT        hex_11_form;
extern HTFMT        packed_form;
extern HTFMT        cb_form;
extern UNITS        vlt_units;
extern UNITS        Hz_units;
extern UNITS        amp_units;
extern UNITS        mA_units;
extern UNITS        sec_units;
extern UNITS        f_units;
extern TEXT_TAB     a_b_ab_tab[];
extern TEXT_TAB     yn_tab[];
extern TEXT_TAB     oc_tab[];
extern TEXT_TAB     on_off_tab[];
extern TEXT_TAB     low_high_tab[];
extern TEXT_TAB     tf_tab[];
extern TEXT_TAB     ynp_tab[];
extern TEXT_TAB     odd_even_tab[];
extern TEXT_TAB     pf_tab[];
extern TEXT_TAB     allot_stat_tab[];   
extern RNGS         allot_stat_rng;   
extern TEXT_TAB    dp_chan_stat_driver_tab[];
extern TEXT_TAB    dp_chan_driver_tab[];
extern TEXT_TAB    dp_chan_config_tri_arg_tab[];
extern TEXT_TAB    dp_chan_chip_type_tab_a[];
extern TEXT_TAB    dp_chan_clk_config_tab[];                               
extern TEXT_TAB    dp_chan_data_opt_tab[];
extern TEXT_TAB    dp_chan_control_opt_tab[];
extern TEXT_TAB    dp_chan_stat_dfmt_tab[];
extern TEXT_TAB    dp_chan_stat_src_tab[];
extern TEXT_TAB    dp_chan_stat_cfmt_tab[]; 
extern TEXT_TAB    dp_chan_mux_tab[]; 
extern TEXT_TAB    dp_chan_hsx_mux_tab[]; 
extern TEXT_TAB    dp_chan_hsx_format_tab[]; 
extern TEXT_TAB    dp_chan_chip_type_tab_b[];
extern TEXT_TAB     dp_chan_card_type_tab[];
extern TEXT_TAB     dp_chan_board_type_tab[];
extern TEXT_TAB     dp_chan_marker_tab[];
extern TEXT_TAB     dp_chan_timeline_conn_tab[];
extern TEXT_TAB     dp_chan_send_mux_tab[];
extern TEXT_TAB     dp_chan_mode_src_tab[];
extern TEXT_TAB     dp_chan_mode_tab[];
extern TEXT_TAB     dp_chan_tri_arg_tab[];
extern TEXT_TAB     dp_chan_stat_fmt_arg_tab[];
extern TEXT_TAB     dp_chan_load_arg_tab[];
extern TEXT_TAB     dp_chan_edge_arg_tab[];
extern TEXT_TAB     dp_chan_mode_dfmt_tab[];
extern TEXT_TAB     dp_chan_mode_cfmt_tab[];
extern TEXT_TAB     dp_chan_st_fmt_mode_format_tab[];
extern TEXT_TAB     dp_chan_mode_masked_enabled_tab[];
extern TEXT_TAB     dp_chan_mode_tm_src_tab[];
extern TEXT_TAB     dp_chan_mode_marker_a_tab[];
extern TEXT_TAB     dp_chan_mode_marker_b_tab[];
extern TEXT_TAB     dp_spg_cpa_source_tab[];
extern TEXT_TAB     dp_spg_bit_mode_tab[];
extern TEXT_TAB     dp_spg_flags_tab[];
extern TEXT_TAB     dp_spg_recv_funct_tab[];
extern TEXT_TAB     dp_spg_recvh_funct_tab[];
extern TEXT_TAB     dp_spg_recvl_funct_tab[];
extern TEXT_TAB     dp_spg_expect_tab[];
extern TEXT_TAB     dp_spg_violation_tab[];
extern TEXT_TAB     dp_vms8_mea_con_tab[];
extern TEXT_TAB     dp_vms8_ipg_tab[];
extern TEXT_TAB     dp_vms20_ipg_tab[];
extern TEXT_TAB     dp_vms8_filter_tab[];
extern TEXT_TAB     dp_vms8_imp_tab[];
extern TEXT_TAB     dp_vms_in_out_tab[];
extern TEXT_TAB     dp_vmshs_rng_tab[];
extern TEXT_TAB     dp_vms8_term_tab[];
extern TEXT_TAB     dp_vms8_sync_tab[];
extern TEXT_TAB     dp_vms20_sync_tab[];
extern TEXT_TAB     dp_dsp_error_tab[];

extern TEXT_TAB     dp_vms_resolution_tab[];
extern TEXT_TAB     dp_vms_gaussian_tab[];
extern TEXT_TAB     dp_vms_src_filter_tab[];
extern TEXT_TAB     dp_vms_mea_filter_tab[];
extern TEXT_TAB     dp_vms_misc_filter_tab[];
extern TEXT_TAB     dp_vms_mix_bus_tab[];
extern TEXT_TAB     dp_vms_offset_ref_tab[];
extern TEXT_TAB     dp_vmshr_src_rng_tab[];
extern TEXT_TAB     dp_vmshr_mea_rng_tab[];
extern TEXT_TAB     dp_vms_board_missing_tab[];

extern TEXT_TAB     pasfail_tab[];
extern TEXT_TAB     onoff_tab[];
extern TEXT_TAB     dp_ipg_cond_tab[];
extern TEXT_TAB     dp_clk_ref_tab[];
extern TEXT_TAB     dp_clk_vms_tab[];
extern TEXT_TAB     dp_clk_mode_tab[];
extern TEXT_TAB     dp_clk_edge_tab[];
extern TEXT_TAB     dp_clk_track_ref_tab[];
extern TEXT_TAB     dp_clk_hs_source_tab[];
extern TEXT_TAB     pm_evt_seq_tab[];
extern TEXT_TAB     pm_intr_tab[];
extern TEXT_TAB     pm_source_tab[];
extern TEXT_TAB     pm_edge_tab[];
extern TEXT_TAB     pm_act_stat_tab[];
extern TEXT_TAB     pm_st_tab[];
extern TEXT_TAB     pm_clk_gen_ref_tab[];
extern TEXT_TAB     pm_dds_ref_tab[];
extern TEXT_TAB     pm_state_tab[];
extern TEXT_TAB     pm_dds_phase_tab[];
extern TEXT_TAB     pm_pll_ref_tab[];
extern TEXT_TAB     pm_meas_src_tab[];
extern WORD         pm_bidir_width;
extern TEXT_TAB     pm_bidir_dpmc_tab[];
extern RNGS         pm_bidir_dpmc_rng;
extern TEXT_TAB     pm_bidir_dptl_tab[];
extern RNGS         pm_bidir_dptl_rng;
extern TEXT_TAB     laser_name_tab[];
extern TEXT_TAB     laser_galvo_status[];
extern TEXT_TAB     laser_trim_term[];
extern TEXT_TAB     laser_limit_crossing[];
extern TEXT_TAB     laser_temp[];
extern TEXT_TAB     laser_collimator[];
extern TEXT_TAB     laser_modes[];
extern TEXT_TAB     laser_status[];
extern HTTAB        yn_8_tab[];
extern HTTAB        yn_10_tab[];
extern HTTAB        yn_12_tab[];
extern HTTAB        on_off_4_tab[];
extern HTTAB        on_off_5_tab[];
extern HTTAB        on_off_6_tab[];
extern HTTAB        on_off_7_tab[];
extern HTTAB        on_off_9_tab[];
extern HTTAB        op_cl_8_tab[];
extern HTTAB        gear_tab[];
extern HTTAB        ht_tab[];
extern HTTAB        high_tab[];
extern HTTAB        light_tab[];
extern HTTAB        dir_tab[];
extern HTTAB        turn_tab[];
extern UNITS        car_mi;
extern UNITS        car_km;
extern HTTAB        t1_tab[];
extern HTTAB        par_tab[];
extern HTTAB        mod_tab[];
extern HTTAB        ln_tab[];
extern HTTAB        rs232_tab[];
extern HTTAB        rem_tab[];
extern HTTAB        srq_tab[];
extern HTTAB        ugpib_tab[];
extern HTTAB        cb_hl_tab[];
extern HTTAB        cbits_tab[];
extern HTTAB        pm_tab[];
extern HTTAB        laser_tab[];
extern HTTAB        phpp_tab[];
extern HTTAB        hlt_tab[];
extern HTTAB        int_tab[];
extern HTTAB        phgpib_tab[];
extern HTTAB        phcntrl_tab[];
extern HTTAB        phrs232_tab[];
extern HTTAB        phext_tab[];
extern HTTAB        phocs_tab[];
extern HTTAB        wm_mode_tab[];
extern HTTAB        wm_res_tab[];
extern HTTAB        wm_port_tab[];
extern HTTAB        wm_ntch_tab[];
extern HTTAB        lpf_ntch_tab[];
extern HTTAB        ms_mem_tab[];
extern HTTAB        wm_tab[];
extern HTTAB        ws_mode_tab[];
extern HTTAB        ws_out_tab[];
extern HTTAB        ws_port_tab[];
extern HTTAB        ws_tab[];
extern HTTAB        hl_tab[];
extern HTTAB        vlt_tab[];
extern HTTAB        vlt_amp_tab[];
extern HTTAB        ap_mode_tab[];
extern HTTAB        ap_fmode[];
extern UNITS        ap_fdep;
extern HTTAB        ap_mmmode[];
extern UNITS        ap_mmdep;
extern HTTAB        ap_lmmode[];
extern UNITS        ap_lmdep;
extern HTTAB        ap_tab[];
extern HTTAB        ap_tab_f[];
extern HTTAB        ap_tab_m[];
extern HTTAB        ap_tab_op_a[];
extern HTTAB        ap_tab_op_b[];
extern HTTAB        ap_tab_op_c[];
extern HTTAB        ap_tab_cl[];
extern HTTAB        ap_tab_cb[];
extern HTTAB        ap_tab_pat[];
extern HTTAB        dps_fmode[];
extern UNITS        dps_fdep;
extern HTTAB        dps_mmode[];
extern UNITS        dps_lmdep;
extern HTTAB        dps_mmmode[];
extern UNITS        dps_mmdep;
extern HTTAB        dps_tab[];
extern HTTAB        dps_tab_f[];
extern HTTAB        dps_tab_m[];
extern HTTAB        dps_tab_cl[];
extern HTTAB        dps_conn_tab[];    
extern HTTAB        dps_rly_tab[];     
extern HTTAB        dps_ripple_tab[];  
extern HTTAB        alrm_lng_tab[];
extern HTTAB        alrm_chan_tab[];
extern HTTAB        alrm_tab[];
extern HTTAB        utm_st_st_tab[];
extern HTTAB        utm_config_tab[];
extern HTTAB        clk_tin_tab[];
extern HTTAB        utm_hdr[];
extern HTTAB        utm_int_tab[];
extern HTTAB        utm_mode_tab[];
extern HTTAB        utm_watchdog_tab[];
extern HTTAB        utm_interrupt_tab[];
extern HTTAB        utm_interval_tab[];
extern HTTAB        utm_time1_tab[];
extern HTTAB        utm_timer_tab[];
extern HTTAB        utm_tab1[];
extern HTTAB        utm_tab2[];
extern HTTAB        utm_tab3[];
extern HTTAB        utm_tab4[];
extern HTTAB        utm_tab5[];
extern HTTAB        utm_tab6[];
extern HTTAB        utm_tab7[];
extern HTTAB        utm_tab8[];
extern HTTAB        rf01_tab[];
extern HTTAB        rf02_tab[];
extern HTTAB        dp_clk_tab[];
extern HTTAB        dp_ipg_tab[];
extern HTTAB        dp_spg_tab[];
extern HTTAB        dp_chan_tab[];
extern HTTAB        dp_tab_raw_1[];
extern HTTAB        dp_tab_raw_2[];
extern HTTAB        dp_tab_raw_3[];
extern HTTAB        dp_tab_raw_4[];
extern HTTAB        dp_tab_raw_5[];
extern HTTAB        dp_tab_raw_6[];
extern HTTAB        dp_tab_raw_7[];
extern HTTAB        dp_tab_raw_8[];
extern HTTAB        dp_vms20_tab[];
extern HTTAB        dp_vms20_clk_6_tab[];
extern HTTAB        dp_vms20_filter_7_tab[];
extern HTTAB        dp_vms20_imp_10_tab[];
extern HTTAB        dp_vms20_ssb_9_tab[];
extern HTTAB        dp_vms20_conn_8_tab[];
extern HTTAB        dp_vms20_term_15_tab[];
extern HTTAB        dp_vms20_src_tab[];
extern HTTAB        dp_vms20_meas_tab[];
extern HTTAB        dp_time_9_tab[];
extern HTTAB        dp_tl_pm_11_tab[];
extern HTTAB        dp_timeline_tab[];
extern HTTAB        dp_timeline_tab_1[];
extern HTTAB        dp_timeline_tab_2[];
extern HTTAB        dp_vms8_tab[];
extern HTTAB        dp_vms8_src_tab_1[];
extern HTTAB        dp_vms8_src_tab_2[];
extern HTTAB        dp_vms8_meas_tab_1[];
extern HTTAB        dp_vms8_meas_tab_2[];
extern HTTAB        dp_vms8_dsp_tab[];
extern TEXT_TAB     pm_bidir_pvi_tab[];
extern RNGS         pm_bidir_pvi_rng;
extern HTTAB        pvi_tab[];
extern HTTAB        rf3g_tab[];
extern HTTAB        rfp_tab[];
extern HTTAB        rfmp_tab[];
extern HTTAB        rfmp_quad_port_tab[];
extern HTTAB        mclk_tab[];
extern HTTAB        dc100_tab[];
extern HTTAB        external1_tab[];
extern HTTAB        external2_tab[];
extern HTTAB        external3_tab[];
extern HTTAB        external4_tab[];
extern HTTAB        external5_tab[];
extern HTTAB        external6_tab[];
extern HTTAB        external7_tab[];
extern HTTAB        external8_tab[];
extern HTTAB        external9_tab[];
extern HTTAB        external10_tab[];
extern HTTAB        external11_tab[];
extern HTTAB        external12_tab[];
extern HTTAB        external13_tab[];
extern HTTAB        external14_tab[];
extern HTTAB        external15_tab[];
extern HTTAB        external16_tab[];
extern HTTAB        external17_tab[];
extern HTTAB        external18_tab[];
extern HTTAB        external19_tab[];
extern HTTAB        external20_tab[];
extern HTTAB        external21_tab[];
extern HTTAB        external22_tab[];
extern HTTAB        external23_tab[];
extern HTTAB        external24_tab[];
extern HTTAB        external25_tab[];
extern HTTAB        external26_tab[];
extern HTTAB        external27_tab[];
extern HTTAB        external28_tab[];
extern HTTAB        external29_tab[];
extern HTTAB        external30_tab[];
extern HTTAB        external31_tab[];
extern HTTAB        external32_tab[];
extern HTTAB        external33_tab[];
extern HTTAB        external34_tab[];
extern HTTAB        external35_tab[];
extern HTTAB        external36_tab[];
extern HTTAB        external37_tab[];
extern HTTAB        external38_tab[];
extern HTTAB        external39_tab[];
extern HTTAB        external40_tab[];
extern HTTAB        external41_tab[];
extern HTTAB        external42_tab[];
extern HTTAB        external43_tab[];
extern HTTAB        external44_tab[];
extern HTTAB        external45_tab[];
extern HTTAB        external46_tab[];
extern HTTAB        external47_tab[];
extern HTTAB        external48_tab[];
extern HTTAB        external49_tab[];
extern HTTAB        external50_tab[];
extern HTTAB        external51_tab[];
extern HTTAB        external52_tab[];
extern HTTAB        external53_tab[];
extern HTTAB        external54_tab[];
extern HTTAB        external55_tab[];
extern HTTAB        external56_tab[];
extern HTTAB        external57_tab[];
extern HTTAB        external58_tab[];
extern HTTAB        external59_tab[];
extern HTTAB        external60_tab[];
extern HTTAB        external61_tab[];
extern HTTAB        external62_tab[];
extern HTTAB        external63_tab[];
extern HTTAB        external64_tab[];

#ifdef  _LTX_CXX
    }
#endif

#endif
