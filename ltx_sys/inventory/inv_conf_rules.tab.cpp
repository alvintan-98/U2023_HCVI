/* original parser id follows */
/* yysccsid[] = "@(#)yaccpar	1.9 (Berkeley) 02/21/93" */
/* (use YYMAJOR/YYMINOR for ifdefs dependent on parser version) */

#define YYBYACC 1
#define YYMAJOR 2
#define YYMINOR 0
#define YYPATCH 20210109

#define YYEMPTY        (-1)
#define yyclearin      (yychar = YYEMPTY)
#define yyerrok        (yyerrflag = 0)
#define YYRECOVERING() (yyerrflag != 0)
#define YYENOMEM       (-2)
#define YYEOF          0
#define YYPREFIX "yy"

#define YYPURE 0

#line 2 "inv_conf_rules.y"
/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */


/* inv_conf_rules.y : The YACC grammar for the configurator rules file.
 *
 * #ifndef RULES_COMPILER statements cause conditional compilation of
 * all the interesting parts of the code.  If RULES_COMPILER is defined,
 * then this file is essentially just a grammar specification which
 * parses a file, reporting syntax errors.
 *
 * This is done so that the rule_compiler program uses the same grammar as
 * the runtime configurator, but without any of the overhead of
 * actually doing the associated database and object operations.
 *
 * Revision History:
 * 00-01-04  pssm      SPR LTXun07581 - Added dynamic channel configuration (TM_CHANNELS and CRATE_CHANNELS)
 * 97-06-09  gjr       Added if-block to the rules.
 * 97-05-09  gjr       Changed conf_iudb_search, conf_iudb_add, and conf_iudb_del
 *                     so that they no longer require head 1 to see head 2.
 * 96-11-08  tbuswell  Added #ifndef RULES_COMPILER
 * 96-11-01  tbuswell  Created.
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_bif_structs.h"
#include "include/pwrup_structs.h"
#include "include/tkn.h"
#include "include/invfct.h"
#include "include/tester_board_database.hxx"
#include "inv_generic_list.h"
#include "inv_hash.h"
#include "inv_chan_set.h"
#include "inv_iu_database.h"
#include "inv_conf_bdb.h"
#include "inv_conf_util_range.h"
#include "inv_conf_util_iu_data.h"
#include "inv_conf_util_config_board.h"
#include "inv_conf_rules.h"
#include "inv_conf_rules_library.h"

extern TKN_TAB device_types[];
extern INT dev_type_ct;

#ifndef RULES_COMPILER

#define SPEC_INDENT "     "
#ifdef MESSAGES
#define msg error
#else
#define msg if(0) error
#endif

/* Our private scratch IU database
 * This is destroyed periodically.
 */
static IUDB_HANDLE scratch_iudb = iudb_create();

#endif /* #ifndef RULES_COMPILER */

/* The following global var is used to evaluate whether the
 * statements following an if statement should be evaluated
 */
/* this one is set to be true when the #if parsed to be false */
BOOL false_condition = FALSE; 

#ifdef YYSTYPE
#undef  YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#endif
#ifndef YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#line 121 "inv_conf_rules.y"
typedef union                /* These are the types that yylval can take on */
    {
        DB_INFO dbinfo;       /* Information regarding interaction with
                               * the IU databases */
        IU_DATA *iu;          /* An IU object */
        RANGE *range;         /* A single range */
        GENERIC_LIST *list;   /* A linked list of data (usually RANGE's) */
        CONFIG_BOARD *board;  /* A board (used to query the board database) */
        INT integer;          /* Just about everything else */
        TEXT * string;       /* A string (really!) */
        CHAN_SET *chanset;
    } YYSTYPE;
#endif /* !YYSTYPE_IS_DECLARED */
#line 113 "inv_conf_rules.tab.cpp"

/* compatibility with bison */
#ifdef YYPARSE_PARAM
/* compatibility with FreeBSD */
# ifdef YYPARSE_PARAM_TYPE
#  define YYPARSE_DECL() yyparse(YYPARSE_PARAM_TYPE YYPARSE_PARAM)
# else
#  define YYPARSE_DECL() yyparse(void *YYPARSE_PARAM)
# endif
#else
# define YYPARSE_DECL() yyparse(void)
#endif

/* Parameters sent to lex. */
#ifdef YYLEX_PARAM
# define YYLEX_DECL() yylex(void *YYLEX_PARAM)
# define YYLEX yylex(YYLEX_PARAM)
#else
# define YYLEX_DECL() yylex(void)
# define YYLEX yylex()
#endif

#if !(defined(yylex) || defined(YYSTATE))
int YYLEX_DECL();
#endif

/* Parameters sent to yyerror. */
#ifndef YYERROR_DECL
#define YYERROR_DECL() yyerror(const char *s)
#endif
#ifndef YYERROR_CALL
#define YYERROR_CALL(msg) yyerror(msg)
#endif

extern int YYPARSE_DECL();

#define INTEGER 257
#define REVISION 258
#define IDENTIFIER 259
#define HWCOMPONENT 260
#define HW_ARRAY 261
#define HW_INSTANCE 262
#define IU 263
#define KEYWORD_BEGIN 264
#define KEYWORD_END 265
#define KEYWORD_IF 266
#define KEYWORD_ELSE 267
#define KEYWORD_ENDIF 268
#define KEYWORD_ALL 269
#define KEYWORD_NEXT 270
#define KEYWORD_TM_CHANNELS 271
#define KEYWORD_CRATE_CHANNELS 272
#define HEAD 273
#define YYERRCODE 256
typedef short YYINT;
static const YYINT yylhs[] = {                           -1,
    0,    0,   38,   39,   39,   40,   40,   42,   42,   42,
   42,   42,   42,   43,   44,   45,   41,   41,   29,   29,
   29,   28,   30,   30,   31,   11,   11,   11,   11,   11,
   11,   37,   19,   19,   19,   19,   19,   19,   20,   20,
   21,   22,   22,    5,    5,    6,    6,    6,   34,   34,
   34,   34,   33,   32,   32,   32,   32,   32,   32,   35,
   35,   35,   36,   36,   15,   15,   16,   16,   26,   27,
   12,   12,   12,   12,    1,   17,   17,    2,    2,    8,
    8,   18,   18,    4,    4,    3,    9,   13,   13,   13,
   13,   13,    7,    7,   14,   14,   10,   23,   23,   24,
   25,
};
static const YYINT yylen[] = {                            2,
    1,    2,    3,    1,    2,    1,    1,    2,    3,    3,
    4,    5,    4,    4,    1,    1,    3,    4,    1,    4,
    2,    1,    1,    3,    1,    1,    2,    3,    4,    3,
    4,    1,    3,    5,    3,    3,    3,    3,    1,    3,
    2,    1,    4,    1,    3,    1,    4,    3,    1,    3,
    3,    3,    1,    1,    2,    1,    3,    2,    1,    1,
   14,   12,    8,    8,    1,    3,    1,    3,    5,    1,
    1,    3,    5,    3,    2,    1,    3,    1,    4,    1,
    1,    1,    3,    1,    4,    2,    1,    1,    1,    3,
    5,    3,    1,    1,    1,    3,    1,    1,    1,    6,
    6,
};
static const YYINT yydefred[] = {                         0,
    0,    0,    1,   19,    0,    0,    0,   22,    0,    4,
    6,    7,    0,    2,   21,    0,    0,    0,    0,    3,
    5,   16,   15,    0,    8,    0,    0,   23,    0,    0,
    0,   26,    0,    0,    0,    0,    0,    0,    0,    0,
   59,   98,   99,   25,    0,   53,   49,    0,   56,   60,
   17,    0,   10,    0,    0,    9,   20,    0,   27,   14,
    0,    0,    0,    0,    0,    0,    0,    0,   46,    0,
    0,    0,    0,   44,    0,    0,   39,    0,    0,   58,
   55,    0,    0,    0,   18,    0,   11,   13,   24,    0,
   28,    0,   30,   94,    0,   93,    0,    0,    0,    0,
   57,   36,    0,    0,    0,    0,   33,    0,   35,   37,
   38,   50,   51,   52,   12,   29,   31,    0,    0,    0,
    0,    0,    0,   48,    0,   45,    0,    0,   40,   97,
    0,   95,    0,   87,    0,    0,    0,   70,    0,   47,
    0,   34,   82,    0,    0,    0,    0,    0,  100,  101,
    0,   96,    0,    0,    0,   65,    0,    0,    0,    0,
   83,    0,   67,   64,    0,    0,   63,   85,   66,    0,
    0,   88,   89,    0,    0,   68,    0,    0,    0,    0,
    0,   92,   86,   90,    0,    0,   71,   69,    0,    0,
   80,   81,    0,   76,    0,    0,   62,    0,   91,   74,
   75,    0,   72,    0,    0,    0,    0,   77,   61,   79,
   73,
};
static const YYINT yydgoto[] = {                          2,
  193,  194,  177,  143,   73,   74,   95,  195,  144,  132,
   31,  188,  174,  133,  155,  162,  196,  145,   40,   75,
   76,   77,   41,   42,   43,  156,  157,    7,    8,   44,
   45,   46,   47,   48,   49,   50,   51,    3,    9,   10,
   11,   12,   13,   25,   26,
};
static const YYINT yysindex[] = {                      -230,
 -124, -230,    0,    0, -226,   25,    2,    0, -129,    0,
    0,    0, -141,    0,    0, -180,  -33,  -37,   21,    0,
    0,    0,    0, -141,    0, -135, -178,    0, -169, -181,
  -29,    0,   53,   58,   69,   71,   81,  -37,  -26,  -37,
    0,    0,    0,    0,   49,    0,    0,  -28,    0,    0,
    0,  -37,    0, -135, -135,    0,    0, -109,    0,    0,
  -32,  -31, -154, -154, -154, -154, -154,  -30,    0,   59,
  111,  -20,   64,    0,  -25,   60,    0,   61,   62,    0,
    0,  -37,  -37,  -37,    0, -135,    0,    0,    0, -181,
    0, -181,    0,    0,  112,    0,  113,  114,  115,  116,
    0,    0, -181,  -17,  -20,  117,    0,  -20,    0,    0,
    0,    0,    0,    0,    0,    0,    0,  -85,  -96,  -96,
  -95,  -94,  123,    0,  -20,    0,  -20,   73,    0,    0,
  -96,    0,  124,    0,  125,  126,  130,    0,  133,    0,
  132,    0,    0,  121,  -13,  -86,  -96,  -86,    0,    0,
  131,    0,  -96,  -94,  135,    0,  134,  136,  137,  -96,
    0,   -9,    0,    0,  -59,  -85,    0,    0,    0,  -94,
  -96,    0,    0,  138,  140,    0,   89,   77,   -8,  -15,
  -86,    0,    0,    0,  -96, -187,    0,    0,   88,   92,
    0,    0,   93,    0,   95,   -7,    0,  -96,    0,    0,
    0,  141,    0, -187,  147, -187,   96,    0,    0,    0,
    0,
};
static const YYINT yyrindex[] = {                         0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,  -11,    0,    0, -151,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    6,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,   97,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    8,    0,    0,    9,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    9,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,   11,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,
};
static const YYINT yygindex[] = {                         0,
  -23,  -12,   10, -128,  -55,  -67,   79,  -10,  -98,   70,
    0,    0,    0,   27, -130,    0,    0,   23,  152,    0,
   91,   94,  161,    0,    0, -147,   82,    0,    0,   -1,
  -24,  163,   65,  167,    0,    0,  149,  204,   43,    4,
    0,    0,    0,   20,  183,
};
#define YYTABLESIZE 257
static const YYINT yytable[] = {                         30,
   90,   92,   38,  172,  154,  131,  163,   82,   61,   82,
  101,   60,   21,   72,   79,   32,  104,  159,  108,   72,
  135,  136,  176,  124,  161,  125,   54,   21,   59,   54,
  153,  171,   15,    1,  170,  185,  204,  126,   96,   96,
   96,   96,   96,   53,   19,   56,   16,  187,  158,   42,
  189,   43,   84,   39,   78,   24,  161,  126,   21,   91,
   93,  168,   18,   84,   17,   84,  173,  107,   55,  191,
  192,  141,  178,   87,   88,  186,   27,   28,  123,  152,
   57,   52,   54,  169,  184,  203,  178,   58,  116,   21,
  117,   29,   63,   83,   62,   83,   86,   64,   42,  205,
   43,   84,   94,   78,   28,  115,  105,   32,   65,  106,
   66,   32,   54,   32,   32,   32,   32,    4,   29,  183,
   67,    5,  151,    4,    6,   22,   23,    5,  197,    4,
    6,  198,   23,    5,    4,   20,    6,  201,    5,   39,
  202,    6,   97,   98,   99,  100,  112,  113,  114,   89,
  103,  102,  109,  110,  111,  118,  119,  120,  121,  122,
  134,  130,  127,  140,  138,  142,  151,  146,  147,  148,
  149,  130,  138,  150,  125,  164,  160,  167,  165,  166,
  207,  182,  180,  181,  199,  200,  206,  209,  211,   41,
  137,  208,  175,  179,  190,  210,   81,  134,  128,   78,
   85,  129,   80,  139,   68,   14,   54,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,   28,   33,   34,   35,   28,   28,   28,    0,    0,
   69,    0,   28,   36,   37,   29,   69,    0,    0,   29,
   29,   29,   70,   71,   36,   37,   29,   54,    0,   71,
    0,   54,    0,   54,   54,   54,   54,
};
static const YYINT yycheck[] = {                         33,
   33,   33,   40,   63,   91,   91,  154,   38,   38,   38,
   41,   41,    9,   40,   39,   17,   72,  148,   44,   40,
  119,  120,  170,   41,  153,   43,   38,   24,   30,   41,
   44,   91,  259,  264,   44,   44,   44,  105,   63,   64,
   65,   66,   67,   24,   43,   26,  273,   63,  147,   44,
  181,   44,   44,   91,   44,   13,  185,  125,   55,   61,
   62,  160,   61,   94,   40,   94,  165,   93,   26,  257,
  258,  127,  171,   54,   55,   91,  257,  259,  103,   93,
  259,   61,   94,   93,   93,   93,  185,  257,   90,   86,
   92,  273,   40,  124,  124,  124,   54,   40,   93,  198,
   93,   93,  257,   93,  259,   86,   43,  259,   40,   46,
   40,  263,  124,  265,  266,  267,  268,  259,  273,   43,
   40,  263,   46,  259,  266,  267,  268,  263,   41,  259,
  266,   44,  268,  263,  259,  265,  266,   43,  263,   91,
   46,  266,   64,   65,   66,   67,   82,   83,   84,  259,
   40,   93,   93,   93,   93,   44,   44,   44,   44,   44,
  257,  257,   46,   41,  259,   93,   46,   44,   44,   44,
   41,  257,  259,   41,   43,   41,   46,   41,   45,   44,
  204,   93,   45,   44,   93,   93,   46,   41,   93,   93,
  121,  204,  166,  171,  185,  206,   45,  257,  108,   39,
   52,  108,   40,  122,   38,    2,   24,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,  259,  260,  261,  262,  259,  259,  259,   -1,   -1,
  257,   -1,  259,  271,  272,  273,  257,   -1,   -1,  273,
  273,  273,  269,  270,  271,  272,  273,  259,   -1,  270,
   -1,  263,   -1,  265,  266,  267,  268,
};
#define YYFINAL 2
#ifndef YYDEBUG
#define YYDEBUG 0
#endif
#define YYMAXTOKEN 273
#define YYUNDFTOKEN 321
#define YYTRANSLATE(a) ((a) > YYMAXTOKEN ? YYUNDFTOKEN : (a))
#if YYDEBUG
static const char *const yyname[] = {

"end-of-file",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
"'!'",0,0,0,0,"'&'",0,"'('","')'",0,"'+'","','","'-'","'.'",0,0,0,0,0,0,0,0,0,0,
0,0,0,0,"'='",0,"'?'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
"'['",0,"']'","'^'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
"'|'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"INTEGER","REVISION","IDENTIFIER","HWCOMPONENT",
"HW_ARRAY","HW_INSTANCE","IU","KEYWORD_BEGIN","KEYWORD_END","KEYWORD_IF",
"KEYWORD_ELSE","KEYWORD_ENDIF","KEYWORD_ALL","KEYWORD_NEXT",
"KEYWORD_TM_CHANNELS","KEYWORD_CRATE_CHANNELS","HEAD",0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
"illegal-symbol",
};
static const char *const yyrule[] = {
"$accept : file",
"file : file_section",
"file : file file_section",
"file_section : KEYWORD_BEGIN file_data KEYWORD_END",
"file_data : iu_statement",
"file_data : file_data iu_statement",
"iu_statement : object_description",
"iu_statement : if_block",
"if_block : if_statement if_statement_end",
"if_block : if_statement if_statement_else if_statement_end",
"if_block : if_statement file_data if_statement_end",
"if_block : if_statement file_data if_statement_else if_statement_end",
"if_block : if_statement file_data if_statement_else file_data if_statement_end",
"if_block : if_statement if_statement_else file_data if_statement_end",
"if_statement : KEYWORD_IF '(' iu_ref_expr ')'",
"if_statement_end : KEYWORD_ENDIF",
"if_statement_else : KEYWORD_ELSE",
"object_description : iu_name '=' iu_spec",
"object_description : iu_name '+' '=' iu_spec",
"iu_name_spec : IDENTIFIER",
"iu_name_spec : IU HEAD INTEGER IDENTIFIER",
"iu_name_spec : IU IDENTIFIER",
"iu_name : iu_name_spec",
"iu_ref_spec : IDENTIFIER",
"iu_ref_spec : HEAD INTEGER IDENTIFIER",
"iu_ref : iu_ref_spec",
"iu_ref_expr : iu_ref_spec",
"iu_ref_expr : '!' iu_ref_spec",
"iu_ref_expr : iu_ref_expr '&' iu_ref_spec",
"iu_ref_expr : iu_ref_expr '&' '!' iu_ref_spec",
"iu_ref_expr : iu_ref_expr '|' iu_ref_spec",
"iu_ref_expr : iu_ref_expr '|' '!' iu_ref_spec",
"iu_spec : logical_expression",
"channel_range : '[' chan_set ']'",
"channel_range : '[' chan_set ',' chan_set_terminator ']'",
"channel_range : '[' chan_set_terminator ']'",
"channel_range : '[' KEYWORD_ALL ']'",
"channel_range : '[' query_channel_set ']'",
"channel_range : '[' iu_ref ']'",
"chan_set : chan_set_item",
"chan_set : chan_set ',' chan_set_item",
"chan_set_terminator : chan_set_expr '+'",
"chan_set_item : chan_set_expr",
"chan_set_item : chan_set_expr '.' '.' chan_set_expr",
"chan_set_expr : chan_set_atom",
"chan_set_expr : chan_set_expr '+' chan_set_atom",
"chan_set_atom : INTEGER",
"chan_set_atom : KEYWORD_NEXT '(' iu_ref ')'",
"chan_set_atom : '(' chan_set_expr ')'",
"logical_expression : operand",
"logical_expression : logical_expression '&' operand",
"logical_expression : logical_expression '|' operand",
"logical_expression : logical_expression '^' operand",
"operand : operand_spec",
"operand_spec : iu_ref",
"operand_spec : iu_ref channel_range",
"operand_spec : hw_ref",
"operand_spec : '(' logical_expression ')'",
"operand_spec : channel_range operand_spec",
"operand_spec : query_channel_set",
"hw_ref : hardware_piece",
"hw_ref : HW_ARRAY '(' crate ',' int_atom ',' int_atom ',' slot ',' board ',' int_atom ')'",
"hw_ref : HW_ARRAY '(' crate ',' int_atom ',' int_atom ',' slot ',' board ')'",
"hardware_piece : HW_INSTANCE '(' crate ',' int_atom ',' board ')'",
"hardware_piece : HWCOMPONENT '(' crate ',' slot ',' board ')'",
"board : board_item",
"board : '[' board_list ']'",
"board_list : board_item",
"board_list : board_list ',' board_item",
"board_item : board_id '-' var '-' rev",
"board_id : IDENTIFIER",
"rev : '?'",
"rev : '[' rev_list ']'",
"rev : '[' rev_list ',' rev_terminator ']'",
"rev : '[' rev_terminator ']'",
"rev_terminator : rev_atom '+'",
"rev_list : rev_range",
"rev_list : rev_list ',' rev_range",
"rev_range : rev_atom",
"rev_range : rev_atom '.' '.' rev_atom",
"rev_atom : INTEGER",
"rev_atom : REVISION",
"int_list : int_range",
"int_list : int_list ',' int_range",
"int_range : int_atom",
"int_range : int_atom '.' '.' int_atom",
"int_terminator : int_atom '+'",
"int_atom : INTEGER",
"var : '?'",
"var : int_atom",
"var : '[' int_list ']'",
"var : '[' int_list ',' int_terminator ']'",
"var : '[' int_terminator ']'",
"crate : iu_ref",
"crate : INTEGER",
"slot : slot_atom",
"slot : '[' int_list ']'",
"slot_atom : INTEGER",
"query_channel_set : query_tm_channels",
"query_channel_set : query_crate_channels",
"query_tm_channels : KEYWORD_TM_CHANNELS '(' crate ',' slot_atom ')'",
"query_crate_channels : KEYWORD_CRATE_CHANNELS '(' crate ',' board_id ')'",

};
#endif

#if YYDEBUG
int      yydebug;
#endif

int      yyerrflag;
int      yychar;
YYSTYPE  yyval;
YYSTYPE  yylval;
int      yynerrs;

/* define the initial stack-sizes */
#ifdef YYSTACKSIZE
#undef YYMAXDEPTH
#define YYMAXDEPTH  YYSTACKSIZE
#else
#ifdef YYMAXDEPTH
#define YYSTACKSIZE YYMAXDEPTH
#else
#define YYSTACKSIZE 10000
#define YYMAXDEPTH  10000
#endif
#endif

#define YYINITSTACKSIZE 200

typedef struct {
    unsigned stacksize;
    YYINT    *s_base;
    YYINT    *s_mark;
    YYINT    *s_last;
    YYSTYPE  *l_base;
    YYSTYPE  *l_mark;
} YYSTACKDATA;
/* variables for the parser stack */
static YYSTACKDATA yystack;
#line 1242 "inv_conf_rules.y"
#ifndef RULES_COMPILER
/*-h- static VOID conf_iudb_add_database(IUDB_HANDLE db, TEXT * name, IU_DATA *iu) 
 * 
 *       db   - The database to add the IU to.
 *       name - The name of the IU to add.
 *       *iu  - The information pertaining to the IU.
 *
 * Actually add the IU to the IU database specified.
 */
static VOID conf_iudb_add_database(IUDB_HANDLE db, TEXT * name,
                                    IU_DATA *iu)
    {
    IU_DATA *working_with = iudb_get_iu(name, db);
    BOOL new_iu = NO;
    
    if( ! working_with ) /* If the IU doesn't already exist, create it */
        {
        working_with = iudata_create( name );
        new_iu = YES;
        }
    /* Add the given 'iu' to the new or existing IU */
    iudata_op( working_with, UNION, iu, working_with);
    /* Update the IU database */
    if (!iudb_add_iu( working_with, db ))
        if (new_iu) //is not added and is newly created, need to destroy it to prevent memory leak
            iudata_destroy(working_with);
    }

/*-h- VOID conf_iudb_add(DB_INFO db, IU_DATA *iu) 
 * 
 *       db  - Information that tells us how to act.
 *       *iu - What data to add to the db.
 *
 * 'db' tells us if we should:
 *   - Add the IU to all the head databases
 *   or
 *   - Add the IU to a specific database.
 *
 */
VOID conf_iudb_add(DB_INFO db, IU_DATA *iu)
    {
    if( iu )
        {
        if( db.all )
            {
            IUDB_HANDLE i;
            i = get_iu_database( );
            conf_iudb_add_database( i, db.name, iu );
            }
        else if( db.database )
            conf_iudb_add_database(db.database, db.name, iu);
        }
    }

/*-h- VOID conf_iudb_del( DB_INFO db ) 
 * 
 *       db - The db/iu combination to delete.
 *
 * This function removes the IU named db.name from db.database.
 *
 */
VOID conf_iudb_del( DB_INFO db )
    {
    if( db.all )
        {
        IUDB_HANDLE i;

        i = get_iu_database( );
        iudb_del_iu( db.name, i );
        }
    else if( db.database )
        iudb_del_iu( db.name, db.database );
    }


/*-h- IU_DATA *conf_iudb_search(DB_INFO db) 
 * 
 *       db - Information that tells us what to search for.
 * 
 * 'db' tells us if we should:
 *   - Look in all the head databases
 *   or
 *   - Look in a specific database.
 *
 *   and
 *   - The name of the IU we are looking for.
 *
 */
IU_DATA *conf_iudb_search(DB_INFO db)
    {
    IU_DATA *ret = (IU_DATA *) NULL;

    /*  It tests against the 'ret' variable.  As soon as it turns non-NULL,
     *  a match is assumed.
     */
    if( db.all )
        {
        IUDB_HANDLE i;
        INT hd=1;
        
        ret = iudb_get_iu( db.name, scratch_iudb );
        
        if( ret == (IU_DATA *) NULL)
            {
            i = get_iu_database();
            ret = iudb_get_iu(db.name, i);
            }
        
        }
    else if( db.database )
        {
        ret = iudb_get_iu(db.name, db.database);
        }
    return ret;
    }

/*-h- CHAN_SET *tm_channels (COUNT crate, COUNT slot)
 * 
 *       crate - crate number
 *       slot  - slot number
 *
 * Return the channel set assigned to the pair crate/slot or
 * NULL if the pair is not defined
 */
CHAN_SET *tm_channels (COUNT crate_number, COUNT slot_number)
{
  COUNT channel;
  CHAN_SET *channel_set;
  CRATE_DATA *crate;
  SLOT_DATA *board;
  COUNT board_number, number_of_boards;

  channel_set = (CHAN_SET *) NULL;

/* picks data from desired crate */
  crate = get_crate(crate_number);

  /* check if crate is defined */
  if (crate != NULL)
  {
    board = crate -> board_data;
    number_of_boards = crate -> board_ct;
    board_number = 1;

    /* loop until the specified slot is found */
    while (board_number <= number_of_boards)
    {
      if (board -> slot == slot_number)
      {
        /* check if board has a controller */
        if (board -> tm_config)
        {
          /* creates an empty channel set */
          channel_set = cs_create (NO);

          /* fills the channel set */
          for (channel =  board -> tm_config -> first_channel;
               channel <= board -> tm_config -> last_channel;
               channel += board -> tm_config -> channel_step
              )
          {
            if (channel > 0)
            {
              cs_set (channel_set, channel);
            }
          }
        }

        break;
      }

      board++, board_number++;
    }
  }

  return channel_set;
}

/*-h- CHAN_SET *crate_channels (COUNT crate, TEXT *board_id)
 * 
 *       crate - crate number
 *       board_id - board id
 *
 * Returns a channel set that contains all channels associated to boards
 * of type 'board_id' in crate 'crate' or NULL if the crate is not defined
 */
CHAN_SET *crate_channels (COUNT crate_number, TEXT *board_id)
{
  COUNT channel;
  CHAN_SET *channel_set;
  CRATE_DATA *crate;
  SLOT_DATA *board;
  COUNT board_number, number_of_boards;
  COUNT dev_type;

  channel_set = (CHAN_SET *) NULL;

  /* picks data from desired crate */
  crate = get_crate(crate_number);

  /* check if crate is defined */
  if (crate != NULL)
  {
    /* try to find 'board-id' in 'device_type' table */
    dev_type = tkn_search (device_types, dev_type_ct, board_id);

    /* if device exists */
    if (dev_type != NO)
    {
      /* creates an empty channel set */
      channel_set = cs_create (NO);

      /* retrieves board array */
      board = crate -> board_data;
      number_of_boards = crate -> board_ct;
      board_number = 1;

      /* all controllers must be checked */
      while (board_number <= number_of_boards)
      {
        /* check if board has a controller */
        if (board -> tm_config)
        {
          /* check if desired type of board */
          if (board -> dev_type == dev_type)
          {
            /* fills the channel set */
            for (channel =  board -> tm_config -> first_channel;
                 channel <= board -> tm_config -> last_channel;
                 channel += board -> tm_config -> channel_step
                )
            {
              if (channel > 0)
              {
                cs_set (channel_set, channel);
              }
            }
          }
        }

        board++, board_number++;
      }
    }
    else
    {
      printf ("\n");
      printf ("!!!!!!!!!\n");
      printf ("Undefined board_id (%s) in routine crate_channels.\n", board_id);
      printf ("!!!!!!!!!\n");
    }
     	
  }

  return channel_set;
}

/*-h- INT slot_from_crate_instance_board(COUNT crate_number, INT instance, GENERIC_LIST *board_list) 
 * 
 *       crate_number - Self explanatory
 *       instance     - The 'bank' number
 *       *board_list  - The list of part-var-revs
 * 
 *  This function returns the slot from crate, instance, and board type.  If 
 *  the board doesn't exist in the board database or in the user config, 0 is returned.
 */
INT slot_from_crate_instance_board(COUNT crate_number, INT instance, GENERIC_LIST *board_list)
    {
    GENERIC_LIST *lcl_bd;
    CONFIG_BOARD *board = (CONFIG_BOARD *)NULL;
    COUNT i;
    BDB_REF  handle;
    CRATE_DATA *crate;

    /* picks data from desired crate */
    crate = get_crate(crate_number);

    /* check if crate is defined */
    if (crate != NULL)
        {
        for (i = 0; i < crate->board_ct; i++)
            {
            if ( (NULL != crate->board_data ) && 
                 (NULL != crate->board_data[i].config ) &&
                 (crate->board_data[i].config->mult_ctr == (COUNT)instance) )
                {
                for( lcl_bd = board_list; lcl_bd != NULL; lcl_bd = list_next(lcl_bd) )
                    {
                    /* For every crate-slot-board, check the board database. */
                    board =(CONFIG_BOARD *)list_data( lcl_bd );
                    if ( is_in_board_database(crate_number, crate->board_data[i].slot, *board, &handle) )
                        {
                        return (INT)crate->board_data[i].slot;
                        }
                    }
                }
            }
        }

    return 0;
    }

/*-h- IU_DATA *get_hw_array_iu( COUNT crate, INT start_chan, INT chans_per_slot, GENERIC_LIST *slot, GENERIC_LIST *board_list, INT step ) 
 * 
 *       crate             - Self exp
 *       start_chan        - The starting channel for the first slot
 *       chans_per_slot    - The number of channels per slot
 *       *slot_list        - The list of slot ranges
 *       *board_list       - The llst of part-var-revs of the boards
 *       step(default = 1) - Count by ...
 * 
 *  This function returns an IU with channels that correspond to the autoincremented
 *  slot numbers.
 */
IU_DATA *get_hw_array_iu( COUNT crate, INT start_chan, INT chans_per_slot,
                          GENERIC_LIST *slot_list, GENERIC_LIST *board_list,  INT step=1 )
    {
    GENERIC_LIST *lcl_bd;
    GENERIC_LIST *slot;
    IU_DATA *sum        = (IU_DATA *)NULL;
    IU_DATA *ret        = (IU_DATA *)NULL;
    CONFIG_BOARD *board = (CONFIG_BOARD *)NULL;
    INT chan, chan_ctr;          
    INT   s; /* slot iterator */
    RANGE *slot_ref = (RANGE *)NULL;
    
    if( crate >= 0 )
        {
        /* First, reverse the list order.  Lists currently work like a stack (LIFO).
         * We need it here to word like a queue (FIFO).  Reversing the list will do this.
         */
        slot = create_reversed_list(slot_list);
        chan = start_chan;

        /* Clean up the slot list as we loop.  Do not delete the data, though */
        for(; (slot != NULL) ; slot = list_del(slot) )
            {
            slot_ref = (RANGE *) list_data( slot );

            /* For each slot range, increment the channel and see if the board is present */
            for ( s = range_begin(slot_ref); s <= range_end( slot_ref ); s++)
                {
                for( lcl_bd = board_list; lcl_bd != NULL; lcl_bd = lcl_bd->next )
                    {
                    /* For every crate-slot-board, check the board database. */
                    board =(CONFIG_BOARD *)list_data( lcl_bd );
                    ret = bdb_query( crate, s, *board);
                    if (ret)  break;
                    }   

                /* If we found a board in the crate/slot, then we add it.  Othewise, we still
                 * need to increment per slot even if no board was found to keep chan in sync 
                 */
                if (ret)
                    {
                    for (chan_ctr = 0; chan_ctr < chans_per_slot; chan_ctr++)
                        {
                        iudata_add_single_channel( ret, (WORD)chan );
                        chan += step;
                        }
                    if (! sum)  sum = iudata_create("HW_ARRAY_result");
                    iudata_op(sum, UNION, ret, sum);
                    iudata_destroy(ret);
                    }
                else  chan += (step * chans_per_slot);
                  
                }       /* end for s ... */
            }       /* end for slot ... */

        }       /* end if */
    return sum;
    }


#endif /* #ifndef RULES_COMPILER */
#line 879 "inv_conf_rules.tab.cpp"

#if YYDEBUG
#include <stdio.h>	/* needed for printf */
#endif

#include <stdlib.h>	/* needed for malloc, etc */
#include <string.h>	/* needed for memset */

/* allocate initial stack or double stack size, up to YYMAXDEPTH */
static int yygrowstack(YYSTACKDATA *data)
{
    int i;
    unsigned newsize;
    YYINT *newss;
    YYSTYPE *newvs;

    if ((newsize = data->stacksize) == 0)
        newsize = YYINITSTACKSIZE;
    else if (newsize >= YYMAXDEPTH)
        return YYENOMEM;
    else if ((newsize *= 2) > YYMAXDEPTH)
        newsize = YYMAXDEPTH;

    i = (int) (data->s_mark - data->s_base);
    newss = (YYINT *)realloc(data->s_base, newsize * sizeof(*newss));
    if (newss == 0)
        return YYENOMEM;

    data->s_base = newss;
    data->s_mark = newss + i;

    newvs = (YYSTYPE *)realloc(data->l_base, newsize * sizeof(*newvs));
    if (newvs == 0)
        return YYENOMEM;

    data->l_base = newvs;
    data->l_mark = newvs + i;

    data->stacksize = newsize;
    data->s_last = data->s_base + newsize - 1;
    return 0;
}

#if YYPURE || defined(YY_NO_LEAKS)
static void yyfreestack(YYSTACKDATA *data)
{
    free(data->s_base);
    free(data->l_base);
    memset(data, 0, sizeof(*data));
}
#else
#define yyfreestack(data) /* nothing */
#endif

#define YYABORT  goto yyabort
#define YYREJECT goto yyabort
#define YYACCEPT goto yyaccept
#define YYERROR  goto yyerrlab

int
YYPARSE_DECL()
{
    int yym, yyn, yystate;
#if YYDEBUG
    const char *yys;

    if ((yys = getenv("YYDEBUG")) != 0)
    {
        yyn = *yys;
        if (yyn >= '0' && yyn <= '9')
            yydebug = yyn - '0';
    }
#endif

    yym = 0;
    yyn = 0;
    yynerrs = 0;
    yyerrflag = 0;
    yychar = YYEMPTY;
    yystate = 0;

#if YYPURE
    memset(&yystack, 0, sizeof(yystack));
#endif

    if (yystack.s_base == NULL && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
    yystack.s_mark = yystack.s_base;
    yystack.l_mark = yystack.l_base;
    yystate = 0;
    *yystack.s_mark = 0;

yyloop:
    if ((yyn = yydefred[yystate]) != 0) goto yyreduce;
    if (yychar < 0)
    {
        yychar = YYLEX;
        if (yychar < 0) yychar = YYEOF;
#if YYDEBUG
        if (yydebug)
        {
            if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
            printf("%sdebug: state %d, reading %d (%s)\n",
                    YYPREFIX, yystate, yychar, yys);
        }
#endif
    }
    if (((yyn = yysindex[yystate]) != 0) && (yyn += yychar) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yychar)
    {
#if YYDEBUG
        if (yydebug)
            printf("%sdebug: state %d, shifting to state %d\n",
                    YYPREFIX, yystate, yytable[yyn]);
#endif
        if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
        yystate = yytable[yyn];
        *++yystack.s_mark = yytable[yyn];
        *++yystack.l_mark = yylval;
        yychar = YYEMPTY;
        if (yyerrflag > 0)  --yyerrflag;
        goto yyloop;
    }
    if (((yyn = yyrindex[yystate]) != 0) && (yyn += yychar) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yychar)
    {
        yyn = yytable[yyn];
        goto yyreduce;
    }
    if (yyerrflag != 0) goto yyinrecovery;

    YYERROR_CALL("syntax error");

    goto yyerrlab; /* redundant goto avoids 'unused label' warning */
yyerrlab:
    ++yynerrs;

yyinrecovery:
    if (yyerrflag < 3)
    {
        yyerrflag = 3;
        for (;;)
        {
            if (((yyn = yysindex[*yystack.s_mark]) != 0) && (yyn += YYERRCODE) >= 0 &&
                    yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) YYERRCODE)
            {
#if YYDEBUG
                if (yydebug)
                    printf("%sdebug: state %d, error recovery shifting\
 to state %d\n", YYPREFIX, *yystack.s_mark, yytable[yyn]);
#endif
                if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
                yystate = yytable[yyn];
                *++yystack.s_mark = yytable[yyn];
                *++yystack.l_mark = yylval;
                goto yyloop;
            }
            else
            {
#if YYDEBUG
                if (yydebug)
                    printf("%sdebug: error recovery discarding state %d\n",
                            YYPREFIX, *yystack.s_mark);
#endif
                if (yystack.s_mark <= yystack.s_base) goto yyabort;
                --yystack.s_mark;
                --yystack.l_mark;
            }
        }
    }
    else
    {
        if (yychar == YYEOF) goto yyabort;
#if YYDEBUG
        if (yydebug)
        {
            if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
            printf("%sdebug: state %d, error recovery discards token %d (%s)\n",
                    YYPREFIX, yystate, yychar, yys);
        }
#endif
        yychar = YYEMPTY;
        goto yyloop;
    }

yyreduce:
#if YYDEBUG
    if (yydebug)
        printf("%sdebug: state %d, reducing by rule %d (%s)\n",
                YYPREFIX, yystate, yyn, yyrule[yyn]);
#endif
    yym = yylen[yyn];
    if (yym > 0)
        yyval = yystack.l_mark[1-yym];
    else
        memset(&yyval, 0, sizeof yyval);

    switch (yyn)
    {
case 3:
#line 157 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                if ( scratch_iudb )
                    {
                    iudb_free( scratch_iudb );
                    scratch_iudb = NULL;
                    }
                scratch_iudb = iudb_create();
#endif /* #ifndef RULES_COMPILER */
                }
break;
case 14:
#line 198 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    if ( ! yystack.l_mark[-1].integer )
                        false_condition = TRUE; /*set false condition, yylex will ignore everything until else or endif*/
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 15:
#line 208 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                   if (false_condition)
                       false_condition = FALSE; /*end of false condition*/
#endif /* #ifndef RULES_COMPILER */
                   }
break;
case 16:
#line 218 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                   if (!false_condition)
                       false_condition = TRUE;
                   else
                       false_condition = FALSE;
#endif /* #ifndef RULES_COMPILER */
                   }
break;
case 17:
#line 233 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    conf_iudb_del( yystack.l_mark[-2].dbinfo );
                    
                    if( yystack.l_mark[0].iu )
                        {
                        conf_iudb_add( yystack.l_mark[-2].dbinfo, yystack.l_mark[0].iu );
                        iudata_destroy( yystack.l_mark[0].iu );
                        }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 18:
#line 245 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    if( yystack.l_mark[0].iu )
                        {
                        conf_iudb_add( yystack.l_mark[-3].dbinfo, yystack.l_mark[0].iu );
                        iudata_destroy( yystack.l_mark[0].iu );
                        }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 19:
#line 258 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.dbinfo.database = scratch_iudb;
                    yyval.dbinfo.all = NO;
                    yyval.dbinfo.name = yystack.l_mark[0].string;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 20:
#line 266 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    if (yystack.l_mark[-1].integer == 1)
                        yyval.dbinfo.database = get_iu_database( );
                    else
                        yyval.dbinfo.database = NULL; /*hard coded for head 1*/
                    yyval.dbinfo.all = NO;
                    yyval.dbinfo.name = yystack.l_mark[0].string;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 21:
#line 277 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.dbinfo.database = NULL;
                    yyval.dbinfo.all = YES;
                    yyval.dbinfo.name = yystack.l_mark[0].string;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 22:
#line 287 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    msg("SPEC START: %s", yystack.l_mark[0].dbinfo);
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 23:
#line 299 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* iu_ref only appears on the right hand side of the
                     * equation.  Lookup the IU in the appropriate databases
                     */
                    yyval.dbinfo.name = yystack.l_mark[0].string;
                    yyval.dbinfo.all = YES;
                    yyval.dbinfo.database = NULL;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 24:
#line 310 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* When you reference an IU, you can say which
                     * head the IU must exist on.  Remember that this
                     * is considered part of the name, so casting the
                     * object occurs outside of this.
                     * For example:
                     *  Instead of:       [1..4] ipg [1]
                     *  Use:              [1..4] HEAD 1 ipg [1]
                     * (Of course, in this example, ipg is not a per-head
                     * resource )
                     */
                    if (yystack.l_mark[-1].integer == 1)
                        yyval.dbinfo.database = get_iu_database( );
                    else
                        yyval.dbinfo.database = NULL; /*hard coded for head 1 only*/
                    yyval.dbinfo.name = yystack.l_mark[0].string;
                    yyval.dbinfo.all = NO;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 25:
#line 336 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* If we found the IU, then create a copy of it.
                     * we work with copies since it simplifies the
                     * processing of logical expressions (we destroy
                     * both operators after the operation is complete)
                     */
                    yyval.iu = conf_iudb_search( yystack.l_mark[0].dbinfo );
                    
                    if( yyval.iu )
                        {
                        yyval.iu = iudata_copy(yyval.iu);
                        }

                    msg("%sIU '%s' referenced%s.", SPEC_INDENT,
                        yystack.l_mark[0].dbinfo.name,
                        (yyval.iu)
                        ? (cs_last(iudata_get_channels(yyval.iu)))
                        ? ""
                        : " (empty)"
                        : " (undefined)"
                        );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 26:
#line 363 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (conf_iudb_search( yystack.l_mark[0].dbinfo ) != NULL);
#endif
                    }
break;
case 27:
#line 369 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (conf_iudb_search( yystack.l_mark[0].dbinfo ) == NULL);
#endif
                    }
break;
case 28:
#line 375 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (yystack.l_mark[-2].integer && (conf_iudb_search( yystack.l_mark[0].dbinfo ) != NULL));
#endif
                    }
break;
case 29:
#line 381 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (yystack.l_mark[-3].integer && (conf_iudb_search( yystack.l_mark[0].dbinfo ) == NULL));
#endif
                    }
break;
case 30:
#line 387 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (yystack.l_mark[-2].integer || (conf_iudb_search( yystack.l_mark[0].dbinfo ) != NULL));
#endif
                    }
break;
case 31:
#line 393 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = (yystack.l_mark[-3].integer || (conf_iudb_search( yystack.l_mark[0].dbinfo ) == NULL));
#endif
                    }
break;
case 32:
#line 400 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    msg("SPEC END: %s",
                        (yystack.l_mark[0].iu)
                        ? (cs_last(iudata_get_channels(yystack.l_mark[0].iu)))
                        ? "EXISTS"
                        : "EXISTS(empty)"
                        : "DOES NOT EXIST" );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 33:
#line 415 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.chanset = yystack.l_mark[-1].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 34:
#line 421 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    cs_op( yystack.l_mark[-3].chanset, OR, yystack.l_mark[-1].chanset, yystack.l_mark[-3].chanset );
                    cs_destroy( yystack.l_mark[-1].chanset );
                    yyval.chanset = yystack.l_mark[-3].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 35:
#line 429 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.chanset = yystack.l_mark[-1].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 36:
#line 435 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.chanset = cs_create(YES);
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 37:
#line 441 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      yyval.chanset = yystack.l_mark[-1].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 38:
#line 447 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      CHAN_SET *cs;

                      cs = cs_create (NO);
                      cs_copy (cs, iudata_get_channels (yystack.l_mark[-1].iu));
                      if (yystack.l_mark[-1].iu)
                          iudata_destroy (yystack.l_mark[-1].iu);
                      yyval.chanset = cs;                      
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 40:
#line 465 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    cs_op(yystack.l_mark[-2].chanset, OR, yystack.l_mark[0].chanset, yystack.l_mark[-2].chanset );
                    cs_destroy( yystack.l_mark[0].chanset );
                    yyval.chanset = yystack.l_mark[-2].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 41:
#line 476 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    INT y;
                    
                    yyval.chanset = cs_create(YES);
                    for(y=yystack.l_mark[-1].integer - 1; y > 0; y-- )
                        cs_clear( yyval.chanset, y );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 42:
#line 489 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.chanset = cs_create(NO);
                    cs_set(yyval.chanset, yystack.l_mark[0].integer );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 43:
#line 496 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    INT y;
                    
                    yyval.chanset = cs_create(NO);
                    for(y=yystack.l_mark[-3].integer; y <= yystack.l_mark[0].integer; y++ )
                        cs_set(yyval.chanset, y );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 45:
#line 511 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = yystack.l_mark[-2].integer + yystack.l_mark[0].integer;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 47:
#line 524 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = iudata_next_channel(yystack.l_mark[-1].iu);
                    if(yystack.l_mark[-1].iu) iudata_destroy( yystack.l_mark[-1].iu );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 48:
#line 531 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.integer = yystack.l_mark[-1].integer;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 50:
#line 543 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* The checking of the operands speeds things up a bit*/
                    /* INTERSECT requires both operands. */
                    if( yystack.l_mark[-2].iu && yystack.l_mark[0].iu )
                        {
                        IU_DATA *new_guy = iudata_create("INTERSECT_operation_result");
                        iudata_op( yystack.l_mark[-2].iu, INTERSECT, yystack.l_mark[0].iu, new_guy );
                        iudata_destroy( yystack.l_mark[-2].iu );
                        iudata_destroy( yystack.l_mark[0].iu );
                        yyval.iu = new_guy;
                        }
                    else if( yystack.l_mark[-2].iu || yystack.l_mark[0].iu )
                        {
                        /* We *should* just send back a NULL pointer, but
                         * we don't because what boards get used where is
                         * important information
                         */
                        IU_DATA *new_guy = iudata_create("INTERSECT_operation_result");
                        iudata_op( (yystack.l_mark[-2].iu)? yystack.l_mark[-2].iu : yystack.l_mark[0].iu, INTERSECT,
                                   new_guy, new_guy );
                        iudata_destroy( (yystack.l_mark[-2].iu)? yystack.l_mark[-2].iu : yystack.l_mark[0].iu );

                        yyval.iu = new_guy;
                        }
                    else
                        yyval.iu = NULL;

                    msg("%sOPERATION: INTERSECT: '%s' %s", SPEC_INDENT,
                        (yyval.iu) ? iudata_get_name(yyval.iu) : "<null>",
                        (yyval.iu)
                        ? ( cs_last(iudata_get_channels(yyval.iu)) )
                        ? "YES"
                        : "NO(empty)"
                        : "NO(null)" );

#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 51:
#line 582 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* UNION requires one operand */
                    if( yystack.l_mark[-2].iu && yystack.l_mark[0].iu )  /* If we've got both, do a real union */
                        {
                        IU_DATA *new_guy = iudata_create("UNION_operation_result");
                        iudata_op( yystack.l_mark[-2].iu, UNION, yystack.l_mark[0].iu, new_guy );
                        iudata_destroy( yystack.l_mark[-2].iu );
                        iudata_destroy( yystack.l_mark[0].iu );
                        yyval.iu = new_guy;
                        }
                    /* If we don't have both, then we can do an optimization
                     * and just return one of the operands.
                     */
                    else if( yystack.l_mark[-2].iu )
                        {
                        yyval.iu = yystack.l_mark[-2].iu;
                        }
                    else if( yystack.l_mark[0].iu )
                        {
                        yyval.iu = yystack.l_mark[0].iu;
                        }
                    else /* We don't have anything! */
                        yyval.iu = NULL;

                    msg("%sOPERATION: UNION    : '%s' %s", SPEC_INDENT,
                        (yyval.iu) ? iudata_get_name(yyval.iu) : "<null>",
                        (yyval.iu)
                        ? ( cs_last(iudata_get_channels(yyval.iu)) )
                        ? "YES"
                        : "NO(empty)"
                        : "NO(null)" );

#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 52:
#line 618 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* EITHER_OR requires at least one operand */
                    /* However, if both operands have complete channels,
                     * an error occurs in iudata_op()
                     */
                    if( yystack.l_mark[-2].iu && yystack.l_mark[0].iu )
                        {
                        IU_DATA *new_guy =
                            iudata_create("EITHER_OR_operation_result");
                        iudata_op( yystack.l_mark[-2].iu, EITHER_OR, yystack.l_mark[0].iu, new_guy );
                        iudata_destroy( yystack.l_mark[-2].iu );
                        iudata_destroy( yystack.l_mark[0].iu );
                        yyval.iu = new_guy;
                        }
                    else if( yystack.l_mark[-2].iu )
                        {
                        yyval.iu = yystack.l_mark[-2].iu;
                        }
                    else if( yystack.l_mark[0].iu )
                        {
                        yyval.iu = yystack.l_mark[0].iu;
                        }
                    else
                        yyval.iu = NULL;

                    msg("%sOPERATION: EITHER/OR: '%s' %s", SPEC_INDENT,
                        (yyval.iu) ? iudata_get_name(yyval.iu) : "<null>",
                        (yyval.iu)
                        ? ( cs_last(iudata_get_channels(yyval.iu)) )
                        ? "YES"
                        : "NO(empty)"
                        : "NO(null)" );

#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 53:
#line 657 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    const char *name = (yystack.l_mark[0].iu) ? iudata_get_name(yystack.l_mark[0].iu) : "<null>";
                    TEXT *wasthere = (yystack.l_mark[0].iu)
                        ? ( cs_last(iudata_get_channels(yystack.l_mark[0].iu)) )
                        ? (TEXT*)"YES"
                        : (TEXT*)"NO(empty)"
                        : (TEXT*)"NO(null)";
                    
                    msg("%sOPERAND  : '%s' %s", SPEC_INDENT,
                        name, wasthere );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 55:
#line 683 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* Make sure that $1 has channels $2 */
                    if( yystack.l_mark[-1].iu )
                        {
                        CHAN_SET *cs = iudata_get_channels( yystack.l_mark[-1].iu );
                        cs_op( cs, AND, yystack.l_mark[0].chanset, cs );
                        cs_destroy( yystack.l_mark[0].chanset );
                        yyval.iu = yystack.l_mark[-1].iu;
                        }
                    else
                        {
                        cs_destroy( yystack.l_mark[0].chanset );
                        yyval.iu = NULL;
                        }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 57:
#line 702 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.iu = yystack.l_mark[-1].iu;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 58:
#line 708 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* This is a <cast> operation. */
                    /* If the <operand> has at least one
                     * channel complete, then assign the
                     * new <channel_range>.  Otherwise,
                     * do nothing.
                     */
                    if( yystack.l_mark[0].iu )
                        {
                        if( cs_last( iudata_get_channels( yystack.l_mark[0].iu ) ) )
                            iudata_set_channels( yystack.l_mark[0].iu, yystack.l_mark[-1].chanset );
                        cs_destroy( yystack.l_mark[-1].chanset );
                        yyval.iu = yystack.l_mark[0].iu;
                        }
                    else
                        {
                        cs_destroy( yystack.l_mark[-1].chanset );
                        yyval.iu = NULL;
                        }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 59:
#line 731 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      IU_DATA *ret;

                      if (yystack.l_mark[0].chanset)
                      {
                        ret = iudata_create ("QUERY_CHANNEL_SET");
                        iudata_set_channels (ret, yystack.l_mark[0].chanset);
                        cs_destroy (yystack.l_mark[0].chanset);
                      }
                      else
                      {
                        ret = NULL;
                      }

                      yyval.iu = ret;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 60:
#line 752 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* By default, all chan_set's are empty.
                     * For hardware (by default) they are all full
                     */
                    if( yystack.l_mark[0].iu )
                        {
                        CHAN_SET *cs = cs_create(YES);
                        iudata_set_channels( yystack.l_mark[0].iu, cs);
                        cs_destroy( cs );
                        }

                    yyval.iu = yystack.l_mark[0].iu;
                    msg("%sHardware Component %s.", SPEC_INDENT,
                        (yyval.iu) ? "found" : "not found" );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 61:
#line 770 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    IU_DATA *ret       = (IU_DATA *)NULL;
                    GENERIC_LIST *slot = (GENERIC_LIST *)NULL;
                    RANGE *slot_ref    = (RANGE *)NULL;
                    GENERIC_LIST *board     = (GENERIC_LIST *)NULL;

                    /* A negative crate value implies that the spec called
                     * a reference to another IU_DATA that does not exist.
                     * So we can skip the whole logic
                     */
                    if( yystack.l_mark[-11].integer >= 0 ) ret  = get_hw_array_iu( yystack.l_mark[-11].integer, yystack.l_mark[-9].integer, yystack.l_mark[-7].integer, yystack.l_mark[-5].list, yystack.l_mark[-3].list, yystack.l_mark[-1].integer );
                    yyval.iu = ret;

                        /* Clean up memory in all cases: the slot list fist */
                    for(slot = yystack.l_mark[-5].list; slot != NULL; slot = list_del( slot ) )
                        range_del( list_data(slot) );

                    /* No matter what, destroy the list of boards */
                    for( board = yystack.l_mark[-3].list; board != NULL; board = list_del( board ) )
                        config_board_destroy( (CONFIG_BOARD *)list_data( board ) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 62:
#line 794 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    IU_DATA *ret       = (IU_DATA *)NULL;
                    GENERIC_LIST *slot = (GENERIC_LIST *)NULL;
                    RANGE *slot_ref    = (RANGE *)NULL;
                    GENERIC_LIST *board     = (GENERIC_LIST *)NULL;

                    /* A negative crate value implies that the spec called
                     * a reference to another IU_DATA that does not exist.
                     * So we can skip the whole logic
                     */
                    if( yystack.l_mark[-9].integer >= 0 )  ret = get_hw_array_iu( yystack.l_mark[-9].integer, yystack.l_mark[-7].integer, yystack.l_mark[-5].integer, yystack.l_mark[-3].list, yystack.l_mark[-1].list );
                    yyval.iu = ret;

                        /* Clean up memory in all cases: the slot list fist */
                    for(slot = yystack.l_mark[-3].list; slot != NULL; slot = list_del( slot ) )
                        range_del( list_data(slot) );
                    
                    /* No matter what, destroy the list of boards */
                    for( board = yystack.l_mark[-1].list; board != NULL; board = list_del( board ) )
                        config_board_destroy( (CONFIG_BOARD *)list_data( board ) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 63:
#line 823 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    INT     slot; 
                    IU_DATA *ret            = (IU_DATA *)NULL;
                    GENERIC_LIST *board     = (GENERIC_LIST *)NULL;
                    CONFIG_BOARD *board_ref = (CONFIG_BOARD *)NULL;

                    /* A negative crate value implies that the spec called
                     * a reference to another IU_DATA that does not exist.
                     * So we can skip the whole logic
                     */
                    if( yystack.l_mark[-5].integer >= 0 )
                        {
                        slot = slot_from_crate_instance_board( yystack.l_mark[-5].integer,   yystack.l_mark[-3].integer,   yystack.l_mark[-1].list  );
                        if (0 != slot)        
                            {
                            /* For the slot, check every board */
                            for( board = yystack.l_mark[-1].list; board != NULL; board= list_next(board) )
                                {
                                board_ref =(CONFIG_BOARD *)list_data( board );
                                ret = bdb_query( yystack.l_mark[-5].integer, slot, *board_ref );
                                if (ret != NULL)  break;
                                }
                            }
                        }
                    yyval.iu = ret;

                     /* No matter what, destroy the list of boards */
                    for( board = yystack.l_mark[-1].list; board != NULL; board = list_del( board ) )
                        config_board_destroy( (CONFIG_BOARD *)list_data( board ) );

#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 64:
#line 857 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* This next section of code is perhaps unduly complex.
                     * Rework it later.
                     * Have to check every combination of crate-slot-board.
                     * slot/board may have multiple values, crate is only
                     * a single value.
                     *
                     * Note: we'll take use of the #if-#else-#endif to conditionally
                     * query the board database - yux (new process model)
                     */
                    
                    GENERIC_LIST *slot, *board;
                    RANGE *slot_ref;
                    CONFIG_BOARD *board_ref;
                    IU_DATA *ret = (IU_DATA *)NULL;

                    /* Keep purify happy */
                    board_ref = NULL;
                    slot_ref  = NULL;
                    slot      = NULL;
                    board     = NULL;
  
                    /* A negative crate value implies that the spec called
                     * a reference to another IU_DATA that does not exist.
                     * So we can skip the whole logic
                     */
                    if( yystack.l_mark[-5].integer < 0 )
                        {
                        yyval.iu = NULL;
                        }
                    else
                        {
                        /* So we've got a valid crate number.
                         * Now check every slot..
                         */
                        for(slot = yystack.l_mark[-3].list; (slot != NULL) && ( ! ret );
                            slot = list_next(slot) )
                            {
                            slot_ref = (RANGE *) list_data( slot );

                            /* For every slot, check every board */
                            for( board = yystack.l_mark[-1].list;
                                 board != NULL;
                                 board= list_next(board) )
                                {
                                INT s; /* slot iterator */

                                board_ref =(CONFIG_BOARD *)list_data( board );

                                for( s = range_begin(slot_ref);
                                     (s <= range_end( slot_ref )) && (! ret );
                                     s++)
                                    {
                                    /* For every crate-slot-board, check
                                     * the board database.
                                     */
                                    ret = bdb_query( yystack.l_mark[-5].integer, s, *board_ref);
                                    }
                                }
                            }
                        }

                    /* This value could be NULL (an acceptable value, but
                     * something to be aware of)
                     */
                    yyval.iu = ret;

                        /* Clean up memory in all cases: the slot list fist */
                    for(slot = yystack.l_mark[-3].list; slot != NULL; slot = list_del( slot ) )
                        range_del( list_data(slot) );
                    
                    /* No matter what, destroy the list of boards */
                    for( board = yystack.l_mark[-1].list;
                         board != NULL; board = list_del( board ) )
                        config_board_destroy( (CONFIG_BOARD *)
                                              list_data( board ) );


#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 65:
#line 941 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* In this case, the 'board' is a list with one element.
                     */
                    if (yystack.l_mark[0].board)
                        yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[0].board);
                    else
                        yyval.list = NULL;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 66:
#line 952 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = yystack.l_mark[-1].list;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 67:
#line 960 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    if (yystack.l_mark[0].board)
                        yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[0].board );
                    else
                        yyval.list = NULL;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 68:
#line 969 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    if (yystack.l_mark[0].board)
                        yyval.list = list_add( yystack.l_mark[-2].list, yystack.l_mark[0].board );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 69:
#line 978 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* Rev and var are lists of RANGE's and are
                     * now kept track of by members of $$
                     */
                    yyval.board = config_board_create_query(yystack.l_mark[-4].string, yystack.l_mark[0].list, yystack.l_mark[-2].list);
                    /* $3 and $5 are nonexistant at this point */
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 71:
#line 994 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, range_new(0,RANGE_MAX) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 72:
#line 1000 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = yystack.l_mark[-1].list;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 73:
#line 1006 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( yystack.l_mark[-3].list, yystack.l_mark[-1].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 74:
#line 1012 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[-1].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 75:
#line 1021 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[-1].integer, RANGE_MAX );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 76:
#line 1029 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[0].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 77:
#line 1035 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( yystack.l_mark[-2].list, yystack.l_mark[0].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 78:
#line 1043 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[0].integer, yystack.l_mark[0].integer );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 79:
#line 1049 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[-3].integer, yystack.l_mark[0].integer );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 82:
#line 1061 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[0].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 83:
#line 1067 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( yystack.l_mark[-2].list, yystack.l_mark[0].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 84:
#line 1075 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[0].integer, yystack.l_mark[0].integer );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 85:
#line 1081 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[-3].integer, yystack.l_mark[0].integer );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 86:
#line 1089 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.range = range_new( yystack.l_mark[-1].integer, RANGE_MAX );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 88:
#line 1100 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL,
                                   range_new( 0, RANGE_MAX) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 89:
#line 1107 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL,
                                   range_new( yystack.l_mark[0].integer, yystack.l_mark[0].integer ) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 90:
#line 1114 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = yystack.l_mark[-1].list;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 91:
#line 1120 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( yystack.l_mark[-3].list, yystack.l_mark[-1].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 92:
#line 1126 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, yystack.l_mark[-1].range );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 93:
#line 1134 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    /* The crate is a reference to another IU.
                     * The IU has already been looked up.  If it
                     * exists, find out what the crate used by the
                     * last board in it's list is.
                     * According to the specification, referencing another
                     * IU for the crate should only be done on IU's that
                     * were created directly from a board database query.
                     * This is because if the referenced IU is the result
                     * of a logical operation, then it might have a number
                     * of boards in it's list, and there it would be
                     * very hard for the writer of the rules to know which
                     * board would eventually be examined.
                     */
                  
                    if( yystack.l_mark[0].iu )
                        {
                        GENERIC_LIST *i;
                        IU_DATA_BOARD *b;
                    
                        yyval.integer = -1;
                        for( i = iudata_get_boards( yystack.l_mark[0].iu ); i != NULL;
                             i = list_next( i ) )
                            {
                            b = (IU_DATA_BOARD *) list_data( i );
                            /* Crate info is stored in the board database */
                            yyval.integer = bdb_crateof( iudata_board_get_board( b ) );
	                    /* we should break out after get the first one? */
                            if (yyval.integer >= 0)
                                break;
                            }
                        iudata_destroy( yystack.l_mark[0].iu );
                        }
                    else
                        yyval.integer = -1;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 95:
#line 1177 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = list_add( (GENERIC_LIST *) NULL, range_new( yystack.l_mark[0].integer, yystack.l_mark[0].integer ) );
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 96:
#line 1183 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                    yyval.list = yystack.l_mark[-1].list;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 98:
#line 1194 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      yyval.chanset = yystack.l_mark[0].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 99:
#line 1200 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      yyval.chanset = yystack.l_mark[0].chanset;
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 100:
#line 1208 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      /* is it a valid crate?  */
                      if(yystack.l_mark[-3].integer >= 0)
                      {
                        /* check which channels are associated to this slot */
                        yyval.chanset = tm_channels (yystack.l_mark[-3].integer, yystack.l_mark[-1].integer);
                      }
                      else
                      {
                        yyval.chanset = (CHAN_SET *) NULL;
                      }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
case 101:
#line 1225 "inv_conf_rules.y"
	{
#ifndef RULES_COMPILER
                      /* is it a valid crate?  */
                      if(yystack.l_mark[-3].integer >= 0)
                      {
                        /* check which channels are associated to this crate */
                        yyval.chanset = crate_channels (yystack.l_mark[-3].integer, yystack.l_mark[-1].string);
                      }
                      else
                      {
                        yyval.chanset = (CHAN_SET *) NULL;
                      }
#endif /* #ifndef RULES_COMPILER */
                    }
break;
#line 2149 "inv_conf_rules.tab.cpp"
    }
    yystack.s_mark -= yym;
    yystate = *yystack.s_mark;
    yystack.l_mark -= yym;
    yym = yylhs[yyn];
    if (yystate == 0 && yym == 0)
    {
#if YYDEBUG
        if (yydebug)
            printf("%sdebug: after reduction, shifting from state 0 to\
 state %d\n", YYPREFIX, YYFINAL);
#endif
        yystate = YYFINAL;
        *++yystack.s_mark = YYFINAL;
        *++yystack.l_mark = yyval;
        if (yychar < 0)
        {
            yychar = YYLEX;
            if (yychar < 0) yychar = YYEOF;
#if YYDEBUG
            if (yydebug)
            {
                if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
                printf("%sdebug: state %d, reading %d (%s)\n",
                        YYPREFIX, YYFINAL, yychar, yys);
            }
#endif
        }
        if (yychar == YYEOF) goto yyaccept;
        goto yyloop;
    }
    if (((yyn = yygindex[yym]) != 0) && (yyn += yystate) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yystate)
        yystate = yytable[yyn];
    else
        yystate = yydgoto[yym];
#if YYDEBUG
    if (yydebug)
        printf("%sdebug: after reduction, shifting from state %d \
to state %d\n", YYPREFIX, *yystack.s_mark, yystate);
#endif
    if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
    *++yystack.s_mark = (YYINT) yystate;
    *++yystack.l_mark = yyval;
    goto yyloop;

yyoverflow:
    YYERROR_CALL("yacc stack overflow");

yyabort:
    yyfreestack(&yystack);
    return (1);

yyaccept:
    yyfreestack(&yystack);
    return (0);
}
