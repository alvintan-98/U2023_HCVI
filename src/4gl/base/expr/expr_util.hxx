#ifndef EXPR_UTIL_HXX
#define EXPR_UTIL_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: symbol.hxx

        Created: RS, May 1, 1993
  
  History:
  
  3/11/04   rrvt    Deleted the ev_ExprWhereStack class (not used any more).  

 ***************************************************************************/

#include <token_type.h>

// LTXun05633 - ran out of token space trying to make ALLPINS for 1024 pins...
// Derive MAX_NUMBER_OF_TOKENS directly from max pins so that it scales
// automatically the next time... this is pins X 2 tokens per pin X 2 for kicks...
//
#define MAX_NUMBER_OF_TOKENS (EV_MAX_POSSIBLE_PINS * 2 * 2)

extern int tr_parse_errors;            /* Number of errors - other then the syntax errors that yacc
                                        finds (e.g. type mismatch erros - etc.) */
extern int tr_empty_expression;

// Function table ID of the valid() function
extern int tr_func_table_valid_id;

void        tr_lex_init( Expr *this_ptr, const char *str);
token_type* ev_allocate_parse_block(const char* lexTkn, const char* str, int lng, int token, token_type* parent = NULL);
void        addPrefixToSymbol(token_type& tknType, const char* prefix);
void        ev_deallocate_parse_blocks(Expr *expr, bool successfulParse);

#endif
