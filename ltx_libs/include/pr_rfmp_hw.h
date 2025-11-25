/* for pr_rfmp_hw.c
 *
 *  00-08-07    dlr     Created from pr_rfp_hw.h
 *
*/

#ifndef PR_RFMP_HW_H
#define PR_RFMP_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT pr_rfmp_quad_port(COUNT cur_row, COUNT col, STA_TYP *s);
BOOL rfmp_quad_port_parse_switches (TOK_LINE *line, STA_TYP *s);
COUNT        pr_rfmp(COUNT cur_row, COUNT col, STA_TYP *s);
BOOL rfmp_parse_switches (TOK_LINE *line, STA_TYP *s);

#else /* not_LTX_PROTOTYPES */ 

#endif  

extern HTTAB rfmp_tab[];
extern HTTAB rfmp_quad_port_tab[];

#ifdef  _LTX_CXX
    }
#endif          
#endif
