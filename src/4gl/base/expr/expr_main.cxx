//     Copyright (c) 1990-92, Compiler Resources, Inc.
// 
//     FILENAME:             expr_main.cxx
// 
//     FILE DESCRIPTION:     main routine which calls the lexer and
//     parser for the expression processor
// 
//     CALLING INTERFACE:  
//       boolean expr_parse()
// 
//     MODIFICATION HISTORY:
//   
//     2/27/93    mdc      modified the input model from file to a string.
//     3/10/04    rrvt    Create a keyword translation object so that during Yacc parsing
//                        should an error occur a meaningful "expected" input reserved 
//                        word name or a meaningful "expected" token description shall be
//                        output.  The translation object is a hash table created by gen
//                        (see gen.cxx in 4gl/object_load for details).  The creation of
//                        the kywd object just links the object to the hash table.  The
//                        hash table is created when enVision is built.

#include "yy_buf.h"
#include <yy_errst.h>
#include <yy_expr_lexer.hxx>
#include <expr_yy_err.tbl>
#include <exprKeywords.hxx>
int chars_parsed;		/* characters in the buffer that are
				used */
yy_err_dflt_ptr yy_err_default_obj = NULL;
yy_inp_string_ptr expr_file_obj_ptr = NULL;
yy_symtab_dflt_ptr expr_symtab_obj_ptr = NULL;
yy_lex_dflt_ptr expr_lex_obj_ptr = NULL;
yy_psr_dflt_ptr expr_psr_obj_ptr = NULL;
                              // These are various variables used
                              // during the parsing of expressions.
                              // They need to be global so that they
                              // can be accessed by various routines
                              // in the expression processor,
                              // specifically error processing
                              // routines, although the only one
                              // needed for now is expr_lex_obj_ptr.
                              // The extern declaration for this is
                              // only in expr_error.cxx.

boolean 
expr_parse()
                              // expr_parse is the uppermost entry
                              // point to YACC++ parsing and lexing.
                              // It lexes and parses the expression
                              // string input by the user into an
                              // expression object. The return value
                              // is the status of the parse. A TRUE
                              // indicates a successful parse, and a
                              // FALSE a failure
{
    KeywordTranslator kywd(keywordTable, noKeywordEntries, keywordTableIndex);

    int                 code = 0;

    /*  create the default error object */
    if (yy_err_default_obj == NULL) /* i.e. it is the first time, allocate */
      yy_err_default_obj = new yy_err_dflt_obj(expr_yy_err_tbl, expr_yy_err_tbl_max_);


    if (expr_file_obj_ptr == NULL) /* i.e. it is the first time, allocate */
      expr_file_obj_ptr = new yy_inp_string_obj(yy_err_default_obj);
    expr_file_obj_ptr->yy_inp_is_string((NC_CHAR)tr_input_string,strlen(tr_input_string));
                              // create a string file

    if (expr_symtab_obj_ptr == NULL) /* i.e. it is the first time, allocate */
      expr_symtab_obj_ptr = new yy_symtab_dflt_obj();
                              // create a symbol table

    if (expr_lex_obj_ptr == NULL) /* i.e. it is the first time, allocate */
      expr_lex_obj_ptr =
	new yy_lex_dflt_obj(expr_file_obj_ptr, expr_symtab_obj_ptr,
			    yy_lex_dflt_obj::yy_lex_class_TR_EXPR_);
                              // create a lexer

    if (expr_psr_obj_ptr ==NULL) /* i.e. it is the first time, allocate */
      expr_psr_obj_ptr =
	new yy_psr_dflt_obj(expr_lex_obj_ptr,
			    yy_psr_TR_EXPR_obj::yy_psr_class_TR_EXPR_,
			    //yy_const::yy_psr_dflt_start_
			    yy_psr_dflt_obj::fullexpr_);
                              // create a parser

    code = yy_psr(expr_psr_obj_ptr);

                              // lex and parse the input file
    chars_parsed = strlen(tr_input_string) - expr_lex_obj_ptr -> yy_buf_unread_len();

    expr_psr_obj_ptr -> yy_psr_rewind();    //reset the parser, associated lexer into their initial state and rewind associated file
    expr_file_obj_ptr->yy_inp_close(FALSE);
    
    return (boolean(code == 0));
}                             // main
