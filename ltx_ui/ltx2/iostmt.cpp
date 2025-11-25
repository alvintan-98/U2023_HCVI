/*   
 *  Iostmt.c:
 *
 *  Parse i/o statements and functions 
 *          Copyright 1984 - 1991, LTX Corporation
 */

/* Missing Features: 
 * 
 *      o Arrays are not accepted in Input 
 *      o The array structures for Input need 
 *        to be added to fiofct.h
 */
                 
/*  Revisions:   most recent first
 *
 *      08-07-21    Albert  Added dut_eeprom_read and dut_eeprom_write functions
 *      08-07-02    Albert  Added p_chmod BIF
 *      02-10-22    son     Alignment project: Removed dlog-related functions
 *      02-06-11    ming    Changed DINIT terminator from WORD to LWORD.
 *                               -- ALIGNMENT project
 *      02-04-03    phud    Added CAST_OK to several pointer conversions.
 *      96-09-24    tomb    Resolve compilation messages reported by insight of
 *                          insure++ 3.0 (SPR 9306).
 *      96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *      96-02-05    sherryl PURIFY - in handle_dlog_setup(), count all arguments (n_args)
 *                              because even Constant strings have things popped off
 *                              the stack in the TC.
 *      95-07-17    sherryl spr 6904 - fix to p_print_format to not crash when
 *                              encounter string expression with array slice
 *      25-jan-95   jhp     changed p_print_format() to leave t_char and
 *                          f_char in boolean records as \0 characters when
 *                          they are not specified.  This allows vti files to
 *                          be diffed w/out these unitialized variables showing
 *                          up as differences.
 *      19-may-94   alb     fixed gnu warning: search on gnu
 *      11-mar-94   alski   Added include of dlog.ph.
 *      01-mar-94   alski   Changed new_lcalloc to calloc.
 *      08-mar-93   sherryl SPR 3899 - in p_define_map, changed first call to "need_exp_arg"
 *                              to force "integer_typ" instead of "int_typ".
 *      16-nov-92   sherryl Fixed error message in p_define_map.
 *      20-Oct-92   sherryl SPR 3322 - added check that parg is not !nk
 *      14-Oct-92   sherryl SPR 3322 - fixed assignment of value key in p_dlog
 *                          Added check that no two keys the same in dlog, dlog_mc, setup.
 *	    05-Nov-91   judd    ANSI Task Force
 *      31_Oct-91   Wendy   Added include/heap.h
 *      30_Jul-91   sherryl Added support of no print key to p_form_chars
 *      18_Jul-91   sherryl Added dlog multi channel support:
 *                              p_define_map, p_dlog_setup_mc, p_dlog_mc
 *      17-Dec-90   EYM     Converted into C++
 *      17-Dec-89   JTM     Changed to call p_print_args with switch to enable
 *                          addition of newline to the strings appearing on the line.
 *      01-Sep-88   JTM     Added dlog parse routines for dlog_sublot_header, summary_lot_header, summary_sublot_header
 *      22-jun-88   NDG     change the call to need_filevar to need_filexpr
 *                          where was needed 
 *      21-apr-88   NDG     add ST_SHORT 
 *            
 *      01-Apr-88   JFS     Fixed calling sequence of bld_dlog_fmt_arg in
 *                          p_dlog.
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h> 
#include <stdarg.h>
#include <stdlib.h>
#include <string.h> 
#include <ctype.h> 
#include <math.h>

#include "include/iostmt.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/dp_pattern.h"
#include "include/dseg.h"
#include "include/globals.h"
#include "include/ltx2_error.h"
#include "include/bif.h"
#include "include/util.h"
#include "include/fiofct.h"
#include "include/ltx2_dlog.h"
#include "include/dlog_const.h"
#include "include/units.h"
#include "include/heap.h"

#include "include/dlog.h"
#include "include/lex.h"
#include "include/statement.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"
#include "include/reduce.h"
#include "include/sbif.h"
#include "include/ltx2_debug.h"
#include "include/panic.h"
#include "include/expr.h"
#include "include/dlog.ph"

/******************************************************************************/

/* Defines for the various types of I/O calls */ 
#define INPUT   IO_INPUT_TYPE          /* input and sinput */ 
#define PRINT   IO_PRINT_TYPE          /* print and sprint */ 
#define READ    IO_READ_TYPE           /* read */ 
#define WRITE   IO_WRITE_TYPE          /* write */
#define DLOG    IO_DLOG_TYPE           /* dlog */

/* Special type code for string constants */
#define CONSTR_TYPE   0xFFFF

/*-h-   VOID p_chmod (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - statement to fill up with the call 
 * 
 *      p_chmod parses a chmod call and returns the correct statement
 *      Input should be positioned immediately following the left paren.
 * 
 *      p_chmod produces a built-in call.  
 */ 
 
VOID p_chmod (BOOL func_call, STMT *s)
{ 

    ARG_LIST    *fv;
    ARG_LIST    *fname;
    ARG_LIST    *permissions;

  /*make sure this is a procedure and not a function*/
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "chmod");

  /*get the filename argument*/ 
    fv = fname = get_expr_arg (string_typ, DEFAULT_TC);
    //fv->next = fname = get_expr_arg (string_typ, DEFAULT_TC);
 
    need (O_COMMA); 
    permissions = get_expr_arg (string_typ, DEFAULT_TC); 

    fname->next = permissions;
    need (O_RPAREN);
 
  /*fill the statement with the call*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = fv; 
    s->typ.proc.proc_no = F_CHMOD;

}

/*-h-   VOID p_open (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - statement to fill up with the call 
 * 
 *      P_open parses an open call and returns the correct statement
 *      Input should be positioned immediately following the left paren.
 * 
 *      P_open produces a built-in call.  The last argument (access 
 *      mode) is optional.  If it is not present an empty string 
 *      is passed. 
 */ 
 
VOID p_open (BOOL func_call, STMT *s)
{ 

    ARG_LIST    *fv;
    ARG_LIST    *fname;
    ARG_LIST    *access;

  /*make sure this is a procedure and not a function*/
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "open");

  /*get the filevar argument*/ 
    fv = need_filevar(); 
    need (O_COMMA);

  /*get the filename argument*/ 
    fv->next = fname = get_expr_arg (string_typ, DEFAULT_TC);
 
  /*get the access string*/ 
    if (found (O_COMMA))
        access = get_expr_arg (string_typ, DEFAULT_TC); 
    else /* no access string present */ 
        {  
        access = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        access->is_xpr = YES; 
        access->arg.xpr = fill_str_expr ("");    
        } 
    fname->next = access;
    need (O_RPAREN);
 
  /*fill the statement with the call*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = fv; 
    s->typ.proc.proc_no = F_OPEN;

}                
        
/*-h-   VOID p_close (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - statement to fill up with the call 
 * 
 *      P_close parses an close call and returns the correct statement
 *      Input should be positioned immediately following the left paren.
 * 
 *      P_close produces a built-in call.  The last argument (mode)
 *      is optional.  If it is not present an empty string 
 *      is passed. 
 */ 
 
VOID p_close (BOOL func_call, STMT *s)
{ 

    ARG_LIST    *fv;
    ARG_LIST    *mode;

  /*make sure this is a procedure and not a function*/
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "open");

  /*get the filexpr argument*/ 
    fv = need_filexpr(); 

  /*get the mode string*/ 
    if (found (O_COMMA))
        mode = get_expr_arg (string_typ, DEFAULT_TC); 
    else /* no mode string present */ 
        {  
        mode = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        mode->is_xpr = YES; 
        mode->arg.xpr = fill_str_expr ("");    
        } 
    fv->next = mode;
    need (O_RPAREN);
 
  /*fill the statement with the call*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = fv; 
    s->typ.proc.proc_no = F_CLOSE;

}                
        

/*-h-   VOID p_print (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - statement to fill up with the call
 * 
 *      P_print parses a print call and returns the correct statement
 *      Input should be positioned immediately following the left paren.
 *
 *      P_print produces a built-in call.  The arguments are pushed 
 *      in reverse order.  A format record is pushed last, the format 
 *      record describes all of the other arguments.  Fiofct.h describes 
 *      the format record in detail.
 */ 
 
VOID p_print (BOOL func_call, STMT *s)
{ 
    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *fv;
    INT         frec_size;
    
  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "print");        
   
  /*get the filexpr argument*/
    fv = need_filexpr();
    need (O_COMMA);

  /*process all of the arguments*/ 
    args = p_print_args (PRINT, NO, YES, &frec_size);

  /*append the filevar argument to the argument list*/ 
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = fv;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = F_PRINT;
}

/*-h-   VOID p_println (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - statement to fill up with the call
 * 
 *      P_println parses a println call and returns the correct statement.
 *      Input should be positioned immediately following the left paren.
 * 
 *      P_println produces a built-in call.  Arguments are optional, and are
 *      pushed in reverse order.  A format record is pushed last; the format 
 *      record describes all of the other arguments. A newline is added
 *      to the end of the format record. Fiofct.h describes 
 *      the format record in detail.
 */ 
 
VOID p_println (BOOL func_call, STMT *s)
    { 
    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *fv;
    INT         frec_size;

  /*make sure this is a procedure and not a function*/ 

    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "println");        

  /*get the filexpr argument*/
    fv = need_filexpr();

  /*process all of the arguments, if there are any*/ 
    args = p_print_args (PRINT, YES, found (O_COMMA), &frec_size);

  /*append the filevar argument to the argument list*/ 
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = fv;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = F_PRINT;
    }

                                    
/*-h- ARG_LIST *p_println_args( BOOL any_args, INT *frec_size) 
 * 
 *  This calls the p_print_args function with presets to
 *  PRINT and adding a newline.
 */
ARG_LIST *p_println_args( BOOL any_args, INT *frec_size)
    {
    return (p_print_args(PRINT, YES, any_args, frec_size));
    }

/*-h-   ARG_LIST *p_print_args (call, println, any_args, frec_size) 
 * 
 *      WORD        call        - type of call (dlog or print) 
 *      BOOL        println     - YES to add a newline for println
 *      BOOL        any_args    - YES if args are expected
 *      INT         *frec_size  - size of format record (returned)
 * 
 *      P_print_args parses the arguments to a dlog header or 
 *      print built-in.  It returns the list of arguments. 
 */ 
ARG_LIST *p_print_args (WORD call, BOOL println, BOOL any_args, INT *frec_size)
{

    P_FREC      *frec; 
    P_FREC      *format; 
    P_FREC      *lrec;
    ARG_LIST    *carg;
    ARG_LIST    *args;
    ARG_LIST    *frec_arg;
    INT         pos; 

    pos = 0;
    args = (ARG_LIST *)NULL;
    format = lrec = (P_FREC *)NULL;

  /*process all of the arguments*/
    if (any_args) do 
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        carg = p_print_arg (call, pos, frec);
        pos += frec->size + 4;  // 2 for frec::type and 2 for frec::io_call
        if (carg)
            {
            carg->next = args; 
            args = carg;
            }
        add_list (format, lrec, frec);
        }
    while (found(O_COMMA));
    need (O_RPAREN);        
 
  /*add newline to format record if println call*/
    if (println)
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        frec->format = (CAST_OK IO_IREC *) bld_csrec ("\n", &frec->size);
        frec->type = st_to_io (CONSTR_TYPE);
        frec->io_call = call;
        pos += frec->size + 4; // 2 for frec::type and 2 for frec::io_call
        add_list (format, lrec, frec);
        }

  /*build the format argument*/ 
    frec_arg = bld_format_arg (format, pos += 2);  /* leave space for EOR */
 
  /*append the format argument to the argument list*/
    if (args)
        {
        for (carg = args; carg->next; carg = carg->next) 
            ; 
        carg->next = frec_arg; 
        } 
    else /* no arguments */ 
        args = frec_arg;
 
    *frec_size = pos;
    return (args); 
}

/*-h-   VOID sprint (func_call, term) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      E_TERM  term        - expression term to fill up with the call
 * 
 *      Sprint parses a string print call and returns the correct 
 *      expression term.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      Sprint produces a built-in call.  The arguments are pushed 
 *      in reverse order.  A format record is pushed last, the format 
 *      record describes all of the other arguments.  Fiofct.h describes 
 *      the format record in detail.
 */ 
 
VOID sprint (BOOL func_call, E_TERM *term)
{ 
    
    ARG_LIST    *args;
/*    ARG_LIST    *carg;*/
    PROC        *func;
    INT         frec_size;

  /*make sure this is a function and not a procedure*/ 
    if (!func_call) 
        p_error_str (NOT_A_PROCEDURE, "sprint");        

  /*process all of the arguments*/ 
    args = p_print_args (PRINT, NO, YES, &frec_size);

  /*fill the expression term with the call*/ 
    term->typ.base_typ = ST_STRING; 
    func = term->value.vals.func;
    func->proc_no = F_SPRINT; 
    func->args = args; 
    func->typ = term->typ;
}

/*-h-   VOID sinput (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      Sinput parses a string input call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      Sinput accepts a string argument to act as input and any 
 *      number of other arguments that are 'input' from the string.
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the input string.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *              tos ->  input string 
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID sinput (BOOL func_call, STMT *s)
{ 

    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *farg;
    ARG_LIST    *input;
    COUNT       pos;
    P_FREC      *frec;
    P_FREC      *format; 
    P_FREC      *lrec;

    pos = 0;
    args = (ARG_LIST *)NULL;
    format = lrec = (P_FREC *)NULL;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "sinput");        

  /*get the input string*/ 
    input = get_expr_arg (string_typ, DEFAULT_TC);
    need (O_COMMA);

  /*process the rest of the arguments*/
    do 
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        carg = p_input_arg (pos, frec);
        pos += frec->size + 4;  // 2 for frec::type and 2 for frec::io_call
        carg->next = args; 
        args = carg;
        add_list (format, lrec, frec);
        }
    while (found(O_COMMA));
    need (O_RPAREN);        

  /*build the format argument*/ 
    farg = bld_format_arg (format, pos += 2);  /* leave space for EOR */
 
  /*append the format and input string arguments to the argument list*/
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = farg; 
    farg->next = input;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = F_SINPUT;
}

/*-h-   VOID p_input (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      P_input parses a input call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      P_input accepts a filevar argument to specify the input and any 
 *      number of other arguments that are 'input' from the filevar 
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the filevar.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *              tos ->  filexpr (expr)
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID p_input (BOOL func_call, STMT *s)
{ 

    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *farg;
    ARG_LIST    *fv;
    COUNT       pos;
    P_FREC      *frec;
    P_FREC      *format; 
    P_FREC      *lrec;

    pos = 0;
    args = (ARG_LIST *)NULL;
    format = lrec = (P_FREC *)NULL;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "sinput");        

  /*get the filexpr*/ 
    fv = need_filexpr();
    need (O_COMMA);

  /*process the rest of the arguments*/
    do 
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        carg = p_input_arg (pos, frec);
        pos += frec->size + 4;  // 2 for frec::type and 2 for frec::io_call
        carg->next = args; 
        args = carg;
        add_list (format, lrec, frec);
        }
    while (found(O_COMMA));
    need (O_RPAREN);        

  /*build the format argument*/ 
    farg = bld_format_arg (format, pos += 2);  /* leave space for EOR */
 
  /*append the format and filevar arguments to the argument list*/
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = farg; 
    farg->next = fv;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = F_INPUT;
}

/*-h-   VOID p_read (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      P_read parses a read call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      P_read accepts a filevar argument to specify the file and any 
 *      number of other arguments that are read from the filevar 
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the filevar.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *                      tos ->  filexpr (expr)
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID p_read (BOOL func_call, STMT *s)
{ 
    
    ARG_LIST    *fv;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "read");        

  /*get the filexpr*/ 
    fv = need_filexpr();
    need (O_COMMA);

  /*process the rest of the arguments*/
    p_read_args (F_READ, fv, s);
}

/*-h-   VOID p_write (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      P_write parses a write call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      P_write accepts a filevar argument to specify the file and any 
 *      number of other arguments that are written to the filevar 
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the filevar.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *                      tos ->  filexpr (expr)
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID p_write (BOOL func_call, STMT *s)
{ 
    
    ARG_LIST    *fv;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "write");        

  /*get the filevar*/ 
    fv = need_filexpr();
    need (O_COMMA);

  /*process the rest of the arguments*/
    p_write_args (F_WRITE, fv, s);
}

/*-h-   VOID p_aread (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      P_aread parses an aread call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      P_aread accepts an array argument as the source, and any
 *      number of other arguments that are read from the array.
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the array.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *              tos ->  array (lval)
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID p_aread (BOOL func_call, STMT *s)
{ 
    
    ARG_LIST    *arg_array;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "aread");        

  /*get the filevar*/ 
    arg_array = need_array_lval();
    need (O_COMMA);

  /*process the rest of the arguments*/
    p_read_args (F_AREAD, arg_array, s);
}

/*-h-   VOID p_awrite (func_call, s) 
 * 
 *      BOOL    func_call   - YES if called as a function, NO if procedure 
 *      STMT    *s          - stmt to fill with the call
 * 
 *      P_awrite parses a write call and returns the correct 
 *      bif procedure call.  Input should be positioned immediately 
 *      following the left paren.
 * 
 *      P_awrite accepts an array argument to specify the destination and any 
 *      number of other arguments that are written to the array. 
 *      The arguments to the built-in are pushed in reverse order.   
 *      A format record is pushed between the items to be read and 
 *      the array.  The format record describes all of the  
 *      other arguments.  It consists of the types of each of the  
 *      arguments using the constants defined in fiofct.h
 * 
 *              tos ->  array (lval)
 *                      format record (by address) 
 *                      other arguments 
 *                            : 
 *                            :
 */ 
 
VOID p_awrite (BOOL func_call, STMT *s)
{ 
    
    ARG_LIST    *arg_array;

  /*make sure this is a procedure and not a function*/ 
    if (func_call) 
        p_error_str (NOT_A_FUNCTION, "awrite");        

  /*get the filevar*/ 
    arg_array = need_array_lval();
    need (O_COMMA);

  /*process the rest of the arguments*/
    p_write_args (F_AWRITE, arg_array, s);
}

/*-h-   VOID p_read_args (callnum, arg1, s) 
 * 
 *      COUNT       callnum - procedure number (F_READ or F_AREAD)
 *      ARG_LIST    *arg1   - first argument (filevar or array)
 *      STMT        *s      - stmt to fill with the call
 * 
 *      P_read_args parses the arguments to a read procedure call.
 *      Input should be positioned immediately following the first comma.
 */ 
 
VOID p_read_args (COUNT   callnum, ARG_LIST *arg1, STMT *s)
{ 
    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *farg;
    COUNT       pos;
    P_FREC      *frec;
    P_FREC      *format; 
    P_FREC      *lrec;

    pos = 0;
    args = (ARG_LIST *)NULL;
    format = lrec = (P_FREC *)NULL;

    do 
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        carg = p_read_arg (pos, frec);
        pos += frec->size + 4;  // 2 for frec::type and 2 for frec::io_call
        carg->next = args; 
        args = carg;
        add_list (format, lrec, frec);
        }
    while (found(O_COMMA));
    need (O_RPAREN);        

  /*build the format argument*/ 
    farg = bld_format_arg (format, pos += 2);  /* leave space for EOR */
 
  /*append the format and first argument to the argument list*/
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = farg; 
    farg->next = arg1;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = callnum;
}

/*-h-   VOID p_write_args (callnum, arg1, s) 
 * 
 *      COUNT       callnum - procedure number (F_WRITE or F_AWRITE)
 *      ARG_LIST    *arg1   - first argument (filevar or array)
 *      STMT        *s      - stmt to fill with the call
 * 
 *      P_write_args parses the arguments to a write procedure call.
 *      Input should be positioned immediately following the first comma.
 */ 
 
VOID p_write_args (COUNT   callnum, ARG_LIST *arg1, STMT *s)
{ 
    
    ARG_LIST    *args;
    ARG_LIST    *carg;
    ARG_LIST    *farg;
    COUNT       pos;
    P_FREC      *frec;
    P_FREC      *format; 
    P_FREC      *lrec;

    pos = 0;
    args = (ARG_LIST *)NULL;
    format = lrec = (P_FREC *)NULL;

    do 
        {
        frec = (P_FREC *) calloc (1, sizeof (P_FREC));
        carg = p_write_arg (pos, frec);
        pos += frec->size + 4;  // 2 for frec::type and 2 for frec::io_call
        carg->next = args; 
        args = carg;
        add_list (format, lrec, frec);
        }
    while (found(O_COMMA));
    need (O_RPAREN);        

  /*build the format argument*/ 
    farg = bld_format_arg (format, pos += 2);  /* leave space for EOR */
 
  /*append the format and first argument to the argument list*/
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = farg; 
    farg->next = arg1;
 
  /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = callnum;
}

/*-h-   ARG_LIST *bld_format_arg (frec, size) 
 * 
 *      P_FREC      *frec       - format record list 
 *      COUNT       size        - size of all of the format records 
 *                                includes space for the types and 
 *                                the EOR mark 
 * 
 *      Bld_format_arg creates and initializes a symbol for the 
 *      format record.  The symbol is defined as a word right 
 *      now, but should be a word array (defining the format as an 
 *      array would cause the backend to push a length word) 
 */ 
 
ARG_LIST *bld_format_arg (P_FREC *frec, COUNT   size)
{

    DINIT       *di;
    SYMBOL      *sym;
    ARG_LIST    *arg;
    LVAL        *lval;

  /*build the format record*/ 
    di = bld_format_di (frec, size);  
    sym = init_internal_const (size, di); 
    sym->typ.base_typ = ST_WORD;
    add_sym_list (sym);
 
  /*make the format record into an argument*/ 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = NO; 

    arg->arg.lval = lval = (LVAL *) calloc (1, sizeof (LVAL)); 

    lval->sym = sym;        
    lval->typ = sym->typ; 
    lval->offset = (E_TERM *)NULL;
 
    return (arg); 
}

/*-h-   DINIT *bld_format_di (frec, size) 
 * 
 *      P_FREC      *frec       - format records 
 *      COUNT       size        - size of all of the format records
 *                                includes space for the type field 
 *                                and the EOR mark 
 *
 *      Bld_format_di builds a data initialization record that 
 *      corresponds to the format records 
 */ 
 
DINIT *bld_format_di (P_FREC  *frec, COUNT   size)
{ 

    DINIT       *di; 
    DR_OFFSET   *dr;
    WORD        di_len;
    WORD        *dst;
    COUNT       rsize = size;
 
  /*determine the size of the di record and allocate it*/
    if (size & (sizeof(LWORD) - 1))
        rsize += (sizeof(LWORD) - (size & (sizeof(LWORD) - 1)));
    
    di_len = sizeof (DR_OFFSET_H) + rsize
        + sizeof (LWORD); // record terminator.
    di = (CAST_OK DINIT *) calloc (1, sizeof (DINIT_H) + di_len); 
 
  /*fill in the di fields*/
    di->typ = DI_CONST; 
    di->len = di_len;
    di->elem_type = ST_IO_FORMAT;

  /*fill in the offset information*/
    dr = (CAST_OK DR_OFFSET *) di->data; 
    dr->offset = DI_OFFSET | 0; 
    dr->len = size;

  /*copy the data from each format record into the di record*/ 
    dst = (WORD *)dr->data; 
    while (frec) 
        {
        *dst++ = frec->type;
        *dst++ = frec->io_call;
        memcpy ( (BYTE *)dst, (BYTE *)frec->format, frec->size); 
        dst = (WORD *) ((BYTE *)dst + frec->size); 
        frec = frec->next; 
        }

  /*add on the end of record mark*/ 
    *dst++ = IO_EOR;

  /*terminate the data record and the list of offsets*/
    di->data[btow(di->len - 2 * sizeof(WORD))] = 0;
    di->data[btow(di->len - sizeof(WORD))] = 0;

    return (di);

}

/*-h-   DL_FREC *bld_dl_frec (frec, size) 
 *
 *      P_FREC      *frec       - data log argument format records 
 *      INT         size        - size of all of the format records
 *                                includes space for the type field 
 *                                and the EOR mark 
 * 
 *      Bld_dl_frec builds the dlog format record from the list 
 *      of argument format records.  It returns the data log 
 *      format record. 
 */ 
 
DL_FREC *bld_dl_frec (P_FREC *frec, INT size)
{

    WORD    *rec;
    DL_FREC *dl_rec;

  /*allocate and set the dlog format record*/
    dl_rec = (DL_FREC *) calloc (1, sizeof (DL_FREC)); 
    dl_rec->len = size; 
    dl_rec->frec = (BYTE *) calloc (1, size);

  /*copy the data from each format record into the format record*/ 
    rec = (WORD *) dl_rec->frec;    
    while (frec) 
        { 
        *rec++ = frec->type;
        memcpy ( (BYTE *)rec, (BYTE *)frec->format, frec->size); 
        rec = (WORD *) ( (BYTE *)rec + frec->size); 
        frec = frec->next; 
        }

  /*add on the end of record mark*/ 
    *rec++ = IO_EOR;
 
    return (dl_rec); 
}

/*-h-   ARG_LIST *p_print_arg (call, pos, frec)
 * 
 *      WORD        call        - type of call (dlog or print)
 *      WORD        pos         - current position in the format record 
 *                                for the entire print statement
 *      P_FREC      *frec       - format record to fill
 *
 *      Parses the next argument in a print statement and returns 
 *      the next argument.  Frec is filled with the correct format 
 *      information.  Input should be positioned immediately after  
 *      the comma. 
 * 
 *      A pointer to the argument is returned, unless the argument 
 *      is subsumed in the format record (because it is a constant) 
 *      In this case, a NULL is returned;
 */ 
 
ARG_LIST *p_print_arg (WORD    call, WORD    pos, P_FREC  *frec)
{ 
 
    ARG_LIST    *arg;
    E_TERM      *expr;
    BOOL        real_arg;
         
  /*get the expression to be printed*/
    arg = get_expr_arg (all_typ_arrays, FORCE_TYP + SCALAR + NO_CHECK_OBJECT_TYPE);
    expr = arg->arg.xpr;
    if (is_struct_type(expr->typ.base_typ))
        p_error(GENERIC, "boolean_test, float_test, and integer_test cannot be args of print or println, but their fields can be");
 
  /*parse the format specifiers*/
    real_arg = p_print_format (call, pos, expr, frec, (TEXT *)NULL);

    return (real_arg ? arg : (ARG_LIST *)NULL);
} 

/*-h-   BOOL p_print_format (call, pos, expr, frec, key_name)
 * 
 *      WORD        call        - type of call (dlog or print)
 *      WORD        pos         - current position in the format record 
 *                                for the entire print statement
 *      E_TERM      *expr       - expression to be printed
 *      P_FREC      *frec       - format record to fill
 *      TEXT        *key_name   - key name (if any) that should be 
 *                                associated with this argument 
 *                                NULL indicates none.
 *
 *      Parses the current set of format information for the specified 
 *      expression.  Frec is filled with the correct format 
 *      information.  Input should be positioned immediately after  
 *      the expression. 
 * 
 *      YES is returned if the argument needs to be passed to the 
 *      runtime.  NO is returned if the argument was constant and 
 *      thus subsumed in the format record.
 */ 
 
BOOL p_print_format (WORD    call, WORD /* pos*/ , E_TERM  *expr, P_FREC  *frec, TEXT    *key_name)
{ 
    BOOL        real_arg;
    E_TERM      *fw; 
    E_TERM      *precision;
    E_TERM      *line_width;
    WORD        base;
    WORD        flags;
    LCOUNT      confw;
    BASE_TYP    btyp;
    TDEF        typ;
    LWORD       elements;
    SYMBOL      *sym;
    TEXT        key[34];
    INT         key_num;
    TEXT        out_chars[1025];
    UNIT_VAL    unit;
 
    IO_IREC     *irec; 
    IO_RREC     *rrec;
    IO_SREC     *srec;
    IO_LREC     *lrec; 
    IO_BREC     *brec; 
    IO_IAREC    *iarec; 
    IO_RAREC    *rarec;
    IO_SAREC    *sarec;
    IO_LAREC    *larec; 
    IO_BAREC    *barec; 
    IO_CSREC    *csrec;


    typ = expr->typ;
    btyp = typ.base_typ; 
 
  /*initialize the defaults*/ 
    real_arg = YES;
    line_width = fw = precision = (E_TERM *)NULL; 
    base = 0;
    flags = 0;
    unit = U_NONE;

    if (key_name) 
        {
        flags = IO_KEY; 
        strcpy (key, key_name); 
        }

  /*get any modifiers*/ 
    FOREVER
        { 
        if (found (IO_FORMAT_OP))
            { 
            if (fw) 
                p_error (MULTIPLE_FW); 
            if (next_tok() != IO_FORMAT_OP) 
                fw = get_expr (integer_typ, DEFAULT_TC); 
            if (btyp & ST_REAL) 
                { 
                if (found (IO_FORMAT_OP)) 
                    if (next_tok() != IO_FORMAT_OP) 
                        precision = get_expr (integer_typ, DEFAULT_TC);
                } 
            if (found (IO_FORMAT_OP)) 
                {
                if (!(is_list_type(btyp) || is_set_type(btyp) || is_string_type(btyp) || typ.dim))
                    p_error (LINE_WIDTH_INVALID);
                line_width = get_expr (integer_typ, DEFAULT_TC);
                }    
            } 
        else if (found (IO_FLAGS_OP))
            p_form_chars (call, btyp, typ.dim, &base, &flags, &unit, key, out_chars);
        else 
            break; 
        }
            
  /*add the key into the key table and determine its number*/ 
    if (flags & IO_KEY)
        {
        if (!*key) 
            { 
            if (expr->e_type != L_IDENT) 
                p_error_pos (expr->ch_pos, NO_KEY_NAME); 
            strcpy (key, d_find_s_name (expr->value.vals.lval.sym));
            }        
        key_num = add_dlog_key (key);        
        }
    else 
        key_num = 0;

  /*determine the number of elements -- scalar = 0 */
    if (expr->typ.dim) 
        elements = d_size_expr (expr); 
    else 
        elements = 0;

  /*set default base to 10*/ 
    if (!base) 
        base = 10;

  /*make sure that field width, precision, and line width are constants*/
    if (fw) 
        if (!const_typ (fw->e_type)) 
            p_error_pos (BAD_CONST, fw->ch_pos); 
    if (precision)
        if (!const_typ (precision->e_type)) 
            p_error_pos (BAD_CONST, precision->ch_pos); 
    if (line_width) 
        if (!const_typ (line_width->e_type)) 
            p_error_pos (BAD_CONST, line_width->ch_pos);

  /*fill the specific format records*/
    switch (simple_type(btyp)) 
        { 
        case ST_FLOAT: 
        case ST_DOUBLE: 
            if (!(flags & (IO_EXPONENTIAL + IO_FRACTIONAL))) 
                flags |= IO_DEFAULT_FORMAT;
            if (typ.dim) 
                { 
                rarec = (IO_RAREC *) calloc (1, sizeof (IO_RAREC)); 
                rarec->flags = flags; 
                rarec->key = key_num;
                rarec->unit_mod = unit;
                rarec->fw = get_expr_val (fw, 0); 
                rarec->precision = get_expr_val (precision, -1); 
                rarec->lw = get_expr_val (line_width, 0); 
                rarec->elements = (short)elements;                
                frec->format= (CAST_OK IO_IREC *) rarec; 
                frec->size = sizeof (IO_RAREC); 
                } 
            else /* scalar real */
                {
                rrec = (IO_RREC *) calloc (1, sizeof (IO_RREC)); 
                rrec->flags = flags;
                rrec->key = key_num;
                rrec->unit_mod = unit;
                rrec->fw = get_expr_val (fw, 0); 
                rrec->precision = get_expr_val (precision, -1); 
                frec->format= (CAST_OK IO_IREC *) rrec; 
                frec->size = sizeof (IO_RREC); 
                }
            break;
 
        case ST_LWORD: 
        case ST_WORD: 
        case ST_INTEGER: 
        case ST_SHORT:
        case ST_PIN:
        case ST_PIN_GROUP:
        case ST_OBJECT:
            if (typ.dim) 
                { 
                iarec = (IO_IAREC *) calloc (1, sizeof (IO_IAREC)); 
                iarec->flags = flags; 
                iarec->key = key_num;
                iarec->unit_mod = unit;
                iarec->fw = get_expr_val (fw, 0); 
                iarec->base = base; 
                iarec->lw = get_expr_val (line_width, 0); 
                iarec->elements = (short)elements; 
                frec->format = (CAST_OK IO_IREC *) iarec; 
                frec->size = sizeof (IO_IAREC); 
                }
            else /* scalar */
                {
                irec = (IO_IREC *) calloc (1, sizeof (IO_IREC)); 
                irec->flags = flags; 
                irec->key = key_num;
                irec->unit_mod = unit;
                irec->fw = get_expr_val (fw, 0); 
                irec->base = base; 
                frec->format = irec; 
                frec->size = sizeof (IO_IREC); 
                }
            break; 

        case ST_SET: 
        case ST_LIST:
        case ST_PIN_LIST:
            if (typ.dim) 
                { 
                larec = (IO_LAREC *) calloc (1, sizeof (IO_LAREC)); 
                larec->flags = flags; 
                larec->key = key_num;
                larec->fw = get_expr_val (fw, 0); 
                larec->base = base; 
                larec->lw = get_expr_val (line_width, 0); 
                larec->elements = (short)elements; 
                sym = expr->value.vals.lval.sym; 
                if (is_set_type(btyp))
                    larec->size = sym->value.vals.set.setlen; 
                else /* list */
                    larec->size = sym->size;
                frec->format = (CAST_OK IO_IREC *) larec; 
                frec->size = sizeof (IO_LAREC); 
                }
            else /* scalar */
                {
                lrec = (IO_LREC *) calloc (1, sizeof (IO_LREC)); 
                lrec->flags = flags; 
                lrec->key = key_num;
                lrec->fw = get_expr_val (fw, 0); 
                lrec->base = base; 
                lrec->lw = get_expr_val (line_width, 0); 
                frec->format = (CAST_OK IO_IREC *) lrec; 
                frec->size = sizeof (IO_LREC); 
                }
            break; 
 
        case ST_STRING: 
            if (typ.dim) 
                { 
                sarec = (IO_SAREC *) calloc (1, sizeof (IO_SAREC)); 
                sarec->flags = flags;
                sarec->key = key_num;

              // spr 6904 - in an expression with "+" of 2 strings the type of expr is 
              // is ST_STRING but expr->value.vals.lval.sym is NULL
                if (!expr->value.vals.lval.sym)
                    p_error (GENERIC, "String expressions involving unindexed arrays or array slices are not allowed");
                    
                sarec->size = expr->value.vals.lval.sym->size; 

                sarec->elements = (short)elements;
                sarec->lw = get_expr_val (line_width, 0);
                sarec->fw = get_expr_val (fw, 0);
                frec->format = (CAST_OK IO_IREC *) sarec; 
                frec->size = sizeof (IO_SAREC); 
                } 
            else if (const_typ (expr->e_type))  /* string constant */
                {
                confw = get_expr_val (fw, 0);
                // confw is LCOUNT, value.vals.str.slen is COUNT 
                // gnu complains should be fabs
                // but if abs and not cast, 6.9 compiler complains that
                // call is ambiguous -- using bizarre casts to satisfy both
                // compilers (alb) 
                if (fabs ((DOUBLE)confw) < (DOUBLE)expr->value.vals.str.slen)
                    confw = expr->value.vals.str.slen;
                if (confw >= 0)
                    sprintf (out_chars, "%*s", (int)confw, expr->value.vals.str.sptr);
                else
                    sprintf (out_chars, "%-*s", (int)-confw, expr->value.vals.str.sptr);

                csrec = bld_csrec (out_chars, &frec->size);
                csrec->flags = flags;
                csrec->key = key_num;
                frec->format = (CAST_OK IO_IREC *) csrec;
                btyp = CONSTR_TYPE; /* special base type */
                real_arg = NO;
                }
            else  /* scalar string variable */
                {
                srec = (IO_SREC *) calloc (1, sizeof (IO_SREC)); 
                srec->flags = flags;
                srec->key = key_num;
                srec->lw = get_expr_val (line_width, 0);
                srec->fw = get_expr_val (fw, 0);
                frec->format = (CAST_OK IO_IREC *) srec; 
                frec->size = sizeof (IO_SREC); 
                }
            break;

        case ST_BOOLEAN:
            if (typ.dim) 
                { 
                barec = (IO_BAREC *) calloc (1, sizeof (IO_BAREC)); 
                barec->flags = flags;
                barec->key = key_num;
                barec->elements = (short)elements;
                barec->fw = get_expr_val (fw, 0);
                barec->lw = get_expr_val (line_width, 0);

              //leave t_char and f_char 0 (from calloc) if IO_TEXT_SPEC is
              //not specified.  This prevents random characters from getting
              //into the vti file which allows us to better compare vti files
                if (flags & IO_TEXT_SPEC)
                    {
                    barec->t_char = out_chars[0]; 
                    barec->f_char = out_chars[1];
                    }
                frec->format = (CAST_OK IO_IREC *) barec; 
                frec->size = sizeof (IO_BAREC); 
                } 
            else /* scalar */ 
                {
                brec = (IO_BREC *) calloc (1, sizeof (IO_BREC)); 
                brec->flags = flags;
                brec->key = key_num;
                brec->fw = get_expr_val (fw, 0);

              //leave t_char and f_char 0 (from calloc) if IO_TEXT_SPEC is
              //not specified.  This prevents random characters from getting
              //into the vti file which allows us to better compare vti files
                if (flags & IO_TEXT_SPEC)
                    {
                    brec->t_char = out_chars[0]; 
                    brec->f_char = out_chars[1];
                    }
                frec->format = (CAST_OK IO_IREC *) brec; 
                frec->size = sizeof (IO_BREC); 
                }
            break;

        case ST_STRUCT:
            break;
         
        default: panic ("Unknown type in print_call: type=%lx", simple_type(btyp));
        }

    frec->type = st_to_io (btyp);
    if (typ.dim) 
        frec->type |= IO_ARRAY;
    frec->io_call = call;

    return (real_arg);
} 

/*-h-   IO_CSREC *bld_csrec (str, size)
 *
 *      const char       *str     - pointer to string constant
 *      LWORD      *size    - to return size of structure.
 *
 *      Builds an IO_CSREC structure to hold a string constant.
 *      Sets 'size' to the size of the structure, in bytes.
 *      Returns the address of the structure.
 */

IO_CSREC *bld_csrec (const char   *str, LWORD  *size)
    {

    IO_CSREC   *csrec;
    WORD        slen;
    
    slen =  strlen (str);
    *size = sizeof (IO_CSREC_H) + walign (slen);

    csrec = (IO_CSREC *) calloc (1, *size);
    csrec->len = slen;
    strncpy (csrec->str, str, slen);
    return (csrec);
    }

/*-h-   COUNT get_expr_val (expr, deflt) 
 * 
 *      E_TERM      *expr       - constant expression 
 *      COUNT       deflt       - default value 
 * 
 *      Get_expr_val returns the integer value in the constant  
 *      expression.  If there is no expression (expr == NULL) 
 *      the default value is returned 
 */ 
 
COUNT get_expr_val (E_TERM *expr, COUNT deflt)
{ 
    if (expr) 
        return (expr->value.vals.val);
    else 
        return (deflt); 
}

/*-h-   ARG_LIST *p_input_arg (pos, frec) 
 *
 *      WORD        pos         - current position in the format record 
 *                                for the entire print statement
 *      P_FREC      *frec       - format record to fill
 *
 *      Parses the next argument in a input statement and returns 
 *      the next argument.  Frec is filled with the correct format 
 *      information.  Input should be positioned immediately after  
 *      the comma. 
 */ 

ARG_LIST *p_input_arg (WORD /* pos*/, P_FREC *frec)
{ 
    ARG_LIST    *arg;
    BASE_TYP    btyp;
    TDEF        typ;
    E_TERM      *fw;
    WORD        fw_val;
    WORD        flags;
    WORD        base;
    LWORD       elements;
    IO_INGREC   *ingrec; 
    IO_INSREC   *insrec;

/* EYM added three vars to quiet C++ comp */
    TEXT        key[34];
    TEXT        out_chars[1025];
    UNIT_VAL    unit;


  /*get the input argument*/ 
    arg = get_lval_arg (all_typ);
    typ = arg->arg.lval->typ;
    btyp = typ.base_typ; 
 
  /*get any modifiers*/ 
    fw = (E_TERM *)NULL;
    flags = 0;
    base = 0;
    FOREVER 
        { 
        if (found (IO_FORMAT_OP)) 
            { 
            if (fw) 
                p_error (MULTIPLE_FW); 
            if (!is_string_type(btyp)) 
                p_error (FW_INVALID); 
            fw = get_expr (integer_typ, DEFAULT_TC);
            } 
        else if (found (IO_FLAGS_OP))
            p_form_chars (INPUT, btyp, typ.dim, &base, &flags , &unit, key, out_chars);            
        else 
            break; 
        }

  /*determine the number of elements*/ 
    if (typ.dim) 
        elements = num_elements (typ.dim);    
    else /* not an array */ 
        elements = 0; 
 
  /*set the default base to 10*/ 
    if (!base) 
        base = 10; 
 
  /*determine the field width*/ 
    if (fw) 
        { 
        if (const_typ (fw->e_type)) 
            fw_val =(unsigned short) fw->value.vals.val; 
        else /* not a constant */
            p_error_pos (BAD_CONST, fw->ch_pos); 
        } 
    else /* default field width */ 
        fw_val = 0; 
 
  /*fill in the type specific records*/ 
    switch (simple_type(btyp)) 
        { 
        case ST_STRING: 
            insrec = (IO_INSREC *) calloc (1, sizeof (IO_INSREC)); 
            insrec->flags = flags; 
            insrec->fw = fw_val; 
            frec->format = (CAST_OK IO_IREC *) insrec; 
            frec->size = sizeof (IO_INSREC); 
            break; 
 
        default: 
            ingrec = (IO_INGREC *) calloc (1, sizeof (IO_INGREC)); 
            ingrec->flags = flags; 
            ingrec->base = base; 
            frec->format = (CAST_OK IO_IREC *) ingrec; 
            frec->size = sizeof (IO_INGREC); 
            break; 
        }

  /*determine the argument type*/ 
    frec->type = st_to_io (btyp); 
    if (typ.dim) 
        frec->type |= IO_ARRAY;
    frec->io_call = INPUT;
 
    return (arg);
}

/*-h-   ARG_LIST *p_read_arg (pos, frec) 
 *
 *      WORD        pos         - current position in the format record 
 *                                for the entire read call 
 *      P_FREC      *frec       - format record to fill
 *
 *      Parses the next argument in a read call and returns 
 *      the next argument.  Frec is filled with the correct format 
 *      information.  Input should be positioned immediately after  
 *      the comma. 
 */ 

ARG_LIST *p_read_arg (WORD /*pos*/, P_FREC *frec)
{ 
    ARG_LIST    *arg;
    BASE_TYP    btyp;
    TDEF        typ;
    WORD        flags;
    WORD        base;
    E_TERM	*fw;
    IO_RDREC    *grec;

/* EYM added three vars to quiet C++ comp */
    TEXT        key[34];
    TEXT        out_chars[1025];
    UNIT_VAL    unit;


  /*get the read argument*/ 
    arg = getf_lval_arg (all_typ_arrays, SCALAR);
    typ = arg->arg.lval->typ;
    btyp = typ.base_typ; 
 
  /*get any flags*/ 
    flags = 0; 
    fw = (E_TERM *)NULL;

    FOREVER
    	{
       	if (found (IO_FORMAT_OP))
            { 
            if (fw) 
               	p_error (MULTIPLE_FW); 
            if (next_tok() != IO_FORMAT_OP) 
               	fw = get_expr (integer_typ, DEFAULT_TC); 
	    }
    	else if (found (IO_FLAGS_OP))
            p_form_chars (READ, btyp, typ.dim, &base, &flags , &unit, key, out_chars);
	else
            break;
	}

  /*make sure that field width is a constant*/
    if (fw) 
        if (!const_typ (fw->e_type)) 
            p_error_pos (BAD_CONST, fw->ch_pos);
 
  /*determine the argument type*/ 
    frec->type = st_to_io (btyp); 
    if (typ.dim) 
        frec->type |= IO_ARRAY;
    frec->io_call = READ;
 
  /*set the format record*/ 
    grec = (IO_RDREC *) calloc (1, sizeof (IO_RDREC)); 
    grec->flags = flags;
    grec->fw = get_expr_val (fw, 0);
    frec->format = (CAST_OK IO_IREC *) grec;
    frec->size = sizeof (IO_RDREC); 
 
    return (arg);
}

/*-h-   ARG_LIST *p_write_arg (pos, frec) 
 *
 *      WORD        pos         - current position in the format record 
 *                                for the entire read call 
 *      P_FREC      *frec       - format record to fill
 *
 *      Parses the next argument in a write call and returns 
 *      the next argument.  Frec is filled with the correct format 
 *      information.  Input should be positioned immediately after  
 *      the comma. 
 */ 

ARG_LIST *p_write_arg (WORD /*pos*/, P_FREC *frec)
{ 
    ARG_LIST    *arg;
    BASE_TYP    btyp;
    TDEF        typ;
    WORD        flags;
    WORD        base;
    IO_WRREC     *grec;

/* EYM added three vars to quiet C++ comp */
    TEXT        key[34];
    TEXT        out_chars[1025];
    UNIT_VAL    unit;


  /*get the expression to write*/ 
    arg = get_expr_arg (all_typ_arrays, FORCE_TYP + SCALAR);
    typ = arg->arg.xpr->typ;
    btyp = typ.base_typ; 
 
  /*get any flags*/ 
    flags = 0; 
    while (found (IO_FLAGS_OP))
        p_form_chars (WRITE, btyp, typ.dim, &base, &flags , &unit, key, out_chars);

  /*determine the argument type*/ 
    frec->type = st_to_io (btyp); 
    if (typ.dim) 
        frec->type |= IO_ARRAY;
    frec->io_call = WRITE;
 
  /*fill the format record*/ 
    grec = (IO_WRREC *) calloc (1, sizeof (IO_WRREC)); 
    grec->flags = flags;   
    frec->format = (CAST_OK IO_IREC *) grec;
    frec->size = sizeof (IO_WRREC); 
 
    return (arg);
}

/*-h-   VOID p_form_chars (call, typ, dim, base, flags, unit, key, out_chars) 
 * 
 *      WORD        call        - type of call (INPUT, PRINT, READ, WRITE)
 *      BASE_TYP    typ         - base type of the argument
 *      DIM_LIST    *dim        - dim list of the argument
 *      WORD        *base       - base to print in 
 *      WORD        *flags      - format flags 
 *      UNIT_VAL    *unit       - unit identifier, if there is one
 *      TEXT        *key        - key name (returned), a null name 
 *                                indicates no key name specified.
 *      TEXT        *out_chars  - output characters for certain 
 *                                types.  Currently only supported 
 *                                for booleans.  Not valid unless 
 *                                the IO_TEXT_SPEC flag is on
 * 
 *      p_form_chars parses the characters that follow the format 
 *      delimiter in the print statement.  It returns the base and 
 *      IO flags that correspond to the format characters.  The 
 *      base and flags are assummed to be set so that errors can 
 *      be indicated if format specifiers are repeated. 
 */ 
 
VOID p_form_chars (WORD call, BASE_TYP typ, DIM_LIST *dim, WORD *base, WORD *flags, UNIT_VAL *unit, TEXT *key, TEXT *out_chars)
{ 
    TEXT        ch; 
    INT         i;
    TEXT        tmp[20];

  /*process any blanks*/ 
    while (get_char() == ' ') 
        ; 
    back_char();

    FOREVER
        {
        switch (ch = get_char())
            { 
            case 'b': 
            case 'o':
            case 'd': 
            case 'h': 
            case 'B': 
            case 'O': 
            case 'D': 
            case 'H':
                if (!(call & (PRINT + INPUT))) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (*base)
                    p_error_pos (MULTIPLE_BASE, get_ch_pos()); 
                if (!(typ & (ST_INT + ST_PIN + ST_PIN_GROUP + ST_LIST_TYPE + ST_SET + ST_OBJECT))) 
                    p_error_pos (BASE_INVALID, get_ch_pos());
                *base = ch_to_base (ch);
                if (ch == 'h') 
                    *flags |= IO_LOWER_CASE;
                break; 
            case 'Z':
            case 'z':
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & (ST_INT + ST_PIN + ST_PIN_GROUP + ST_OBJECT)))
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "integer, word, or lword");
                *flags |= IO_LEADING_ZEROES; 
                break; 
            case 'E':
            case 'e':
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & ST_REAL)) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "float or double");
                *flags |= IO_EXPONENTIAL; 
                break; 
            case 'F': 
            case 'f':
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & ST_REAL)) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "float or double");
                *flags |= IO_FRACTIONAL; 
                break; 
            case 'I':
            case 'i':
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & (ST_LIST_TYPE + ST_SET))) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "list or set");
                *flags |= IO_NO_DELIMS; 
                break; 
            case 'S':
            case 's':
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & ST_SET)) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "set");
                *flags |= IO_SET_BITS; 
                break; 
            case 'T': 
            case 't': 
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!(typ & (ST_INT + ST_PIN + ST_PIN_GROUP + ST_LIST_TYPE + ST_SET + ST_OBJECT))) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "numeric, list or set"); 
                *flags |= IO_SIGNED; 
                break;
            case 'C': 
            case 'c': 
                if (!(call & PRINT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                if (!dim) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "arrays"); 
                *flags |= IO_COLUMN;                
                break;
            case 'L': 
            case 'l': 
                if (!(call & INPUT)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch); 
                if (!(typ & ST_STRING)) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "strings"); 
                *flags |= IO_INPUT_LINE; 
                break;
            case 'U': 
            case 'u': 
                if (call & (READ | WRITE)) 
                    {
                    if (!(typ & (ST_STRING + ST_LIST + ST_SET)))
                        p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "set, string, or list"); 
                    *flags |= IO_UNFORMAT; 
                    }
                else if (call & PRINT)
                    {
                    if (!(typ & ST_NUMERIC))
                        p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "numeric");
                    need (O_GETS);
                    if ((*unit = get_unit()) == U_NONE)
                        p_error_pos (UNKNOWN_UNIT, get_ch_pos());
                    }
                else
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch); 
                break;

            case 'A': 
            case 'a':
                if (!(typ & ST_BOOLEAN)) 
                    p_error_pos (TYPE_FORMAT_MM, get_ch_pos(), ch, "boolean");
                need (O_GETS);
                need (L_SCON); 
                if (curval.vals.str.slen != 2) 
                    p_error_pos (BAD_BOOL_ALPHA_FMT, get_ch_pos()); 
                *flags |= IO_TEXT_SPEC; 
                strcpy (out_chars, curval.vals.str.sptr); 
                break;

            case 'K': 
            case 'k': 
                if (!(call & DLOG)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch); 
                *flags |= IO_KEY;
                *flags &= ~IO_NOT_KEY;
                if (get_char() == '=') 
                    { 
                    *key = get_char(); 
                    if (!isalpha (*key)) 
                        p_error_pos (BAD_KEY_NAME, get_ch_pos()); 
                    for (i = 1; isalnum (ch = get_char()) || (ch == '_') || (ch == '$'); ) 
                        if (i < MAX_TC_NAME_LEN)
                            key[i++] = ch; 
                    back_char();    
                    key[i] = '\0'; 
                    } 
                else /* no key name specified */ 
                    { 
                    back_char();
                    *key = '\0';            
                    }
                break;

            case 'N': 
            case 'n': 
                tmp[0] = ch;
                switch (ch = get_char()) 
                    { 
                    case 'K': 
                    case 'k': 
                        if (!(call & DLOG))                
                            { 
                            tmp[1] = ch; 
                            tmp[2] = '\0';
                            p_error_pos (UNKNOWN_STR_FORMAT, get_ch_pos()-1, tmp); 
                            }
                        *flags |= IO_NOT_KEY; 
                        *flags &= ~IO_KEY; 
                        break; 
 
                    case 'P': 
                    case 'p': 
                        if (!(call & (PRINT | DLOG)))                
                            { 
                            tmp[1] = ch; 
                            tmp[2] = '\0';
                            p_error_pos (UNKNOWN_STR_FORMAT, get_ch_pos()-1, tmp); 
                            }
                        *flags |= IO_NO_PRINT; 
                        break; 
 
                    default: 
                        tmp[1] = ch; 
                        tmp[2] = '\0'; 
                        p_error_pos (UNKNOWN_STR_FORMAT, get_ch_pos()-1, tmp);
                        break; 
                    }
                break;

            default: 
                if (isalpha (ch)) 
                    p_error_pos (UNKNOWN_FORMAT, get_ch_pos(), ch);
                else /* end of format */ 
                    { 
                    back_char();
                    return; 
                    }
                break; 
            } 
        } 
}    

/*-h-   WORD ch_to_base (ch) 
 * 
 *      TEXT    ch      - format string character 
 * 
 *      Ch_to_base returns the base associated with a particular 
 *      format string character 
 */ 
 
WORD ch_to_base (TEXT ch)
{ 
    switch (ch) 
        { 
        case 'b':   return (2); 
        case 'o':   return (8); 
        case 'd':   return (10); 
        case 'h':   return (16); 
        case 'B':   return (2); 
        case 'O':   return (8); 
        case 'D':   return (10); 
        case 'H':   return (16); 
        default: 
            panic ("unknown base character in ch_to_base: ch='%c'", ch); 
            return (0); 
        } 
}

/*-h-   WORD st_to_io (typ) 
 * 
 *      BASE_TYP    typ     - symbol table base type 
 * 
 *      St_to_io translates between a symbol table type and  
 *      an io type, including the special case of a string constant
 *      (which is not a normal symbol table type).
 */ 
 
WORD st_to_io (BASE_TYP typ)
{ 
    switch (simple_type(typ)) 
        { 
        case ST_INTEGER:    return (IO_INTEGER); 
        case ST_WORD:       return (IO_WORD);
        case ST_LWORD:      return (IO_LWORD); 
        case ST_FLOAT:      return (IO_FLOAT); 
        case ST_DOUBLE:     return (IO_DOUBLE); 
        case ST_SET:        return (IO_SET); 
        case ST_LIST:       return (IO_LIST); 
        case ST_STRING:     return (IO_STRING); 
        case CONSTR_TYPE:   return (IO_CONSTR);
        case ST_BOOLEAN:    return (IO_BOOLEAN); 
        case ST_SHORT:      return (IO_SHORT);
        case ST_PIN:        return (IO_WORD);
        case ST_PIN_GROUP:  return (IO_WORD);
        case ST_PIN_LIST:   return (IO_LIST); 
        case ST_OBJECT:     return (IO_LWORD); 
        case ST_STRUCT:     return (IO_STRUCT); 
        default: 
            panic ("Unknown type in st_to_io: type=%lx", simple_type(typ));
            return (0); 
        } 
}
/****************/
/*-h-   ARG_LIST *need_filevar ()
 * 
 *      Returns a pointer to an argument that describes a 
 *      filevar.  The filevar must be an lvalue 
 */ 
 
ARG_LIST *need_filevar() 
{ 
 
    ARG_LIST *arg;

    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->arg.lval = (LVAL *) calloc (1, sizeof (LVAL));
    need_lval (&integer_typ, arg->arg.lval);
    arg->is_xpr = NO;
    return (arg);       
}
 
/*-h-   ARG_LIST *need_filexpr ()
 * 
 *      Returns a pointer to an argument that describes a 
 *      filexpr. 
 */ 
 
ARG_LIST *need_filexpr() 
{ 
                    
    ARG_LIST *arg;
    WORD    epos;

    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));    

    epos = next_pos();
    arg->arg.xpr = get_expr (integer_typ, DEFAULT_TC); 
    arg->is_xpr = YES;  

    return (arg);
} 
  
/****************/





/*-h-   ARG_LIST *need_array_lval ()
 * 
 *      Returns a pointer to an argument that describes an 
 *      array.  The array must be an lvalue.
 */ 
 
ARG_LIST *need_array_lval() 
{ 
 
    ARG_LIST *arg;

    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->arg.lval = (LVAL *) calloc (1, sizeof (LVAL));
    need_lval (&all_num_array_typ, arg->arg.lval);
    arg->is_xpr = NO;
    return (arg);
} 
 
/*-h-   ARG_LIST *copy_lval_arg (arg) 
 * 
 *      ARG_LIST    *arg      - argument to copy 
 *
 *      Returns a pointer to a copy of arg.  *arg and *arg->arg.lval
 *      are copied.  Any other pointers are left the same 
 */ 
 
ARG_LIST *copy_lval_arg (ARG_LIST *arg)
{ 

    ARG_LIST *narg; 
 
    narg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    *narg = *arg;
    narg->arg.lval = (LVAL *) calloc (1, sizeof (LVAL)); 
    *(narg->arg.lval) = *(arg->arg.lval);    
 
    return (narg);
}

/*-h-   ARG_LIST *need_lval_arg (typ, WORD flags = DEFAULT_TC) 
 * 
 *      TDEF    *typ        - type of lvalue to collect 
 *
 *      Collects an lval argument.  Returns a pointer to the 
 *      argument found 
 */ 
 
ARG_LIST *need_lval_arg (TDEF *typ, WORD /*flags = DEFAULT_TC */)
{ 

    ARG_LIST *arg; 
        
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 

    arg->arg.lval = (LVAL *) calloc (1, sizeof (LVAL));
    need_lval (typ, arg->arg.lval); 

    arg->is_xpr = NO;
 
    return (arg);
}
