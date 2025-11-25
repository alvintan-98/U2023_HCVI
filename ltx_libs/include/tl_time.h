/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tl_time.h - functions to maintain a time test list
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */

extern VOID tl_time_set_func(WORD func);
extern VOID tl_time_set_channel(WORD channel);
extern VOID tl_time_set_arming_mode(WORD arming_mode);
extern VOID tl_time_set_arming_seq(WORD arming_seq);
extern VOID tl_time_set_sample_size(LWORD sample_size);
extern VOID tl_time_set_start_stop(WORD start_stop);
extern VOID tl_time_set_stop_v(FLOAT v);
extern VOID tl_time_set_start_v(FLOAT v);
extern VOID tl_time_set_start_count(WORD start_count);
extern VOID tl_time_set_stop_count(WORD stop_count);
extern VOID tl_time_set_gating(WORD gating);
extern VOID tl_time_set_start_ext_arm(WORD channel);
extern VOID tl_time_set_stop_ext_arm(WORD channel);
extern VOID tl_time_set_arm1_edge(WORD edge);
extern VOID tl_time_set_arm1_v(FLOAT v);
extern VOID tl_time_set_arm2_edge(WORD edge);
extern VOID tl_time_set_arm2_v(FLOAT v);
extern VOID tl_time_set_filter(WORD filter);
extern VOID tl_time_set_filter_max(FLOAT t);
extern VOID tl_time_set_filter_min(FLOAT t);
extern VOID tl_time_set_avg_upper(FLOAT t);
extern VOID tl_time_set_avg_lower(FLOAT t);
extern FLOAT tl_time_get_min();
extern FLOAT tl_time_get_max();
extern FLOAT tl_time_get_jitter(); 
extern FLOAT tl_time_get_ave();
extern FLOAT tl_time_get_range();
extern LWORD tl_time_get_sample_size();
extern VOID tl_time_get_all_data(LWORD *ap, LWORD cc);
extern VOID tl_time_str_2_stats(TEXT* buf);/*parse text string from DTS into result struct*/
extern VOID tl_time_raw_2_stats(TEXT* buf);
extern VOID tl_time_2_str(TEXT *str);
extern VOID tl_time_store(TL_TIME *ss);
extern VOID tl_time_load(TL_TIME *ss);
extern VOID tl_time_switch_head(WORD h);
VOID tl_time_store_stats(TL_TIME_STATS *time_stats);
