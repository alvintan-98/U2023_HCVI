/*
 *  This source file is the property of LTX Corporation.
 *
 *             Copyright 1984-1991, LTX Corporation
 * 
 * 
 *       REVISION HISTORY  : most recent first
 *
 *  02-04-16    phud  Fixed LWORD suspicious pointer conversions.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  08-03-94    Ken     Fixed Sun alignment problems
 *  05-19-94    alski: Made g_put_lword and g_put_n use alignCopyLword.
 *  11-14-92    jfs  : Added trap_eol for ^Q processing to g_make_trap.
 *  01-25-91    EYM  : Made second arg of g_make_pshimm of type (void *);
 *  01-18-91    EYM  : Created null_t_def to send as sixth arg of g_make_instr;
 *                     in old code NUll was being sent in some calls.
 *  24-may-90   JHP  : added g_make_chk_size, g_make_save_tos, and 
 *                     g_make_push_tos
 *  21-may-90   JHP  : fixed 'partial member_reference' errors in 
 *                     structure accesses
 *  21-may-90   JHP  : added g_make_conf_offset, g_make_conf_size, and 
 *                     g_make_n_elem routines for new conformant array 
 *                     instructions
 *  01-sep-88   NDG  : fix g_make_ret_func for lists to pass the actual 
 *                     size of the list on the stack ( i.e. without the size of the length_word )
 *  07-jun-88   NDG  : change  g_make_ret_func to use POP_ARRAY
 *                     POP_LIST, POP_STRING, POP_SET instead of
 *                     RETURN_ARRAY,RETURN_LIST, RETURN_STRING,
 *                     RETURN_SET 
 *                     since we have allocate space on the stack for the 
 *                     return value before the allocation of parameters 
 *                     and therefore we know the destination address
 *  06-jun-88   NDG  : add function g_make_psh_imm_zeroes 
 *  12-may-88   NDG  : change  TypeCasting from Build In Functions to operators
 *  12-jul-87   JFS  : Changed functions returning arrays (g_make_ret_func)
 *                     to account for the size LWORD on the stack 
 *                     (NO ADDR field here)
 */


#include "include/ltx_std.h"
#include <stdio.h>
#include <string.h> 

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/bif.h"
#include "include/align.hxx"
#include "include/gen_opcodes.h"
#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_instr.h"
#include "include/tp.h"
#include "include/gen.h"
#include "include/gen_expr.h" 
#include "include/gen_fct.h" 
#include "include/gen_lib.h"
#include "include/bif.h" 
#include "include/decs.h"
#include "include/align.hxx" 
#include "include/gsym.hxx"
#include "include/ltx2_debug.h" 
#include "include/ltx2_error.h" 
#include "include/tm_data_types.h"


PRIVATE COUNT g_index_indirect (SYMBOL *sym, LCOUNT n);

PRIVATE TDEF null_t_def = {0, 0, NULL};

    WORD RA_TCS[] = 
        {OP_TRP_BAD_STMT, 
         OP_TCWS, 
         OP_TCIS,    
         OP_TCUS,
         OP_TCFS,
         OP_TCDS,
         OP_TRP_BAD_STMT,
         OP_TCBS,
         OP_TRP_BAD_STMT, 
         OP_TRP_BAD_STMT}  ;

    WORD RA_TCW[] = 
        {OP_TCSW, 
         OP_TRP_BAD_STMT, 
         OP_TCIW,    
         OP_TCUW,
         OP_TCFW,
         OP_TCDW,
         OP_TRP_BAD_STMT,
         OP_TCBW,
         OP_TRP_BAD_STMT, 
         OP_TRP_BAD_STMT}  ;


    WORD RA_TCI[] = 
        {OP_TCSI, 
         OP_TCWI,
         OP_TRP_BAD_STMT ,
         OP_TCUI,
         OP_TCFI, 
         OP_TCDI, 
         OP_TRP_BAD_STMT,
         OP_TCBI,
         OP_TRP_BAD_STMT}  ;

    WORD RA_TCU[] = 
        {OP_TCSU, 
         OP_TCWU,
         OP_TCIU,
         OP_TRP_BAD_STMT ,
         OP_TCFU, 
         OP_TCDU, 
         OP_TRP_BAD_STMT,
         OP_TCBU,
         OP_TRP_BAD_STMT}  ;

    WORD RA_TCF[] = 
        {OP_TCSF, 
         OP_TCWF,
         OP_TCIF,
         OP_TCUF,
         OP_TRP_BAD_STMT ,
         OP_TCDF, 
         OP_TRP_BAD_STMT,
         OP_TCBF,
         OP_TRP_BAD_STMT}  ;

    WORD RA_TCD[] = 
        {OP_TCSD, 
         OP_TCWD,
         OP_TCID,
         OP_TCUD,
         OP_TCFD,
         OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT,
         OP_TCBD,
         OP_TRP_BAD_STMT ,
         OP_TRP_BAD_STMT}  ;

    WORD RA_TCIR[] = 
        {OP_TRP_BAD_STMT, 
         OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT,
         OP_TCFIR,
         OP_TCDIR,
         OP_TRP_BAD_STMT}  ;


    WORD RA_ADD[] =
        {OP_ADD_S, OP_ADD_W, OP_ADD_I,
         OP_ADD_U, OP_ADD_F, OP_ADD_D,
         OP_ADD_C, OP_TRP_BAD_STMT};
    WORD RA_SUB[] =
        {OP_SUB_S, OP_SUB_W, OP_SUB_I,
         OP_SUB_U, OP_SUB_F, OP_SUB_D,
         OP_TRP_BAD_STMT, OP_TRP_BAD_STMT};
    WORD RA_MUL[] =
        {OP_MUL_S, OP_MUL_W, OP_MUL_I,
         OP_MUL_U, OP_MUL_F, OP_MUL_D,
         OP_TRP_BAD_STMT, OP_TRP_BAD_STMT};
    WORD RA_DIV[] =
        {OP_DIV_S, OP_DIV_W, OP_DIV_I,
         OP_DIV_U, OP_DIV_F, OP_DIV_D,
         OP_TRP_BAD_STMT, OP_TRP_BAD_STMT};
    WORD RA_MOD[] =
        {OP_MOD_S, OP_MOD_W, OP_MOD_I,
         OP_MOD_U, OP_TRP_BAD_STMT, OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT, OP_TRP_BAD_STMT};
    WORD RA_NEG[] =
        {OP_NEG_S, OP_NEG_W, OP_NEG_I,
         OP_NEG_U, OP_NEG_F, OP_NEG_D,
         OP_TRP_BAD_STMT, OP_TRP_BAD_STMT};

    WORD RA_AND[] =
        {OP_AND_S, OP_AND_W, OP_AND_I,
         OP_AND_U, OP_TRP_BAD_STMT, OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT, OP_AND_B};
    WORD RA_OR[] =
        {OP_OR_S, OP_OR_W, OP_OR_I,
         OP_OR_U, OP_TRP_BAD_STMT, OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT, OP_OR_B};
    WORD RA_XOR[] =
        {OP_XOR_S, OP_XOR_W, OP_XOR_I,
         OP_XOR_U, OP_TRP_BAD_STMT, OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT, OP_XOR_B};
    WORD RA_NOT[] =
        {OP_NOT_S, OP_NOT_W, OP_NOT_I,
         OP_NOT_U, OP_TRP_BAD_STMT, OP_TRP_BAD_STMT,
         OP_TRP_BAD_STMT, OP_NOT_B};

    WORD RA_CPY[] =
        {OP_CPY1_L, OP_CPY2_L, OP_CPY4_L,
         OP_CPY1_G, OP_CPY2_G, OP_CPY4_G,
         OP_CPY1_T, OP_CPY2_T, OP_CPY4_T};
    WORD RA_POP[] =
        {OP_POP1_L, OP_POP2_L, OP_POP4_L,
         OP_POP1_G, OP_POP2_G, OP_POP4_G,
         OP_POP1_T, OP_POP2_T, OP_POP4_T};
    WORD RA_POPS[] =
        {OP_POPS1_L, OP_POPS2_L, OP_POPS4_L,
         OP_POPS1_G, OP_POPS2_G, OP_POPS4_G,
         OP_POPS1_T, OP_POPS2_T, OP_POPS4_T};
    WORD RA_PPX[] =
        {OP_PPX1_L, OP_PPX2_L, OP_PPX4_L,
         OP_PPX1_G, OP_PPX2_G, OP_PPX4_G,
         OP_PPX1_T, OP_PPX2_T, OP_PPX4_T};
    WORD RA_PPXS[] =
        {OP_PPXS1_L, OP_PPXS2_L, OP_PPXS4_L,
         OP_PPXS1_G, OP_PPXS2_G, OP_PPXS4_G,
         OP_PPXS1_T, OP_PPXS2_T, OP_PPXS4_T};
    WORD RA_PSH[] =
        {OP_PSH1_L, OP_PSH2_L, OP_PSHn_L,
         OP_PSH1_G, OP_PSH2_G, OP_PSHn_G,
         OP_PSH1_T, OP_PSH2_T, OP_PSHn_T};
    WORD RA_PSX[] =
        {OP_PSX1_L, OP_PSX2_L, OP_PSXn_L,
         OP_PSX1_G, OP_PSX2_G, OP_PSXn_G,
         OP_PSX1_T, OP_PSX2_T, OP_PSXn_T};

    WORD RA_QUE[] =
        {OP_QUE1_L_ARG, OP_QUE2_L_ARG, OP_QUEn_L_ARG,
         OP_QUE1_G_ARG, OP_QUE2_G_ARG, OP_QUEn_G_ARG,
         OP_QUE1_T_ARG, OP_QUE2_T_ARG, OP_QUEn_T_ARG,
         OP_QUE1_MS_L_ARG, OP_QUE2_MS_L_ARG, OP_QUEn_MS_L_ARG,
         OP_QUE1_MS_G_ARG, OP_QUE2_MS_G_ARG, OP_QUEn_MS_G_ARG,
         OP_QUE1_MS_T_ARG, OP_QUE2_MS_T_ARG, OP_QUEn_MS_T_ARG};

    WORD RA_QUE_I[] =
        {OP_QUE1_L_ARG, OP_QUE2_L_ARG, OP_QUEn_L_ARG,
         OP_QUE1_G_ARG, OP_QUE2_G_ARG, OP_QUEn_G_ARG,
         OP_QUE1_T_ARG, OP_QUE2_T_ARG, OP_QUEn_T_ARG,
         OP_QUE1_MS_L_ARG, OP_QUE2_MS_L_ARG, OP_QUEn_MS_L_ARG,
         OP_QUE1_MS_G_ARG, OP_QUE2_MS_G_ARG, OP_QUEn_MS_G_ARG,
         OP_QUE1_MS_T_ARG, OP_QUE2_MS_T_ARG, OP_QUEn_MS_T_ARG};

    WORD RA_CPY_I[] =
        {OP_CPY1_I, OP_CPY2_I, OP_CPY4_I,
         OP_CPY1_I_T, OP_CPY2_I_T, OP_CPY4_I_T};
    WORD RA_POP_I[] =
        {OP_POP1_I, OP_POP2_I, OP_POP4_I,
         OP_POP1_I_T, OP_POP2_I_T, OP_POP4_I_T};
    WORD RA_POPS_I[] =
        {OP_POPS1_I, OP_POPS2_I, OP_POPS4_I,
         OP_POPS1_I_T, OP_POPS2_I_T, OP_POPS4_I_T};
    WORD RA_PPX_I[] =
        {OP_PPX1_I, OP_PPX2_I, OP_PPX4_I,
         OP_PPX1_I_T, OP_PPX2_I_T, OP_PPX4_I_T};
    WORD RA_PPXS_I[] =
        {OP_PPXS1_I, OP_PPXS2_I, OP_PPXS4_I,
         OP_PPXS1_I_T, OP_PPXS2_I_T, OP_PPXS4_I_T};
    WORD RA_PSH_I[] =
        {OP_PSH1_I, OP_PSH2_I, OP_PSHn_I,
         OP_PSH1_I_T, OP_PSH2_I_T, OP_PSHn_I_T};
    WORD RA_PSX_I[] =
        {OP_PSX1_I, OP_PSX2_I, OP_PSXn_I,
         OP_PSX1_I_T, OP_PSX2_I_T, OP_PSXn_I_T};

    WORD RA_INC[] =
        {OP_INCS_L, OP_INCW_L, OP_INCI_L,
         OP_INCU_L, OP_INCF_L, OP_INCD_L,
         OP_INCS_G, OP_INCW_G, OP_INCI_G,
         OP_INCU_G, OP_INCF_G, OP_INCD_G,
         OP_INCS_T, OP_INCW_T, OP_INCI_T,
         OP_INCU_T, OP_INCF_T, OP_INCD_T};
    WORD RA_DEC[] =
        {OP_DECS_L, OP_DECW_L, OP_DECI_L,
         OP_DECU_L, OP_DECF_L, OP_DECD_L,
         OP_DECS_G, OP_DECW_G, OP_DECI_G,
         OP_DECU_G, OP_DECF_G, OP_DECD_G,
         OP_DECS_T, OP_DECW_T, OP_DECI_T,
         OP_DECU_T, OP_DECF_T, OP_DECD_T};

    WORD RA_INC_I[] =
        {OP_INCS_I, OP_INCW_I, OP_INCI_I,
         OP_INCU_I, OP_INCF_I, OP_INCD_I,
         OP_INCS_I_T, OP_INCW_I_T, OP_INCI_I_T,
         OP_INCU_I_T, OP_INCF_I_T, OP_INCD_I_T};
    WORD RA_DEC_I[] =
        {OP_DECS_I, OP_DECW_I, OP_DECI_I,
         OP_DECU_I, OP_DECF_I, OP_DECD_I,
         OP_DECS_I_T, OP_DECW_I_T, OP_DECI_I_T,
         OP_DECU_I_T, OP_DECF_I_T, OP_DECD_I_T};

    WORD RA_EQU[] =
        {OP_EQU_S, OP_EQU_W, OP_EQU_I,
         OP_EQU_U, OP_EQU_F, OP_EQU_D,
         OP_EQU_C, OP_EQU_B};
    WORD RA_NEQ[] =
        {OP_NEQ_S, OP_NEQ_W, OP_NEQ_I,
         OP_NEQ_U, OP_NEQ_F, OP_NEQ_D,
         OP_NEQ_C, OP_NEQ_B};
    WORD RA_LSS[] =
        {OP_LSS_S, OP_LSS_W, OP_LSS_I,
         OP_LSS_U, OP_LSS_F, OP_LSS_D,
         OP_LSS_C, OP_TRP_BAD_STMT};
    WORD RA_LEQ[] =
        {OP_LEQ_S, OP_LEQ_W, OP_LEQ_I,
         OP_LEQ_U, OP_LEQ_F, OP_LEQ_D,
         OP_LEQ_C, OP_TRP_BAD_STMT};
    WORD RA_GTR[] =
        {OP_GTR_S, OP_GTR_W, OP_GTR_I,
         OP_GTR_U, OP_GTR_F, OP_GTR_D,
         OP_GTR_C, OP_TRP_BAD_STMT};
    WORD RA_GEQ[] =
        {OP_GEQ_S, OP_GEQ_W, OP_GEQ_I,
         OP_GEQ_U, OP_GEQ_F, OP_GEQ_D,
         OP_GEQ_C, OP_TRP_BAD_STMT};


/*-h-   COUNT   g_make_bif_expr (bif_no, expr1, expr2)
 *      COUNT   bif_no  - built-in function number
 *      E_TERM  *e1     - first expression to evaluate
 *      E_TERM  *e2     - second expression to evaluate
 *
 *  G_make_bif_expr calls g_tree () with expr1, g_tree with expr2 ()
 *  and then makes a built-in function call to bif_no.  Returns
 *  size of code generated in BYTEs.
 * 
 */
EXPORT  COUNT  g_make_bif_expr (COUNT  bif_no, E_TERM  *e1, E_TERM  *e2)
    {
    COUNT code_size = 0; 
    if (gen_debug)
        printf ("%sMaking: BIF expr: %s\n", indent_text (g_indent),  bif_text (bif_no));

       
    if (e1)
        code_size += g_tree (e1);

    if (e2)
        code_size += g_tree (e2);

    code_size += g_gen_bif (bif_no);

    return (code_size);
    } /* g_make_bif_expr */


/*-h-   COUNT   g_make_bif_call (func_no)
 *      COUNT   func_no     - function table index
 * 
 *  G_make_bif_call generates a call to a built-in function.  Returns
 *  size of instruction generated in BYTEs.
 */ 
EXPORT  COUNT   g_make_bif_call (COUNT func_no)
    {
    COUNT code_size = 0; 
    if (gen_debug)
        printf ("%sMaking: BIF call: %s\n", indent_text (g_indent),  bif_text (func_no));

    code_size += g_put_opcode (OP_BIF);
    code_size += g_put_operands (1, &func_no);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_bif_call */

/*-h-   COUNT   g_make_branch (type, offset)
 *      LWORD   type;   - type of branch to make
 *      LWORD   offset;
 *
 *  G_make_branch generates the code for a branch instruction
 *  where the branch offset is known.
 *
 *  Revision History:
 *      14-Oct-88   JTM     Added code for stack usage calculation
 */
EXPORT  COUNT   g_make_branch (LWORD   type, LWORD   offset)
    {
    LWORD    instr;
    TEXT    msg[80];
    LWORD   br_stk;
    COUNT code_size = 0; 

    if (gen_debug)
        printf ("%sMaking: BRANCH: %s\n", indent_text (g_indent), instr_type_text (type));
                   
    switch (type)
        {
        case (T_BRA):
            br_stk = 0;
            instr = OP_BRA;
            break;
        case (T_BRT):
            br_stk = 1;     /*  The boolean is removed from the stack by a conditional branch */
            instr = OP_BRT;
            break;
        case (T_BRF):
            br_stk = 1;     /*  The boolean is removed from the stack by a conditional branch */
            instr = OP_BRF;
            break;
        case (T_BRT_NP):
            br_stk = 0;     /*  The boolean is not removed from the stack by this conditional branch */
            instr = OP_BRT_NP;
            break;
        case (T_BRF_NP):
            br_stk = 0;     /*  The boolean is not removed from the stack by this conditional branch */
            instr = OP_BRF_NP;
            break;
        default:
            sprintf (msg, "Illegal branch op");
            g_panic (msg);
            return (0);
        }

    decrement_cur_stk(lwalign(br_stk) / sizeof(WORD));
    code_size += g_put_opcode (instr);
    code_size += g_put_offset (offset);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_branch */

/*-h-   COUNT   g_make_branch_in_stmt (pstmt, lab_num, addr, type)
 *      STMT    *pstmt;     - pointer to statement where label resides
 *      ARG     lab_num;    - label number (0 or 1)
 *      LWORD   addr;      - address where reference is located
 *      LWORD   type;       - type of branch
 *
 *  G_make_branch_in_stmt generates the code for a branch
 *  to another (Cadence) statement. It leaves space for the offset to
 *  be filled in later. It leaves the offset reference pointers in the
 *  label reference table.
 * 
 *  Revision History:
 *      12-Oct-88   JTM     Added stack calculation code
 */
EXPORT  COUNT   g_make_branch_in_stmt (STMT *pstmt, ARG lab_num, LWORD   addr, LWORD   type)
    {
    WORD       instr;
    TEXT       msg[80];
    LWORD      br_stk;
    COUNT      code_size = 0; 

    if (gen_debug)
        {
        printf ("%sMaking: BRANCH (in statement): %s\n", indent_text (g_indent), instr_type_text (type));
        g_indent++;
        }
                                                       
    br_stk = 0;
    switch (type)
        {
        case (T_BRA):
            instr = OP_BRA;
            break;
        case (T_BRT):
            br_stk = 1;
            instr = OP_BRT;
            break;
        case (T_BRF):
            br_stk = 1;
            instr = OP_BRF;
            break;
        case (T_BRT_NP):
            br_stk = 0;     /*  The boolean is not removed from the stack by this conditional branch */
            instr = OP_BRT_NP;
            break;
        case (T_BRF_NP):
            br_stk = 0;     /*  The boolean is not removed from the stack by this conditional branch */
            instr = OP_BRF_NP;
            break;
        default:
            sprintf (msg, "Illegal branch op");
            g_panic (msg);
            return (0);
        }              
    decrement_cur_stk(lwalign(br_stk) / sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    code_size = g_make_trap (T_TRP_BAD_ADDR); 
    addr     += code_size;

    g_add_lab_ref (pstmt, lab_num, addr, instr);

    code_size += g_make_nop(1);   /* reserve 4 bytes space for offset */

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (code_size);
    } /* g_make_branch_in_stmt */

/*-h-   COUNT   g_make_chk_indx (max_ind)
 *      LCOUNT  max_ind - maximum index to check against
 *
 *  G_make_chk_indx generates code for array bounds checking.
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_chk_indx (LCOUNT  max_ind)
    {
    COUNT code_size = 0;
        
    if (chk_index)
        return(0);

    if (gen_debug)
        printf ("%sMaking: CHK\n", indent_text (g_indent));

    code_size += g_put_opcode (OP_CHK);
    code_size += g_put_operands (G_USGN_WSIZE, &max_ind);

    if (gen_debug)
        printf ("\n");
                     
    return (code_size);
    } /* g_make_chk_indx */

/*-h-   COUNT   g_make_clr (n) 
 *      LCOUNT  n   - number of WORDs to clear
 *
 *  G_make_clr generates code for a clear stack instruction.
 *  Returns size of instruction generated in BYTEs.
 *  Operand (n) is number of WORDS to clear. 
 * 
 *  Revision History:
 *      12-Oct-88   JTM     Added code to compute stack usage
 */  
EXPORT  COUNT   g_make_clr (LCOUNT  n)
    {
    COUNT code_size = 0; 
    if (gen_debug)
        printf ("%sMaking: CLR\n", indent_text (g_indent));

    code_size += g_put_opcode (OP_CLR); 
    code_size += g_put_n (n);

    if (gen_debug) 
    	printf ("\n");
                                                       
    decrement_cur_stk(lwalign(n) / sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    return (code_size);
    } /* g_make_clr */

/*-h-   COUNT   g_make_cpy (sym, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  n;          - size of operand
 *      
 *  G_make_cpy generates code for a copy instruction.  Returns size of 
 *  instruction in BYTEs.
 */ 
EXPORT  COUNT   g_make_cpy (SYMBOL  *sym, LCOUNT  n)
    {
    LWORD   instr;
    COUNT code_size = 0; 
                     
    if (gen_debug)
        printf ("%sMaking: CPYn.p\n", indent_text (g_indent));

    instr = g_make_instr (T_CPY, RA_CPY, sizeof(RA_CPY)/sizeof(WORD), sym, n, null_t_def);
    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_cpy */

/*-h-   COUNT   g_make_cpy_ind (sym, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  n;          - size of operand
 *      
 *  G_make_cpy_ind generates code for a copy indirect instruction.
 *  Returns size of instruction in BYTEs.
 */ 
EXPORT  COUNT   g_make_cpy_ind (SYMBOL  *sym, LCOUNT  n)
    {
    LWORD   instr;
    COUNT code_size = 0; 

    if (gen_debug)
        printf ("%sMaking: CPYn.I\n", indent_text (g_indent));

    instr = g_make_instr (T_CPY_I, RA_CPY_I, sizeof(RA_CPY_I)/sizeof(WORD), sym, n, null_t_def);
   	if (gen_debug) 
        printf ("\n");
    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    return (code_size);
    } /* g_make_cpy */

/*-h-   COUNT   g_make_inc (sym)
 *      SYMBOL  *sym;
 *
 *  g_make_inc generates the code for an increment instruction.
 */
EXPORT  COUNT   g_make_inc (SYMBOL  *sym)
    {
    LWORD    instr;
    COUNT code_size = 0;
    
    if (gen_debug)
        printf ("%sMaking: INCt.p\n", indent_text (g_indent));

    instr = g_make_instr (T_INC, RA_INC, sizeof(RA_INC)/sizeof(WORD), sym, 0, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_inc */

/*-h-   COUNT   g_make_inc_ind (sym)
 *      SYMBOL  *sym;
 *
 *  g_make_inc_ind generates the code for an increment indirect
 *  instruction.
 */
EXPORT  COUNT   g_make_inc_ind (SYMBOL  *sym)
    {
    LWORD    instr;
    COUNT code_size = 0;
    
    if (gen_debug)
        printf ("%sMaking: INCt.I\n", indent_text (g_indent));

    instr = g_make_instr (T_INC_I, RA_INC_I, (sizeof (RA_INC_I)/2), sym, 0, sym->typ);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug) 
    	printf ("\n");

    return (code_size);
    } /* g_make_inc_ind */

/*-h-   COUNT   g_make_dec (sym)
 *      SYMBOL  *sym;
 *
 *  g_make_dec generates the code for a decrement instruction.
 */
EXPORT  COUNT   g_make_dec (SYMBOL  *sym)
    {
    LWORD   instr;
    COUNT code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: DECt.p\n", indent_text (g_indent));

    instr = g_make_instr (T_DEC, RA_DEC, sizeof(RA_DEC)/sizeof(WORD), sym, 0, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug) 
    	printf ("\n");

    return (code_size);
    } /* g_make_dec */

/*-h-   COUNT   g_make_dec_ind (sym)
 *      SYMBOL  *sym;
 *
 *  g_make_ind_ind generates the code for a decrement indirect
 *  instruction.
 */
EXPORT  COUNT   g_make_dec_ind (SYMBOL  *sym)
    {
    LWORD    instr;
    COUNT code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: DECt.I\n", indent_text (g_indent));

    instr = g_make_instr (T_DEC_I, RA_DEC_I, sizeof(RA_DEC_I)/sizeof(WORD), NULL, 0, sym->typ);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug) 
    	printf ("\n");

    return (code_size);
    } /* g_make_dec_ind */

/*-h-   COUNT   g_make_mathbool_op (type, t_def) 
 *      LWORD   type    - the type of instruction to generate
 *      TDEF    t_def   - points to data type information
 *
 *  G_make_mathbool_op generates code for a math or boolean instruction.
 *  Returns size of the instruction generated in BYTEs.
 *
 *  Revision History:
 *  12-Oct-88   JTM     Added code to compute stack usage
 */
EXPORT  COUNT   g_make_mathbool_op (LWORD   type, TDEF    t_def)
    { 
    LWORD    instr;
    TEXT    msg[80];
    WORD    *addr;
    INT     max_index;
    COUNT   code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: %s\n", indent_text (g_indent), instr_type_text (type));

    switch (type)
        {
        case (T_TCS):   addr = RA_TCS;
                        max_index = sizeof(RA_TCS)/sizeof(WORD);
                        break;

        case (T_TCW):   addr = RA_TCW;
                        max_index = sizeof(RA_TCW)/sizeof(WORD);
                        break;
 
        case (T_TCI):   addr = RA_TCI;
                        max_index = sizeof(RA_TCI)/sizeof(WORD);
                        break;
 
        case (T_TCU):   addr = RA_TCU;
                        max_index = sizeof(RA_TCU)/sizeof(WORD);
                        break;
 
        case (T_TCF):   addr = RA_TCF;
                        max_index = sizeof(RA_TCF)/sizeof(WORD);
                        break;
 
        case (T_TCD):   addr = RA_TCD;
                        max_index = sizeof(RA_TCD)/sizeof(WORD);
                        break;
 
        case (T_TCIR):  addr = RA_TCIR;
                        max_index = sizeof(RA_TCIR)/sizeof(WORD);
                        break;
 

        case (T_ADD):   addr = RA_ADD;
                        max_index = sizeof(RA_ADD)/sizeof(WORD);
                        break;
        case (T_SUB):   addr = RA_SUB;
                        max_index = sizeof(RA_SUB)/sizeof(WORD);
                        break;
        case (T_MUL):   addr = RA_MUL;
                        max_index = sizeof(RA_MUL)/sizeof(WORD);
                        break;
        case (T_DIV):   addr = RA_DIV;
                        max_index = sizeof(RA_DIV)/sizeof(WORD);
                        break;
        case (T_MOD):   addr = RA_MOD;
                        max_index = sizeof(RA_MOD)/sizeof(WORD);
                        break;
        case (T_NEG):   addr = RA_NEG;
                        max_index = sizeof(RA_NEG)/sizeof(WORD);
                        break;

        case (T_AND):   addr = RA_AND;
                        max_index = sizeof(RA_AND)/sizeof(WORD);
                        break;
        case (T_OR):    addr = RA_OR;
                        max_index = sizeof(RA_OR)/sizeof(WORD);
                        break;
        case (T_XOR):   addr = RA_XOR;
                        max_index = sizeof(RA_XOR)/sizeof(WORD);
                        break;
        case (T_NOT):   addr = RA_NOT;
                        max_index = sizeof(RA_NOT)/sizeof(WORD);
                        break;

        case (T_EQU):   addr = RA_EQU;
                        max_index = sizeof(RA_EQU)/sizeof(WORD);
                        break;
        case (T_NEQ):   addr = RA_NEQ;
                        max_index = sizeof(RA_NEQ)/sizeof(WORD);
                        break;
        case (T_LSS):   addr = RA_LSS;
                        max_index = sizeof(RA_LSS)/sizeof(WORD);
                        break;
        case (T_LEQ):   addr = RA_LEQ;
                        max_index = sizeof(RA_LEQ)/sizeof(WORD);
                        break;
        case (T_GTR):   addr = RA_GTR;
                        max_index = sizeof(RA_GTR)/sizeof(WORD);
                        break;
        case (T_GEQ):   addr = RA_GEQ;
                        max_index = sizeof(RA_GEQ)/sizeof(WORD);
                        break;

        default:
            sprintf (msg, "Illegal math/bool op: %d", (int)type);
            g_panic (msg);
            return (0);
        }

    instr = g_make_instr (type, addr, max_index, NULL, g_word_size(t_def.base_typ), t_def);

    code_size += g_put_opcode (instr);

    if (gen_debug)
        printf ("\n");

    return (code_size);                                                 
    }  /* g_make_mathbool_op */

/*-h-   COUNT   g_make_nop (count)  
 *      LCOUNT  count     - how many no_ops to generate
 *
 *  G_make_nop generates code for 'count' no_ops.
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_nop (LCOUNT  count)
    {
    COUNT code_size = 0;

    if (gen_debug)
        printf ("%sMaking: NOP\n", indent_text (g_indent));

    for (; count; count--)                       
        {
        code_size += g_put_opcode (OP_NOP);

        if (gen_debug)
            printf ("\n");
        }
                     
    return (code_size);
    } /* g_make_nop */      


/*-h-   COUNT   g_make_pop (sym, index_val, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n;
 *      
 *  G_make_pop generates code for a pop instruction.  Returns size of 
 *  instruction in BYTEs.
 */ 
EXPORT  COUNT   g_make_pop (SYMBOL  *sym, LCOUNT  index_val, LCOUNT n)
    {
    LWORD   instr;
    COUNT   code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: POPn.p\n", indent_text (g_indent));

    instr = g_make_instr (T_POP, RA_POP, sizeof(RA_POP)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_pop */

/*-h-   COUNT   g_make_pop_into_ap (sym, index_val, wd_size)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      COUNT   wd_size;
 *      BOOL    use_swap_op - indicates whether to use the swap version of opcode
 *      
 *  G_make_pop_into_ap generates code for a pop instruction and adjusts the pop
 *  instruction for handling unaligned destination addrs.  Returns size of 
 *  instruction in BYTEs.
 */ 
EXPORT  COUNT   g_make_pop_into_ap (SYMBOL  *sym, LCOUNT  index_val, COUNT wd_size, BOOL use_swap_op)
    {
    WORD   instr;
    LCOUNT offset;
    COUNT   code_size = 0;
    
    if (gen_debug)
        {
	if (!use_swap_op)
	    printf("%sMaking unalignable: POPn.p\n", indent_text (g_indent));
	else
	    printf("%sMaking unalignable: POPSn.p\n", indent_text (g_indent));
        }

    if (!use_swap_op)
        {
        instr = g_make_instr (T_POP, RA_POP, sizeof(RA_POP)/sizeof(WORD), sym, wd_size, null_t_def);
        
        /* if we have a word size > 1  and the index is not naturally aligned */
        /* we need to adjust the opcode                                       */
        offset =  sym->offset + index_val;
        if ((wd_size > 1) && (offset % (wd_size * sizeof (WORD))))
            instr = ((wd_size == 2) ? OP_POP2_GU : OP_POP4_GU);
        
        code_size += g_put_opcode (instr);
        code_size += g_put_sym_offset (sym, index_val);
        }
    else   
        {
        instr = g_make_instr (T_POP, RA_POPS, sizeof(RA_POPS)/sizeof(WORD), sym, wd_size, null_t_def);
        
        /* if we have a word size > 1  and the index is not naturally aligned */
        /* we need to adjust the opcode                                       */
        offset =  sym->offset + index_val;
        if ((wd_size > 1) && (offset % (wd_size * sizeof (WORD))))
            instr = ((wd_size == 2) ? OP_POPS2_GU : OP_POPS4_GU);
        
        code_size += g_put_opcode (instr);
        code_size += g_put_sym_offset (sym, index_val);
        }
        
    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_pop_into_ap */

/*-h-   COUNT   g_make_pop_ind (sym, index_val, n)
 *      SYMBOL  *sym;
 *      LCOUNT  index_val;
 *      LCOUNT  n;
 *
 *  G_make_pop_ind generates code for a pop-indirect instruction.
 */
EXPORT  COUNT   g_make_pop_ind (SYMBOL  *sym, LCOUNT  index_val, LCOUNT  n)
    {
    LWORD   instr;
    COUNT   code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: POPn.I\n", indent_text (g_indent));

    instr = g_make_instr (T_POP_I, RA_POP_I, sizeof(RA_POP_I)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_pop_ind */

/*-h-   COUNT   g_make_ppx (symbol, index_val, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n;
 *      BOOL    use_swap_op - For AP data only, flag to indicate whether swap version of op is needed
 *
 *  G_make_ppx generates code for a pop indexed instruction.  
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_ppx (SYMBOL  *sym, LCOUNT  index_val, LCOUNT  n, BOOL use_swap_op)
    {  
    LWORD   instr;
    COUNT   code_size = 0; 
        
    if (gen_debug)
        {
	if (!use_swap_op)
	    printf ("%sMaking: PPXn.p\n", indent_text (g_indent));
	else
	    printf ("%sMaking: PPXSn.p\n", indent_text (g_indent));
        }

    if (!use_swap_op)
	instr = g_make_instr (T_PPX, RA_PPX, sizeof(RA_PPX)/sizeof(WORD), sym, n, null_t_def);
    else
	instr = g_make_instr (T_PPX, RA_PPXS, sizeof(RA_PPXS)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, index_val);
                
    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_ppx */

/*-h-   COUNT   g_make_ppx_ind (sym, index_val, n)
 *      SYMBOL  *sym;
 *      LCOUNT  index_val;
 *      LCOUNT  n;
 *      BOOL    use_swap_op;  - for AP opcode only; flag to indicate whether a swapped
 *                              version of opcode should be used.
 *
 *  G_make_ppx_ind generates code for a pop-indexed-indirect
 *  instruction.
 */
EXPORT  COUNT   g_make_ppx_ind (SYMBOL  *sym, LCOUNT  index_val, LCOUNT  n, BOOL use_swap_op)
    {
    LWORD   instr;
    COUNT   code_size = 0; 
    
    if (gen_debug)
        {
	if (!use_swap_op)
	    printf ("%sMaking: PPXn.I\n", indent_text (g_indent));
	else
	    printf ("%sMaking: PPXSn.I\n", indent_text (g_indent));
        }

    if (!use_swap_op)
	instr = g_make_instr (T_PPX_I, RA_PPX_I, sizeof(RA_PPX_I)/sizeof(WORD), sym, n, null_t_def);
    else
	instr = g_make_instr (T_PPX_I, RA_PPXS_I, sizeof(RA_PPXS_I)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_ppx_ind */


/*-h-   COUNT   g_make_pea (symbol, index_val)
 *      SYMBOL  *sym
 *      LCOUNT  index_val   - value of constant array index
 *
 *  G_make_pea generates code for a push effective address instruction.
 *  Returns size of instruction generated in BYTEs.
 *
 * Revision History:
 *      12-Oct-88   JTM     Added code to compute stack usage
 */  
EXPORT  COUNT   g_make_pea (SYMBOL  *sym, LCOUNT  index_val)
    {
    WORD    addr_mode;
    LWORD    instr;
    TEXT    msg[80];
    COUNT   code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: PEA.p\n", indent_text (g_indent));

    addr_mode = g_find_addr_mode (sym->sym_class);
    switch (addr_mode)
        {
        case G_LCL:     instr = OP_PEA_L;
                        break;
        case G_GBL:     instr = OP_PEA_G;
                        break;
        case G_TMD:     instr = OP_PEA_T;
                        break;
        default:
            sprintf (msg, "bad address mode: %d (g_make_pea)", addr_mode);
            g_panic (msg);
            return (0);
        }

    code_size += g_put_opcode (instr);
    code_size += g_put_sym_offset (sym, index_val);
                
    cur_stk += (lwalign(2)/sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_pea */

/*-h-   COUNT   g_make_psh_imm (n, data, type)
 *      LCOUNT  n;      - number of words to push 
 *      void    *data;  - data
 *      BASE_TYPE    type;   - TDEF base_typ  type of data
 *
 *  G_make_psh_imm generates code for a push immediate instruction.  
 *  This routine can determine special cases of the push
 *  immediate: zeros and ones. Returns size of instruction
 *  generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psh_imm (LCOUNT  n, void *data, BASE_TYP type)
    {
    COUNT   code_size = 0;
    BOOL    is_zero;
    BOOL    is_one;

    if (!n)
        return (0);
          
    switch (simple_type(type))
        {
        case (ST_BOOLEAN):
            is_zero = (*((WORD *)data) == 0);
            is_one  = (*((WORD *)data) == 1);
            break;

        case (ST_SHORT):
            is_zero = (*((COUNT *)data) == 0);
            is_one  = (*((COUNT *)data) == 1);
            break;

        case (ST_WORD):
        case (ST_PIN):
        case (ST_PIN_GROUP):
            switch (n)
                {
                case 1:
                    is_zero = (*((WORD *)data) == 0);
                    is_one  = (*((WORD *)data) == 0x0001);
                    break;
                case 2:
                    is_zero = (alignGetLong(data) == 0);
                    is_one  = (alignGetLong(data) == 0x00000001);
                    break;
                default:
                    is_one = is_zero = NO;
                    break;
                }
            break;
        case (ST_INTEGER):
            is_zero = (alignGetInt(data) == 0);
            is_one  = (alignGetInt(data) == 1);
            break;
        case (ST_LWORD):
            is_zero = (alignGetLong(data) == 0);
            is_one  = (alignGetLong(data) == 1);
            break;
        default:
            is_zero = NO;
            is_one = NO;
        }

    switch (n)
        {
        case (1):
            if (is_zero)
                {
                if (gen_debug)
                    printf ("%sMaking: PSH1_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH1_0);
                }
            else if (is_one)
                {
                if (gen_debug)
                    printf ("%sMaking: PSH1_1\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH1_1);
                }
            else
                {
                if (gen_debug)
                    printf ("%sMaking: PSH1_N\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH1_N);
                code_size += g_put_operands (n, data);
                }
            break;

        case (2):
            if (is_zero)
                {
                if (gen_debug)
                    printf ("%sMaking: PSH2_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH2_0);
                }
            else if (is_one)
                {
                if (gen_debug)
                    printf ("%sMaking: PSH2_1\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH2_1);
                }
            else
                {
                //TDEF tdef = {type, NULL, 0};
                //COUNT base_size = g_find_operand_size(tdef);
                COUNT base_size = g_word_size(type);
                switch (base_size)
                    {
                    case G_WORD_WSIZE: /* We are pushing two WORDS */
                        if (gen_debug)
                            printf ("%sMaking: PSH2_N\n", indent_text (g_indent));
                        code_size += g_put_opcode (OP_PSH2_N);
                        break;
                    case G_INTG_WSIZE: /* We are pushing an INT or the equivalent */
                        if (gen_debug)
                            printf ("%sMaking: PSHI_1\n", indent_text (g_indent));
                        code_size += g_put_opcode (OP_PSHI_N);
                        break;
                    default: /* Should never get here */
                        fprintf(stderr, "Error: %s::%s: Invalid base size (%d)\n", __FILE__, __FUNCTION__, base_size);
                        code_size += g_put_opcode (OP_PSH2_N);
                    }
                code_size += g_put_operands (n, data);
                }
            break;

        default:
            if (is_zero)
                {
                if (gen_debug)
                    printf ("%sMaking: PSHn_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSHn_0);
                code_size += g_put_n (n);
                }
            else
                {
                //TDEF tdef = {type, NULL, 0};
                //COUNT base_size = g_find_operand_size(tdef);
                COUNT base_size = g_word_size(type);
                switch (base_size)
                    {
                    case G_WORD_WSIZE: /* We are pushing an array of WORDS */
                        if (gen_debug)
                            printf ("%sMaking: PSHn_N\n", indent_text (g_indent));
                        code_size += g_put_opcode (OP_PSHn_N);
                        break;
                    case G_INTG_WSIZE: /* We are pushing an array of INTs or other 4-bytes equivalents */
                        if (gen_debug)
                            printf ("%sMaking: PSHI_N\n", indent_text (g_indent));
                        code_size += g_put_opcode (OP_PSHnI_N);
                        break;
                    case G_DBL_WSIZE: /* We are pushing an array of DBLs. Could also be just a double. */
                        if (base_size == n) /* push 1 double */
                            {
                            if (gen_debug)
                                printf ("%sMaking: PSHD_1\n", indent_text (g_indent));
                            code_size += g_put_opcode (OP_PSHD_N);
                            }
                        else /* push an array of doubles ? */
                            {
                            if (gen_debug)
                                printf ("%sMaking: PSHD_N\n", indent_text (g_indent));
                            code_size += g_put_opcode (OP_PSHnD_N);
                            }
                        break;
                    default: /* Should never get here */
                        fprintf(stderr, "Error: %s::%s: Invalid base size (%d)\n", __FILE__, __FUNCTION__, base_size);
                        if (gen_debug)
                            printf ("%sMaking: PSHn_N\n", indent_text (g_indent));
                        code_size += g_put_opcode (OP_PSHn_N);
                    }
                code_size += g_put_n (n);
                code_size += g_put_operands (n, data);
            }
        }
                
    cur_stk += (lwalign(n)/sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    if (gen_debug)
        printf ("\n"); 

    return (code_size);
    } /* g_make_psh_imm */           

 /*-h-  COUNT   g_make_psh_imm_zeroes (n)
 *      LCOUNT  n;      - number of zeros (WORDs) to push 
 *
 *  G_make_psh_imm_zeroes generates code for a push immediate instruction.  
 *  This routine is a special cases of the push immediate zeroes.
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psh_imm_zeroes (LCOUNT   n)
    {
    COUNT   code_size = 0;
      
    if (!n)
        return (0);
          
    switch (n)
        {
        case (1):
                if (gen_debug)
                    printf ("%sMaking: PSH1_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH1_0);
            break;

        case (2):
                if (gen_debug)
                    printf ("%sMaking: PSH2_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSH2_0);
            break;

        default:
                if (gen_debug)
                    printf ("%sMaking: PSHn_0\n", indent_text (g_indent));
                code_size += g_put_opcode (OP_PSHn_0);
                code_size += g_put_n (n);
        }

    if (gen_debug)
        printf ("\n");                                 
    cur_stk += (lwalign(n)/sizeof(WORD));            

    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
    

    return (code_size);
    } /* g_make_psh_imm_zeroes */


/*-h-   COUNT   g_make_psh (symbol, index_val, n) 
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to push
 *
 *  G_make_psh generates code for a push instruction.  Returns size 
 *  of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psh (SYMBOL  *sym, LCOUNT  index_val, LCOUNT n)
    {
    LWORD   instr;
    COUNT   code_size = 0;

    if (gen_debug)
        printf ("%sMaking: PSHn.p\n", indent_text (g_indent));

    instr = g_make_instr (T_PSH, RA_PSH, sizeof(RA_PSH)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n == 2))
        {/* do nothing */}
    else
        {
        code_size += g_put_n (n);
        }

    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_psh */

/*-h-   COUNT   g_make_psh_ind (symbol, index_val, n) 
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to push      
 *
 *  G_make_psh_ind generates code for a push indirect instruction.
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psh_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n)
    {
    LWORD   instr;
    COUNT   code_size = 0;
                     
    if (gen_debug)
        printf ("%sMaking: PSHn.I\n", indent_text (g_indent));

    instr = g_make_instr (T_PSH_I, RA_PSH_I, sizeof(RA_PSH_I)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n == 2))
        { /* do nothing */ }
    else
        {
        code_size += g_put_n (n);
        }

    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_psh_ind */

/*-h-   COUNT   g_make_psx (symbol, index_val, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to push      
 *
 *  G_make_psx generates code for a push indexed instruction.  
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psx (SYMBOL  *sym, LCOUNT  index_val, LCOUNT n)
    {  
    LWORD   instr;
    COUNT   code_size = 0;
                     
    if (gen_debug)
        printf ("%sMaking: PSXn.p\n", indent_text (g_indent));

    instr = g_make_instr (T_PSX, RA_PSX, sizeof(RA_PSX)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n ==2))
        { /* do nothing */ }
    else
        {
        code_size += g_put_n (n);
        }

    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_psx */

/*-h-   COUNT   g_make_psx_ind (symbol, index_val, n)
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to push      
 *
 *  G_make_psx_ind generates code for a push indexed indirect
 *  instruction.  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_psx_ind (SYMBOL  *sym, LCOUNT  index_val, LCOUNT  n)
    {  
    LWORD   instr;
    COUNT   code_size = 0;
                     
    if (gen_debug)
        printf ("%sMaking: PSXn.I\n", indent_text (g_indent));

    instr = g_make_instr (T_PSX_I, RA_PSX_I, sizeof(RA_PSX_I)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n ==2))
        { /* do nothing */ }
    else
        {
        code_size += g_put_n (n);
        }

    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_psx_ind */

/*-h-   COUNT   g_make_ret_func (typ)
 *      TDEF    typ    - type of thing to return
 *
 *  G_make_ret_func generates a return from a user function.
 *  Returns size of instruction generated in BYTEs.
 *
 *  Revision History:
 *      06-Jun-90   JHP     changed to use type specific return opcodes
 *      13-Oct-88   JTM     Added code to clear stack after return instructions have been generated
 */ 
EXPORT  COUNT   g_make_ret_func (TDEF    typ)
    {                                         
    COUNT   code_size;
    LCOUNT  size;

    code_size = 0;

    if (gen_debug)
        printf ("%sMaking: Func return (RET_S)\n", indent_text (g_indent));
        
    if (typ.dim)   /* array */
        {  
        code_size += g_put_opcode (OP_RET_ARR); 
        }
    else
        {
        switch (typ.base_typ)
            {
            case ST_LIST:  
            case ST_PIN_LIST:  
                code_size += g_put_opcode (OP_RET_LIST); 
                break;

            case ST_SET:  
                code_size += g_put_opcode (OP_RET_SET); 
                break;

            case ST_STRING:  
                code_size += g_put_opcode (OP_RET_STR); 
                break;

            case ST_STRUCT:  
                code_size += g_put_opcode (OP_RET_ARR); 
                break;

            default:  
                code_size += g_put_opcode (OP_RET_I); 
                size       = get_size (typ.base_typ);
                /* Make sure its lword sized */
                size = lwalign(size);
                code_size += g_put_operands (G_INTG_WSIZE, &size);
            } 
        }

    if (gen_debug)  
        printf ("\n");                              

    cur_stk = 0;
    return (code_size);

} /* g_make_ret_func */

/*-h-   COUNT   g_make_ret_proc ()
 *  G_make_proc_ret generates a return from a user procedure.
 *  Returns size of instruction generated in BYTEs.
 */ 
EXPORT  COUNT   g_make_ret_proc ()
    {
    LCOUNT  zero;
    COUNT   code_size = 0; 

    if (gen_debug)
        printf ("%sMaking: Proc return (RET_I)\n", indent_text (g_indent));
            
    zero = 0;

    code_size += g_put_opcode (OP_RET_I);
    code_size += g_put_operands (G_INTG_WSIZE, &zero);

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_ret_proc */

/*-h-   COUNT   g_make_trap (type)
 *      LWORD   type    - type of trap to be generated
 *
 *  G_make_trap generates code for a trap op of the specified level.
 *  Returns the size of the instruction in BYTEs.
 *  Revision History:
 *      01-Dec-88   JTM     Make a trap bad statement into two traps so that step and
 *                          error reoprting is done correctly
 */ 
EXPORT  COUNT   g_make_trap (LWORD   type)
    {          
    TEXT    msg[80];
    COUNT   code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: %s\n", indent_text (g_indent), instr_type_text (type));

	switch (type)
		{
		case (T_TRP_EOL):
			code_size += g_put_opcode (OP_TRP_EOL);
			break;
		case (T_TRP_EOP):
			code_size += g_put_opcode (OP_TRP_EOP);
			break;
		case (T_TRP_MTP):
			code_size += g_put_opcode (OP_TRP_MTP);
			break;
		case (T_TRP_STOP):
			code_size += g_put_opcode (OP_TRP_STOP);
			break;
		case (T_TRP_HALT):
			code_size += g_put_opcode (OP_TRP_HALT);
			break;
		case (T_TRP_BAD_STMT):
			code_size += g_put_opcode (OP_TRP_BAD_STMT);
			code_size += g_put_opcode (OP_TRP_BAD_STMT);
			break;
		case (T_TRP_STEP):
			code_size += g_put_opcode (OP_TRP_STEP);
			break;
		case (T_TRP_BRKPT):
			code_size += g_put_opcode (OP_TRP_BRKPT);
			break;
		case (T_TRP_BAD_ADDR):
			code_size += g_put_opcode (OP_TRP_BAD_ADDR);
			break;
		case (T_TRP_BAD_IFF):
			code_size += g_put_opcode (OP_TRP_BAD_IFF);
			break;
                case (T_TRP_NO_RETURN):
                        g_put_opcode (OP_TRP_NO_RETURN);
                        break;
		default:
                        sprintf (msg, "Illegal trap type %d\n", (int)type);
                        g_panic (msg);
                        return (0);
		}

    if (gen_debug)
        printf ("\n");

    return (code_size);
    } /* g_make_trap */

/*-h-   COUNT   g_make_user_call (proc, loc, psize)
 *          PROC   *proc        - points to proc def for user procedure
 *          LCOUNT  loc         - current code location
 *          LWORD   psize       - parameter size 
 * 
 *  G_make_user_call generates a call to a user function.
 *  Returns size of instruction generated in BYTEs.
 *
 * Revision History:
 *      12-Oct-88   Added code to compute stack usage
 */ 
EXPORT  COUNT   g_make_user_call (PROC *proc, LCOUNT   loc, LWORD   psize)
    {
    COUNT code_size = 0; 
    WORD  proc_no   = proc->proc_no;  // User call uses bottom word of proc_no
        
    if (gen_debug)
        {
        printf ("%sMaking: CLL (User call: '%s' (%d))\n", 
                indent_text (g_indent), proc->proc_def->name, proc->proc_no);
        }

    code_size += g_put_opcode (OP_CLL);
    code_size += g_put_operands (1, &proc_no);
    
    add_to_off_list (proc->proc_def, loc + OPCODE_SIZE, /*index_val*/ 0);

    if (gen_debug)
        printf ("\n");
                
/* Assume for the time being that procedure calls will clear the stack correctly
   would like to have the size of the procedure parameters */
    decrement_cur_stk(lwalign(psize) / sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    return (code_size);
    } /* g_make_user_call */

/*-h-   COUNT   g_make_str_op (type)
 *      LWORD   type    - selects one of 4 string instructions
 *
 *  G_make_str_op generates a string instruction.  Returns the size
 *  of the instruction in BYTEs.
 */    
COUNT   g_make_str_op (LWORD   type)
    {           
    TEXT msg[80];
    COUNT code_size = 0; 
    
    switch (type)
        {
        case (T_POP_C):
            if (gen_debug)
                printf ("%sMaking: POP_C\n", indent_text (g_indent));  
            code_size += g_put_opcode (OP_POP_C);
            break;

        case (T_ADD_C):
            if (gen_debug)
                printf ("%sMaking: ADD_C\n", indent_text (g_indent));  
            code_size += g_put_opcode (OP_ADD_C);
            break;

        default:
            sprintf (msg, "bad string-op type: %d (g_make_str_op)", (int)type);
            g_panic (msg);
            code_size += g_make_trap (T_TRP_BAD_STMT);
            return (0);
        }

    if (gen_debug)
        printf ("\n");        

    return (code_size); 
    } /* g_make_str_op */


/*-p-
 ****************************************
 *  Utility Routines for GEN_INSTR.C    *
 ****************************************
 */

/*-h-   VOID    g_put_offset (offset) 
 *      LWORD   offset  - offset part of instruction
 *
 *  G_put_offset puts out offset portion of an instruction.
 *  It returns the size of instruction that has been put in code 
 *  segment in bytes.
 */
COUNT    g_put_offset (LWORD   offset)
    {
    *tput++ = offset;
            
    if ((LCOUNT)tend < (LCOUNT)tput)
        tend = tput;

    if (gen_debug)
        printf (" <%08x>", (unsigned int)offset);
    
    return (sizeof(LWORD));
    
    } /* g_put_offset */
    
/*-h-   VOID    g_put_opcode (opcode)
 *      WORD    opcode     - opcode to be output
 *
 *  G_put_opcode puts out the opcode portion of an instruction.
 *  It returns the size of instruction that has been put in code 
 *  segment in bytes.
 */
COUNT    g_put_opcode (LWORD opcode)
    {   
    *tput++ = opcode;

    if (tend < tput)
        tend = tput;

    if (gen_debug)
        printf ("%s%s", indent_text(g_indent), op_text(opcode));

    return (OPCODE_SIZE);
    } /* g_put_opcode */
     
/*-h-   VOID    g_put_operands (n, oplist)
 *      LCOUNT  n       - number of (WORD) operands 
 *      WORD    *oplist - points to list to be output
 *
 *   G_put_operands puts out operand array portion of an instruction.
 *   It returns the size of instructions that have been put onto code 
 *   segment in bytes
 */                       
COUNT    g_put_operands (COUNT  n, void  *oplist)
    {            
    LCOUNT  i;                 
    WORD    *pop;
    WORD    *temp;
    COUNT   cs;

    /* initialize pop, temp */
    pop  = (WORD *)oplist;
    temp = (WORD *)tput; 
                   
    for (i = n; i; i--)
        *temp++ = *pop++;                  

    tput += (walign(n) / 2); /* walign(n)/2 is the number of lwords */
    
    if (tend < tput)
        tend = tput;
                               
    if (gen_debug)
        {
        pop = (WORD *)oplist; 
        for (i = n; i; i--)
            printf (" %04x", *pop++);
        }
    cs = (walign(n)/2) * sizeof(LWORD);
    return (cs);
    } /* g_put_operands */

/*-h-   VOID g_put_lword (val)
 * 
 *      LWORD       val;
 *
 *      G_put_lword will put out the value 'val' as a longword.
 *      It returns the size of instruction that has been put in 
 *      code segment in bytes.
 */
COUNT    g_put_lword (LWORD val)
    {

    *tput++ = val;
        
    if (tend < tput)
        tend = tput;
                               
    if (gen_debug)
        printf (" %08x", (unsigned int)val);

    return (sizeof(LWORD));
    } /* g_put_lword */

/*-h-   VOID    g_put_n (n)
 *      LWORD   n;
 *
 *  G_put_n will put out the value n, which will be a longword.
 *  It returns the size of instruction that has been put in 
 *  code segment in bytes.
 */
COUNT    g_put_n (COUNT   n)
    {

    *tput++ = (LWORD)n;

    if (tend < tput)
        tend = tput;
                               
    if (gen_debug)
        printf (" 0000 %04x", n);
    
    return (sizeof(LWORD));
    } /* g_put_n */

/*-h-   VOID    g_put_sym_offset (symbol, index_val) 
 *      SYMBOL  *sym        - put offset for this symbol 
 *      LCOUNT  index_val   - amount to add to offset for a constant index
 *
 *  G_put_sym_offset puts out offset portion of an instruction.  Adds
 *  symbol and offset to offset list.
 *  It returns the size of instruction that has been put in 
 *  code segment in bytes.
 */
COUNT   g_put_sym_offset (SYMBOL  *sym, LCOUNT  index_val)
    {            
    LCOUNT  location;
    LCOUNT  offset;
                    
    // If a struct field, then use left_sym
    if (sym->left_sym && is_struct_type(sym->left_sym->typ.base_typ))
        sym = sym->left_sym;

    location = (LCOUNT) tput - (LCOUNT) tarr;  

    add_to_off_list (sym, location, index_val);

    offset = sym->offset + index_val;

    *tput++ = offset;

    if ((LCOUNT)tend < (LCOUNT)tput)
        tend = tput;

    if (gen_debug)
        printf (" <%08x>", (unsigned int)offset);

    return (sizeof(LWORD));

    } /* g_put_sym_offset */

/*-h-   WORD    g_make_instr (type, addr, max_index, sym, n, t_def)
 *      LWORD   type;       - type of instruction
 *      WORD    *addr;      - address of opcode array
 *      INT     max_index;  - maximum valid index into the array
 *      SYMBOL  *sym;       - operand
 *      LCOUNT  n;          - operand size
 *      TDEF    t_def;      - type def.
 *
 *  G_make_instr will return an opcode with the proper addressing
 *  mode/data type information.
 *  Given the 'type' of instruction, and the 'addr' of the array
 *  of opcodes, g_make_instr will calculate the proper index into
 *  the array of opcodes and return the correct opcode for the
 *  parameters (addr_mode/data type fro 'sym') given. The opcode
 *  arrays are defined at the top of the file. They all begin with
 *  the mnemonic suffix: "RA_"              
 * 
 * Revision History:
 *      JTM     12-Oct-88   Added code to manipulate stack usage
 *
 */
LWORD    g_make_instr (LWORD type, WORD *addr, INT max_index, SYMBOL *sym, COUNT n, TDEF t_def)
    {
    LWORD   instr;
    COUNT   index;
    TEXT    msg1[80];
    TEXT    msg2[80];
    LWORD   size;

    /* type of instruction, different types require different
     * methods of calculating the index into the opcode array
     */
    switch (type)
        {
        case (T_ADD):
        case (T_SUB):
        case (T_MUL):
        case (T_DIV):
        case (T_MOD):

        case (T_AND):
        case (T_OR):
        case (T_XOR):
/* Operators that remove two operands and return one operand */
            decrement_cur_stk(lwalign(n) / sizeof(WORD));
            strcpy (msg2, "g_index_data_type");
            index = g_index_data_type (t_def);
            break;

        case (T_NEG):
        case (T_NOT):
        case (T_INC_I):
        case (T_DEC_I):
/* Operators that do not affect the stack usage (they are unary) */
            strcpy (msg2, "g_index_data_type");
            index = g_index_data_type (t_def); 
            if (sym && sym->sym_class == SC_TMETHOD_REFPARM)
                index += 6;
            break;

        case (T_EQU):
        case (T_NEQ):
        case (T_LSS):
        case (T_LEQ):
        case (T_GTR):
        case (T_GEQ):   
/* Operators that take 2 objects of the same type and return a boolean */
            cur_stk += G_STK_BOOL_WSIZE;
            decrement_cur_stk(2 * (lwalign(n) / sizeof(WORD)));
            strcpy (msg2, "g_index_data_type");
            index = g_index_data_type (t_def);
            break;

        case (T_CPY):                                           
/* Copies do not affect the stack */
            strcpy (msg2, "g_index_addr_mode");
            index = g_index_addr_mode (sym, n);
            break;                                           

        case (T_CPY_I):
/* No change on a copy */
            strcpy (msg2, "g_index_indirect");
            index = g_index_indirect (sym, n);
            break;

        case (T_POP):
/* Pops remove their operands from the stack */
            strcpy (msg2, "g_index_addr_mode");
            decrement_cur_stk(lwalign(n) / sizeof(WORD));
            index = g_index_addr_mode (sym, n);
            break;

        case (T_POP_I):
/* Pops remove their operands from the stack */
            strcpy (msg2, "g_index_indirect");
            index = g_index_indirect (sym, n);
            decrement_cur_stk(lwalign(n) / sizeof(WORD));
            break;                  

        case (T_PPX):   
/* PPX pops an integer index and a value that is n big */
            decrement_cur_stk((lwalign(n) / sizeof(WORD)) + G_STK_INTG_WSIZE);
            strcpy (msg2, "g_index_addr_mode");
            index = g_index_addr_mode (sym, n);
            break;                                           

        case (T_PPX_I):  
/* PPX_I pops an integer index and a value that is n big */
            decrement_cur_stk((lwalign(n) / sizeof(WORD)) + G_STK_INTG_WSIZE);
            strcpy (msg2, "g_index_indirect");
            index = g_index_indirect (sym, n);
            break;

        case (T_PSH):
/* Pushes add their operands to the stack */
            strcpy (msg2, "g_index_addr_mode");
            cur_stk += lwalign(n)/sizeof(WORD);
            index = g_index_addr_mode (sym, n);
            break;                                  
       
        case (T_PSH_I):
/* Pushes add their operands to the stack */
            strcpy (msg2, "g_index_addr_mode");
            cur_stk += lwalign(n)/sizeof(WORD);
            index = g_index_indirect (sym, n);
            break;                                  

        case (T_PSX):
/* PSX pops the integer index and pushes a value n big */
            cur_stk += lwalign(n) / sizeof(WORD);
            decrement_cur_stk(G_STK_INTG_WSIZE);
            strcpy (msg2, "g_index_indirect");
            index = g_index_addr_mode (sym, n);
            break;

        case (T_PSX_I): 
/* PSX_I pops the integer index and pushes a value n big */
            cur_stk += lwalign(n) / sizeof(WORD);
            decrement_cur_stk(G_STK_INTG_WSIZE);
            strcpy (msg2, "g_index_indirect");
            index = g_index_indirect (sym, n);
            break;
              
/* INC and DEC operators do not affect the current stack */
        case (T_INC):
        case (T_DEC):
            strcpy (msg2, "g_index_addr_data");
            index = g_index_addr_data (sym);
            break;


/*
Type convert operands remove operand of one type and put in place an operand of another
type so the net result is the difference between the two types (can be positive or negative)
*/        
        case (T_TCS):
            size = g_stk_word_size(ST_SHORT);
            goto type_convert;
        case (T_TCW):         
            size = g_stk_word_size(ST_WORD);
            goto type_convert;
        case (T_TCI):                   
            size = g_stk_word_size(ST_INTEGER);
            goto type_convert;
        case (T_TCU):         
            size = g_stk_word_size(ST_LWORD);
            goto type_convert;
        case (T_TCF):         
            size = g_stk_word_size(ST_FLOAT);
            goto type_convert;
        case (T_TCIR):                                    
            size = g_stk_word_size(ST_INTEGER);
            goto type_convert;
        case (T_TCD):            
            size = g_stk_word_size(ST_DOUBLE);

type_convert:                 
            cur_stk += size;
            decrement_cur_stk(lwalign(n) / sizeof(WORD));
            strcpy (msg2, "g_index_data_type");
            index = g_index_data_type (t_def);
            break;

        case (T_QUE):
/* Queue add their operands to the BGC queue */
            strcpy (msg2, "g_index_addr_mode");
            index = g_index_addr_mode (sym, n);
            if (is_multisite_type(sym->typ.base_typ))
                index += max_index/2;  // 2nd half of table
            break;                                  
       
        case (T_QUE_I):
/* Queue add their operands to the BGC queue */
            strcpy (msg2, "g_index_addr_mode");
            index = g_index_indirect (sym, n);
            if (is_multisite_type(sym->typ.base_typ))
                index += max_index/2;  // 2nd half of table
            break;                                  

        default:
            sprintf (msg1, "Illegal make instruction (type): %d",(int) type);
            g_panic (msg1);
            return (0);
        }

    /* If the current stack is greater than the reported stack use then increase 
     * the stack use of this statement 
     */
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    /* make sure calculated index is within the bounds of the
     * opcode array.
     */            
    if ((index >= 0) && (index <= max_index))
        {
        instr = (LWORD)addr[index];
        return (instr);
        }
    else
        {
        sprintf (msg1, "Illegal index: %d (%s)", index, msg2);
        g_panic (msg1);
        return (0);
        }
    } /* g_make_instr */

/*-h-   COUNT   g_index_data_type (t_def)
 *      TDEF    t_def;
 *
 *  G_index_data_type will return the index into the array of opcodes
 *  for a given family according to the data type.
 */
COUNT   g_index_data_type (TDEF    t_def)
    {
    WORD    index;
    TEXT    msg[80];

    switch (simple_type(t_def.base_typ))
        {
        case ST_SHORT:    
            index = 0;
            break;

        case ST_WORD:
        case ST_PIN:    
        case ST_PIN_GROUP: 
            index = 1;
            break;

        case ST_INTEGER:  
            index = 2;
            break;

        case ST_UNSIGNED:
        case ST_OBJECT:
            index = 3;
            break;

        case ST_FLOAT:    
            index = 4;
            break;

        case ST_DOUBLE:   
            index = 5;
            break;

        case ST_STRING:   
            index = 6;
            break;

        case ST_BOOLEAN:  
            index = 7;
            break;

        default:    
            sprintf (msg, "bad data type: %lx (g_index_data_type)", t_def.base_typ);
            g_panic (msg);
            return (-1);
        }

    return (index);
    } /* g_index_data_type */

/*-h-   COUNT   g_index_addr_mode (sym)
 *      SYMBOL  *sym;
 *      LCOUNT  n;
 *
 *  G_index_addr_mode will return the index into the array of opcodes
 *  for a given family according to the addressing mode.
 */
COUNT   g_index_addr_mode (SYMBOL  *sym, LCOUNT  n)
    {
    WORD    index, offset;
    COUNT   addr_mode;
    TEXT    msg[80];

    addr_mode = g_find_addr_mode (sym->sym_class);
    if (addr_mode < 0)
        {
        sprintf (msg, "bad addressing mode: %d (g_index_addr_mode)", addr_mode);
        g_panic (msg);
        return (-1);
        }

    switch (n)
        {
        case 1:   
            offset = 0;
            break;

        case 2:
            offset = 1;
            break;

        default:
            offset = 2;
        }
    index = addr_mode * 3 + offset;  /* 3 opcodes for each addr_mode */

    return (index);
    } /* g_index_addr_mode */

/*-h-   COUNT   g_index_indirect (SYMBOL *sym, LCOUNT n)
 *
 *  G_index_indirect will return the index into the array of opcodes
 *      LCOUNT  n;
 *  for a given family according to the value of 'n'.
 */
COUNT   g_index_indirect (SYMBOL *sym,LCOUNT n)
    {
    WORD    index;
    TEXT    msg[80];

    switch (n)
        {
        case (1):   index = 0;
                    break;
        case (2):   index = 1;
                    break;
        case (4):   index = 2;
                    break;
        default:
            sprintf (msg, "Bad operand size: %ld (g_index_indirec)", n);
            g_panic (msg);
            return (-1);
        }

    // Handle tmethod reference args and conformant array args
    if (sym && (sym->sym_class == SC_TMETHOD_REFPARM || 
               (sym->sym_class == SC_TMETHOD_PARM && sym->flags & ST_CONF_ARR)))
        index += 3;

    return (index);
    } /* g_index_indirect */

/*-h-   COUNT   g_index_addr_data (sym)
 *      SYMBOL  *sym;   - symbol to check
 *
 *  G_index_addr_data will return a index for a data type for local
 *  and global according to the addressing mode and the data type.
 */
COUNT   g_index_addr_data (SYMBOL  *sym)
    {
    WORD    index, offset;
    COUNT   addr_mode;
    TEXT    msg[80];

    addr_mode = g_find_addr_mode (sym->sym_class);
    if (addr_mode < 0)
        {
        sprintf (msg, "Bad addressing mode: %d (g_index_addr_data)", addr_mode);
        g_panic (msg);
        return (-1);
        }

    switch (simple_type(sym->typ.base_typ))
        {
        case (ST_SHORT):    
            offset = 0;
            break;

        case (ST_WORD):
        case (ST_PIN):
        case (ST_PIN_GROUP):
            offset = 1;
            break;

        case (ST_INTEGER):
            offset = 2;
            break;

        case (ST_UNSIGNED):
        case (ST_OBJECT):
            offset = 3;
            break;

        case (ST_FLOAT):  
            offset = 4;
            break;

        case (ST_DOUBLE):
            offset = 5;
            break;

        default:    
            sprintf (msg, "bad data type: %lu (g_index_addr_data)", sym->typ.base_typ);
            g_panic (msg);
            return (-1);
        }

    index = addr_mode * 6 + offset;  /* 6 opcodes for each addr_mode */

    return (index);
    } /* g_index_addr_data */

/*-h-  const char    *instr_type_text (type)
 *      LWORD   type;   - type of instruction
 *
 *  instr_type_text returns a pointer to the text for the type of
 *  instruction passed in.
 */
const char    *instr_type_text (LWORD   type)
    {
    switch (type)
        {
        case (T_TRP_EOL):
            return ("TRAP: END OF LINE");
        case (T_TRP_EOP):
            return ("TRAP: END OF PROGRAM");
        case (T_TRP_MTP):
            return ("TRAP: MTP");
        case (T_TRP_STOP):
            return ("TRAP: STOP");
        case (T_TRP_HALT):
            return ("TRAP: HALT");
        case (T_TRP_BAD_STMT):
            return ("TRAP: BAD STATEMENT");
        case (T_TRP_STEP):
            return ("TRAP: STEP");
        case (T_TRP_BRKPT):
            return ("TRAP: BREAKPOINT");
        case (T_TRP_BAD_ADDR):
            return ("TRAP: BAD ADDRESS");
        case (T_TRP_BAD_IFF):
            return ("TRAP: BAD INTERFACE FUNCTION");
     

        case (T_TCS):       return ("TCS.t");
        case (T_TCW):       return ("TCW.t");
        case (T_TCI):       return ("TCI.t");
        case (T_TCU):       return ("TCU.t");
        case (T_TCF):       return ("TCF.t");
        case (T_TCD):       return ("TCD.t");
        case (T_TCIR):       return ("TCIR.t");

        case (T_BRA):       return ("BRA");
        case (T_BRT):       return ("BRT");
        case (T_BRF):       return ("BRF");
        case (T_BRT_NP):    return ("BRT_NP");
        case (T_BRF_NP):    return ("BRF_NP");

        case (T_CPY):       return ("CPYn.p");
        case (T_CPY_I):     return ("CPYn.I");

        case (T_POP):       return ("POPn.p");
        case (T_POP_I):     return ("POPn.I");
        case (T_PPX):       return ("PPXn.p");
        case (T_PPX_I):     return ("PPXn.I");
        case (T_PSH):       return ("PSHn.p");
        case (T_PSH_I):     return ("PSHn.I");
        case (T_PSX):       return ("PSXn.p");
        case (T_PSX_I):     return ("PSXn.I");

        case (T_QUE):       return ("QUEn.p");
        case (T_QUE_I):     return ("QUEn.I");
        case (T_QUE_S):     return ("QUEn.S");
        case (T_QUE_SI):    return ("QUEn.SI");

        case (T_INC):       return ("INCt.p");
        case (T_INC_I):     return ("INCt.I");
        case (T_DEC):       return ("DECt.p");
        case (T_DEC_I):     return ("DECt.I");

        case (T_ADD):       return ("ADD.t");
        case (T_SUB):       return ("SUB.t");
        case (T_MUL):       return ("MUL.t");
        case (T_DIV):       return ("DIV.t");
        case (T_MOD):       return ("MOD.t");
        case (T_NEG):       return ("NEG.t");

        case (T_AND):       return ("AND.t");
        case (T_OR):        return ("ORt.");
        case (T_XOR):       return ("XOR.t");
        case (T_NOT):       return ("NOT.t");

        case (T_EQU):       return ("EQU.t");
        case (T_NEQ):       return ("NEQ.t");
        case (T_LSS):       return ("LSS.t");
        case (T_LEQ):       return ("LEQ.t");
        case (T_GTR):       return ("GTR.t");
        case (T_GEQ):       return ("GEQ.t");

        default:            return ("Unknown instruction type.");
        }
    } /* instr_type_text */ 
 
/*-h-   INT g_make_conf_offset (num_dims, sym)
 * 
 *      INT     num_dims        - number of indices in offset 
 *      SYMBOL  *sym            - conformant array offset is from 
 * 
 *      g_make_conf_offset outputs the conformant array offset instruction. 
 *      OP_CONF_OFFSET calculates the offset from the beginning of a conformant 
 *      array given the indices into the array.  The format is: 
 * 
 *          OP_CONF_OFFSET <number of dimensions> <descriptor offset> 
 * 
 *      Each of the indices is expected to be pushed on the stack from 
 *      left to right.  The instruction clears the indices from the stack 
 *      and pushes back the offset. 
 * 
 *      It returns the size of the instruction in bytes.
 */ 
 
INT g_make_conf_offset (INT num_dims, SYMBOL *sym)
    { 
    WORD    ndim;
    COUNT   code_size = 0; 
    
    if (is_tmethod_arg(sym->sym_class))
        code_size += g_put_opcode (OP_CONF_OFFSET_T); 
    else
        code_size += g_put_opcode (OP_CONF_OFFSET); 
 
    ndim = num_dims;
    code_size += g_put_operands (1, &ndim); 
    code_size += g_put_sym_offset (sym, -conf_descriptor_size (sym->typ.dim)); 

    return (code_size);

    } 
 
/*-h-   INT g_make_conf_size (dim_num, sym)
 * 
 *      INT     num_dims        - number of indices in offset 
 *      SYMBOL  *sym            - conformant array offset is from 
 * 
 *      g_make_conf_size outputs the conformant array size instruction. 
 *      OP_CONF_SIZE calculates the size of an element in the dimension 
 *      <dim_num> (where dim_num is 1 for the first dimension and would be 
 *      0 for the entire array).  The format is:
 * 
 *          OP_CONF_SIZE dimension number> <descriptor offset> 
 * 
 *      Nothing is expected on the stack.  The size of the elements in the 
 *      <dim_num> dimension is pushed on the stack.
 * 
 *      It returns the size of the instruction in bytes.
 */ 
INT g_make_conf_size (INT dim_num, SYMBOL *sym)
    { 
    WORD dim_n;
    COUNT code_size = 0; 
    
    if (is_tmethod_arg(sym->sym_class))
        code_size += g_put_opcode (OP_CONF_SIZE_T); 
    else
        code_size += g_put_opcode (OP_CONF_SIZE); 
 
    dim_n      = dim_num;
    code_size += g_put_operands (1, &dim_n); 
 
    code_size += g_put_sym_offset (sym, -conf_descriptor_size (sym->typ.dim)); 
 
    return (code_size); 
    } 
 
/*-h-   INT g_make_cstruct_offset (sym, num_dims)
 * 
 *      SYMBOL  *sym     - cstruct offset is from 
 *      INT     num_dims - number of dimensions in offset 
 * 
 *      g_make_cstruct_offset() outputs a OP_CSTRUCT_OFFSET_T opcode, which 
 *      calculates the offset from the beginning of a cstruct array given 
 *      the array indices and the offset within the struct.  Format is:
 * 
 *           OP_CSTRUCT_OFFSET_T <num_dims> <descriptor offset> 
 * 
 *      Each array index and the offset within the struct is expected to be 
 *      pushed on the stack from left to right.  The instruction clears the 
 *      indices and offsets from the stack and pushes back the total offset. 
 * 
 *      g_make_cstruct_offset() returns the size of the instruction in bytes.
 */ 
 
INT g_make_cstruct_offset (SYMBOL *sym, INT num_dims)
    { 
    COUNT code_size = 0;
 
    if (is_tmethod_arg(sym->sym_class))
        code_size += g_put_opcode(OP_CSTRUCT_OFFSET_T); 
    else
        code_size += g_put_opcode(OP_CSTRUCT_OFFSET);
 
    WORD n = num_dims;
    code_size += g_put_operands (1, &n); 
    code_size += g_put_sym_offset(sym, -CONF_DESCR_SIZE_1D_ARRAY);

    return (code_size);
    } 
 
/*-h-   INT g_make_cfield_offset (sym, opcode, num_dims, tm_type, field_index)
 * 
 *      SYMBOL  *sym        - cstruct offset is from 
 *      INT     num_dims    - number of dimensions in offset 
 *      INT     field_index - field index (is negative: currently: -1 or -2)
 *      INT     tm_type     - type of conformant field.  Currently only TM_LIST, 
 *                            TM_PIN_LIST, and TM_STRING are implemented.
 *
 *      g_make_cfield_offset() outputs a OP_CFIELD_OFFSET_T opcode, which 
 *      calculates the offset from the beginning of a cstruct array given 
 *      the array indices and the conformant field index.  Format is:
 * 
 *      OP_CFIELD_OFFSET_T  <num_dims> <field_index> <tm_type> <descriptor offset> 
 * 
 *      Each array index and the conformant field index is expected to be 
 *      pushed on the stack from left to right.  The instruction clears the 
 *      indices and offsets from the stack and pushes back the total offset. 
 * 
 *      g_make_cfield_offset() returns the size of the instruction in bytes.
 */ 
 
INT g_make_cfield_offset(SYMBOL *sym, INT num_dims, INT tm_type, INT field_index)
    { 
    COUNT code_size = 0;
    WORD operand;
 
    if (is_tmethod_arg(sym->sym_class))
        code_size += g_put_opcode(OP_CFIELD_OFFSET_T); 
    else
        code_size += g_put_opcode(OP_CFIELD_OFFSET); 
 
    operand = (WORD)num_dims;
    code_size += g_put_operands(1, &operand );

    operand = (WORD)tm_type;
    code_size += g_put_operands(1, &operand );

    operand = (WORD)field_index;
    code_size += g_put_operands(1, &operand );

    code_size += g_put_sym_offset(sym, -CONF_DESCR_SIZE_1D_ARRAY);

    return (code_size);
    } 
 
/*-h-   INT g_make_n_elem () 
 * 
 *      G_make_n_elem outputs the slice number of elements instruction. 
 *      There are no operands to this instruction.  It expects the  
 *      lower and upper index followed by the maximum dimension on the 
 *      stack.  It pops off all three and pushes on the number of elements 
 *      in the slice.  The upper index is checked to insure that it is 
 *      greater than or equal to the lower index and less than or equal to  
 *      the maximum dimension 
 * 
 *      It returns the size of the instruction in bytes 
 */ 
INT g_make_n_elem() 
    { 
    return (g_put_opcode (OP_N_ELEM)); 
    } 
 
/*-h-   INT g_make_chk_size (size) 
 * 
 *      LCOUNT      size        - size to check for 
 * 
 *      g_make_chk_size generates the OP_CHK_SIZE instruction.  Its format 
 *      is: 
 * 
 *          OP_CHK_SIZE <size> 
 * 
 *      It compares the operand size with the size on the top of the stack. 
 *      If they are the same, it does nothing.  If they are different it 
 *      generates a fault 
 */ 
INT g_make_chk_size (LCOUNT  size)
    {
    COUNT code_size = 0;
        
    code_size      += g_put_opcode (OP_CHK_SIZE); 
    code_size      += g_put_lword (size);
    
    return (code_size);
    } 
 
/*-h-   INT g_make_save_tos (sym) 
 * 
 *      SYMBOL      *sym        - symbol to save tos addr into 
 * 
 *      g_make_save_tos generates the save_tos instruction.  Save_tos  
 *      copies the address of the current tos into the specified symbol. 
 *      The symbol must be a local  
 * 
 *          OP_SAVE_TOS <local offset>
 */ 
INT g_make_save_tos (SYMBOL *sym)
    {
    COUNT code_size = 0;
        
    code_size += g_put_opcode (OP_SAVE_TOS_L);  
    if (sym->sym_class != SC_LOCAL) 
        g_panic ("Non-local symbol in g_make_save_tos");
    code_size += g_put_sym_offset (sym, 0); 
 
    return (code_size);
    } 
 
/*-h-   INT g_make_push_tos () 
 *
 *      G_make_push_tos generates the PUSH_TOS instruction.  It pushes 
 *      the address of the current tos on the stack. 
 */ 
INT g_make_push_tos() 
    { 
    return (g_put_opcode (OP_PUSH_TOS));
    } 
 
/*-h-   INT g_make_dim_size (sym)
 * 
 *      SYMBOL  *sym            - conformant array whose upper bound is desired
 * 
 *      g_make_dim_size generates the OP_DIM_SIZE instruction.  OP_DIM_SIZE 
 *      pushes the upper bound of the dimension whose number is specified on 
 *      the stack.  The format is: 
 * 
 *          OP_DIM_SIZE <descriptor_offset>
 * 
 *      It returns the size of the instruction in bytes.
 */ 
INT g_make_dim_size (SYMBOL *sym)
    {
    COUNT code_size = 0;
    
    if (is_tmethod_arg(sym->sym_class))
        code_size += g_put_opcode (OP_DIM_SIZE_T); 
    else
        code_size += g_put_opcode (OP_DIM_SIZE); 
 
    code_size += g_put_sym_offset (sym, -conf_descriptor_size (sym->typ.dim)); 
 
    return (code_size); 
 
    } 



//######################################################################
//##                                                                  ##
//##    BACKGROUND CADENCE CODE GENERATOR ROUTINES                    ##
//##                                                                  ##
//######################################################################

/* g_make_proc_que */


EXPORT COUNT g_make_proc_que (VOID)
    {
    COUNT code_size = 0; 

    code_size += g_put_opcode(OP_PROC_QUE);
    return (code_size);
    }

EXPORT COUNT g_make_exec_que (BOOL immed)
    {
    COUNT code_size = 0;
    int   site;

    code_size += g_put_opcode (immed ? OP_EXEC_QUE_IMM : OP_EXEC_QUE);

    for (site = 1; site <= MAX_SITES; site++)
        {
        code_size += g_put_opcode (OP_EXEC_FG_QUE);
        code_size += g_put_n (site);
        }
        
    code_size += g_put_opcode (OP_TERM_FG_LOOP);
    
    return (code_size);
    }

/*-h-   COUNT   g_make_que_imm (n, data, type)
 *      LCOUNT  n;      - number of words to queue 
 *      void    *data;  - data
 *      BASE_TYPE    type;   - TDEF base_typ  type of data
 *
 *  G_make_que_imm generates code for a queue immediate instruction.  
 * .Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_que_imm (LCOUNT  n, void *data, BASE_TYP type)
    {
    COUNT   code_size = 0;
    BASE_TYP cpy_typ = type;
    COUNT base_size = g_word_size(type);
    
    if (!n)
        return (0);
          
    switch (n)
        {
        case (1):
            if (gen_debug)
                printf ("%sMaking: QUE1_N\n", indent_text (g_indent));
            code_size += g_put_opcode (OP_QUE1_N);
            code_size += g_put_operands (n, data);
            break;

        case (2):
            switch (base_size)
                {
                case G_WORD_WSIZE: /* We are pushing two WORDs */
                    if (gen_debug)
                        printf ("%sMaking: QUE2_N\n", indent_text (g_indent));
                    code_size += g_put_opcode (OP_QUE2_N);
                    break;
                    
                case G_INTG_WSIZE: /* We are pushing a INT or other 4 bytes type */
                    if (gen_debug)
                        printf ("%sMaking: QUEI_N\n", indent_text (g_indent));
                    code_size += g_put_opcode (OP_QUEI_N);
                    break;
                default:
                    fprintf(stderr, "Error: %s::%s: Invalid type (%d) and base size (%d)\n", __FILE__, __FUNCTION__, (int)type, base_size);
                    if (gen_debug)
                        printf ("%sMaking: QUE2_N\n", indent_text (g_indent));
                    code_size += g_put_opcode (OP_QUE2_N);
                }
            code_size += g_put_operands (n, data);
            break;
            
        default:
            switch (base_size)
                {
                case G_WORD_WSIZE: /* We are pushing an array of WORDS */
                    if (gen_debug)
                        printf ("%sMaking:  QUEn_N\n", indent_text (g_indent));
                    code_size += g_put_opcode (OP_QUEn_N);
                    break;
                case G_DBL_WSIZE: /* We are pushing either a DOUBLE or an array of DOUBLEs */
                    if (base_size == n) /* push 1 double */
                        {
                        if (gen_debug)
                            {
                            printf ("%sMaking: QUED_N\n", indent_text (g_indent));
                            code_size += g_put_opcode (OP_PSHD_N);
                            }
                        else /* push an array of doubles: not supported!*/
                            {
                            fprintf(stderr, "Error: %s::%s: Pushing an array of DOUBLEs not supported\n", __FILE__, __FUNCTION__);
                            if (gen_debug)
                                printf ("%sMaking: QUEn_N\n", indent_text (g_indent));
                            code_size += g_put_opcode (OP_QUEn_N);
                            }
                        }
                    break;
                default: /* Should never get here */
                    fprintf(stderr, "Error: %s::%s: Invalid type (%d) and base size (%d)\n", __FILE__, __FUNCTION__, (int)type, base_size);
                     if (gen_debug)
                        printf ("%sMaking:  QUEn_N\n", indent_text (g_indent));
                    code_size += g_put_opcode (OP_QUEn_N);
                }
            code_size += g_put_n (n);
            code_size += g_put_operands (n, data);
        }
                
    if (gen_debug)
        printf ("\n"); 
    
    return (code_size);
    } /* g_make_que_imm */           


/*-h-   COUNT   g_make_que (symbol, index_val, n) 
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to queue      
 *
 *  G_make_que generates code for a queue instruction.  Returns size 
 *  of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_que (SYMBOL  *sym, LCOUNT  index_val, LCOUNT n)
    {
    LWORD   instr;
    COUNT   code_size = 0;
    LCOUNT  site_size;

    if (gen_debug)
        printf ("%sMaking: QUEn.p\n", indent_text (g_indent));

    instr = g_make_instr (T_QUE, RA_QUE, sizeof(RA_QUE)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n == 2))
        {/* do nothing */}
    else
        {
        code_size += g_put_n (n);
        }

    if (is_multisite_type(sym->typ.base_typ))
        {
        site_size = sym->typ.dim->size;
        code_size += g_put_n (site_size);
        }
    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_que */

/*-h-   COUNT   g_make_que_ind (symbol, index_val, n) 
 *      SYMBOL  *sym        - symbol to move
 *      LCOUNT  index_val   - value of constant array index
 *      LCOUNT  n           - number of words to queue      
 *
 *  G_make_que_ind generates code for a queue indirect instruction.
 *  Returns size of instruction generated in BYTEs.
 */  
EXPORT  COUNT   g_make_que_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n)
    {
    LWORD   instr;
    COUNT   code_size = 0;
                     
    if (gen_debug)
        printf ("%sMaking: QUEn.I\n", indent_text (g_indent));

    instr = g_make_instr (T_QUE_I, RA_QUE_I, sizeof(RA_QUE_I)/sizeof(WORD), sym, n, null_t_def);

    code_size += g_put_opcode (instr);

    if ((n == 1) || (n == 2))
        { /* do nothing */ }
    else
        {
        code_size += g_put_n (n);
        }

    code_size += g_put_sym_offset (sym, index_val);

    if (gen_debug) 
        printf ("\n");

    return (code_size);
    } /* g_make_que_ind */



EXPORT COUNT g_make_que_s_arg(COUNT wsize)
    {
    COUNT code_size = 0; 

    if (wsize == 1)
        code_size += g_put_opcode (OP_QUE1_S_ARG);

    else if (wsize == 2)
        code_size += g_put_opcode (OP_QUE2_S_ARG);

    else if (wsize == 4)
        code_size += g_put_opcode (OP_QUE4_S_ARG);

    else
        {
        code_size += g_put_opcode (OP_QUEn_S_ARG);
        code_size += g_put_n (wsize);
        }
    return (code_size);
    }

EXPORT COUNT g_make_que_ms_s_arg (COUNT wsize)
    {
    COUNT code_size = 0;
    COUNT ssize = wsize/MAX_SITES;
    
    code_size += g_put_opcode (OP_QUEn_MS_SI_ARG);
    code_size += g_put_n (wsize);  // Size in words
    code_size += g_put_n (ssize * sizeof(WORD));  // Size in bytes

    return (code_size);
    }

// ######  NO LONGER NEEDED  #############  Spares for patching
EXPORT COUNT g_make_que_conf_s_arg()
    {
    COUNT code_size = 0;
    return (code_size);
    }

// ######  NO LONGER NEEDED  #############  Spares for patching
EXPORT COUNT g_make_que_ms_conf_s_arg ()
    {
    COUNT code_size = 0;
    return (code_size);
    }

EXPORT COUNT g_make_que_si_arg(COUNT wsize)
    {
    COUNT code_size = 0; 

    if (wsize == 2)
        code_size += g_put_opcode (OP_QUE1_SI_ARG);

    else if (wsize == 4)
        code_size += g_put_opcode (OP_QUE2_SI_ARG);

    else if (wsize == 8)
        code_size += g_put_opcode (OP_QUE4_SI_ARG);

    else
        {
        code_size += g_put_opcode (OP_QUEn_SI_ARG);
        code_size += g_put_n (wsize);
        }
    return (code_size);
    }


/*-h-   COUNT   g_queue_simple (symbol, index_on_stack, index_val, wd_size)
 *      SYMBOL  *sym            - simple to queue
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *      LCOUNT  wd_size       - word_size of variable being queued.
 *                                If wd_size == 0, call g_word_size() to get
 *                                word size of variable.
 *
 *  G_queue_simple generates the code to queue a non-array, non-string
 *  variable on the command queue.  Returns the size of the code generated in
 *  BYTEs.
 */

COUNT g_queue_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size)
    {
    BOOL    by_ref;
    COUNT   code_size;

    if (gen_debug)
        printf ("%sQueueing a simple\n", indent_text (g_indent++));

    if (wd_size == 0)
        wd_size = g_word_size(sym->typ.base_typ);

    code_size = 0;
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        if (!index_on_stack) 
            code_size += g_make_que (sym, index_val, wd_size);
//         else
//             code_size += g_make_quex (sym, index_val, wd_size); 
        } 

//     else    /* by_ref */
//         {
//         if (index_on_stack) 
//             code_size += g_make_quex_ind (sym, index_val, wd_size);
//         else
//             {
//             if (index_val == 0)
//                 code_size += g_make_que_ind (sym, index_val, wd_size);
//             else
//                 {
//                 code_size += g_make_que_imm (G_INTG_WSIZE, &index_val, ST_INTEGER);
//                 code_size += g_make_quex_ind (sym, 0, wd_size);
//                 }
//             } 
//         } 

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_queue_simple */
 
/*-h-   COUNT   g_queue_simple_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - simple to queue reference for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_queue_simple generates the code to queue a non-array, non-string
 *  variable by reference on the queue.  Returns the size of the code 
 *  generated in BYTEs.
 */

COUNT   g_queue_simple_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)
    {     
    COUNT code_size;

    if (gen_debug)
        printf ("%sQueueing a simple by reference\n", indent_text (g_indent++));
                   
    code_size = g_queue_sym_ref (sym, index_on_stack, index_val);

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_queue_simple_ref */

/*-h-   COUNT   g_queue_sym_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - symbol to queue offset of array index for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_queue_sym_ref generates the code to queue the reference to symbol
 *  on the stack.  Returns the size of the code generated in BYTEs.
 */

COUNT   g_queue_sym_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)
    {
    BOOL    by_ref;
    COUNT   code_size; 
    TDEF    tdef;

    code_size       = 0;
    tdef.dim        = (DIM_LIST *)NULL;
    tdef.base_typ   = ST_INTEGER; 
    by_ref          = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        code_size += g_make_pea (sym, index_val);  

        if (index_on_stack)  /******  SHOULDN"T EVER GET HERE  */
            code_size  += g_make_mathbool_op (T_ADD, tdef); 
        }
    else    /* by_ref */
        {
        if (!index_on_stack && (index_val == 0)) 
            code_size += g_make_que (sym, index_val, G_INTG_WSIZE);

        else    /* index_on_stack (or need one) */
            { 
            if (!index_on_stack)
                code_size += g_make_que_imm (G_INTG_WSIZE, &index_val, ST_INTEGER);

            code_size  += g_make_que (sym, 0, 2);
            code_size  += g_make_mathbool_op (T_ADD, tdef);
            } 
        }
    return (code_size);
    } /* g_queue_sym_ref */ 
 

/*-h-  COUNT g_make_que_copy_op (LWORD opcode, LWORD *len) 
 *     LWORD  opcode  - opcode
 *     LWORD  *len    - list length
 *
 *   Generates code for copying something off stack.
 *   Currently used for lists, sets, and strings.
 */  

EXPORT COUNT g_make_que_copy_op (LWORD opcode, LWORD *len) 
    {
    COUNT code_size = 0;
    code_size += g_put_opcode (opcode);
    code_size += g_put_operands (G_INTG_WSIZE, len);
    return code_size;
    }


//######################################################################
//##                                                                  ##
//##            END OF BACKGROUND CADENCE QUEUE OPERATORS             ##
//##                                                                  ##
//######################################################################
