/*  gdmp_lib.h - function prototypes for file ../ltx2/gdmp_lib.c
 *
 *  This source file is the property of LTX Corporation
 *  Copyright 1990, LTX Corporation, Westwood, MA
 */

#ifndef GDMP_LIB_H 
#define GDMP_LIB_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/dseg.h" 
#include "include/tc_tmethod.h"
#include "include/tp.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
                                    
extern VOID   dump_dilist (DI_LIST *list);
extern VOID   dump_dinit (DINIT *dinit);
extern VOID   dump_doffset (DOFFSET *doff);
extern LWORD  *dump_drec (DREC *drec, COUNT indent);
extern LWORD  *dump_m_drec (LWORD *md, COUNT indent);
extern LWORD  *dump_r_drec (R_DREC *rd, COUNT indent);
extern LCOUNT gdmp_code (WORD *addr, LCOUNT size, LCOUNT pc, BOOL print_pc);
extern VOID   gdmp_clstab (CLSTAB_ENTRY *clstab, LWORD max_mod_id); 
extern VOID   gdmp_di_recs (DINIT *dinit);
extern VOID   gdmp_dlog (WORD *addr, LCOUNT size);
extern WORD   gdmp_get_one_word (WORD *ptr);
extern LWORD  gdmp_get_two_words (WORD *ptr);
extern DOUBLE gdmp_get_four_words (WORD *ptr);
extern VOID   gdmp_header (PGM_BLOCK *pb);
extern VOID   gdmp_pcd_hdr (PROC_BLOCK *pb);
extern VOID   gdmp_proc (PROC_BLOCK *pb, BOOL print_pc);
extern VOID   gdmp_rrt (WORD *addr, LCOUNT size);
extern LCOUNT gdmp_single (LWORD *addr);
extern TEXT   *mv_text (LCOUNT type);

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* GDMP_LIB_H */
