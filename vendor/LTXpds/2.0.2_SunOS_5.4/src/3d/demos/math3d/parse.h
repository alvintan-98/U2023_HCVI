/*
 * Copyright (c) 2000, KL GROUP INC.  
 * ALL RIGHTS RESERVED 
 *
 * This file is provided for demonstration and educational uses only.
 * Permission to use, copy, modify and distribute this file for
 * any purpose and without fee is hereby granted, provided that the
 * above copyright notice and this permission notice appear in all
 * copies, and that the name of KL Group not be used in advertising
 * or publicity pertaining to this material without the specific,
 * prior written permission of an authorized representative of
 * KL Group.
 *
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

#ifdef PARSE
#ifdef NDEBUG
static char sccsid_h[] = "@(#)parse.h	3.3	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int fprintf(FILE *stream, char *format, ...);
#endif

typedef enum {
	OP_NONE,
	OP_ADD,
	OP_SUB,
	OP_MULT,
	OP_DIV,
	OP_MINUS,
	OP_EQUAL,
	OP_LESS,
	OP_LESS_EQUAL,
	OP_GREATER,
	OP_GREATER_EQUAL,
	OP_NOT,
	OP_NOT_EQUAL,

	OP_SIN,
	OP_COS,
	OP_TAN,
	OP_ASIN,
	OP_ACOS,
	OP_ATAN,
	OP_EXP,
	OP_LOG10,
	OP_LOG,
	OP_POW,
	OP_SQRT,
	OP_RAND,
	OP_ABS,
	OP_FRAC,
	OP_LIT,
	OP_VARX,
	OP_VARY
} Operator;

typedef enum {
	TOK_PLUS,
	TOK_MINUS,
	TOK_MULT,
	TOK_DIV,
	TOK_LPAREN,
	TOK_RPAREN,
	TOK_COMMA,
	TOK_EQUAL,
	TOK_LESS,
	TOK_GREATER,
	TOK_NOT,

	TOK_SIN,
	TOK_COS,
	TOK_TAN,
	TOK_ASIN,
	TOK_ACOS,
	TOK_ATAN,
	TOK_EXP,
	TOK_LOG10,
	TOK_LOG,
	TOK_POW,
	TOK_SQRT,
	TOK_RAND,
	TOK_ABS,
	TOK_FRAC,
	TOK_LIT,
	TOK_VARX,
	TOK_VARY,
	TOK_ERR,
	TOK_END
} Token;

typedef struct {
	int		*ops;
	double	*lits;
	int		n;
} Postfix;

typedef struct {
	char		*fname;
	Token		tok;
	Operator	op;
	double		(*func)();
} Function;

extern Function 	funcs[];

#ifdef _NO_PROTO
extern Postfix 		*parse();
extern Postfix 		*pf_create();
extern void 		pf_destroy();

#else

extern Postfix       *parse(char *i, char *msg);
extern Postfix       *pf_create();
extern void       pf_destroy();

#endif


#define FUNC1		TOK_SIN
#define OP1			OP_SIN
#define NOVAL		XRT3D_HUGE_VAL
