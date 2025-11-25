/* for pr_rf3g_hw.c
 *  97-08-20    rice    cloned from pr_pvi_hw.h
*/

#ifndef PR_RF3G_HW_H
#define PR_RF3G_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT        pr_rf3g(COUNT cur_row, COUNT col, STA_TYP *s);
BOOL         rf3g_parse_switches(TOK_LINE *line, STA_TYP *s);

#else /* not_LTX_PROTOTYPES */ 

#endif  
extern HTTAB rf3g_tab[];
extern TEXT_TAB pm_bidir_rf3g_tab[];
extern  RNGS   pm_bidir_rf3g_rng;

#ifdef  _LTX_CXX
    }
#endif          
#endif
