/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  statement.h - function prototypes for file ../ltx2/statement.cxx
 */                                  

/*  Revision History:
 *  06-Nov-91   Wendy	ANSI task force 
#include <util/ltx_trans_path.h>
 * 	91-Nov-04	judd	Added #includes to <setjmp.h> and "include/symbol.h".
 */

#ifndef STATEMENT_H 
#define STATEMENT_H 

#include "include/ltx2.h"
#include "include/symbol.h"
#include "include/cmanag.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {

/*-h-   inline BOOL exec_scope (stype) 
 * 
 *      LEX_VAL     stype       - statement type 
 * 
 *      Exec_scope returns YES if stype is a valid scope for 
 *      executable statements 
 */ 
inline BOOL exec_scope (LEX_VAL stype)
    { 
    switch (stype) 
        { 
        case K_BODY:  case K_FOR:    case K_TEST:  case K_WHILE: 
        case K_IF:    case K_ELSEIF: case K_ELSE: 
            return (YES); 
         default: 
            return (NO); 
        } 
    }


#endif

#include <setjmp.h>
#include "include/symbol.h"

extern     jmp_buf   parse_jmp;
extern     TEXT      error_text[];
extern     COUNT     error_pos;
extern     SYM_LIST *syms_used;
extern     BOOL      inside_queue_safe_scope;

    

extern LCOUNT current_tp_lineno;
extern TEXT   current_tp_line[];


extern   VOID   p_error 
	(
	LCOUNT err,
	 ...
	);
extern   VOID   p_error_pos 
	(
	LCOUNT err, 
	COUNT pos, 
	...
	);
extern   VOID   p_error_str 
	(
	LCOUNT err, 
	const char *str
	);
extern   VOID   p_error_2str 
	(
	LCOUNT err, 
	const char *str1, 
	const char *str2
	);
extern   VOID   p_error_extm_str 
	(
	TEXT *str
	);
extern   VOID   set_error_pos (COUNT pos);
extern   VOID   parse_line 
	(
	STMT *scope, 
	LEX_VAL *stype, 
	STMT *s, 
	BOOL *error
	);
extern   VOID   exec_proc 
	(
	STMT *s, 
	COUNT proc_num
	);
extern   COUNT  level_check 
	(
	LEX_VAL clev, 
	STMT *s, 
	TEXT *error_text
	);
extern   BOOL   block_storage_class (LEX_VAL stype);
extern   BOOL   storage_class (LEX_VAL stype);
extern   BOOL   executable_stmt (LEX_VAL stype);
extern   BOOL   parameter_decl (LEX_VAL stype);
extern   BOOL   in_q_safe_scope (STMT *scope);

#ifdef  _LTX_CXX
    }
#endif

#endif /* statement_h */
