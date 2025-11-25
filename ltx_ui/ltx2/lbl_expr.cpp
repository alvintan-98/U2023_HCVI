/*  Parse Expressions for Cadence
 *
 *          Copyright 1983 - 1991, LTX Corporation
 *
 *   REVISION HISTORY : most recent first
 *  
 *  02-13-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  06-15-93    alb     added BIT_XOR_OP to mul_set,
 *                      added error check on missing right paren
 *  04-12-93    alb     lbl_ufactor: added support for circular label
 *                      reference
 *  04-01-93    JHP     changed a call to p_error_str() to return a bad 
 *                      status (we don't use p_error in the pattern compiler)
 *  06-30-91    JHP     Changed call to lookup_sym() to pass sts parameter
 *  06-05-91    Ken     Fixed problem with dot operator
 *  06-04-91    Ken     Fixed some warnings
 *  05-23-91    Ken     Added sts to calls & fixed bug in ufactor
 *
 */

/* EYM #module expr*/

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <setjmp.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>   
      
/* 04/07/91  EYM */
#ifndef MAXFLOAT
#define MAXFLOAT HUGE
#endif

#include <string.h>
#include "include/mathfct.h"
#include <ctype.h>
                        
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dp_pattern.h" 
#include "include/dseg.h" 
#include "include/globals.h" 
#include "include/ltx2_error.h"
#include "include/ftab.h"
#include "include/expr.h"
#include "include/bif.h"
#include "include/subs.h" 
#include "include/statement.h"

#include "include/util.h"
#include "include/lbl_term.hxx"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pin_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_expr.hxx"
#include "include/sts.hxx"
#include "include/pat_util.hxx"

IMPORT (main)        PAT_INFO    *pc_info;

LBL_TERM          *lbl_tree( LEX_VAL ty, COUNT pos, LBL_TERM *l, LBL_TERM *r, STS &sts);
LBL_TERM          *lbl_expr(STS &sts);
LBL_TERM          *lbl_simple_expr(STS &sts);
LBL_TERM          *lbl_pterm(STS &sts);
LBL_TERM          *lbl_ufactor(STS &sts);

/*  set of MulOps
 */
PRIVATE LEX_VAL mul_set[] = {MULTIPLY_OP, DIVIDE_OP, MOD_OP, BIT_XOR_OP, 0};

/*  set of AddOps
 */
PRIVATE LEX_VAL add_set[] = {ADD_OP, SUBTRACT_OP, 0};

/*-h-   LBL_TERM *get_lbl_expr (STS &sts) 
 *
 */

LBL_TERM *get_lbl_expr(STS &sts)

    {

    LBL_TERM  *p;
    COUNT   expr_pos; 
    LEX_VAL t;

  /*remember where the expression starts*/
    t = get_tok(); 
    expr_pos = curval.pos;
    back_tok(t); 

//    p = reduce_expr(lbl_simple_expr(sts));
    p = (lbl_simple_expr(sts));

    return (p);
    }   
/*-h-   LBL_TERM *p_factor(STS &sts)
 *
 *      parse a factor,  Returns a pointer to the factor lbl_tree
 *  Revision History:
 *      07-Dec-88   JTM     Changed to parse factors in correct order for 
 *                          operator precedence (power op is higher than unary
 *                          ops)
 */

PRIVATE LBL_TERM *p_factor(STS &sts)
    {
    LBL_TERM *p;
    LEX_VAL t;
    COUNT pos;

    if ((t = get_tok()) == O_PLUS)  /* just eat the plus */
        p = lbl_ufactor(sts);
    else if (t == SUBTRACT_OP)
        {
        pos = curval.pos;
        p = lbl_tree(NEGATE_OP, pos, lbl_ufactor(sts), NULL, sts);
        }
    else
        {
        back_tok(t);
        p = lbl_ufactor(sts);
        }
    return (p);
    }

/*-h-   LBL_TERM *fill_int_lbl_term (INT v, STS &sts)
 *
 *      Creates a LBL_TERM of type L_ICON and fills it with the 
 *       value supplied.
 */

LBL_TERM *fill_int_lbl_term(INT v, STS &/*sts*/)
    {
    LBL_TERM *p;
    PSYM_CONST  *c;
    PSYM        *sym;

    p = new LBL_TERM;
    p->type(L_ICON);
    sym = new PSYM;
    c = new PSYM_CONST( (LCOUNT) v );
    
    p->symbol(sym);
    sym->val = c;
    return (p);
    }
/*-h-   LBL_TERM *lbl_simple_expr (STS &sts)
 *
 *      Parse a simple expression.  Returns a pointer to the
 *      simple expression.
 */

LBL_TERM *lbl_simple_expr(STS &sts)
    {
    FAST LBL_TERM *p;
    FAST LEX_VAL t;
    COUNT pos;

    p = lbl_pterm(sts);
    while (inset(t = get_tok(), add_set)) 
        {
        pos = curval.pos;
        p = lbl_tree(t, pos, p, lbl_pterm(sts), sts);
        }
    back_tok(t);
    return (p);
    }

/*-h-   LBL_TERM *lbl_pterm(STS &sts)
 *
 *      Parse a term.  Returns a pointer to the term lbl_tree
 *
 *  Revision History:
 *      07-Dec-88   JTM     Fixed for correct operator precedence, ^ is higher than
 *                          unary ops
 */

LBL_TERM *lbl_pterm(STS &sts)
    {
    FAST LBL_TERM *p;
    FAST LEX_VAL t;
    COUNT pos;

    p = p_factor(sts);
    while (inset(t = get_tok(), mul_set))
        { 
        pos = curval.pos;
        p = lbl_tree(t, pos, p,  p_factor(sts), sts);
        }
    back_tok(t);
    return (p); 
    }

/*-h-   LBL_TERM *lbl_ufactor (STS &sts)
 *
 *      Parse an unsigned factor.  Returns a pointer to
 *      the unsigned factor lbl_tree
 */

LBL_TERM *lbl_ufactor(STS &sts)
    {
    FAST LEX_VAL    t;
    TEXT            name[MAX_TC_NAME_LEN+1];
    COUNT           pos;
    LBL_TERM          *p;
    PSYM            *sym;
    PSYM_CONST      *c;
    TEXT            *current_label; // label: on current statement

    switch (t = get_tok()) 
        {
        case L_IDENT:          
            strcpy (name, curval.vals.id);
            sym = pc_info->lookup_sym (name, sts);   
            if (!sts.ok()) 
                {
                if ((current_label = get_current_label()) != NULL)
                    { 
                    // "label: op_code label" construct
                    // treat as "label: op_code ."
                    if (strcmp (current_label, name) == 0)
                        {
                        sts.clear ();
                        p = lbl_tree( O_DOT, curval.pos, NULL, NULL, sts);
                        // get the symbol off the use list or else
                        // uncompile and recompile infinitely.
                        // (lookup_sym put it on the list)
                        pc_use_decl.del_elem (sym);
                        break;
                        }
                    }
                return (NULL);
                }
            pos = curval.pos;

            if(!sym)    // This is just a safety precaution.  Lookup ALWAYS returns a sym.
                {
                sts.error (UNDEF_VAR,"%s is not defined", name);            
                return(0);
                }
            if(!(sym->val))
                {
                sts.error (UNDEF_VAR,"%s is not defined", name);            
                return(0);
                }
            else if (sym->val->psym_type() == LABEL_PTYPE)
                {
                p = lbl_tree( L_IDENT, curval.pos, NULL,NULL, sts);
                p->symbol(sym);
                }
#ifdef SPG_IMPLEMENTED
            else if (sym->val->psym_type() == SPG_PTYPE)
                {
                p = lbl_tree( L_IDENT, curval.pos, NULL,NULL, sts);
                p->symbol(sym);
                }
#endif
            else if (sym->val->psym_type() == CONST_PTYPE)
                {
                p = lbl_tree( L_ICON, curval.pos, NULL,NULL, sts);
                p->symbol(sym);
                }
            else 
                { 
                sts.error (UNDEF_VAR,"%s is not a known type", name);            
                return(0);
                }
            break;


        case L_ICON:
            p = lbl_tree(L_ICON, curval.pos, NULL, NULL, sts);

            c = new PSYM_CONST(curval.vals.val);
            sym = new PSYM;
            p->symbol(sym);
            sym->val = c;
            break;

        case O_LPAREN:
            p = lbl_simple_expr(sts);
            if (!sts.ok())
                return NULL;
            if (!pat_need (O_RPAREN, sts))
                return NULL;
            break; 
                                    
        case O_DOT:
            p = lbl_tree( O_DOT, curval.pos, NULL, NULL, sts);
            break;

        default:
            sts.error (BAD_EXPRESSION, "'%s' unexpected in expression",  
                        cur_lex_txt(t));
            break;
        }

    return (p);
    }


/*-h-   LBL_TERM *lbl_tree (ty, pos, l, r, STS &sts)
 *
 *      LEX_VAL     ty      - The lexical item to be the
 *                            new root of the lbl_tree
 *      COUNT       pos     - position of ty in the line
 *      LBL_TERM      l       - pointer to the left node
 *      LBL_TERM      r       - pointer to the right node
 *
 *  build a lbl_tree using args as filler
 */

LBL_TERM *lbl_tree( LEX_VAL ty, COUNT pos, LBL_TERM *l, LBL_TERM *r, STS &/*sts*/)
    {

    LBL_TERM *p;
 
    p = new LBL_TERM;
    p->type(ty);
    p->position (pos);
    p->left(l);
    p->right(r);
    return (p);
    }


