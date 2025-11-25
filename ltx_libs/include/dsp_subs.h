/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  dsp_subs.h - function prototype for file ../ltx2/dsp_subs.c
 */                                 

/*  Revision History:
 *
 *  95-Jan-19   RTP     added vms_set_formatter_reg_to
 *  93-Jun-24   RTP     removed vms_type (unused) from read_vms_gain_ofst_rng_dly
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *	92-Aug-03  	RTP     Added common vms20/vms8 functions
 *	91-Nov-05	judd	ANSI Task Force
 *	??-???-??	????	Created
 */

#ifndef DSP_SUBS_H 
#define DSP_SUBS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef _LTX_PROTOTYPES
 
extern    E_LIST  *dsp_eval_adr (VOID);
extern    VOID     dsp_form_set_regs (STMT *s, FP_LIST *fp_chan, WORD regs);
extern    WORD     dsp_found_eval_through_for (E_LIST **el_ptr);
extern    FP_LIST *dsp_parse_chan (VOID);
extern    BOOL     vms_set_source (STMT *s, FP_LIST *fp_chan, WORD vms_type);
extern    BOOL     vms_set_measure (STMT *s, FP_LIST *fp_chan, WORD vms_type);
extern    VOID     vms_set_head (STMT *s, FP_LIST *fp_chan, WORD vms_type);
extern    VOID     vms_set_to (STMT *s, FP_LIST *fp_chan, LWORD vms_type);
extern    BOOL     read_vms_gain_ofst_rng_dly (STMT *s, FP_LIST *fp_chan, WORD src_meas_flag);
extern    VOID     vms_conn_fail_lines (STMT *s, FP_LIST *fp_chan, WORD vms_flags);
extern    VOID     vms_load_common(STMT *s, FP_LIST *fp_chan, WORD vms_type, const char *choices);
extern    VOID     vms_read_common(STMT *s, FP_LIST *fp_chan, WORD vms_type, const char *choices);
extern    VOID     vms_set_formatter_reg_to ( STMT *s, FP_LIST *fp_chan, WORD vms_flags );
 
#else
 
extern    E_LIST  *dsp_eval_adr ();
extern    VOID     dsp_form_set_regs ();
extern    WORD     dsp_found_eval_through_for ();
extern    FP_LIST *dsp_parse_chan ();
extern    BOOL     vms_set_source ();
extern    BOOL     vms_set_measure ();
extern    VOID     vms_set_head ();
extern    VOID     vms_set_to ();
extern    BOOL     read_vms_gain_ofst_rng_dly ();
extern    VOID     vms_conn_fail_lines ();
extern    VOID     vms_load_common ();
extern    VOID     vms_read_common ();
extern    VOID     vms_set_formatter_reg_to ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* dsp_subs_h */

