#ifndef EXTM_OVI_WRAPPER_H
#define EXTM_OVI_WRAPPER_H

#include "extm_wrappers.h"

static const char oviwrapper_sccsid[] = "%Z%\t%M% - %I% - %G%\n";

extern unsigned short MaxOviChannels;
extern unsigned short MaxHviChannels;


extern unsigned long * ovi_abort_flag;

extern int set_ovi_v(void);
extern int set_ovi_i(void);
extern int set_ovi_normal(void);
extern int set_ovi_normal_no_chan(void);
extern int set_ovi_extended(void);
extern int set_ovi_extended_no_chan(void);

extern int conn_modulation(void);
extern int disconn_modulation(void);

extern int conn_output_local(void);
extern int conn_output_remote(void);
extern int conn_output_vm(void);
extern int conn_output_remotehiz(void);

extern int disconn_output(void);

extern int conn_ground_sense(void);

extern int measure_ovi_v(void);
extern int measure_ovi_i(void);
extern int measure_ovi_diff(void);
extern int read_ovi_measurement(void);

extern int set_cbits_ovi (void);
extern int set_cbits_ovi_open (void);
extern int set_cbits_ovi_close (void);
extern int set_cbits_ovi_no_chan (void);

extern int reset_ovi (void);
extern int read_ovi(void);

extern int gate_ovi_on(void);
extern int gate_ovi_off(void);

extern void ovi_init_data_buff(void);
extern EXTM_BUFF *ovi_get_data(void);
extern int set_ovi_reg(void);
extern void ovi_activate_head(unsigned short);
extern void ovi_reinitialize_cookie(void);
extern void init_ovi_status(void);
extern int ovi_extm_get_inventory (void);
extern int ovi_extm_send_user_config (void);

extern int read_alarms ( void );
extern int ovi_read_all_alarms ( void );
extern int clear_alarms ( void );
extern int check_calibration (void);

extern int ovi_connect_cal_bus (void);
extern int ovi_disconnect_cal_bus (void);

extern int ovi_read_range (void);
extern int ovi_read_fifo_capture_count (void); // SPR114552_DROTH


#endif

