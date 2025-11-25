#ifndef EXTM_OVI_WRAPPER_H
#define EXTM_OVI_WRAPPER_H

static const char ppviwrapper_sccsid[] = "%Z%\t%M% - %I% - %G%";

extern int ppvi_init                 ( void );
extern int ppvi_gate                 ( void );
extern int ppvi_connect              ( void );
extern int ppvi_disconnect           ( void );
extern int ppvi_connectms            ( void );
extern int ppvi_disconnectms         ( void );
extern int ppvi_modconnect_incomplete( void );
extern int ppvi_modconnect           ( void );
extern int ppvi_conn_ground_sense    ( void );
extern int ppvi_connect_cal_bus      ( void );
extern int ppvi_disconnect_cal_bus   ( void );
extern int ppvi_setclamps            ( void );
extern int ppvi_setmeasure           ( void );
extern int ppvi_setvoltage           ( void );
extern int ppvi_setcurrent           ( void );

extern int ppvi_measure              ( void );
extern int ppvi_measure_average      ( void );
extern int ppvi_measure_setup        ( void );
extern int ppvi_read_measure         ( void );
extern int ppvi_read_measure_average ( void );
extern int ppvi_measure_fifo         ( void );

extern int ppvi_readalarms           ( void );
extern int ppvi_clearalarm           ( void );
extern int ppvi_ammeter              ( void );

extern int ppvi_wait_pulse           ( void );

extern int ppvi_set_bandwidth        ( void );
extern int ppvi_set_iclamps          ( void );
extern int ppvi_set_vclamps          ( void );

extern int ppvi_set_rails            ( void );
extern int ppvi_check_calibration    ( void );

extern int ppvi_set_pulse            ( void );

extern int ppvi_read_fifo_capture_count (void); // SPR114552_DROTH
#endif

