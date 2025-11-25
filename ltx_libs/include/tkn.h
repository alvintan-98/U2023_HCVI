/*  tkn.h     -       Types for the new generic tokenizing package 
** 
**  Copyright 1986 - 1995, LTX Corporation, Westwood, MA
**
** Revision History:
**
**  02-04-19    phud    Removed ALIGN_WORD/ALIGN_BYTE from structure defs.
**  02-04-11    phud    Removed ALIGN_WORD macros from TKN_LINE
**  99-11-16    yux     Remove tkn_same, it's private to tkn.c now
**  96-03-04    sherryl spr 8388 - backed out nonny's change which caused dplot to
**                          crash, note - now dplot leaks in tkn, but it does not crash
**  95-11-03    nonny   spr6991 - added tkn_clear_delims
**  01-30-95    bkd     Removed ALIGN_WORDs from TKN_DEF structure.  See
**                          further comments there.
**  08-29-94    bkd     Added ALIGN_WORD (BYTE) to structures.
**  03-29-94    sherryl Changed prototype of tkn_need_1of.
**  02-04-94    JEC     Removed #ifndef APOLLO_TARGET around va_list declarations.
**                      Added #include <stdarg.h>
**  02-03-94    JEC     Added #ifndef APOLLO_TARGET around va_list declarations.
**  12-01-93    sherryl SPR 4759 - changed size of string in TKN_VAL to MAX_LINE_SIZE.
**  06-03-93    dmax    Added tkn_v_add_options, and tkn_v_set_options, in
**                          order to use va_lists. Prototype for parse_args
**                          has also been changed.
**  01-28-93    jfs     Ported to HPUX; removed all non-ANSI stuff.
**  04-06-92    Ken     Changed line size from 256 to MAX_LINE_SIZE in TKN_LINE
**  11-13-91    FLB     Changed PROC_PTR to TKN_ARG_P_PTR and to accept a (BYTE *) 
**                          argument since that is what the  TKN_ARG struct says it 
**                          will be passed.
**                      Added TKN_OPT_P_PTR & TKN_ERR_FCT_PTR and their usages to 
**                          eliminate prototyping problems.
**  11-05-91    sherryl changed tkn_set_errors to take a  'TEXT *(*errors)( COUNT )'
**                          instead of a 'TEXT *(*errors)()' . Hopefully this is the
**                          way it is called everywhere, since in the routine that uses
**                          this information (tkn_error_str) a COUNT is passed.  JFS
**                          suggested seeing him if you have problems with this.
**  09-18-91    FLB     Moved union ARGPTR from tkn.c to here to allow the prototype
**                          for routine parse_arg.
**  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
**                          properly import functinos otherwise.
**  02-05-91    Ruth    - modified for ansi and c++
**  11-16-88    JRH     - added tkn_set_line_tok ()
**  07-11-88    Dick    - added TKN_DEF_NO_LINE
**  06-29-88    Dick    - added 'freed' booleans to free list records
**  06-27-88    Dick    - added IMPORT tkn_need_num (), tkn_need_num_wmsg ()
**  06-06-88    Dale    - added tkn_set_line_argv ()
**  05-09-88    Dick    - added tkn_add_1of (), TKN_1OF, TKN_1OF_LIST
**  05-03-88    Dick    - added IMPORTs
**  04-25-88    Dick    - added TKN_HINT, TKN_HREAL, TKN_MISSING_1OF,
**                        TKN_REPEATED_1OF
**  02-25-88    Dick    - added option parameter parsing procedure
**  02-24-88    Dick    - added TKN_STRING type
*/

#ifndef TKN_H 
#define TKN_H 

#include <setjmp.h>
#include <stdarg.h>
#include "include/token.h"
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
   
typedef VOID (*TKN_ARG_P_PTR) /* function prototype for arg parsing */
    (
    BYTE    *arg
    );
typedef VOID (*TKN_OPT_P_PTR) /* function prototype for arg parsing */
    (
    COUNT   typ,
    VOID    *opt
    );
typedef const char *(*TKN_ERR_FCT_PTR)
    (
    COUNT   errnum
    );

/* Token Types 
 */ 
#define TKN_EOL     0x0001  /* no more tokens on this line                  */
#define TKN_ID      0x0002  /* identifier                                   */
#define TKN_INT     0x0003  /* integer                                      */
#define TKN_REAL    0x0004  /* real number                                  */
#define TKN_QSTRING 0x0005  /* quoted string                                */
#define TKN_STRING  0x0007  /* Either TKN_ID or TKN_QSTRING                 */
                            /* Supported by tkn_need.., tkn_found.. only    */
                            /* Never returned by tkn_get                    */
#define TKN_COMM    0x0006  /* comment encountered - Only used internally   */
#define TKN_P_PROC  0x0008  /* For option parameter parsing procedure       */
                            /*     Mostly for Internal use                  */
#define TKN_HINT    0x0009  /* Half Integer (COUNT)                         */
                            /* For Options, never returned by tkn_get       */
#define TKN_HREAL   0x000A  /* Half Real (FLOAT)                            */
                            /* For Options, never returned by tkn_get       */
#define TKN_MAX_TYP 0x0020
 
/* Line to be tokenized */
/* NOTE: IF "TKN_LINE" STRUCTURE CHANGES, YOU MUST CHANGE "TOK_LINE" 
         STRUCTURE IN "TOKEN.H"
 */

typedef struct struct_TKN_LINE
    { 
    TEXT    str[MAX_LINE_SIZE]; /* complete line */
    TEXT    *pos              ; /* next character to look at */
    TEXT    *last_pos         ; /* position after last token */
    } TKN_LINE;             


/* Lookup table structure for keywords */ 


typedef struct struct_TKN_TAB
    { 
    const char *name;
    COUNT   typ     ;
    } TKN_TAB;


/* Tokenizing Information */ 

/*
** WARNING: 
** The err_jmp field of this structure needs to be NATURALLY aligned
** because it is passed to a system call that cannot handle unaligned
** data.  We are unable to ensure correct alignment on the sun platform
** while at the same time preserving a one-to-one matchup between the
** sun and apollo versions of this structure.  Therefore, we have removed 
** the ALIGN_WORD macros (and thus lose the sun-apollo structure 
** identicality for this structure).  Care must be taken not to make
** any assumptions about the size of this structure or the positioning
** of fields within the structure
*/
typedef struct tkn_def TKN_DEF;
struct tkn_def
    { 
    TKN_DEF     *next;            /* token info can be stacked                 */
    BOOL        is_err_jmp;       /* err_jmp initialized?                      */
    jmp_buf     err_jmp;          /* place to longjmp to on an error           */
    TKN_ERR_FCT_PTR errors;       /* user function to call to create error msg */
    const char  *white_space;     /* list of white space characters            */
    const char  *quote_chars;     /* list of quote characters                  */
    const char  *comment;         /* Comment start string                      */
    TKN_TAB     *key_tab;         /* keyword table                             */
    COUNT       keys;             /* number of keywords in key_tab             */
    TEXT        *delims[100];     /* array of delimiter characters             */
    COUNT       delim_typs[100];  /* type of each delimiter                    */
    const char  *opt_char;        /* Option character                          */
    }; 
 
/* Returned Token  */ 

typedef struct struct_TKN_VAL
    { 
    TEXT    str[MAX_LINE_SIZE] /*ALIGN_BYTE*/;  /* characters that make up the token */
    COUNT   typ /*ALIGN_WORD*/;                 /* typ of the token (see above list) */
    union /* no endian issue; type is strictly checked */
        { 
        LCOUNT  intval /*ALIGN_WORD*/;          /* integer value */
        DOUBLE  realval /*ALIGN_WORD*/;         /* real value */
        } vals; 
    } TKN_VAL;    
                  
/* Error Numbers */
 
#define TKN_ERROR               -1
#define TKN_MISSING_TOK         1
#define TKN_MISSING_TOK_WMSG    2
#define TKN_BAD_OPTION          3
#define TKN_MISSING_1OF         4
#define TKN_REPEATED_1OF        5
#define TKN_OPTION_REQUIRED     6

#define TKN_MAX_ERRS            6 

/* Possible tkn_push arguments */ 

#define TKN_DEFAULT_VALS    1       /* the new tokenizing definitions should 
                                       be set to the original defaults */ 
#define TKN_CURRENT_VALS    2       /* the new tokenizing definitions should 
                                       be set to the current value */ 
#define TKN_CUR_NO_LINE     3       /* current values, keep line the same   */
#define TKN_DEF_NO_LINE     4       /* default values, keep line the same   */
                                
/* Option structures */
              
typedef struct tkn_arg TKN_ARG;
struct tkn_arg
    { 
    TKN_ARG         *next /*ALIGN_WORD*/;
    BOOL            freed /*ALIGN_WORD*/;
    COUNT           typ /*ALIGN_WORD*/;    /* TKN_type                         */
    TEXT            *msg /*ALIGN_WORD*/;   /* w_msg string for describing typ  */
    TKN_ARG_P_PTR   p_proc /*ALIGN_WORD*/; /* Procedure to parse argument      */
    union /* no endian issue */
        {
        TEXT    *id /*ALIGN_WORD*/;        /* Where to put found arguments     */
        LCOUNT  *i /*ALIGN_WORD*/;
        COUNT   *hi /*ALIGN_WORD*/;
        DOUBLE  *real /*ALIGN_WORD*/;
        FLOAT   *hr /*ALIGN_WORD*/;
        BYTE    *ptr /*ALIGN_WORD*/;       /* Argument for p_proc              */
        } vals;
    };
             
typedef struct tkn_opt TKN_OPT;
struct tkn_opt
    {
    TKN_OPT         *next /*ALIGN_WORD*/;
    BOOL            freed /*ALIGN_WORD*/;
    TEXT            str[32] /*ALIGN_BYTE*/;     /* Option string                            */
    TEXT            alt_str[32] /*ALIGN_BYTE*/; /* Alternate Option string                  */
    BOOL            *val /*ALIGN_WORD*/;        /* Pointer to option boolean                */
    LWORD           *fval /*ALIGN_WORD*/;
    LWORD           mask /*ALIGN_WORD*/;        /* Mask bit position                        */
    BOOL            invert /*ALIGN_WORD*/;      /* Set boolean set to NO if option is found */
    TKN_OPT_P_PTR   process /*ALIGN_WORD*/;     /* Routine to process if option is found    */
    BOOL            retain /*ALIGN_WORD*/;      /* Retain boolean value if option not found */
    BOOL            save /*ALIGN_WORD*/;        /* Save option in option list               */
    TKN_ARG         *args /*ALIGN_WORD*/;       /* Linked list of option arguments          */
    };

typedef struct tkn_1of TKN_1OF;     /* TKN_1OF is for options */
struct tkn_1of
    {
    TKN_1OF     *next /*ALIGN_WORD*/;
    BOOL        freed /*ALIGN_WORD*/;
    TEXT        str[32] /*ALIGN_BYTE*/;        /* Option string                            */
    TEXT        alt_str[32] /*ALIGN_BYTE*/;    /* Alternate Option string                  */
    LWORD       val /*ALIGN_WORD*/;            /* Value associated with 1of item           */
    TKN_ARG     *args /*ALIGN_WORD*/;          /* Linked list of option arguments          */
    };

typedef struct tkn_1of_list TKN_1OF_LIST;
struct tkn_1of_list
    {
    TKN_1OF_LIST    *next /*ALIGN_WORD*/;
    BOOL            freed /*ALIGN_WORD*/;
    TKN_1OF         *oneof /*ALIGN_WORD*/;     /* List of strings                          */
    LWORD           *result /*ALIGN_WORD*/;    /* Where to put val if 1of found            */
    };

typedef union /* no endian issue */
    {        
    LWORD       *m /*ALIGN_WORD*/;
    LWORD       **l /*ALIGN_WORD*/;
    BOOL        **b /*ALIGN_WORD*/;
    LCOUNT      **i /*ALIGN_WORD*/;
    COUNT       **hi /*ALIGN_WORD*/;
    /*PROC_PTR    *p ALIGN_WORD;*/
    TKN_ARG_P_PTR *argp /*ALIGN_WORD*/;
    TKN_OPT_P_PTR *optp /*ALIGN_WORD*/;
    DOUBLE      **r /*ALIGN_WORD*/;
    FLOAT       **hr /*ALIGN_WORD*/;
    TEXT        **s /*ALIGN_WORD*/;
    } ARGPTR;
    

extern    TKN_VAL tkn_cur_tok;
extern    TEXT    tkn_err_msg[256];
extern    COUNT   tkn_err_pos;
extern    COUNT   tkn_err_num;

extern    VOID   tkn_error        (COUNT error, ...);
extern    const char *tkn_error_str(COUNT error);
extern    VOID   tkn_error_jmp    (COUNT error);
extern    COUNT  tkn_get          (void);
extern    BOOL   tkn_found        (COUNT typ);
extern    BOOL   tkn_found_id     (const char *id);
extern    VOID   tkn_need         (COUNT typ);
extern    LCOUNT tkn_need_1of     (const char *id, LCOUNT val, ...);
extern    LCOUNT tkn_int_val      (void);
extern    TEXT  *tkn_token_text   (void);
extern    TEXT  *tkn_error_text   (void);
extern    COUNT  tkn_error_num    (void);
extern    VOID   tkn_set_all      (const char* line,  jmp_buf jmp,
						   TKN_ERR_FCT_PTR err,
						   const char *space, const char *quote,
						   const char *comm,  TKN_TAB *key,
						   COUNT keys,  const char *delims,
						   ...);
extern    VOID   tkn_set_comment  (const char *comment);
extern    VOID   tkn_set_delims   (const char *delims, LCOUNT vals,
						   ...);
extern    VOID   tkn_set_errors   (TKN_ERR_FCT_PTR errors);
extern    VOID   tkn_set_key_tab  (TKN_TAB *key_tab, COUNT keys );
extern    VOID   tkn_set_line     (const char* line);
extern    TEXT  *tkn_get_line     (void);
extern    VOID   tkn_set_longjmp  (jmp_buf err_jmp);
extern    VOID   tkn_set_quote_chars(const char *quote_chars);
extern    VOID   tkn_set_white_space(const char *white_space);
extern    VOID   tkn_back         (void);
extern    VOID   tkn_push         (COUNT defs);
extern    VOID   tkn_pop          (void);
extern    COUNT  tkn_search       (TKN_TAB *tab, int hi,
						   const char *s);
extern    TEXT  *tkn_rest_line    (void);
extern    TEXT  *tkn_get_pos      (void);
extern    VOID   dump_cur_def     (void);
#ifdef  _LTX_CXX
    }
#endif          

#endif

