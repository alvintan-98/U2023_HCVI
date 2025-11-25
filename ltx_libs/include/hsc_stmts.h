/* 
 *  hsc_stmts.h  --  prototypes for hsc_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  94-Mar-08   rtp     ssdp record
 *  Jan-06-93   Dan     Modified dp_hsc_set_stmts() to accept the ssd_stmt which
 *                      will indicate whether the hsc or the ssd was specified.
 *  19-Mar-92   Dan     Removed dp_hsc_enabled_stmts(), dp_hsc_disable_stmts(),
 *                      and dp_hsc_abort_stmts().  The little coding that was
 *                      needed was merged into dp_stmts.c
 *  05-Feb-92   Dan     Ansified
 */ 
 
#ifndef HSC_STMTS_H 
#define HSC_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dp_hsc_set_stmts (STMT *s, FP_LIST *fp_chan, WORD ssd_stmt);
extern VOID dp_hsc_read_stmts (STMT *s, FP_LIST *fp_chan, BOOL read_ssd); 
extern VOID dp_ssd_load_stmts (STMT *s, FP_LIST *fp_chan); 

#else

extern VOID dp_hsc_set_stmts ();
extern VOID dp_hsc_read_stmts (); 
extern VOID dp_ssd_load_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* HSC_STMTS_H */
