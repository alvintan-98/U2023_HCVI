/*                  
 *  gdmp_lib.c -- Routines used by the batch dissassembler for 
 *                non-instruction related parts of the batch
 *                Virtual Testplan Image.
 *
 *  This source file is the property of LTX Corporation.
 *             Copyright 1984-1991, LTX Corporation
 *
 *  REVISION HISTORY  : most recent first
 *
 *  02-06-11    ming    ALIGNMENT project: Changed DINIT terminator from WORD to
 *                         LWORD.
 *  02-04-25    ming    ALIGNMENT project: Removed VX40 patterns and MODEvs
 *                         related stuff.
 *  02-04-11    phud    Added CAST_OK to several pointer conversions.
 *  02-24-95    jhp     changed dump_drec to format the output over multiple
 *                      lines rather than simply spewing even the longest
 *                      records out onto one line.
 *  01-25-95    jhp     changed gdmp_dlog() to format the dlog table rather
 *                      than simply printing it out in hex.  This has the happy
 *                      side effect of no longer printing out uninitialized parts
 *                      of the table.  Added the diff_output boolean switch
 *                      that prints out standard items for things that will be
 *                      always be different when comparing vti files (such as the
 *                      date and time).  This switch is used when testing the
 *                      compiler by comparing vti files to other versions.
 *  08-23-94    Ken     Changed printf to debug_pf in certain other cases
 *  27-Jun-94   alb     changed printf to debug_pf in certain cases,
 *  09/16/92    jfs     Added OP_TRP_EOL to gdmp_single ().
 *  11-feb-92   FLB     Changed routine dump_dinit to ensure the correct address is
 *                          passed to dump_doffset for all compilers, "&dinit->data"
 *                          changed to "&(dinit->data[0])".
 *                          Made similar change to routine dump_r_drec.
 *                      Changed routine dump_doffset back to passing address doff->data
 *                          rather than moving doff->data into an LWORD and passing
 *                          the address of the local LWORD.
 *  21-may-90   JHP     added OP_N_ELEM, OP_CONF_OFFSET, OP_CONF_SIZE
 *  13-may-88   NDG     Add OP_TCDIR, OP_TCFIR
 */

#include <stdio.h>       
#include <string.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/tp.h"
#include "include/dseg.h" 
#include "include/bif.h"
#include "include/gen_opcodes.h"
#include "include/bomb.h"
#include "include/dump_rtns.h"
#include "include/cedsubs.h"
#include "include/gdmp_lib.h"
#include "include/align.hxx"
#include "include/mem_strm.hxx"
#include "include/dlog_file.h"
#include "include/tc_tmethod.h"
#include "include/gen_instr.h"

EXPORT BOOL diff_output = NO;   /* printouts should exclude values that
                                   are known to be variable between
                                   releases so that output can be diffed */
EXPORT BOOL eol_blank_line = NO;  /* If YES, prints a blank line after TRP_EOL */


/*-h- LCOUNT gdmp_code (addr, size, pc_arg, print_pc) 

 *      WORD    *addr       - points to beginning address of code.
 *      LCOUNT  size        - BYTE size of code segment to disassemble
 *      LCOUNT  pc_arg      - starting program counter.  
 *      BOOL    print_pc    - whether or not to print the current pc
 *                            which each instruction
 *        
 *      Gdmp_code disassembles a sequence of instructions, printing
 *      out a running program counter starting at pc (if print_pc is YES).
 *      It returns the updated pc.
 */ 

LCOUNT gdmp_code (WORD *addr, LCOUNT  size, LCOUNT  pc_arg, BOOL  print_pc)
    {
    LCOUNT  isize;
                         
    while (size > 0)
        { 
        if (print_pc)           
            debug_pf ("%04X", pc_arg); 
        else
            debug_pf ("....");

        isize   = gdmp_single ((LWORD *)addr);
        pc_arg += isize;
        addr   += isize / 2;
        size   -= isize;
        }
                                       
    return (pc_arg);
    } 


/*-h- LCOUNT gdmp_single (addr)
 *
 *      WORD *addr      - points to opcode of instruction
 *
 *      Gdmp_single disassembles a single instruction, returning the
 *      length of the instruction.
 */
LCOUNT gdmp_single (LWORD *addr)
    { 
    LWORD   n;
    LWORD   i;
    LCOUNT  nxt_addr;
    WORD    bif_num, noffsets;
    WORD    *wptr;
    LWORD   *lptr;
    DOUBLE  *dptr;

    switch (*addr)
        {
        /* no operand */
        case (OP_NOP):
    
        case (OP_PSH1_0):
        case (OP_PSH2_0):
        case (OP_PSH1_1):
        case (OP_PSH2_1):
    
        case (OP_ADD_S):
        case (OP_ADD_W):
        case (OP_ADD_I):
        case (OP_ADD_U):
        case (OP_ADD_F):
        case (OP_ADD_D):
        case (OP_SUB_S):
        case (OP_SUB_W):
        case (OP_SUB_I):
        case (OP_SUB_U):
        case (OP_SUB_F):
        case (OP_SUB_D):
        case (OP_MUL_S):
        case (OP_MUL_W):
        case (OP_MUL_I):
        case (OP_MUL_U):
        case (OP_MUL_F):
        case (OP_MUL_D):
        case (OP_DIV_S):
        case (OP_DIV_W):
        case (OP_DIV_I):
        case (OP_DIV_U):
        case (OP_DIV_F):
        case (OP_DIV_D):
        case (OP_MOD_S):
        case (OP_MOD_W):
        case (OP_MOD_I):
        case (OP_MOD_U):
        case (OP_NEG_S):
        case (OP_NEG_W):
        case (OP_NEG_I):
        case (OP_NEG_U):
        case (OP_NEG_F):
        case (OP_NEG_D):
 
        case (OP_N_ELEM):
        case (OP_CHK_SIZES):
        case (OP_PUSH_TOS):
            debug_pf ("   %s", op_text (*addr));
            nxt_addr = OPCODE_SIZE;
            break;

        case (OP_EQU_S):
        case (OP_EQU_W):
        case (OP_EQU_I):
        case (OP_EQU_U):
        case (OP_EQU_F):
        case (OP_EQU_D):
        case (OP_EQU_C):
        case (OP_EQU_B):
        case (OP_NEQ_S):
        case (OP_NEQ_W):
        case (OP_NEQ_I):
        case (OP_NEQ_U):
        case (OP_NEQ_F):
        case (OP_NEQ_D):
        case (OP_NEQ_C):
        case (OP_NEQ_B):
        case (OP_LSS_S):
        case (OP_LSS_W):
        case (OP_LSS_I):
        case (OP_LSS_U):
        case (OP_LSS_F):
        case (OP_LSS_D):
        case (OP_LSS_C):
        case (OP_LEQ_S):
        case (OP_LEQ_W):
        case (OP_LEQ_I):
        case (OP_LEQ_U):
        case (OP_LEQ_F):
        case (OP_LEQ_D):
        case (OP_LEQ_C):
        case (OP_GTR_S):
        case (OP_GTR_W):
        case (OP_GTR_I):
        case (OP_GTR_U):
        case (OP_GTR_F):
        case (OP_GTR_D):
        case (OP_GTR_C):
        case (OP_GEQ_S):
        case (OP_GEQ_W):
        case (OP_GEQ_I):
        case (OP_GEQ_U):
        case (OP_GEQ_F):
        case (OP_GEQ_D):
        case (OP_GEQ_C):

        case (OP_AND_S):
        case (OP_AND_W):
        case (OP_AND_I):
        case (OP_AND_U):
        case (OP_AND_B):
        case (OP_OR_S):
        case (OP_OR_W):
        case (OP_OR_I):
        case (OP_OR_U):
        case (OP_OR_B):
        case (OP_XOR_S):
        case (OP_XOR_W):
        case (OP_XOR_I):
        case (OP_XOR_U):
        case (OP_XOR_B):
        case (OP_NOT_S):
        case (OP_NOT_W):
        case (OP_NOT_I):
        case (OP_NOT_U):
        case (OP_NOT_B):
            debug_pf ("   %s", op_text (*addr));
            nxt_addr = OPCODE_SIZE;
            break;

        case (OP_TCSW):
        case (OP_TCSI):
        case (OP_TCSU):
        case (OP_TCSF):
        case (OP_TCSD):
        case (OP_TCWS):
        case (OP_TCWI):
        case (OP_TCWU):
        case (OP_TCWF):
        case (OP_TCWD):
        case (OP_TCIS):
        case (OP_TCIW):
        case (OP_TCIU):
        case (OP_TCIF):
        case (OP_TCID):
        case (OP_TCUS):
        case (OP_TCUW):
        case (OP_TCUI):
        case (OP_TCUF):
        case (OP_TCUD):
        case (OP_TCFS):
        case (OP_TCFW):
        case (OP_TCFI):
        case (OP_TCFU):
        case (OP_TCFD):
        case (OP_TCDS):
        case (OP_TCDW):
        case (OP_TCDI):
        case (OP_TCDU):
        case (OP_TCDF):   
        case (OP_TCBS):
        case (OP_TCBW):
        case (OP_TCBU):
        case (OP_TCBI):
        case (OP_TCBF):
        case (OP_TCBD):
        case (OP_TCFIR):   
        case (OP_TCDIR):   
     
        case (OP_POP_C):
        case (OP_ADD_C):

        case (OP_RET_ARR): 
        case (OP_RET_STR): 
        case (OP_RET_LIST): 
        case (OP_RET_SET):
        case (OP_MTP_CLL):

	case (OP_PROC_QUE):
	case (OP_EXEC_QUE):
	case (OP_EXEC_QUE_IMM): 
	case (OP_QUE1_S):
	case (OP_QUE2_S):
	case (OP_QUE4_S):
	case (OP_QUE1_S_ARG):
	case (OP_QUE2_S_ARG):
	case (OP_QUE4_S_ARG):
	case (OP_QUE1_SI_ARG):
	case (OP_QUE2_SI_ARG):
	case (OP_QUE4_SI_ARG):
	case (OP_QUE_CONF):
	case (OP_QUE_MS_CONF):
	case (OP_QUE_CONF_EA_S):
	case (OP_QUE_MS_CONF_EA_S):
	case (OP_QUE_EA_S):
	case (OP_QUE_LIST_EA_S):
	case (OP_QUE_SET_EA_S):
	case (OP_TERM_FG_LOOP):
            debug_pf ("   %s", op_text (*addr));
            nxt_addr = OPCODE_SIZE;
            break;

        /* no operand - TRAPS */
        case (OP_TRP_EOP):
        case (OP_TRP_EOL):
        case (OP_TRP_BAD_STMT):
        case (OP_TRP_STEP):
        case (OP_TRP_BRKPT):
        case (OP_TRP_BAD_ADDR):
        case (OP_TRP_BAD_IFF):
        case (OP_TRP_MTP):
        case (OP_TRP_STOP):
        case (OP_TRP_HALT):
        case (OP_TRP_NO_RETURN):
            debug_pf ("   %s", op_text (*addr));
            if (eol_blank_line && *addr == OP_TRP_EOL)
                debug_pf ("\n");
            nxt_addr = OPCODE_SIZE;
            break;

        /* one operand (one word) */
        case (OP_CLL):
        case (OP_PSH1_N):
        case (OP_XPT):
        case (OP_XBD):
        case (OP_WOC):
        case (OP_WO):
	case (OP_QUEn_S):
	case (OP_QUEn_S_ARG):
	case (OP_QUEn_SI_ARG):
	case (OP_QUE1_N):
	case (OP_QUE1_N_ARG):
            debug_pf ("   %-15s %04X", op_text (*addr), gdmp_get_one_word ((WORD *)(addr + 1)));
            nxt_addr =  OPCODE_SIZE + sizeof(LWORD);
            break;

        /* two word operands */
        case (OP_PSH2_N):
	case (OP_QUE2_N):
	case (OP_QUE2_N_ARG):
            debug_pf ("   %-15s %04X %04X", op_text (*addr), gdmp_get_one_word ((WORD *)addr + 2), gdmp_get_one_word ((WORD *)addr + 3));
            nxt_addr = OPCODE_SIZE + (2 * sizeof(WORD));
            break;
            
        /* one operand (offset) */
        case (OP_BRA):
        case (OP_BRT):
        case (OP_BRF):
        case (OP_BRT_NP):
        case (OP_BRF_NP):

        case (OP_CPY1_L):
        case (OP_CPY2_L):
        case (OP_CPY4_L):
        case (OP_CPY1_G):
        case (OP_CPY2_G):
        case (OP_CPY4_G):
        case (OP_CPY1_T):
        case (OP_CPY2_T):
        case (OP_CPY4_T):
        case (OP_CPY1_I):
        case (OP_CPY2_I):
        case (OP_CPY4_I):
        case (OP_CPY1_I_T):
        case (OP_CPY2_I_T):
        case (OP_CPY4_I_T):

        case (OP_POP1_L):
        case (OP_POP2_L):
        case (OP_POP4_L):
        case (OP_POP1_G):
        case (OP_POP2_G):
        case (OP_POP4_G):
        case (OP_POP1_T):
        case (OP_POP2_T):
        case (OP_POP4_T):
        case (OP_POP1_I):
        case (OP_POP2_I):
        case (OP_POP4_I):
        case (OP_POP1_I_T):
        case (OP_POP2_I_T):
        case (OP_POP4_I_T):
        case (OP_PPX1_L):
        case (OP_PPX2_L):
        case (OP_PPX4_L):
        case (OP_PPX1_G):
        case (OP_PPX2_G):
        case (OP_PPX4_G):
        case (OP_PPX1_T):
        case (OP_PPX2_T):
        case (OP_PPX4_T):
        case (OP_PPX1_I):
        case (OP_PPX2_I):
        case (OP_PPX4_I):
        case (OP_PPX1_I_T):
        case (OP_PPX2_I_T):
        case (OP_PPX4_I_T):
        case (OP_POP2_GU):
        case (OP_POP4_GU):

        case (OP_PEA_L):
        case (OP_PEA_G):
        case (OP_PEA_T):
        case (OP_PSH1_L):
        case (OP_PSH2_L):
        case (OP_PSH1_G):
        case (OP_PSH2_G):
        case (OP_PSH1_T):
        case (OP_PSH2_T):
        case (OP_PSH1_I):
        case (OP_PSH2_I):
        case (OP_PSH1_I_T):
        case (OP_PSH2_I_T):
        case (OP_PSX1_L):
        case (OP_PSX2_L):
        case (OP_PSX1_G):
        case (OP_PSX2_G):
        case (OP_PSX1_T):
        case (OP_PSX2_T):
        case (OP_PSX1_I):
        case (OP_PSX2_I):
        case (OP_PSX1_I_T):
        case (OP_PSX2_I_T):

        case (OP_INCS_L):
        case (OP_INCW_L):
        case (OP_INCI_L):
        case (OP_INCU_L):
        case (OP_INCF_L):
        case (OP_INCD_L):
        case (OP_INCS_G):
        case (OP_INCW_G):
        case (OP_INCI_G):
        case (OP_INCU_G):
        case (OP_INCF_G):
        case (OP_INCD_G):
        case (OP_INCS_T):
        case (OP_INCW_T):
        case (OP_INCI_T):
        case (OP_INCU_T):
        case (OP_INCF_T):
        case (OP_INCD_T):
        case (OP_INCS_I):
        case (OP_INCW_I):
        case (OP_INCI_I):
        case (OP_INCU_I):
        case (OP_INCF_I):
        case (OP_INCD_I):
        case (OP_INCS_I_T):
        case (OP_INCW_I_T):
        case (OP_INCI_I_T):
        case (OP_INCU_I_T):
        case (OP_INCF_I_T):
        case (OP_INCD_I_T):
        case (OP_DECS_L):
        case (OP_DECW_L):
        case (OP_DECI_L):
        case (OP_DECU_L):
        case (OP_DECF_L):
        case (OP_DECD_L):
        case (OP_DECS_G):
        case (OP_DECW_G):
        case (OP_DECI_G):
        case (OP_DECU_G):
        case (OP_DECF_G):
        case (OP_DECD_G):
        case (OP_DECS_T):
        case (OP_DECW_T):
        case (OP_DECI_T):
        case (OP_DECU_T):
        case (OP_DECF_T):
        case (OP_DECD_T):
        case (OP_DECS_I):
        case (OP_DECW_I):
        case (OP_DECI_I):
        case (OP_DECU_I):
        case (OP_DECF_I):
        case (OP_DECD_I):
        case (OP_DECS_I_T):
        case (OP_DECW_I_T):
        case (OP_DECI_I_T):
        case (OP_DECU_I_T):
        case (OP_DECF_I_T):
        case (OP_DECD_I_T):
 
        case (OP_SAVE_TOS_L):
        case (OP_DIM_SIZE):
        case (OP_DIM_SIZE_T):

        case (OP_QUE1_L_ARG):
        case (OP_QUE2_L_ARG):
        case (OP_QUE4_L_ARG):
        case (OP_QUE1_G_ARG):
        case (OP_QUE2_G_ARG):
        case (OP_QUE4_G_ARG):
        case (OP_QUE1_I_ARG):
        case (OP_QUE2_I_ARG):
        case (OP_QUE4_I_ARG):
        case (OP_QUE1_T_ARG):
        case (OP_QUE2_T_ARG):
        case (OP_QUE4_T_ARG):

        case (OP_POPS2_GU):
        case (OP_POPS4_GU):
        case (OP_POPS1_L):
        case (OP_POPS2_L):
        case (OP_POPS4_L):
        case (OP_POPS1_G):
        case (OP_POPS2_G):
        case (OP_POPS4_G):
        case (OP_POPS1_T):
        case (OP_POPS2_T):
        case (OP_POPS4_T):
        case (OP_POPS1_I):
        case (OP_POPS2_I):
        case (OP_POPS4_I):      
        case (OP_POPS1_I_T):    
        case (OP_POPS2_I_T):    
        case (OP_POPS4_I_T):    
        case (OP_PPXS1_L):    
        case (OP_PPXS2_L):    
        case (OP_PPXS4_L):    
        case (OP_PPXS1_G):    
        case (OP_PPXS2_G):    
        case (OP_PPXS4_G):    
        case (OP_PPXS1_T):    
        case (OP_PPXS2_T):    
        case (OP_PPXS4_T):    
        case (OP_PPXS1_I):    
        case (OP_PPXS2_I):    
        case (OP_PPXS4_I):    
        case (OP_PPXS1_I_T):  
        case (OP_PPXS2_I_T):  
        case (OP_PPXS4_I_T):  
            
            debug_pf ("   %-15s <%08X>", op_text (*addr), gdmp_get_two_words ((WORD *)(addr + 1)));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD);
            break;
    
        /* one operand (lword) */
        case (OP_CLR):
        case (OP_RET_I):
        case (OP_PSHn_0):
        case (OP_CHK):
        case (OP_CHK_SIZE):
	case (OP_QUE_MS_EA_S):
	case (OP_QUE1_MS_SI_ARG):
	case (OP_QUE2_MS_SI_ARG):
	case (OP_QUE4_MS_SI_ARG):
        case (OP_EXEC_FG_QUE):
	case (OP_QUE_LIST):
	case (OP_QUE_SET):
	case (OP_QUE_STR):
	case (OP_QUE_MS_LIST):
	case (OP_QUE_MS_SET):
	case (OP_QUE_MS_STR):
	case (OP_QUE_CONF_STRUCT):
	case (OP_QUE_MS_LIST_EA_S):
	case (OP_QUE_MS_SET_EA_S):
	case (OP_QUE_NUM_EXPR):
        case (OP_SERVICE_CLL):
	case (OP_PSHI_N):
	case (OP_QUEI_N):
	case (OP_QUEI_N_ARG):
            debug_pf ("   %-15s %08X", op_text (*addr), gdmp_get_two_words ((WORD *)(addr + 1)));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD);
            break;

	/* one operand (double) */
	case (OP_PSHD_N):
	case (OP_QUED_N):
	case (OP_QUED_N_ARG):
	    debug_pf ("   %-15s %08X", op_text (*addr), gdmp_get_two_words ((WORD *)(addr + 1)));
	    debug_pf ("   %016X", gdmp_get_four_words((WORD *)(addr + 2)));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD) + sizeof(DOUBLE);
            break;

        /* n & WORD numbers */
        case (OP_PSHn_N):
        case (OP_QUEn_N):
        case (OP_QUEn_N_ARG):
            n = gdmp_get_two_words ((WORD *)(addr + 1));   /* n is number of words */
            debug_pf ("   %-15s %08X", op_text (*addr), n);
	    wptr = (WORD *)(addr + 1 + 1);  /* 1 for opcode, 1 for n_words */
            for (i = 0; i < n; i++)
                debug_pf ("  %04X", gdmp_get_one_word (wptr + i));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD) + ((LCOUNT) ((n + 1) & ~1)  * sizeof(WORD));
            break;

	/* n & LWORD numbers */
	case (OP_PSHnI_N):
	    n = gdmp_get_two_words((WORD *)(addr + 1));  /* n is number of words comprising the doubles*/
	    debug_pf ("   %-15s %08X", op_text (*addr), n);
	    lptr = (LWORD *)(addr + 1 + 1);  /* 1 for opcode, 1 for n_words */
	    n = n / (sizeof(LWORD)/sizeof(WORD));
            for (i = 0; i < n; i++)
                debug_pf ("  %08X", gdmp_get_two_words ((WORD *)(lptr + i)));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD) + ((LCOUNT) n * sizeof(LWORD));
            break;

	/* n & DOUBLE numbers */
	case (OP_PSHnD_N):
	    n = gdmp_get_two_words((WORD *)(addr + 1));  /* n is number of words comprising the doubles */
	    debug_pf ("   %-15s %08X", op_text (*addr), n);
	    dptr = (DOUBLE *)(addr + 1 + 1);  /* 1 for opcode, 1 for n_words */
	    n = n / (sizeof(DOUBLE)/sizeof(WORD));
            for (i = 0; i < n; i++)
                debug_pf ("  %016X", gdmp_get_four_words ((WORD *)(dptr + i)));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD) + ((LCOUNT) n * sizeof(DOUBLE));
            break;

        /* n & offset */
        case (OP_PSHn_L):
        case (OP_PSHn_G):
        case (OP_PSHn_T):
        case (OP_PSHn_I):
        case (OP_PSHn_I_T):
        case (OP_PSXn_L):
        case (OP_PSXn_G):
        case (OP_PSXn_T):
        case (OP_PSXn_I):
        case (OP_PSXn_I_T):
        case (OP_QUEn_L_ARG):
        case (OP_QUEn_G_ARG):
        case (OP_QUEn_I_ARG):
        case (OP_QUEn_T_ARG):
        case (OP_QUE1_MS_L_ARG):
        case (OP_QUE2_MS_L_ARG):
        case (OP_QUE4_MS_L_ARG):
        case (OP_QUE1_MS_G_ARG):
        case (OP_QUE2_MS_G_ARG):
        case (OP_QUE4_MS_G_ARG):
        case (OP_QUE1_MS_I_ARG):
        case (OP_QUE2_MS_I_ARG):
        case (OP_QUE4_MS_I_ARG):
        case (OP_QUE1_MS_T_ARG):
        case (OP_QUE2_MS_T_ARG):
        case (OP_QUE4_MS_T_ARG):
            debug_pf ("   %-15s %08X  <%08X>", op_text (*addr),
                    gdmp_get_two_words ((WORD *)(addr + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 2 * sizeof(LWORD);
            break;

        /* two operands (one word each) */
        case (OP_XCK):
        case (OP_RDD_STK):
            debug_pf ("   %-15s %04X  %04X", op_text (*addr),
                    gdmp_get_one_word ((WORD *)(addr + 1)),
                    gdmp_get_one_word ((WORD *)(addr + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 2 * sizeof(LWORD);
            break;

        /* two operands (two words each) */
	case (OP_QUEn_MS_S_ARG):
	case (OP_QUEn_MS_SI_ARG):
            debug_pf ("   %-15s %08X  %08X", op_text (*addr),
                    gdmp_get_two_words ((WORD *)(addr + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 2 * sizeof(LWORD);
            break;

        /* two operands (1 word, offset) */
        case (OP_CONF_OFFSET): 
        case (OP_CONF_OFFSET_T): 
        case (OP_CONF_SIZE):
        case (OP_CONF_SIZE_T):
        case (OP_CSTRUCT_OFFSET): 
        case (OP_CSTRUCT_OFFSET_T): 
        case (OP_XAP):
            debug_pf ("   %-15s %04X  <%08X>", op_text (*addr),
                    gdmp_get_one_word ((WORD *)(addr + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 2 * sizeof(LWORD);
            break;

        /* three operands (2 word, 2 word, offset) */
        case (OP_QUEn_MS_L_ARG):
        case (OP_QUEn_MS_G_ARG):
        case (OP_QUEn_MS_I_ARG):
        case (OP_QUEn_MS_T_ARG):
            debug_pf ("   %-15s %08X  %08X  <%08X>", op_text (*addr),
                    gdmp_get_two_words ((WORD *)(addr + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 3 * sizeof(LWORD);
            break;

        /* three operands (1 word, 1 word, 2 words */
        case (OP_RDD):
            debug_pf ("   %-15s %04X  %04X %08X", op_text (*addr),
                    gdmp_get_one_word ((WORD *)(addr + 1)),
                    gdmp_get_one_word ((WORD *)(addr + 1 + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1 + 1))
                   );
            nxt_addr = OPCODE_SIZE + 3 * sizeof(LWORD); 
            break;

        /* four operands (4 offsets) */
        case (OP_LIST_LOOP):
        case (OP_SET_LOOP):
            debug_pf ("   %-15s <%08X> %08X <%08X> <%08X> <%08X>", 
                      op_text (*addr), 
                      gdmp_get_two_words ((WORD *)(addr + 1)),
                      gdmp_get_two_words ((WORD *)(addr + 2)),
                      gdmp_get_two_words ((WORD *)(addr + 3)),
                      gdmp_get_two_words ((WORD *)(addr + 4)),
                      gdmp_get_two_words ((WORD *)(addr + 5)));
            nxt_addr = OPCODE_SIZE + 5 * sizeof(LWORD);
            break;

        /* four operands (1 word, 1 word, 1 word, 2 words (address) */
        case (OP_CFIELD_OFFSET): 
        case (OP_CFIELD_OFFSET_T): 
            debug_pf ("   %-15s %04X %04X %04X  <%08X>", op_text (*addr),
                    gdmp_get_one_word ((WORD *)(addr + 1)),
                    gdmp_get_one_word ((WORD *)(addr + 2)),
                    gdmp_get_one_word ((WORD *)(addr + 3)),
                    gdmp_get_two_words ((WORD *)(addr + 4))
                   );
            nxt_addr = OPCODE_SIZE + 3 * sizeof(LWORD) + sizeof(LWORD);
            break;

        /* variable number of operands: (1 word, 2 words, 1 word)
         * plus number of two-word operands specified in third operand.
         */
        case (OP_SAP):
            noffsets = gdmp_get_one_word ((WORD *)(addr + 1 + 1 + 1));                              
            debug_pf ("   %-15s %04X <%08X> %04X", op_text (*addr),
                    gdmp_get_one_word ((WORD *)(addr + 1)),
                    gdmp_get_two_words ((WORD *)(addr + 1 + 1)),
                    noffsets
                   );
            addr += 4;
            for (n =  0; n < noffsets; n++, addr += 1)
                debug_pf (" <%08X>", gdmp_get_two_words ((WORD *)addr));
            nxt_addr = OPCODE_SIZE + 3 * sizeof(LWORD) + (noffsets * sizeof(LWORD));
            break;

        /* buit-in-function */
        case (OP_BIF):
            bif_num = gdmp_get_one_word ((WORD *)(addr + 1));
            debug_pf ("   %-15s %s", op_text (*addr), bif_text (bif_num));
            nxt_addr = OPCODE_SIZE + sizeof(LWORD);
            break;

        default: 
            debug_pf ("**** Illegal instruction (0x%x or %d) ****", *addr, *addr);
            nxt_addr = OPCODE_SIZE;
        }
    debug_pf ("\n");

    return (nxt_addr);
    } /* gdmp_single */


/*-h-   WORD    gdmp_get_one_word (ptr)
 *      WORD    *ptr;
 *
 *  gdmp_get_one_word returns the word that ptr points to.
 */

WORD gdmp_get_one_word (WORD *ptr)
    {
    return (*ptr);
    }

/*-h-   LWORD   gdmp_get_two_words (ptr)
 *      WORD   *ptr;
 *
 *  gdmp_get_two_words returns the lword that ptr points to.
 */

LWORD gdmp_get_two_words (WORD *ptr)
    {
    LWORD lw;
    memcpy(&lw, ptr, sizeof(LWORD));
    return lw;
    }


/*-h-   DOUBLE   gdmp_get_four_words (ptr)
 *      WORD   *ptr;
 *
 *  gdmp_get_four_words returns the double that ptr points to.
 */

DOUBLE gdmp_get_four_words (WORD *ptr)
    {  
    DOUBLE d;
    memcpy(&d, ptr, sizeof(DOUBLE));
    return d;
    }

/*-h-   VOID    gdmp_di_recs(dinit)
 *      DINIT   *dinit   - pointer to DINIT records to be dumped
 *
 *  Dumps the contents of a group of data initialization records.
 */ 

EXPORT VOID gdmp_di_recs(DINIT *dinit)
    {   
    LWORD len; 
       
    if (!dinit)
        return;

    for (;;)
        {                             
        debug_pf("\n");
        dump_dinit(dinit);
        if (dinit->typ & DI_LAST)
            break;
        else 
            {
            len   = (LCOUNT) (sizeof (DINIT_H) + alignGetLong(&dinit->len));
            dinit = (CAST_OK DINIT*) ((LCOUNT) dinit + len);
            }
        }
    }


/*-h-   VOID dump_doffset (doff) 
 * 
 *      DOFFSET     *doff       - pointer to offset pair to dump
 * 
 *      Dump_offset dumps out an offset-data pair part of a
 *      data initialization record 
 */ 
 
VOID dump_doffset (DOFFSET *doff)
    {
    do
        {
        debug_pf ("%8d - ", (alignGetLong (&doff->offset) & ~(DI_LONG | DI_OFFSET))); 
        doff = (CAST_OK DOFFSET *) dump_m_drec ((CAST_OK LWORD *)&(doff->data[0]), 12);
        }
    while (* (WORD *)doff); // record terminator.
    }            


/*-h-   VOID dump_dinit (dinit) 
 * 
 *      DINIT   *dinit          - pointer to DINIT record to dump
 * 
 *      Dump_dinit dumps a data initialization record 
 */ 
 
VOID dump_dinit (DINIT *dinit)
    { 
    if (!dinit)
        return;

    debug_pf ("address =   %d, (%XH)\n", alignGetLong (&dinit->address), 
                                        alignGetLong (&dinit->address)); 
    debug_pf ("typ =       %x\n", dinit->typ);
    debug_pf ("len =       %d\n", alignGetLong (&dinit->len));
    debug_pf ("elem_type = %x\n", dinit->elem_type);
    debug_pf ("option =    %d\n", dinit->option);

    if (dinit->typ & DI_ZERO) 
        {
        debug_pf ("Zero bytes = %d\n", 
                  alignGetLong (&((CAST_OK DINIT_ZERO *) dinit->data)->size));
        }
    else
        {
        debug_pf ("data = \n");
        dump_doffset ((CAST_OK DOFFSET*)&(dinit->data[0])); 
        }
    }


/*-h-   VOID dump_dilist (list) 
 * 
 *      DI_LIST     *list       - list of DINIT records to dump
 * 
 *      Dump_dilist dumps all of the data initialization records 
 */ 
 
VOID dump_dilist (DI_LIST *list)
    { 
    DI_LIST     *di; 
 
    for (di = list; di; di = (CAST_OK DI_LIST *)(alignGetLong (&di->next))) 
        {
        dump_dinit (di->dinit); 
        printf ("\n"); 
        }
    }        

 
/*-h-   LWORD *dump_m_drec (md, indent) 
 * 
 *      LWORD       *md         - pointer to first item in a multiple  
 *                                data rec 
 *      COUNT       indent      - number of spaces to indent
 * 
 *      Dump_m_drec dumps a sequence of repeat counts or data 
 *      records.  The sequence is ended by a data record of length 
 *      zero or an offset 
 */ 
 
LWORD *dump_m_drec (LWORD *md, COUNT indent)
    { 
    BOOL    first;

    first = YES;
    FOREVER 
        {
        if (alignGetLong (md) & DI_LONG)
            if (alignGetLong (md) & DI_RC)
                {
                if (!first)
                    debug_pf ("%*s", indent, " ");
                md = dump_r_drec ((CAST_OK R_DREC*)md, indent); 
                }
            else 
                break;
        else /* must be a data record */
            if (*md) //now the length is of LWORD
                {
                if (!first)
                    debug_pf ("%*s", indent, " ");
                md = dump_drec ((CAST_OK DREC*)md, indent); 
                }
            else 
                break; // terminator for R record and whole record.
        first = NO;
        } 
    
    return (md); 
    }        


/*-h-   LWORD *dump_r_drec (rd, indent) 
 * 
 *      R_DREC      *rd         - pointer to repeat count record 
 *      COUNT       indent      - number of spaces to indent
 * 
 *      Dump_r_drec dumps out repeat count records.  It returns 
 *      a pointer to the next long word in the data initialization 
 *      record
 *      jfs - 09-19-94 - added alignGetLong function call
 */ 
 
LWORD *dump_r_drec (R_DREC  *rd, COUNT   indent)
    { 
    TEXT    header[20];
    LWORD   *data;
 
    sprintf (header, "%d of ", (int) (alignGetLong (&rd->rc) & ~(DI_RC | DI_LONG)));
    debug_pf ("%s", header);
    data = dump_m_drec ((CAST_OK LWORD *)&(rd->data[0]), indent + strlen(header));

    data++; // jump over LWORD terminator.
    return (data);
    } 
 

/*-h-   LWORD *dump_drec (drec, indent) 
 * 
 *      DREC    *drec       - pointer to data record 
 *      COUNT   indent      - number of spaces to indent 
 *
 *      Dump_drec dumps out a simple data record.  It prints 
 *      out only the actual data values in hex 
 */ 
 
LWORD *dump_drec (DREC *drec, COUNT )
    { 
    WORD    i; 
    BYTE    *data;

    for (data = (BYTE *) drec->data, i = 0; i < drec->len; i++, data++)
        {
        if ((i > 0) && ((i % 20) == 0))
            debug_pf ("\n           ");
        debug_pf ("%02x ", *data); 
        }

    debug_pf ("\n           ");
 
    for (data = (BYTE *) drec->data, i = 0; i < drec->len; i++, data++)
        {
        if ((i > 0) && ((i % 60) == 0))
            debug_pf ("\\\n           ");
        if ((*data < ' ') || (*data >= '\177'))
            debug_pf ("@");
        else
            debug_pf ("%c", *data); 
        }
    debug_pf ("\n");

    //if (drec->len & 1) 
    //  data++;
    if (drec->len & (sizeof(LWORD) - 1)) 
        data += (sizeof(LWORD) - (drec->len & (sizeof(LWORD) - 1))); 
 
    return ( (CAST_OK LWORD *) data); 
    }


/*-h-   VOID    gdmp_header (pgm_blk) 
 *
 *      PGM_BLOCK   *pb;    - pointer to program block.
 *
 *      Prints out program header.
 */

EXPORT VOID gdmp_header (PGM_BLOCK *pb)
    {
    PGMHDR *header = (PGMHDR *) (&pb->pgm_hdr[0]);

    printf ("Program Header \n\n");

    if (diff_output)
        {
        printf ("  Program created ...... <time> <date>\n");
        printf ("  LTX2 Compiler vers .... <ver>.<rev>\n");
        }
    else
        {
        printf ("  Program created  ...... %02d:%02d:%02d: %02d/%02d/%d\n",
                header->hour, header->minute, header->second, 
                header->month, header->day, header->year);
        printf ("  LTX2 Compiler vers .... %5d.%02X\n", header->version, 
                header->revision);
        }

    printf ("  VTI file version ...... %8d\n", header->vti_version);
    printf ("  VTI cpu type .......... %08X  (%s)\n", (int)header->cpu_type, header->cpu_type == SPARC_CPU ? "Sparc" : "Intel");
    printf ("  VTI flags ............. %08X\n", (int)alignGetLong (&header->vti_flags));
    printf ("  Real VTI file size .... %8d\n", (int)alignGetLong (&header->real_vti_size));
    printf ("  Program ok for batch .. %8c\n", alignGetLong(&header->no_batch)?'N':'Y');
    printf ("  Program size .......... %8d, (%XH)\n", (int)alignGetLong (&pb->pgm_size),
                                                      (unsigned int)alignGetLong (&pb->pgm_size));
    printf ("  Procedure count ....... %8d, (%XH)\n", (int)alignGetLong (&pb->proc_cnt),
                                                      (unsigned int)alignGetLong (&pb->proc_cnt));
    printf ("  Max proc. count ....... %8d, (%XH)\n", (int)alignGetLong (&pb->max_procs),
                                                      (unsigned int)alignGetLong (&pb->max_procs));
    printf ("  Data Segment size ..... %8d, (%XH)\n", (int)alignGetLong (&pb->data_size),
                                                      (unsigned int)alignGetLong (&pb->data_size));
    printf ("  Static Data Init size . %8d, (%XH)\n", (int)alignGetLong (&pb->static_disize),
                                                      (unsigned int)alignGetLong (&pb->static_disize));
    printf ("  Global Data Init size . %8d, (%XH)\n", (int)alignGetLong (&pb->global_disize),
                                                      (unsigned int)alignGetLong (&pb->global_disize));
    printf ("  RRT size .............. %8d, (%XH)\n", (int)alignGetLong (&pb->rrt_size),
                                                      (unsigned int)alignGetLong (&pb->rrt_size));
    printf ("  CLSTAB max_mod_id ..... %8d\n",        (int)alignGetLong (&pb->max_mod_id));
    printf ("  DLOG size ............. %8d, (%XH)\n", (int)alignGetLong (&pb->dlog_size), 
                                                      (unsigned int)alignGetLong (&pb->dlog_size));
    } /* gdmp_header */


/*-h-   VOID        gdmp_pcd_hdr (proc_blk)
 *      PROC_BLOCK  *pb      - pointer to procedure header to dump
 *
 *  Gdmp_pcd_hdr formats and print the contents of a PROC_BLOCK.
 *      jfs - 09-19-94 - added alignGetLong function calls
 */   

EXPORT VOID    gdmp_pcd_hdr (PROC_BLOCK *pb)
    {
    printf ("\nProcedure Header \n\n");
    printf ("  Procedure Number ...... %8d, (%XH)\n", pb->proc_num,
                                                      pb->proc_num);
    printf ("  Code offset ........... %8d, (%XH)\n", (int)alignGetLong (&pb->code_start),
                                                      (unsigned int)alignGetLong (&pb->code_start));
    printf ("  Code size ............. %8d, (%XH)\n", (int)alignGetLong (&pb->code_size),
                                                      (unsigned int)alignGetLong (&pb->code_size));
    printf ("  Local variable size ... %8d, (%XH)\n", (int)alignGetLong (&pb->local_size),
                                                      (unsigned int)alignGetLong (&pb->local_size));
    printf ("  Data Init offset ...... %8d, (%XH)\n", (int)alignGetLong (&pb->di_start),
                                                      (unsigned int)alignGetLong (&pb->di_start));
    printf ("  Data Init size ........ %8d, (%XH)\n", (int)alignGetLong (&pb->di_size),
                                                      (unsigned int)alignGetLong (&pb->di_size));
    printf ("  Total procedure size .. %8d, (%XH)\n", (int)alignGetLong (&pb->total_size),
                                                      (unsigned int)alignGetLong (&pb->total_size));
    printf ("  Maximum stack growth .. %8d, (%XH)\n", (int)alignGetLong (&pb->stack_growth),
                                                      (unsigned int)alignGetLong (&pb->stack_growth));
    } /* gdmp_pcd_hdr */


/*-h-   VOID        gdmp_proc (proc_blk, print_pc)
 *      PROC_BLOCK  *pb         - points to procedure to be disassembled.
 *      BOOL        print_pc    - whether to print running pc
 *
 *  Gdmp_proc dumps the header for a procedure, then disassembles
 *  its code, then dumps its Data Init records.
 *      jfs - 09-19-94 - added alignGetLong function calls
 */ 

EXPORT VOID        gdmp_proc (PROC_BLOCK  *pb, BOOL  print_pc)
    {
    LWORD cstart;

    gdmp_pcd_hdr (pb);
    cstart = (LWORD) pb + alignGetLong (&pb->code_start);

    printf ("\nLocal Data Initialization Records (%d bytes)\n", 
            (int)alignGetLong (&pb->di_size));
    if (pb->di_size)
        gdmp_di_recs ((CAST_OK DINIT*)(((LCOUNT) pb + (LCOUNT)alignGetLong (&pb->di_start))));

    printf ("\nCode starting at pc => (hex) %08X\n\n", 0);
    gdmp_code ((WORD*)cstart, (LCOUNT)alignGetLong (&pb->code_size), 0, print_pc);

    } /* gdmp_proc */


/*-h-   VOID    gdmp_rrt (addr, size) 
 *      WORD    *addr   -  points to resource requirements table
 *      LCOUNT  size    -  size in bytes of rrt
 *
 *  Gdmp_rrt dumps (unformatted) contents of a Resource Requirements 
 *  Table.
 */ 

VOID    gdmp_rrt (WORD    *addr, LCOUNT  size)
    {
    LCOUNT  i;                             
    WORD    *wp;

    printf ("\n\nResource Requirements Table (%d bytes)\n", (int)size);
    wp = addr;
   
    for (size /= 2, i = 0 ; size; size--, i++)
        {
        if (!(i % 8))
            printf ("\n");
        printf ("%04X ", *wp++);
        } 

    printf ("\n");
    } /* gdmp_rrt*/


/*-h-   VOID gdmp_clstab(clstab, max_mod_id) 
 *      CLSTAB_ENTRY *clstab    - points to class table
 *      LWORD        max_mod_id - maximum module id in table
 *
 *  Gdmp_clstab dumps the contents of the class table.
 */ 

void gdmp_clstab(CLSTAB_ENTRY *clstab, LWORD max_mod_id)
    {
    printf("\nClass Table (%ld classes)\n", max_mod_id);

    if (max_mod_id < 1)
        return;

    BYTE *original_masters = (BYTE *)clstab + (max_mod_id + 1) * sizeof(CLSTAB_ENTRY);
    for (int i = 1; i <= max_mod_id; i++) 
        { 
        CLASS_HDR *p = (CLASS_HDR *)(original_masters + clstab[i].master.offset);

        printf("    Class #%d (flags=%lx, size=%ld, offset=%ld):\n", 
               i, clstab[i].flags, clstab[i].size, clstab[i].master.offset);
        printf("        entry_size             =%6ld\n", p->entry_size);
        printf("        header_class_data_size =%6ld\n", p->header_class_data_size);
        printf("        all_but_args_size      =%6ld\n", p->all_but_args_size);
        printf("        ------------------------------\n");
        printf("        header_size            =%6d\n",  sizeof(CLASS_HDR));
        printf("        class_data_size        =%6ld\n", p->header_class_data_size - sizeof(CLASS_HDR));
        printf("        patch_info_size        =%6ld\n", p->all_but_args_size - p->header_class_data_size);
        printf("        ------------------------------\n");

        if (clstab[i].flags & CLASS_HAS_DINIT)
            {
            printf("        Data Initialization Records:");
            gdmp_di_recs ((CAST_OK DINIT*)(((LCOUNT) p + sizeof(CLASS_HDR))));
            }

        printf("        ------------------------------\n\n");
        }
    } 


/*-h-   VOID    gdmp_dlog (addr, size) 
 *
 *      WORD    *addr   -  points to dlog table
 *      LCOUNT  size    -  size in bytes of dlog table
 *
 *  Gdmp_dlog dumps (unformatted) contents of the dlog table
 */ 

VOID gdmp_dlog (WORD *addr, LCOUNT size)
    {
    DL_RECTYP       rectyp;
    MEM_STRM        strm;
    STS             sts;
    DL_KEY_REC      key;
    DL_FORMAT_REC_H format;
    BYTE            frec[1024];

  //Create a memory stream that contains the dlog table
    strm.write_data (addr, size, sts);
    strm.seek (0, SEEK_SET);

    printf ("\nDlog Table (%d bytes)\n\n", (int)size);
   
  //loop until there are no more records
    while (strm.read (&rectyp, sizeof (DL_RECTYP)))
        {
        if (rectyp == DLOG_KEY_REC)
            {
            strm.read_data (&key, sizeof (key), sts, YES);
            if (!sts.ok())
                {
                fprintf (stderr, "Error processing dlog key record: %s\n", sts.msg());
                return;
                }
            printf ("    key %3d - '%s'\n", key.num, key.name);
            }
        else if (rectyp == DLOG_FORMAT_REC)
            {
            strm.read_data (&format, sizeof (format), sts, YES);
            if (!sts.ok())
                {
                fprintf (stderr, "Error processing dlog format record: %s\n", sts.msg());
                return;
                }
            strm.read_data (frec, format.len, sts, YES);
            if (!sts.ok())
                {
                fprintf (stderr, "Error reading dlog format record: %s\n", sts.msg());
                return;
                }
            printf ("    fmt %3d - len %3d - ", (int)format.offset, format.len);
            dump_bytes (frec, format.len, 1024);
            }
        else // unexpected record type
            {
            printf ("Unexpected record type %d in dlog table\n", rectyp);
            return;
            }
        }

} /* gdmp_dlog */
