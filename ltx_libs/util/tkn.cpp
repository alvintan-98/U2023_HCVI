/*  tkn.c     -   New generic tokenizing package 
 * 
 *      Copyright 1986 - 1988, LTX Corporation
 */

/*          
 *  Revision History:
 *
 *  00-02-02    yux     Rewrote tkn_set_line, it's much safer noaw(otherwize we
 *                      may get PAR errors, which is disaster)
 *  99-11-16    yux     Correct the error in tkn_set_delims; change function
 *                      tkn_same to be private(only used in this file)
 *  99-09-13    yux     Add more stuff to ensure no memory leak. Because of the
 *                      original bad design, memory leak is almost inevitable.
 *  99-09-08    yux     Added function tkn_same to facilitate freeing memory
 *  96-10-08    tomb    Resolved "defined but not used" compilation
 *                      messages for "white_space_ptr", "quote_chars_ptr", and
 *                      "comment_ptr". Commented out unused variable "i" in
 *                      function "tkn_pop()".
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9374).
 *  96-03-25    shm     Fixed cygnus 95q4 compiler on solaris 2.4  warning,  
 *                      search for "95q4 warning" comment.
 *  96-03-04    sherryl spr 8388 - backed out nonny's change which caused dplot to
 *                          crash, note - now dplot leaks in tkn, but it does not crash
 *  95-11-09    nonny   spr 6991 purify dlist - add tkn_clear_delims to clear
 *                      delimiters before calling tkn_set_delims()
 *  95-11-09    sherryl SPR 6988 (purify cex) in tkn_set_delims() move call to va_arg()
 *                          to beginning of while so don't read off end of arguments
 *                      Also changed tkn_set_[white_space, quote_chars, comment] to free
 *                          any previously allocated memory to stop memory leaks.
 *  95-11-04    nonny   In is_delim() changed initialize of *char for purify
 *  95-11-01    jfs     Fixed various g++ compiler warnings for SPR 7722.
 *  17-feb-95   sherryl fixed tkn_set_all to NOT read nonexistent va_args
 *  01-feb-95   alam    restored tkn_set_all() to DSEE rev. 4, added return for NULL
 *  31-jan-95   alam    Protected vsprintf() not to pass in NULL
 *  30-jan-95   alam    Replaced FAKE_ARGS and sprintf() with vsprintf() for sparc arch.
 *  21-Sep-94   jfs     Temporarily patched tkn_search to work around the gnu
 *                         compiler's bug in initializing table; string length
 *                         of 11 bytes becomes 118!
 *  29-mar-95   sherryl Changed tkn_need_1of to use va_list instead of K&R method.
 *  27-oct-93   sherryl Changed tkn_set_delims to use "..." and va_list.
 *  07-30-93    dmax    Fixed problem where -1 < floats < 0, were not being
 *                           identified as reals.  Also added bit_set_flag.
 *                           (code surrounded by asterisks).  bit_set_flag
 *                           was part of the old util that was not (yet?)
 *                           transported into 5.0 util.
 *  07-06-93    dmax    Added lines in tkn_get which allows the tokenizer
 *                           to recognize -1 < floats < 1 without the initial
 *                           0, which was required previously. NOTE: This
 *                           causes a change in behavior, if complete 
 *                           compatibility is required remove the section of
 *                           code surrounded by asterisks in tkn_get().
 *  06-03-93    dmax    Added tkn_v_add_options, and tkn_v_add_1of, which
 *                           provide the functionality of tkn_add_options
 *                           and tkn_add_1of, using va_args.  These routines
 *                           are private so there is no interface change.
 *                           Also parse_args is now private.
 *  06-01-93    dmax    tkn_set_longjmp now copies the jmp_buf into
 *                          cur_def->err_buf using memcpy.
 *  12-17-91    FLB     Added new include ch_sets.h since the needed defs there were
 *                          moved from strlib.h.
 *  09-19-91    FLB     Moved union ARGPTR from tkn.c to here to allow the prototype
 *                          for routine parse_arg.
 *                      Changed routine tkn_search to accept a TKN_TAB rather than
 *                          a TOK_TAB (this matches doc text) and
 *                          changed routine tkn_set_line_tok to accept a TKN_LINE
 *                          rather than a TOK_LINE
 *                          because there is no difference other than the names and
 *                          this allows tkn.h to be fully independent of token.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  05-07-91    eym     Initialized globals;
 *  11-19-90    judd    Change in definition of VOID detected problem with
 *                          IMPORT of tok_str in tkn_set_delims.  Changed 
 *                          signature to return COUNT (as it should always 
 *                          have been).
 *                      Changed improper IMPORTs of tkn_need and tkn_need_wmsg
 *                          in process_option.  Should always have returned
 *                          VOID.
 *  11-16-88    JRH     Changed cur_line from a struct to a pointer to
                        a struct so token.c can use tkn.c. 
                        Added tkn_set_line_tok ().
 *  07-11-88    Dick    implemented tkn_push () values - TKN_DEFAULT_VALS,
 *                      TKN_DEF_NO_LINE
 *  06-29-88    Dick    added 'freed' booleans to free list records
 *  06-27-88    Dick    added tkn_need_num (), tkn_need_num_wmsg ()
 *  06-24-88    Dick    added arguments to option 1ofs
 *  06-23-88    Dick    added tkn_get_pos (), tkn_set_pos (), fixed half
 *                      sizes for option args
 *  06-06-88    Dale    added tkn_set_line_argv ()
 *  05-09-88    Dick    added tkn_add_1of () and support
 *                      added calloc, free routines for lists
 *  05-01-88    Dick    added tkn_get_line ()
 *  04-25-88    Dick    added tkn_need_1of (), half sizes: HINT and HREAL
 *                      to options
 *  30-Mar-88   Dick    added '[',']' (-t[ester]) syntax to option strings
 *  25-Feb-88   Dick    added option parameter parsing procedure 
 *  24-Feb-88   Dick    Added TKN_STRING to tkn_need.., tkn_found..,
 *                      Changed option :s to be TKN_STRING, 
 *                      Added :t (tag or text) to be TKN_ID
 *                      Added tkn_clear_options ();
 *  08-Feb-88   Dale    Added option (p)rocess to tkn_add_option() 
 *                      and tkn_option (); 
 *  25-Jan-88   Dale    Changed tkn_panic () to be dbg_panic ().
 *  21-Dec-87   Dale    added modifier options invert, mask, retain, 
 *                      and save to the tkn_add_option ().  Modified
 *                      tkn_options () and tkn_options_c () to 
 *                      include modifier options.
 *  29-Oct-87   Dick    added tkn_push () option TKN_CUR_NO_LINE
 *                      added tkn_int_val (), tkn_real_val (),
 *                      tkn_token_text (), tkn_token_type (),
 *                      tkn_error_text (), tkn_error_pos (),
 *                      tkn_error_num ()
 *                      added tkn_set_error_text (), 
 *                      tkn_error_jmp ()
 *  19-Oct-87   Dick    added tkn_add_options (), 
 *                      changed tkn_set_options () to use it
 *  19-Oct-87   Dick    fixed err_jmp initialization detection
 */

#include <ctype.h> 
#include <stdio.h>
#include <stdlib.h>
#include <math.h> 
#include <setjmp.h>
#include <string.h>
#include <stdarg.h>

#include "include/util.h"
#include "include/tkn.h"
#include "include/mm.h"
#include "include/text_buf.h"
#include "include/ch_sets.h"
#include "include/strlib.h"
#include "include/streq.h"

#define FA_MAX_LWORD    8
typedef union /* no endian issue */ 
    {
    DOUBLE d[FA_MAX_LWORD/2];
    LWORD  l[FA_MAX_LWORD];
    } FAKE_ARGS;

typedef union /* no endian issue; this union is not used */ 
    {
    TEXT    **id;
    LCOUNT  *val;
    } ARG1OF;

/*yux: define enum type ALLOC_TYPE to track memory allocation for comment|option_
 *char|quote_char|white_space|delimiters
 */
typedef enum alloc_type
    {
        COMMENT=0,         /* for comment */
        DELIMS,            /* for delimiters */
        OPTION_CHAR,       /* for option char */
        QUOTE_CHARS,       /* for quote chars */
        WHITE_SPACE,       /* for white space */
        LAST_TYPE          /* this one stands for the number of allocation tyes */ 
    }ALLOC_TYPE;

 TKN_VAL tkn_cur_tok = {"", 0, 0}; 
 TEXT    tkn_err_msg[256] = {'\0'};
 COUNT   tkn_err_pos = 0;
 COUNT   tkn_err_num = 0;
                 
static TKN_DEF default_def =   {
                                NULL,       /* next             */
                                NO,         /* is_err_jmp       */
#ifdef LINUX_TARGET
                                {{{0},0,0}},/* err_jmp          */
#else
                                {0},        /* err_jmp          */
#endif
                                NULL,       /* errors           */
                                " \t",      /* white_space      */
                                "\"",       /* quote_chars      */
                                "--",       /* comment          */
                                NULL,       /* key_tab          */ 
                                0,          /* # keywords       */
                                {NULL},     /* delims           */ 
                                {0},        /* delim typs       */  
                                "-"         /* Option character */
                                };

static TKN_DEF first_def =     {
                                NULL,       /* next             */
                                NO,         /* is_err_jmp       */
#ifdef LINUX_TARGET
                                {{{0},0,0}},/* err_jmp          */
#else
                                {0},        /* err_jmp          */
#endif
                                NULL,       /* errors           */
                                strmake(" \t"),      /* white_space      */
                                strmake("\""),       /* quote_chars      */
                                strmake("--"),       /* comment          */
                                NULL,       /* key_tab          */ 
                                0,          /* # keywords       */
                                {NULL},     /* delims           */ 
                                {0},        /* delim typs       */  
                                strmake("-")         /* Option character */
                                };

/* Current tokenizing info */

static TKN_DEF *cur_def = &first_def;      /* current definition */
/* current allocation times for each field */
static INT alloc_times[LAST_TYPE] = {1, 0, 1, 1, 1};
/* static TEXT *white_space_ptr = first_def.white_space; */
/* static TEXT *quote_chars_ptr = first_def.quote_chars; */
/* static TEXT *comment_ptr = first_def.comment; */

static TKN_LINE line_buf;                  /* current line */
static TKN_LINE *cur_line = &line_buf;     /* ptr to current line */

/* Stacked set of past tokenizing info */

#define MAX_STACK   10                          /* maximum number of pushes */
static INT         tos = 0;                    /* current top of stack */
static TKN_DEF     *def_stack[MAX_STACK];      /* stack of past definitions */
static TKN_LINE    *line_stack[MAX_STACK];     /* stack of past lines */ 
static INT         type_stack[MAX_STACK];      /* What was pushed */

/* Option info */

static TKN_OPT         *opt_list   = NULL;
static TKN_1OF_LIST    *oneof_list = NULL;
                                            
static TKN_ARG         *arg_free_list          = NULL;
static TKN_OPT         *opt_free_list          = NULL;
static TKN_1OF         *oneof_free_list        = NULL;
static TKN_1OF_LIST    *oneof_list_free_list   = NULL;

#ifdef _LTX_PROTOTYPES

static COUNT is_delim 
    (
    TEXT    *c,  
    COUNT   *chars
    );
static const char *typ_text 
    (
    COUNT typ
    );
static BOOL tkn_same
    (
    TKN_DEF *src,
    TKN_DEF **cptr,
    const char *key
    );

#else
        /* _LTX_PROTOTYPES not defined */

static COUNT is_delim ();
static TEXT *typ_text ();
static VOID free_arg ();
static VOID free_opt ();
static VOID free_1of ();
static BOOL tkn_same(TKN_DEF *src, TKN_DEF **cptr, const char *key);

#endif


		    /***********************************************/

 

               
/*-h- VOID tkn_error (error, ...)
 *         
 *      COUNT   error   - error number
 *      DOUBLE  args    - pointers to error parameters
 *
 *      Tkn_error is called whenever an error occurs.  Calls error_msg to get
 *      an error format string putting the error msg in tkn_err_msg, 
 *      updates tkn_err_pos and tkn_err_num and then long jumps to the error
 *      jump location.
 */



VOID tkn_error 
    (
    COUNT   error,
    ...
    )

    {                               
    va_list     ap;

    if (tkn_error_str (error) == NULL)
      return;
    va_start (ap, error);
    vsprintf(tkn_err_msg, tkn_error_str (error), ap);
    va_end (ap);
           
    tkn_error_jmp (error);
    }

/*-h- TEXT *tkn_error_str (error)
 *
 *      COUNT   error   - error number
 *
 *      Tkn_error_str calls a user error routine if it has been set.  If a
 *      string is returned, returns it.  If not, or if no routine exists, 
 *      looks up for a tkn error and returns the corresponding string.
 */



const char *tkn_error_str 
    (
    COUNT error
    )
    {            
    const char *str;

    if (cur_def->errors) 
        {
        str = cur_def->errors (error);
        if (str)
            return (str);
        }

    switch (error)
        {
        case TKN_MISSING_TOK:
        case TKN_MISSING_TOK_WMSG:  
            return ("'%s' found where '%s' expected (ltx/tkn)");

        case TKN_MISSING_1OF:       
            return ("'%s' found where one of '%s' expected (ltx/tkn)");

        case TKN_BAD_OPTION:        
            return ("'%s' - unknown or redundant option (ltx/tkn)"); 

        case TKN_REPEATED_1OF:
            return ("'%s' - only one allowed of '%s' (ltx/tkn)");
                
        case TKN_OPTION_REQUIRED:
            return ("'%s' required with '%s' (ltx/tkn)");

        default:
            dbg_panic (YES, "tkn/error_str", "unknown error number: %d",  
                       error);
            return ("Control Flow Error in 'tkn_error_str'\n");
        }
    } 
    
/*-h- VOID tkn_error_jmp (error)  
 *
 *      COUNT   error   - error number
 *
 *      Tkn_error_jmp jumps to the initialized longjmp as a result of an
 *      error.  Longjmp returns error as value.  
 *
 *      An error number of 0 will cause TKN_ERROR to be returned.
 */



VOID tkn_error_jmp 
    (
    COUNT   error
    )
    {
    if (!error)
        error = TKN_ERROR;

    tkn_err_num = error;
    tkn_err_pos = cur_line->last_pos - cur_line->str;

    if (cur_def->is_err_jmp) 
        longjmp (cur_def->err_jmp, error);
    else
        dbg_panic (YES, "tkn/tkn_error_jmp", "uninitialized error jump");
    }

/*-h- COUNT tkn_get () 
 * 
 *      Tkn_get tokenizes the line starting at line.pos.  It returns
 *      the next token to be encountered.  Delimiters are returned 
 *      as seperate tokens, white space is ignored.  Quoted strings 
 *      are returned including their quote characters.  Unterminated
 *      quoted strings are returned without an error.  The token is
 *      returned in the global tkn_cur_tok;
 * 
 *      The type of token encountered is returned as the value of 
 *      the function.
 */ 
 


COUNT tkn_get ( void )

    { 
    FAST COUNT  typ; 
    FAST TEXT   *c;
    const char  *comm;  
    TKN_DEF     *def;
    COUNT       delim; 
    BOOL        done; 
    COUNT       k;
    TKN_LINE    *line;
    TEXT        *sc; 
    COUNT       size;
    TEXT        *v; 
    TKN_VAL     *val;
    BOOL        white_space;
                    
    line    = cur_line;
    val     = &tkn_cur_tok;
    def     = cur_def;

    typ     = TKN_EOL; 
    c       = line->pos; 
    v       = val->str; 
    done    = NO;
 
    while (*c && !done) 
        { 
        if (def->comment && *(def->comment) && (typ != TKN_QSTRING))
            { 
            comm = def->comment;
            for (sc = c; (*comm && (*comm == *sc)); comm++, sc++) 
                ; 
            if (!*comm) 
                break;
            }

        delim       = is_delim (c, &size); 
        white_space = in_chset (*c, def->white_space);

        switch (typ) 
            { 
            case TKN_ID: 
                if (delim || white_space) 
                    done = YES;
                else
                    *v++ = *c++; 
                break; 
            
            case TKN_INT: 
                if (*c == '.' && !delim) 
                    { 
                    typ = TKN_REAL; 
                    *v++ = *c++; 
                    } 
                else if (delim || white_space) 
                    done = YES; 
                else if (!isdigit (*c)) 
                    { 
                    typ = TKN_ID; 
                    *v++ = *c++; 
                    } 
                else 
                    *v++ = *c++; 
                break; 
 
            case TKN_REAL: 
                if (delim || white_space) 
                    done = YES; 
                else 
                    {
                    if (!isdigit (*c))
                        {
                        if ((*c == 'e') || (*c == 'E'))     /* exponent? */
                            {
                            *v++ = *c++; 
                            if ((*c == '-') || (*c == '+')) 
                                *v++ = *c++; 
                            }
                        else 
                            {
                            typ = TKN_ID; 
                            *v++ = *c++;
                            }
                        }
                    else    /* Still numbers */
                        *v++ = *c++; 
                    } 
                break; 
 
            case TKN_QSTRING: 
                if (*c == val->str[0])
                    {
                    if (*(c+1) == val->str[0])
                        *v++ = *c++;
                    else
                        done = YES; 
                    }
                *v++ = *c++; 
                break;
 
            default: 
                if (white_space) 
                    c++; 
                else 
                    {
                    if (delim) 
                        { 
                        done = YES; 
                        typ = delim; 
                        if (size == 2)
                            *v++ = *c++;
                        } 
                    else if (isdigit (*c))
                        typ = TKN_INT;

		    /***********************************************
                     * Numbers beginning with a decimal point
		     *  should be recognized as floats. Furthermore
		     *  the same should apply for negative numbers.*/
		    else if ((*c == '.') && isdigit (*(c+1)))
		        typ = TKN_REAL;
		    else if ((*c == '-') &&
			     (*(c+1) == '.') && isdigit (*(c+2)))
		        {
			/* Adds sign to value, adds zero, adds decimal
                         *  point.  Points c at first digit, and then
			 * processes as regular real.*/
			*v++ = *c++;
			*v++ = '0';
			*v++ = *c++;
			typ  = TKN_REAL;
			}
		    /***********************************************/

                    else if ((*c == '-') && isdigit (*(c+1)))
                        typ = TKN_INT;
                    else if (in_chset (*c, def->quote_chars)) 
                        typ = TKN_QSTRING; 
                    else 
                        typ = TKN_ID;

                    *v++ = *c++;
                    } 
                break;        
            } 
        }
            
    *v              = '\0'; 
    val->typ        = typ;
    line->last_pos  = line->pos;
    line->pos       = c;
 
    if (typ == TKN_INT) 
        val->vals.intval = atoi (val->str); 
    else if (typ == TKN_REAL)
        val->vals.realval = atof (val->str); 
    else if ((typ == TKN_ID) && cur_def->key_tab)
    /* 95q4 warning: added a pair of parentheses to enclose the assignment */
        if ((k = tkn_search (cur_def->key_tab, cur_def->keys, tkn_cur_tok.str)))
            val->typ = typ = k;

    return (typ);
    }  
              
/*-h- BOOL tkn_found (typ)
 *
 *      COUNT   typ     - token typ, delimiter val or keyword val founded
 *
 *      Tkn_found gets the next token and compares its type to typ.  If they
 *      are the same, returns YES.  Otherwise, puts token back and
 *      returns NO.
 */



BOOL tkn_found 
    (
    COUNT   typ
    )
    {
    COUNT t;
                             
    if ((t = tkn_get ()) == typ)  
        return (YES);

    else if (typ == TKN_STRING)
        {
        if (t == TKN_QSTRING)
            {
            remove_quotes (tkn_cur_tok.str, tkn_cur_tok.str[0]);
            tkn_cur_tok.typ = TKN_ID;
            return (YES);
            }
        else if (t == TKN_ID)
            return (YES);
        }

    tkn_back ();
    return (NO); 
    }

/*-h- BOOL tkn_found_id (id)
 *
 *      TEXT *id    - id founded
 *
 *      Tkn_found_id gets the next token and compares its string to id.  If
 *      they are the same, returns YES.  Otherwise, puts token back
 *      and returns NO.
 *
 *      If typ is TKN_STRING, either TKN_ID or TKN_QSTRING is accepted.  If
 *      TKN_QSTRING, the quotes are removed and type is TKN_ID.
 */



BOOL tkn_found_id 
    (
    const char *id
    )
    {
    tkn_get ();

    if (streq_nc (id, tkn_cur_tok.str)) 
        return (YES);
    else
        {
        tkn_back ();
        return (NO); 
        }
    }

/*-h- VOID tkn_need (typ)
 *
 *      COUNT   typ     - token typ, delimiter val or keyword val needed
 *
 *      Tkn_need gets the next token and compares its type to typ.  If they
 *      are the same, returns.  Otherwise, calls tkn_error.
 *
 *      If typ is TKN_STRING, either TKN_ID or TKN_QSTRING is accepted.  If
 *      TKN_QSTRING, the quotes are removed and type is TKN_ID.
 */



VOID tkn_need 
    (
    COUNT   typ
    )
    {
    COUNT t;
       
    if ((t = tkn_get ()) != typ) 
        {
        if (t == TKN_EOL)
            tkn_error (TKN_MISSING_TOK, typ_text (TKN_EOL), typ_text (typ));
                              
        else
            {
            switch (typ)
                {
                case TKN_STRING:
                    if (t == TKN_QSTRING)
                        {
                        remove_quotes (tkn_cur_tok.str, tkn_cur_tok.str[0]);
                        tkn_cur_tok.typ = TKN_ID;
                        return;
                        }      
                    else if (t == TKN_ID)
                        return;
                    break;
        
                case TKN_HINT:
                    if (t == TKN_INT)
                        return;
                    break;

                case TKN_HREAL:
                    if (t == TKN_REAL)
                        return;
                    break;
                }


            tkn_error (TKN_MISSING_TOK, tkn_cur_tok.str, typ_text (typ));
            }
        }
    }

/*-h- LCOUNT tkn_need_1of (id1, val1, id2, val2, ... , NULL)
 *
 *      TEXT    *idn    - identifier strings 
 *      LCOUNT  valn    - value to be returned if id found
 *
 *      Tkn_need_1of searches the NULL terminated list of id, value pairs.
 *      If a match is detected, the value is returned.  Otherwise, calls
 *      tkn_error.
 */

LCOUNT tkn_need_1of 
    (
    const char    *id1,
    LCOUNT  val1,
    ...
    )
    {
    const char    *id;
    LCOUNT  val;
           
    tbuf_init ();

    /* Handle the first argument separately because va_start begins after the last
     * named parameter*/
    id = id1;
    val = val1;
    tbuf_put ((BYTE *)id, strlen (id));

    if (tkn_found_id (id))
        return (val);

    /* Traverse the remaining parameters*/
    va_list ap;
    va_start ( ap, val1 );
    /* 95q4 warning: added a pair of parentheses to enclose the assignment */
    while ( (id = va_arg ( ap, TEXT *)) )
        {
        val = va_arg ( ap, LCOUNT );
        tbuf_put ((BYTE *)"', '", 4);

        tbuf_put ((BYTE *)id, strlen (id));

        if (tkn_found_id (id))
            return (val);
        }

    va_end (ap);

    /* Didn't find anything, call error */
                   
    tkn_get ();

    tkn_error (TKN_MISSING_1OF, tkn_token_text (), tbuf_text ());
    return (0);
    }

/*-h- LCOUNT tkn_int_val ()
 *
 *      Tkn_int_val returns the current token as an integer.
 */



LCOUNT tkn_int_val ( void )

    { 
    if (tkn_cur_tok.typ != TKN_INT)
        dbg_panic (YES, "tkn/tkn_int_val", "current token is not an integer");

    return (tkn_cur_tok.vals.intval);
    }

/*-h- TEXT *tkn_token_text ()
 *
 *      Tkn_token_text returns the text of the current token.
 */



TEXT *tkn_token_text ( void )

    {
    return (tkn_cur_tok.str);
    }

/*-h- TEXT *tkn_error_text ()
 *
 *      Tkn_error_text returns the text of the last error.
 */



TEXT *tkn_error_text ( void )

    {
    return (tkn_err_msg);
    }

/*-h- COUNT tkn_error_num ()
 *
 *      Tkn_error_num returns the current error number.
 */



COUNT tkn_error_num ( void )

    {
    return (tkn_err_num);
    }

/*-h- VOID tkn_set_all (line, jmp, err, space, quote, comm, key, keys, 
 *                      delim, ...)
 *
 *      TEXT    *line       - line to tokenize
 *      jmp_buf jmp         - long_jump on error 
 *      TEXT    *(*err) ()  - user error msg function
 *      TEXT    *space      - white_space chars
 *      TEXT    *quote      - quote chars
 *      TEXT    *comm       - comment string
 *      TKN_TAB *key        - keyword table
 *      COUNT   keys        - number of keywords in key_tab
 *      TEXT    *delims     - string of delimiters (seperated by blanks)
 *      ...                 - list of delimiter values
 *
 *      Tkn_set_all calls the individual routines to set up all tokenizer
 *      parameters.  Any parameter can be null and will be ignored.  Up to
 *      8 delimiters will be accepted.
 */

VOID tkn_set_all (const char* line, jmp_buf jmp, TKN_ERR_FCT_PTR err,
                         const char *space, const char *quote, const char *comm,
                         TKN_TAB *key, COUNT keys, const char *delims, ...)
    {
    TOK_LINE    tline;
    static TOK_DEF tdef = {"", " \t", "", ""};
    TOK_VAL     token;
    COUNT       typ; 

    tkn_set_line (line);
    tkn_set_longjmp (jmp);
    tkn_set_errors (err);
    tkn_set_white_space (space);
    tkn_set_quote_chars (quote);
    tkn_set_comment (comm);
    tkn_set_key_tab (key, keys); 

    if (delims == NULL)
        return;
    
    va_list     fap;
    FAKE_ARGS   fa;
    INT         fa_cnt;

    /* NULL out the fake argument list so we can call tkn_set_delims with all 8*/
    for (fa_cnt = 0; fa_cnt < FA_MAX_LWORD; fa_cnt++)
        fa.l[fa_cnt] = 0;

    /*Parse delims which is a blank separated list of delimiters (example: "; :")
     * so that we know exactly how many arguments to pull off of the stack with
     va_arg*/
    memset(&tline, 0, sizeof(tline));
    memset(&token, 0, sizeof(token));
    tok_set_line (delims, &tline);
    va_start (fap, delims);
    fa_cnt = 0;
    while ((typ = tok_str (&tline, &tdef, &token)) != TOK_EOL) 
        {
        fa.l[fa_cnt++] = va_arg (fap, LWORD);
        }
    va_end (fap);

    tkn_set_delims (delims, fa.l[0], fa.l[1], fa.l[2], fa.l[3],
                        fa.l[4], fa.l[5], fa.l[6], fa.l[7]);
    }
 
/*-h- VOID tkn_set_comment (comment)
 *
 *      TEXT *comment   - string of comment chars
 *
 *      Tkn_set_comment sets the comment chars to be used.  If comment is 
 *      NULL, ignores it, using the current default.
 */



VOID tkn_set_comment 
    (
    const char *comment
    )
    {
    if (comment)
        {
      /* if we've already got a comment that is not the staticly defined
         one from above, we need to free it. */        
        if ( (!tos || alloc_times[COMMENT] > tos) && cur_def->comment)
            {
            mm_free(const_cast<char *>(cur_def->comment));
            alloc_times[COMMENT]--;
            }
    
        cur_def->comment = (TEXT *)mm_calloc (1, sizeof (comment) + 1);
        strcpy(const_cast<char *>(cur_def->comment), comment);
        alloc_times[COMMENT]++;
        }   
    }    

/*-h- VOID tkn_set_delims (delims, vals, ...)
 *
 *      TEXT    *delims - string containing blank seperated delimiters
 *                        (1 or 2 chars)
 *      LCOUNT  vals    - comma seperated list of delimiter values
 *
 *      Tkn_set_delims sets up an internal array of delimiters and values.
 *      The delimiters are taken from delims and the corresponding value
 *      from the parameter list.  Bombs if the delimiter length is longer
 *      than 2 chars.
 */



VOID tkn_set_delims 
    (
    const char *delims,
    LCOUNT  vals,
    ...
    
    )

    {         
    static TOK_DEF tdef = {"", " \t", "", ""};
                      
    COUNT       i;
    COUNT       pass; 
    TOK_LINE    tline;
    TOK_VAL     token;
    COUNT       typ; 
                              
    if (delims == NULL)
        return;

    memset(&tline, 0, sizeof(tline));
    memset(&token, 0, sizeof(token));
    /* clear out all of the current delimeters */
    
    if ( (!tos || alloc_times[DELIMS] > tos) && cur_def->delims[0] )
        {
        alloc_times[DELIMS]--;
        for (i = 0; i < 100; i++)
            {
            if (cur_def->delims[i])
                {
                mm_free (cur_def->delims[i]);
                cur_def->delims[i] = (TEXT *)NULL;
                cur_def->delim_typs[i] = 0;
                }
            }
        }
    else //tos -> don't free
        {
        for (i = 0; (i < 100) && cur_def->delims[i]; i++)
            {
            cur_def->delims[i] = (TEXT *)NULL;
            cur_def->delim_typs[i] = 0;
            }
        }

    for (i = 0, pass = 1; pass < 3 && i < 100; pass++)
        {
        tok_set_line (delims, &tline);
        va_list val;
        LCOUNT value;
        va_start ( val, vals);
        value = vals;
        BOOL first = 1;
        
        while ((typ = tok_str (&tline, &tdef, &token)) != TOK_EOL && i < 100) 
            {
            /* Get the next argument, this was moved to the top of the while
             * to quiet purify.*/
            if (!first)
                {
                value = va_arg ( val, LCOUNT);
                }
            else
                {
                first = 0;
                }
            switch (strlen (token.str))
                {
                case 2: 
                    if (pass == 1)      /* look for 2 char delims on pass 1 */
                        {
                        cur_def->delims[i] = (TEXT *)mm_calloc (1, 3);
                        strcpy (cur_def->delims[i], token.str);
                        cur_def->delim_typs[i] = (COUNT)(value);  
                        i++;
                        } 
                    break;
            
                case 1:
                    if (pass == 2)      /* look for 1 char delims on pass 2 */
                        {
                        cur_def->delims[i] = (TEXT *)mm_calloc (1, 2);
                        strcpy (cur_def->delims[i], token.str);
                        cur_def->delim_typs[i] = (COUNT)(value); 
                        i++;
                        } 
                    break;  

                default:
                    dbg_panic (YES, "tkn/tkn_set_delims", "bad token: %s",
                               token.str); 
                }
            }  /* end while */
        va_end(val);
        } /* end for */
    if (i > 0) alloc_times[DELIMS]++;  //at least one delim is allocated
    }
            
/*-h- VOID tkn_set_errors (errors)
 *
 *      TEXT *(*errors) ()  - user routine to call to create error msgs
 *
 *      Tkn_set_errors sets the user error msg function.  If errors is 
 *      NULL, ignores it, using the current default.
 */



VOID tkn_set_errors 
    (
    /*TEXT *(*errors)()*/
    TKN_ERR_FCT_PTR errors
    )
    {
    if (errors)
        cur_def->errors = errors;
    }    

/*-h- VOID tkn_set_key_tab (key_tab, keys)
 *
 *      TKN_TAB *key_tab    - keyword table for keyword lookup 
 *      COUNT   keys        - number of keywords in key_tab
 *
 *      Tkn_set_key_tab sets the keyword table to use when an id is found.
 *      If key_tab is NULL, ignores it, using the current default.
 */



VOID tkn_set_key_tab 
    (
    TKN_TAB *key_tab,
    COUNT   keys
    )
    {
    if (key_tab)
        {
        cur_def->key_tab    = key_tab;
        cur_def->keys       = keys; 
        }
    }    

/*-h- VOID tkn_set_line (line)
 *
 *      TEXT *line  - input line to tokenize
 *
 *      Tkn_set_line sets up line to be tokenized.   If line is NULL, ignores
 *      it.
 */



VOID tkn_set_line 
    (
    const char* line
    )
    {
    TEXT *temp = NULL;
    INT len = 0;
    if (line)
        {
        cur_line = &line_buf;
        temp = strdup(line); //make a copy of it
        len = (MAX_LINE_SIZE > strlen(temp) + 1) ?
                 strlen(temp) : (MAX_LINE_SIZE -1);
        strncpy (cur_line->str, temp, len);
        cur_line->str[len] = '\0';
        free(temp);
        cur_line->pos = cur_line->last_pos = cur_line->str; 
        }
    }

/*-h- TEXT *tkn_get_line ()
 *
 *      Tkn_get_line returns a pointer to the beginning of the current line.
 */



TEXT *tkn_get_line ( void )

    {
    return (cur_line->str);
    }

/*-h- VOID tkn_set_longjmp (err_jmp)
 *
 *      jmp_buf err_jmp - where to longjmp to on error
 *
 *      Tkn_set_longjmp sets the jump buffer to jump to when an error 
 *      occurs.  If err_jmp is NULL, ignores it.
 */



VOID tkn_set_longjmp 
    (
    jmp_buf err_jmp
    )
    {    
    if (err_jmp) 
        { 
        cur_def->is_err_jmp = YES;
        memcpy (cur_def->err_jmp, err_jmp, sizeof (jmp_buf));
        }
    }   

/*-h- VOID tkn_set_quote_chars (quote_chars)
 *
 *      TEXT *quote_chars   - string of quote_chars chars
 *
 *      Tkn_set_quote_chars sets the quote_chars chars to be used.  If 
 *      quote_chars is NULL, ignores it, using the current default.
 */



VOID tkn_set_quote_chars 
    (
    const char *quote_chars
    )
    {
    if (quote_chars)
        {
      /* if we've already got quote_chars that is not the staticly defined
         one from above, we need to free it. */        
        if ( (!tos || alloc_times[QUOTE_CHARS] > tos) && cur_def->quote_chars)
            {
            alloc_times[QUOTE_CHARS]--;
            mm_free(const_cast<char *>(cur_def->quote_chars));
            }
    
        cur_def->quote_chars = (TEXT *)mm_calloc (1, sizeof (quote_chars) + 1);
        strcpy(const_cast<char *>(cur_def->quote_chars), quote_chars);
        alloc_times[QUOTE_CHARS]++;
        }   
    }    

/*-h- VOID tkn_set_white_space (white_space)
 *
 *      TEXT *white_space   - string of white_space chars
 *
 *      Tkn_set_white_space sets the white_space chars to be used.  If
 *      white_space is NULL, ignores it, using the current default.
 */



VOID tkn_set_white_space 
    (
    const char *white_space
    )
    {
    if (white_space)
        { 
        /* if we've already got white_space that is not the staticly defined
         one from above, we need to free it. */        
        if ( (!tos || alloc_times[WHITE_SPACE] > tos) && cur_def->white_space)
            {
            alloc_times[WHITE_SPACE]--;
            mm_free(const_cast<char *>(cur_def->white_space));
            }
    
        cur_def->white_space = (TEXT *)mm_calloc (1, strlen (white_space) + 1);
        strcpy(const_cast<char *>(cur_def->white_space), white_space);
        alloc_times[WHITE_SPACE]++;
        }   
    }

/*-h- VOID tkn_back ()
 *
 *      Tkn_back puts back the last token by setting the pos pointer in 
 *      cur_line to what it was after the last token (before this token was
 *      retreived).  Back_tok will only work one token deep and does not 
 *      restore tkn_cur_tok.
 */



VOID tkn_back ( void )

    {   
    cur_line->pos = cur_line->last_pos;
    }

/*-h-  VOID tkn_push (defs) 
 * 
 *      COUNT defs  - the desired set of definitions to be in place after the
 *                    push.  Possible values are: 
 * 
 *          TKN_CURRENT_VALS    - current definitions with current line 
 *          TKN_DEFAULT_VALS    - default definitinos with current line
 *          TKN_CUR_NO_LINE     - current definitions without line
 *          TKN_DEF_NO_LINE     - default definitions without line
 * 
 *      Tkn_push pushes the current set of tokenizing information (including the 
 *      current line if needed).  All of this can be retrieved by doing a 
 *      tkn_pop ().
 *
 *      Note: TKN_???_NO_LINE assumes that the current line will continue
 *            to be parsed, only with a new set of definitions.  Pop will
 *            no affect the line.
 *
 *            Otherwise, the current line is pushed, assuming a new line will
 *            be set, and pop restores the old line as it was.
 */ 
 


VOID tkn_push 
    (
    COUNT defs 
    )
    {
    if (tos >= MAX_STACK)
        dbg_panic (YES, "tkn/tkn_push", "stack overflow, tos: %d >= max: %d",
                   tos, MAX_STACK);

    def_stack[tos] = (TKN_DEF *) mm_calloc (1, sizeof (TKN_DEF)); 
    *(def_stack[tos]) = *cur_def; 
        
    switch (defs)  
        {
        case TKN_CURRENT_VALS:
            line_stack[tos] = (TKN_LINE *) mm_calloc (1, sizeof (TKN_LINE)); 
            *(line_stack[tos]) = *cur_line;
            break;

        case TKN_DEFAULT_VALS:
            line_stack[tos] = (TKN_LINE *) mm_calloc (1, sizeof (TKN_LINE)); 
            *(line_stack[tos]) = *cur_line;

            *cur_def = default_def;
            break;

        case TKN_CUR_NO_LINE:
            break;

        case TKN_DEF_NO_LINE:
            *cur_def = default_def;
            break;
        default:
            dbg_panic (YES, "tkn/tkn_push", "unexpected defs val (%d)", defs);
            break;
        }
          
    type_stack[tos] = defs;

    tos++; 
    }

/*-h- VOID tkn_pop () 
 * 
 *      Tkn_pop restores the last set of tokenizing definitions and 
 *      the last input line 
 */ 
 


VOID tkn_pop ( void )

    {
    INT defs;
    COUNT       i; 

    tos--; 
    if (tos < 0) 
        dbg_panic (YES, "tkn/tkn_pop", "stack underflow"); 

    defs = type_stack[tos];

    /*yux: for safety, free the possible extra memory, not sure how this happen
     but absolutely safe by doing so*/
    if (cur_def->comment &&                 /*free comment*/
        !tkn_same(cur_def, def_stack, "comment"))
        {
        mm_free(const_cast<char *>(cur_def->comment));
        cur_def->comment = NULL;
        alloc_times[COMMENT]--;
        }
    if (cur_def->opt_char &&                /*free opt char*/
        !tkn_same(cur_def, def_stack, "opt_char"))
        {
        free(const_cast<char *>(cur_def->opt_char));
        cur_def->opt_char = NULL;
        alloc_times[OPTION_CHAR]--;
        }
    if (cur_def->quote_chars &&             /*fre quote chars*/
        !tkn_same(cur_def, def_stack, "quote_chars"))
        {
        mm_free(const_cast<char *>(cur_def->quote_chars));
        cur_def->quote_chars = NULL;
        alloc_times[QUOTE_CHARS]--;
        }
    if (cur_def->white_space &&            /*free white space*/
        !tkn_same(cur_def, def_stack, "white_space"))
        {
        mm_free(const_cast<char *>(cur_def->white_space));
        cur_def->white_space = NULL;
        alloc_times[WHITE_SPACE]--;
        }
    if (cur_def->delims[0] &&              /*free delimiters*/
        !tkn_same(cur_def, def_stack, "delims"))
        {
        alloc_times[DELIMS]--;
        for (i = 0; i <100; i++)
            if (cur_def->delims[i])
                {
                mm_free(cur_def->delims[i]);
                cur_def->delims[i] = NULL;
                }
        }
    
    if (cur_def != &first_def) 
        {
        mm_free (cur_def); 
        }
    cur_def = def_stack[tos]; 
                       
    switch (defs)   /* restore line if it was saved */
        {
        case TKN_DEFAULT_VALS:
        case TKN_CURRENT_VALS:
            *cur_line = *(line_stack[tos]); 
            mm_free (line_stack[tos]);
            break;
        }
    }

/*-h- COUNT tkn_search (tab, hi, s)
 *
 *      TKN_TAB *tab    - the ordered list of values to match
 *      int     hi      - maximum item in tab
 *      TEXT    *s      - pointer to string to be looked up
 *
 *      Tkn_search scans an ordered list for a match.  Returns the type of
 *      the item found or NO if nothing found
 */



COUNT tkn_search 
    (
    TKN_TAB *tab,
    int hi,
    const char *s
    )
    {
    FAST int    j;
    const char *q;
    const char *r;
    FAST int    diff, mid, lo;
    int         size;

    if (!s) /* prevent crash - yux */
        return NO;
    
    size = strlen(s);
    for (lo = 0; lo < hi; )
        { 
        mid = (hi + lo) >> 1;
        r = tab[mid].name; 
        j = *r++; /* get the length field */

        if (!(diff = j - size))
            for (j = 0, q = s; j < size; ++j)
	 /*95q4 warning: added a pair of prentheses to enclose the assigment*/
                if ((diff = (*r++ - *q++)))
                    break;
        if (diff < 0)
            lo = mid + 1; 
        else if (!diff) 
            return (tab[mid].typ);
        else
            hi = mid;
        }
    return (NO);
    }

/*-h- TEXT *tkn_rest_line () 
 * 
 *      Tkn_rest_line returns a pointer to the rest of the line
 *      starting at the current position (assumes a NULL terminator).
 */ 
 


TEXT *tkn_rest_line ( void )

    { 
    return (cur_line->pos);
    }
  
/*-h- TEXT *tkn_get_pos () 
 * 
 *      Tkn_get_pos returns a pointer to the current character position in the
 *      line.
 */ 
 


TEXT *tkn_get_pos ( void )

    { 
    return (cur_line->pos);
    }

/*-h- VOID dump_cur_def ()
 *
 *      Dump_cur_def prints the current values in cur_def to stdout.
 */



VOID dump_cur_def ( void )

    {
    COUNT   i;
    TEXT    *d;
    TKN_TAB *k;
     
    printf ("Is_err_jmp   -> %s\n", (cur_def->is_err_jmp) ? "YES" : "NO");
    printf ("White space  -> \"%s\"\n", cur_def->white_space);
    printf ("Quote chars  -> \"%s\"\n", cur_def->quote_chars);
    printf ("Comment str  -> \"%s\"\n", cur_def->comment); 
    printf ("Option Char  -> \"%s\"\n", cur_def->opt_char); 
                                              
    for (i = 0, k = cur_def->key_tab; i < cur_def->keys; i++, k++)
        {
        printf ("key_tab[%d]   -> \"%s\"\n", i, k->name+1);
        printf ("key typ[%d]   -> %d\n", i, k->typ);
        }
    for (i = 0, d = cur_def->delims[0]; d; d = cur_def->delims[++i])
        {
        printf ("delimiter[%d] -> \"%s\"\n", i, cur_def->delims[i]);
        printf ("delim typ[%d] -> %d\n", i, cur_def->delim_typs[i]);
        }
    }
               
/*-h- COUNT is_delim (c, chars)
 *
 *      TEXT    *c      - string in question
 *      COUNT   *chars  - number of characters in delimeter.
 *
 *      Is_delim checks to see if c points to a delimiter.  If it does,
 *      returns the value of the delimiter.  If not, returns 0.  Returns
 *      the number of characters in the delimiter (1 or 2) in chars.
 */



static COUNT is_delim 
    (
    TEXT    *c,  
    COUNT   *chars
    )
    {
    COUNT   i;
    COUNT   local_chars; 
    TEXT    *d;
       
    for (i = 0, d = cur_def->delims[0]; d; d = cur_def->delims[++i])
        {
        if (*c == *d)
            {
            if ((*(c+1) == *(d+1)) && *(d+1)) 
                { 
                /* the following 2 lines of code is equivalent to 
                   *chars = 2.  It is done this way to quiet purify */
                local_chars = 2;
                memcpy (chars, &local_chars, sizeof(COUNT));
                return (cur_def->delim_typs[i]); 
                }
            else if (!*(d+1)) 
                {
                 /* the following 2 lines of code is equivalent to
                    *chars = 1.  It is done this way to quiet purify */
                local_chars = 1;
                memcpy (chars, &local_chars, sizeof(COUNT));
                return (cur_def->delim_typs[i]);
                }
            }
        }
    return (0); 
    }

/*-h- TEXT *typ_text (typ)
 *
 *      COUNT   typ     - token type
 *
 *      Typ_text returns text corresponding to typ.  It returns tkn typs,
 *      delimiter types and key_tab types.
 */



static const char *typ_text 
    (
    COUNT typ
    )
    {
    COUNT   i;   
    TEXT    **s;
    TKN_TAB *tab;
    COUNT   *vals;

    switch (typ)
        {      
        case TKN_EOL:       return ("end of line");
        case TKN_HINT:      return ("integer");
        case TKN_HREAL:     return ("real"); 
        case TKN_ID:        return ("identifier");
        case TKN_INT:       return ("integer");
        case TKN_REAL:      return ("real"); 
        case TKN_QSTRING:   return ("quoted string");
        case TKN_STRING:    return ("identifier' or 'quoted string");
        default:  
            if (cur_def->key_tab)
                {     
                tab = cur_def->key_tab;
                for (i = 0; i < cur_def->keys; i++, tab++)
                    if (tab->typ == typ)
                        return (tab->name+1);
                }
            if (cur_def->delims) 
                { 
                vals = cur_def->delim_typs;
                for (s = cur_def->delims; *s; s++, vals++)
                    if (*vals == typ)
                        return (*s);
                }
            else 
                dbg_panic (YES, "tkn/typ_text", "unknown typ: %d", typ);
        }
/*  dbg_panic does not return, but compiler doesn''t know that!
 */
    return ("Unknown typ");
    }


/* -h - BOOL tkn_same(TKN_DEF *src, TKN_DEF **cpr, TEXT *key)
 *
 *    TKN_DEF  *src  :   pointer to token to compare for
 *    TKN_DEF  **cpr :   pointer to an array of tokens to compare with
 *    TEXT     *key  :   the key to compare, possible values are:
 *                       comment|opt_char|quote_chars|white_space|delim_types
 *
 *    Compare "key" with each element in "cpr" based on "str", if all are
 *    different, return FALSE, otherwise return TRUE
 */


BOOL tkn_same 
    (
    TKN_DEF    *src,
    TKN_DEF    **cpr,
    const char *key
    )
    {
    COUNT i;
    if (!strcmp(key, "comment"))  /*comment*/
        {
        for (i = 0; i <= tos; i++)
            {
            if(src->comment == cpr[i]->comment)
                {
                return TRUE;
                }
            }
        return FALSE;
        }
    else if (!strcmp(key, "opt_char"))  /*opt char*/
        {
        for (i = 0; i <= tos; i++)
            {
            if(src->opt_char == cpr[i]->opt_char)
                {
                return TRUE;
                }
            }
        return FALSE;
        }
    else if (!strcmp(key, "quote_chars"))  /*quote chars*/
        {
        for (i = 0; i <= tos; i++)
            {
            if(src->quote_chars == cpr[i]->quote_chars)
                {
                return TRUE;
                }
            }
        return FALSE;
        }
    else if (!strcmp(key, "white_space"))  /*white space*/
        {
        for (i = 0; i <= tos; i++)
            {
            if(src->white_space == cpr[i]->white_space)
                {
                return TRUE;
                }
            }
        return FALSE;
        }
    else if (!strcmp(key, "delims"))  /*delimiters*/
        {
        for (i = 0; i <= tos; i++)
            {
            /*for delimiters, we only need to check the first one*/
            if(src->delims[0] == cpr[i]->delims[0])
                {
                return TRUE;
                }
            }
        return FALSE;
        }
    else    return FALSE;
    }

