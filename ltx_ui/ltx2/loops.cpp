/* 
 * loops.c - Loop statements (for and while) and their associated 
 *           statements (break and continue) 
 *
 * Copyright 1988 - 1991, LTX Corporation
 */

#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/loops.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_error.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/ltx2_debug.h"
#include "include/expr.h"
#include "include/gen_lib.h"
#include "include/panic.h"
#include "include/globals.h"
#include "include/cedsubs.h"

PRIVATE VOID p_for_each (SYMBOL *sym, COUNT sym_pos, FOR_VAL *fval);


/*-h-   VOID p_for (s) 
 * 
 *      STMT    *s      - statement to contain for statement 
 * 
 *      Parses for statement and fills up s accordingly.  
 */ 
 
VOID p_for (STMT *s)
{
    TDEF    typ;
    LEX_VAL t;
    FOR_VAL *fval;    
    SYMBOL  *sym;                      
    E_TERM  *step;
    BOOL    neg_step;
    COUNT   sym_pos;

    fval = &(s->typ.for_val);

    // Get loop counter
    need(L_IDENT);
    fval->for_l_value = sym = lookup(curval.vals.id);
    typ = sym->typ;
    sym_pos = curval.pos;

    // Check for errors
    check_symbol_def(sym);             
    if (sym->sym_class == SC_CONST) 
        p_error (NO_CONST_FOR, curval.vals.id);
 
    // Distinguish between a standard for-loop and a for_each loop.  First,
    // initialize loop_type to default LOOP_UP so if there are parsing errors,
    // we'll avoid g_for_each() in "gen_stmt.c".  Without this default, a 
    // crash may occur when a for_each loop has a parsing error.
    fval->loop_type = LOOP_UP;  
    t = get_tok();
    if (t == K_IN)
        {
        p_for_each(sym, sym_pos, fval);
        return;
        }
    else if (t != O_GETS)  // Bad for-loop
        p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), "'=' or 'in'");
    
    // Have standard for-loop.
    if (!(typ.base_typ & ST_NUMERIC) || typ.dim) 
        p_error_pos(BAD_FOR_TYPE, sym_pos, d_find_types (typ));

    // Get initial expression
    fval->init_expr = get_expr(typ, DEFAULT_TC); 

    // Is loop "downto"?
    if (found (K_DOWNTO))
        fval->loop_type = LOOP_DOWN;
    else
        need(K_TO);  // fval->loop_type set to default LOOP_UP above

    // Get terminating expression
    fval->term_expr = get_expr(typ, DEFAULT_TC); 
 
    // Get step expression -- if not specified, create default of 1
    if ((t = get_tok()) == K_BY)
        {
        fval->step_expr = step = get_expr(typ, DEFAULT_TC); 
        // Check for negative or zero constant step expression
        if (is_const (step->e_type))
            {
            neg_step = NO;
            switch (typ.base_typ)
                {
                case ST_SHORT: 
                case ST_INTEGER:
                    if (step->value.vals.val <= 0)
                        neg_step = YES;
                    break;

                case ST_FLOAT:
                case ST_DOUBLE:               
                    if (step->value.vals.dn <= 0.0) 
                        neg_step = YES;       
                    break;                  

                case ST_WORD:
                case ST_LWORD:
                    if (step->value.vals.val == 0)
                        neg_step = YES;
                    break;

                default:  
                    break;
                }
            if (neg_step)
                p_error_pos (NEG_OR_ZERO_STEP, step->ch_pos, NULL);

            }
        }
    else // No step expression specified -- create default of 1
        {
        E_TERM *pt;
        pt = (E_TERM *) calloc(1, sizeof(E_TERM));
        fval->step_expr = pt;
        pt->typ = typ;
        switch(typ.base_typ)
            {
            case ST_SHORT:
            case ST_INTEGER:
            case ST_WORD:
            case ST_LWORD:
                pt->e_type    = L_ICON;
                pt->value.vals.val = 1;
                break;
            case ST_FLOAT:
            case ST_DOUBLE:
                pt->e_type    = L_FCON;
                pt->value.vals.dn  = 1.0;
                break;
            case ST_BOOLEAN:
            case ST_STRING:
            default:
                panic(" illegal expression type in for stmt.");
            }
        back_tok(t);
        }

    need(K_DO);
}
 

/*-h-   VOID p_for_each (SYMBOL *sym, COUNT sym_pos, FOR_VAL *fval)
 * 
 *      FOR_VAL *fval  -  FOR_VAL data structure belonging to stmt
 *      SYMBOL  *sym   -  symbol representing loop variable
 * 
 *      Finishes parsing for-each statement.  Parsing of the stmt 
 *      starts in p_for().
 */ 

PRIVATE VOID p_for_each(SYMBOL *sym, COUNT sym_pos, FOR_VAL *fval)
{
    if (sym->typ.dim)
        p_error_pos(BAD_FOR_TYPE, sym_pos, d_find_types(sym->typ));

    fval->list_set_expr = get_expr(no_typ, NO_CHECK);

//printf("fval->list_set_expr->typ=\n");
//d_print_typ(fval->list_set_expr->typ, 4); 

// BOBG: Temp until p_for_each() and p_end_for() in "gen_stmt.c" are upgraded to
//       handle pin and word list expressions:

    if (!lval_expr(fval->list_set_expr))
        p_error(GENERIC, "Must use variable after 'in' (a temporary restriction) ");

    BASE_TYP list_set_base_typ = fval->list_set_expr->typ.base_typ;
    if (is_list_type(list_set_base_typ))
        {
        if (list_set_base_typ == ST_LIST && sym->typ.base_typ != ST_WORD)
            p_error_pos(GENERIC, sym_pos, "'for_each in word list' requires a word loop variable");
        if (list_set_base_typ == ST_PIN_LIST && sym->typ.base_typ != ST_PIN)
            p_error_pos(GENERIC, sym_pos, "'for_each in pin list' requires a pin loop variable");
        fval->loop_type = LOOP_THRU_LIST;
        }

/* Problem with iterating thru sets: No easy way to bound set.
 * Could use maxlen for sets that are lvals, but how do we handle
 * expressions, such as:  "s1 | [10..20] | s2" where s1 and s2 are 
 * sets?  The F_OR_SET bif computes the length, but then just allocates
 * it on the stack.  This is fine for:  "my_set = s1 | [10..20] | s2",
 * but not for:  "for_each i in s1 | [10..20] | s2 do".  One way to 
 * handle the second case is to have a new type of set bifs that would
 * perform the ands, ors, xors, and also keep track of length.
*/ 
/* Commented out -- see note above.
    else if (is_set_type(list_set_base_typ))
        {
        if (!(sym->typ.base_typ & ST_INT))
            p_error_pos(GENERIC, sym_pos, "'for_each in set' requires an integer, short, lword or word loop variable");
        fval->loop_type = LOOP_THRU_SET;
        }
*/

    else
        {
        p_error(GENERIC, "Can only use 'for_each' to loop thru a pin list or word list");
        //p_error(GENERIC, "Can only use 'for_each' to loop thru a pin list, word list, or set");
        }
/*
printf("fval->loop_type=%d\n",fval->loop_type);
printf("p_for_each: fval->list_set_expr=%x\n",fval->list_set_expr);
printf("p_for_each: fval->list_set_expr=\n");
d_print_tree(fval->list_set_expr);
printf("p_for_each end\n");
*/

    need(K_DO);
}
 
    
/*-h-   VOID p_while (s) 
 * 
 *      STMT        *s          - statement to contain while info 
 * 
 *      Parses while statement and fills up s accordingly.
 */ 
 
VOID p_while (STMT *s)
{
    s->typ.while_val.while_expr = get_expr(bool_typ, DEFAULT_TC); 
    need(K_DO);
} 

 
/*-h-   COUNT use_jmp (s) 
 * 
 *      STMT        *s          - break or continue statement 
 * 
 *      Finds the surrounding loop of s and adds s into the 
 *      list of jmp statements there.  If any errors are encountered
 *      they are returned and error_text and error_pos are set 
 *      accordingly. 
 */ 
 
COUNT use_jmp (STMT *s)
{ 
    BOOL        loop;
    STMT_LIST   **jmp;
 
    // Find surrounding jmp list and add this statement
    if ((jmp = find_jmp_list (s, &loop)))
        *jmp = add_stmt_list (*jmp, s);

    // Make sure statement is enclosed by a loop
    if (!loop) 
        {
        s->flags |= STMT_USERR;
        return (setup_error_info (NO_LOOP, 0, lex_txt (s->s_type))); 
        }
 
    s->flags &= ~STMT_USERR; 
    return (NO_ERROR);
} 
 

/*-h-   COUNT use_jmp_error (s) 
 * 
 *      STMT        *s      - break or continue statement with error
 * 
 *      Recreates the error message produced in use_jmp and
 *      returns the error number. 
 */ 
 
COUNT use_jmp_error (STMT *s)
{ 
    if (s->status == NO_LOOP) 
        return (setup_error_info (NO_LOOP, 0, lex_txt (s->s_type)));
    else
        {
        panic ("unknown error in use_jmp_error");
        return (NO_ERROR); 
        } 
}

 
/*-h-   STMT_LIST **find_jmp_list (s, loop) 
 * 
 *      STMT        *s          - statement whose enclosing jump list
 *                                is desired 
 *      BOOL        *loop       - YES if an enclosing loop was found, 
 *                                NO otherwise
 * 
 *      Returns the jump list of the closest enclosing loop  
 *      (for or while) around s.  If no enclosing loop is found, 
 *      the jump list from pinfo is returned.
 */ 
 
STMT_LIST **find_jmp_list (STMT *s, BOOL *loop)
{ 
    STMT    *lp; 

    *loop = YES;

    for (lp = s->scope; lp; lp = lp->scope) 
        { 
        if (lp->s_type == K_FOR)  
            return (&(lp->typ.for_val.jmp_list)); 
        else if (lp->s_type == K_WHILE) 
            return (&(lp->typ.while_val.jmp_list)); 
        else if (lp->s_type == X_PROC) 
            { 
            *loop = NO;
            return (&(lp->typ.pinfo->proc.jmp_list));
            } 
        }

/*    panic ("No X_PROC scope found in find_jmp_list");     */
    *loop = NO;
    return (NULL);
}
