/* for pr_pvi_hw.c
 *  11/15/91    Ruth    TASK FORCE ANSI
 *  08/05/91    pk      cloned from pr_thm_hw.h
*/

#ifndef PR_PVI_HW_H
#define PR_PVI_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT        pr_pvi(COUNT cur_row, COUNT col, P_LIST_LL *plst);
BOOL         pvi_sd_add(TOK_LINE *line, STA_TYP *s);
BOOL         pvi_sd_del(TOK_LINE *line, STA_TYP *s);
HW_SWITCH    pvi_upd_switches(P_LIST_LL *plst);

#else /* not_LTX_PROTOTYPES */ 

#endif  
extern HTTAB pvi_tab[];
extern TEXT_TAB pm_bidir_pvi_tab[];
extern  RNGS   pm_bidir_pvi_rng;

#ifdef  _LTX_CXX
    }
#endif          
#endif
