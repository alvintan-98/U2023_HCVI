/* for pr_rfp_hw.c
 *  99-01-04    rjn    cloned from pr_rf3g_hw.h
*/

#ifndef PR_RFP_HW_H
#define PR_RFP_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT        pr_rfp(COUNT cur_row, COUNT col, STA_TYP *s);
ANSI BOOL rfp_parse_switches (TOK_LINE *line, STA_TYP *s);

#else /* not_LTX_PROTOTYPES */ 

#endif  
extern HTTAB rfp_tab[];
/*extern TEXT_TAB pm_bidir_rf3g_tab[];
extern  RNGS   pm_bidir_rf3g_rng;
*/
#ifdef  _LTX_CXX
    }
#endif          
#endif
