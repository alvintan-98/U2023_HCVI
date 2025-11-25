/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  proc.h - function prototypes for file ../ltx2/proc.cxx
 */

/*
 *  Revision History:   most recent first
 *
 *  07-Nov-91   Wendy	ANSI task force
 *   ??          ??	    Created 
 */
                   
#ifndef PROC_H 
#define PROC_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h" 
#include "include/ftab.h" 

typedef struct subr_list SUBR_LIST;
struct subr_list { 
    SUBR_LIST   *next; 
    LWORD       subr; 
    };        

 
extern VOID        parse_routine_def (	LEX_VAL stmt_type, STMT *s, LWORD q_flag);
extern COUNT       use_proc_def (PROC_INFO *pinfo, STMT *s);
extern COUNT       proc_error (PROC_INFO *pinfo, STMT *s);
extern COUNT       check_proc_parms (STMT *pproc);
extern VOID        parse_proc (SYMBOL *sym, STMT *s, LWORD q_flag);
extern E_TERM     *parse_func (SYMBOL *sym, COUNT pos);
extern VOID        parse_return (STMT *s);
extern COUNT       use_return (PROC_INFO *pinfo, STMT *s);
extern FUNC_DESCR *sptab (FUNC_DESCR *tab, COUNT hi, TEXT *s, COUNT size);
extern LWORD       next_proc_num (VOID);
extern VOID        free_subr_num (LWORD num);
extern VOID        build_class_vars(STMT *s);
extern VOID        build_tmethod_args(STMT *s);
extern INT         analyze_routine_flow(PROC_INFO *pinfo,  BOOL& printed_warning_header);

#endif /* proc_h */

