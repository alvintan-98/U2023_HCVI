/* CAD_DP_ASM.CXX
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 * 
 *  02-10-22    son     Alignment project: removed cpm_dpm_map()
 *  96-05-17    Ken     Added the srccont microcode to the VMS20
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  02-15-94    Leo     Changed include of patrn.h to include of patrn_defs.h
 *  01-24-92    Ken     Deleted Get_hex_pattern
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <setjmp.h> 
#include <ctype.h>

#include "include/sts.hxx"
#include "include/util.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/globals.h"
#include "include/dseg.h"
#include "include/dp_pattern.h"
#include "include/ltx2_error.h"
#include "include/ptrlist.h"
#include "include/patrn_defs.h"

#include "include/statement.h"
#include "include/dp_asm.h"  
#include "include/dsp_functions.h"

#include "include/subs.h" 
#include "include/expr.h"
#include "include/bif.h"
#include "include/heap.h"
#include "include/tsc_subs.h"
#include "include/panic.h" 
#include "include/t_stmts_util.h" 

DSP_MICROCODE initial_dsp =
    {
    /* cpm_data_word                            */      0,
    /* cpy_sel                                  */      CPY_NOP,
    /* mea_tgen_en                              */      0,
    /* mea_tgen_start                           */      0,
    /* src_tgen_en                              */      0,
    /* src_tgen_start                           */      0,
    /* start_meas                               */      0,
    /* cpm_serial_clk                           */      0,
    /* cpm_serial_data                          */      0,
    /* cpm_serial_sel                           */      0,
    /* src_fifo_out                             */      0,
    /* src_fifo_ld                              */      0,
    /* src_tgen_clk                             */      0,
    /* src_tgen_adr                             */      0,
    /* src_adr_load                             */      0,
    /* dsp_input_offset                         */      0,
    };

PRIVATE DEF_TAB dspcode_tab[] = { 
    {"\04meas",    DP_OP_DIGMEAS},
    {"\05srcsp",   DP_OP_SYNSP},
    {"\05srcst",   DP_OP_SYNST},
    {"\06dspcmd",  DP_OP_DSPCMD},
    {"\06jtrinc",  DP_OP_JTRINC},
    {"\06jtrlda",  DP_OP_JTRLDA},
    {"\06jtrsta",  DP_OP_JTRSTA},
    {"\06meassp",  DP_OP_DIGSP},
    {"\06measst",  DP_OP_DIGST},  
    {"\06srcffl",  DP_OP_SYNFFL},
    {"\06srcffp",  DP_OP_SYNFFP},
    {"\06srclda",  DP_OP_SYNLDA},
    {"\06srcmsk",  DP_OP_SYNMSK},
    {"\06srcsd0",  DP_OP_SDATA0},
    {"\06srcsd1",  DP_OP_SDATA1},
    {"\06srcsdc",  DP_OP_SYNSDC},
    {"\06srcsds",  DP_OP_SYNSDS},
    {"\06srcsta",  DP_OP_SYNSTA},
    {"\07meascnt", DP_OP_DIGCNT},
    {"\07measdiv", DP_OP_DIGDIV},
    {"\07meassta", DP_OP_DIGSTA},
    {"\07srccont", DP_OP_SRCCONT},
    {"\07srcshft", DP_OP_SHIFT},
    }; 

#define NDSPCODE (sizeof (dspcode_tab) / sizeof (DEF_TAB))


/*-h-   BOOL get_dsp_microcode(microcode, conflict, pattern)
 *                                  
 *      DSP_MICROCODE *microcode;   - pointer to microcode field to fill
 *      STMT    *s;                 - statement pointer          
 *      COUNT   dsp_no;             - VMS20 number 
 *      WORD    *conflict           - Flags for controlling multiple type 1 etc
 *      BOOL    pattern             - True if pattern instr, Cadence otherwise
 *
 *      Parses the ucode from a dsp control vector or Cadence 'execute...' instr
 *
 * NOTE:     
 *      10/22/91    JHP     Moved into cad_dp_asm.cxx because it is still used in the 
 *                          new pattern compiler (from cadence calls only)
 *      01/23/91    Ken     Modified to parse Cadence different from patterns
 *      12/05/90    Ken     Split the microcode parsing from the dsp functions
 *      07/11/89    SMH     Took goto out of DP_OP_DIGCNT aand DP_OP_DIGDIV opcodes
 *                          replaaced with current code to adjust the CPM data field.
 *      04/24/89    JTM     Added pattern number and DSP # to DSP input symbol in 
 *                          get_dsp_ccode
 *      03/10/89    JTM     Added dsp function call input block building functionality
 *      03/09/89    JTM     Changed the parameter list
 *      29-Dec-88   JTM     Fixed structure member usage to standard.
 *      06-AUG-88   Created a real routine to parse dsp microcode
 */

BOOL  get_dsp_microcode(DSP_MICROCODE *microcode, WORD *conflict, BOOL pattern) 
    {
    LEX_VAL      t;
    LEX_VAL      ccode;
    E_TERM      *term;  
    COUNT       pos;    

    if (!pattern)
        *microcode = initial_dsp;
  
    do  /* Collect all the microcode, stop when there is no comma and return NO, or
           when the ident is not microcode, and return YES  */
        {
        if ((t = get_tok()) == L_IDENT)
            {
            if ((ccode = scntab (dspcode_tab, NDSPCODE, curval.vals.id, strlen(curval.vals.id))))
                {
                switch (ccode)
                    {
                    case DP_OP_SYNSTA:
                        microcode->cpy_sel = CPY_SYNSTA;
load_cpm_data_word: 
                        if (*conflict & TYPE1_CONFLICT)
                            p_error(BAD_VCTR_FMT,"multiple type 1 dsp microcode instructions");
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_expr(word_typ, DEFAULT_TC);
                        if (term->e_type != L_ICON)
                            p_error ( BAD_CONST, pos);
                        microcode->cpm_data_word = term->value.vals.val;
                        break;
    
                    case DP_OP_SYNMSK:                                  
                        microcode->cpy_sel = CPY_SYNMSK;
                        goto load_cpm_data_word;
    
                    case DP_OP_JTRSTA:
                        microcode->cpy_sel = CPY_JTRSTA;
                        goto load_cpm_data_word;
    
                    case DP_OP_DIGSTA:
                        microcode->cpy_sel = CPY_DIGSTA;
                        goto load_cpm_data_word;
    
                    case DP_OP_DIGCNT:
                        microcode->cpy_sel = CPY_DIGCNT;
                        if (*conflict & TYPE1_CONFLICT)
                            p_error(BAD_VCTR_FMT,"multiple type 1 dsp microcode instructions");
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_expr(word_typ, DEFAULT_TC);
                        if (term->e_type != L_ICON)
                            p_error ( BAD_CONST, pos);
                        microcode->cpm_data_word = 1 - term->value.vals.val;
                        break;
    
                    case DP_OP_DIGDIV:
                        microcode->cpy_sel = CPY_DIGDIV;
                        if (*conflict & TYPE1_CONFLICT)
                            p_error(BAD_VCTR_FMT,"multiple type 1 dsp microcode instructions");
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_expr(word_typ, DEFAULT_TC);
                        if (term->e_type != L_ICON)
                            p_error ( BAD_CONST, pos);
                        microcode->cpm_data_word = 1 - term->value.vals.val;
                        break;
    
                    case DP_OP_DSPCMD:
                        microcode->cpy_sel = CPY_DSPCMD;
                        goto load_cpm_data_word;
    
                    case DP_OP_SYNLDA:
                        microcode->src_adr_load = YES;
                        break;                        
    
                    case DP_OP_SYNSDS:
                        if (*conflict & SYN_CONFLICT)
                            p_error(BAD_VCTR_FMT,"The SYNSDS and SYNSDC opcodes are mutually exclusive");
                        *conflict |= SYN_CONFLICT;
                        microcode->cpm_serial_sel = YES;
                        break;
    
                    case DP_OP_SYNSDC:                 
                        if (*conflict & SYN_CONFLICT)
                            p_error(BAD_VCTR_FMT,"The SYNSDS and SYNSDC opcodes are mutually exclusive");
                        *conflict |= SYN_CONFLICT;
                        microcode->cpm_serial_sel = NO;
                        break;
    
                    case DP_OP_SYNST: 
                        if (microcode->src_tgen_en)
                            p_error(BAD_VCTR_FMT,"the SRCST and SRCSP opcodes are mutually exclusive");
                        microcode->src_tgen_en = YES;
                        microcode->src_tgen_start = YES;
                        if (pattern)
                            {
                            microcode->src_adr_load = YES;
                            microcode->src_tgen_adr = YES;
                            microcode->src_tgen_clk = YES;
                            }
                        break;  
     
                    case DP_OP_SRCCONT: 
                        if (microcode->src_tgen_en)
                            p_error(BAD_VCTR_FMT,"the SRCCONT and SRCSP opcodes are mutually exclusive");
                        microcode->src_tgen_en = YES;
                        microcode->src_tgen_start = YES;
                        if (pattern)
                            {
                            microcode->src_tgen_adr = YES;
                            microcode->src_tgen_clk = YES;
                            }
                        break;  
    
                    case DP_OP_SYNSP: 
                        if (microcode->src_tgen_en)
                            p_error(BAD_VCTR_FMT,"the SYNST and SYNSP opcodes are mutually exclusive");
                        microcode->src_tgen_en = YES;
                        microcode->src_tgen_start = NO;
                        break;
              
                    case DP_OP_SYNFFL:
                        microcode->src_fifo_ld = YES;
                        break;
              
                    case DP_OP_SYNFFP:
                        microcode->src_fifo_out = YES;
                        break;
    
                    case DP_OP_SDATA0:
                        if (*conflict & SDATA_CONFLICT)
                            p_error(BAD_VCTR_FMT,"the SDATA0 and SDATA1 instructions are mutually exclusive");
                        *conflict |= SDATA_CONFLICT;
                        microcode->cpm_serial_data = NO;
                        break;
    
                    case DP_OP_SDATA1:  
                        if (*conflict & SDATA_CONFLICT)
                            p_error(BAD_VCTR_FMT,"the SDATA0 and SDATA1 instructions are mutually exclusive");
                        *conflict |= SDATA_CONFLICT;
                        microcode->cpm_serial_data = YES;
                        break;                           
    
                    case DP_OP_JTRINC:
                        microcode->src_tgen_clk = YES;
                        break;
    
                    case DP_OP_DIGST: 
                        if (microcode->mea_tgen_en)
                            p_error(BAD_VCTR_FMT,"the DIGST and DIGSP opcodes are mutually exclusive");
                        microcode->mea_tgen_en = YES;
                        microcode->mea_tgen_start = YES;
                        break;
    
                    case DP_OP_DIGSP: 
                        if (microcode->mea_tgen_en)
                            p_error(BAD_VCTR_FMT,"the DIGST and DIGSP opcodes are mutually exclusive");
                        microcode->mea_tgen_en = YES;
                        microcode->mea_tgen_start = NO;
                        break;
                                       
                    case DP_OP_DIGMEAS:
                        microcode->start_meas = YES;
                        break;
                        
                    case DP_OP_SHIFT:
                        microcode->cpm_serial_clk = YES;
                        break;
                                 
                    case DP_OP_JTRLDA:
                        microcode->src_tgen_adr = YES;
                        break;
    
                    default:
                        p_error (BAD_VCTR_FMT,"unrecognized opcode" );
                        break;
    
                    } /* end of switch statement */
                }
            else /* token was not ucode */
                {
                back_tok(t);
                return (YES);
                } 
            }   
        else
            {
            back_tok(t);
            return (YES);
            }
        }while (found (O_COMMA));
    return (NO);
    }   

/*-h-   E_TERM  *cpm_dpm_map( sym, name, pos )
 *
 *  SYMBOL  *sym;
 *  TEXT    *name;
 *  LCOUNT  pos;
 *
 *  Generates a call to the built in function that maps labels for the given symbol
 *
 *  Revision History:
 *      04/28/89    JTM     Created a routine to map CPM and DPM labels
 */
/*
ALIGNMENT PROJECT: take out *cpm_dpm_map()
*/
/*
E_TERM  *cpm_dpm_map(SYMBOL  *sym, TEXT  *, LCOUNT  pos)
    {                           
    IMPORT (func_tab) PARM          p_pmgr_dp_cpm_map[];

    E_TERM   *igen;

    if (!sym->label)
        panic("Label must have valid label component");
    if (found(O_LBRACK))
        {      
        igen = get_expr(int_typ, DEFAULT_TC);
        igen = cast_expression( integer_typ, igen, CAST_NUMERIC);
        need(O_RBRACK);
        }              
    else
        igen = fill_int_expr(ST_INTEGER, -1 );
    
    return( fill_func_call( sym->label->cpm ? F_PMGR_DP_CPM_MAP : F_PMGR_DP_DPM_MAP, 
            p_pmgr_dp_cpm_map, ST_LWORD, (COUNT)pos, 3,
            igen, fill_int_expr( ST_LWORD, sym->label->pattern_number ),
            fill_int_expr( ST_LWORD, sym->label->label_number ) ) );
        
    }
 */

