#ifndef EXTM_FCS_WRAPPER_H
#define EXTM_FCS_WRAPPER_H

static const char fcswrapper_sccsid[] = "%Z%\t%M% - %I% - %G%";

extern int fcs_init                 ( void );
extern int fcs_gate                 ( void );
extern int fcs_connect              ( void );
extern int fcs_disconnect           ( void );
extern int fcs_connectms            ( void );
extern int fcs_disconnectms         ( void );
extern int fcs_setmeasure           ( void );
extern int fcs_setcurrent           ( void );

extern int fcs_measure              ( void );
extern int fcs_measure_average      ( void );
extern int fcs_measure_setup        ( void );
extern int fcs_read_measure         ( void );
extern int fcs_read_measure_average ( void );
extern int fcs_measure_fifo         ( void );

extern int fcs_readalarms           ( void );
extern int fcs_clearalarm           ( void );
extern int fcs_shutdown_enable      ( void );

extern int fcs_wait_pulse           ( void );

extern int fcs_check_calibration    ( void );
extern int fcs_set_pulse            ( void );
#endif

