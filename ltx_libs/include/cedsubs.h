/*  cedsubs.h -- include file for ltx2/cedsubs.cxx
 *  Copyright 1990, LTX Corporation, Westwood, MA
 */

#ifndef CEDSUBS_H 
#define CEDSUBS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/* Flags for dump_stmt_sym_list() */
#define DUMP_STMT  0x0001
#define DUMP_SYM   0x0002

extern FILE *debug_pf_file_ptr;  /* Sends debug_pf() output to a file */


#if defined (_LTX_CXX)
    class Component;  /* Defined in "editor/component.hxx" */
    extern STMT *new_stmt ();    
    extern STMT *new_stmt (const TEXT *txt, Component *component = NULL);

    extern "C" {
#endif

extern STMT_LIST  *add_stmt_list (STMT_LIST *list, STMT *stmt);
extern SYM_LIST   *add_symbol_list (SYM_LIST *list, SYMBOL *sym);
extern VOID       debug_pf (const TEXT *format, ...);
extern STMT_LIST  *del_stmt_list (STMT_LIST *list, STMT *stmt);
extern SYM_LIST   *del_sym_list (SYM_LIST *list, SYMBOL *sym);
extern VOID       dispose_stmt (STMT *s);
extern VOID       dispose_stmt_ptrs (STMT *s);
extern VOID       dump_stmt_list (STMT_LIST *list);
extern void       dump_stmt_sym_list(const char *msg, STMT_SYM_LIST *list, 
                                     LWORD flags = (DUMP_STMT | DUMP_SYM));
extern void       dump_sym_list(const char *msg, SYM_LIST *list);
extern VOID       free_stmt_list (STMT_LIST *sl);
extern VOID       free_sym_list (SYM_LIST *symlist);
extern VOID       init_sq (STMT **top_s, STMT **bot_s, STMT **cur_s);
extern STMT       *insert_stmt (STMT *scope, STMT *cs, STMT *s);
extern BOOL       is_proc (SYMBOL *sym);
extern VOID       print_time(const char *fmt, ...);
extern LEX_VAL    *s_begins (LEX_VAL typ);
extern VOID       signal_compiler_err_handler (int sig);

#ifdef  _LTX_CXX
    }
#endif          

#endif /* cedsubs_h */
