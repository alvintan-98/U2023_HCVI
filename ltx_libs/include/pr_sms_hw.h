/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  pr_sms_hw.h  -- include prototypes for pr_sms_hw.c
 *
 * Revision History:
 *
 *  
*/

#ifndef PR_SMS_HW_H
#define PR_SMS_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

COUNT        pr_sms (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_pat (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_action (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_comp (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_pm (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_cal (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_state (COUNT cur_row, COUNT col, P_LIST_LL *plst);
COUNT        pr_sms_internal (COUNT cur_row, COUNT col, P_LIST_LL *plst);
HW_SWITCH    sms_upd_switches (P_LIST_LL *plst);
BOOL         parse_sms_switches (TOK_LINE *line, STA_TYP *s);

#else /* not_LTX_PROTOTYPES */ 

#endif  
extern HTTAB sms_tab[];
extern HTTAB sms_pat_tab[];
extern HTTAB sms_comp_tab[];
extern HTTAB sms_dist_tab[];

#ifdef  _LTX_CXX
    }
#endif          
#endif
