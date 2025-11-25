/* 
 * Dseg.h  --  Types and constants used to allocate and initialize data 
 *             in the data segment 
 *
 *  Revision History:
 *  
 *  
 *  96-06-05    pk      SPR #8865 - chnage send_dillist() prototype to include
 *                          a STS struct in argument list
 *  27-July-94  alb     Changed prototype of make_gen_dinit to be more consistent
 *                      with varargs usage.
 *  03/10/94    alski   Changed the prototype of send_dilist to use STRM class
 *                      objects rather than function pointers.
 *  11/19/91	judd	Moved struct definitions into 'vti_dseg.h'.
 *  11/15/91    Ruth    TASK FORCE ANSI
 *  11-08-91	judd	ANSI Task Force:  Removed supposedly C++-style defns of
 *				DINIT, DI_LIST, DITEM, and DSIZE.  Initial defns
 *				are in "include/symbol.h".
 *  10-15-91    FLB     Added conditional EXCLUDE_PROTOTYPES so that users of this
 *                          file would have a means of eliminating the problems caused
 *                          by this file's prototypes.
 *  02-05-91    EYM     Modified for ansi c and c++
 *  12-13-90    EYM     Changed to meet C++ 
 */ 
 
#ifndef DSEG_H 
#define DSEG_H 

#include <util/ltx_trans_path.h>
#include <stdio.h>

#include "include/ltx_std.h"
#include "include/vti_dseg.h"
#include "include/vti_dseg_misc.hxx"
#include "include/symbol.h"
#include "include/strm.hxx"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern    BOOL     debug_dseg;
extern    DI_LIST *static_di;
extern    LWORD    static_size;
extern    BOOL     static_change;
extern    DI_LIST *global_di;
extern    LWORD    global_size;
extern    BOOL     global_change;
extern    DI_LIST *new_di;
extern    LWORD    new_size;
 
/*
 *  prototype only in ANSI C and C++
 */
 
typedef   VOID (*DSEG_DATA_RTN) (VOID *, INT size, ...);
 
extern    LCOUNT   dalloc (LWORD size, DINIT *dinit);
extern    VOID     dfree (LWORD address, LWORD size, DINIT *dinit);
extern    DSIZE   *find_dsize (LWORD size);
extern    DITEM   *search_dinit (DITEM_LL *list, DINIT *dinit, DITEM **no_init);
extern    VOID     change_dinit (LWORD address, DINIT *old_dinit, DINIT *new_dinit);
extern    VOID     remove_dinit (DINIT *dinit);
extern    DI_LIST *unlink_di (DI_LIST *list, LCOUNT address, DI_LIST **item);
extern    VOID     add_dinit (LWORD address, DINIT *dinit, BOOL flag_new);
extern    SYMBOL  *init_internal_const (LWORD size, DINIT *dinit);
extern    VOID     dump_dtab (VOID);
extern    VOID     dump_thread (VOID);
extern    DINIT   *make_dinit (SYMBOL *sym, BOOL init, VAL val);
extern    DINIT   *make_gen_dinit (BYTE *ptr, /*INT len,*/ ... );
extern    LWORD    get_dseg_size (VOID);
extern    VOID     write_dilist (FILE *fp, DI_LIST *list);
extern    VOID     send_dilist (STRM &strm, DI_LIST *list, STS &sts);
extern    LWORD    dseg_size (VOID);
extern    LCOUNT   ds_alloc (LCOUNT size);
extern    VOID     compress_statics_pass_1 (VOID);
extern    VOID     compress_statics_pass_2 (VOID);
extern    VOID     compress_statics_internal_module (VOID);

#ifdef  _LTX_CXX
    }
#endif

#endif  /* dseg_h */

