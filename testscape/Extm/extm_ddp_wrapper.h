#ifndef EXTM_DDP_WRAPPER_H
#define EXTM_DDP_WRAPPER_H

static const char ddpwrapper_sccsid[] = "%Z%\t%M% - %I% - %G%";

extern int ddp_init               ( void );
extern int ddp_initsw             ( void );
extern int ddp_conn_clk           ( void );
extern int ddp_conn_output        ( void );
extern int ddp_disconn_relays     ( void );
extern int ddp_disconn_output     ( void );
extern int ddp_set_freq           ( void );
extern int ddp_set_divider        ( void );
extern int ddp_set_edges          ( void );
extern int ddp_set_format         ( void );
extern int ddp_set_levels         ( void );
extern int ddp_set_driver         ( void );
extern int ddp_set_driver_static  ( void );
extern int ddp_set_driver_value   ( void );
extern int ddp_set_ka_vector      ( void );
extern int ddp_set_ka_tset        ( void );
extern int ddp_set_pattern        ( void );
extern int ddp_set_fail_mode      ( void );
extern int ddp_enable_ka          ( void );
extern int ddp_disable_ka         ( void );
extern int ddp_start_ka           ( void );
extern int ddp_start_pattern      ( void );
extern int ddp_abort_ka           ( void );
extern int ddp_abort_pattern      ( void ); 
extern int ddp_load_pattern       ( void );
extern int ddp_unload_pattern     ( void ); 
extern int ddp_read_pat_status    ( void );
extern int ddp_read_pat_burst     ( void );
extern int ddp_read_pat_rcode     ( void );

extern int ddp_sram_define        ( void );
extern int ddp_sram_clear         ( void );
extern int ddp_sram_load          ( void );
extern int ddp_sram_read          ( void );
extern int ddp_sram_enable        ( void );

extern int ddp_chanmap            ( void );
extern int ddp_comp_hi            ( void );
extern int ddp_comp_lo            ( void );
extern int ddp_sync               ( void );
extern int ddp_relay              ( void );

extern int ddp_pmu_setmeasi       ( void );
extern int ddp_pmu_setmeasv       ( void );
extern int ddp_pmu_measure        ( void );

extern int ddp_rram_define        ( void );
extern int ddp_rram_clear         ( void );
extern int ddp_rram_load          ( void );
extern int ddp_rram_read          ( void );
extern int ddp_rram_enable        ( void );
extern int ddp_rram_readstatus    ( void );
extern int ddp_rram_wait          ( void );

extern int ddp_hram_setup         ( void );
extern int ddp_hram_vectortrigger ( void );
extern int ddp_hram_cycletrigger  ( void );
extern int ddp_hram_vectorfail    ( void );
extern int ddp_hram_count         ( void );
extern int ddp_hram_clrfails      ( void );
extern int ddp_hram_clrfailflag   ( void );
extern int ddp_hram_disable       ( void );
extern int ddp_hram_enable        ( void );
extern int ddp_hram_gfail         ( void );
extern int ddp_hram_readfail      ( void );
extern int ddp_hram_cpuflag       ( void );
extern int ddp_hram_seqclr        ( void );
extern int ddp_hram_seqread       ( void );
extern int ddp_hram_matchpattern  ( void );

extern int ddp_aram_define        ( void );
extern int ddp_aram_clear         ( void );
extern int ddp_aram_strobe        ( void );
extern int ddp_aram_enable        ( void );
extern int ddp_aram_status        ( void );
extern int ddp_aram_wait          ( void );
extern int ddp_aram_count         ( void );
extern int ddp_aram_read          ( void );
extern int ddp_aram_load          ( void );

extern int dtmu_connect           ( void );
extern int dtmu_measrise          ( void );
extern int dtmu_measfall          ( void );
extern int dtmu_setfreq           ( void );
extern int dtmu_setpulse          ( void );
extern int dtmu_setdelay          ( void );
extern int dtmu_start             ( void );
extern int dtmu_readmeasure       ( void );
extern int dtmu_readmeasurechan   ( void );

extern int ddp_syncbusdivider     ( void );
extern int ddp_jir                ( void );
extern int ddp_verify             ( void );

extern int ddp_clock_connect      ( void );
extern int ddp_trigger_connect    ( void );
extern int ddp_syncbus_connect    ( void );
extern int ddp_syncbus_disconnect ( void );

extern int ddp_a0_condition       ( void );
extern int ddp_a1_condition       ( void );
extern int ddp_a0_condition_clear ( void );
extern int ddp_a1_condition_clear ( void );

extern int ddp_cycle_count        ( void );
extern int ddp_mod_opcode         ( void );
extern int ddp_mod_tset           ( void );
extern int ddp_mod_chandata       ( void );
extern int ddp_qualify            ( void );
extern int ddp_disqualify         ( void );
extern int ddp_set_break          ( void );
extern int ddp_clear_break        ( void );
extern int ddp_break_enable       ( void );
extern int ddp_break_disable      ( void );
extern int ddp_execute_step       ( void );
extern int ddp_execute_continue   ( void );

extern int ddp_hram_readback      ( void );

extern int ddp_run_debuger        ( void );

extern int ddp_dut_enable         ( void );
extern int ddp_dut_disable        ( void );

extern int ddp_hram_read_pin_data ( void );

extern int ddp_pstart_disable     ( void );

extern int ddp_pattern_stop       ( void );

extern int ddp_read_pin_fail_count ( void );

extern int ddp_disconn_dtmu       ( void );
extern int ddp_check_cal          ( void );
extern int ddp_hvdp_mode          ( void );

extern int dtmu_connect_old       ( void );

extern int ddp_select_site        ( void );

extern int ddp_set_hvdp           ( void );

extern int ddp_select_cage        ( void );          /* DDP_OP_SELECT_CAGE */
extern int ddp_deselect_cage      ( void );          /* DDP_OP_DESELECT_CAGE */
extern int ddp_ppmu_fm 		(void);		
extern int ddp_ppmu_fnmv 	(void);
extern int ddp_ppmu_gonogo_dis 	(void);
extern int ddp_ppmu_gonogo_meas (void);
extern int ddp_ppmu_force 	(void);
#endif

