/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tl_pulse.h
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */

extern VOID tl_pulse_set_func(VOID);
extern VOID tl_pulse_set_channels(WORD channels);
extern VOID tl_pulse_set_waveform(WORD waveform);
extern VOID tl_pulse_2_str(TEXT *str);
extern FLOAT tl_pulse_get_ch1_upper_peak(VOID);
extern FLOAT tl_pulse_get_ch1_lower_peak(VOID);
extern FLOAT tl_pulse_get_ch2_upper_peak(VOID); 
extern FLOAT tl_pulse_get_ch2_lower_peak(VOID); 
extern FLOAT tl_pulse_get_ch1_upper_flat(VOID); 
extern FLOAT tl_pulse_get_ch1_lower_flat(VOID); 
extern FLOAT tl_pulse_get_ch2_upper_flat(VOID); 
extern FLOAT tl_pulse_get_ch2_lower_flat(VOID); 
extern VOID tl_pulse_str_2_stats(TEXT* buf);
extern VOID tl_pulse_raw_2_stats(TEXT* buf);
extern VOID tl_pulse_switch_head(WORD h);
extern VOID tl_pulse_store_stats(TL_PULSE_STATS *pulse_stats);
extern VOID tl_pulse_store(TL_PULSE *ss);
extern VOID tl_pulse_load(TL_PULSE *ss);
