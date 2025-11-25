#ifndef EXTM_CX_WRAPPER_H
#define EXTM_CX_WRAPPER_H


static const char cxwrapper_sccsid[] = "%Z%\t%M% - %I% - %G%";

extern int cx_start_diag      ( void );

extern int cx_trace_reg_on    ( void );
extern int cx_trace_reg_off   ( void );
extern int cx_set_reg         ( void );
extern int cx_read_reg        ( void );

extern int cx_meter_init      ( void );
extern int cx_meter_level     ( void );
extern int cx_meter_current   ( void );
extern int cx_meter_voltage   ( void );

extern int cx_init            ( void );

extern int cx_sync_read       ( void );
extern int cx_sync_reset      ( void );

extern int cx_fault_read      ( void );
extern int cx_fault_disable   ( void );
extern int cx_fault_enable    ( void );

extern int gpib_init          ( void );
extern int gpib_listen        ( void );
extern int gpib_clear         ( void );
extern int gpib_timeout       ( void );
extern int gpib_remote        ( void );
extern int gpib_untalk        ( void );
extern int gpib_trigger       ( void );
extern int gpib_poll          ( void );
extern int gpib_talk          ( void );
extern int gpib_device        ( void );

extern int cx_set_shadow      ( void );

extern int seq_define         ( void );
extern int seq_end            ( void );
extern int seq_time           ( void );
extern int seq_start          ( void );
extern int seq_wait           ( void );
extern int seq_stop           ( void );
extern int seq_start_timer    ( void );
extern int seq_timer_wait     ( void );

extern int seq_trigger_read   ( void );

extern int stabletimeindex    ( void );

extern int lib_load           ( void );
extern int lib_param_add      ( void );
extern int lib_param_get      ( void );
extern int lib_start          ( void );
extern int lib_unload         ( void );
extern int lib_param_clear    ( void );

extern int cx_set_shadow_flag ( void );
extern int cx_clear_shadow_flag ( void );

extern int cx_connect_abus_cal_relays ( void );
extern int cx_disconnect_abus_cal_relays ( void );
extern int cx_connect_abus_dut_relays ( void );
extern int cx_disconnect_abus_dut_relays ( void );
extern int cx_connect_abus_sys_relays ( void );
extern int cx_disconnect_abus_sys_relays ( void );
extern int cx_disconnect_abus ( void );
extern int cx_enable_local_dlog  ( void );
extern int cx_disable_local_dlog  ( void );

extern int cx_connect_cal_dvm (void);
extern int cx_disconnect_cal_dvm (void);

extern int cx_read_dutsite (void);
extern int cx_set_dutsite (void);
extern int cx_read_eeprom (void);

extern int seq_connect_system_sync (void);
extern int seq_connect_system_cage (void);
extern int seq_initialize_system (void);
extern int seq_connect_system_drive (void);
extern int seq_disconnect_system_drive (void);
extern int seq_connect_system_line (void);
extern int seq_connect_cpu_trigger (void);
extern int seq_trigger_system_line (void);
extern int seq_disconnect_system_sync (void);
extern int seq_disconnect_cpu_trigger (void);

extern int seq_output_trigger_set    ( void );
extern int seq_output_trigger_clear  ( void );
extern int seq_input_trigger_clear   ( void );
extern int seq_input_trigger_wait    ( void );

extern int seq_connect_output_trigger    ( void );
extern int seq_connect_input_trigger     ( void );
extern int seq_disconnect_output_trigger ( void );
extern int seq_disconnect_input_trigger  ( void );

extern int cx_set_pattern_path ( void );
#endif
