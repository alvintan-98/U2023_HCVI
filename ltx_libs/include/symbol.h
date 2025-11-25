/*  symbol.h
 *
 *  Globals and function prototypes for file ../ltx2/symbol.cxx
 *
 *  Cadence header file:    defines symbol table data types and constants
 *
 *  Copyright (c) 1982, 1987 by LTX Corporation
 *
 *  02-06-10  phu   redefined internal_syms to use SYMBOL_LL linked list.
 *  02-03-14  phu   Changed set_proc_symtab ( void * ) to
 *                  set_proc_symtab ( PROC_INFO * )
 *  99-10-21  wbm   Added statement variable to declare_sym routine
 *  97-08-22  jtao  Took definition part to symbol_defs.h for MTP/BRC
 *
 */

#ifndef SYMBOL_H 
#define SYMBOL_H

#include <util/ltx_trans_path.h>
#include "include/symbol_defs.h"
#include "include/editor.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

typedef struct PROC_INFO_T PROC_INFO;  /* defined in ltx2.h */
    
extern HASHTAB   *global_hash;     /* current global symbol table */
extern HASHTAB   *local_hash;      /* current procedure symbol table */
extern SYMBOL_LL *internal_syms;   /* list of internal symbols */
    
extern LWORD     bltin_dseg_size;  /* size of dseg allocated by bltin symbols */
extern VAL       curval;           /* Moved here from include/lex.h  */


extern VOID    add_sym_list (SYMBOL *sym);
extern VOID    check_symbol_def (SYMBOL *sym);
extern SYMBOL  *copy_to_global (SYMBOL *sym);
extern SYMBOL  *declare_sym (TEXT *name, STMT *s);
extern VOID    dump_hashtab(TEXT *routine, HASHTAB ht, LWORD hsize);
extern char**  get_awt_arrays (EDBUFF *ebuff, LWORD active_sites, int& count, int* sizes, int* flags);
extern VOID    dump_vars(EDBUFF *ebuff);
extern VOID    dump_hash_tables();
extern VOID    dump_internal_syms();
extern SYMBOL  *find_global_symbol (const char *name);
extern SYMBOL  *find_symbol (const char *name);
extern VOID    free_internal_sym (SYMBOL *sym);
extern STMT    *get_active_decl(SYMBOL *sym);
extern SYMBOL  **get_bltin_hash();
extern SYMBOL  *get_internal_local();
extern SYMBOL  *get_internal_sym();
extern TEXT    *get_left_name(TEXT *name, TEXT *buf);
extern SYMBOL  *get_left_sym(SYMBOL *sym);
extern TEXT    *get_right_name(TEXT *name, TEXT *buf);
extern VOID    get_struct_syms(TEXT *name, SYMBOL **left_sym, SYMBOL **field_sym);
extern VOID    hide_sym(SYMBOL *sym);
extern VOID    init_sym();
extern BOOL    is_conformant_struct(SYMBOL *sym);
extern SYMBOL  *lookup(const char *name);
extern SYMBOL  *lookup_bif(const char *bif_name);
extern SYMBOL  *make_global (TEXT *name);
extern HASHTAB *new_symtab();
extern SYMBOL  *ordered_search_tab (HASHTAB *tab, TEXT *name);
extern VOID    realloc_bltin_data();
extern SYMBOL  *search_tab (HASHTAB *ht, const char *name);
extern VOID    set_proc_symtab (PROC_INFO *pinfo);

#ifdef  _LTX_CXX
 	       }
#endif

#endif /* SYMBOL_H */
