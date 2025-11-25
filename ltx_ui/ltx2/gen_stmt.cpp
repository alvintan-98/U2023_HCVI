/*  gen_stmt.c -- CORE language code generation functions.
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1985-1991, LTX Corporation
 *
 *  Revision History:        
 *
 *  02-04-11    phud    Changed alignCopyLword to alignAssignLong
 *  96-09-25    bobg    SPR 9218, 9220: In g_elseif() and g_else(), added call
 *                         to g_add_lab() for L1 jumps of unclosed if-chains.
 *  08-03-94    Ken     Fixed Sun alignment problems
 *  09-14-92    jfs     Added trap_eol for ^Q bugs as needed in  g_elseif, 
 *                          g_else, g_end_if, g_gets, g_for, g_end_for, g_if, 
 *                          g_while, g_end_while, g_break, g_decl, g_next, g_trap     
 *                          Any new routine added should handle trap_eol.
 */
      
#include <stdio.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_debug.h"
#include "include/expr.h"
#include "include/gen_op_types.h"
#include "include/gen_opcodes.h"
#include "include/gen_defines.h"
#include "include/globals.h" 
#include "include/align.hxx"
#include "include/bif.h"
#include "include/intp_sts.h"        
#include "include/status.h"        
#include "include/gen_lib.h"
#include "include/gen_instr.h"
#include "include/gen.h"
#include "include/gen_expr.h"
#include "include/gen_fct.h"
#include "include/gen_stmt.h"
#include "include/panic.h"
#include "include/subs.h"

PRIVATE STMT *g_for_each(STMT *s, LWORD code_size);


/***************************************************************/
                                
/*  Optional compilation switch for checking of unsigned for loop
 *  variables.  Only inserted to preserve the test code in case we
 *  decide to do at some later time, or to allow it as a new option.
 */
EXPORT BOOL chk_unsigned = {NO};

/*-h-   STMT    *g_break (stmt, code_size)
 *      STMT    *s          - points to a BREAK statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_break generates code for a BREAK statement.
 *  Returns pointer to next statement in the statement list.
 *  NOTE:  No trap_eol, since it generates only a branch (eol never executed)
 */ 
EXPORT  STMT    *g_break (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);
                     
    if (gen_debug)
        {
        printf ("BREAK    : %s\n\n", s->txt); 
        g_indent++; 
        }

    code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRA);

    g_make_code_block (s); 

    if (gen_debug) 
        {
        printf ("\n"); 
        g_indent--;
        }

    return (s->next);
    } /* g_break */

/*-h-   STMT    *g_decl (stmt, code_size)
 *      STMT    *s          - points to a declaration statement
 *      LWORD   code_size   - count of code already generated.
 *
 *  G_decl doesn't do a damn thing (right now anyway).
 *  Returns a pointer to next statement in the statement list.
 *  NOTE:  No trap_eol, since it generates no code. If it ever does a
 *      trap_eol should be added as appropriate.
 */ 
EXPORT  STMT    *g_decl (STMT    *s, LWORD   )
    { 
    if (gen_debug)
        printf ("DECL     : %s\n\n", s->txt); 

    return (s->next);
    } /* g_decl */

/*-h-   STMT    *g_if (stmt, code_size)
 *      STMT    *s          - points to an IF statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_if generates code for an IF statement.
 *  Returns pointer to next statement in the statement list.
 *  NOTE: trap_eol stops execution before then clause on ^Q.
 */ 
EXPORT  STMT    *g_if (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);

    if (gen_debug) 
        {
        printf ("IF       : %s\n\n", s->txt);  
        g_indent++;
        }

    code_size += g_tree (s->typ.if_val.if_expr);

    code_size += g_make_branch_in_stmt (s, 0, code_size, T_BRF);

    code_size += g_make_trap(T_TRP_EOL);  /* ^Q stops before then clause */

    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    } /* g_if */

/*-h-   STMT    *g_elseif (stmt, code_size)
 *      STMT    *s          - points to an ELSEIF statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_elsif generates code for an ELSEIF statement.
 *
 *  ELSEIF statements are composed of a first K_ELSEIF stmt
 *  which corresponds to the K_ELSE part; and on the 'cont' pointer,
 *  another K_ELSEIF which corresponds to the IF part.  The
 *  code for the ELSE is generated into the first statement's
 *  code_block and the IF part onto the code_block of the second
 *  statement;  If the cont pointer is NULL, nothing is generated.
 *  
 *  NOTE: trap_eol stops execution before then clause of s->cont on ^Q.
 *    
 *  Returns pointer to next statement in statement list.
 */ 
EXPORT  STMT    *g_elseif (STMT    *s, LWORD   code_size)
    {
    STMT *e;

    if (!s)
        return (s);

    e = s;
    if (gen_debug) 
        {
        printf ("ELSEIF   : %s\n\n", s->txt); 
        g_indent++;
        }

    /* Add L1 jump to handle unclosed if-chains.  Must be done before 
     * g_make_branch_in_stmt() since g_add_lab() sets lbl[1].refs to NULL. */
    g_add_lab (s, 1, 0);   

    code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRA);
/*  No eol needed here */
    g_add_lab (s, 0, (int) code_size); 

    g_make_code_block (s);

/* ELSE is done, now generate the IF on the cont. reset code_block 
 * generating variables tput and tend and code_seg
 */
    if (gen_debug) 
        {
        printf ("\n");
        g_indent--;
        printf ("ELSEIF -- IF:\n\n");
        }
    s           = s->cont;
    cur_stmt    = s;       /* broadcast current statement as IF part of ELSIF */
    code_size   = 0;
    tput = tend = tarr; 

    if (g_alloc_cb (s))
        return (NULL);

    if (e->status)
        code_size += g_make_trap (T_TRP_BAD_STMT);
    else
        {
        if (e->brk_point)
            code_size += g_make_trap (T_TRP_BRKPT);
        
    /* if expr */ 

        if (!e->status)                                    
            code_size += g_tree (s->typ.if_val.if_expr);
    
        code_size += g_make_branch_in_stmt (s, 0, code_size, T_BRF);
        code_size += g_make_trap(T_TRP_EOL);  /* ^Q stops before then clause */
        }

    g_make_code_block (s);

    if (gen_debug) 
        {
        printf ("\n");
        g_indent--;
        }

    return (e->next);
    } /* g_elseif */

/*-h-   STMT    *g_else (stmt, code_size)
 *      STMT    *s          - points to an ELSE statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_else generates code for an ELSE statement.
 *  Returns pointer to next statement in the statement list.
 */ 
EXPORT  STMT    *g_else (STMT    *s, LWORD   code_size)
    {
    STMT    *s1;

    if (!s)
        return (s);
                     
    if (gen_debug)
        {
        printf ("ELSE     : %s\n\n", s->txt); 
        g_indent++; 
        }

    /* Add L1 jump to handle unclosed if-chains.  Must be done before 
     * g_make_branch_in_stmt() since g_add_lab() sets lbl[1].refs to NULL. */
    g_add_lab (s, 1, 0);   

    code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRA);

    g_add_lab (s, 0, (int) code_size);

    g_make_code_block (s); 

/* Generate a continue statement to put a breakpoint on if there is
 * one
 */
    s1          = s;
    s           = s->cont;
    code_size   = 0;
    tput = tend = tarr; 

    if (g_alloc_cb (s))
        return (NULL);

    if (s1->status)
        code_size += g_make_trap (T_TRP_BAD_STMT);
    else if (s1->brk_point)
        code_size += g_make_trap (T_TRP_BRKPT);
        
    g_make_code_block (s);

    if (gen_debug) 
        {
        printf ("\n"); 
        g_indent--;
        }

    return (s->next);
    } /* g_else */

/*-h-   STMT    *g_end_if (stmt, code_size)
 *      STMT    *s          - points to an END_IF statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_end_if generates code for an END_IF statement.
 *  Returns pointer to next statement in the statement list.
 */
EXPORT  STMT    *g_end_if (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);

    if (gen_debug) 
        printf ("END_IF   : %s\n\n", s->txt);
                                  
    g_add_lab (s, 0, (int) code_size);
    g_add_lab (s, 1, (int) code_size);

    if (s->status || (s->flags & STMT_BP))
        code_size += g_make_trap (T_TRP_BAD_STMT);

    g_make_code_block (s);

    if (gen_debug)
        printf ("\n");

    return (s->next);
    } /* g_end_if */


/*-h-   STMT    *g_for (stmt, code_size)
 *      STMT    *s          - points to a K_FOR statement
 *      LWORD   code_size   - count of code already generated.
 *
 *  Generates code for a for statement.
 *  Returns pointer to next statement in statement list.
 */

EXPORT  STMT    *g_for (STMT    *s, LWORD   code_size)
{
    SYMBOL                  *sym;
    SYMBOL                  *term_sym;
    SYMBOL                  *step_sym;
    E_TERM                  *step_expr;
    LWORD                   *bra_adr,  *bra_adr1,   *bra_adr2;
    LWORD                   bra_offset, bra_offset1, bra_offset2;
    BOOL                    const_step;
    BOOL                    unit_step;
    BOOL                    down;         
    BOOL                    is_unsigned;
    LWORD                   t[2];                                    

    if (!s)
        return (s);

    FOR_VAL *for_val = &(s->typ.for_val);

    // If looping thru list or set, generate for-each code
    if (for_val->loop_type == LOOP_THRU_LIST || for_val->loop_type == LOOP_THRU_SET)
        return g_for_each(s, code_size);

    sym         = for_val->for_l_value;
    step_expr   = for_val->step_expr;
    down        = (for_val->loop_type == LOOP_DOWN);
    is_unsigned = (sym->typ.base_typ == ST_WORD) || 
                  (sym->typ.base_typ == ST_LWORD);

    if (gen_debug) 
        {
        printf ("FOR      : %s\n\n", s->txt);
        g_indent++; 
        printf ("%sTerminating expression\n", indent_text (g_indent++));
        }

    /* calculate the terminating value, and leave on stack */
    code_size += g_tree (for_val->term_expr);
    for_val->term_sym = term_sym = g_get_local (s, sym->typ); 
    code_size += g_make_copy (term_sym);

    if (gen_debug)
        {
        g_indent--;
        printf ("\n%sStep expression\n", indent_text (g_indent++));
        }
    
    if (is_const (step_expr->e_type))
        const_step = YES;
    else
        {
    /* if step value is not constant, calculate the step value, and check
     * that it is not negative or zero.  If it is, generate an 
     * INTP_BAD_FOR_STEP fault.
     */
        t[0] = t[1] = 0;
        const_step = NO;
        code_size += g_tree (step_expr); 
        for_val->step_sym = step_sym = g_get_local (s, sym->typ);
        code_size += g_make_copy (step_sym);
        code_size += g_make_psh_imm (g_find_operand_size (step_sym->typ), t, 
                                                          step_sym->typ.base_typ); 

        code_size  += g_make_mathbool_op (T_GEQ, step_expr->typ);
        bra_adr1    = tput + 1;   /* branch address for later patch */
        bra_offset1 = code_size + 4; /* opcode is now lword aligned */
        code_size  += g_make_branch (T_BRF, 0);

/*  Here's the error code sequence
 */                           
        code_size += g_make_psh_imm (2, t, ST_LWORD);    /* make a zero */
        t[0] = INTP_BAD_FOR_STEP;
        code_size += g_make_psh_imm (2, t, ST_LWORD);    /* make a fault code */
        code_size += g_gen_bif (F_GENERATE_FAULT);
        decrement_cur_stk(2 * G_STK_INTG_WSIZE);   /* two integers are removed from the stack */
                                  
/*  Here's where the "OK" branch lands
 */
        bra_offset1 = code_size - bra_offset1;
        *bra_adr1   = bra_offset1; 
        }

    if (gen_debug)
        {
        g_indent--;
        printf ("\n%sInit expression\n", indent_text (g_indent++));
        }
    
    /* leave init expression on stack, but copy value into loop variable */
    code_size += g_tree (for_val->init_expr);
    code_size += g_make_copy (sym);
                                
    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    /* check for immediate termination of the loop */
    code_size += g_make_mathbool_op (down ? T_LSS : T_GTR, sym->typ);

    /* branch over loop variable update for first iteration */
    bra_adr    = tput + 1;   /* branch address for later patch */
    bra_offset = code_size + 4;  /* opcode is now lword aligned */
    code_size += g_make_branch (T_BRA, 0);

    /* This branch jumps to the test branch conditional and as such it makes a mess out of the stack
    calculation, the end result is that the BOOLEAN that is on the stack now must be "removed" for correct stack
    calculations */                                 

    decrement_cur_stk(G_STK_BOOL_WSIZE);


/*** the END_FOR will branch back to here ***/  
    if (gen_debug)
        printf ("\nFOR - L0 :\n\n");

    g_add_lab (s, 0, (int) code_size);
                             
/**** push copy of last loop var for unsigned rollover detection ****/
    if (is_unsigned && chk_unsigned)  
        code_size += g_push_simple (sym, 0, 0, 0);


    /* push the terminating value  on the stack */
    code_size += g_make_psh (term_sym, 0, g_find_operand_size (sym->typ));
                                      
    /* update the loop variable - check for step value of 1 */   
    if (gen_debug)
        {
        g_indent--;
        printf ("\n%sUpdating the loop variable\n", indent_text (g_indent++));
        }

    unit_step  = NO;

    if (const_step)
    	{
    	switch (step_expr->e_type)
    	    {
    	    case (L_WCON):			/* word          */
    	    case (L_ICON):			/* integer       */
    	    case (L_UCON):			/* unsigned long */
    	    	if (step_expr->value.vals.val == 1)
    		    unit_step = YES;
    	    	break;
    	    case (L_FCON):			/* float  */
    	    case (L_DCON):			/* double */
    	    	if (step_expr->value.vals.dn == 1.0)
    	    	    unit_step = YES;
    	    	break;
    	    }
    	}

    if (unit_step)
        {
    	if (gen_debug)
            {
            g_indent--;
            if (const_step)
                printf ("\n%sIncr/decr loop var in place and push it\n", indent_text (g_indent++));
            }
        code_size += g_make_inc_dec (down ? T_DEC : T_INC, sym, sym->typ);
        code_size += g_push_simple (sym, 0, 0, 0);
        }
    else    /* non-unit constant or variable step */
    	{
        if (gen_debug)
            {
            g_indent--;
            if (const_step)
                printf ("\n%sPushing step constant\n", indent_text (g_indent++));
            else
                printf ("\n%sPushing step expression\n", indent_text (g_indent++));
            }

        if (const_step)
            code_size += g_push_constant (step_expr->e_type, step_expr->value,
                                          step_expr->typ);
        else
    	    code_size += g_make_psh (step_sym, 0, g_find_operand_size (sym->typ));

        code_size += g_push_simple (sym, 0, 0, 0);

        code_size += g_make_mathbool_op (down ? T_SUB : T_ADD, sym->typ);

        code_size += g_make_copy (sym);
    	}

    if (gen_debug)
        {
        g_indent--;
        if (const_step)
            printf ("\n%sCompare to term expr...\n", indent_text (g_indent++));
        }

    if (is_unsigned && chk_unsigned)
        {
        code_size  += g_make_mathbool_op (down ? T_GEQ : T_LEQ, sym->typ);
        bra_adr2    = tput + 1;   /* branch address for later patch */
        bra_offset2 = code_size + 4;  /* opcode is now lword aligned */
        code_size  += g_make_branch (T_BRT, 0);
   
        code_size += g_make_clr (g_find_operand_size (sym->typ));
        code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRA);

        bra_offset2 = code_size - bra_offset2;
        *bra_adr2   = bra_offset2;

/*  Now push current loop variable to check for rollover
 */
        code_size += g_push_simple (sym, 0, 0, 0);
        code_size += g_make_mathbool_op (down ? T_GTR : T_LSS, sym->typ);        
        }
    else
        code_size += g_make_mathbool_op (down ? T_LSS : T_GTR, sym->typ);


/* Now backpatch the initial branch past the loop test code to here  "L01:"*/
    bra_offset = code_size - bra_offset;
    *bra_adr = bra_offset;
	
    /* check the termination test result */
    code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRT);

/*  The trap_eol here catches the case where the termination condition
 *  is not yet met (i.e., the then clause is executed).
 */ 
    code_size += g_make_trap (T_TRP_EOL);
    g_make_code_block (s); 

    if (gen_debug) 
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
} /* g_for */


/*-h-   STMT    *g_for_each (stmt, code_size)
 *      STMT    *s          - points to a K_FOR statement
 *      LWORD   code_size   - count of code already generated.
 *
 *  Generates code for a for-each statement.
 *  Returns pointer to next statement in statement list.
 */

PRIVATE STMT *g_for_each(STMT *s, LWORD code_size)
{
    SYMBOL *sym;
    LWORD  proc_no;

    FOR_VAL *for_val = &(s->typ.for_val);

    // Build BIF call to calculate list length
    ARG_LIST *arg = (ARG_LIST *) calloc(1, sizeof(ARG_LIST));
    arg->is_xpr = YES; 
    arg->arg.xpr = for_val->list_set_expr;

    if (for_val->loop_type == LOOP_THRU_LIST)
        {
        sym = lookup("len");
        proc_no = F_LEN_LIST;
        }

/* BOBG: See comment in loops.cxx for difficulties in looping thru sets
    else  // for_val->loop_type == LOOP_THRU_SET
        {
        sym = lookup("maxlen");
        proc_no = F_MAXLEN_SET;
        }
*/

// BOBG: Two possible optimizations:
//  (1) F_LEN_LIST should become a built-in BIF (see "gen_fct.c") for
//      built-in BIFs.
//  (2) The reduce code that's commented out below will probably speed up
//      lists and sets whose lengths we know at compile time.

    E_TERM *term = tree(FUNC_CALL, 0, NULL, NULL);

    //Try to reduce function. If no reduce, fill in func descriptor.
    //BOOL reduce = reduce_func(term, fdescr, args);
    //if (!reduce) 
        //{
        term->typ = integer_typ;
        term->value.vals.func = (PROC *) calloc(1, sizeof(PROC));        
        term->value.vals.func->args = arg;
        term->value.vals.func->proc_no = proc_no;
        term->value.vals.func->proc_def = sym;
        term->value.vals.func->typ = integer_typ;
        //}

/*
printf("g_for_each: term=\n");
d_print_tree(term);
*/

    // Generate loop initialization code:
    //    Check list length or set's max length.
    //       If length is zero, branch.  
    //       Otherwise, initialize counter to 1 and fall into loop.
    code_size += g_tree(term);
    code_size += g_make_branch_in_stmt(s, 1, code_size, T_BRF);
    for_val->step_sym = g_get_local(s, lword_typ);
    code_size += g_put_opcode(OP_PSH2_1);
    code_size += g_pop_simple(for_val->step_sym, NO, 0, g_word_size(ST_LWORD));

// BOBG: More code may be needed here!?

/*** END_FOR will branch back to here ***/  

    if (gen_debug)
        printf("\nFOR-EACH - L0 :\n\n");
    g_add_lab(s, 0, (int) code_size);

    code_size += g_make_trap(T_TRP_EOL);
    g_make_code_block(s); 

    if (gen_debug) 
        {
        printf("\n");
        g_indent--;
        }

    return (s->next);
}


PRIVATE COUNT g_make_loop_branch (STMT *pstmt, ARG lab_num, LWORD addr, LWORD opcode)
{
    LWORD      br_stk;
    COUNT      code_size = 0; 

    if (gen_debug)
        {
        printf ("%sMaking: %s\n", indent_text(g_indent), op_text(opcode));
        g_indent++;
        }

// BOBG: Copied this from g_make_branch_in_stmt() in "gen_instr.c"  -- what parts are needed?
    br_stk = 1;
    decrement_cur_stk(lwalign(br_stk) / sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
    //code_size = g_make_trap (T_TRP_BAD_ADDR); 
    addr     += code_size;

    g_add_lab_ref (pstmt, lab_num, addr, opcode);
    code_size = g_make_nop(1);   /* reserve 4 bytes space for offset */

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (code_size);
}


LWORD sym_class_to_addr_type(SYMCLASS sym_class)
{
    TEXT msg[80];

    switch (sym_class)
        {
        case SC_GLOBAL:
        case SC_STATIC:
            return G_GBL;

        case SC_LOCAL:
        case SC_PARM:
            return G_LCL;

        case SC_CLASS:
        case SC_TMETHOD_PARM:
            return G_TMD;

        case SC_REFPARM:
            return G_LCL_IND;

        case SC_TMETHOD_REFPARM:
            return G_TMD_IND;

        default:
            sprintf(msg, "Bad SYMCLASS '%s' (%d) in sym_class_to_addr_type\n",
                    d_find_sym_class(sym_class), sym_class);
            g_panic(msg);
            return G_LCL;  // Have to return something
        }
}


/*-h-   STMT    *g_end_for (stmt, code_size) 
 *      STMT    *s          - points to an END_FOR statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  Generates code for an END_FOR statement.
 *  Returns pointer to next statement in statement list.
 */   

EXPORT STMT *g_end_for (STMT *s, LWORD code_size)
{
    if (!s)
        return (s);

    if (gen_debug)  
        {
        printf ("END_FOR  : %s\n\n", s->txt);
        g_indent++;
        }

    // Depending on loop_type, generate for-each code or regular for-loop code
//BOBG: As pointed out in loops.cxx, the LOOP_THRU_SET is not generated yet.

    FOR_VAL *for_val = &(s->scope->typ.for_val);
    if (s->closed && s->scope && 
        (for_val->loop_type == LOOP_THRU_LIST || for_val->loop_type == LOOP_THRU_SET))
        {
        LWORD flags, opcode;
        SYMBOL *list_set_sym = NULL;

//BOBG: Currently, only allow lvals for list_set_expr because it's simpler.  To allow
//      exprs, just remove restriction in p_for_each() in loops.cxx, and upgrade the
//      following code by allowing expressions.  This will require getting the stack
//      address of the list and setting the lower part of the flags lword to 
//      sym_class_to_addr_type(SC_LOCAL).  To get the stack address, need to have
//      a g_get_local() -- see "gen_lib.c" -- that works for lists.

        if (lval_expr(for_val->list_set_expr))
            list_set_sym = for_val->list_set_expr->value.vals.lval.sym;
        else
            panic("gen_stmt.c: Need to upgrade code to handle word and pin list expressions in 'for_each' stmts");

        opcode = (for_val->loop_type == LOOP_THRU_LIST ? OP_LIST_LOOP : OP_SET_LOOP);
        
        code_size += g_put_opcode(opcode);
        code_size += g_make_loop_branch(s, 0, code_size, opcode);

        flags = (sym_class_to_addr_type(for_val->for_l_value->sym_class) << 16) |
                sym_class_to_addr_type(list_set_sym->sym_class);

        code_size += g_put_lword (flags);

        code_size += g_put_sym_offset(for_val->step_sym, 0);     // counter (for loop)
        code_size += g_put_sym_offset(for_val->for_l_value, 0);  // For list: list[counter]
                                                                 // For set:  counter (and set[counter] is 1)
                                                                 // BOBG: NOTE: Probably not needed for sets!?

        code_size += g_put_sym_offset(list_set_sym, 0);          // list or set that's looped thru
        }
    else  // Regular for-loop 
        code_size += g_make_branch_in_stmt (s, 0, code_size, T_BRA);


/* the FOR statement branches here for no-iteration loops */
    if (gen_debug)
        printf ("\nFOR - L1 :\n\n");

    g_add_lab (s, 1, (int) code_size);
    code_size += g_make_trap (T_TRP_EOL);
    g_make_code_block (s);

    if (gen_debug) 
        g_indent--;

    return (s->next);
} /* g_end_for */


/*-h-   STMT    *g_gets (stmt, code_size)
 *      STMT    *s          - points to an O_GETS statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_gets generates code for an assignment statement.
 *  Returns pointer to next statement in statement list, and
 *  sets code_block pointer in the statement.
 *  NOTE:  09/11/92 jfs added trap_eol for ^Q.
 */   
EXPORT  STMT    *g_gets (STMT    *s, LWORD   code_size)
    {                                          
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string;
    BOOL    is_struct;
    SYMBOL  *sym;
    LVAL    *lval;
    LCOUNT  wd_size;

    if (!s)
        return (s);     

    if (gen_debug) 
        {
        printf ("GETS     : %s\n\n", s->txt);
        g_indent++;
        }
     
    if (gen_debug)
        {
        printf ("%sEvaluating right side of =\n", indent_text (g_indent)); 
        g_indent++;   
        }

    code_size += g_tree (s->typ.gets_val.gets_expr);   

    if (gen_debug) 
        {
        g_indent--;
        printf ("\n");
        printf ("%sAssignment into l-value\n", indent_text (g_indent));  
        g_indent++;
        }
              
    lval        = &s->typ.gets_val.l_value;
    sym         = lval->sym;
    index_expr  = lval->offset; 
    is_array    = (lval->typ.dim != NULL);
    is_list     = is_list_type(sym->typ.base_typ);
    is_set      = is_set_type(sym->typ.base_typ);
    is_string   = is_string_type(sym->typ.base_typ);
    is_struct   = is_struct_type(sym->typ.base_typ);

    if (is_array)    
        {
        if (s->typ.gets_val.gets_expr->typ.dim)
            code_size += g_pop_array (lval, s->typ.gets_val.gets_expr); 
        else 
            code_size += g_pop_simple_into_array (lval); 
        }          
    else 
        { 
        if (lval->offset)
            {
            if (is_const (lval->offset->e_type)) 
                {
                index_on_stack  = NO; 
                index_val       = lval->offset->value.vals.val;
                }
            }

        code_size += push_array_index (lval, &index_on_stack, &index_val);
        if (is_list)
            code_size += g_pop_list (sym, index_on_stack, index_val);
        else if (is_set)
            code_size += g_pop_set (sym, index_on_stack, index_val);
        else if (is_string)
            code_size += g_pop_string (sym, index_on_stack, index_val);
        else if (is_struct)
            code_size += g_pop_struct (lval, index_on_stack, index_val);
        else  // Simple type
            {
            wd_size = g_word_size(sym->typ.base_typ);
            code_size += g_pop_simple (sym, index_on_stack, index_val, wd_size);
            }
        }

    code_size += g_make_trap (T_TRP_EOL);
    g_make_code_block (s);

    if (gen_debug)  
        {
        printf ("\n"); 
        g_indent -= 2;
        }

    return (s->next);
    } /* g_gets */

/*-h-   STMT    *g_next (stmt, code_size) 
 *      STMT    *s          - points to a NEXT statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_next generates code for an NEXT statement.
 *  Returns pointer to next statement in the statement list.
 */   
EXPORT  STMT    *g_next (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);
                   
    if (gen_debug)  
        {
        printf ("NEXT     : %s\n\n", s->txt);
        g_indent++;
        }
           
    code_size += g_make_branch_in_stmt (s, 0, code_size, T_BRA);

    g_make_code_block (s);

    if (gen_debug) 
        {
        printf ("\n");
        g_indent--; 
        }

    return (s->next);
    } /* g_next */

/*-h-   STMT    *g_trap (stmt, level)
 *      STMT    *s      - points to statement containing error.
 *      LWORD   level   - level of trap to be generated (0-15)
 *
 *  G_trap enerates trap for TRAP statement for passed in trap level.
 *  Returns pointer to next statement in the statement list.
 */     
EXPORT  STMT    *g_trap (STMT    *s, LWORD   level)
    {
    if (!s)
        return (s);
     
    if (gen_debug) 
        {
        printf ("TRAP     : %s\n\n", s->txt);
        g_indent++;
        }
     
    g_make_trap (level);
                       
    if (gen_debug) 
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    } /* g_trap */

/*-h-   STMT    *g_while (stmt, code_size)
 *      STMT    *s          - points to a WHILE statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_while generates code for a WHILE statement.
 *  Returns pointer to next statement in the statement list.
 *  NOTE:  09/11/92 jfs added trap_eol for ^Q.
 */            
EXPORT  STMT    *g_while (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);
                                     
    g_add_lab (s, 0, (int) code_size);

    if (gen_debug)
        {
        printf ("WHILE  L0: %s\n\n", s->txt);
        g_indent++;
        printf ("%s... generation while expression\n", indent_text (g_indent));
        }

    code_size += g_tree (s->typ.while_val.while_expr);
    
    code_size += g_make_branch_in_stmt (s, 1, code_size, T_BRF);

/*  This trap_eol catches case entering body of loop where it is empty.
 */
    code_size += g_make_trap (T_TRP_EOL);

    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n"); 
        g_indent--;
        }

    return (s->next);
    } /* g_while */

/*-h-   STMT    *g_end_while (stmt, code_size)
 *      STMT    *s          - points to an END_WHILE statement struct
 *      LWORD   code_size   - count of code already generated
 *
 *  G_end_while generates code for an END_WHILE statement.
 *  Returns pointer to next statement in the statement list.
 */  
EXPORT  STMT    *g_end_while (STMT    *s, LWORD   code_size)
    {
    if (!s)
        return (s);

    if (gen_debug) 
        {
        printf ("END_WHILE: %s\n\n", s->txt);
        g_indent++;
        }
            
    code_size += g_make_branch_in_stmt (s, 0, code_size, T_BRA);

    g_add_lab (s, 1, (int) code_size); 

    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n"); 
        g_indent--;
        }

    return (s->next);
    } /* g_end_while */
