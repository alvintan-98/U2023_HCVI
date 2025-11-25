/*  gen.c -- Code generation functions for LTX2
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1985-1991, LTX Corporation
 *
 *  Revision History:
 *
 *      02-10-03    phu     Alignment proj: change tput, tarr and tend data
 *                          from WORD pointer to LWORD pointer.
 *      02-05-13    ming    ALIGNMENT project: Changed mod_buffs to use LL.
 *      02-04-25    ming    ALIGNMENT project: Removed MODEV related stuff.
 *      97-06-30    alam    Added K_MACRO_BEGIN and K_MACRO_END.
 *      96-09-25    tomb    Resolve compilation messages reported by insight of
 *                          insure++ 3.0 (SPR 9306).
 *      96-09-25    bobg    SPR 9218, 9220: Rewrote if-chain code generation in 
 *                             g_resolve_stmt(); added make_if_chain_terminal_jumps().
 *                             Changes only affect VTI code of unclosed if-chains.
 *      96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *                          from (unsigned short) to (size_t) in gen_make_proc(). The
 *                          bad typecast was truncating the allocation of any block
 *                          whose size was over 32K, causing free-memory writes and
 *                          array bounds write errors and access violations. SPR 6548.
 *      10-19-94    jfs     Added g_stmt_immed to handle the special problems of
 *                             immediate mode statements.
 *      01/15/92    JHP     Changed the call to panic() in gen_make_proc()  when
 *                          the code size of the procedure is inconsistent
 *                          to print out the name of the procedure except when
 *                          there is no procedure declaration.
 *      JTM     17-Oct-88       Added a routine to find the HWM statement between two statements.
 *      NDG     30-SEP-88       changed printf with debug_pf
 *      JTM     16-JUN-88       Changed declaration of sym->name to be array[1] of char
 *                              for the debugger
 *      JTM     07-JUN-88       Added begin and end declaration blocks
 */ 

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/align.hxx"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"   
#include "include/dseg.h"  
#include "include/tp.h"
#include "include/gsym.hxx"                                           
#include "include/heap.h"                                           
#include "include/gen.h"                                           
#include "include/gen_instr.h" 
#include "include/gen_opcodes.h"
#include "include/gen_stmt.h" 
#include "include/gen_lib.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/gen_tstmt.h" 
#include "include/gen_fct.h"
#include "include/ltx2_debug.h"
#include "include/ltx2_error.h"
#include "include/gen_op_types.h"
#include "include/proc.h"
#include "include/tc_tmethod.h"

PRIVATE VOID make_if_chain_terminal_jumps (STMT *s);

/* buffer for generating code for each individual statement */

EXPORT LWORD *tarr = {0};         
EXPORT LWORD *tput = {0};         
EXPORT LWORD *stack_use = {0};
EXPORT LWORD cur_stk = 0;
EXPORT LWORD *tend = {0};

/* pointer to code for procedure being built */

EXPORT LWORD    *proc_code = NULL;     /* pointer to start of procedure code   */
EXPORT LWORD    proc_pc    = 0;        /* pc for current procedure             */
 
/* current statement being compiled */

EXPORT STMT *cur_stmt = NULL;
                          
// Debug variables
EXPORT BOOL  gen_debug = NO;   // Turns debug off/on
EXPORT COUNT g_indent  = 0;    // Indent variable for gen_debug

                                                                                                 
/*-h-   STMT    *g_find_hwm(stmt_begin,stmt_end)
 *
 *  STMT    *stmt_begin;
 *  STMT    *stmt_end;
 *
 *  Finds the statement (including continuation statements) that uses the
 *  most stack and returns it.
 */

STMT    *g_find_hwm (STMT *stmt_begin, STMT    *stmt_end)
    {
    STMT       *s,*cs;
    LWORD      hwm;       
    STMT       *hwm_stmt;
    CODE_BLOCK *cb;             

    hwm = 0;          
    hwm_stmt = NULL;

    for (s = stmt_begin; s != stmt_end; s = s->next)
        for (cs = s; cs; cs = cs->cont)
            if ((cb = cs->code_block) && cb->stack_usage > hwm)
                {
                hwm = cb->stack_usage;
                hwm_stmt = cs;        
                }

    return(hwm_stmt);
    }


/*-h-   VOID    g_add_brkpt (stmt)
 *      STMT    *s      - statement to add breakpoint to
 *
 *  G_add_brkpt adds a breakpoint to stmt, allocating a new code space
 *  and adjusting the offset lists by the breakpoint code amount. 
 *  For else and elseif, the breakpoint is added to stmt->cont.
 */

VOID    g_add_brkpt (STMT    *s)
    {
    WORD    *code;
    WORD    *dst;   
    LWORD   len;  
    WORD    *src;     

    /* if else or elseif, put breakpoint on continue stmt */

    if ((s->s_type == K_ELSE) || (s->s_type == K_ELSEIF))
        s = s->cont;

    /* allocate a new code space (breakpoint instruction is 4 bytes) */
    code = (WORD *) calloc (1, (unsigned short) s->code_block->csize + OPCODE_SIZE);

    /* make code look like the temp array to g_trap () and generate it */

    tput = (LWORD *)code; 
    g_trap (s, T_TRP_BRKPT);

    /* copy the old code after the breakpoint, update code_block */
                                       
    src = s->code_block->code;
    dst = (WORD *) ((LCOUNT) code + OPCODE_SIZE);

    for (len = s->code_block->csize/sizeof(WORD); len; len--)
        *dst++ = *src++;
                    
    lfree ((TEXT *)s->code_block->code); 

    s->code_block->code     = code;
    s->code_block->csize   += OPCODE_SIZE;                         

    /* fix labels and label references */
                                
    g_adjust_labels (s, OPCODE_SIZE);

    /* fix symbol offsets */

    g_adjust_offset_list (s->code_block->data_offsets, OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->lcl_offsets,  OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->parm_offsets, OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->proc_offsets, OPCODE_SIZE);
    } /* g_add_brkpt */

/*-h-   VOID    g_delete_brkpt (stmt)
 *      STMT    *s      - statement to delete breakpoint from
 *
 *  G_delete_bkpt deletes a breakpoint from stmt, copies the code after
 *  the breakpoint back over it, adjusting the offset lists, labels,
 *  and label references by the breakpoint code amount. 
 *  For else and elseif, the breakpoint is deleted from stmt->cont.
 */

VOID    g_delete_brkpt (STMT    *s)

    {
     
    WORD    *dst;   
    LWORD   len;  
    WORD    *src;     

    /* if else or elseif, put breakpoint on continue stmt */

    if ((s->s_type == K_ELSE) || (s->s_type == K_ELSEIF))
        s = s->cont;

    /* copy the old code over the breakpoint, update code_block */
                                       
    s->code_block->csize -= OPCODE_SIZE;                         

    src = (WORD *) ((LCOUNT) s->code_block->code + OPCODE_SIZE);
    dst = s->code_block->code;

    for (len = s->code_block->csize/sizeof(WORD); len; len--)
        *dst++ = *src++;
                    
    /* fix labels and label references */
                                
    g_adjust_labels (s, -OPCODE_SIZE);

    /* fix symbol offsets */

    g_adjust_offset_list (s->code_block->data_offsets, -OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->lcl_offsets,  -OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->parm_offsets, -OPCODE_SIZE);
    g_adjust_offset_list (s->code_block->proc_offsets, -OPCODE_SIZE);
    } /* g_delete_brkpt */

/*-h-   VOID    g_resolve_jump (s_label, label, s_ref)
 *      STMT    *s_label    - points to statement with label
 *      COUNT   label       - which label (0 or 1)
 *      STMT    *s_ref      - points to statement with label ref (where
 *                            the jump statement is)
 *
 *  G_resolve_jump produces the code which will jump from s->ref to
 *  the label in s_label.  The jump distance is calculated and patched
 *  into out_file.   All references within the statement s_ref are
 *  resolved.
 */                

VOID    g_resolve_jump (STMT *s_label, COUNT label, STMT *s_ref)
    {
    CODE_BLOCK  *cb, *cbk;                    
    LCOUNT      jump_len;
    LWORD        *jump_op;   
    LCOUNT      offset_loc;     /* location in code block of the jmp offset */ 
    WORD        opcode;         /* opcode of jump instruction               */
    LCOUNT      opcode_loc;     /* location in the code block of the opcode */
    LCOUNT      *offset;
    LABEL_REF   *refp;

    /* get the info needed to produce the jump from s_ref */

    cb          = s_ref->code_block;

    for (refp = cb->lbl[label].refs; refp; refp = refp->next)
        {
        opcode      = refp->opcode;
        offset_loc  = cb->addr + refp->reference;
        opcode_loc  = offset_loc - OPCODE_SIZE;

        /* Calculate jump length.  Length is the distance from the beginning 
         * of the jump instruction to the label in s_label.  */

        cbk         = s_label->code_block;
        jump_len    = cbk->addr + cbk->lbl[label].value - offset_loc;
                                                                 
        /* Install opcode in program block and stmt code block.  
         * Needed in stmt code block to support "-dmp" option. */

        jump_op     = (LWORD *) ((LCOUNT) proc_code + opcode_loc);
        *jump_op    = opcode;
        jump_op     = (LWORD *) ((LCOUNT) cb->code - cb->addr +  opcode_loc);
        *jump_op    = opcode;

        /* Install offset in program block and stmt code block */

        offset      = (CAST_OK LCOUNT *) ((LCOUNT) proc_code + offset_loc);
        alignAssignLong ((VOID *)offset, (LWORD)jump_len);
        offset      = (LCOUNT *) ((LCOUNT) cb->code - cb->addr +  offset_loc);
        alignAssignLong ((VOID *)offset, (LWORD)jump_len);
        }

    } /* g_resolve_jump */


/*-h-   VOID    g_resolve_stmt (stmt, l_pinfo, fix_statics)
 *      STMT        *s          - points to the statement to be resolved
 *      PROC_INFO   *l_pinfo      - procedure information
 *      BOOL        fix_statics - whether to adjust static offsets
 *
 *  G_resolve_stmt resolves label references for a statement into 
 *  PC-relative offsets in the code image, adjusts symbol offsets if
 *  needed, adds the code block onto the temp array and returns the 
 *  size of the code written.  If the statement (or its enclosing scope 
 *  if it is a compound statement) contains an error, no resolution is 
 *  required, only to add the code block for the current statement.    
 */  

VOID g_resolve_stmt (STMT  *s, PROC_INFO   *l_pinfo, BOOL  fix_statics)

    {

    CODE_BLOCK  *cb;   
    STMT_LIST   *l;             
    STMT        *s1;
    STMT        *scope; 

    /* set pc value for this block of code */
    cb          = s->code_block; 
    cb->addr    = proc_pc; 
 
    /*  NOTA BENE:  For K_ELSE and K_ELSEIF ONLY, the scope pointer does
     *              NOT point to the K_IF or K_ELSEIF which preceded it.
     *              The "cont" pointer points to a synthesized K_ELSE(IF)
     *              statement which does.
     */                                       
    if (s->s_type == K_ELSE || s->s_type == K_ELSEIF)
        scope = s->cont->scope;
    else
        scope = s->scope; 

    switch (s->s_type)    
        {     
        case K_ELSEIF:
        case K_ELSE:
            /* Put out code for s; then update cb so that below 
             * (after this switch) code will be put out for s->cont */
            g_put_code (cb);
            cb          = s->cont->code_block;
            cb->addr    = proc_pc; 

            /* Resolve jump from previous member of if-chain */
            if (s->cont->closed && !scope->status)
                {
                if (scope->s_type == K_IF)
                    g_resolve_jump (s, 0, scope); 
                else if (scope->s_type == K_ELSEIF)
                    g_resolve_jump (s, 0, scope->cont);  
                }

            /* If s is not closed, it's last in if-chain, so make jumps to it */
            if (!s->closed)
                make_if_chain_terminal_jumps(s);
            break; 

        case K_END_IF:    
            if (!s->closed)    /* no code to put out for unclosed end_if */
                return; 

            /* Resolve jump from previous member of if-chain */
            if (!scope->status)
                {
                if (scope->s_type == K_IF)
                    g_resolve_jump (s, 0, scope); 
                else if (scope->s_type == K_ELSEIF)
                    g_resolve_jump (s, 0, scope->cont);  
                }

            /* Make jumps from members of if-chain to s */
            make_if_chain_terminal_jumps(s);
            break;

        case K_END_FOR:
        case K_END_WHILE:
            if (!(s->status || scope->status))
                {
                g_put_code (cb);
    
                if (!s->closed)
                    break;
    
                /* Resolve the jump past the END_{FOR/WHILE} to L1. */
                                                                     
                g_resolve_jump (s, 1, scope); 
                }

            break;
                
        default:
            break;
        }

    /* adjust the symbol offsets in the code block if necessary */  

    if (fix_statics && cb->data_offsets)
        g_adjust_offsets (cb->data_offsets, cb->code);

    if (l_pinfo->proc.lcl_change && cb->lcl_offsets)
        g_adjust_offsets (cb->lcl_offsets, cb->code);   

    if (l_pinfo->proc.parm_change && cb->parm_offsets) 
        g_adjust_offsets (cb->parm_offsets, cb->code);
          
    /* put out the code */

    g_put_code (cb);

    /* resolve all remaining unresolved jumps */
    
    if (!(s->status || (scope && scope->status))) 
        {
        switch (s->s_type)  
            {
            case K_END_FOR:
                if (!s->closed)
                    break;

                /* Resolve the branch back to the FOR loop */
                             
                g_resolve_jump (scope, 0, s); 

                /* resolve all of the breaks and continue jumps */

                for (l = s->scope->typ.for_val.jmp_list; l; l = l->next)
                    {   
                    s1 = l->s;
                    if (!s1->status && s1->closed)
                        {
                        if (s1->s_type == K_BREAK)  
                            g_resolve_jump (s, 1, s1);      /* past end_for */

                        else /* K_NEXT */           
                            g_resolve_jump (scope, 0, s1);  /* back to for */
                        }
                    }
                break;
                    
            case K_END_WHILE:  
                if (!s->closed)
                    break;

                /* Resolve the branch back to the WHILE loop */
                             
                g_resolve_jump (scope, 0, s); 

                /* resolve all of the breaks and continue jumps */

                for (l = s->scope->typ.while_val.jmp_list; l; l = l->next)
                    {   
                    s1 = l->s;
                    if (!s1->status && s1->closed)
                        {
                        if (s1->s_type == K_BREAK)  /* past end_{FOR/WHILE} */
                            g_resolve_jump (s, 1, s1);  

                        else /* K_NEXT */           /* back to {FOR/WHILE} */
                            g_resolve_jump (scope, 0, s1);
                        }
                    }
                break;
                    
            default:
                break;
            }
        }
   
  /* produce code for any continues */

    if ((s->s_type != K_ELSE) && (s->s_type != K_ELSEIF))
        if (s->cont)
            g_resolve_stmt (s->cont, l_pinfo, fix_statics);
    } /* g_resolve_stmt */


/*-h-   VOID make_if_chain_terminal_jumps(STMT *s_target)
 *      STMT *s_target    - last statement in if-chain (the jump target)
 *
 *  Create jumps from the members of the if-chain to the terminal stmt in the 
 *  if-chain.  In a closed if-chain, the terminal stmt is the endif stmt.
 *  In an unclosed if-chain, the terminal stmt is the last elseif or else stmt.
 */  

PRIVATE VOID make_if_chain_terminal_jumps (STMT *s_target)
    {
    STMT   *s;
    LEX_VAL type = s_target->s_type;

    /* Find preceding member of if-chain */
    if (type == K_END_IF && s_target->closed)
        s = s_target->scope;
    else if ((type == K_ELSEIF || type == K_ELSE) && s_target->cont->closed)
        s = s_target->cont->scope;
    else
        return;

    /* Follow the if-chain back, resolving the terminal jumps */
    while (s && (s->s_type == K_ELSEIF || s->s_type == K_ELSE))
        {
        if (s->cont->closed)      /* Is there a previous chain member? */
            {
            g_resolve_jump (s_target, 1, s);
            s = s->cont->scope;
            }
        else
            break;
        }
     } 
                

/*-h-   VOID        g_resolve_stmt_q (stmt_queue, l_pinfo, fix_statics) 
 *      STMT        *stmt_queue        - points to statement queue to be resolved
 *      PROC_INFO   *l_pinfo      - procedure information
 *      BOOL        fix_statics - whether to adjust static offsets
 *
 *  G_resolve_stmt_q resolves address references within the statement 
 *  queue and leaves the resolved code in the memory array.
 *
 *  Revision History:
 *      07-Dec-88   JTM     If a statement has no code, do not call g_resolve_stmt for it
 */   

VOID  g_resolve_stmt_q (STMT  *stmt_queue, PROC_INFO *l_pinfo, BOOL  fix_statics)

    {                     

    STMT *s;
             
    proc_pc = 0;

    for (s = stmt_queue; s; s = s->next)                
        if (s->code_block)
            g_resolve_stmt (s, l_pinfo, fix_statics);
    } /* g_resolve_stmt_q */

#ifdef UNUSED_CADENCE
/*-h-   STMT    *g_stmt_immed (STMT *s, BOOL imm)
 *
 *  G_stmt generates code for a statement.  If the statement contains 
 *  any error, generate only a TRAP 0 instruction.  Returns a pointer to
 *  the next statement in the sequence.
 *  NOTE: This routine was formerly g_stmt. That routine now calls this one
 *        with imm = NO;
 */ 

STMT    *g_stmt_immed (STMT *s, BOOL imm)
    {              
    LWORD   code_size;
    TEXT    msg[80];                   
    STMT    *next_s; 
    LWORD   loffset;
                  
    if (!s)
        return (s);
                                            
    if (g_alloc_cb (s))
        return (NULL);

    if (debug_stmt || gen_debug)
        debug_pf ("... Compiling: %s\n", s->txt);

    code_size   = 0;                
    g_indent    = 0;

    tend = tput = tarr;
                     
    /* broadcast the current statement */

    cur_stmt = s;              
                         
    /* free and initialize offset lists */

    free_off_list (s->code_block->data_offsets);
    free_off_list (s->code_block->lcl_offsets);
    free_off_list (s->code_block->parm_offsets);
    free_off_list (s->code_block->proc_offsets);

    s->code_block->data_offsets    = (OFF_LIST *)NULL;
    s->code_block->lcl_offsets     = (OFF_LIST *)NULL;
    s->code_block->parm_offsets    = (OFF_LIST *)NULL;
    s->code_block->proc_offsets    = (OFF_LIST *)NULL;

/* Initial stack usage is 0 */

    s->code_block->stack_usage     = 0;
    stack_use = &(s->code_block->stack_usage);
    cur_stk = 0;

    if (imm) /* save loffset to find out how to patch the code later */
      {
        if (pinfo)
          loffset = pinfo->proc.loffset;
        else
          loffset = 0;
      }

    if (s->s_type == K_ELSEIF)
        next_s = g_elseif (s, code_size);

    else if (s->s_type == K_ELSE)                                 
        next_s = g_else (s, code_size);

    else if (s->s_type == K_END_IF)
        next_s = g_end_if (s, code_size);

    else
        {
        if ((s->status && s->status != BLTIN_CONFLICT) || (s->flags & STMT_BP))
            {
            next_s = g_trap (s, T_TRP_BAD_STMT);
            g_make_code_block (s);
            }
         else 
            {
            if (s->brk_point)
                {
                next_s = g_trap (s, T_TRP_BRKPT);
                code_size += OPCODE_SIZE;
                }

            switch (s->s_type)
                {
                case AP_READ:
                    next_s = g_ap_read (s, code_size);
                    break;
                case AP_WRITE:
                    next_s = g_ap_write (s, code_size);
                    break;
                case O_GETS:
                    next_s = g_gets (s, code_size);
                    break;
                case K_FOR:               
                    next_s = g_for (s, code_size);
                    break;
                case K_END_FOR:
                    next_s = g_end_for (s, code_size);
                    break;
                case K_IF:                                 
                    next_s = g_if (s, code_size);
                    break;
                case K_WHILE:
                    next_s = g_while (s, code_size);
                    break;
                case K_END_WHILE:
                    next_s = g_end_while (s, code_size);
                    break; 
                case K_BREAK:
                    next_s = g_break (s, code_size);
                    break;
                case K_NEXT:
                    next_s = g_next (s, code_size);
                    break;
                case K_FUNCTION:
                case K_PROCEDURE:
                    next_s = g_user_proc_def (s, code_size);
                    break; 
                case K_BODY:
                    next_s = g_user_proc_body (s, code_size);
                    break;
                case K_TEST: 
                case K_END_TEST:
                case PROC_CALL:
                    next_s = g_bif_proc (s, code_size);
                    break;   
                case USER_QUEUE_CALL:
                    next_s = g_user_queue_proc_call (s, code_size);
                    break;  
                case USER_PROC_CALL:
                case SERVICE_PROC_CALL:
                    next_s = g_user_or_service_proc_call (s, code_size);
                    break;  
                case K_END_BODY:
                    next_s = g_user_proc_end (s, code_size);
                    break;  
                case K_RETURN:
                    next_s = g_user_return (s, code_size);
                    break; 
                case K_CONST:
                case K_IN:
                case K_IN_OUT:
                case K_OUT:
                case K_GLOBAL:
                case K_LOCAL:
                case K_STATIC:
                case K_MODE:

/* Declarations within storage class blocks */

                case VARIABLE_DECLARATION:
                    next_s = g_decl (s, code_size);
                    break;
                case L_EOF:   /* end of a main program sequence */
                    next_s = g_trap (s, T_TRP_EOP); 
                    g_make_code_block (s);
                    return (NULL);

/* Statements that generate no code */

                case TMETHOD_PHASE_DEF:
                case BEGIN_PRIVATE:
                case K_END_PRIVATE:
                case BEGIN_LOCAL:
                case K_END_LOCAL:
                case BEGIN_STATIC:
                case K_END_STATIC:
                case BEGIN_GLOBAL:
                case K_END_GLOBAL:
                case BEGIN_CONST:
                case K_END_CONST:
                case BEGIN_MODE:
                case K_END_MODE:
                case X_PROC:
                case X_END_PROC:
                case K_MACRO_BEGIN:
                case K_MACRO_END:
                case K_MAIN:
                case CAD_MOD_DECL:
                case TMETHOD_MOD_DECL:
                case DISPLAY_DIRECTIVE:
                case BEGIN_TMETHOD_ARGS:
                case END_ARGS:
                case BEGIN_CLASS:
                case END_CLASS:
                case BEGIN_ENUM:
                case ENUM_ENTRY:
                case K_END_ENUM:
                case BEGIN_STRUCT:
                case END_STRUCT:
                case CONST_STRUCT_FIELD:
                    next_s = s->next;
                    break; 

                case L_EOL:                 /* in case there is a bkpt */
                    g_make_code_block (s);
                    next_s = s->next;
                    break;
                case GENERATE_TRAP:
                    next_s = g_trap (s, s->typ.trap_val.trap_level);
                    g_make_code_block (s);
                    break;
                case USE_HDWR:
                case USE_MODULE:
                    next_s = s->next;
                    break;
                case MTP_CALL:
                    g_put_opcode(OP_MTP_CLL);
                    g_make_code_block (s);
                    next_s = s->next;
                    break;

                default:
                    sprintf (msg, "unknown stmt type: %d (g_stmt)\n", 
                             s->s_type);  
                    g_panic (msg);
                    next_s = s->next;
                    break;
                }    
            }

        if (s->cont) 
            g_stmt (s->cont); /* NOTE: don't call g_stmt_immed... */
        }

    if (imm)
      {
/* code is now generated. We can find out how many hidden local vars
 * were needed and patch the correct number of words into the code. 
 * The code is already stored in s->code_block->code.
 */
        if (pinfo)
          {
            loffset -= pinfo->proc.loffset;
            if (loffset)
              {
                BYTE *cb, *bp;
                COUNT l1, l2;
                /* we need to prepend the code block with an instruction
                 * to allocate stack space for the hidden variables
                 */
                tput = tend = tarr;  /* reset code gen area */
                bp = (BYTE *)tarr;
                l1 = g_make_psh_imm_zeroes (loffset/2);
	        l2 = g_make_clr (loffset/2);
                cb  = (BYTE *) malloc ((size_t)(s->code_block->csize + l1 + l2));
                /* copy PSHn_0 , then code, then CLR */
                memcpy (cb, bp, l1);
                memcpy (cb + l1, s->code_block->code, s->code_block->csize);
                memcpy (cb + l1 + s->code_block->csize, bp + l1, l2);
                free (s->code_block->code);
                s->code_block->code   = (WORD *)cb;
                s->code_block->csize += (l1 + l2);
              }
          }
      }
         
    if (debug_stack && cur_stk != 0)
        g_panic("Incorrect stack usage calculation");
                                                   
    if (pinfo)   
        {
        if (!pinfo->proc.stack_hwm || !pinfo->proc.stack_hwm->code_block)
            {
            if (*stack_use > 0)
                pinfo->proc.stack_hwm = s;               
            }
        else if (*stack_use > pinfo->proc.stack_hwm->code_block->stack_usage)
            pinfo->proc.stack_hwm = s;  
        }

    return (next_s);    
    }


/*-h-   STMT    *g_stmt (STMT *s)
 *
 */
STMT *g_stmt (STMT *s)
{
    return (g_stmt_immed (s, NO));
}
#endif // UNUSED_CADENCE


/*-h-   PROC_BLOCK  *gen_make_proc (proc_no, stmt_queue, csize, l_pinfo, fix_statics)
 *      COUNT       proc_no     - number of this procedure
 *      STMT        *stmt_queue        - pointer to statement queue for procedure  
 *      LCOUNT      csize       - size of code contained in STMT queue   
 *      PROC_INFO   *l_pinfo      - procedure information
 *      BOOL        fix_statics - whether to adjust static offsets
 *
 *  Gen_make_proc allocates a space for the proc_block header, proc
 *  code and local di recs, fills in the proc_block, resolves the
 *  code-generated statement queue stmt_queue, and copies its di records.
 *  Returns a pointer to the PROC_BLOCK.
 *
 *  Revsision History:
 *      95-12-12    jfs     Changed typecast on calloc call from (unsigned short) to
 *                          (size_t) to prevent allocation of truncated size blocks 
 *                          whose size exceeded 16 bits. There is still a potential 
 *                          mismatch between LCOUNT (signed long) and size_t (unsigned int).
 *      17-Oct-88   JTM     Added code to pass the stack usage information along to the
 *                          TC, so that the ball is in their court regarding using and
 *                          checking it.  It should be compatible with the current TC
 *                          because this LWORD was inserted after the rest and the
 *                          code offset is used to tell the TC where to start reading the 
 *                          the code
 */ 

PROC_BLOCK  *gen_make_proc (COUNT proc_no, STMT *stmt_queue, LCOUNT csize, PROC_INFO *l_pinfo, BOOL  fix_statics)
    {                     
    WORD        *di_dst; 
    DI_LIST     *di;
    COUNT       di_size;
    TEXT        msg[80];
    PROC_BLOCK  *pb;  
    LCOUNT      total_size;
       
    /* allocate space and fill in proc_block */

    /* To make the location for di at LWORD boundary, need to calculate
       actual size
    */
    LCOUNT  di_start = sizeof (PROC_BLOCK) + csize;
    if (di_start & (sizeof(LWORD) - 1))
        di_start += (sizeof(LWORD) - di_start & (sizeof(LWORD) - 1));
    
    total_size  = di_start + l_pinfo->proc.di_size;

    pb = (PROC_BLOCK *) calloc (1, (size_t) total_size);
                           
    pb->proc_num    = proc_no;
    pb->code_start  = sizeof (PROC_BLOCK);
    //after we make all code segment LWORD aligned, this will not be a problem
    pb->code_size   = csize;
    pb->local_size  = -l_pinfo->proc.loffset; 
    pb->di_size     = l_pinfo->proc.di_size;  
    pb->di_start    = di_start; //sizeof (PROC_BLOCK) + csize;
    pb->total_size  = total_size;

    if (l_pinfo->proc.stack_hwm)
        pb->stack_growth = l_pinfo->proc.stack_hwm->code_block->stack_usage * 2;
    else
        pb->stack_growth = 0;
             
    /* export the start of the actual code, then resolve it */

    proc_code = (LWORD *) ((LWORD) pb + sizeof (PROC_BLOCK));
    g_resolve_stmt_q (stmt_queue, l_pinfo, fix_statics); 

    /* check and make sure that the passed in code size is what was really
     * generated
     */

    if (csize != (LCOUNT)proc_pc) 
        {
        sprintf (msg, "in %s: csize = %d, proc_pc = %d (gen_make_proc)",  
                 (l_pinfo->decl ? l_pinfo->decl->typ.subr.name : "no decl"),
                  (int)csize, (int)proc_pc);
        g_panic (msg);
        }

    /* copy di records */
                       
    di_dst = (WORD *) ((LWORD) pb + di_start);

    di = l_pinfo->proc.dil;
    if (di) 
        { 
        for (; di->next; di = di->next) 
            {      
            di_size = dinit_size (di->dinit);
            memcpy ((BYTE *)di_dst, (BYTE *)di->dinit, di_size); 
            di_dst = (WORD *)((BYTE *) di_dst + di_size);
            }

        di->dinit->typ |= DI_LAST; 
        di_size = dinit_size (di->dinit);
        memcpy ((BYTE *)di_dst, (BYTE *)di->dinit, di_size); 
        di_dst = (WORD *)((BYTE *) di_dst + di_size);
        di->dinit->typ  &= ~DI_LAST; 
        } 
            
    /* set l_pinfo->lcl_change, l_pinfo->parm_change back to no */

    l_pinfo->proc.lcl_change   = NO;
    l_pinfo->proc.parm_change  = NO;

    return (pb);
    } /* gen_make_proc */


/*-h-   PROC_LIST   *gen_proc_list (stmt_queue, proc_cnt, max_proc) 
 *      STMT        *stmt_queue        - points to statement queue for entire code
 *      COUNT       *proc_cnt   - total number of procedures
 *      COUNT       *max_proc   - largest procedure number
 *
 *  Gen_proc_list generates list of procedure statement queues
 *  and returns a pointer to it.
 */ 

PROC_LIST   *gen_proc_list (STMT *stmt_queue, COUNT *proc_cnt, COUNT  *max_proc)
    {
    STMT        *s;
    STMT        *last_s = NULL;
    PROC_LIST   *new_pl;  
    PROC_INFO   *l_pinfo;
    PROC_LIST   *pl; 
    BOOL        procs_present;
    PROC_LIST   *tail; 
                      
    procs_present   = NO;
  
    pl = tail   = (PROC_LIST *) calloc (1, sizeof (PROC_LIST));    
    l_pinfo     = (PROC_INFO *) calloc (1, sizeof (PROC_INFO));
    memset(l_pinfo, 0, sizeof(PROC_INFO));
                           
    pinfo->mbuff = cur_mod;

    l_pinfo->proc.di_size  = 0;
    l_pinfo->proc.dil      = (DI_LIST *)NULL;
    l_pinfo->proc.loffset  = 0;

    pl->proc_num    = 1;  
    pl->s_q         = stmt_queue; 
    pl->pinfo       = l_pinfo;

    *proc_cnt   = 1; 
    *max_proc   = 1; 

    for (s = stmt_queue; s; last_s = s, s = s->next)  
        {
        if ((s->s_type == X_PROC) && !s->status)    /* ignore if errors */
            {
            procs_present   = YES;

            new_pl = (PROC_LIST *) calloc (1, sizeof (PROC_LIST));  
                
            new_pl->proc_num    = (COUNT) s->typ.pinfo->proc_num;
            new_pl->s_q         = s;     
            new_pl->pinfo       = s->typ.pinfo;
                                                                  
            add_list (pl, tail, new_pl);
                                              
            if (new_pl->proc_num > *max_proc)
                *max_proc = new_pl->proc_num;

            *proc_cnt  += 1;
                 
            if (pl->s_q != s)    /* in case 1st stmt in s_q is X_PROC */
                last_s->next = (STMT *)NULL;
            }
        }  

    /* if procedures are present, throw away the first one */

    if (procs_present)
        {
        *proc_cnt      -= 1;
        pl->proc_num    = 0;
        }        
  
    return (pl);
    } /* gen_proc_list */

     

/*-h-   CLSTAB_ENTRY *make_clstab(LWORD& max_mod_id, LWORD& clstab_size) 
 *      LWORD&    max_mod_id  - maximum module id in table
 *      LWORD&    clstab_size - size of table in bytes
 * 
 *  Allocates space and creates a class table.  Calculates values of reference
 *  arguments max_mod_id and clstab_size, and returns pointer to class table.
 *  NOTE: After the caller of this function is done with the class table, they 
 *        should do a free on the returned pointer (which is never NULL).
 *
 *  The layout consists of two parts, the table header and the class master
 *  instances.  These are sent together to the TC, which splits them into parts
 *  so incremental adding and deleting of classes is easier.
 *
 *  Layout of table header:
 *       
 *              --------------------------------------
 *             |      CLASS TABLE HEADER              |
 *             | Same size as headers below.          |
 *             | Referenced as class 0 header.        |
 *             | Contains:                            |
 *             |    In TC: Ptr to original_masters    |
 *             |    Size of original_masters block    |
 *              --------------------------------------
 *             |      CLASS TABLE ENTRY #1            |
 *             | Offset of class #1 master instance   |
 *             | Master's size                        |
 *             | Class flags                          |
 *             |                                      |
 *              --------------------------------------
 *                               .
 *                               .
 *                               .
 *              --------------------------------------
 *             |      CLASS TABLE ENTRY #n            |
 *             | Offset of class #n master instance   |
 *             | Master's size                        |
 *             | Class flags                          |
 *             |                                      |
 *              --------------------------------------
 *
 *
 *  Class master instances:
 *
 *              --------------------------------------
 *             |                                      |
 *             | Class #1 master instance (offset 0)  |
 *             |                                      |
 *             |                                      |
 *             |                                      |
 *              --------------------------------------
 *                               .
 *                               .
 *                               .
 *              --------------------------------------
 *             |                                      |
 *             | Class #n master instance             |
 *             |                                      |
 *             |                                      |
 *             |                                      |
 *              --------------------------------------
 */
 
CLSTAB_ENTRY *make_clstab(LWORD& max_mod_id, LWORD& clstab_size)
    { 
    CLSTAB_ENTRY  *clstab;
    BOOL          has_dinit;

    max_mod_id = 0;
    for (MOD_BUFF *mbuff = mod_buffs.iterate(); mbuff; mbuff = mod_buffs.next()) 
        {
        if (mbuff->type == MT_TMETHOD && mbuff->tmethod_mod_id > 0)
            max_mod_id = LTX_MAX(max_mod_id, mbuff->tmethod_mod_id);
        }

    // To avoid a TC hang: If no classes, then create an LWORD entry, which is
    // what the old code did.  (See "IMPORTANT NOTE" in include/tp.h that tells
    // which obsolete old fields were grabbed by the class table.)
    if (max_mod_id == 0)
        {
        clstab_size = sizeof(LWORD);
        clstab = (CLSTAB_ENTRY *) calloc(1, clstab_size);
        return clstab;
        }

    // clstab size = size of CLSTAB_ENTRYs (including entry 0)
    //               + size of master class entries

    LWORD clstab_entries_size = (max_mod_id + 1) * sizeof(CLSTAB_ENTRY);
    clstab_size = clstab_entries_size;
    for (MOD_BUFF *mbuff = mod_buffs.iterate(); mbuff; mbuff = mod_buffs.next()) 
        {
        if (mbuff->type == MT_TMETHOD && mbuff->tmethod_mod_id > 0)
            clstab_size += mbuff->tmethod_gsym->get_class_master_size();
        }

    // Build clstab, which will contain the original_masters block.  This block
    // contains the original class master templates that are used to create 
    // class instances.  Incremental compiling will create class masters outside
    // the original_masters block whenever a class master needs more space.
    clstab = (CLSTAB_ENTRY *) calloc(1, clstab_size);
    memset(clstab, 0, clstab_size);

    BYTE *original_masters = (BYTE *)clstab + clstab_entries_size;
    LWORD offset = 0;
    for (MOD_BUFF *mbuff = mod_buffs.iterate(); mbuff; mbuff = mod_buffs.next()) 
        {
        if (mbuff->type == MT_TMETHOD && mbuff->tmethod_mod_id > 0)
            {
            LWORD l_mod_id = mbuff->tmethod_mod_id;

            CLSTAB_ENTRY *class_table_hdr = &clstab[l_mod_id];
            class_table_hdr->master.offset = offset;

            CLASS_HDR *class_hdr = (CLASS_HDR *)(original_masters + offset);
            has_dinit = mbuff->tmethod_gsym->make_class_master(class_hdr);
            if (has_dinit)
                {
                offset += mbuff->tmethod_gsym->get_class_master_size();
                class_table_hdr->flags |= CLASS_HAS_DINIT;
                }
            else
                offset += sizeof(CLASS_HDR);

            class_table_hdr->size = class_hdr->entry_size;
            }
        }

    clstab[0].size = clstab_size - clstab_entries_size;
    MOD_BUFF *mbuff = NULL;

    return clstab; 
    } 
