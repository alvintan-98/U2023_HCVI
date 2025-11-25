/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  pr_dpro_hw.h  -- include prototypes for pr_dpro_hw.c
 *
 * Revision History:
 *
 *  
*/

#ifndef PR_DPRO_HW_H
#define PR_DPRO_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif


typedef struct
    {
    BOOL show_cpm;
    BOOL show_calcs;
    BOOL show_comp_msg;
    LWORD num_pgs;  // number of selected pingroups
    TEXT **selected_pgs;    // array of pointers to pingroup name strings
    } DSP_RCV_STATUS_STATE;


extern DSP_RCV_STATUS_STATE dsp_rcv_sd_setup;  // global struct to track user's sd settings

extern LWORD get_dsp_rcv_pgs(TEXT ***PGlist);
extern ANSI COUNT pr_dsp_rcv(COUNT cur_row, COUNT col);

extern BOOL parse_dpro_switches (TOK_LINE *line, STA_TYP *s);

extern HTTAB dpro_tab[];
extern HTTAB dpro_pat_tab[];
extern HTTAB dpro_comp_tab[];

#ifdef  _LTX_CXX
    }
#endif          
#endif
