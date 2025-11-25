/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tl_strobe.h - functions to maintain a strobe test list
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */


extern VOID tl_strobe_set_func(VOID);
extern VOID tl_strobe_set_channel(WORD channel);
extern VOID tl_strobe_set_arm(WORD arm);
extern VOID tl_strobe_set_arm_edge(WORD arm_edge);
extern VOID tl_strobe_set_min_delay(LWORD min_delay);
extern VOID tl_strobe_set_max_delay(LWORD max_delay);
extern VOID tl_strobe_set_delay_incr(LWORD delay_incr);
extern VOID tl_strobe_set_arm_v(FLOAT arm_v);
extern FLOAT tl_strobe_get_average_v(VOID);
extern FLOAT tl_strobe_get_std_deviation(VOID);
extern FLOAT tl_strobe_get_maximum(VOID);
extern FLOAT tl_strobe_get_minimum(VOID);
extern VOID tl_strobe_2_str(TEXT *str);
extern VOID tl_strobe_str_2_stats(TEXT* buf);
extern VOID tl_strobe_raw_2_stats(TEXT* buf);
extern VOID tl_strobe_get_all_data(LWORD *ap, LWORD cc);
extern VOID tl_strobe_store(TL_STROBE *ss);
extern VOID tl_strobe_load(TL_STROBE *ss);
extern VOID tl_strobe_switch_head(WORD h);
extern VOID tl_strobe_store_stats(TL_STROBE_STATS *strobe_stats);





