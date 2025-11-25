/*  Reduce Expressions for LTX2
 * 
 *          Copyright 1983 - 1994, LTX Corporation
 */  

/*    REVISION HISTORY : most recent first 
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  02-23-95    jhp added break_optimizer to force the apollo 6.9 compiler
 *              not to optimize out an assignment of a a double to a float
 *	02-14-95	Ken	Added 1 to alloc'd length of reducing two strings.
 *					Purify detected a read 1 past previous alloc
 *  11-May-94	bsa	Changed SET to T_SET to make the gnu compiler happy.
 *  12-Feb-93	tga	In reduce_expr() - replaced "tval" with 
 *			"dn" in sscanf() call for DOUBLE_OP case (spr #3836).
 *  30-Jul-91	JHP	changed reduce to handle empty sets (of zero size)
 *  21-nov-89	NDG	Fixed bugs in for X_LISTCON in reduce_expr()
 *  03/14/89	JTM	Fixed bug in ST_LWORD = ST_FLOAT changed 
 *			to == ST_FLOAT in reduce_expr
 *  02/06/89	JTM	Fixed bug in set_error_pos processing that should 
 *			allow errors to be reported correctly in routines 
 *			called immediately after this one.
 *  08-jul-88	NDG	fix reduce_expr   to return the right expression
 *			in the case of typecasting on constants   
 *  26-MAY-88	JTM	Added hooks to handle run-time faults from 
 *			arithmetic operators
 *  24-MAY-88	JTM	added removal of redundant type casting operators
 *  13-may-88	NDG	add logic to reduce TypeCast expressions
 *
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "include/reduce.h"
#include "include/symbol.h"
#include "include/lex.h"    
#include "include/ltx2.h"
#include "include/dseg.h"

#include "include/ltx2_error.h"
#include "include/ftab.h"
#include "include/globals.h"
#include "include/util.h"         
#include "include/heap.h"         
#include "include/gen_lib.h"
#include "include/statement.h"
#include "include/ltx2_debug.h"
#include "include/setlib.h"
#include "include/rotate.h"
#include "include/listlib.h"
#include "include/panic.h"


/*****************************************************************************/
/*                external declarations                                      */
/*****************************************************************************/

EXPORT      BOOL    math_error_expected = NO;
EXPORT      COUNT   math_error_found    = 0;

PRIVATE VOID break_optimizer (FLOAT *);

/*-h-   BOOL both_int (lt, rt) 
 * 
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_int returns YES if left and right are both integer 
 *      constants and NO otherwise 
 */ 
 
#define both_int(lt,rt)     (((lt) == L_ICON) && ((rt) == L_ICON)) 
 
/*-h-   BOOL both_num (lt, rt) 
 * 
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_num returns YES if left and right are both integer
 *      or real constants and NO otherwise 
 */ 
 
#define both_num(lt,rt)     ((((lt) == L_ICON) || ((lt) == L_FCON)) \
                          && (((rt) == L_ICON) || ((rt) == L_FCON)))
 
 
/*-h-   BOOL both_bool (lt, rt)
 *
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_bool returns YES if left and right are both boolean 
 *      constants and no otherwise 
 */ 
 
#define both_bool(lt,rt)    (((lt) == L_BCON) && ((rt) == L_BCON))

/*-h-   BOOL both_str (lt, rt)
 *
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_str returns YES if left and right are both string
 *      constants and no otherwise 
 */ 
 
#define both_str(lt,rt)    (((lt) == L_SCON) && ((rt) == L_SCON))

/*-h-   BOOL both_set (lt, rt)
 *
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_set returns YES if left and right are both set 
 *      constants and no otherwise 
 */ 
 
#define both_set(lt,rt)    (((lt) == X_SETCON) && ((rt) == X_SETCON))

/*-h-   BOOL both_list (lt, rt) 
 * 
 *      LEX_VAL     lt      - lexical value of left subtree 
 *      LEX_VAL     rt      - lexical value of right subtree
 *
 *      Both_list returns YES if left and right are both list 
 *      constants and no otherwise 
 */ 
 
#define both_list(lt,rt)    (((lt) == X_LISTCON) && ((rt) == X_LISTCON))

/*-h-   DOUBLE dbl (p) 
 * 
 *      E_TERM      *p      - term for which a double value is desired
 * 
 *      Dbl returns a double representation of the constant value 
 *      in p.  p must be an integer or real constant 
 */ 
 
#define dbl(p)  (((p)->e_type == L_FCON) ? p->value.vals.dn : ((DOUBLE) p->value.vals.val))

/*-h-   LWORD round (dval) 
 * 
 *      DOUBLE      dval        - value to round 
 * 
 *      round returns a rounded lword 
 */ 
 
#define round(dval)     ((LWORD) ((dval) + 0.5))


/*-h-   E_TERM *reduce_expr (p)
 *
 *      E_TERM      *p      - pointer to expression tree to
 *                            be reduced
 *
 *      reduce an expression at compile time if possible
 *          o Constant folding 
 *          o integer(<integer_expression>)
 *          o lword(<lword_expression>)
 *          o short(<short_expression>)
 *          o word(<word_expression>)
 *          o float(<float_expression>)
 *          o double(<double_expression>)
 * NOTE:                 
 *  03/14/89	JTM	Fixed bug in ST_LWORD = ST_FLOAT changed to 
 *			== ST_FLOAT
 *  02/06/89	JTM	Fixed bug in set_error_pos processing that should 
 *			allow errors to be reported correctly in routines 
 *			called immediately after this one.
 *  12-Dec-88	JTM	Fixed handling of floating constants to truncate 
 *			doubles to float before performing operations.
 *  01-SEP-88	JTM	Problem reducing sub-expressions, expressions
 * 			below the top level were reduced but their associated
 *			pointers in the higher level tree were not changed
 *  08-jul-88	NDG	Problem returning expr on typecasting on constant 
 *  26-JUN-88	JTM	Problem with 0^0 power corrected 
 *  26-MAY-88	JTM	Problem with casts in appollo c e.g.
 *			(double) (float) d is taken as d by compiler
 *			and precision is not lost.  This causes error when
 *			assigning float constants (they loose no precision)
 *  19-MAY-88	JTM	Fixed unsigned operation on constants for *, /, 
 *			MOD, >>, and relational ops
 *  18-MAY-88	JTM	Added removal of redundant cast operators
 */

E_TERM *reduce_expr(FAST E_TERM *p)
{
    E_TERM  *l, *r;
    LEX_VAL t;
    LEX_VAL lt; 
    LEX_VAL rt; 
    BASE_TYP tl, tr;
    LCOUNT  tval;
    VALS    *lval;
    VALS    *rval;
    LSTR    str;
    TEXT    *lstr; 
    TEXT    *rstr;
    DOUBLE  dn;
    TEXT    typ_text[100];
    WORD    index;
    T_SET  *set;
    WORD    word_value;
    COUNT   short_value;                            
    LCOUNT  integer_value;
    LWORD   lword_value;
    FLOAT   floating_value;
    DOUBLE  double_value;

    memset(&str, 0, sizeof(LSTR));    
    
    math_error_found = 0;    

    if (!p)
        return (p);
    if (!p->left && !p->right) 
        return (p);
    l = p->left = reduce_expr(p->left);
    r = p->right = reduce_expr(p->right);

//printf("reduce_expr top:\n");
//d_print_tree(p);

  /*put the constants in more convenient variables*/
    t = p->e_type;
    lt = rt = 0;
    if (l) 
        {
        lt = l->e_type;                                                                                 
        tl = l->typ.base_typ;
        lval = & (l->value.vals); 
        lstr = lval->str.sptr; 
        } 
    if (r) 
        { 
        rt = r->e_type;      
        tr = r->typ.base_typ;
        rval = & (r->value.vals); 
        rstr = rval->str.sptr; 
        } 
                 
    if (r)
        set_error_pos(r->ch_pos);
    else
        set_error_pos(l->ch_pos);

    switch (t) 
        { 
        case SHORT_OP: 
          if ( tl == ST_SHORT )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if ( is_const( lt ) )
             {
             if (lt == L_SCON) 
                { 
                if (!lstr || !*lstr || !sscanf (lstr, "%lf", &dn))
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "short");    
                }
             else if (lt == K_VP_ACC) 
                   {
                   reduce_vp_acc_term (p, integer_typ);
                   return(p);
                   }
             else if (lt  == X_SETCON) 
                   {
                   set = &(l->value.vals.set);
                   if (set->setlen == 0)
                       tval = 0;
                   else
                       {
                       index = ((set->setlen + 15) / 16) - 1;
                       tval = set->setptr[index];
                       if (index)
                           tval |= set->setptr[index-1] << 16;
                       }
                   reduce_int_term (p, L_ICON, tval);   
                   }
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "short");    
             else  /* numeric type */ 
                {
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    dn = floating_value;
                    }
                else
                    dn = dbl( l );          

                math_error_expected = YES;
                short_value = (COUNT) dn;                  
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );

                reduce_int_term (p, L_ICON, short_value);   
                }
             
             p->typ.base_typ = ST_SHORT;
             }
          break;

        case WORD_OP: 
           
          if ( tl == ST_WORD )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if (is_const( lt ))
             {
             if (lt == L_SCON)
                { 
                if (!lstr || !*lstr || !sscanf (lstr, "%le", &dn))
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "word");     
                }
             else if (lt == K_VP_ACC)
                   {  
                   reduce_vp_acc_term (p, word_typ);
                   return(p); 
                   }
             else if (lt == X_SETCON) 
                   {
                   set = &(l->value.vals.set);
                   if (set->setlen)
                       dn = set->setptr[((set->setlen + 15) / 16) - 1];
                   else
                       dn = 0;
                   }
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "word");    
             else /* numeric type */ 
                {
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    dn = floating_value;
                    }
                else
                    dn = dbl( l );          
                }
                         
             math_error_expected = YES;
             word_value = (WORD) dn;
             math_error_expected = NO;
             if (math_error_found)
                p_error( math_error_found );

             reduce_int_term (p , L_ICON, word_value);   
             p->typ.base_typ = ST_WORD;
             }

          break ;

        case INTEGER_OP: 
                            
          if ( tl == ST_INTEGER )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if (is_const(lt ))
             {
             if (lt == L_SCON) 
               { 
               if (!lstr || !*lstr || !sscanf (lstr, "%le", &dn))
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "integer");
                math_error_expected = YES;
                tval = (LCOUNT) dn;
                math_error_expected = NO;
                if (math_error_found)
                    p_error(math_error_found);
               reduce_int_term (p, L_ICON, tval);    
               p->typ.base_typ = ST_INTEGER;
               return(p) ;
 
               }
             else if (lt == K_VP_ACC) 
                   reduce_vp_acc_term (p, integer_typ);
             else if (lt  == X_SETCON) 
                   {
                   set = &(l->value.vals.set);
                   if (set->setlen)
                       {
                       index = ((set->setlen + 15) / 16) - 1;
                       tval = set->setptr[index];
                       if (index)
                           tval |= set->setptr[index-1] << 16;
                       }
                   else
                       tval = 0;
                   reduce_int_term (p, L_ICON, tval);
                   }
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "integer");    
             else /* numeric type */ 
                {                               
                math_error_expected = YES;
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    integer_value = (LCOUNT) floating_value;
                    }
                else
                    integer_value = (LCOUNT) dbl(l);
                math_error_expected = NO;
                if (math_error_found)
                    p_error( math_error_found );
                reduce_int_term (p, L_ICON, integer_value);
                }
             p->typ.base_typ = ST_INTEGER;
             }
          break;
 
        case LWORD_OP: 
             
          if ( tl == ST_LWORD )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if (is_const(lt ))
             {
             if (lt == L_SCON) 
                {
                if (!lstr || !*lstr || !sscanf (lstr, "%le", &dn))
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "lword");  
                }
             else if (lt == K_VP_ACC)
                 {
                 reduce_vp_acc_term (p, unsigned_typ); 
                 return(p);
                 }
             else if (lt == X_SETCON) 
                 {
                 set = &(l->value.vals.set);
                 if (set->setlen)
                     {
                     index = ((set->setlen + 15) / 16) - 1;
                     tval = set->setptr[index];
                     if (index)
                         tval |= set->setptr[index-1] << 16;
                     }
                 else
                     tval = 0;
                 reduce_int_term (p, L_ICON, tval); 
                 }
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "lword");    
             else /* numeric type */                      
                {
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    dn = floating_value;
                    }
                else
                    dn = dbl( l );          
                        
                math_error_expected = YES;
                lword_value = (LWORD) dn;
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );

                reduce_int_term (p , L_ICON, lword_value);
                }

              p->typ.base_typ = ST_LWORD;
              }
          break;

        case FLOAT_OP: 
          
          if ( tl == ST_FLOAT )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if (is_const(lt ))
             {
             if (lt == L_SCON)   
                 {
                 if (!lstr || !*lstr || !sscanf (lstr, "%le", &dn)) 
                     p_error_pos (BAD_BIF_VAL, l->ch_pos, "float");       
                 math_error_expected = YES;
                 floating_value = dn;
                 math_error_expected = NO;
                 if (math_error_found)
                     p_error( math_error_found );
                 
                 reduce_real_term (p, L_FCON, floating_value);
                 }
             else if (lt == K_VP_ACC) 
                      reduce_vp_acc_term (p, float_typ);
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "float");    
             else /* numeric type */ 
                {          

/* Work around for apollo C compiler's reduction of ((double) (float) d) to d */
                                                            
                math_error_expected = YES;
                floating_value = (FLOAT) dbl(l);
                math_error_expected = NO;
                if (math_error_found)
                    p_error(math_error_found);

                reduce_real_term (p, L_FCON, floating_value ) ;

                }
                                         
             p->typ.base_typ = ST_FLOAT;
             }
          break;


        case DOUBLE_OP: 
          
          if ( tl == ST_DOUBLE )
             {
             lfree( (TEXT *)p);
             p = l;
             }
          else
          if (is_const(lt ))
             {
             if ( lt == L_SCON) 
                  {
                  if (!lstr || !*lstr || !sscanf (lstr, "%le", &dn)) 
                        p_error_pos (BAD_BIF_VAL, l->ch_pos, "double");
                  reduce_real_term (p, L_FCON, dn);
                  }
             else if (lt == K_VP_ACC) 
                  reduce_vp_acc_term (p, double_typ);
             else if (lt  == X_LISTCON) 
                    p_error_pos (BAD_BIF_VAL, l->ch_pos, "double");    
             else /* numeric type */ 
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    break_optimizer (&floating_value);
                    reduce_real_term( p, L_FCON, floating_value);
                    }
                else
                    reduce_real_term ( p, L_FCON, dbl( l ) );
             p->typ.base_typ = ST_DOUBLE;
             }

          break;

        case ROUND_OP:   
          
          if ( is_const(lt))
             {   
             if (lt == L_FCON)  
             {
                math_error_expected = YES;
                if (tl == ST_FLOAT)
                    {
                    floating_value = dbl(l);
                    lword_value = (LWORD) (floating_value + 0.5);
                    }
                else
                    lword_value = (LWORD) (dbl(l)+0.5);
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_int_term (p, L_ICON,  lword_value);     
             }
             else if ( !lt == L_IDENT )
                {
                strcpy (typ_text, d_find_types(l->typ));
                p_error_2str (WRONG_TYPE, typ_text, "float or double" );
                }
             }

          break;

        case CHECK_OP:
            if (is_const(lt))
                if (lval->val >= 0 && lval->val < p->value.vals.val)
                    reduce_int_term(p, L_ICON, lval->val);
            break;

        case BIT_AND_OP:
            if (both_int (lt, rt))
                reduce_int_term (p, L_ICON, (lval->val & rval->val));
            else if (both_set (lt, rt)) 
                reduce_set_term (p, X_SETCON, set_and (&lval->set, &rval->set));
            break;

        case BIT_OR_OP: 
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, (lval->val | rval->val)); 
            else if (both_set (lt, rt)) 
                reduce_set_term (p, X_SETCON, set_or (&lval->set, &rval->set));
            break; 
 
        case BIT_XOR_OP: 
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, (lval->val ^ rval->val));
            break;

        case BIT_NOT_OP: 
            if (lt == L_ICON) 
                reduce_int_term (p, L_ICON, (~(lval->val)));
            else if (lt == X_SETCON) 
                reduce_set_term (p, X_SETCON, set_not (&lval->set));
            break; 
 
        case BIT_LSHIFT_OP: 
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, (lval->val << rval->val));
            else if ((lt == X_SETCON) && (rt == L_ICON)) 
                reduce_set_term (p, X_SETCON, set_left_shift (&lval->set, (WORD)rval->val));
            break; 
 
        case BIT_RSHIFT_OP: 
            if (both_int (lt, rt))                                    
                {
                if (tl == ST_WORD || tl == ST_LWORD)
                    reduce_int_term (p, L_ICON, ((unsigned) lval->val >> (unsigned) rval->val));
                else        
                    reduce_int_term (p, L_ICON, (lval->val >> rval->val));
                }
            else if ((lt == X_SETCON) && (rt == L_ICON)) 
                reduce_set_term (p, X_SETCON, set_right_shift (&lval->set, (WORD)rval->val));
            break; 
            
        case BIT_LROTATE_OP:
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, lrotate (lval->val, rval->val));
            if ((lt == X_SETCON) && (rt == L_ICON)) 
                reduce_set_term (p, X_SETCON, set_lf_rotate (&lval->set, (WORD)rval->val));
            break; 
            
        case BIT_RROTATE_OP:
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, rrotate (lval->val, rval->val));
            if ((lt == X_SETCON) && (rt == L_ICON)) 
                reduce_set_term (p, X_SETCON, set_rt_rotate (&lval->set, (WORD)rval->val));
            break; 

        case BOOL_OR_OP:
            if (both_bool (lt, rt)) 
                reduce_int_term (p, L_BCON, (lval->val || rval->val)); 
            break; 
 
        case BOOL_AND_OP: 
            if (both_bool (lt, rt)) 
                reduce_int_term (p, L_BCON, (lval->val && rval->val)); 
            break; 
 
        case BOOL_NOT_OP: 
            if (lt == L_BCON)
                reduce_int_term (p, L_BCON, !(lval->val)); 
            break; 
 
        case NEGATE_OP: 
            if (lt == L_ICON) 
                reduce_int_term (p, L_ICON, - lval->val);
            else if (lt == L_FCON) 
                reduce_real_term (p, L_FCON, - lval->dn);
            break;

        case ADD_OP: 
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, lval->val + rval->val); 
            else if (both_num (lt, rt)) 
            {
                math_error_expected = YES;
                double_value = dbl(l) + dbl(r);
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_real_term (p, L_FCON, double_value); 
            }
            else if (both_str (lt, rt)) 
                {
                if ((lval->str.slen + rval->str.slen) > 255)
                    { 
                    set_error_pos (p->ch_pos); 
                    p_error (STRING_TOO_LONG); 
                    }
                str.slen = lval->str.slen + rval->str.slen; 
                str.sptr = (TEXT *) calloc (1, str.slen + 1); /* Purify detected a read 1 past */
                move_bytes ( (BYTE *)(str.sptr), (BYTE *)lval->str.sptr, lval->str.slen); 
                move_bytes ( (BYTE *)&str.sptr[lval->str.slen], (BYTE *)rval->str.sptr, rval->str.slen);
                reduce_str_term (p, L_SCON, &str);
                }
            else if (both_list (lt, rt)) 
                reduce_list_term (p, X_LISTCON, list_add (&lval->list, &rval->list));
            else /* check for additive identity */ 
                additive_identity (p);
            break; 
 
        case SUBTRACT_OP: 
            if (both_int (lt, rt)) 
                reduce_int_term (p, L_ICON, lval->val - rval->val); 
            else if (both_num (lt, rt)) 
            {
                math_error_expected = YES;
                double_value = dbl(l) - dbl(r);
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_real_term (p, L_FCON, double_value); 
            }
            else if (both_set (lt, rt)) 
                reduce_set_term (p, X_SETCON, set_remove (&lval->set, &rval->set));
            else if (both_list (lt, rt)) 
                reduce_list_term (p, X_LISTCON, list_remove (&lval->list, &rval->list));
            break; 
 
        case MULTIPLY_OP: 
            if (both_int (lt, rt)) 
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    reduce_int_term (p, L_ICON, (unsigned) lval->val * (unsigned) rval->val); 
                else
                    reduce_int_term (p, L_ICON, lval->val * rval->val);           
                }
            else if (both_num (lt, rt)) 
            {
                math_error_expected = YES;
                double_value = dbl(l) * dbl(r);
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_real_term (p, L_FCON, double_value); 
            }
            break; 
 
        case DIVIDE_OP: 
            if (((rt == L_ICON) && (rval->val == 0)) || ((rt == L_FCON) && (rval->dn == 0.0)))
                { 
                set_error_pos (r->ch_pos); 
                p_error (DIV_BY_0); 
                }
            if (both_int (lt, rt)) 
                {                      
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    {
                    math_error_expected = YES;
                    lword_value = (unsigned) lval->val / (unsigned) rval->val;
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, lword_value); 
                    }
                else 
                    {
                    math_error_expected = YES;
                    integer_value = lval->val/rval->val;
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, integer_value);           
                    }
                }
            else if (both_num (lt, rt))
            {
                math_error_expected = YES;
                double_value = dbl(l) / dbl(r);
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_real_term (p, L_FCON, double_value); 
            }
            break; 
 
        case MOD_OP: 
            if (both_int (lt, rt))                         
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    {
                    math_error_expected = YES;
                    integer_value = (unsigned) lval->val % (unsigned) rval->val;
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, integer_value); 
                    }
                else                                         
                    {
                    math_error_expected = YES;
                    integer_value =  lval->val %  rval->val;
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, integer_value); 
                    }
                }
            break; 
 
        case POWER_OP: 
            if (((lt == L_ICON) || (lt == L_FCON)) && ((dbl(l) < 0.0) || (dbl(l) == 0.0 && dbl(r)<=0.0)))
                p_error_pos (NEG_POWER, l->ch_pos);
            else if (both_int (lt, rt))                    
                {
                if (tl == ST_WORD || tl == ST_LWORD)
                    {
                    math_error_expected = YES;
                    integer_value = round(pow( (double) ((unsigned) lval->val), dbl(r)));
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, integer_value); 
                    }
                else
                    {
                    math_error_expected = YES;
                    integer_value = round(pow(dbl(l),dbl(r)));
                    math_error_expected = NO;
                    if (math_error_found)
                        p_error( math_error_found );
                    reduce_int_term (p, L_ICON, integer_value); 
                    }
                }
            else if (both_num (lt, rt)) 
                {
                math_error_expected = YES;
                double_value = pow(dbl(l),dbl(r));
                math_error_expected = NO;
                if (math_error_found)
                   p_error( math_error_found );
                reduce_real_term (p, L_FCON, double_value); 
                }
            break; 
 
        case EQUALITY_OP: 
            if (both_num (lt, rt)) 
                reduce_int_term (p, L_BCON, (dbl(l) == dbl(r))); 
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (!strcmp(lstr,rstr)));
            else if (both_set (lt, rt)) 
                reduce_int_term (p, L_BCON, (LCOUNT)set_equal (&lval->set, &rval->set));
            else if (both_list (lt, rt)) 
                reduce_int_term (p, L_BCON, list_equal (&lval->list, &rval->list));
            break; 
 
        case GREAT_OP:                                   
            if (both_int(lt,rt))
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    reduce_int_term(p, L_BCON, (unsigned) lval->val > (unsigned) rval->val);
                else
                    reduce_int_term (p, L_BCON, lval->val > rval->val);  
                }                                                    
            else if (both_num( lt, rt ))
                reduce_int_term (p, L_BCON, (dbl(l) > dbl(r)));  
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (strcmp(lstr,rstr) > 0));
            break; 
 
        case GREATEQ_OP: 
            if (both_int(lt,rt))
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    reduce_int_term(p, L_BCON, (unsigned) lval->val >= (unsigned) rval->val);
                else
                    reduce_int_term (p, L_BCON, lval->val >= rval->val);  
                }                                                    
            else
            if (both_num (lt, rt)) 
                reduce_int_term (p, L_BCON, (dbl(l) >= dbl(r))); 
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (strcmp(lstr,rstr) >= 0));
            else if (both_set (lt, rt)) 
                reduce_int_term (p, L_BCON, set_subset (&rval->set, &lval->set));
            break; 
 
        case LESS_OP: 
            if (both_int(lt,rt))
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    reduce_int_term(p, L_BCON, (unsigned) lval->val < (unsigned) rval->val);
                else
                    reduce_int_term (p, L_BCON, lval->val < rval->val);  
                }                                                    
            else
            if (both_num (lt, rt)) 
                reduce_int_term (p, L_BCON, (dbl(l) < dbl(r))); 
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (strcmp(lstr,rstr) < 0)); 
            break; 
 
        case LESSEQ_OP:                                    
            if (both_int(lt,rt))
                {
                if (tl == ST_WORD || tl == ST_LWORD || tr == ST_WORD || tr == ST_LWORD)
                    reduce_int_term(p, L_BCON, (unsigned) lval->val <= (unsigned) rval->val);
                else
                    reduce_int_term (p, L_BCON, lval->val <= rval->val);  
                }                                                    
            else
            if (both_num (lt, rt)) 
                reduce_int_term (p, L_BCON, (dbl(l) <= dbl(r))); 
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (strcmp(lstr,rstr) <= 0));        
            else if (both_set (lt, rt)) 
                reduce_int_term (p, L_BCON, set_subset (&lval->set, &rval->set));
            break;

        case NOTEQ_OP: 
            if (both_num (lt, rt)) 
                reduce_int_term (p, L_BCON, (dbl(l) != dbl(r))); 
            else if (both_str (lt, rt)) 
                reduce_int_term (p, L_BCON, (strcmp(lstr,rstr) != 0)); 
            else if (both_set (lt, rt)) 
                reduce_int_term (p, L_BCON, !set_equal (&lval->set, &rval->set));
            else if (both_list (lt, rt)) 
                reduce_int_term (p, L_BCON, !list_equal (&lval->list, &rval->list));
            break;

        case INCLUSION_OP: 
            if (lt == L_ICON) 
                { 
                if (rt == X_SETCON) 
                    reduce_int_term (p, L_BCON, set_element (&rval->set, (WORD)lval->val));
                else if (rt == X_LISTCON) 
                    reduce_int_term (p, L_BCON, list_include (&rval->list, (WORD)lval->val));
                }                
            break; 

        default: 
            break; 
 
        } 

    set_error_pos(-1);
//printf("reduce_expr returns:\n");
//d_print_tree(p);
    return (p);
}



/*-h-   VOID reduce_int_term (term, t, vval)
 * 
 *      E_TERM      *term       - term to reduce 
 *      LEX_VAL     t           - new expression lex_val 
 *      LCOUNT      vval        - new constant value 
 * 
 *      Reduce_int_term puts the new values into the term and 
 *      frees up the subtrees (if they are present) 
 */ 
 
VOID reduce_int_term (E_TERM *term, LEX_VAL t, LCOUNT vval)
{ 
    E_TERM  *r = term->right; 
    E_TERM  *l = term->left;
 
    term->e_type = t; 
    term->value.vals.val = vval; 

    if (t == L_ICON) 
        {
        // Try to assign a base_typ using base_typ's of left and right
        // subtrees.  Since an E_TERM never has a right subtree without 
        // a left, the following check covers all cases that base_typ 
        // can be assigned using subtrees.
        // base_typ must be included in ST_INT (reduce_INT_term)
        if (l && (l->typ.base_typ & ST_INT)
            && (!r || (r && l->typ.base_typ == r->typ.base_typ)))
            term->typ.base_typ = l->typ.base_typ;
        else
            term->typ.base_typ = ST_INT; 
        }
    else  
        term->typ.base_typ = ST_BOOLEAN;

    if (l) 
        lfree((TEXT *)l); 
    if (r) 
        lfree((TEXT *)r); 

    // Need to update the original pointers, not the local copies
    term->left = term->right = (struct e_term *)NULL;
}                                   


/*-h-   VOID reduce_real_term (term, t, vval)
 * 
 *      E_TERM      *term       - term to reduce 
 *      LEX_VAL     t           - new expression lex_val 
 *      DOUBLE      vval         - new constant value 
 * 
 *      Reduce_real_term puts the new values into the term and 
 *      frees up the subtrees (if they are present) 
 */ 
 
VOID reduce_real_term (E_TERM *term, LEX_VAL t, DOUBLE vval)
{ 

    term->e_type = t; 
    term->value.vals.dn = vval; 
    term->typ.base_typ = ST_REAL;
    if (term->left) 
        lfree ( (TEXT *)term->left); 
    if (term->right) 
        lfree ( (TEXT *)term->right); 
    term->left = term->right = (struct e_term *)NULL;
 
}

/*-h-   VOID reduce_vp_acc_term (term, typ)
 * 
 *      E_TERM      *term       - term to reduce 
 *      TDEF        typ         - type of new vp_acc
 * 
 *      Reduce_vp_acc_term puts the new values into the term and 
 *      frees up the subtrees (if they are present) 
 */ 
 
VOID reduce_vp_acc_term (E_TERM *term, TDEF typ)
{ 

    term->e_type = K_VP_ACC; 
    term->value.vals.vp_acc_typ = typ; 
    term->typ.base_typ = ST_VP_ACC;
    if (term->left) 
        lfree ( (TEXT *)term->left); 
    if (term->right) 
        lfree ( (TEXT *)term->right); 
    term->left = term->right = (struct e_term *)NULL;
 
}

/*-h-   VOID reduce_str_term (term, t, vval)
 * 
 *      E_TERM      *term       - term to reduce 
 *      LEX_VAL     t           - new expression lex_val 
 *      LSTR        *vval        - new constant value 
 * 
 *      Reduce_str_term puts the new values into the term and 
 *      frees up the subtrees (if they are present).  It uses 
 *      the actual LSTR text area passed to it, it does not  
 *      allocate space for a new one.
 */ 
 
VOID reduce_str_term (E_TERM *term, LEX_VAL t, LSTR *vval)
{ 


    term->e_type = t; 
    term->value.vals.str = *vval; 
    term->typ.base_typ = ST_STRING;
    if (term->left) 
        lfree ( (TEXT *)(term->left) ); 
    if (term->right) 
        lfree ( (TEXT *)(term->right) ); 
    term->left = term->right = (struct e_term *)NULL;
 
}

/*-h-   VOID reduce_set_term (term, t, vval)
 * 
 *      E_TERM      *term       - term to reduce 
 *      LEX_VAL     t           - new expression lex_val 
 *      T_SET	    *vval        - new constant value 
 * 
 *      Reduce_set_term puts the new values into the term and 
 *      frees up the subtrees (if they are present) 
 */ 
 
VOID reduce_set_term (E_TERM *term,LEX_VAL t, T_SET *vval)
{ 

    term->e_type = t; 
    term->value.vals.set = *vval; 
    term->typ.base_typ = ST_SET;
    if (term->left) 
        lfree ( (TEXT *)term->left); 
    if (term->right) 
        lfree ( (TEXT *)term->right); 
    term->left = term->right = (struct e_term *)NULL;
 
}

/*-h-   VOID reduce_list_term (term, t, vval)
 * 
 *      E_TERM      *term       - term to reduce 
 *      LEX_VAL     t           - new expression lex_val 
 *      LIST        *vval        - new constant value 
 * 
 *      Reduce_list_term puts the new values into the term and 
 *      frees up the subtrees (if they are present) 
 */ 
 
VOID reduce_list_term (E_TERM *term,LEX_VAL t,LIST *vval)
{ 

    term->e_type = t; 
    term->value.vals.list = *vval; 
    term->typ.base_typ = ST_LIST;
    if (term->left) 
        lfree ( (TEXT *)term->left); 
    if (term->right) 
        lfree ( (TEXT *)term->right); 
    term->left = term->right = (struct e_term *)NULL;
 
}
/*-h-   VOID mult_identity (term)
 * 
 *      E_TERM      *term       - term to check for multiplicative
 *                                identities 
 * 
 *      Mult_identity checks for x * 1 or x * 0 and reduces  
 *      accordingly.  It assummes that the it will only be called 
 *      for operators for which the identity is true. 
 */ 
 
VOID mult_identity (E_TERM *term)
{ 

    BOOL    left;
    E_TERM  *t; 
 
    if ((left = const_term(term->left, 0)) || const_term(term->right, 0)) 
        {
        term->value = (left) ? term->left->value: term->right->value;
        term->e_type = (left) ? term->left->e_type: term->right->e_type;
        lfree ( (TEXT *)term->left); 
        lfree ( (TEXT *)term->right); 
        term->left = term->right = (struct e_term *)NULL;
        } 
    else if (const_term(term->left, 1))  
        {
        lfree ( (TEXT *)term->left);
        t = term->right; 
        *term = *t; 
        lfree ( (TEXT *)t);                        
        } 
    else if (const_term(term->right, 1)) 
        {
        lfree ( (TEXT *)term->right);
        t = term->left; 
        *term = *t; 
        lfree ( (TEXT *)t);                        
        }
 
} 
 
/*-h-   VOID additive_identity (term) 
 * 
 *      E_TERM      *term       - term to check for additive identity
 * 
 *      Additive_identity checks for x + 0 and reduces the term 
 *      accordingly.  It should only be called for operators for 
 *      which the additive identity holds.  It insures that X + 0 
 *      is only reduced for numeric types.
 */ 
 
VOID additive_identity (E_TERM *term)
{ 

    E_TERM  *t;
    E_TERM  *r; 
    E_TERM  *l;

    r = term->right; 
    l = term->left;
 
  /*make sure we only have numeric types*/ 
    if (r->typ.dim || l->typ.dim) 
        return; 
    if (!((r->typ.base_typ & ST_NUMERIC) && (l->typ.base_typ & ST_NUMERIC)))
        return;

    if (const_term(term->left, 0)) 
        { 
        lfree ( (TEXT *)term->left);
        t = term->right; 
        *term = *t; 
        lfree ( (TEXT *)t);                        
        } 
    else if (const_term(term->right, 0)) 
        {
        lfree ( (TEXT *)term->right);
        t = term->left; 
        *term = *t; 
        lfree ( (TEXT *)t);                        
        }
}        

/*-h-   BOOL const_term (term, vval) 
 * 
 *      E_TERM      *term       - term to check for constant value 
 *      LCOUNT      vval         - value to check for 
 * 
 *      Const_term returns YES if the specified value is found, NO 
 *      otherwise.  Val is converted to double before being checked 
 *      if the constant is real. 
 */ 
 
BOOL const_term (E_TERM *term, LCOUNT vval)
{ 
    if (!term) 
        return (NO); 
 
    if ((term->e_type == L_ICON) || (term->e_type == L_BCON)) 
        return (term->value.vals.val == vval); 
    else if (term->e_type == L_FCON) 
        return (term->value.vals.dn == vval); 
    else 
        return (NO);
}


/*-h-   LCOUNT reduce_rel_op (op, l, r)
 *
 *      LEX_VAL     op      - The constant operator
 *      DOUBLE      l       - The left operand (constant)
 *      DOUBLE      r       - The right operand (constant)
 *
 *      Performs a reduction of const op const,  Returns
 *      the new constant value
 */

LCOUNT reduce_rel_op(LEX_VAL op, DOUBLE l, DOUBLE r)
    {

    switch (op)
        {
        case O_AND: return (l && r);
        case O_EQUAL: return (l == r);
        case O_NOTEQ: return (l != r);
        case O_LESS: return (l < r);
        case O_LESSEQ: return (l <= r);
        case O_GREAT: return (l > r);
        case O_GREATEQ: return (l >= r);
        default: panic ("unknown relational operator"); return (0);
        }
    }


/*-h-   DOUBLE reduce_op_float (op, l, r)
 *
 *      LEX_VAL     op      - The constant operator
 *      DOUBLE      l       - The left operand (constant)
 *      DOUBLE      r       - The right operand (constant)
 *
 *      Performs a reduction of const op const,  Returns
 *      the new constant value
 */

DOUBLE reduce_op_float (LEX_VAL op, DOUBLE l, DOUBLE r)
    {

    switch (op)
        {
        case O_PLUS: return (l + r);
        case O_MINUS: return (l - r);
        case O_TIMES: return (l * r);
        case O_SLASH:
                if (r != 0.0) 
                    return (l / r);
                else
                    {
                    p_error(DIV_BY_0);
                    return (0.0);
                    }
        default: p_error_str (BAD_FLOAT_OP, cur_lex_txt(op));  
        }
    return (0.0);
    }

/*-h-   BOOL reduce_func (term, fdescr, args) 
 * 
 *      E_TERM      *term       - function call 
 *      FUNC_DESCR  *fdescr     - description of built-in function 
 *      ARG_LIST    *args       - arguments to the function
 * 
 *      Reduce_func checks the arguments to see if they are all 
 *      constants.  If they are, and there is a procedure to reduce 
 *      them in the function descriptor (fdescr), the function 
 *      is reduced, the actual value is set in term and YES is 
 *      returned.  If the function cannot be reduced, NO is 
 *      returned. 
 */ 
 
BOOL reduce_func (E_TERM *term, FUNC_DESCR *fdescr, ARG_LIST *args)
{ 

    BOOL        c_onst;
    ARG_LIST    *arg;
 
  /*check for a reduce function*/ 
    if (!fdescr->reduce)
        return (NO); 
 
  /*see if all of the arguments are constants*/ 
/* mts */    for (c_onst = YES, arg = args; (c_onst && arg); arg = arg->next) 
        c_onst = const_arg (arg);

  /*if all of the arguments are constant, reduce the function*/ 
    if (c_onst) 
        { 
        (fdescr->reduce) (term, args);
        return (YES);
        } 
    else /* can't reduce */ 
        return (NO); 
 
}

/*-h-   BOOL const_arg (arg) 
 * 
 *      ARG_LIST    *arg        - argument 
 * 
 *      Const_arg returns whether or not the specified argument 
 *      is a constant or not. 
 */ 
 
BOOL const_arg (ARG_LIST *arg)
{ 

    if (arg->is_xpr) 
        return (const_typ (arg->arg.xpr->e_type));
    else 
        return (NO);
}


/*-h-   BOOL const_typ (typ) 
 * 
 *      LEX_VAL     typ     - typ of lexical val to check  
 * 
 *      Const_typ returns YES if the specified typ is a constant 
 */ 
 
BOOL const_typ (LEX_VAL typ)
{ 
    switch (typ) 
        { 
        case L_BCON: 
        case L_FCON: 
        case L_DCON: 
        case L_WCON: 
        case L_ICON: 
        case L_ECON: 
        case L_UCON: 
        case L_SCON: 
        case X_SETCON: 
        case X_LISTCON: 
        case K_VP_ACC:
            return (YES); 
     
        default: 
            return (NO); 
        } 
}

/*-h-   VOID break_optimizer (FLOAT *)
 *
 *      break_optimizer does nothing but inttroduce a function call
 *      that forces the optimizer to not optimize around the argument
 *      passed in.  This is used when we are trying to get FLOAT
 *      precision into a double
 */

PRIVATE VOID break_optimizer (FLOAT *)
{
    return;
}


