#ifndef EXTM_DSP_WRAPPER_H
#define EXTM_DSP_WRAPPER_H

static const char dspwrapper_sccsid[] = "@(#)\textm_dsp_wrapper.h - 1.2 - 04/12/02";

extern unsigned short MaxDigChannels;
extern unsigned short MaxAwgChannels;

extern int debug_dsp(void);

extern int initialize_dig(void);
extern int connect_dig(void);
extern int disconnect_dig (void);
extern int setrange_dig(void);
extern int setclock_dig(void);
extern int setpclock_dig(void);
extern int measure_dig(void);
extern int settimeout_dig (void);
extern int readwave_dig (void);
extern int trigger_dig(void);
extern int readmarker_dig(void);
extern int enablemarker_dig(void);
extern int disablemarker_dig(void);
extern int checkcal_dig (void);

extern int initialize_awg(void);
extern int loaddata_awg(void);
extern int start_awg(void);
extern int stop_awg(void);
extern int setfs_awg(void);
extern int setdcoutput_awg(void);
extern int wait_awg(void);
extern int connect_awg(void);
extern int setclock_awg(void);
extern int setpclock_awg(void);
extern int trigger_awg(void);
extern int disconnect_awg(void);
extern int setmarker_awg(void);
extern int clearmarker_awg(void);
extern int readmarker_awg(void);
extern int loadmarker_awg(void);
extern int enablemarker_awg(void);
extern int disablemarker_awg(void);
extern int sync_connect_awg(void);
extern int sync_disconnect_awg(void);
extern int checkcal_awg (void);

#endif
