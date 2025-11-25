/* 
 *  dsp_stmts.h  --  prototypes for dsp_stmts.cxx
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DSP_STMTS_H
#define DSP_STMTS_H
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dsp_clr_stmts (STMT *s);
extern VOID dsp_conn_stmts (STMT *s);
extern VOID dsp_dcon_stmts (STMT    *s);
extern VOID dsp_execute_stmts (STMT    *s);
extern VOID dsp_gate_stmts (STMT    *s);
extern VOID dsp_load_stmts (STMT *s);
extern VOID dsp_meas_stmts (STMT *s);
extern VOID dsp_prescale_stmts (STMT    *s);
extern VOID dsp_read_stmts (STMT *s, FP_LIST *fp_chan);
extern VOID dsp_reset_stmts (STMT *s);
extern VOID dsp_set_stmts (STMT  *s, FP_LIST *fp_chan);
extern VOID dsp_store_stmts (STMT *s, FP_LIST *fp_chan);

#else

extern VOID dsp_clr_stmts ();
extern VOID dsp_conn_stmts ();
extern VOID dsp_dcon_stmts ();
extern VOID dsp_execute_stmts ();
extern VOID dsp_gate_stmts ();
extern VOID dsp_load_stmts ();
extern VOID dsp_meas_stmts ();
extern VOID dsp_prescale_stmts ();
extern VOID dsp_read_stmts ();
extern VOID dsp_reset_stmts ();
extern VOID dsp_set_stmts ();
extern VOID dsp_store_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DSP_STMTS_HXX */
