/* subs.c - generally useful stuff for LTX2
 *
 *          Copyright 1988 - 1995, LTX Corporation
 *
 * REVISION HISTORY:   most recent  first
 * 
 *  96-07-03    bobg    Changed MULTIPLY_RESOLVED case in err_msg() to read
 *                         "has been" rather than "is been".
 *  95-11-14    bkd     Added INVALID_CLAUSE to err_msg() switch.
 *  01/18/95    Ken     Broke up the chain the right way this time!
 *  01/01/95    Ken     Broke up long dereference chain for gnu 94q4 compiler quirk
 *  03-25-94    alski   Changed setup_error_info to use var args.
 *  14-Apr-93   alb     changed wording for BAD_MODULE_PATH
 *  16-Oct-92   sherryl Added error codes KEY_FOUND_TWICE, NO_VALUE_ARG
 *  29-Apr-92   FLB     Added error UNKNOWN_TMID
 *  25-Mar-92   Sherryl Added error SETUP_NEEDS_VAR_ARG
 *  01-24-92    Ken     Added 'No spg in expression' error message
 *  11/07/91    Wendy   ANSI task force
 *  11/01/91    Wendy   added include/streq.h
 *  07/18/91    Sherryl Added TOO_MANY_SITES and KEY_NOT_ALLOWED,
 *                          ERROR_IN_SITE_KEY error
 *  12/19/90    EYM     Changed parameter 't' to 'tt' in functions.
 *  12/19/90    EYM     Converted into C++
 *  10/01/90    JHP     Increased the size of txt_buf to [MAX_ERR_SIZE]
 *  08/22/90    JHP     Added BAD_PARAM_SC
 *  06/26/90    JHP     Added CONF_PARAMS_ONLY, CONF_ARG_ONLY, ONE_CONF_DIM_ONLY
 *  05/17/90    JHP     Added DIMS_AFTER_SLICE to err_msg()
 *  16-mar-89   NDG     Added BAD_USE_DECL case in err_msg ().
 *  14-mar-89   NDG     Added MULTIPLY_RESOLVED case to err_msg ().
 *  04-Mar-89   NDG     Added UNKNOWN_CLASS case to err_msg ().
 *  02/22/89    JTM     Added BAD_ARRAY_SIZE to list of error messages in err_msg
 *  01-Sep-88   DAW     Added GENERIC case to err_msg ().
 *  29-Aug-88   DAW     Added ALL_OPTIONS case to err_msg ().
 *  26-Aug-88   DAW     Added single quotes to error msg returned by need ()
 *                          and need_id (), & added MULT_OPTION to err_msg ().
 *  03-Aug-88   JFS     Altered "found" to always push back L_EOL.
 *  08-Jul-88   DAW     Fixed BAD_DEVICE error msg to standardize use of quotes.
 *  13-Jun-88   JTM     Removed error message for block storage class declarations
 *  07-Jun-88   JTM     Added error for block storage class declarations
 *  03-Jun-88   JTM     Added error messages for array slicing
 *  05-May-88   NDG     Add error BAD_SHORT_CONST .. BAD_LWORD_CONST in err_msg
 *  05-Apr-88   NDG     Add error UNSIGNED_GT_MAX_INT in function
 *                          err_msg (err) 
 */
 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <setjmp.h>
#include <fcntl.h>

#include "include/subs.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2_error.h"
#include "include/dseg.h"
#include "include/streq.h"
#include "include/statement.h"
#include "include/expr.h"
#include "include/panic.h"
#include "include/ltx2_debug.h"
#include "include/reduce.h"
#include "include/decs.h"
#include "include/align.hxx"

int parse_error_num = 0;



/*-h-   BOOL inset (tt, set)
 *   
 *
 *      LEX_VAL     t       - the lexical item to be looked for
 *      LEX_VAL     *set    - pointer to an array of lexical items that
 *                            comprise the set (terminated by 0)
 *
 *      Is t in set
 */

BOOL inset(LEX_VAL tt, LEX_VAL *set)
    {
    while (*set)
        if (*set++ == tt)
            return (YES);
    return (NO);
    }

 
/*-h-   BOOL need (tt)
 *
 *      LEX_VAL     t       - type of token needed
 *
 *      Need a token type,  Returns yes or no depending on whether
 *      the token was found.  Prints missing message if token not
 *      found
 */
BOOL need(LEX_VAL tt)
    {
    LEX_VAL tx;
    TEXT    txt_buf[MAX_ERR_SIZE];

    if ((tx = get_tok()) == tt)
        return (YES);
    else
        {
        sprintf (txt_buf, "'%s'", lex_txt (tt));
        p_error_pos (MISSING_TOK, curval.pos, cur_lex_txt(tx), txt_buf);
        }
    return(YES);
    }

/*-h-   BOOL need_id (id)
 *
 *      TEXT    *id       - type of token needed
 *
 *      Need an id string.  Returns yes or no depending on whether
 *      the id was found.  Prints missing message if token not
 *      found
 */
BOOL need_id(const char *id)
{
    LEX_VAL tx;
    TEXT    txt_buf[MAX_ERR_SIZE];

    if ((tx = get_tok()) == L_IDENT) { 
        if (streq_nc (curval.vals.id, id)) { 
            return (YES); 
        } 
    } 

    sprintf (txt_buf, "'%s'", id);
    p_error_pos (MISSING_TOK, curval.pos, cur_lex_txt(tx), txt_buf);
    return (NO);
 
}

/*-h-   VOID need_lval (typ, lval, WORD flags = DEFAULT_TC) 
 * 
 *      TDEF    *typ     - type of lvalue needed 
 *      LVAL    *lval    - lvalue found
 * 
 *      Lval describes the l value found.  Appropriate errors 
 *      are issued if an l value of the correct type is not found. 
 */ 
VOID need_lval (TDEF *typ, LVAL *lval, WORD flags /* = DEFAULT_TC */)
{
    E_TERM  *expr;
    COUNT   pos;

  /*get an expression*/
    pos = next_pos();
    expr = get_expr (*typ, flags);
  /*make sure it's an lvalue and not an expression*/ 
    if (!lval_expr (expr)) 
        p_error_pos (LVAL_ONLY, pos);

  /*change the expression into an lval*/ 
    expr_to_lval (expr, lval);
}

/*-h-   VOID get_lval (typ, lval, flags) 
 * 
 *      TDEF    *typ        - type of lvalue needed 
 *      LVAL    *lval       - lvalue found
 *      WORD    flags       - flags that define how the expression 
 *                            should be type checked.  The flags 
 *                            include:
 *              SCALAR          - if a scalar can be substituted 
 *                                for an array
 *              FORCE_TYPE      - force the expression to one type 
 *                                if necessary
 *              NO_CHECK        - just return the expression, don't 
 *                                check it for anything 
 *              ANY_ARRAY       - allow any array dimensions (but don't 
 *                                accept scalars)
 *              CAST_NUMERIC    - Casts any mismatched numeric expressions 
 *                                to the expected type.  Works only 
 *                                on scalars
 *              CAST_WIDER_NUM  - Casts any numeric to the expected 
 *                                type as long as the expected type 
 *                                is wider than the found type.  Works 
 *                                only on scalars
 * 
 *      Lval describes the the l value found.  Appropriate errors 
 *      are issued if an l value of the correct type is not found. 
 */ 
VOID get_lval (TDEF *typ, LVAL *lval, WORD  flags)
{
    E_TERM  *expr;
    COUNT   pos;

  /*get an expression*/
    pos = next_pos();
    expr = get_expr (*typ, flags);

  /*make sure it's an lvalue and not an expression*/ 
    if (!lval_expr (expr)) 
        p_error_pos (LVAL_ONLY, pos);

  /*change the expression into an lval*/
    expr_to_lval (expr, lval);
}

/*-h-   VOID expr_to_lval (expr, lval) 
 * 
 *      E_TERM      *expr       - expression to change into lval 
 *      LVAL        *lval       - place to put resulting lval
 * 
 *      Expr_to_lval changes an expression into an lval.  No 
 *      error checking is done -- expr must be a valid lvalue
 */ 
VOID expr_to_lval (E_TERM *expr, LVAL *lval)
{

    if (expr->e_type == L_IDENT) 
        *lval = expr->value.vals.lval;
    else /* must be vp acc */ 
        {
        lval->typ = expr->value.vals.vp_acc_typ; 
        lval->typ.base_typ |= ST_VP_ACC;
        lval->sym = NULL; 
        lval->offset = NULL; 
        }
}

/*-h-   BOOL lval_expr (expr) 
 * 
 *      E_TERM      *expr       - expression to check for lval 
 * 
 *      Lval_expr checks expr to see if it is a valid lval.  It 
 *      returns YES if it is, NO if it isn't 
 */ 
BOOL lval_expr (E_TERM *expr)
{ 
 
    switch (expr->e_type) 
        {
        case L_IDENT: 
        case K_VP_ACC: 
            return (YES); 
        default: 
            return (NO);
        } 
 
}

/*-h-   E_TERM *need_constant_expr (typ, flags) 
 * 
 *      TDEF        typ         - type of constant expression needed 
 *      WORD        flags       - get_expr flags
 * 
 *      Need_constant_expr gets an expression of the desired type 
 *      and insures that it is a constant 
 */ 
E_TERM *need_constant_expr (TDEF typ, WORD /*flags*/)
{

    E_TERM  *expr;
    WORD    epos;

    epos = next_pos();
    expr = get_expr (typ, DEFAULT_TC); 
    if (!const_typ (expr->e_type)) 
        p_error (BAD_CONST, epos);
    return (expr); 
}

/*-h-   BOOL found (tt)
 *
 *      LEX_VAL     t       - type of token needed
 *
 *      Returns yes or no depending on whether t was found.  If 
 *      t was not found simply does a back_tok and returns. 
 *      
 *      NOTE:  If L_EOL is found, it is pushed back, regardless of
 *      whether it was the desired token.   JFS 3-aug-88
 */
BOOL found (LEX_VAL tt)
    {
    LEX_VAL tx;
    BOOL    result;

    result = ((tx = get_tok()) == tt);
    if (!result || (tx == L_EOL))
        back_tok (tx); 

    return (result);
    }

/*-h-   LEX_VAL next_tok ()
 *
 *      Returns the next token that get_tok will return.
 */

LEX_VAL next_tok () 
{
    LEX_VAL     tx;

    tx = get_tok(); 
    back_tok (tx); 
    return (tx); 
}

/*-h-   LEX_VAL next_tok_id (id)
 *
 *      Returns the next token that get_tok will return.  If the 
 *      next token is an id, its text is copied into id. 
 */

LEX_VAL next_tok_id (TEXT *id)
{

    LEX_VAL     tx;

    tx = get_tok(); 
    if (tx == L_IDENT) 
        strcpy (id, curval.vals.id);
    back_tok (tx); 
    return (tx); 
 
}

/*-h-   BOOL found_id (id)
 *
 *      TEXT    *id         - Text of id that might be needed
 *
 *      Returns yes or no depending on whether id was found. If 
 *      id was not found, simply performs a back_tok and returns.
 *      Comparisons are case indistinct
 */
BOOL found_id(const char *id)
    {
    LEX_VAL     tx;

    if ((tx = get_tok()) == L_IDENT)
        {
        if (streq_nc (curval.vals.id, id))
            {
            return (YES);
            }
        }
 
    back_tok (tx); 
    return (NO);
    }

/*-h-   BOOL found_id_bak (id)
 *
 *      TEXT    *id         - Text of id that might be needed
 *
 *      Returns yes or no depending on whether id was found. If 
 *      id was not found, simply performs a back_tok and returns.
 *      Comparisons are case indistinct
 */
BOOL found_id_bak(const char *id)
    {
    LEX_VAL     tx;

    if ((tx = get_tok()) == L_IDENT)
        {
        if (streq_nc (curval.vals.id, id))
            {
            back_tok (tx); 
            return (YES);
            }
        }
 
    back_tok (tx); 
    return (NO);
    }


/*-h-   VOID warning (s, p)
 *
 *      TEXT        *s      - pointer to warning message
 *      SYMBOL      *p      - symbol that caused the warning
 *
 *      Prints a warning message
 */

VOID warning(TEXT *s, SYMBOL *p)
    {
    printf("Line %d ... warning %s ", (int)lno, s);
    d_print_name(p);
    
    longjmp (parse_jmp, 1);
    }
 

/*-h-   COUNT setup_error_info (COUNT error_no, COUNT pos, ...)
 * 
 *      COUNT       error_no        - proc decl error 
 *      COUNT       pos             - position in line of error 
 * 
 *      Setup_error_info properly fills error_text and error_pos for 
 *      the specified error and returns the error number.
 */ 
              
COUNT setup_error_info (COUNT error_no, COUNT pos, ...)
{                                              
    va_list ap;

    va_start (ap, pos);
    vsprintf (error_text, err_msg (error_no), ap); 
    va_end (ap);
    error_pos = pos;
    return (error_no);
}     

/*-h-   LCOUNT b_size_lval (lv)
 * 
 *      LVAL    *lv         - pointer to l value  
 * 
 *      Returns the size in bytes of the l value 
 */ 
 
LCOUNT b_size_lval (LVAL *lv)
    { 
    SYMBOL  *sym;

    if (lv->typ.dim) 
        return(lv->typ.dim->size * lv->typ.dim->hi);
    else 
    	{
        sym = lv->sym;
        return(sym->size);
    	}
    } 

/*-h-   LCOUNT b_size_sym (sym)
 * 
 *      SYMBOL      *sym        - pointer to symbol
 * 
 *      Returns the size in bytes of the symbol
 */ 
 
LCOUNT b_size_sym (SYMBOL *sym)
{ 
    if (sym->typ.dim) 
        return(sym->typ.dim->size * sym->typ.dim->hi);
    else 
        return(sym->size); 
} 

/*-h-   LCOUNT b_size_expr (e)
 * 
 *      E_TERM      *e      - pointer to expression 
 * 
 *      Returns the size of the expression in bytes 
 */ 
 
LCOUNT b_size_expr (E_TERM *e)
{ 
    if (e->typ.dim) 
        return (e->typ.dim->size * e->typ.dim->hi); 
    else 
        return (get_size(e->typ.base_typ)); 
 
}

/*-h-   LCOUNT d_size_lval (lv) 
 * 
 *      LVAL    *lv     - pointer to lvalue description 
 * 
 *      returns the number of elements in lv 
 */ 
LCOUNT d_size_lval (LVAL *lv)
{ 
    if (lv->typ.dim) 
        return ((lv->typ.dim->size / lv->sym->size) * lv->typ.dim->hi);
    else 
        return (1);
} 
 
/*-h-   LCOUNT d_size_expr (e) 
 * 
 *      E_TERM      *e      - expression 
 * 
 *      Returns the number of elements in the expression 
 */
LCOUNT d_size_expr (E_TERM *e)
{ 
    return (num_elements(e->typ.dim));
} 
 

/*-h-   LCOUNT num_elements (dim) 
 * 
 *      DIM_LIST    *dim        - dimension list 
 * 
 *      Returns the number of elements in the array specified 
 *      by dim 
 */ 
LCOUNT num_elements (DIM_LIST *dim)
{ 
    if (dim) 
        return (dim->hi * num_elements(dim->next)); 
    else 
        return (1); 
}


/*-h-   LCOUNT num_dims (const TDEF &tdef) 
 * 
 *      TDEF &tdef - Symbol
 * 
 *      Returns the number of dimensions in the array specified 
 *      by dim.  Returns zero for a scalar.
 */ 
LCOUNT num_dims (const TDEF &tdef)
    {
    const DIM_LIST *dim = tdef.dim;
    LCOUNT dimCount = 0;

    while (dim != NULL)
        {
        dimCount++;
        dim = dim->next;
        }

    return (dimCount);
}


/*-h-   INT get_decl_size (sym) 
 * 
 *      SYMBOL      *sym        - symbol whose size is desired 
 * 
 *      Get_decl_size returns the declared size of a symbol.  This 
 *      returns bits for sets, characters for strings, words for 
 *      lists and the base size for everything else 
 */ 
INT get_decl_size (SYMBOL *sym)
{ 
    INT     size;

    if (sym->typ.base_typ & ST_SET) 
        return (sym->value.vals.set.setlen); 
    else if (sym->typ.base_typ & ST_LIST_TYPE) 
        return ((sym->size - 2) / 2); 
    else if (sym->typ.base_typ & ST_STRING)
        { 
        size = sym->size - 2; 
        if (size > 255)  
            size = 255;
        return (size); 
        } 
    else /* simple variable */ 
        return (sym->size); 
 
}


/*-h-   ARG_LIST *get_const_arg(base_typ, value)
 * 
 *      BASE_TYP  base_typ  -  base_typ of constant
 *      VALS      value     -  value of constant
 *
 *      Builds an E_TERM representing constant and returns it in an ARG_LIST.
 */ 

ARG_LIST *get_const_arg(BASE_TYP base_typ, VALS *vals)
{
    E_TERM  *expr = (E_TERM *) calloc(1, sizeof(E_TERM));

    memset(expr, 0, sizeof(E_TERM));
    if (base_typ & (ST_INT | ST_BOOLEAN))
        {
        expr->e_type = L_ICON;
        expr->value.vals.val = vals->val;
        }
    else if (base_typ & ST_REAL)
        {
        expr->e_type = L_FCON;
        expr->value.vals.dn = vals->dn;
        }
    else if (base_typ & ST_STRING)
        {
        expr->e_type = L_SCON;
        expr->value.vals.str.slen = vals->str.slen;
        expr->value.vals.str.sptr = vals->str.sptr;
        }

    memset(&expr->typ, 0, sizeof(TDEF));
    expr->typ.base_typ = base_typ;

    ARG_LIST *arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = expr;

    return arg;
}


/*-h-   ARG_LIST *get_expr_arg (typ, flags = DEFAULT_TC)
 * 
 *      TDEF    typ         - type of expression desired 
 *      WORD    flags       - flags that define how to parse the 
 *                            expression -- see get_expr.
 *
 *      Get_expr_arg gets an expression and returns it in an 
 *      arglist 
 */ 
ARG_LIST *get_expr_arg (TDEF typ, WORD flags)
{ 
    ARG_LIST    *arg;
 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = get_expr (typ, flags);    

    return (arg); 
}

/*-h-   ARG_LIST *get_lval_arg (typ)
 * 
 *      TDEF    typ         - type of expression desired 
 *
 *      Get_lval_arg gets an lval and returns it in an 
 *      arglist 
 */ 
ARG_LIST *get_lval_arg (TDEF typ)
{ 
    ARG_LIST    *arg;
    LVAL        *lval;
 
    lval = (LVAL *) calloc (1, sizeof (LVAL)); 
    need_lval (&typ, lval);    
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = NO;
    arg->arg.lval = lval;

    return (arg); 
}

/*-h-   ARG_LIST *getf_lval_arg (typ, flags)
 * 
 *      TDEF    typ         - type of expression desired 
 *      WORD    flags       - flags that define how the expression 
 *
 *      Getf_lval_arg gets an lval and returns it in an 
 *      arglist, it differs from get_lval_arg in that it has 
 *      a type checking flags argument, which it passes on to
 *      get_lval.
 */ 
ARG_LIST *getf_lval_arg (TDEF typ, WORD  flags)
{ 
    ARG_LIST    *arg;
    LVAL        *lval;
 
    lval = (LVAL *) calloc (1, sizeof (LVAL)); 
    get_lval (&typ, lval, flags);    
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = NO;
    arg->arg.lval = lval;

    return (arg); 
}

/*-h-   ARG_LIST *fill_expr_arg (term) 
 *
 *      E_TERM      *term       - expression to put in argument 
 * 
 *      Fill_expr_arg allocates an argument list and fills it 
 *      with the specified expression.  It return the argument 
 *      list. 
 */ 
ARG_LIST *fill_expr_arg (E_TERM *term)
{
    ARG_LIST    *arg;
 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = term;    

    return (arg); 
}

/*-h- ARG_LIST *fill_lval_arg (LVAL *lval)
 * 
 *       *lval -  LVAL to put in the argument
 * 
 *      Fill_lval_arg allocates an argument list and fills it 
 *      with the specified lval.  It return the argument 
 *      list. 
 */
ARG_LIST *fill_lval_arg (LVAL *lval)
{
    ARG_LIST    *arg;
 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr   = NO; 
    arg->arg.lval = lval;    

    return (arg); 
}

/*-h-   VOID fill_proc_call (s, bif, rtyp, args) 
 * 
 *      STMT        *s          - statement to fill 
 *      INT         bif         - built-in to call 
 *      TDEF        rtyp        - return type (0 for none) 
 *      ARG_LIST    *args       - argument list 
 * 
 *      Fill_proc_call fills the specified statement with the 
 *      detail of a built-in procedure call.  The return type 
 *      has to be specified so that the stack is properly cleared 
 *      if the built-in actually has a return type.  The built-in 
 *      is assummed to be internal and so no symbol need be  
 *      specified.  
 */ 
VOID fill_proc_call (STMT *s, INT bif, TDEF rtyp, ARG_LIST *args)
{ 
    s->typ.proc.proc_no = bif; 
    s->typ.proc.typ = rtyp;
    s->typ.proc.args = args; 
    s->typ.proc.proc_def = NULL;  /* internal functions don't have a sym */
}    

/*-h-   BOOL typ_eq (typ1, typ2) 
 * 
 *      TDEF    typ1        - first type to compare 
 *      TDEF    typ2        - second type to compare 
 * 
 *      Typ_eq returns YES if typ1 and typ2 are identical 
 *      NO otherwise 
 */ 
BOOL typ_eq (TDEF typ1, TDEF typ2)
{ 
    DIM_LIST    *dim1; 
    DIM_LIST    *dim2;

  /*check base types*/
    if (typ1.base_typ != typ2.base_typ) 
        return (NO); 
 
  /*make sure all dimensions match*/
    for (dim1 = typ1.dim, dim2 = typ2.dim; dim1 && dim2; dim1 = dim1->next, dim2 = dim2->next) 
        if (dim1->hi && dim2->hi && (dim1->hi != dim2->hi)) 
            return (NO); 
 
  /*make sure there are the same number of dimensions*/
    if (dim1 || dim2) 
        return (NO); 
 
    return (YES); 
}    

/*-h-   BOOL typ_compat (typ1, typ2) 
 * 
 *      TDEF    typ1        - first type to compare 
 *      TDEF    typ2        - second type to compare 
 * 
 *      Typ_compat returns YES if typ1 and typ2 are type compatible.
 *      NO otherwise. 
 */ 
BOOL typ_compat (TDEF typ1, TDEF typ2)
{ 
    DIM_LIST    *dim1; 
    DIM_LIST    *dim2;

  /*check base types*/
    if (!(simple_type(typ1.base_typ) & simple_type(typ2.base_typ)))
        return (NO); 
 
  /*make sure all dimensions match*/
    for (dim1 = typ1.dim, dim2 = typ2.dim; dim1 && dim2; dim1 = dim1->next, dim2 = dim2->next) 
        if (dim1->hi && dim2->hi && (dim1->hi != dim2->hi)) 
            return (NO); 
 
  /*make sure there are the same number of dimensions*/
    if (dim1 || dim2) 
        return (NO); 
 
    return (YES); 
}    

/*-h-   COUNT next_pos () 
 * 
 *      Next_pos returns the position of the next token in the 
 *      line.  Back_tok is used, so another token cannot be put 
 *      back around this routine and curval is lost.
 */ 
COUNT next_pos ()
{ 
    LEX_VAL t; 
    COUNT   pos;
 
    t = get_tok();
    pos = curval.pos; 
    back_tok (t); 
 
    return (pos); 
}    

/*-h-   TDEF cpy_typ (typ) 
 * 
 *      TDEF    typ     - type to return a copy of 
 * 
 *      Cpy_typ returns a new copy of typ.   
 */ 
TDEF cpy_typ (TDEF typ)
{ 
    TDEF        ntyp; 
    DIM_LIST    *dim;
    DIM_LIST    *ndim;
    DIM_LIST    *temp;
 
    ntyp = typ; 
    if (typ.dim) 
        {
        ntyp.dim = ndim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
        *ndim = *(typ.dim);
        for (dim = typ.dim->next; dim; dim = dim->next)    
            { 
            temp = (DIM_LIST *) calloc (1, sizeof (DIM_LIST)); 
            *temp = *dim; 
            ndim->next = temp; 
            ndim = temp; 
            } 
        }

    return (ntyp);
}


/*-h-   BASE_TYP type_of_list(BASE_TYP typ)
 *      BASE_TYP typ   - symbol table base type  
 * 
 *  Return type of list: ST_WORD if simple_type(typ) is ST_LIST,
 *                       ST_PIN if simple_type(typ) is ST_PIN_LIST.
 */ 
 
BASE_TYP type_of_list(BASE_TYP typ)
{ 
    switch (simple_type(typ))
        {
        case ST_LIST:
            return ST_WORD;
        case ST_PIN_LIST:
            return ST_PIN;
        default:
            p_error_str(BAD_TYPE, d_find_type(typ));
            return ST_WORD;
        }
}


/*-h-   TEXT *err_msg (err) 
 * 
 *      COUNT       err       - the error number  
 * 
 *      Returns the error message that corresponds to a  
 *      particular error number.  The first byte of the 
 *      message is the number of variable arguments in the 
 *      message
 * NOTE:                                                        
 *      02/22/89 JTM    Added BAD_ARRAY_SIZE
 *      DAW 08-JUL-88   Fixed BAD_DEVICE error msg to standardize use of quotes.
 *      JTM 03-JUN-88   Added error messages for array slicing
 *      JTM 31-MAY-88   Added new math exception error messages to handle
 *                      floating point exceptions during constant folding.
 */ 
const char *err_msg(COUNT err)
{ 
    switch (err) { 
 
    case UNCLOSED_STMT:     return ("Unclosed %s statement"); 
    case BAD_DEC_POS:       return ("Declaration not allowed here"); 
    case BAD_DATA_TYPE:     return ("Unknown data type: %s"); 
    case UNDEF_VAR:         return ("Undefined variable: %s"); 
    case NO_LOOP:           return ("The %s statement must be inside a for or while loop");
    case TYPE_CONFLICT:     return ("%s and %s are not compatible types"); 
    case BAD_EXPRESSION:    return ("'%s' unexpected in expression: ");  
    case DIV_BY_0:          return ("Divide by constant 0"); 
    case BAD_FLOAT_OP:      return ("'%s' is not a legal float or double operator");
    case BAD_DEVICE:        return ("'%s' is an illegal device for the '%s' test statement"); 
    case UNKNOWN_STMT:      return ("'%s' is not a valid statement: "); 
    case MISSING_TOK:       return ("'%s' found where %s expected"); 
    case UNKNOWN_ARG:       return ("'%s' is not a valid argument to this statement"); 
    case BAD_LVAL_TYPE:     return ("'%s' must be of type %s");
    case WRONG_TYPE:        return ("%s expression found where %s expression expected");
    case BAD_OPTION:        return ("%s is not a valid option for the %s test statement");
    case MULT_OPTION:       return ("'%s' has already been specified.");
    case ALL_OPTIONS:       return ("All %s options have been previously specified.");
    case MULTIPLY_DEF:      return ("%s is already defined"); 
    case MULTIPLY_DEF_C:    return ("The character '%c' is already defined");
    case UNKNOWN_TYPE:      return ("%s is not a valid type");
    case UNDEF_PROC:        return ("%s is not a defined procedure");
    case UNDEF_FUNC:        return ("%s is not a defined function");
    case NOT_A_FUNCTION:    return ("%s is a procedure, not a function");
    case NOT_ARRAY:         return ("'%s' is not an array");
    case BAD_TYPE:          return ("%s is not a valid type here");
    case LVAL_ONLY:         return ("Expressions are not valid here");
    case MULTIPLE_FW:       return ("Multiple field widths are not allowed");
    case MULTIPLE_BASE:     return ("Multiple base fields are not allowed");
    case PRECISION_INVALID: return ("Precision fields are only valid on real types"); 
    case BASE_INVALID:      return ("Base fields are only valid on integer types");
    case CONST_ASSIGN:      return ("Can't assign into constant '%s'");
    case BAD_PARMDEC_POS:   return ("This declaration must be directly nested under a procedure");
    case UNKNOWN_FORMAT:    return ("Unknown format character: '%c'"); 
    case TYPE_FORMAT_MM:    return ("Format '%c' is valid only on %s types");
    case BAD_NESTING:       return ("%s is illegal inside a %s");
    case BAD_POSITION:      return ("The %s statement is not allowed here");
    case BAD_EXEC_POS:      return ("Executable statements are only valid in procedure bodies");
    case NOT_PROC:          return ("%s is not a procedure");
    case NASTY_BASE:        return ("%s is not a valid base");
    case REAL_BASE:         return ("Bases are not allowed on real numbers"); 
    case BAD_NUMBER:        return ("Invalid digits in '%s'");
    case BAD_CHAN_VAL:      return ("%d is not a valid channel number");
    case NOT_A_PROCEDURE:   return ("%s is a function, not a procedure");
    case STRING_TOO_LONG:   return ("Resulting string is greater than 255 characters long");
    case BAD_SET_CONST:     return ("Bad set constant");
    case MULTIPLE_PARMS:    return ("%s is already in the parameter list");
    case NEG_POWER:         return ("Can't take power of a negative number");
    case BAD_BIF_VAL:       return ("Bad constant argument to %s");
    case BAD_LIST_TYPE:     return ("%s is not a valid list type");
    case NO_LIST_TYPE:      return ("Lists require a base type");
    case BAD_LIST_CONST:    return ("Bad list constant");
    case SIZE_ILLEGAL:      return ("For in_out or out parameters: Size is not allowed for lists, sets, or strings that are not arrays");
    case PARM_NOT_DECL:     return ("parameter %s is not declared in %s");
    case ARRAY_MUST_BE_LVAL_ERR: return ("Array expressions are not valid here");
    case BAD_CONST:         return ("Variable item in constant expression");
    case EVEN_ONLY:         return ("Only arrays of even dimension allowed in %s");
    case POSITIVE_SIZE_REQUIRED: return ("Positive integer size needed after '%s'");
    case LINE_WIDTH_INVALID: return ("Line width fields are only valid on arrays, strings, sets and lists");
    case FW_INVALID:        return ("Input field width fields are only valid on strings");
    case BAD_TRAP_LEVEL:    return ("'%s' is not a valid trap level");
    case BAD_DUMMY_NAME:    return ("'%s' is not a valid dummy procedure name");
    case BAD_VP_ACC:        return ("vp_acc type not specified, it must be cast to: %s");
    case MULTIPLE_TYPES:    return ("INTERNAL ERROR: first argument type (%s) not specified");
    case UNKNOWN_USE_DEV:   return ("'%s' device not valid in use statement");
    case UNKNOWN_USE:       return ("'%s' found where module or hardware device expected");
    case MULTIPLY_DEF_USE:  return ("use '%s' already defined");
    case UNDEFINED_TM:      return ("TM '%s' is not defined in a use statement");
    case MISSING_OPTION:    return ("'%s' is required in a %s statement");
    case CANT_INIT_ARRAYS:
        if (parse_error_num)
            return ("Default initialization not permitted for arrays");
        else
            return ("Arrays cannot be initialized");
    case NO_GROUP_TYPE:     return ("Groups require a base type");
    case BAD_GROUP_TYPE:    return ("%s is not a valid group type");
    case BAD_FOR_TYPE:      return ("%s is not a valid type in FOR loops");
    case NO_CONST_FOR:      return ("Can't use constant %s in for loop");
    case BAD_KEY_NAME:      return ("Invalid key name");
    case NO_KEY_NAME:       return ("A key name must be specified for expressions or constants");
    case UNKNOWN_STR_FORMAT:return ("Unknown format specifier: '%s'");
    case BAD_SETUP_ARG:     return ("Setup arguments cannot be expressions");
    case BAD_BOOL_ALPHA_FMT: return ("The boolean alpha format must be exactly 2 chars long (\"<true><false>\")");
    case BAD_ESC_FORMAT:    return ("Hex number must be exactly 2 digits long");
    case UNKNOWN_UNIT:      return ("Unknown unit specifier");
    case BAD_PARAM_TYPE:    return ("'%s' must be of type %s");
    case MISSING_PARAM:     return ("%s parameter is required here");
    case BAD_PARAM_SC:      return ("'%s' must be of storage class '%s'");
    case BAD_FUNC_TYPE:     return ("'%s' must return type %s");
    case TOO_MANY_PARAMS:   return ("'%s' is not expected as a parameter here");
    case BAD_FFT_LEN:       return ("Array length must be a power of 2, and at least %d");
    case CANT_USE_MODULE:   return ("'%s' cannot be used - %s");
    case INVALID_MODULE:    return ("'%s' is not a valid object module or ASCII file");
    case CIRCULAR_USAGE:    return ("'%s' usage is circular");
    case MULTIPLY_DEF_EXT:  return ("'%s' has already been resolved from another module");
    case DUPLICATE_MODULE:  return ("a module with the same leaf name as '%s' has already been used");
    case BAD_MODULE_PATH:   return ("module '%s' does not exist");
    case BLTIN_CONFLICT:    return ("'%s' redefines a builtin symbol");
    case BAD_ARRAY_INDEX:      return ("Array index negative, zero, or too large");
    case UNSIGNED_GT_MAX_INT:  return (" Integer '%s' cannot be greater than 4294967295" );
    case BAD_SHORT_CONST:      return ("Bad short constant; range is -32768 .. 32767");
    case BAD_INTEGER_CONST:    return ("Bad integer constant; range is -2147483648 .. 2147483647");
    case BAD_WORD_CONST:       return ("Bad word constant; range is 0 .. 65535");
    case BAD_LWORD_CONST:      return ("Bad lword constant; range is 0 .. 4294967295 ");

    case BAD_FLOAT_RESULT:     return("Floating point constant operation lost precision");
    case FLOATING_UNDERFLOW:   return("Floating point constant underflowed"); 
    case FLOATING_OVERFLOW:    return("Floating point constant overflowed");
    case FLOATING_OPERAND:     return("Floating constant too large to be converted into destination type");
    
    case NEGATIVE_SLICE:       return("Array slices must have a size greater than zero");
    case BAD_ARRAY_BASE_SIZE:  
        if (parse_error_num == 0)
            return("Size of elements in arrays of sets, lists or strings must be identical in an expression");
        else if (is_string_type(parse_error_num))
            return("Bad argument: String size of multisite strings or string arrays must agree with routine declaration");
        else if (is_list_type(parse_error_num))
            return("Bad argument: List size of multisite lists or list arrays must agree with routine declaration");
        else if (is_set_type(parse_error_num))
            return("Bad argument: Set size of multisite sets or set arrays must agree with routine declaration");
                                
    case NEG_OR_ZERO_STEP:  return ("Negative or zero step in for loop");
    case BAD_STMT_POSITION: return ("The %s statement is not allowed here");
    case UNDECLARED_PARM:   return ("%s is not a parameter");
    case NOT_PARM:          return ("%s is a parameter, it cannot be %s");
    case PROC_IN_PROC:      return ("Procedures cannot be declared inside procedures");

    case BAD_FMT_CHAR:      return ("Illegal format '%c' %s");
    case UNDEF_FMT_CHAR:    return ("'%c' has not been defined as a format character");
    case UNDEF_DP_CHAN:     return ("'%d' has not been defined as a dp channel");
    case BAD_VCTR_FMT:      return ("Invalid vector format %s");
    case BAD_HDR_FMT:       return ("Invalid header format %s");
    case BAD_DP_CHAN:       return ("Invalid dp channel %s");
    case TOO_FEW_IN_AS_CLAUSE: return("%d identifiers seen when %d expected in as clause");
    case WCM_FULL:          return ("The Waveform control memory has been exhausted, please try compaction");
    case REPEATED_CODE:     return ("Microcode type %s %d cannot be repeated in the header");
    
    case BAD_ARRAY_SIZE:    return("Array sizes must be positive integer constants");
    case GENERIC:           return ("%s");
    case UNKNOWN_CLASS:     return ("%s is not a valid class");
    case MULTIPLY_RESOLVED: return ("%s has been multiply resolved from modules that are used by this module" ); 
    case BAD_USE_DECL     : return ("%s cannot be used both as identifier and as initializer " ); 
    case DIMS_AFTER_SLICE : return ("Indices are not allowed after a slice");
    case CONF_PARAMS_ONLY : return ("Conformant dimensions [?] are only allowed on in, in_out, and out parameters");
    case CONF_ARG_ONLY    : return ("%s is not a conformant array"); 
    case ONE_CONF_DIM_ONLY: return ("Only one conformant dimension is allowed");
    case TOO_MANY_SITES:    return ("Specified %d sites. Max allowed: %d");
    case KEY_NOT_ALLOWED:   return ("Key name %s cannot be overridden.");
    case ERROR_IN_SITE_KEY: return ("Site key must be (1) word, (2) no print (!np) (3) last in setup.");
    case SETUP_NEEDS_VAR_ARG: return ("dlog_setup/dlog_setup_mc statement needs at least one variable argument.");
    case UNKNOWN_TMID:      return ("Unknown TM identifier: '%s'");
    case KEY_FOUND_TWICE:   return ("Key '%s' found twice in statement.");
    case NO_VALUE_ARG:      return ("dlog_mc MUST have an array of values as the second argument.");
    case INVALID_CLAUSE:    return ("%s not allowed in a statement using %s");

    case INVALID_MACRO:        return ("Invalid Macro Component");
    case MACRO_DUP_USER_LABEL: return ("Duplicate User Label: '%s'");

    case INCOMPATIBLE_TYPES_IN_LIST: return ("List contains incompatible types: %s and %s");
    case CANT_INIT_PINS:
        if (parse_error_num)
            return ("Default initialization not permitted for pins");
        else
            return ("Pins cannot be initialized");
    case BAD_PIN_SC:        return ("Pin variables cannot be constants or mode variables");

    case MULTIPLE_MULTISITES: return ("Only one 'multisite' allowed in declaration");
    case MUST_BE_MULTISITE:   return ("%s must be a multisite variable");
    case CANT_BE_MULTISITE:   return ("%s cannot be a multisite variable");
    case MULT_SCAL_MSCAL:     return ("%s must be a scalar or a multisite scalar");
    case MULT_SCAL_MSCAL_M1D_1D: return ("%s must be a scalar, multisite scalar or 1-dimensional array or 1-dimensional multisite array");
    case MULT_SCAL_MSCAL_M1D: return ("%s must be a scalar, multisite scalar or one-dimensional multisite array");
    case MULT_MSCAL_M1D:      return ("%s must be a multisite scalar or one-dimensional multisite array");
    case MULT_M1D:            return ("%s must be a one-dimensional multisite array");
    case SCAL_1D:             return ("%s must be a scalar or one-dimensional array");
    case INVALID_SITE:        return ("Site %d is an invalid site. Valid range is 1 to %d");
    case BAD_TMETHOD_DECL:    return ("Bad test method declaration: Only valid declarations are \"test_method module\" and \"test_method args\"");
    case BAD_TMETHOD_DECL_POS:  return ("Test method declarations only permitted in test method modules");
    case NOT_IN_TMETHOD_MOD:  return ("This statement only permitted in test method modules");
    case NOT_IN_TMETHOD_ARGS: return ("This statement only permitted in test_method args");
    case BAD_ENVISION_INIT_EXPR:   return ("Bad initializer: Must be %s or a string containing an enVision expression");
    case NEG_SIZE_RETURN_VAL: return ("Illegal return size (%d): Negative size probably caused by an extremely large array");
    case CANT_DEFAULT_OUTS:   return ("Default initialization not permitted for output arguments");
    case CANT_DEFAULT_LISTS_OR_SETS:  return ("Default initialization not permitted for lists or sets");
    case MULTIPLE_CLASSES:    return ("Only one 'class' allowed in declaration");
    case OBJECTS_CANT_BE_MULTISITE: return ("A string representing an enVision object cannot be multisite");
    case MULTIPLE_TMETHOD_MOD_DECL: return ("Only one test method module declaration allowed");
    case DUP_TMETHOD_MOD:     return ("Duplicate test method module: \"%s\"");
    case BAD_DISPLAY_DIRECTIVE:  return ("Bad display directive.  Use: display if \"ENVISION_EXPRESSION\"");
    case TMETHOD_CALL_PARMS:  return ("Arguments not allowed in test method entry points"); 
    case UNDEF_MUST_BE:       return ("%s is not defined: Must be %s");
    case STRUCT_CLASS_UNDECL_PART: return ("'%s' is not declared in '%s' declaration");
    case STRUCT_ASSIGN:       return ("Cannot assign to '%s'");
    case CONST_FLD_CANT_BE_LVAL:    return ("Cannot assign to %s field of %s.  Use TestTool to assign to this field.");
    case CONST_FLD_CANT_BE_REFPARM: return ("Cannot pass %s field of %s as an in_out or out parameter");
    case TMETHOD_ARG_BAD_DECL: return ("Can only declare test method arguments in a test method module");  
    case TMETHOD_ARG_BAD_SC:  return ("Test method arguments can only be: in, in_out, or out");  
    case TMETHOD_ARG_ONE_PER_LINE: return ("Can only declare one test method argument per line");  
    case STRUCT_FIELD_DUP:    return ("Duplicate struct field: \"%s\"");
    case ID_EXPECTED:         return ("Identifier expected");
    case INDEX_EXPECTED:      return ("Need array index: '%s' is of type '%s'");
    case FIELD_AFTER_SLICE:   return ("Struct field not allowed after a slice");
    case CANT_DEFINE_STRUCT_HERE: return ("Structs can only be defined in environment section");
    case CLASS_VAR_BAD_DECL:  return ("Can only declare class variables in a test method module");  
    case BAD_TMETHOD_MOD_FILE_NAME: return ("\"%s\" cannot be a test method module file: File name must end with \".tmod\"");
    case ILLEGAL_STRUCT_NAME: return ("'%s' not a valid struct name");
    case ETIC_VALUE_EXPECTED: return ("'%s' unexpected: etic arg name must be followed by space(s) and etic arg value");
    case STRUCT_FIELD_BAD_TYPE: return ("Struct fields cannot be sets");
    case MULTISITE_WRONG_POSITION: return ("'%s' must come before type name");
    case STRUCT_INIT_TOO_LARGE: return ("Cannot initialize '%s': Contains strings and is larger than 65537 bytes");
    case FIELD_NOT_IN_STRUCT:   return ("Field '%s' not in '%s'");
    case NOT_ARRAY_LIST_STRING: return ("'%s' is not an array, list, or string");
    case INVALID_TMETHOD_ARG_OBJECT: return ("'%s' is not a valid enVision object for test method args");
    case MODIFIER_WRONG_LOCATION: return ("Modifiers can only appear in test method arguments or return values");
    case MODIFIER_WRONG_TYPE: return ("Modifiers can only be used for double, float, float_test, integer, and string");
    case TEST_STRUCT_MUST_BE_IN_OUT: return ("boolean_test, float_test, and integer_test must be in_out parameters");
    case TEST_STRUCT_REQ_INT_TEST: return ("You must use integer_test to test integer values");
    case TEST_STRUCT_REQ_FLOAT_TEST: return ("You must use float_test to test float or double values");
    case TEST_STRUCT_NO_INDEX: return ("You cannot test_value one element from a float_test or integer_test array");
    case TEST_STRUCT_NO_ARRAY_BRACKET: return ("boolean_test, float_test, and integer_test declarations cannot contain array brackets");
    case TEST_STRUCT_NO_MULTISITE: return ("boolean_test, float_test, and integer_test cannot be multisite");
    case CANT_INIT_TEST_STRUCTS:  
        if (parse_error_num)
            return ("Default initialization not permitted for boolean_test, float_test, and integer_test");
        else
            return ("boolean_test, float_test, and integer_test cannot be initialized");
    case DOT_ONLY_FOR_STRUCTS:  return ("Dot can only be used with boolean_test, float_test, and integer_test variables or arrays");
    case BAD_ARRAY_TYPE: return ("%s arrays cannot be defined");
    case BAD_RETURN_TYPE: return ("%ss cannot be return values");
    case ARRAY_OF_ONLY_FOR_ARGS:  return ("\"array of\" can only be used for arguments");
    case ARRAY_OF_BAD_ARRAY_TYPE: return ("%s arrays cannot be defined \"array of\"");
    case TMETHOD_BAD_TYPE: return ("%ss cannot be test method arguments or return values");
    case NEED_INDEX_BEFORE_DOT: return ("Need array index before '.' since '%s' is an array");
    case NOT_TMETHOD_ARG: return ("'%s' is not a test method argument");
    case NOT_TMETHOD_ARG_NAME: return ("In '%s', you cannot access fields in boolean_test, float_test, and integer_test");
    case NOT_ARRAY_OF_ARG: return ("In '%s', you can only index into an 'array of' test method argument");
    case NOT_ARRAY_OF_ARG_INDEX: return ("In '%s', you can only use the first index of an 'array of' test method argument");
    case TMETHOD_BAD_ARRAY_TYPE: return ("%s arrays cannot be test method arguments or return values");
    case TMETHOD_ARG_NO_OUT_CONF_ARRAY: return ("Output conformant arrays cannot be test method arguments");
    case OBJECT_CANT_BE_LVAL: return ("Cannot assign to a string representing an object.  Use TestTool to assign.");
    case OBJECT_CANT_BE_REFPARM: return ("Cannot pass a string representing an object as an in_out or out parameter");
    case PINS_CANT_BE_MULTISITE: return ("Pins, pin lists, and pingroups cannot be multisite");
    case UNSUPPORTED_TYPE: return ("Unsupported type %s in function");
    case CANT_INIT_OBJECTS:
        if (parse_error_num)
            return ("Default initialization not permitted for objects");
        else
            return ("Objects cannot be initialized");
    case BAD_OBJECT_NAME:  return ("'%s' is not a valid object name");
    case BAD_OBJECT_SC: return ("Objects cannot be constants or mode variables");
    case OBJECT_CONSTRUCTOR_AMBIGUITY: return ("In %s %s function call: More than one function matches user args (see transcript pad)");
    case OBJECT_CONSTRUCTOR_NO_MATCH: return ("Call args do not match any \"%s %s\" function (see transcript pad)");
    case OBJECT_SERVICE_AMBIGUITY: return ("In %s.%s service call: More than one service matches user args (see transcript pad)");
    case OBJECT_SERVICE_BAD_NAME: return ("Service '%s' does not belong to %s objects");
    case OBJECT_SERVICE_NO_MATCH: return ("Call args do not match any '%s.%s' service (see transcript pad)");
    case BAD_ENUM_ENTRY:          return ("Enum entries must be 'identifier' or 'identifier = integer_constant'");
    case ILLEGAL_ENUM_NAME:       return ("'%s' not a valid enum name");
    case WRONG_ENUM:              return ("enum '%s' expression found where enum '%s' expression expected");
    case BUILTIN_ENUM:            return ("enum '%s' is a builtin enum -- cannot redefine");
    case ALREADY_DEFINED_ENUM:    return ("enum '%s' is already defined -- cannot redefine");
    case BUILTIN_STRUCT:          return ("struct '%s' is a builtin struct -- cannot redefine");
    case ALREADY_DEFINED_STRUCT:  return ("struct '%s' is already defined -- cannot redefine");
    case TYPE_NAME_BAD_POS:       return ("Type name '%s' can only appear in declarations");
    case NOT_BG_FUNCTION:         return ("'%s' cannot be executed in a queue_safe procedure or function.");
    case PROC_NOT_Q_SAFE: return("Procedure %s in queue instruction is not declared queue_safe");
    case CALL_NOT_Q_SAFE: return("Procedure %s is not queue_safe and cannot be called from a queue_safe procedure");
    case MULTI_IN_Q_SAFE: return("Multisite declarations are not allowed in a queue_safe routine");
    case MULTI_RET_IN_Q_SAFE: return ("Multisite return types are not allowed in queue_safe functions");
    case GEN_ERR_IN_Q_SAFE: return ("%s are not allowed in a queue_safe routine");
    case GEN_NOT_SUP_Q_SAFE: return ("%s are not yet supported in queue_safe routines");
    case CONF_REQ_IN_Q_SAFE: return ("Input arrays must be conformant in queue_safe routines");
    case GLOBAL_SYM_IN_Q_SAFE: return ("The symbol %s is global and cannot be referenced within queue_safe routines");
    case CLASS_SYM_IN_Q_SAFE: return ("The symbol %s is class data and cannot be referenced within queue_safe routines");
    case TMD_SYM_IN_Q_SAFE: return ("The symbol %s is test method data and cannot be referenced within queue_safe routines");
    case SCALAR_1D:           return ("%s must be a scalar or one-dimensional array");
    case Q_SAFE_PROC_IN_ARG_ASSIGN: return("Cannot assign to '%s': in argument of queue_safe routine");
    case Q_SAFE_PROC_IN_ARG_PASSED_REF: return("Cannot pass '%s' as an in_out or out argument: in argument of queue_safe routine");
    case Q_SAFE_ARRAY_OF_ARG: return("Queue_safe routines cannot accept 'array of' arguments which are multisite or structs");
    case CCTEST_BAD_PHASE_TYPE: return("Phase definition values must be constants or literals");
    case CCTEST_BAD_PHASE_VAL: return("Phase definition values must be greater than 0 and odd");
    case CCTEST_BAD_PHASE_DUP: return("This method already contains a phase definition statement");
    case DIGRF3G_BAD_OUTPUT_DIM: return("The arguments to the bif require an output array size of %s%d");    
    default: panic ("Unknown error number in err_msg: %d", err); 
    }
 
    return ("\0");
}
