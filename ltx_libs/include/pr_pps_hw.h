/* for pr_pps_hw.c
 *  98-03-16    rtp      cloned from pr_pvi_hw.h
*/

#ifndef PR_PPS_HW_H
#define PR_PPS_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT        pr_pps(COUNT cur_row, COUNT col, P_LIST_LL *plst);
BOOL         pps_sd_add(TOK_LINE *line, STA_TYP *s);
BOOL         pps_sd_del(TOK_LINE *line, STA_TYP *s);
HW_SWITCH    pps_upd_switches(P_LIST_LL *plst);

#else /* not_LTX_PROTOTYPES */ 

#endif

extern HTTAB    pps_tab[];
extern TEXT_TAB pm_bidir_pps_tab[];
extern  RNGS    pm_bidir_pps_rng;

#ifdef  _LTX_CXX
    }
#endif          
#endif
