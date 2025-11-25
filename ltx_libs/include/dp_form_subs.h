/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  dp_form_subs.h - function prototype for file ../ltx2/dp_form_subs.c
 */
 
/*  Revision History:
 *
 *	94-Apr-14   Ken     Added  dp_read_failing_chans
 *	91-Nov-05	judd	ANSI Task Force
 *	??-???-??	????	Created
 */

#ifndef DP_FORM_SUBS_H
#define DP_FORM_SUBS_H

/*
 *  prototype only in ANSI C and C++
 */
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

#ifdef _LTX_CXX 
    extern "C" { 
#endif

#ifdef  _LTX_PROTOTYPES
 
extern    VOID  dp_form_conn_chan (STMT *s);
extern    VOID  dp_form_dcon_chan (STMT *s);
extern    VOID  dp_form_load_spg (STMT *s);
extern    VOID  dp_form_move_device (STMT *s, WORD device_id);
extern    VOID  dp_form_move_memory (STMT *s, FP_LIST *fp_rd_chan, WORD rd_mem_type);
extern    VOID  dp_form_read_chan (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_read_device (STMT *s, WORD device_id);
extern    VOID  dp_form_read_fail_flags (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_read_memory (STMT *s, FP_LIST *fp_chan, WORD mem_type);
extern    VOID  dp_form_read_pat_log (STMT *s, FP_LIST *fp_chan, WORD fail_cpa_wca);
extern    VOID  dp_form_read_spg (STMT *s);
extern    VOID  dp_form_set_chan (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_set_clk (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_set_data_reg (STMT *s, FP_LIST *fp_chan, WORD reg);
extern    VOID  dp_form_set_device (STMT *s, WORD device_id);
extern    VOID  dp_form_set_marker (STMT *s, FP_LIST *fp_chan, E_LIST *el_period);
extern    VOID  dp_form_set_memory (STMT *s, FP_LIST *fp_chan, WORD mem_type);
extern    VOID  dp_form_set_modes (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_set_rails (STMT *s, FP_LIST *fp_chan, WORD option);
extern    VOID  dp_form_set_spg (STMT *s);
extern    VOID  dp_form_static_format (STMT *s, FP_LIST *fp_chan, WORD format);
extern    VOID  dp_read_head_count (STMT *s);
extern    VOID  dp_read_failing_chans (STMT *s, FP_LIST *ipg_chan);

extern    VOID  dp_form_read_calfactor(STMT *s, FP_LIST *fp_chan) ;
extern    VOID  dp_form_read_marker (STMT *s, FP_LIST *fp_chan);
extern    VOID  dp_form_set_calfactor(STMT *s, FP_LIST *fp_chan);
extern    VOID dp_form_static_def (STMT *s, FP_LIST *fp_chan) ;
extern    VOID dp_form_set_dut (STMT *s, FP_LIST *fp_chan) ;
extern    VOID dp_form_set_driver (STMT *s, FP_LIST *fp_chan) ;
extern    VOID dp_form_set_config (STMT *s, FP_LIST *fp_chan) ;

#else
 
extern    VOID  dp_form_conn_chan ();
extern    VOID  dp_form_dcon_chan ();
extern    VOID  dp_form_load_spg ();
extern    VOID  dp_form_move_device ();
extern    VOID  dp_form_move_memory ();
extern    VOID  dp_form_read_chan ();
extern    VOID  dp_form_read_device ();
extern    VOID  dp_form_read_fail_flags ();
extern    VOID  dp_form_read_memory ();
extern    VOID  dp_form_read_pat_log ();
extern    VOID  dp_form_read_spg ();
extern    VOID  dp_form_set_chan ();
extern    VOID  dp_form_set_clk ();
extern    VOID  dp_form_set_data_reg ();
extern    VOID  dp_form_set_device ();
extern    VOID  dp_form_set_marker ();
extern    VOID  dp_form_set_memory ();
extern    VOID  dp_form_set_modes ();
extern    VOID  dp_form_set_rails ();
extern    VOID  dp_form_set_spg ();
extern    VOID  dp_form_static_format ();
extern    VOID  dp_read_head_count ();
extern    VOID  dp_read_failing_chans ();

extern    VOID  dp_form_read_calfactor() ;
extern    VOID  dp_form_read_marker ();
extern    VOID  dp_form_set_calfactor();
extern    VOID dp_form_static_def () ;
extern    VOID dp_form_set_dut () ;
extern    VOID dp_form_set_driver () ;
extern    VOID dp_form_set_config () ;

#endif /* _LTX_PROTOTYPES */ 
 
#ifdef _LTX_CXX 
    } 
#endif

#endif /* DP_FORM_SUBS_H */
