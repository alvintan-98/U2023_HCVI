/*  Parse Expressions for Cadence
 *
 *          Copyright 1983 - 1991, LTX Corporation
 */
/*   
 *   REVISION HISTORY : most recent first
 *
 *  02-12-20    son      Modified p_ufactor() to allow casting whole array
 *  02-03-11    phud    Added CAST_OK to LVAL * pointer cast.
 *  02-03-20	duan	added p_extm_array for Open Platform
 *  97-01-31    cmr      SPR#9637: Changed p_ufactor to allow ac in 1st arg of
 *                       SHORT, WORD, INTEGER, or LWORD
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  95-10-11    jfs     Changed maximum list size to MAX_LIST_LEN from symbol.h to
 *                       prevent nasty dseg problems (spr 7590). See p_list and
 *                       p_range.
 *  02-16-95    Ken     Purified reduce...  initialized max_con to 0.
 *  08-03-94    Ken     Fixed Sun alignment problems
 *  07-28-94    Ken     Fixed a nasty memory problem where a constant set, list or string
 *                          is assigned to a variable by copying VAL.  This copies
 *                          the ptr to the definition of the constant which is a NO-NO
 *  06-23-92    SKIP    Modified cast_expression() to set the base type of the new
 *                      expression term, added when typecasting ST_NUMERIC types, to
 *                      the requested base type. The existing code anded the base type
 *                      of the new term ,set to 0 by tree, with the requested base type.
 *                      When the expression was processed by the code generator, 
 *                      A INTERNAL SOFTWARE ERROR was produced by get_size. I needed
 *                      to fix this to support the fix for SPR# 306 in SR4.4.
 *  04-29-92    FLB     Changed routine get_tmid to use new error code UNKNOWN_TMID
 *                          so that the user would be informed which supposed tmid
 *                          is not understood by the compiler.
 *    03/17/92  Ken   : Added constant set & list definitions ie const foo = [1..last]
 *    07/30/91  JHP   : changed p_set() to set the pointer for a set of size
 *                      0 to be NULL
 *    04/07/91  EYM   : Added definition of MAXFLOAT (bsd4.3 <math.h> does not have it )
 *    10/05/90  JHP   : changed get_fnum to make a copy of the result tdef 
 *                      before setting the size field (see 8/23/90 below)
 *    08/23/90  JHP   : changed get_fnum to correctly determine the size field 
 *                      in the returned typ in get_fnum().  If the size field 
 *                      is not filled in, the backend decides its a conf/slice 
 *                      array when it isn't.
 *    08/02/90  JHP   : added lval_to_expr utility routine
 *    05/17/90  JHP   : Added support for slices and conformant arrays: 
 *                          o new array_index that handles slices
 *                          o ty_force changed to correctly handle arrays of 
                              unknown size 
                            o added ty_merge_dims to do above check for ty_force
 *    05/04/90  NDG   : typecast the right term of  BIT_LSHIFT_OP, BIT_RSHIFT_OP,
 *                       BIT_LROTATE_OP, BIT_RROTATE_OP to integer if the left one is a set ( in ty_check() )
 *    10/02/89  NDG   : Added get_tmid()
 *    03/15/89   NDG : replaced a call to  p_error (UNDEF_VAR, name) with
 *                       check_symbol_def( sym )   in p_ufactor()
 *    07-Dec-88  JTM  : Fixed operator precedence for ^ and ~,- operators
 *    07-OCT-88  NDG  : fixed p_ufactor to recognize float(vp_acc) and double(vp_acc)
 *    10-JUN-88  JTM  : Fixed array checking for arrays of sets, lists, and strings not
 *                      to interfere with type checking on BIF and test statements
 *    07-JUN-88  JTM  : Added type checking for arrays of sets, lists and strings to
 *                      include the base type.
 *    03-JUN-88  JTM  : Added slicing to array dimensions
 *    03-JUN-88  JTM  : Changed p_ufactor to detect and reduce constant expressions with typecast operators
 *    02-JUN-88  NDG  : Force p_ufactor to resolve the type of expression for
 *                      the term of a TypeCast operator.
 *    01-JUN-88  NDG  : Fix p_ufactor to recognize TypeCasting of string to numeric 
 *                      as build_in function
 *    24-may-88  NDG  : Fix cast_expression to recognize TypeCast Operators                                              
 *    24-MAY-88  JTM  : Fix comment regarding expression grammar and
 *                      remove redundant code in cast operators and
 *                      added cast operators to ty_check
 *    12-may-88  NDG  : add Type Casting Operators    
 *    10-may-88  NDG  : TYPECAST the expression to ST_INTEGER exactly  in array_index 
 *    05-may-88  NDG  : add range checking for constants in get_expr
 *    19-apr-88  NDG  : add logic for K_STATIC 
 *
 */

#include <util/ltx_trans_path.h>
#include "include/expr.h"

#include <setjmp.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>   
      
#ifndef MAXFLOAT
#define MAXFLOAT HUGE
#endif

#include <string.h>
#include <stdlib.h>
#include "include/mathfct.h"
#include <ctype.h>
#include <assert.h>
                        
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx_std.h"
#include "include/dseg.h" 
#include "include/globals.h" 
#include "include/ltx2_error.h"
#include "include/expr.h"
#include "include/bif.h"
#include "include/util.h"
#include "include/func_tab.h"
#include "include/statement.h"
#include "include/ltx2_debug.h"
#include "include/panic.h"
#include "include/reduce.h"
#include "include/tmid.h"
#include "include/subs.h"
#include "include/gen.h"
#include "include/gen_lib.h"
#include "include/cedsubs.h"
#include "include/proc.h"
#include "include/t_stmts_util.h"
#include "include/decs.h"
#include "include/gsym.hxx"
#include "include/listlib.h"
#include "include/setlib.h"
#include "include/align.hxx"
#include "include/tm_data_types.h"
#include "include/services.hxx"

/* MAX_DATA_TYPE should be the same as in include/extm_common.h */
#define MAX_DATA_TYPE 20
LEX_VAL extm_curly_case = 0;
int all_data[MAX_DATA_TYPE];
LEX_VAL count_all_data;
extern LEX_VAL extm_longjmp_case;

/******************************************************************************/

PRIVATE  DIM_LIST        *p_index (LVAL *lval, DIM_LIST *dim, INT  dim_num, E_TERM **index, E_TERM **size);
PRIVATE  E_TERM          *p_variable(SYMBOL *sym, TEXT *name, COUNT pos);
PRIVATE  E_TERM          *p_expr();
PRIVATE  E_TERM          *p_factor();
PRIVATE  E_TERM          *p_math_expr();
PRIVATE  E_TERM          *p_power_term();
PRIVATE  E_TERM          *p_simple_bool();
PRIVATE  E_TERM          *p_simple_expr();
PRIVATE  E_TERM          *p_term();
PRIVATE  E_TERM          *p_ufactor();
PRIVATE  E_TERM          *p_bool_factor();
PRIVATE  E_TERM          *array_cast(E_TERM *p, TDEF typ, INT func_no);
PRIVATE  E_TERM          *array_cast(E_TERM *p, TDEF typ, INT func_no);

/******************************************************************************/

/******************************************************************************/
/*
 *  EXPRESSIONS:
 *
 *  Expression      ::= simple_boolean_expr {OrOp simple_boolean_expr}
 *
 *  simple_boolean_expr :== boolean_factor {AND boolean_factor}
 *
 *  boolean_factor  :== {NOT} math_expression
 *                      
 *  math_expression :== SimpleExp {RelOp SimpleExp}
 *
 *  SimpleExp       ::= Term {AddOp Term}
 *
 *  Term            ::= Factor {MulOp Factor}
 *
 *  Factor          ::= ['+'|'-'|NOT|~]Ufactor
 *
 *  Ufactor         ::= VarId 
 *                  |   Constant 
 *                  |   TypeCastID '('Expression')'        
 *                  |   FunctionId [ActualParam]
 *                  |   vp_acc
 *                  |   '('Expression')'
 *                            
 * NOTE: ActualParam can be empty one routines without parameters
 *  ActualParam     ::= '('[ExpList]')'
 *
 *  ExpList         ::= Expression {',' Expression}
 *
 *  AddOp           ::= '+' | '-' | '|' | '<<' | '>>' | '<-' | '->' | %
 *
 *  MulOp           ::= '*' | '/' | MOD | '&'
 *
 *  RelOp           ::= '==' | '=' | '#' | '<>' | '<' | '<=' | '>' | '>='
 */
 

/* set of Type Casting ops
 */ 
LEX_VAL TypeCast_set[] = {SHORT_OP, INTEGER_OP, WORD_OP, LWORD_OP, FLOAT_OP,
                           DOUBLE_OP, ROUND_OP, 0} ;

/* set of Power ops 
 */ 
LEX_VAL pow_set[] = {POWER_OP, 0};

/*  set of MulOps
 */
LEX_VAL mul_set[] = {MULTIPLY_OP, DIVIDE_OP, MOD_OP, BIT_AND_OP, 0};

/*  set of AddOps
 */
LEX_VAL add_set[] = {ADD_OP, SUBTRACT_OP, BIT_OR_OP, BIT_LSHIFT_OP, 
                     BIT_RSHIFT_OP, BIT_LROTATE_OP, BIT_RROTATE_OP, 
                     BIT_XOR_OP, 0};

/*  set of RelOps
 */
LEX_VAL rel_set[] = {EQUALITY_OP, OLD_EQUALITY_OP, GREAT_OP, GREATEQ_OP, LESS_OP,  
                     LESSEQ_OP, NOTEQ_OP, INCLUSION_OP, 0};

/* set of MulBoolOps
 */
LEX_VAL mulbool_set[] = {BOOL_AND_OP, 0};
 
/* set of AddBoolOps 
 */ 
LEX_VAL addbool_set[] = {BOOL_OR_OP, BOOL_XOR_OP, 0}; 

/* Flag that signifies that multiple-type nodes remain in 
 * the current expression tree 
 */ 
BOOL m_types    = NO;
 

/*-h-   E_TERM *get_tmid () 
 *
 *
 *  return a parsed tmid expression
 *
 */
EXPORT E_TERM *get_tmid()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   tm_id;

    TEXT    temp_buff[MAX_TC_NAME_LEN + 1];
    COUNT   i; 
     
    m_types = NO;

    if ((t = get_tok()) != L_IDENT ) 
        p_error(GENERIC,"TM identifier expected in get_tmid");
    else 
        {
        strcpy (temp_buff, curval.vals.id);
        for (i=0; temp_buff[i] != '\0'; i++)
        if(isupper(temp_buff[i])) temp_buff[i] = tolower (temp_buff[i]);

        if (!(tm_id = tmname_to_tmid (temp_buff))) 
            p_error(UNKNOWN_TMID, curval.vals.id);
        }
     
    p = tree (L_TMID, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL); 
    p->typ.base_typ = ST_TMID;
    p->value.vals.val =  (LCOUNT)tm_id;
 
    set_error_pos (-1);
    return (p);
    }   
    

/*-h-   E_TERM *get_expr (desired_type, flags) 
 *
 *      TDEF    desired_type  - type of expression desired
 *
 *      WORD    flags       - (Defined in ltx2.h) flags that define how the
 *                            expression should be type checked.  The flags 
 *                            include:
 *
 *              SCALAR          - if a scalar can be substituted 
 *                                for an array
 *              FORCE_TYP       - force the expression to one type 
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
 *              NO_MULTISITE    - The multisite modifier is not legal
 *              ARRAY_MUST_BE_LVAL - An array must be an lval, not an 
 *                                   arbitrary expression 
 *              MULTIHACK       -  Allow a one-dimensional multisite array to be 
 *                                 matched with a regular one-dimensional array
 *              NO_CHECK_OBJECT_TYPE - Don't check object types
 *
 *       Return a parsed and reduced expression of an asked for type
 *
 * NOTE:        
 *      29-JUL-88   JTM     Added initializer for m_types to NO so that an error
 *                          isn't propogated onto the next expression 
 */

E_TERM *get_expr(TDEF desired_type, WORD flags)
    {
    E_TERM  *p;
    BASE_TYP e_typ;
    COUNT   expr_pos; 
    LEX_VAL t;
    TEXT    typ_text[256];

    m_types = NO;

    if (!desired_type.base_typ && !(flags & NO_CHECK))
        panic ("invalid expression request typ == 0 in get_expr\n");

    // Remember where the expression starts.
    t = get_tok(); 
    expr_pos = curval.pos;
    back_tok(t); 

    p = ty_check(reduce_expr(p_expr()));
    set_error_pos (expr_pos);

    // Set 'e_typ' to the base type of the expression.
    e_typ = p->typ.base_typ;
    
    // Check for various kinds of type mismatches
    if (!(flags & NO_CHECK))
        {
        // In order to facilitate pins in Cadence, we generally want to allow
        // multisite expressions even when the desired type (typ) passed to
        // get_expr() does not explicitly have the ST_MULTISITE modifier set.
        // This (i) allows existing syntax to accept multisite expressions and
        // (ii) prevents the list of global TDEFs in globals.cxx from doubling
        // in size!
        //
        // Disallowing multisite expressions must be done explicitly via the
        // NO_MULTISITE flag.
        
        // Check for the multisite modifier...
        if (flags & NO_MULTISITE)  // If we DON'T want a multisite expression...
            {
            if (is_multisite_type(e_typ)) // ...and it is one, bail out.
                {
                strcpy (typ_text, d_find_types(p->typ));
                p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
                }
            // Get the intersection of the expression type and the desired types.
            e_typ &= desired_type.base_typ;
            }
        else // We want to allow multisite and "array of" expressions
            {
            // Get the intersection of the expression type and the desired
            // types.  Make sure the "multisite" and "array of" modifiers are 
            // considered desired.
            e_typ &= (desired_type.base_typ | ST_ARRAY_OF | ST_MULTISITE);
            }

        // If expression type contains none of the desired types.
        if (simple_type(e_typ) == 0)
            {
            // If both types are scalars and we want to cast to another type.
            // This cannot happen with a multisite expression.
            if (!desired_type.dim && !p->typ.dim &&
                (flags & (CAST_NUMERIC + CAST_WIDER_NUM))) 
                {
                p = cast_expression (desired_type, p, flags);
                e_typ = p->typ.base_typ & desired_type.base_typ; 
                }
            else if (flags & ENVISION_INIT_EXPR)  // Allow string initializers,
                {                                 // only used by parse_init()
                if (!(p->typ.base_typ & ST_STRING))  
                    {
                    strcpy(typ_text, d_find_types(desired_type));
                    p_error_str(BAD_ENVISION_INIT_EXPR, typ_text);
                    }
                e_typ = p->typ.base_typ;
                }
            else // This is a type check error.
                {
                if (is_type_name(p->typ.base_typ))
                    p_error(TYPE_NAME_BAD_POS, get_type_name(p->typ));
                strcpy (typ_text, d_find_types(p->typ));
                p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
                }
            }

        // It is doubtful that this would be a multisite type.
        if (e_typ == ST_VP_ACC) 
            { 
            if (!(p->value.vals.vp_acc_typ.base_typ & desired_type.base_typ)) 
                { 
                strcpy (typ_text, d_find_types (p->value.vals.vp_acc_typ)); 
                p_error (WRONG_TYPE, typ_text, d_find_types (desired_type)); 
                }
            p->value.vals.vp_acc_typ.base_typ &= desired_type.base_typ;
            }

        // Do not allow array of types with multisite
        if ((flags & QUEUE_ARG) && is_array_of_type(e_typ) ) 
            { 
            if (is_multisite_type(e_typ) || is_struct_type(e_typ) ) 
                { 
                p_error (Q_SAFE_ARRAY_OF_ARG); 
                }
            }

	// For a queue procedure statement, can be a single site or multisite expression.
	if (!is_multisite_type(desired_type.base_typ) &&  // param is not multisite
	    (flags & QUEUE_ARG) &&                        // param can be slice of multisite arg
	    is_multisite_type(p->typ.base_typ))           // arg is in fact multisite
	    {
	        // base types must agree
	        if (simple_type(p->typ.base_typ) != desired_type.base_typ)
		    {
		    strcpy (typ_text, d_find_types(p->typ));
		    p_error (WRONG_TYPE, typ_text, d_find_types (desired_type));
		    }
	    }

        if (desired_type.dim && p->typ.dim)    // If both types are arrays...
            {
            if (!(flags & ANY_ARRAY)) // If we are NOT allowing any array dimensions.
                 {
                 // Check base for complex types.
                 if (is_list_type(e_typ) ||is_set_type(e_typ) ||is_string_type(e_typ))
                     check_base_size (desired_type, p->typ);

                  // Make sure dimensions are identical (checking is looser 
                  // if MULTIHACK  or QUEUE_ARG flags are set--see comment).
                  check_dims (&desired_type, &p->typ, (flags & (MULTIHACK | QUEUE_ARG)));

                  // Check multisite agreement--only need to check when both
                  // types are arrays. 
                  if ((flags & MULTISITE_AGREE) && 
                       !multisite_agree(e_typ, desired_type.base_typ))
                      {
                      strcpy (typ_text, d_find_types(p->typ));
                      p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
                      }

                  // Check is_array_of agreement--only need to check when both
                  // types are arrays 
                  if ((flags & ARRAY_OF_AGREE) &&
                       !array_of_agree(e_typ, desired_type.base_typ))
                      {
                      strcpy (typ_text, d_find_types(p->typ));
                      p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
                      }
                 }
            }
        else if ((desired_type.dim && !p->typ.dim && !(flags & SCALAR)) ||
                 ((!desired_type.dim && p->typ.dim) &&  
                  !((flags & QUEUE_ARG) && (is_multisite_type(p->typ.base_typ)))))
            { 
            if (!(e_typ & ST_VP_ACC))
                {
                strcpy (typ_text, d_find_types(p->typ)); 
                p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type)); 
                }
            }    
        else if (is_object_type(desired_type.base_typ) 
                 && is_object_type(p->typ.base_typ)
                 && desired_type.object_type != p->typ.object_type
                 && !(cur_stmt->flags & STMT_NO_CHECK_OBJ)
                 && !(flags & NO_CHECK_OBJECT_TYPE))
            { 
            strcpy (typ_text, d_find_types(p->typ));
            p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
            }    

        // Do lval check if needed 
        if ((flags & ARRAY_MUST_BE_LVAL) && p->typ.dim && !lval_expr(p))
            p_error(ARRAY_MUST_BE_LVAL_ERR);
        }

    // Check for different enums.
    if (is_enum_type(desired_type.base_typ) && is_enum_type(p->typ.base_typ) 
        && desired_type.gsym && p->typ.gsym && desired_type.gsym != p->typ.gsym)
        {
        strcpy (typ_text, d_find_types(p->typ));
        p_error_2str (WRONG_ENUM, p->typ.gsym->get_sym()->name, 
                      desired_type.gsym->get_sym()->name);
        }

    // Check for different structs.  Don't use "is_struct_type(desired_type.base_typ)
    // because functions like println allow all types including any ST_STRUCT type.
    // NOTE: In the future: If a function works just with ST_STRUCTs and can take
    //       any STRUCT, then this check must be modified (probably by adding a 
    //       new flags constant ANY_STRUCT).
    if (is_struct_type(desired_type.base_typ) && is_struct_type(p->typ.base_typ) 
        && desired_type.gsym && p->typ.gsym && desired_type.gsym != p->typ.gsym)
        {
        strcpy (typ_text, d_find_types(p->typ));
        p_error_2str (WRONG_TYPE, typ_text, d_find_types(desired_type));
        }

    // Force the expression to the result type if necessary.
    if (flags & FORCE_TYP)
        e_typ = one_type(e_typ);

    p->typ.base_typ = e_typ;

    if (m_types && !mtypes(e_typ))  
        { 
        panic ("Mtypes is set in get_expr");
        force_one_ty (p);
        m_types = NO; 
        } 
 
    set_error_pos (-1);
    return (p);
    }   


/*-h-   E_TERM *cast_expression (typ, p, flags) 
 * 
 *      TDEF        typ         - desired resulting type 
 *      E_TERM      *p          - expression to cast 
 *      WORD        flags       - flags to get_expr
 * 
 *      Cast_expression calls the correct TypeCast operators or 
 *      built-in to cast p to the desired type.  
 *      Both the desired type and the type of p must be numeric 
 *       (unless CAST_STRING is specified).
 *      P cannot be an array. 
 * NOTE:
 *      JTM     27-JUN-88   Fixed cast_expression to not call find_typecast op on all constants
 *      JTM     20-JUN-88   Added a call to reduce_expr on the resulting
 *                          expression so that constants can be reduced correctly
 *                          also, any constant being typecast must call reduce_expr
 *                          to avoid doing it at run time
 */ 
 
E_TERM *cast_expression (TDEF typ, E_TERM *p, WORD flags)
    { 
 
    SYMBOL      *bif; 
    E_TERM      *term;
    ARG_LIST    *arg;
    TEXT        typ_text[256];
    FUNC_DESCR  *fdescr; 
    BOOL        reduce;
    LEX_VAL     TypeCastOperator;

  /* check that typecasting really does need to be done */
                                                          
    if (p->typ.base_typ == typ.base_typ)
        return (p);

  /*make sure each type specifies exactly one type*/ 
    typ.base_typ = one_type (typ.base_typ); 
    p->typ.base_typ = one_type (p->typ.base_typ);

  /*make sure only numeric types are involved*/ 
    if (!(flags & CAST_STRING) && (!(typ.base_typ & ST_NUMERIC)  
        || (!(p->typ.base_typ & ST_NUMERIC)))) 
        {
        strcpy (typ_text, d_find_types(p->typ));
        p_error_2str (WRONG_TYPE, typ_text, d_find_types (typ));
        }        

  /*if only casting wider, check widths*/ 
    if (flags & CAST_WIDER_NUM) 
        if (type_width (typ.base_typ) < type_width (p->typ.base_typ)) 
            { 
            strcpy (typ_text, d_find_types (p->typ)); 
            p_error_2str (WRONG_TYPE, typ_text, d_find_types (typ));
            }   
  /*process numeric typecasting */
    if (typ.base_typ & ST_NUMERIC)
       { 
       TypeCastOperator = find_typecast_operator( typ.base_typ ) ;
       term = tree (TypeCastOperator, p->ch_pos, p, (E_TERM *)NULL); 
       /* 
          Modified line below to set the base type of the new term to the
          base of type of the desired type instead of "anding" with the desired 
          base type. The new term allocated by tree has the base type zeroed, and
          the result of the "and" with desired base type resulted in a base type of 0.
          This caused the code generator to have kittens!!.
            Just in case this introduces a new bug the old line of code read:
                term->typ.base_typ &= typ.base_typ;
            SKIP 06/23/92
        */
       term->typ.base_typ = typ.base_typ;

       return ( reduce_expr(term) );
       }

  /*find the right built-in to do the cast*/
    bif = find_typecast_bif (typ.base_typ); 
    fdescr = bif->value.vals.bif;
 
  /*initialize the new term*/
    term = tree (FUNC_CALL, p->ch_pos, (E_TERM *)NULL, (E_TERM *)NULL); 

  /*turn the expression into an argument*/
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = p;     

  /*try to reduce the function*/
    reduce = reduce_func (term, fdescr, arg);

  /*if didn't reduce, fill up the function descriptor*/
    if (!reduce) 
        {
        term->value.vals.func = (PROC *) calloc (1, sizeof(PROC));        
        term->value.vals.func->args = arg;
        term->value.vals.func->proc_no = get_fnum (fdescr, p->typ, &term->typ);
        term->value.vals.func->proc_def = bif;
        alignCopyStruct(&term->typ, &term->value.vals.func->typ, sizeof(TDEF));
        }
    else 
        term->typ.base_typ &= typ.base_typ;

    return (term); 

    }            

 /*-h-   E_TERM *cast_expr_to_numeric( p, typ) 
 * 
 *      E_TERM      *p          - expression to cast 
 *      TDEF        typ         - desired resulting type 
 * 
 *      Cast_expr_to_numeric calls the correct built-in to cast p to the desired type.  
 *      The desired type must be numeric , AND type of p NON numeric (string,set,...)
 *      P cannot be an array. 
 */ 
 
E_TERM *cast_expr_to_numeric (E_TERM *p, TDEF   typ)
    { 
 
    SYMBOL      *bif; 
    E_TERM      *term;
    ARG_LIST    *arg;
    TEXT        typ_text[256];
    FUNC_DESCR  *fdescr; 
    BOOL        reduce;

  /*make sure the correct types are involved*/ 
    if ( (p->typ.base_typ & ST_NUMERIC) || (!(typ.base_typ & ST_NUMERIC)) )
       {
       strcpy (typ_text, d_find_types(p->typ));
       p_error_2str (WRONG_TYPE, typ_text, d_find_types (typ));
       }        

  /*make sure each type specifies exactly one type*/ 
    typ.base_typ = one_type (typ.base_typ); 
 

  /* find the right built-in to do the cast*/
     bif = find_typecast_bif (typ.base_typ); 
     fdescr = bif->value.vals.bif;
    
  /* initialize the new term*/
     term = tree (FUNC_CALL, p->ch_pos, (E_TERM *)NULL, (E_TERM *)NULL); 

  /* turn the expression into an argument*/
     arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
     arg->is_xpr = YES; 
     arg->arg.xpr = p;     
                   
  /* try to reduce the function*/
     reduce = reduce_func (term, fdescr, arg);

  /* if didn't reduce, fill up the function descriptor*/
     if (!reduce) 
        {
        term->value.vals.func = (PROC *) calloc (1, sizeof(PROC));        
        term->value.vals.func->args = arg;
        term->value.vals.func->proc_no = get_fnum (fdescr, p->typ, &term->typ);
        term->value.vals.func->proc_def = bif;
        alignCopyStruct(&term->typ, &term->value.vals.func->typ, sizeof(TDEF));
        }
     else 
        term->typ.base_typ  = typ.base_typ;

     return (term); 
    }


/*-h-   WORD type_width (typ) 
 * 
 *      BASE_TYP    typ        - base type 
 * 
 *      Type_width returns an arbitrary number that defines the 
 *      'width' of the specified type.  Width refers to which way 
 *      types get cast when doing implicit type casting.  In general
 *      types with larger sizes have larger widths.  The width of 
 *      a type has no real meaning except for comparing against  
 *      other widths 
 */ 
 
WORD type_width (BASE_TYP typ)
    { 
 
    switch (simple_type(typ)) 
        {
        case ST_BOOLEAN:    return (1);
        case ST_WORD:       return (2); 
        case ST_SHORT:      return (2); 
        case ST_INTEGER:    return (3); 
        case ST_LWORD:      return (3); 
        case ST_FLOAT:      return (4); 
        case ST_DOUBLE:     return (5); 
        default: 
            panic ("unknown type: %40X in type_width", typ); 
            return (0); 
        } 
    }


/*-h-   LEX_VAL find_typecast_operator (typ)
 * 
 *      BASE_TYP    typ         - base type to cast to
 * 
 *      Find_typecast_operator returns the tytpecast operator 
 *      that translates into typ.   
 */ 
 
LEX_VAL find_typecast_operator (BASE_TYP typ)
    { 

    switch (simple_type(typ)) 
        { 
        case ST_WORD:       return (WORD_OP);
        case ST_SHORT:      return (SHORT_OP);
        case ST_LWORD:      return (LWORD_OP); 
        case ST_INTEGER:    return (INTEGER_OP);
        case ST_FLOAT:      return (FLOAT_OP); 
        case ST_DOUBLE:     return (DOUBLE_OP);        
        default: 
            panic ("unknown type %04X in find_typecast_operator", typ); 
            return (K_NULL); 
        } 
    }


/*-h-   SYMBOL *find_typecast_bif (typ)
 * 
 *      BASE_TYP     typ         - base type to cast to
 * 
 *      Find_typecast_bif returns the built-in function 
 *      that translates into typ.   
 */ 
 
SYMBOL *find_typecast_bif (BASE_TYP typ)
    { 

    switch (simple_type(typ)) 
        { 
        case ST_WORD:       return (lookup_bif ("word"));
        case ST_SHORT:      return (lookup_bif ("short"));
        case ST_LWORD:      return (lookup_bif ("lword")); 
        case ST_INTEGER:    return (lookup_bif ("integer"));
        case ST_FLOAT:      return (lookup_bif ("float")); 
        case ST_DOUBLE:     return (lookup_bif ("double"));        

        case ST_BOOLEAN:    return (lookup_bif ("boolean")); 
        case ST_STRING:     return (lookup_bif ("string")); 
        case ST_SET:        return (lookup_bif ("set")); 
        case ST_LIST:       return (lookup_bif ("list")); 
        default: 
            panic ("unknown type %04X in find_typecast_bif", typ); 
            return (NULL); 
        } 
    }


/*-h-   VOID force_one_ty (p)
 * 
 *      E_TERM      *p      - pointer to expression tree 
 * 
 *      Forces any multi-type nodes of the tree to one 
 *      type.  This code assumes that if a functions type is 
 *      determined by its arguments, that the determining argument 
 *      is the first one.
 */ 
 
VOID force_one_ty (E_TERM *p)
 
    { 

    E_TERM      *l, *r;
    PROC        *func;
    TDEF        typ;
    TDEF        rtyp;
    ARG_LIST    *arg;
 
    l = p->left; 
    r = p->right;

    if (inset(p->e_type, rel_set))  
        { 
        l->typ.base_typ = r->typ.base_typ = one_type (r->typ.base_typ);
        force_one_ty (l); 
        force_one_ty (r); 
        }
    else if (p->e_type == FUNC_CALL)  
        { 
        func = p->value.vals.func;
        for (arg = func->args; arg; arg = arg->next) 
            if (arg->is_xpr)
                {
                if ((func->proc_def->sym_class == SC_BIF) && 
                    (func->proc_def->value.vals.bif->flags) && 
                    (arg == func->args))
                    arg->arg.xpr->typ.base_typ = p->typ.base_typ; 
                else 
                    arg->arg.xpr->typ.base_typ = one_type (arg->arg.xpr->typ.base_typ); 
                force_one_ty (arg->arg.xpr); 
                } 
        if ((func->proc_def->sym_class == SC_BIF) && !func->proc_no)
            { 
            rtyp = (func->args->is_xpr) ? func->args->arg.xpr->typ : func->args->arg.lval->typ;
            func->proc_no = get_fnum (func->proc_def->value.vals.bif, rtyp, &typ);
            }
        }
    else /* simply propogate the current type down */ 
        {
        if (l)  
            { 
            l->typ.base_typ = p->typ.base_typ; 
            force_one_ty (l);
            }
        if (r)  
            {
             r->typ.base_typ = p->typ.base_typ; 
             force_one_ty (r); 
            }
        }
 
    }

/*-h-   E_TERM *p_expr()
 *
 *      Parses an expression.  Returns a pointer to the
 *      expression tree
 */

PRIVATE E_TERM *p_expr()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;

    p = p_simple_bool();
    while (inset(t = get_tok(), addbool_set)) {
        pos = curval.pos;
        p = tree(t, pos, p,  p_simple_bool());
    }
    back_tok(t);
    return (p); 
    }


/*-h-   E_TERM *p_simple_bool ()
 * 
 *      P_simple_bool  parses a multiplicative boolean expression
 *      It returns a pointer to the expression tree 
 */ 
 
PRIVATE E_TERM *p_simple_bool () 
    { 
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;
    
    p = p_bool_factor();
    while (inset(t = get_tok(), mulbool_set))  
        {
        pos = curval.pos;
        p = tree(t, pos, p,  p_bool_factor());
        }
    back_tok(t);
    return (p); 
    }
    

/*-h-   E_TERM *p_bool_factor () 
 * 
 *      P_bool_factor parses a boolean factor and returns a 
 *      pointer to the resulting expression tree 
 */ 
 
PRIVATE E_TERM *p_bool_factor () 
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;
    
    if ((t = get_tok()) == BOOL_NOT_OP) 
        { 
        pos = curval.pos;
        p = tree (BOOL_NOT_OP, pos, p_math_expr(), (E_TERM *)NULL);
        } 
    else /* not boolean factor */ 
        { 
        back_tok (t); 
        p = p_math_expr(); 
        } 
 
    return (p); 
 
    }    

/*-h-   E_TERM *p_math_expr()
 *
 *      Parses a math expression.  Returns a pointer to the
 *      expression tree
 */

PRIVATE E_TERM *p_math_expr()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;

    p = p_simple_expr();
    while (inset(t = get_tok(), rel_set))  
        {
        if (t == OLD_EQUALITY_OP) 
            t = EQUALITY_OP;
        pos = curval.pos;
        p = tree(t, pos, p,  p_simple_expr());
        }
    back_tok(t);
    return (p); 
    }

/*-h-   E_TERM *p_factor()
 *
 *      parse a factor,  Returns a pointer to the factor tree
 *
 *  Revision History:
 *      07-Dec-88   JTM     Changed to parse factors in correct order for 
 *                          operator precedence (power op is higher than unary
 *                          ops)
 */

PRIVATE E_TERM *p_factor()
    {
    E_TERM *p;
    LEX_VAL t;
    COUNT pos;

    if ((t = get_tok()) == O_PLUS)  /* just eat the plus */
        p = p_power_term();
    else if (t == SUBTRACT_OP)
        {
        pos = curval.pos;
        p = tree(NEGATE_OP, pos, p_power_term(), (E_TERM *)NULL);
        }
    else if (t == BOOL_NOT_OP) 
        { 
        pos = curval.pos;
        p = tree (K_NOT, pos, p_power_term(), (E_TERM *)NULL);
        }
    else if (t == BIT_NOT_OP) 
        { 
        pos = curval.pos;
        p = tree (t, pos, p_power_term(), (E_TERM *)NULL); 
        }
    else
        {
        back_tok(t);
        p = p_power_term();
        }
    return (p);
    }

/*-h-   E_TERM *p_simple_expr ()
 *
 *      Parse a simple expression.  Returns a pointer to the
 *      simple expression.
 */

PRIVATE E_TERM *p_simple_expr()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;

    p = p_term();
    while (inset(t = get_tok(), add_set)) 
        {
        pos = curval.pos;
        p = tree(t, pos, p, p_term());
        }
    back_tok(t);
    return (p);
    }

/*-h-   E_TERM *p_term()
 *
 *      Parse a term.  Returns a pointer to the term tree
 *
 *  Revision History:
 *      07-Dec-88   JTM     Fixed for correct operator precedence, ^ is higher than
 *                          unary ops
 */

PRIVATE E_TERM *p_term()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;

    p = p_factor();
    while (inset(t = get_tok(), mul_set))
        { 
        pos = curval.pos;
        p = tree(t, pos, p,  p_factor());
        }
    back_tok(t);
    return (p); 
    }

/*-h-   E_TERM *p_power_term()
 *
 *      Parse a power term.  Returns a pointer to the power term  
 *      tree                
 *
 *  Revision History:
 *      07-Dec-88   JTM     Changed p_power_term to call p_ufactor for correct
 *                          operator precedence
 */

PRIVATE E_TERM *p_power_term()
    {
    E_TERM  *p;
    LEX_VAL t;
    COUNT   pos;

    p = p_ufactor();
    while (inset(t = get_tok(), pow_set))
        { 
        pos = curval.pos;
        p = tree(t, pos, p,  p_ufactor());
        }
    back_tok(t);
    return (p); 
    }


/*-h-   E_TERM *p_ufactor ()
 *
 *      Parse an unsigned factor.  Returns a pointer to
 *      the unsigned factor tree
 */

PRIVATE E_TERM *p_ufactor()
    {
    LEX_VAL   t;
    TEXT      name[MAX_TC_NAME_LEN + 2];
    TEXT      *service_name;
    COUNT     pos;
    E_TERM    *p;
    SYMBOL    *sym;

    pos = curval.pos;
    switch (t = get_tok()) 
        {

/*
    Typecasting operators are done with operators instead of BIF calls
    the expression to be cast is on the left, NULL on the right.
*/

         case K_SHORT: 
             need(O_LPAREN);
             p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

             /* handle array here */
             if(p->typ.dim)
                 {
                 p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifier if type is multisite
                 p = array_cast(p, short_array_typ, F_NUMERIC_ARR_TO_SHORT_ARR);
                 }
             /* if p is NUMERIC then use typecast operators */
             else if (is_const(p->e_type))
                 p = reduce_expr( tree(SHORT_OP, p->ch_pos, p, (E_TERM *)NULL ) );
             else
                 if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                     { 
                     p = tree (SHORT_OP, p->ch_pos, p, (E_TERM *)NULL); 
                     p->typ.base_typ = ST_SHORT;
                     }                  
                 else
                     if (p->typ.base_typ & ST_VP_ACC)
                         p->value.vals.vp_acc_typ.base_typ = ST_SHORT;
                     else     /* typecast of non_numeric */
                         p = cast_expr_to_numeric( p, short_typ ) ; 

                     need (O_RPAREN);
                     break;
                  

        case K_WORD:                             
            need(O_LPAREN);
            p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

            /* handle array here */
            if(p->typ.dim)
                {
                p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifier if type is multisite
                p = array_cast(p, wd_array_typ, F_NUMERIC_ARR_TO_WORD_ARR);
		}

            /* if p is NUMERIC then use typecast operators */
            else if (is_const(p->e_type))
                p = reduce_expr( tree(WORD_OP, p->ch_pos, p, (E_TERM *)NULL ) );
            else
                if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                    { 
                    p = tree (WORD_OP, p->ch_pos, p, (E_TERM *)NULL); 
                    p->typ.base_typ = ST_WORD;
                    }                  
                else
                    if (p->typ.base_typ & ST_VP_ACC)
                        p->value.vals.vp_acc_typ.base_typ = ST_WORD;
                    else     /* typecast of non_numeric */
                        p = cast_expr_to_numeric( p, word_typ ) ; 

                    need(O_RPAREN);
                    break;

        case K_INTEGER:  
            need(O_LPAREN); 
            p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

            /* handle array here */
            if(p->typ.dim)
                {
                p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifer if type is multisite
                p = array_cast(p, integer_array_typ, F_NUMERIC_ARR_TO_INT_ARR);
		}

            /* if p is NUMERIC then use typecast operators */
            else if (is_const(p->e_type))
                p = reduce_expr( tree(INTEGER_OP, p->ch_pos, p, (E_TERM *)NULL ) );
            else
                if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                    { 
                    p = tree (INTEGER_OP, p->ch_pos, p, (E_TERM *)NULL); 
                    p->typ.base_typ = ST_INTEGER;
                    }                  
                else
                    if (p->typ.base_typ & ST_VP_ACC)
                        p->value.vals.vp_acc_typ.base_typ = ST_INTEGER;
                    else 	/* typecast of non_numeric */ 
                        p = cast_expr_to_numeric( p, integer_typ ) ; 

                    need(O_RPAREN);
                    break;

        case K_UNSIGNED: 
            need(O_LPAREN); 
            p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

            /* handle array here */
            if(p->typ.dim)
                {
                p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifer if type is multisite
                p = array_cast(p, unsgn_array_typ, F_NUMERIC_ARR_TO_LWORD_ARR);
		}
            /* if p is NUMERIC then use typecast operators */
            else if (is_const(p->e_type))
                p = reduce_expr( tree(LWORD_OP, p->ch_pos, p, (E_TERM *)NULL ) );
            else
                if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                    { 
                    p = tree (LWORD_OP, p->ch_pos, p, (E_TERM *)NULL); 
                    p->typ.base_typ = ST_LWORD;
                    }                  
                else
                    if (p->typ.base_typ & ST_VP_ACC)
                        p->value.vals.vp_acc_typ.base_typ = ST_UNSIGNED;
                    else     /* typecast of non_numeric */
                        p = cast_expr_to_numeric( p, unsigned_typ ) ; 

                    need(O_RPAREN);
                    break;
  

        case K_DOUBLE: 
            need(O_LPAREN); 
            p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

            /* handle array here */
            if(p->typ.dim)
                {
                p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifer if type is multisite
                p = array_cast(p, dbl_array_typ, F_NUMERIC_ARR_TO_DOUBLE_ARR);
		}

                    /* if p is NUMERIC then use typecast operators */
            else if (is_const(p->e_type))
                p = reduce_expr( tree(DOUBLE_OP, p->ch_pos, p, (E_TERM *)NULL ) );
            else
                if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                    { 
                    p = tree (DOUBLE_OP, p->ch_pos, p, (E_TERM *)NULL); 
                    p->typ.base_typ = ST_DOUBLE;
                    }                  
                else
                    if (p->typ.base_typ & ST_VP_ACC)
                        p->value.vals.vp_acc_typ.base_typ =  ST_DOUBLE;
                    else     /* typecast of non_numeric */
                        p = cast_expr_to_numeric( p, double_typ ) ; 

                    need(O_RPAREN);
                    break;

        case K_FLOAT:   
            need(O_LPAREN); 
            p = get_expr (typecast_array_typ , SCALAR + ANY_ARRAY + DEFAULT_TC); 

            /* handle array here */
            if(p->typ.dim)
                {
                p->typ.base_typ = simple_type(p->typ.base_typ); // get rid of multisite modifer if type is multisite
                p = array_cast(p, flt_array_typ, F_NUMERIC_ARR_TO_FLOAT_ARR);
		}
            /* if p is NUMERIC then use typecast operators */
            else if (is_const(p->e_type))
                p = reduce_expr( tree(FLOAT_OP, p->ch_pos, p, (E_TERM *)NULL ) );
            else
                if ((p->typ.base_typ & ST_NUMERIC) || ( p->typ.base_typ & ST_BOOLEAN))
                    { 
                    p = tree (FLOAT_OP, p->ch_pos, p, (E_TERM *)NULL); 
                    p->typ.base_typ = ST_FLOAT;
                    } 
                else 
                    if (p->typ.base_typ & ST_VP_ACC)
                        p->value.vals.vp_acc_typ.base_typ =  ST_FLOAT;
                    else     /* typecast of non_numeric */
                        p = cast_expr_to_numeric( p, float_typ ) ; 

                    need(O_RPAREN);
                    break;

        case O_ROUND: 
                need(O_LPAREN);
                p = tree(ROUND_OP , curval.pos, p_expr(), (E_TERM *)NULL );
                p->typ.base_typ = ST_INTEGER;
                need(O_RPAREN);
                break;

/* End of cast operators done with operators, the rest (SET,LIST,
   STRING,STRUCT) are done with BIF calls and are parsed by parse_func */

        case K_EXECUTE:
        case K_INITIALIZE:
            sym = lookup(curval.vals.id);   
            if (!is_proc(sym))
                {
                if (sym->flags & ST_MULTIPLY_RESOLVED)
                    p_error(MULTIPLY_RESOLVED, sym->name); 
                else 
                    p_error(UNDEF_FUNC, sym->name); 
                }
            // Fall thru

        case K_SET: 
        case K_LIST:
        case K_STRING:
        case L_IDENT:          
            if (next_token_is_single_dot() && strcmp(curval.vals.id, "runtime") == 0)
                sprintf (name, "!%s", curval.vals.id);  // Symbol name for "runtime" is "!runtime"
            else
                strcpy (name, curval.vals.id);
            sym = lookup (name);
            check_symbol_def (sym);
            pos = curval.pos;

            if (is_proc (sym))
                p = parse_func (sym, pos); 
            else if (is_object_type(sym->typ.base_typ) && (service_name = p_service_name()))
                p = parse_service_func(service_name, sym, pos); 
            else if (sym->sym_class == SC_CONST) 
                {
                p = tree (sym->con_typ, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL); 

                //BOBG: Fix later: p->value.vals.lval.struct_sym = struct_sym;
                //BOBG: Fix later: p->value.vals.lval.offset = fill_int_expr(ST_INTEGER, field_offset);
                alignCopyStruct(&sym->typ, &p->typ, sizeof(TDEF));

                /* SETS, LISTS & STRINGS contain ptrs as part of their 
                 * value so a straight copy of val structs is not going to 
                 * work right.  First do a straight copy, but replace ptr 
                 * by copies of what is being pointed to.
                 */
                alignCopyStruct(&sym->value, &p->value, sizeof(T_VAL));
                if (p->typ.base_typ == ST_STRING)
                    {
                    p->value.vals.str.slen = sym->value.vals.str.slen;
                    p->value.vals.str.sptr = strdup((TEXT *)sym->value.vals.str.sptr);
                    }
                else if (is_list_type(p->typ.base_typ))
                    list_copy (&sym->value.vals.list, &p->value.vals.list);
                else if (is_set_type(p->typ.base_typ))
                    set_copy (&sym->value.vals.set, &p->value.vals.set);
                }
            else /* must be variable */ 
                {
                p = p_variable (sym, name, pos);
                }
            break;

        case L_ICON:
            p = tree(t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
            p->typ.base_typ = ST_INT;
            p->value.vals.val = curval.vals.val;
            break;

        case L_ECON:
            p = tree(t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
            p->typ.base_typ = ST_ENUM;
            p->value.vals.val = curval.vals.val;
            break;

        case L_FCON:
            p = tree(t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
            p->value.vals.dn = curval.vals.dn; 
            if ((fabs(curval.vals.dn) < MIN_FLT && curval.vals.dn != 0.0)
                || fabs(curval.vals.dn > MAX_FLT))
                p->typ.base_typ = ST_DOUBLE;
            else
                p->typ.base_typ = ST_REAL;
            break;

        case L_SCON:
            p = tree(t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
            p->value.vals.str.slen = curval.vals.str.slen;
            p->value.vals.str.sptr = curval.vals.str.sptr;
            p->typ.base_typ = ST_STRING;
            break;

        case L_BCON: 
            p = tree (t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
            p->typ.base_typ = ST_BOOLEAN; 
            p->value.vals.val = curval.vals.val;
            break; 

        case K_VP_ACC: 
            p = tree (t, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL); 
            p->value.vals.vp_acc_typ.base_typ = ST_NUMERIC; 
            p->value.vals.vp_acc_typ.dim = (DIM_LIST *)NULL;
            p->typ.base_typ = ST_VP_ACC; 
            break; 

        case O_LBRACK: 
            p = p_set(curval.pos); 
            break;

	case O_LCURLY_BRACE:
	    if(extm_curly_case == 1)
	        p = p_extm_array(curval.pos);
	    else
		p_error_str (BAD_EXPRESSION, cur_lex_txt(t));
	    break;

        case LLIST_OP: 
            p = p_list(curval.pos); 
            break;

        case O_LPAREN:
            p = p_expr();
            need (O_RPAREN);
            break; 
                                    
        default:
            if(extm_longjmp_case == 1)
                back_tok(t);
            // open platform drivers are handled different inside following function
            p_error_str (BAD_EXPRESSION, cur_lex_txt(t));
            break;
        }

    return (p);
    }


/*-h-   E_TERM *p_object (sym, name, pos) 
 * 
 *      SYMBOL  *sym    - symbol for object
 *      TEXT    *name   - name of object 
 *      COUNT   pos     - position of object in line 
 * 
 *      Parses a reference in an expression that is an object or a call to
 *      an object service, such as "srch.change_axis(new_axis)".
 */ 

E_TERM *p_object(SYMBOL *sym, TEXT *name, COUNT pos)
{
    LEX_VAL t;
    TEXT    txt_buf[MAX_ERR_SIZE];

    BOOL    has_array_index = NO;
    E_TERM  *p = tree(L_IDENT, pos, NULL, NULL); 
    E_TERM  *conf_indices = NULL;  // Code only handles conformant array indices, not regular arrays
    LVAL    *lval = &(p->value.vals.lval);

    if (!(sym->flags & ST_DEFINED))
        p_error_pos(UNDEF_VAR, pos, sym->name);

    lval->sym = sym;
    lval->offset = NULL;
    alignCopyStruct(&sym->typ, &lval->typ, sizeof(TDEF));  // BOBG: Is this needed? In p_object(), 
                                                           // it led to g_gets() producing wrong code.
    // Handle array index (if any)
    t = get_tok();
    if (t == O_LBRACK) 
        { 
        if (!sym->typ.dim)  
            p_error_pos(NOT_ARRAY, pos, name);
        has_array_index = YES;
        array_index(lval); 
        conf_indices = lval->offset;
        need(O_RBRACK); 
        t = get_tok();
        }                        

    // If token is not a dot: Must be parsing "object" or "object[index]"
    if (t != O_DOT)
        {
        back_tok(t);
        if (has_array_index)
            alignCopyStruct(&lval->typ, &p->typ, sizeof(TDEF));
        else 
            alignCopyStruct(&sym->typ, &p->typ, sizeof(TDEF));
        return p;
        }                        

// BOBG: Should following be done in parse_func??
    // Otherwise, token has a dot, so get function name
    t = get_tok();
    if (t != L_IDENT && t > LAST_K)   // Keywords can be function names
        {
        sprintf(txt_buf, "'%s'", lex_txt(L_IDENT));
        p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), txt_buf);
        }

    if (sym->typ.dim && !has_array_index)
        p_error_pos(NEED_INDEX_BEFORE_DOT, curval.pos - 1, sym->name);

    // Parse service call
    free(p);  // Free p allocated above -- parse_service_func() allocates its own E_TERM
    p = parse_service_func(curval.vals.id, sym, curval.pos);

    return p;
}


/*-h-   E_TERM *p_struct (sym, name, pos, is_lval) 
 * 
 *      SYMBOL  *sym    - symbol for struct
 *      TEXT    *name   - name of struct 
 *      COUNT   pos     - position of struct in line 
 *      BOOL    is_lval - is an lval, check for 'const' struct field 
 * 
 *      Parses a reference in an expression that is a struct, a field of
 *      a struct or string or list reference belonging to a field of a struct.
 */ 

E_TERM *p_struct(SYMBOL *sym, TEXT *name, COUNT pos, BOOL is_lval)
{
    INT     bif_no;
    LEX_VAL t;
    SYMBOL  *field_sym;
    SYMBOL  *generic_field_sym;
    TEXT    *field_name;
    TEXT    *struct_name;
    char    sym_name[2 * MAX_TC_NAME_LEN + 2];  // Need space for "!struct_name.field"
    TEXT    txt_buf[MAX_ERR_SIZE];

    BOOL    has_array_index = NO;
    E_TERM  *p = tree (L_IDENT, pos, NULL, NULL); 
    E_TERM  *conf_indices = NULL;  // Code only handles conformant array indices, not regular arrays
    LVAL    *lval = &(p->value.vals.lval);

    if (!(sym->flags & ST_DEFINED))
        p_error_pos(UNDEF_VAR, pos, sym->name);

    lval->sym = sym;
    lval->offset = NULL;
    alignCopyStruct(&sym->typ, &lval->typ, sizeof(TDEF));  // BOBG: Is this needed? In p_object(), 
                                                           // it led to g_gets() producing wrong code.

    // Handle array index (if any)
    t = get_tok();
    if (t == O_LBRACK) 
        { 
        if (!sym->typ.dim)  
            p_error_pos(NOT_ARRAY, pos, name);
        has_array_index = YES;
        array_index(lval); 
        conf_indices = lval->offset;
        need(O_RBRACK); 
        t = get_tok();
        }                        

    // If token is not a dot: Must be parsing "struct" or "struct[index]"
    if (t != O_DOT)
        {
        back_tok(t);
        if (has_array_index)
            alignCopyStruct(&lval->typ, &p->typ, sizeof(TDEF));
        else 
            alignCopyStruct(&sym->typ, &p->typ, sizeof(TDEF));
        return p;
        }                        

    // Otherwise, token has a dot, so get field name.
    t = get_tok();
    if (t != L_IDENT && t > LAST_K)   // Keywords can be field names
        {
        sprintf(txt_buf, "'%s'", lex_txt(L_IDENT));
        p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), txt_buf);
        }

    if (sym->typ.dim && !has_array_index)
        p_error_pos(NEED_INDEX_BEFORE_DOT, curval.pos - 1, sym->name);

    // Look up struct_name.  Currently, it will be either "boolean_test", 
    // "float_test", or "integer_test".  Then look up the generic_field_sym, 
    // symbol which represents "!<struct_name>.<field_name>".  This symbol 
    // is generic because it contains information, such as typ and offset, 
    // that is valid for fields of this struct whether the particular struct 
    // has symclass SC_TMETHOD_PARM, SC_CLASS, . . . .

    struct_name = sym->gsym->get_sym()->name;
    field_name = curval.vals.id;
    sprintf(sym_name, "!%s.%s", struct_name, field_name);
    generic_field_sym = find_symbol(sym_name);
    if (!generic_field_sym) 
        p_error_pos(FIELD_NOT_IN_STRUCT, curval.pos, field_name, struct_name);

    // If an lval, check struct field to see if 'const'.  If yes, error.
    if (is_lval && (generic_field_sym->typ.base_typ & ST_CONST))
        p_error_pos(CONST_FLD_CANT_BE_LVAL, curval.pos, field_name, struct_name);

    // If field is not conformant (size != 0): 
    //    If lval->offset was set to offset of struct.[index] above, 
    //       add in field's offset.
    //    Otherwise lval->offset is 0, so set lval->offset to field's offset.

    if (generic_field_sym->size != 0)
        {
        if (!lval->offset)
            lval->offset = fill_int_expr(ST_INTEGER, generic_field_sym->offset);
        else
            lval->offset = tree_typ(O_PLUS, ST_INTEGER, 0, lval->offset,  
                                    fill_int_expr(ST_INTEGER, generic_field_sym->offset));
        lval->offset = ty_check(reduce_expr(lval->offset));
        }

    // Look up the field_sym symbol for a struct and field.  If declaration is:
    //
    //       in_out array of integer_test: ita
    //
    // and code is using ita[i].low_limit[k], field_sym's name is either
    // "ita.low_limit" or "ita.low_limit[]".  The first case handles field
    // references, the second handles field indexing.  Field_sym inherits its 
    // flags, sym_class, and offset from the symbol for "ita".  It gets its 
    // field_offset and size from the generic_field_sym symbol.  Its typ is
    // initially set to that of generic_field_sym, but this is modified for
    // field indexing (see line below that copies p1->typ to field_sym->typ.)
    //
    // NOTE: Different symbols are used for field references and indexing
    //       because this was simplier to implement than modifying the
    //       code generator to use the lval's typ for list and string.
    //       (For example, g_tree() in "gen_expr.c" would require modification.)

    if (next_tok() == O_LBRACK) 
        sprintf(sym_name, "%s.%s[]", sym->name, field_name);
    else
        sprintf(sym_name, "%s.%s", sym->name, field_name);

    field_sym = declare_sym(sym_name, NULL);
    if (!field_sym->left_sym)  // lookup() built symbol -- must initialize fields
        {
        field_sym->left_sym = sym;
        field_sym->flags = sym->flags;
        field_sym->sym_class = sym->sym_class;
        field_sym->offset = sym->offset;
        field_sym->field_offset = generic_field_sym->offset;
        field_sym->size = generic_field_sym->size;
        alignCopyStruct(&generic_field_sym->typ, &field_sym->typ, sizeof(TDEF));
        }

    // Handle field index (if any).  This means that expr is of the form:
    // "struct.field[field_index]" or "struct[index].field[field_index]"

    ARG_LIST *field_index_arg = NULL;     // Handles conformant fields
    E_TERM   *field_index_eterm = NULL;   // Handles non-conformant fields

    if (next_tok() == O_LBRACK) 
        { 
        if (is_set_type(generic_field_sym->typ.base_typ))
            p_error_pos(GENERIC, pos, "Indexing inside set fields is not implemented");

        if (is_string_type(generic_field_sym->typ.base_typ))
            p_error_pos(GENERIC, pos, "Indexing inside string fields is not yet implemented");

        E_TERM *p1 = p_variable(generic_field_sym, generic_field_sym->name, pos);
        alignCopyStruct(&p1->typ, &field_sym->typ, sizeof(TDEF));

        if (p1->e_type == FUNC_CALL && p1->value.vals.func->args)
            field_index_arg = fill_expr_arg(p1->value.vals.func->args->next->arg.xpr);
        else
            field_index_eterm = p1->value.vals.lval.offset;
        }                        
 
    // Build bif call to calculate offset within struct or array of struct.
    //
    // ARG_LIST expected by F_CSTRUCT_OFFSET:
    //    Field index   [LWORD]
    //    Index 1 for struct; conformant dimension indices from array_index() 
    //        for array of struct.
    //
    // ARG_LIST expected by F_CFIELD_OFFSET:
    //    Field type    [LWORD]
    //    Field number  [LWORD]   (-1 * conformant field number)
    //    Field index   [LWORD]
    //    Index 1 for struct; conformant dimension indices from array_index() 
    //        for array of struct.
    
    ARG_LIST *farg, *larg;
    E_TERM   *field_expr, *offset;
    PROC     *func;

    // First arg is field_sym
    farg = larg = fill_sym_arg(field_sym, field_sym->typ, NULL, NULL);

    // For indexing into non-conformant field: Need type, field_number, field_index_arg
    if (field_index_arg) 
        {
        bif_no = F_CFIELD_OFFSET;
        larg->next = fill_expr_arg(fill_int_expr(ST_LWORD,
                                                 st_to_tm(generic_field_sym->typ.base_typ)));
        larg = larg->next;
        larg->next = fill_expr_arg(fill_int_expr(ST_LWORD, generic_field_sym->offset));
        larg = larg->next;
        larg->next = field_index_arg;
        larg = larg->next;
        }
    else  // Just need field offset 
        {
        bif_no = F_CSTRUCT_OFFSET;
        field_expr = fill_int_expr(ST_INTEGER, generic_field_sym->offset);
        if (field_index_eterm)
            {
            field_expr = tree_typ(O_PLUS, ST_INTEGER, pos, field_index_eterm, field_expr);
            field_expr = ty_check(reduce_expr(field_expr));
            }
        larg->next = fill_expr_arg(field_expr);
        larg = larg->next;
        }

    // Now come the conformant indices.  If none, we are generating code for
    // a "struct", not an "array of struct" so indices consist of a single 1.
    if (conf_indices)
        {  
        ARG_LIST *conf_indices_args = conf_indices->value.vals.func->args;
        larg->next = conf_indices_args->next;
        conf_indices_args->next = NULL;
        }
    else
        larg->next = fill_expr_arg(fill_int_expr(ST_INTEGER, 1));

    offset = tree(FUNC_CALL, 0, NULL, NULL);
    offset->typ.base_typ = ST_INTEGER; 
    offset->value.vals.func = func = (PROC *) calloc(1, sizeof (PROC));
    func->proc_no = bif_no; 
    func->args = farg; 

    // Finish work on p, offset, lval
    lval->sym = field_sym;
    alignCopyStruct(&field_sym->typ, &p->typ, sizeof(TDEF));
    alignCopyStruct(&field_sym->typ, &lval->typ, sizeof(TDEF));  // BOBG: Is this right or needed??
    offset = ty_check(reduce_expr(offset)); 
    offset->typ.base_typ = one_type(offset->typ.base_typ);
    lval->offset = offset;

    return p;
}

 
/*-h-   E_TERM *p_variable (sym, name, pos) 
 * 
 *      SYMBOL  *sym        - symbol for variable
 *      TEXT    *name       - name of variable 
 *      COUNT   pos         - position of variable in line 
 * 
 *      Parses a variable reference in an expression.  A variable 
 *      can be a simple identifier or an array or string reference 
 */ 
 
PRIVATE E_TERM  *p_variable (SYMBOL *sym, TEXT *name, COUNT pos)
    { 
    LEX_VAL t;
    E_TERM  *p;
    E_TERM  *index; 
    BOOL    need_rbrack, slice;      
    E_TERM  *end_index;
    LVAL    *lval;

    // Objects and structs need special handling
    if (is_object_type(sym->typ.base_typ))
        return p_object(sym, name, pos);
    else if (is_struct_type(sym->typ.base_typ))
        return p_struct(sym, name, pos, NO);

  /*allocate an E_TERM */
    p = tree (L_IDENT, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
    lval = &(p->value.vals.lval);
    lval->sym = sym;

    alignCopyStruct(&sym->typ, &p->typ, sizeof(TDEF));
    alignCopyStruct(&sym->typ, &lval->typ, sizeof(TDEF));

    t = get_tok();
    if (t == O_LBRACK)
        { 
        need_rbrack = YES;
        if (!sym->typ.dim)  
            { 
            if (!(sym->typ.base_typ & (ST_STRING | ST_LIST_TYPE)))
                p_error_pos (NOT_ARRAY_LIST_STRING, pos, name);
            else 
                back_tok (t);
            }
        else
            { 
            array_index (lval); 
            alignCopyStruct(&lval->typ, &p->typ, sizeof(TDEF));
            }

        slice = NO;
        if (is_string_type(sym->typ.base_typ)) 
            { 
            if (((t = get_tok()) == O_COMMA) || (t == O_LBRACK))
                { 
                if (found(O_COLON))
                    {  
                    slice = YES;
                    index = fill_int_expr(ST_INTEGER, 1);
                    if (found(O_RBRACK))
                        goto exit_premature;
                    end_index = cast_expression(integer_typ,
                                    get_expr(int_typ,DEFAULT_TC),CAST_NUMERIC);
                    }
                else          
                    {
                    index = cast_expression(integer_typ,
                                get_expr (int_typ, DEFAULT_TC), CAST_NUMERIC); 
                    if (found(O_COLON))
                        {
                        slice = YES;    
                        if (!found(O_RBRACK))
                            end_index = cast_expression(integer_typ,
                                            get_expr(int_typ,DEFAULT_TC), CAST_NUMERIC);
                        else       
                            {
                            back_tok(O_RBRACK);
                            end_index = fill_func_call(F_LEN_STRING, p_len_string, ST_INTEGER,
                                                       pos, 1, (E_TERM *)lval);
                            }
                        }
                    }
                if (!slice)
                    {
                    p = fill_func_call(F_STR_INDEX, p_str_index, ST_STRING, pos,
                                       2, (CAST_OK E_TERM *)lval, index);
                    }
                else
                    {
                    p = fill_func_call(F_SUBSTRING, p_substring, ST_STRING, pos,
                                       3, (CAST_OK E_TERM *)lval, index, end_index);
                    }
                need_rbrack = YES;
                } 
            else 
                back_tok (t);
            }

        else if (is_list_type(sym->typ.base_typ)) 
            { 
            if (((t = get_tok()) == O_COMMA) || (t == O_LBRACK))
                { 
                if (found(O_COLON))
                    {  
                    slice = YES;
                    index = fill_int_expr(ST_INTEGER, 1);
                    if (found(O_RBRACK))
                        goto exit_premature;
                    end_index = cast_expression(integer_typ,
                                    get_expr(int_typ, DEFAULT_TC), CAST_NUMERIC);
                    }
                else          
                    {
                    index = cast_expression(integer_typ,
                                get_expr(int_typ, DEFAULT_TC), CAST_NUMERIC); 
                    if (found(O_COLON))
                        {
                        slice = YES;    
                        if (!found(O_RBRACK))
                            {
                            end_index = cast_expression(integer_typ,
                                            get_expr(int_typ, DEFAULT_TC), CAST_NUMERIC);
                            }
                        else       
                            {
                            back_tok(O_RBRACK);        
                            end_index = fill_func_call(F_LEN_LIST, p_len_list, 
                                                       ST_INTEGER, pos, 1, p);
                            }
                        }
                    }

                if (!slice)
                    {
                    p = fill_func_call(F_LIST_INDEX, p_list_index, 
                                       type_of_list(sym->typ.base_typ), 
                                       pos, 2, (CAST_OK E_TERM *)lval, index);
                    }
                else
                    {
                    p = fill_func_call(F_SUBLIST, p_sublist, sym->typ.base_typ,
                                       pos, 3, (CAST_OK E_TERM *)lval, index, end_index);
                    }
                need_rbrack = YES;
                } 
            else 
                back_tok (t);
            }

        if (need_rbrack)
            need (O_RBRACK); 
        }               

    else /*no dimensions*/ 
        back_tok (t);

exit_premature:
    return (p);
    }


/*-h-   ARG_LIST *p_range (arg, set, max_con, arg_count) 
 * 
 *      ARG_LIST    *arg        - beginning of range arg 
 *      BOOL        set         - YES if parsing set, NO if list 
 *      BOOL        *constant   - set to NO if any non-constants 
 *                                are encountered, untouched otherwise
 *      LCOUNT      *max_con    - the maximum constant encountered 
 *      COUNT       *arg_count  - number of elements -- returned 
 *                                incremented by the number of elements 
 *                                added
 * 
 *      P_range parse a range of integers or identifiers.  The  
 *      lexical position is assummed to be immediately before the 
 *      closing value of the range.  Range identifiers must be 
 *      of the form <alpha><num>, where alpha must be constant and 
 *      num must be a base 10 number expressed in as few digits as 
 *      possible.  All intermediate identifers must be defined 
 *      symbols, or an error is generated.  Set elements must be 
 *      integers and list elements must be words.
 * 
 *      NOTE: Change on 3-17-92 to add constant [as opposed to literal]
 *              definition of list & sets precludes the use of the ..
 *              operator for identifier ranges.  : could still be used.
 *              
 *      95-10-11  jfs Count of arguments in processing list ranges is
 *                    checked for overflow against MAX_LIST_LEN.
 * 
 */

ARG_LIST *p_range (ARG_LIST *arg, BOOL set, LCOUNT *max_con, COUNT *arg_count )

    { 

    E_TERM  *r_expr;
    LCOUNT   val, r_val;
    LCOUNT   incr;
    BASE_TYP base_typ;
    LCOUNT   rsize;
    
    base_typ = (set) ? ST_INTEGER : ST_WORD;

  /*get the closing constant*/
    r_expr = need_constant_expr (int_typ, DEFAULT_TC); 

  /*determine the start of the range*/
    val = arg->arg.xpr->value.vals.val;

    r_val = r_expr->value.vals.val;

  /*check either endpoint to see if they exceed max_con*/
    if (val > *max_con) 
        *max_con = val;
    if (r_val > *max_con) 
        *max_con = r_val;

  /*check for null range*/
    if (val == r_val) 
        return (arg);

  /*check the endpoint for validity*/ 
    if (set) 
        {
        if ((r_val < 1) || (r_val > MAX_SET_LEN))            
            p_error (BAD_SET_CONST);
        }        
    else /* list */ 
        { 
        if ((r_val < 0) || (r_val > MAX_WORD)) 
            p_error (BAD_LIST_CONST); 

  /* check that the size of the range does not exceed MAX_LIST_LEN
   * for lists   95-10-11 jfs SPR 7590
   */
        rsize = ((r_val > val)? (r_val - val): (val - r_val)) + 1;
        if ((rsize + *arg_count) > MAX_LIST_LEN)
            {
            TEXT tbuf[64];
            sprintf (tbuf, "Too many (%d) list elements: must be less than %d.",
                     (int)rsize + *arg_count, MAX_LIST_LEN);
            p_error (GENERIC, tbuf);
            }
        }
    
  /*form the argument for each item in the range*/
    incr = (val > r_val) ? -1 : 1;
    do /* for each element in range */
        {
        val += incr; 
        arg->next = fill_expr_arg (fill_int_expr (base_typ, val));
        arg = arg->next; 
        (*arg_count)++;
        } 
    while (val != r_val);

    return (arg); 
 
    }

/*-h-   E_TERM *p_set (pos) 
 * 
 *      COUNT       pos     - position of the opening left bracket 
 *
 *      P_set parses a set and returns a pointer to the correct 
 *      e_term for the set.  It will return a constant if each 
 *      element in the set is a constant, or the built-in function 
 *      build_set if there are any variables.  We may want to 
 *      further optimize this for almost constant sets in the 
 *      future.  The opening bracket is assummed to have been 
 *      already read.
 */ 
 
E_TERM *p_set (COUNT pos)
    { 
    ARG_LIST    *farg; 
    ARG_LIST    *larg;
    ARG_LIST    *arg;
    BOOL        constant;
    E_TERM      *term;
    LCOUNT      max_con = 0;
    T_SET      *set;
    COUNT       wlen;
    COUNT       blen;
    LCOUNT      elem;
    PROC        *func;
    COUNT       arg_count;
    LEX_VAL     t;

  /*check for the empty set*/ 
    if ((t = get_tok()) == O_RBRACK) 
        { 
        term = tree (X_SETCON, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
        term->value.vals.set.setlen = 0; 
        term->value.vals.set.setptr = (WORD *)NULL;
        term->typ.base_typ = ST_SET;
        return (term); 
        } 
    back_tok (t);

  /*parse the set*/
    farg = larg = get_expr_arg (int_typ, DEFAULT_TC); 

/* TYPECAST the expression to ST_INTEGER exactly
 */
    farg->arg.xpr = 
        cast_expression (integer_typ, farg->arg.xpr, CAST_NUMERIC);

    arg_count = 1;
    constant = NO;
    term = larg->arg.xpr;
    if (term->e_type == L_ICON)
        {
        constant = YES;
        max_con = larg->arg.xpr->value.vals.val; 
        if ((max_con < 1) || (max_con > MAX_SET_LEN))
            p_error_pos (BAD_SET_CONST, larg->arg.xpr->ch_pos);
        }

    while (((t = get_tok()) == O_COMMA) || (t == O_DOTDOT))
        { 
        if (t == O_DOTDOT) 
            {
            if (term->e_type != L_ICON)
                p_error_pos(BAD_CONST, term->ch_pos);        
            larg = p_range (larg, YES, &max_con, &arg_count);
            }
        else /* not range operator */
            {
            larg->next = get_expr_arg (int_typ, DEFAULT_TC);

            larg = larg->next; 
/* TYPECAST the expression to ST_INTEGER exactly
 */
            larg->arg.xpr = 
                cast_expression (integer_typ, larg->arg.xpr, CAST_NUMERIC);
            term = larg->arg.xpr;
            arg_count++;
            if (term->e_type != L_ICON) 
                constant = NO;        
            else  
                { 
                if ((term->value.vals.val < 1) || (term->value.vals.val > MAX_SET_LEN))
                    p_error_pos (BAD_SET_CONST, term->ch_pos);
                if (constant) 
                    if (term->value.vals.val > max_con) 
                        max_con = term->value.vals.val;
                }
            }
        }
    back_tok (t);
    need (O_RBRACK);

    if (constant) 
        { 
        term = tree (X_SETCON, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
        set = &(term->value.vals.set);
        set->extend = NO;
        set->setlen = (COUNT) max_con;
        blen = (COUNT) walign ((max_con + 7)/8); 
        set->setptr = (WORD *) calloc (1, blen);
        wlen = btow (blen) - 1;
        for (arg = farg; arg; arg = arg->next)
            {
            elem = arg->arg.xpr->value.vals.val - 1;
            set->setptr[wlen - (elem / 16)] |= (WORD) (1 << (elem % 16));
            } 
        }
     else /* have to build the set -- it isn't a constant */ 
        { 
        term = tree (FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
        term->value.vals.func = func = (PROC *) calloc (1, sizeof(PROC));
        func->proc_no = F_BUILD_SET; 
        larg->next = arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        arg->is_xpr = YES; 
        arg->arg.xpr = fill_int_expr (ST_INTEGER, arg_count); 
        func->args = farg;
        } 
    term->typ.base_typ = ST_SET; 
    term->typ.dim = (DIM_LIST *)NULL;
 
    return (term); 
    }
 

/*-h-   PRIVATE BOOL compatible_list_types(BASE_TYP& base_typ, BASE_TYP typ)
 * 
 *      BASE_TYP& base_typ - current base type of elements in list
 *      BASE_TYP typ       - base type of next element in list
 * 
 *      If no base_typ yet: Just set base_typ and return YES.
 *      If there is a base_typ:  
 *            If base_typ == base type of next element, return YES.
 *            Otherwise, return NO.
 */ 

PRIVATE BOOL compatible_list_types(BASE_TYP& base_typ, BASE_TYP typ)
{
    if (base_typ == ST_NONE)
        {
        base_typ = typ;
        return YES;
        }

    if (base_typ == typ)
        return YES;

    return NO;
}


/*-h-   E_TERM *p_list (pos, is_list_of_TMs)
 * 
 *      COUNT  pos             - Position of the opening left bracket.
 *      BOOL   is_list_of_TMs  - YES if being passed in a list of TMs.  This
 *                               is used by parse_allocate() in "tmethod.cxx".
 *                               NO, otherwise.  NO is the default.
 *
 *      P_list parses a list and returns a pointer to the correct 
 *      e_term for the list. It will return a constant if each 
 *      element in the list is a constant, or the built-in function 
 *      build_list if there are any variables. The opening angle  
 *      bracket is assummed to have been already read.
 */ 

E_TERM *p_list (COUNT pos, BOOL is_list_of_TMs)
    { 
    ARG_LIST    *farg; 
    ARG_LIST    *larg;
    ARG_LIST    *arg;
    BOOL        constant;
    E_TERM      *term;
    PROC        *func;
    COUNT       arg_count;
    LCOUNT      max_con = 0;
    LEX_VAL     t;
    LIST        *list;
    WORD        *elem;
    BASE_TYP    base_typ;
    COUNT       tmid;
    BOOL        using_tmid[TM_TABLE_SIZE];


  /*check for empty list*/ 
    if ((t = get_tok()) == RLIST_OP)
        { 
        term = tree (X_LISTCON, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
        term->value.vals.list.list_len = 0; 
        term->typ.base_typ = ST_LIST_TYPE;
        return (term); 
        } 
    back_tok (t);

  /*parse the list*/
    if (is_list_of_TMs)
        memset(using_tmid, 0, sizeof(using_tmid));
    farg = larg = (ARG_LIST *)NULL;
    arg_count = 0;
    constant = YES;
    t = O_COMMA;
    term = NULL;
    base_typ = ST_NONE;

    do { 
        if (t == O_DOTDOT) 
            {
            if (!compatible_list_types(base_typ, ST_WORD))
                p_error_2str(INCOMPATIBLE_TYPES_IN_LIST, d_find_type(base_typ), "word");
            else if (term && term->e_type != L_ICON)
                p_error_pos(BAD_CONST, term->ch_pos);        
            larg = p_range (larg, NO, &max_con, &arg_count);
            }
        else /* not range operator */
            {
            if (arg_count >= MAX_LIST_LEN)
                {
                TEXT tbuf[64];
                sprintf(tbuf, "List range (%d) too large: must be less than %d elements.",
                        arg_count, MAX_LIST_LEN);
                p_error(GENERIC, tbuf);
                }

            if (is_list_of_TMs)
                {
                need(L_IDENT);
                tmid = tmname_to_tmid(curval.vals.id);
                if (tmid == 0)
                    p_error(UNKNOWN_TMID, curval.vals.id);
                if (using_tmid[tmid])
                    p_error(GENERIC, "Duplicate TM names not permitted in list");
                arg = fill_expr_arg(fill_int_expr(ST_WORD, tmid));
                using_tmid[tmid] = YES;
                }
            else
                arg = get_expr_arg (word_pin_typ, DEFAULT_TC); 

            term = arg->arg.xpr; 
            if (term->e_type == L_ICON) 
                { 
                if ((term->value.vals.val < 0) || (term->value.vals.val > MAX_WORD))
                    p_error_pos(BAD_LIST_CONST, term->ch_pos);        
                else if (!compatible_list_types(base_typ, ST_WORD))
                    p_error_2str(INCOMPATIBLE_TYPES_IN_LIST, d_find_type(base_typ), "word");
                } 
            else if (term->typ.base_typ == ST_WORD || term->typ.base_typ == ST_PIN)
                {
                if (!compatible_list_types(base_typ, term->typ.base_typ))
                    {
                    p_error_2str(INCOMPATIBLE_TYPES_IN_LIST, 
                                 d_find_type(base_typ), d_find_types(term->typ));
                    }
                constant = NO; 
                }
            else 
                p_error_str(BAD_LIST_TYPE, d_find_type(base_typ));
            add_list (farg, larg, arg); 
            arg_count++; 
            }
        }
    while (((t = get_tok()) == O_COMMA) || (t == O_DOTDOT)); 
    back_tok (t); 

    need(RLIST_OP);

  /*build the list term*/
    if (constant) 
        { 
        term = tree (X_LISTCON, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
        list = &(term->value.vals.list);
        list->list_len = arg_count;
        list->listptr = elem = (WORD *) calloc (2, arg_count);
        for (arg = farg; arg; arg = arg->next)
            *elem++ = (WORD) arg->arg.xpr->value.vals.val;
        }
     else /* have to build the list -- it isn't a constant */ 
        { 
        term = tree (FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
        term->value.vals.func = func = (PROC *) calloc (1, sizeof(PROC));
        func->proc_no = F_BUILD_LIST;; 
        arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        arg->is_xpr = YES; 
        arg->arg.xpr = fill_int_expr (ST_INTEGER, arg_count); 
        arg->next = farg; 
        farg = arg;
        func->args = reverse_args (farg);
        } 

    switch (base_typ)
        {
        case ST_WORD:
            term->typ.base_typ = ST_LIST;
            break;
        case ST_PIN:
            term->typ.base_typ = ST_PIN_LIST;
            break;
        }
    term->typ.dim = (DIM_LIST *)NULL;
 
    return (term); 
    }

/*-h- int get_extm_data_type(int typ)
 *
 *      typ - data type
 *
 * Get the data type declared in the syntax definition file.
 *
 */

int get_extm_data_type(int typ)
{
    LEX_VAL i;

    for(i=0; i<count_all_data; i++)
    {
        if(typ & all_data[i])
            return all_data[i];
    }
    return 0;
}


/*-h-   E_TERM *p_extm_array (pos)
 *
 *      COUNT       pos     - position of the opening left curly bracket
 *
 *      parse an array with variable number of elements inside { }.  The data
 *      types can be string or other data (word, float, etc).
 *	This function is used for Open Platform currently.
 */

E_TERM *p_extm_array(COUNT pos)
    {
    ARG_LIST    *farg;
    ARG_LIST    *larg;
    ARG_LIST    *arg, *arg1;
    E_TERM      *term;
    PROC        *func;
    COUNT       arg_count;
    LCOUNT      max_con = 0;
    LEX_VAL     t;
    LEX_VAL     sz = 0;
    BASE_TYP    base_typ;

  /*check for empty list*/
    if ((t = get_tok()) == O_RCURLY_BRACE)
	p_error(GENERIC, "empty array found");
    back_tok (t);

  /*parse the list*/
    farg = larg = (ARG_LIST *)NULL;
    arg_count = 0;
    t = O_COMMA;
    term = NULL;
    base_typ = ST_NONE;
    do
        {
        arg = get_expr_arg (all_typ, NO_CHECK);
        term = arg->arg.xpr;

	if(term->typ.dim)
	    p_error(GENERIC, "no array allowed in {}");

//	if(term->typ.base_typ == ST_REAL)
//	    term->typ.base_typ = ST_FLOAT;    // ST_DOUBLE for double, ST_REAL for float by led
	if( (term->typ.base_typ = get_extm_data_type(term->typ.base_typ)) == 0)
	    p_error(GENERIC, "Wrong EXTM data type");
	if(base_typ == ST_NONE)
	    base_typ = term->typ.base_typ;
	else if(base_typ != term->typ.base_typ)
		p_error(GENERIC, "must contain the same data in {}");

//	if (!(term->e_type == L_ICON || term->typ.base_typ == ST_WORD))
//	    p_error(GENERIC, "Wrong data type");
	add_list (farg, larg, arg);
	arg_count++;
	}
    while ((t = get_tok()) == O_COMMA);
    back_tok (t);

    need(O_RCURLY_BRACE);

    term = tree (FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
    term->value.vals.func = func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = F_EXTM_ARRAY;;
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    arg->is_xpr = YES;

    switch (base_typ)
    	{
	case ST_SHORT:
	case ST_WORD:
	    sz = sizeof(WORD);
	    break;
	case ST_INTEGER:
	case ST_LWORD:
	    sz = sizeof(LWORD);
	    break;
	case ST_FLOAT:
	    sz = sizeof(float);
            break;
        case ST_DOUBLE:
	    sz = sizeof(double);
	    break;
	}

    if(base_typ == ST_STRING)
   	{
	arg1 = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
	arg1->is_xpr = YES;
	arg1->arg.xpr = fill_int_expr (ST_WORD, arg_count);
	arg->arg.xpr = fill_int_expr (ST_INTEGER, 0);
	arg1->next = farg;
	arg->next = arg1;
	}
    else
	{	
        arg->arg.xpr = fill_int_expr (ST_INTEGER, arg_count*sz);
        arg->next = farg;
	}
    farg = arg;
    func->args = reverse_args (farg);

    term->typ.base_typ = base_typ;

    term->typ.dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
    term->typ.dim->hi = arg_count;
    term->typ.dim->size = sz;
    term->typ.dim->next = (DIM_LIST *)NULL;

    return (term);
    }

	    


/*-h-   E_TERM *fill_func_call (func_no, descr, btyp, pos, nargs, arg1...) 
 * 
 *      COUNT   func_no     - the function number 
 *      PARM    *descr      - descriptor of the arguments to the built-in
 *      BASE_TYP btyp       - the type the function returns 
 *      COUNT   pos         - position of the call
 *      COUNT   nargs       - number of arguments to the function 
 *      E_TERM  *arg1       - first argument, there can be any 
 *                            number of arguments 
 * 
 *      Fills up an e_term that describes the specified function 
 *      call.  The specified number of arguments must be present 
 *      or undefined results may occur. 
 */ 

E_TERM *fill_func_call (COUNT func_no, PARM *descr, BASE_TYP btyp, COUNT pos, COUNT nargs, E_TERM *arg1, ... )
    { 
    E_TERM      **carg;
    E_TERM      *p;
    PROC        *func;
    ARG_LIST    *larg, *targ;
    
    p = tree (FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
    p->typ.base_typ = btyp;
    p->value.vals.func = func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = func_no; 
    
    for (larg = (ARG_LIST *)NULL, carg = &arg1; nargs; nargs--, carg++, descr++) 
        { 
        targ = (ARG_LIST *) calloc (1, sizeof(ARG_LIST)); 
        targ->is_xpr = (descr->flags & FT_EXPR) != 0;
        /*
         * The correct pointer conversion is controlled by
         * the targ->is_xpr check. *carg can be either an e-term (i.e.
         * expression) or an lval.  The descr->flags specifies
         * which type it is.
         */
        if (targ->is_xpr) 
            targ->arg.xpr = *carg; 
        else 
            { 
            targ->arg.lval = (LVAL *) calloc (1, sizeof(LVAL));
            *targ->arg.lval = *(CAST_OK LVAL *)*carg; 
            }
        if (larg)  
            larg->next = targ; 
        else 
            func->args = targ; 
        larg = targ;  
        }
 
    return (p); 
    }

/*-h-   VOID array_index (lval) 
 * 
 *      LVAL        *lval       - LVAL to fill 
 * 
 *      Array_index parses any array indices and fills the lval accordingly. 
 *      It sets the typ, offset, and size fields.
 * 
 *      Input should be positioned immediately after the opening left 
 *      bracket ([) of the index.
 *
 * NOTE:                                     
 *      JHP     17-May-90       Rewrote to support variable slices
 */

VOID array_index (LVAL    *lval)
    { 
    DIM_LIST    *cdim;              /* current dimensions */
    DIM_LIST    *ndim;              /* dimensions with current index */
    E_TERM      *index;             /* expression that calculates current index */
    E_TERM      *size;              /* expression that calculates size of a 
                                       slice */
    E_TERM      *offset;            /* expression that calculates the offset */
    ARG_LIST    *farg;              /* first argument to F_CONF_OFFSET */ 
    ARG_LIST    *larg;              /* last argument to F_CONF_OFFSET */
    PROC        *func;              /* function call for conformant array offset 
                                       calculation */
    SYMBOL      *sym;               /* symbol of array being parsed */
    INT         dim_num;            /* current dimension */
    BOOL        array_of_vanishes; 
    BOOL        multisite_vanishes; 
        
  /*setup*/
    sym = lval->sym;
    offset = size = (E_TERM *)NULL;
    if (sym->flags & ST_CONF_ARR) 
        farg = larg = fill_sym_arg (sym, sym->typ, (E_TERM *)NULL, (E_TERM *)NULL);
    array_of_vanishes = NO;
    multisite_vanishes = NO;

  /*Loop over each index*/ 
    for (cdim = sym->typ.dim, dim_num = 1; cdim; dim_num++, cdim = ndim) 
        { 
      /*parse the index or slice*/ 
        ndim = p_index (lval, cdim, dim_num, &index, &size);

        // Array index can make ST_ARRAY_OF or ST_MULTISITE vanish.  In check
        // for array_of_vanishes, the size coming from p_index must be NULL for
        // ST_ARRAY_OF to vanish.  Otherwise it's a slice which is okay for 
        // ST_ARRAY_OF since users can pass slices of "array of" variables
        // to routines with "array of" parameters.
        if (is_array_of_type(lval->typ.base_typ))
            {
            if (dim_num == 1 && !size && is_array_of_type(lval->typ.base_typ))
                array_of_vanishes = YES;
            if (dim_num == 2 && is_multisite_type(lval->typ.base_typ))
                multisite_vanishes = YES;
            }
        else
            {
            if (dim_num == 1 && is_multisite_type(lval->typ.base_typ))
                multisite_vanishes = YES;
            }

      /*if its a conformant array*/ 
        if (sym->flags & ST_CONF_ARR) 
            { 
          /*add this index to the argument list of indices*/
            larg->next = fill_expr_arg (index);
            larg = larg->next;            
            } 
        else /* must be normal array */ 
            { 
          /*build the offset expression: chk_op(index - 1) * size */             
            index = tree_typ (O_MINUS, ST_INTEGER, 0, index,  
                               fill_int_expr (ST_INTEGER, 1)); 
            index = tree_typ (CHECK_OP, ST_INTEGER, 0, index, (E_TERM *)NULL); 
            index->value.vals.val = cdim->hi; 
            index = tree_typ (O_TIMES, ST_INTEGER, 0, index,  
                              fill_int_expr (ST_INTEGER, cdim->size));
            if (offset) 
                offset = tree_typ (O_PLUS, ST_INTEGER, 0, offset, index);
            else /* first index */ 
                offset = index; 
            } 
 
      /*if this was a slice*/ 
        if (size) 
            { 
          /*must be last index*/ 
            if (!found (O_RBRACK)) 
                { 
                if (found (O_COMMA))
                    p_error (DIMS_AFTER_SLICE);
                else /* something unexpected is here */ 
                    need (O_RBRACK); 
                }
            back_tok (O_RBRACK);   /*caller expects to parse this*/
            break; 
            }
 
      /*get out if no more indices*/ 
        if (ndim && !found (O_COMMA)) 
            break;
        }                    

  /*if it's a conformant*/ 
    if (sym->flags & ST_CONF_ARR) 
        { 
      /*build the bif call to calculate the offset*/ 
        offset = tree (FUNC_CALL, 0, (E_TERM *)NULL, (E_TERM *)NULL);
        offset->typ.base_typ = ST_INTEGER; 
        offset->value.vals.func = func = (PROC *) calloc (1, sizeof (PROC));
        func->proc_no = F_CONF_OFFSET; 
        func->args = farg; 
        } 
 
  /*fill up the resulting lval*/ 
    alignCopyStruct(&sym->typ, &lval->typ, sizeof(TDEF));
    lval->typ.dim = ndim; 
    if (offset) 
        {
        offset = ty_check (reduce_expr (offset)); 
        offset->typ.base_typ = one_type (offset->typ.base_typ);
        }
    lval->offset = offset;
    if (size)
        size->typ.base_typ = one_type (size->typ.base_typ);
    lval->size = size;     /* any necessary reduction was done in p_index */  

    if (array_of_vanishes)
        lval->typ.base_typ &= ~ST_ARRAY_OF;
    if (multisite_vanishes)
        lval->typ.base_typ &= ~ST_MULTISITE;
}

/*-h-   DIM_LIST *p_index (lval, dim, dim_num, index, size) 
 * 
 *      LVAL        *lval       - variable being parsed 
 *      DIM_LIST    *dim        - dimensions of this index.   
 *      INT         dim_num     - current dimension number 
 *      E_TERM      **index     - returned index expression
 *      E_TERM      **size      - returned size expression (for slices) 
 * 
 *      p_index parses an array index (or slice).  It returns the dim_list for 
 *      the resulting array.  This is the next dim_list for a normal index, 
 *      the resulting dim_list for a constant slice, or a ANY_HI dim_list for 
 *      a variable slice. 
 * 
 *      The index and size expressions are returned as well.  The size will 
 *      be null if the index is not a slice.  If present the size expression 
 *      takes the form <num_elements> * <sizeof element>.  This is stored in 
 *      the expression tree with the multiply at the top, the <num_elements> 
 *      expression on the right and the <sizeof element> expression on the 
 *      left.  This fact is used by the backend to independently generate the 
 *      <num_elements> expression when needed.
 */ 
 
PRIVATE DIM_LIST *p_index (LVAL *lval, DIM_LIST *dim, INT  dim_num, E_TERM **index, E_TERM **size)
{ 
    E_TERM      *ind;           /* index expression (lower index of slice) */
    E_TERM      *upper_index;   /* upper index of slice (if any) */
    E_TERM      *sz;            /* array size expression */ 
    E_TERM      *num_elem;      /* number of elements expression */ 
    E_TERM      *elem_size;     /* element size expression */
    DIM_LIST    *slice_dim;     /* new dimlist for constant slices */
    SYMBOL      *sym;           /* symbol from lval */
    LEX_VAL     t;              /* temporary token type */
 
    slice_dim = (DIM_LIST *)NULL;
    ind = (E_TERM *)NULL;
    sym = lval->sym;
    sz = (E_TERM *)NULL;

  /*look for empty lower index in slice*/ 
    if (found (O_COLON)) 
        {
        ind = fill_int_expr (ST_INTEGER, 1); 
        back_tok (O_COLON); 
        }
    else /* there should be an index */
        { 
      /*get the index expression*/
        ind = get_expr (int_typ, DEFAULT_TC); 
        ind = cast_expression (integer_typ, ind, CAST_NUMERIC); 
 
      /*check constant index against array bounds*/ 
        if (ind->e_type == L_ICON) 
            { 
            if ((ind->value.vals.val <= 0)  
                || (dim->hi && (ind->value.vals.val > dim->hi)))
                p_error_pos (BAD_ARRAY_INDEX, ind->ch_pos); 
            }
        } 
 
  /*look for slice*/ 
    if (found (O_COLON)) 
        { 
      /*determine the next token*/ 
        t = get_tok(); 
        back_tok (t);

      /*get the upper index*/
        if ((t == O_COMMA) || (t == O_RBRACK)) 
            { 
            if (dim->hi != ANY_HI)
                upper_index = fill_int_expr (ST_INTEGER, dim->hi); 
            else /* conformant */ 
                upper_index = fill_func_call (F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0,  
                                2, (CAST_OK E_TERM *)lval, fill_int_expr (ST_INTEGER, dim_num));
            }
        else /* there should be an index */
            {
            upper_index = get_expr (int_typ, DEFAULT_TC); 
            upper_index = cast_expression (integer_typ, upper_index, CAST_NUMERIC); 
            }
        
      /*if constant slice*/ 
        if ((ind->e_type == L_ICON) && (upper_index->e_type == L_ICON))
            { 
          /*bounds check the upper index*/ 
            if (upper_index->value.vals.val < ind->value.vals.val)  
                p_error_pos (NEGATIVE_SLICE, upper_index->ch_pos);
            if (dim->hi && (upper_index->value.vals.val > dim->hi)) 
                p_error_pos (BAD_ARRAY_INDEX, upper_index->ch_pos);

          /*create a dimlist for the size of the slice*/
            slice_dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST)); 
            *slice_dim = *dim; 
            slice_dim->hi = upper_index->value.vals.val - ind->value.vals.val + 1; 
            } 
        else /* variable slice*/ 
            { 
          /*create ANY_HI dimlist for slice*/ 
            slice_dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST)); 
            *slice_dim = *dim; 
            slice_dim->hi = ANY_HI; 
            } 
             
      /*if conformant array or variable slice*/
        if ((sym->flags & ST_CONF_ARR) || (slice_dim->hi == ANY_HI))
            { 
          /*create the number of elements expression (using F_N_ELEM) */ 
            num_elem = fill_func_call (F_N_ELEM, p_n_elem, ST_INTEGER, 0,  
                        4, (CAST_OK E_TERM *)lval, fill_int_expr (ST_INTEGER, dim_num), ind, 
                           upper_index); 
 
          /*create the element size expression*/
            if (dim->size) 
                elem_size = fill_int_expr (ST_INTEGER, dim->size); 
            else /* must be calculated */
                elem_size = fill_func_call (F_CONF_SIZE, p_conf_size, ST_INTEGER,
                            0, 2, (CAST_OK E_TERM *)lval, fill_int_expr (ST_INTEGER, dim_num)); 
 
          /*combine the two to form the array size*/ 
            sz = tree_typ (MULTIPLY_OP, ST_INTEGER, 0, elem_size, num_elem);
            } 
        else /* constant slice of normal array */ 
            { 
          /*array size is known*/ 
            sz = fill_int_expr (ST_INTEGER, (slice_dim->hi * slice_dim->size)); 
            }
        } 
    else /* not a slice */ 
        { 
      /*type of this array is the next dimension*/ 
        slice_dim = dim->next; 
        }
 
  /*return the expressions*/ 
    *size = sz; 
    *index = ind; 
 
    return (slice_dim);
}            


/*-h-   E_TERM *tree (ty, pos, l, r)
 *
 *      LEX_VAL     ty      - The lexical item to be the
 *                            new root of the tree
 *      COUNT       pos     - position of ty in the line
 *      E_TERM      l       - pointer to the left node
 *      E_TERM      r       - pointer to the right node
 *
 *  build a tree using args as filler
 */

E_TERM *tree( LEX_VAL ty, COUNT pos, E_TERM *l, E_TERM *r)
    {
    E_TERM *p = (E_TERM *) calloc(1, sizeof (E_TERM));
    p->e_type = ty;
    p->ch_pos = pos;
    p->left = l;
    p->right = r;
    return (p);
    }


/*-h-   E_TERM *tree_typ (ty, btyp, pos, l, r) 
 * 
 *      LEX_VAL     ty      - The lexical item to be the
 *      BASE_TYP    btyp    - base type of node
 *                            new root of the tree
 *      COUNT       pos     - position of ty in the line
 *      E_TERM      l       - pointer to the left node
 *      E_TERM      r       - pointer to the right node
 *
 *      Build a tree using args as filler
 */

E_TERM *tree_typ (LEX_VAL ty, BASE_TYP btyp, COUNT pos, E_TERM *l, E_TERM *r)
{ 
    E_TERM *p = tree (ty, pos, l ,r);
    p->typ.base_typ = btyp; 
    return (p); 
}


/*-h-   E_TERM *ty_check (p)
 *
 *      E_TERM      *p      - pointer to the expression tree
 *                            to be type checked
 *
 *      typify an expression tree
 */

E_TERM *ty_check(E_TERM *p)
    {
    LCOUNT   constant; 
    TDEF    typ;
    E_TERM  *l; 
    E_TERM  *r;

    memset(&typ, 0, sizeof(TDEF));
    
    if (!p)
        return (p);
    ty_check(p->left);
    ty_check(p->right);
 
    if (debug_tcheck)
        { 
        printf ("ty_force tree:\n"); 
        d_print_tree (p, 1);  
        }

    set_error_pos (p->ch_pos);
    l = p->left; 
    r = p->right;
 
    switch (p->e_type)  
        {                                                                     
        case L_ICON:
        case L_WCON:
        case L_UCON:
            constant  = p->value.vals.val ; 
            switch  (p->typ.base_typ )
                {       
                case ST_SHORT:                                       
                    if (( constant < MIN_SHORT) || (constant > MAX_SHORT ))
                        p_error_pos (BAD_SHORT_CONST, p->ch_pos);
                    break;
                case ST_WORD:  
                    if (( constant < MIN_WORD ) || (constant > MAX_WORD ))
                        p_error_pos (BAD_WORD_CONST, p->ch_pos);
                    break ;
                }
            break;

        case EQUALITY_OP:
        case NOTEQ_OP:
            ty_force(l, r, 
                     ST_NUMERIC + ST_STRING + ST_SET + ST_LIST_TYPE + ST_PIN + ST_PIN_GROUP + ST_OBJECT, 
                     YES, &typ); 
            p->typ.base_typ = ST_BOOLEAN; 
            p->typ.dim = (DIM_LIST *)NULL;
            break; 

        case GREATEQ_OP: 
        case LESSEQ_OP: 
            ty_force (l, r, ST_NUMERIC + ST_STRING + ST_SET, YES, &typ); 
            p->typ.base_typ = ST_BOOLEAN; 
            p->typ.dim = (DIM_LIST *)NULL;
            break; 

        case GREAT_OP: 
        case LESS_OP: 
            ty_force (l, r, ST_NUMERIC + ST_STRING, YES, &typ); 
            p->typ.base_typ = ST_BOOLEAN; 
            p->typ.dim = (DIM_LIST *)NULL;
            break; 
        
        case ADD_OP: 
            ty_force (l, r, ST_NUMERIC + ST_LIST_TYPE + ST_STRING, YES, &p->typ);
            break; 
        
        case SUBTRACT_OP: 
            ty_force (l, r, ST_NUMERIC + ST_LIST_TYPE + ST_SET, YES, &p->typ);
            break; 

        case SHORT_OP: 
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_SHORT;
            break;

        case WORD_OP:
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_WORD;
            break;

        case INTEGER_OP:
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_INTEGER;
            break;
        
        case LWORD_OP:
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_LWORD;
            break;
        
        case DOUBLE_OP:
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_DOUBLE;
            break;
        
        case FLOAT_OP:
            check_typ( p->left, ST_NUMERIC + ST_BOOLEAN, NO);
            p->typ.base_typ = ST_FLOAT;
            break;            

        case ROUND_OP: 
            check_typ(p->left, ST_REAL, NO);
            p->typ.base_typ = ST_INTEGER;
            break;

        case MULTIPLY_OP: 
        case DIVIDE_OP:
        case POWER_OP:
            ty_force (l, r, ST_NUMERIC, YES, &p->typ); 
            break; 
            
        case INCLUSION_OP: 
            check_typ (r, ST_SET + ST_LIST_TYPE, NO); 
            if (r->typ.base_typ == ST_SET)
                {
                check_typ (l, ST_INT, NO); 
                if (!(l->typ.base_typ & ST_INTEGER))
                    p->left = l = cast_expression (integer_typ, l, CAST_NUMERIC);
                }
            else if (r->typ.base_typ == ST_LIST)
                check_typ (l, ST_WORD, NO); 
            else if (r->typ.base_typ == ST_PIN_LIST)
                check_typ (l, ST_PIN, NO); 
            p->typ.base_typ = ST_BOOLEAN;
            p->typ.dim = (DIM_LIST *)NULL;
            l->typ.base_typ = one_type (l->typ.base_typ);
            break;

        case BIT_LSHIFT_OP: 
        case BIT_RSHIFT_OP: 
        case BIT_LROTATE_OP: 
        case BIT_RROTATE_OP: 
            if (l->typ.base_typ == ST_SET)
                {
                check_typ (l, ST_INT + ST_SET, NO); 
                check_typ (r, ST_INT, NO); 
                p->typ = l->typ;
                r->typ.base_typ = one_type (r->typ.base_typ); 
                 if (!(r->typ.base_typ & ST_INTEGER))
                    p->right = r = cast_expression (integer_typ, r, CAST_NUMERIC);
                }
            else /* force the same type */ 
            ty_force (l, r, ST_INT, YES, &p->typ);
            break;            

        case BIT_OR_OP: 
        case BIT_AND_OP:
        case BIT_XOR_OP:
            ty_force (p->left, p->right, ST_INT + ST_SET, YES, &p->typ); 
            break;
 
        case BIT_NOT_OP:
            check_typ (l, ST_INT + ST_SET, YES); 
            p->typ = l->typ; 
            if (mtypes(l->typ.base_typ))  
                m_types = YES;
            break; 

        case MOD_OP: 
            ty_force (p->left, p->right, ST_INT, YES, &p->typ);
            break;

        case NEGATE_OP: 
            check_typ (p->left, ST_NUMERIC, YES); 
            p->typ = p->left->typ; 
            if (mtypes(p->left->typ.base_typ))  
                m_types = YES;
            break; 
 
        case BOOL_AND_OP: 
        case BOOL_OR_OP: 
        case BOOL_XOR_OP:
            ty_force (l, r, ST_BOOLEAN, YES, &p->typ);
            break;

        case BOOL_NOT_OP: 
            check_typ (l, ST_BOOLEAN, YES); 
            p->typ = l->typ;
            if (mtypes(l->typ.base_typ))  
                m_types = YES;
            break; 
 
        case FUNC_CALL: 
            if (p->value.vals.func->args && (p->value.vals.func->args->is_xpr) && 
                (mtypes(p->value.vals.func->args->arg.xpr->typ.base_typ)))
                m_types = YES; 

        default: 
            break; 
    }                              
 
    return (p);
    }


/*-h-   VOID check_typ (p, etyp, arrays) 
 * 
 *      E_TERM   *p          - term whose type is to be checked 
 *      BASE_TYP etyp        - expected base type 
 *      BOOL     arrays      - YES if arrays are valid
 * 
 *      Checks p->typ to determine if it is a valid type
 *      Issues an error message if it isn't
 */ 

VOID check_typ (E_TERM *p, BASE_TYP etyp, BOOL arrays)
    { 
    if (!(p->typ.base_typ & etyp) || (!arrays && p->typ.dim)) 
        { 
        set_error_pos (p->ch_pos);
        p_error_str (BAD_TYPE, d_find_types(p->typ));
        } 
    p->typ.base_typ &= etyp;    
    }    


/*-h-  TEXT *get_type_name (TDEF typ)
 * 
 *     TDEF   typ  - type def
 * 
 *     Using typ's gsym field, return type name (if it exists).
 *     Otherwise, return "NO_TYPE_NAME".
 */ 

const char *get_type_name(TDEF typ)
{
    if (typ.gsym && typ.gsym->get_sym())
        return typ.gsym->get_sym()->name;
    else
        return "NO_TYPE_NAME";
}


/*-h-   VOID ty_force (l, r, etyp, scalar, typ) 
 * 
 *      E_TERM      *l      - left subtree 
 *      E_TERM      *r      - right subtree 
 *      BASE_TYP    etyp    - valid base types 
 *      BOOL        scalar  - YES if scalar - array combinations are 
 *                            legal 
 *      TDEF        *typ    - Returned type
 * 
 *      Performs any necessary type forcing and bitches 
 *      if things are not of the same type 
 */ 
 
VOID ty_force (E_TERM *l, E_TERM *r, BASE_TYP etyp, BOOL scalar, TDEF *typ)
    {  
    TEXT typ_text[256];
    BASE_TYP btyp;
 

  /*make sure each argument is of the correct base type*/ 
    check_typ (l, etyp, YES); 
    check_typ (r, etyp, YES);

  /*determine the combined type*/
    btyp = l->typ.base_typ & r->typ.base_typ;
 
  /*check for base type mismatch*/ 
    if (!btyp)  
        {
        strcpy (typ_text, d_find_types (l->typ));
        p_error_2str (TYPE_CONFLICT, typ_text, d_find_types (r->typ));
        }

  /*check for struct mismatch*/ 
    if (is_struct_type(btyp) && l->typ.gsym != r->typ.gsym)
        {
        p_error_2str(TYPE_CONFLICT, l->typ.gsym->get_sym()->name, 
                     r->typ.gsym->get_sym()->name);
        }

  /*make sure that array dimensions (if any) are compatible*/ 
    if (l->typ.dim && r->typ.dim) 
        check_dims (&l->typ, &r->typ, 0);
    else if (l->typ.dim || r->typ.dim) 
        {
        if (!scalar) 
            { 
            strcpy (typ_text, d_find_types (l->typ));
            p_error_2str (TYPE_CONFLICT, typ_text, d_find_types (r->typ));
            } 
        }

  /*set flag if multiple types are still present*/
    if (!m_types) 
        if (mtypes(btyp) || m_arg_types(r) || m_arg_types(l))  
            m_types = YES;

  /*force each of the base types to the combined type*/
    r->typ.base_typ = l->typ.base_typ = btyp; 
 
  /*determine the combined type to return*/ 
    typ->base_typ = btyp; 
    if (l->typ.dim && r->typ.dim) 
        typ->dim = ty_merge_dims (l->typ.dim, r->typ.dim);
    else if (l->typ.dim) 
        typ->dim = l->typ.dim; 
    else if (r->typ.dim) 
        typ->dim = r->typ.dim; 
    else 
        typ->dim = (DIM_LIST *)NULL;
 
    }

/*-h-   DIM_LIST *ty_merge_dims (l, r) 
 * 
 *      DIM_LIST    *l      - left dim list 
 *      DIM_LIST    *r      - right dim list 
 * 
 *      Ty_merge_dims returns a merged dim list that represents the combined 
 *      type of two arrays.  Normally, whenever a dimension of ANY_HI is merged  
 *      with a dimension of known size, the known size must be returned.  This 
 *      is not true, however, when there are unknown sizes (ANY_HI) in each 
 *      list and they are not in the same dimensions.  Consider: 
 * 
 *              a[20,*] + b[*,20] 
 * 
 *      If each dimension were checked invidividually, the resultant type 
 *      would have to be [20,20].  At runtime, though, we only check that 
 *      the total size is the same.  This check would pass if the arrays 
 *      had actual sizes of: 
 * 
 *              a[20,10] + b[10,20] 
 * 
 *      Since only the total is known to be correct, the individual 
 *      dimensions are unknown.  At least one dimension must remain of unknown 
 *      size so that size checking continues in the expression tree.
 *      If all of the sizes were known, checking would no longer be done, and 
 *      erroneous results could occur:
 * 
 *          c[20,20] = a[20,*] + b[*,20] 
 * 
 *      If the expression returned [20,20], no check would be made on the 
 *      assignment and if the actual sizes were [20,30] and [30,20], locations 
 *      past the end of c would be modified by the assignment statement.
 */ 
 
DIM_LIST *ty_merge_dims (DIM_LIST *l, DIM_LIST *r)
{ 
    DIM_LIST    *d;
    INT         l_unknown; 
    INT         r_unknown;

  /*initialize the number of unknown size dimensions on both sides*/ 
    l_unknown = r_unknown = 0;

  /*if either list is all constant, return it*/ 
    for (d = l; d; d = d->next) 
        if (d->hi == ANY_HI) 
            l_unknown++;
    if (!l_unknown) 
        return (l);
    for (d = r; d; d = d->next) 
        if (d->hi == ANY_HI) 
            r_unknown++;
    if (!r_unknown) 
        return (r);
 
  /*return the dimlist with the least number of unknowns*/ 
    if (l_unknown < r_unknown) 
        return (l); 
    else  
        return (r);

#ifdef COMPLEX_WAY_JHP

  /*if the ANY_HI dimensions are the same, return either list*/ 
    for (d = l, p = r; d; d = d->next, p = p->next) 
        if (d->hi != p->hi) 
            break;
    if (!d)
        return (l); 
 
  /*make a new list with the combined dimensions (note list is made backwords)*/
    p = NULL; 
    for (; l; l = l->next, r= r->next) 
        { 
        d = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
        if (l->hi == ANY_HI)  
            *d = *l; 
        else /* maybe right is ANY_SIZE */            
            *d = *r;            
        d->next = p; 
        p = d;
        }                  

  /*reorder dim-list and calculate the sizes*/ 
    last = NULL; 
    size = p->size;     /* the last size must be there */
    while (p) 
        { 
        d = p; 
        p = p->next; 
        d->size = size; 
        size *= d->hi;  /* note that sizes end up zero if hi is zero */ 
        d->next = last; 
        last = d; 
        } 

    return (last);
 
#endif
}


/*-h-   BOOL check_dims (ltyp, rtyp, flags) 
 * 
 *      TDEF    *ltyp     - left type  
 *      TDEF    *rtyp     - right type 
 *      LWORD   flags     - Current flags: 
 *                             MULTIHACK      - Do special checking (see code)
 *                             QUEUE_ARG      - Other special checking 
 *                             NO_ERROR_PRINT - Don't print error msg
 *
 *      Checks two dimension lists for equality.  If any dimension is not the 
 *      same or there are not the same number of dimensions (except for the
 *      multisite hack, dim_error is set YES and returned.  If the 
 *      NO_ERROR_PRINT flag is not set, p_error is called.
 *
 * NOTE:     
 *      JTM     07-JUN-88   Added checking for size of array so that a mismatch
 *                          in size causes a type checking error
 */ 
 
BOOL check_dims (TDEF *ltyp, TDEF *rtyp, LWORD flags)
    { 
    DIM_LIST *ldim, *rdim; 
    TEXT      typ_text[256];

    // If MULTIHACK flag is on, then we allow a one-dimensional 
    // multisite array (really a two-dimensional array) passed in rtyp to be 
    // matched with a regular one-dimensional array in ltyp.  This is used by
    // get_expr() when it is passed the MULTIHACK flag.

    BOOL dim_error = NO;
    if ((flags & MULTIHACK) && is_multisite_type(rtyp->base_typ) && 
         num_dims(*rtyp) == 2 && num_dims(*ltyp) == 1)
        {
        // Skip over multisite dimension in rtyp
        rdim = rtyp->dim->next;
        }
    // If QUEUE_ARG  flag is on, then we allow a n-dimensional 
    // multisite array (really a n+1-dimensional array) passed in rtyp to be 
    // matched with a regular n-dimensional array in ltyp.  This is used by
    // get_expr() when it is passed the QUEUE_ARG flag.

    else if ((flags & QUEUE_ARG) && is_multisite_type(rtyp->base_typ) && 
         (num_dims(*rtyp) == (num_dims(*ltyp) + 1)))
        {
        // Skip over multisite dimension in rtyp
        rdim = rtyp->dim->next;
        }
    else
        rdim = rtyp->dim;

    for (ldim = ltyp->dim; ldim && rdim; ldim = ldim->next, rdim = rdim->next) 
        {
        if ((ldim->hi == ANY_DIM) || (rdim->hi == ANY_DIM))
            return NO;                                             

        // The next check enforces the rule that all dimensions
        // and the "base type" must be the same size
        if (ldim->hi && rdim->hi && (ldim->hi != rdim->hi))
            dim_error = YES;
        }
 
    if (ldim || rdim) 
        dim_error = YES;

    if (dim_error)
        { 
        // Print err msg if okay to print.  Currently, only one type of err msg.
        if (!(flags & NO_ERROR_PRINT))
            {
            strcpy (typ_text, d_find_types (*ltyp));
            p_error_2str (TYPE_CONFLICT, typ_text, d_find_types (*rtyp));
            }
        }

    return dim_error;
    } 
 

/*-h-   VOID check_base_size (typ1, typ2) 
 * 
 *      TDEF        typ1        - first type 
 *      TDEF        typ2        - second type 
 * 
 *      check_base_size compares the base sizes of typ1 and typ2 and issues 
 *      the error message BAD_ARRAY_BASE_SIZE if they are not zero and not the  
 *      same.  Some built-ins will accept arguments of any base size, these will 
 *      have a base size of zero.  It is called to check the base sizes of sets,  
 *      lists, and strings in array expressions, where their sizes must match  
 *      exactly.
 */ 
 
VOID check_base_size (TDEF typ1, TDEF typ2)
{ 
    LWORD       size1;
    LWORD       size2; 
    DIM_LIST    *dim; 
    
  /*don't bother to check if both aren't arrays*/
    if (!typ1.dim || !typ2.dim) 
        return; 

  /*find the size of typ1*/
    for (dim = typ1.dim; dim->next; dim = dim->next) 
        ; 
    size1 = dim->size; 
 
  /*find the size of typ2*/ 
    for (dim = typ2.dim; dim->next; dim = dim->next) 
        ; 
    size2 = dim->size; 
 
    if ((size1 && size2) && (size1 != size2))
        p_error (BAD_ARRAY_BASE_SIZE);
} 

/*-h-   COUNT get_fnum (fdescr, rtyp, typ) 
 * 
 *      FUNC_DESCR  *fdescr     - the function descriptor 
 *      TDEF        rtyp        - the type that determines the 
 *                                result type
 *      TDEF        *typ        - function type (returned) 
 * 
 *      Returns the function number that corresponds to a 
 *      particular argument or result type.  Also returns 
 *      the type of the function 
 */ 
 
COUNT get_fnum (FUNC_DESCR *fdescr, TDEF       rtyp, TDEF       *typ)
    { 

    FNUM        *fnum;
    DIM_LIST    *dim;

  /*check for no arguments or specifying type*/ 
    if (!rtyp.base_typ) 
        { 
        *typ = fdescr->result;
        return (fdescr->fnum->func_no);
        }

    if (fdescr->flags & RES_TYP) 
        *typ = rtyp; 
    else if (fdescr->flags & SCLR_RES) 
        { 
        typ->base_typ = rtyp.base_typ; 
        typ->dim = (DIM_LIST *)NULL;
        }
    else if (fdescr->flags & SCLR_XFER) 
        {
        *typ = cpy_typ (fdescr->result);  /* must make a copy because we change 
                                             the sizes below */
        typ->base_typ = rtyp.base_typ; 
 
      /* 
       * Calculate the size fields for the resulting dimlist.  This is done 
       * by determining the element size and then calculating the size for 
       * each dimension.  The element size is always known if it is a basic 
       * type.  If it is a complex type, the element size must be taken from 
       * the size field in the argument array.  If the type is complex and not 
       * an array, we can't calculate the size and so we panic.  Obviously, this 
       * is not supposed to happen
       */

        if (typ->dim) 
            {
            if (typ->base_typ & ST_NUMERIC) 
                calc_dim_size (typ->dim, get_size (typ->base_typ));
            else /* not a numeric type, can't get size from type */  
                {
                if (rtyp.dim) 
                    { 
                    for (dim = rtyp.dim; dim->next; dim = dim->next) 
                        ; 
                    calc_dim_size (typ->dim, dim->size); 
                    } 
                else 
                   panic ("SCLR_XREF of non-numeric non-array type in get_fnum"); 
                } 
            }
        }
    else if (fdescr->flags & ARR_XFER) 
        { 
        typ->base_typ = fdescr->result.base_typ; 
        typ->dim = rtyp.dim; 
        }
    else 
        *typ = fdescr->result;        
 
    if (mtypes(rtyp.base_typ)) 
        return (0);

    for (fnum = fdescr->fnum; (fnum->btyp && (fnum->btyp != rtyp.base_typ)); fnum++) 
        ;
    if (fnum->func_no == NULL_INIT_BASE_TYP)
        p_error_str (UNSUPPORTED_TYPE, d_find_types(rtyp));
 
    return (fnum->func_no); 
    }


/*-h-   DIM_LIST *calc_dim_size (dim, bsize) 
 * 
 *      DIM_LIST        *dim        - dimlist whose sizes need to be calculated 
 *      LCOUNT          bsize       - base size of element 
 * 
 *      calc_dim_size processes the dimlist and fills in the size fields.  it 
 *      returns a pointer to the list 
 */ 
 
DIM_LIST *calc_dim_size (DIM_LIST *dim, LCOUNT bsize)
{ 
    if (dim->next) 
        {
        calc_dim_size (dim->next, bsize); 
        dim->size = dim->next->hi * dim->next->size; 
        } 
    else 
        dim->size = bsize; 
 
    return (dim); 
 
} 
    

/*-h-   ARG_LIST *reverse_args (args) 
 * 
 *      ARG_LIST    *args       - argument list to reverse 
 * 
 *      Reverse_args reverses the order of arguments in the 
 *      list. 
 */ 
 
ARG_LIST *reverse_args (ARG_LIST *args)
    { 
    ARG_LIST    *farg; 
    ARG_LIST    *narg;
    
    farg = (ARG_LIST *)NULL;
    while (args) 
        { 
        narg = args->next; 
        args->next = farg; 
        farg = args; 
        args = narg; 
        }

    return (farg); 
    } 
 
/*-h-   ARG_LIST *fill_sym_arg (sym, typ, offset, size) 
 * 
 *      SYMBOL      *sym        - symbol to use 
 *      TDEF        typ         - type of argument 
 *      E_TERM      *offset     - offset expression (if any) 
 *      E_TERM      *size       - size expression (if any) 
 * 
 *      Fill_sym_arg returns an lval argument filled with the specified 
 *      information. 
 */ 
 
ARG_LIST *fill_sym_arg (SYMBOL *sym, TDEF typ, E_TERM *offset, E_TERM *size)
{ 
    ARG_LIST    *arg; 
    LVAL        *lval;
 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = NO; 
    arg->arg.lval = lval = (LVAL *) calloc (1, sizeof (LVAL)); 
    lval->sym = sym; 
    lval->typ = typ; 
    lval->offset = offset; 
    lval->size = size; 
 
    return (arg); 
} 
 
/*-h-   E_TERM *lval_to_expr (lval) 
 * 
 *      LVAL        *lval       - lval to turn into expression 
 * 
 *      lval_to_expr puts the lval into an expression term and returns the 
 *      expression. 
 */ 
 
E_TERM *lval_to_expr (LVAL *lval)
{ 
    E_TERM  *p;

    p = tree (L_IDENT, 0, (E_TERM *)NULL, (E_TERM *)NULL); 
    p->value.vals.lval = *lval;
    alignCopyStruct(&lval->typ, &p->typ, sizeof(TDEF));
    p->typ = lval->typ;
 
    return (p); 
}


/*-h-   E_TERM *array_cast( E_TERM *p, TDEF typ, INT func_no) 
 * 
 *      E_TERM      *p          - expression to cast 
 *      TDEF        typ         - desired resulting type 
 *      INT         func_no     - built-in function no
 * 
 *      array_cast calls the correct built-in to cast p to the desired type.  
 */ 

PRIVATE E_TERM *array_cast( E_TERM *p, TDEF typ, INT func_no)
{

    SYMBOL      *bif;
    ARG_LIST    *in_arr;
    ARG_LIST    *in_type;
    E_TERM      *term;
    if(p->typ.base_typ & ST_SET)
	p_error_str (UNSUPPORTED_TYPE, d_find_types(p->typ));
    
    /* find the right built-in to do the cast*/
    bif  = find_typecast_bif (typ.base_typ); 
    assert (bif != NULL);    
    term = tree (FUNC_CALL, p->ch_pos, (E_TERM *)NULL, (E_TERM *)NULL);

    /* turn the expression into an argument*/
    in_arr = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    in_arr->is_xpr = YES; 
    in_arr->arg.xpr = p;

    in_type = fill_expr_arg(fill_int_expr(ST_INTEGER, p->typ.base_typ));
    in_arr->next = in_type;
    term->value.vals.func = (PROC *) calloc (1, sizeof(PROC));
    term->value.vals.func->args = in_arr;

    term->value.vals.func->proc_no = func_no;
    term->value.vals.func->proc_def = bif;
    term->typ = typ;
     
    return term;
}
