/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
/*
 *  Token.h     -       Types for the generic tokenizing package
 */
/*
 *  Revision History:
 *
 *  09-15-93    alb     spr 3919: defined END_OF_COMMAND macro
 *  01-28-93    jfs     Ported to HPUX; removed non-ANSI stuff
 *  04-06-92    Ken     Changed line size from 256 to MAX_LINE_SIZE in TOK_LINE & TOK_VAL
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef TOKEN_H
#define TOKEN_H

#include "include/ltx_std.h"
#include "include/max_line_size.h"
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* Token Types
 */
#define TOK_EOL     0x0001           /* no more tokens on this line */
#define TOK_ID      0x0002           /* identifier */
#define TOK_INT     0x0004           /* integer */
#define TOK_REAL    0x0008           /* real number */
#define TOK_QSTRING 0x0010           /* quoted string */
#define TOK_DELIM   0x0020           /* delimiter character */
#define TOK_COMM    0x0040           /* comment encountered -- user will
                                   never see this token, for internal
                                   use only */

/* Line to be tokenized
 */
typedef struct {
    TEXT    str[MAX_LINE_SIZE]; /* complete line */
    TEXT    *pos;               /* next character to look at */
    TEXT    *last_pos;          /* position after last token */
    } TOK_LINE;

/* Tokenizing Information
 */
typedef struct {
    const char *delims;            /* list of delimiter characters */
    const char *white_space;       /* list of white space characters */
    const char *quote_chars;       /* list of quote characters */
    const char *comment;           /* Comment start string */
    } TOK_DEF;

/* Returned Token
 */
typedef struct {
    TEXT    str[MAX_LINE_SIZE]; /* characters that make up the token */
    COUNT   typ;                /* typ of the token (see above list) */
    union {
        LCOUNT  intval;         /* integer value */
        DOUBLE  realval;        /* real value */
        } vals;
    } TOK_VAL;

/* spr 3919 */
#define END_OF_COMMAND(tok) ((tok).typ == TOK_EOL || (tok).str[0] == ';')

/*
 * function prototypes for file token.c
 */


extern  COUNT tok_str       (TOK_LINE *line, TOK_DEF *def,
				       TOK_VAL *val);
extern  VOID  tok_set_line  (const char *line, TOK_LINE *tok_line);

#ifdef  _LTX_CXX
    }
#endif

#endif /* token_h */

