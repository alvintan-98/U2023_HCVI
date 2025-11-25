/*******************************************************************************
 *  LEX.H
 *
 *  Cadence header file:    defines lexical data types and constants
 *
 *  Copyright (c) 1982 - 1991 by LTX Corporation
 *******************************************************************************
 */

/*
 * 97-08-22  jtao  Took the definition part to lex_defs.h
 */

#ifndef LEX_H 
#define LEX_H

#include <util/ltx_trans_path.h>
#include "include/lex_defs.h"
#include "mtplib/ev_type.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX

#include <string.h>

extern COUNT lno;

extern "C" {
#endif

#define MAX_STR_LEN       255
typedef struct
{
    LEX_VAL extm_oldpos;
    LEX_VAL extm_back_b_tok_tok;
    TEXT extm_back_id[MAX_STR_LEN+1];
} EXTM_TOK_BACK;

/* Function prototypes for file ../ltx2/lex.cxx */

extern    VOID      back_char (VOID);
extern    VOID      back_tok (LEX_VAL t);
extern    TEXT     *cur_line_txt(VOID);
extern    TEXT     *get_line (VOID);
extern    VOID      set_line (const char *ln);
extern    TEXT      get_char_nsp (VOID);
extern    TEXT      get_char (VOID);
extern    COUNT     get_ch_pos (VOID);
extern    LEX_VAL   get_id (TEXT c);
extern    LEX_VAL   get_num (TEXT c);
extern    UNIT_VAL  get_unit (VOID);
extern    LEX_VAL   get_string (VOID);
extern    LEX_VAL   get_tok (VOID);
extern    LEX_VAL   key_tok (TEXT *str);
extern    BOOL      next_char_is_letter();
extern    BOOL      next_token_is_single_dot();
extern    BOOL      next_token_is_identifier(const char *str);
extern    BOOL      next_tokens_are_identifiers(TEXT *str);
extern    LEX_VAL   special_id_tok (TEXT *str);
extern    VOID      pop_val (VOID);
extern    VOID      push_val (VOID);
extern    LEX_VAL   scntab (DEF_TAB *tab, int hi, TEXT *s, int size);
extern    VOID      d_print_tok (LEX_VAL tok);
extern    const char     *lex_txt (LEX_VAL tok);
extern    const char     *cur_lex_txt (LEX_VAL tok);
extern    COUNT     skip_char_nsp(TEXT* tline, WORD n);
extern    VOID      del_char_nsp(TEXT *tline, COUNT pos, WORD n);
extern    VOID      use_lex_lines ();
extern    ev_type   string_to_object_type(TEXT *str);

/* added for Open Platform */

extern    BOOL      found_mul_id ( const char *clause_string, LEX_VAL num, TEXT *found_ids, LEX_VAL &pos );
extern    BOOL      get_tok_extm ( TEXT *id );
extern    VOID      back_tok_extm (EXTM_TOK_BACK&);
extern    VOID      set_tok_extm (EXTM_TOK_BACK&);
extern    INT       get_tok_pos_extm();

#ifdef  _LTX_CXX
	   }
#endif

#endif /* lex_h */
