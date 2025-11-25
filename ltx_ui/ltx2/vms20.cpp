/* VMS20.CXX.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  96-05-17    Ken     Added the srccont microcode to the VMS20
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732             
 *  08-23-94    Leo     Add a call to set_20iblk_new in VMS20_UCODE::use.
 *  19-May-94   alb     fixed gnu warning in VMS20_UCODE::print
 *  06-15-93    alb     Add expression handling in get_ucode_instructions
 *  06-09-93    Ken     Fixed bug in VMS20_UCODE::get_ucode [measst opcode]
 *  05-11-93    Ken     Fixed bug in VMS20_UCODE::get_ucode
 *  05-05-93    alb     get_ucode_instructions: added more error exits
 *  04-15-93    Ken     Fixed bug in VMS ucode copy  CPY_SEL was not OR'd
 *  03-19-93    JHP     Changed IBLK_ENTRY to BLK_ENTRY
 *  12-11-92    Ken     Chnaged dsp_input_adr refs to cpm_data_word
 *  03-08-92    JHP     Added VMS20_UCODE::patch_dsp()
 *  01-24-92    Ken     Added patrn_defs.h to include list
 *  09-12-91    Ken     Changes in the i/o block storage
 *  08-15-91    Ken     Fixed use count for dsp functions
 *  06-30-91    JHP     Changed call to lookup_sym() to pass sts parameter
 *  06-27-91    Ken     Remeoved the use of index 0 in I/O BLK_ENTRY tables
 *  06-13-91    Ken     Added use of alloc_iblk_entry method
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-10-91    Ken     Created from cpm_vect.cxx
 *******************************************************************************
 */

 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>

#include "include/ltx2_error.h"
#include "include/cmanag.h"
#include "include/ltx_std.h"
#include "include/util.h"
#include "include/dp_pattern.h"
#include "include/globals.h"
#include "include/symbol.h"
#include "include/subs.h"
#include "include/patrn_defs.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/psym_dsp.hxx"
#include "include/wcm.hxx"
#include "include/lbl_term.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/cpm_vector.hxx"
#include "include/pat_stmt.hxx"
#include "include/sts.hxx"
#include "include/kset.hxx"
#include "include/prog_info.hxx"

IMPORT (lbl_expr)    LBL_TERM       *get_lbl_expr(STS &sts);
IMPORT (lbl_expr)    LBL_TERM       *lbl_tree( LEX_VAL ty, COUNT pos, LBL_TERM *l, LBL_TERM *r, STS &sts);
IMPORT (lbl_expr)    LBL_TERM       *fill_int_lbl_term(INT val, STS &sts);
IMPORT (pat_expr)    PSYM_CONST     *pat_get_expr(STS &sts);
IMPORT (vect_data)   VOID            get_cpm_data(CPM_VECTOR *v, VOID *&use_info, STS &sts);
IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

/*-h- PRIVATE DEF_TAB dspcode_tab[]
 */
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

/*-h-  CONSTRUCTOR VMS20_UCODE::VMS20_UCODE (const VMS20_UCODE &uc)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms20
 *      STS         &sts        - status class for errors
 * 
 *      Uses the ucode from a dsp control vector
 */

CONSTRUCTOR VMS20_UCODE::VMS20_UCODE (const VMS20_UCODE &uc)
    { 
    *(VMS20_UCODE_ENTRY *)this = *(VMS20_UCODE_ENTRY *)&uc; 
    if (uc.sym_ptr)
        sym_ptr = new PSYM_DSP(*(uc.sym_ptr));
    else
        sym_ptr = NULL;
    } 
/*-h-   BOOL VMS20_UCODE::get_ucode_instructions(WORD *conflict, BOOL pattern, STS &sts)
 *                                  
 *      WORD        *conflict   - Flags for controlling multiple type 1 etc
 *      BOOL        pattern     - True if pattern instr, Cadence otherwise
 *      STS         &sts        - status class for errors
 *
 *      Parses the ucode from a dsp control vector or Cadence 'execute...' instr
 *          Returns a YES if the microcode is followed by an identifier that is 
 *          not ucode indicating a DSP function function reference follows.  
 *          Returns NO if it detects a microcode error or the end of the ucode 
 *          field without an unidentified IDENT.
 */

BOOL VMS20_UCODE::get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts)
    {
    LEX_VAL      t;
    LEX_VAL      ccode;
    LBL_TERM      *term = NULL;  
    COUNT       pos;    

    do  /* Collect all the microcode, stop when there is no comma and return NO, or
           when the ident is not microcode, and return YES  */
        {
        if ((t = get_tok()) == L_IDENT)
            {
            if ( (ccode = scntab (dspcode_tab, NDSPCODE, curval.vals.id, strlen(curval.vals.id))) )
                {
                switch (ccode)
                    {
                    case DP_OP_SYNSTA:
                        cpy_sel = CPY_SYNSTA;
load_cpm_data_word: 
                        if (*conflict & TYPE1_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT,"multiple type 1 dsp microcode instructions.");
                            return (NO);
                            }
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_lbl_expr(sts);
                        if (!sts.ok())
                            return NO;
                        cpm_data_word = term->vms_int_val(sts);
                        if (!sts.ok())
                            return NO; 
                        if (term)
                            delete term;
                        break;
    
                    case DP_OP_SYNMSK:                                  
                        cpy_sel = CPY_SYNMSK;
                        goto load_cpm_data_word;
    
                    case DP_OP_JTRSTA:
                        cpy_sel = CPY_JTRSTA;
                        goto load_cpm_data_word;
    
                    case DP_OP_DIGSTA:
                        cpy_sel = CPY_DIGSTA;
                        goto load_cpm_data_word;
    
                    case DP_OP_DIGCNT:
                        cpy_sel = CPY_DIGCNT;
                        if (*conflict & TYPE1_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT, "multiple type 1 dsp microcode instructions.");
                            return (NO);
                            }
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_lbl_expr(sts); 
                        if (!sts.ok())
                            return NO;
                        cpm_data_word = 1 - term->vms_int_val(sts);
                        if (!sts.ok())
                            return NO;
                        if (term)
                            delete term;
                        break;
    
                    case DP_OP_DIGDIV:
                        cpy_sel = CPY_DIGDIV;
                        if (*conflict & TYPE1_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT, "multiple type 1 dsp microcode instructions.");
                            return (NO);
                            }
                        *conflict |= TYPE1_CONFLICT;
                        pos = next_pos();
                        term = get_lbl_expr(sts);
                        if (!sts.ok())
                            return NO;
                        cpm_data_word = 1 - term->vms_int_val(sts);
                        if (!sts.ok())
                            return NO;
                        if (term)
                            delete term;
                        break;
    
                    case DP_OP_DSPCMD:
                        cpy_sel = CPY_DSPCMD;
                        goto load_cpm_data_word;
    
                    case DP_OP_SYNLDA:
                        src_adr_load = YES;
                        break;                        
    
                    case DP_OP_SYNSDS:
                        if (*conflict & SYN_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT, "The SYNSDS and SYNSDC opcodes are mutually exclusive");
                            return (NO);
                            }
                        *conflict |= SYN_CONFLICT;
                        cpm_serial_sel = YES;
                        break;
    
                    case DP_OP_SYNSDC:                 
                        if (*conflict & SYN_CONFLICT)
                            printf ("ERROR: The SYNSDS and SYNSDC opcodes are mutually exclusive\n");
                        *conflict |= SYN_CONFLICT;
                        cpm_serial_sel = NO;
                        break;
    
                    case DP_OP_SYNST: 
                        if (src_tgen_en)
                            {
                            sts.error (BAD_VCTR_FMT, "The SYNST and SYNSP opcodes are mutually exclusive");
                            return (NO);
                            }
                        src_tgen_en = YES;
                        src_tgen_start = YES;
                        if (pattern)
                            {
                            src_adr_load = YES;
                            src_tgen_adr = YES;
                            src_tgen_clk = YES;
                            }
                        break;  
    
                    case DP_OP_SRCCONT: 
                        if (src_tgen_en)
                            {
                            sts.error (BAD_VCTR_FMT, "The SYNST and SYNSP opcodes are mutually exclusive");
                            return (NO);
                            }
                        src_tgen_en = YES;
                        src_tgen_start = YES;
                        if (pattern)
                            {
                            src_tgen_adr = YES;
                            src_tgen_clk = YES;
                            }
                        break;  
    
                    case DP_OP_SYNSP: 
                        if (src_tgen_en)
                            {
                            sts.error (BAD_VCTR_FMT, "The SYNST and SYNSP opcodes are mutually exclusive");
                            return (NO);
                            }
                        src_tgen_en = YES;
                        src_tgen_start = NO;
                        break;
              
                    case DP_OP_SYNFFL:
                        src_fifo_ld = YES;
                        break;
              
                    case DP_OP_SYNFFP:
                        src_fifo_out = YES;
                        break;
    
                    case DP_OP_SDATA0:
                        if (*conflict & SDATA_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT, "The SDATA0 and SDATA1 opcodes are mutually exclusive");
                            return (NO);
                            }
                        *conflict |= SDATA_CONFLICT;
                        cpm_serial_data = NO;
                        break;
    
                    case DP_OP_SDATA1:  
                        if (*conflict & SDATA_CONFLICT)
                            {
                            sts.error (BAD_VCTR_FMT, "The SDATA0 and SDATA1 opcodes are mutually exclusive");
                            return (NO);
                            }
                        *conflict |= SDATA_CONFLICT;
                        cpm_serial_data = YES;
                        break;                           
    
                    case DP_OP_JTRINC:
                        src_tgen_clk = YES;
                        break;
    
                    case DP_OP_DIGST: 
                        if (mea_tgen_en)
                            {
                            sts.error (BAD_VCTR_FMT, "The DIGST and DIGSP opcodes are mutually exclusive");
                            return (NO);
                            }
                        mea_tgen_en = YES;
                        mea_tgen_start = YES;
                        break;
    
                    case DP_OP_DIGSP: 
                        if (mea_tgen_en)
                            {
                            sts.error (BAD_VCTR_FMT, "The DIGST and DIGSP opcodes are mutually exclusive");
                            return (NO);
                            }
                        mea_tgen_en = YES;
                        mea_tgen_start = NO;
                        break;
                                       
                    case DP_OP_DIGMEAS:
                        start_meas = YES;
                        break;
                        
                    case DP_OP_SHIFT:
                        cpm_serial_clk = YES;
                        break;
                                 
                    case DP_OP_JTRLDA:
                        src_tgen_adr = YES;
                        break;
    
                    default:
                        sts.error (BAD_VCTR_FMT, "Unrecognized vms20 opcode");
                        return(NO);
    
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

/*-h-   VOID VMS20_UCODE::get_ucode(COUNT dsp_no, VOID *&use_info, STS &sts)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms20
 *      VOID       *&use_info   - general purpose temporary storage for the 'use'
 *                                  section of the compilation
 *      STS         &sts        - status class for errors
 * 
 *      Parses the ucode from a dsp control vector
 */

VOID  VMS20_UCODE::get_ucode (COUNT, STS &sts)
    {
    WORD            conflict;
    WORD            *w_data;
    PSYM            *sym;
    VMS20_UCODE     *vms20;
    LEX_VAL         t;

    conflict = 0;
    w_data = 0;

    do
        {
        if (get_ucode_instructions(&conflict, YES , sts))
            {
            if (!sts.ok()) return;          //---------------- ERROR EXIT ---->>
            if ((t = get_tok()) == L_IDENT)
                {
                sym = pc_info->lookup_sym(curval.vals.id, sts);
                if (!sts.ok()) 
                    return;

                sym_ptr = (PSYM_DSP *)sym->val;
                if ((!(sym_ptr->psym_type() == DSP_PTYPE)) || (!sym->defined()) || (sym_ptr->udata()->ucode != VMS20_UCODE_TYP))
                    {
                    sts.error(GENERIC, "Undefined vms20 function");
                    return;
                    }
                else
                    {
                    if (conflict & sym_ptr->conflict_flags())
                        {
                        sts.error(BAD_VCTR_FMT,"multiple instances of mutually exclusive dsp microcode instructions");
                        return;
                        }

                    if (sym_ptr->info_block())
                        cpm_data_word = (WORD)sym_ptr->input_blk_no();

                    // Check for conflict between current code * fct code
               
                    vms20 = sym_ptr->vms20_mcode();   
        /*****************************************************************************
        
         I need to find a more efficient way to do this function!
        
        ******************************************************************************/
                    if (vms20->cpm_data_word)
                        cpm_data_word = vms20->cpm_data_word;
                    src_adr_load     |= vms20->src_adr_load;
                    cpm_serial_sel   |= vms20->cpm_serial_sel;
                    src_tgen_en      |= vms20->src_tgen_en;
                    src_tgen_start   |= vms20->src_tgen_start;
                    src_tgen_clk     |= vms20->src_tgen_clk;
                    src_fifo_ld      |= vms20->src_fifo_ld;
                    src_fifo_out     |= vms20->src_fifo_out;
                    cpm_serial_data  |= vms20->cpm_serial_data;
                    if ((mea_tgen_en) && (vms20->mea_tgen_en))
                        sts.error(BAD_VCTR_FMT,"multiple instances of mutually exclusive dsp microcode instructions");
                    mea_tgen_en      |= vms20->mea_tgen_en;
                    mea_tgen_start   |= vms20->mea_tgen_start;
                    start_meas       |= vms20->start_meas;
                    cpm_serial_clk   |= vms20->cpm_serial_clk;
                    src_tgen_adr     |= vms20->src_tgen_adr;

                    cpy_sel          |= vms20->cpy_sel;
                    conflict         |= sym_ptr->conflict_flags();
                    }
                }
            else 
                {
                back_tok(t);
                return;
                }
            }
        else
            {
            break;
            }
        }while (found (O_COMMA));
    }   

/*-h-   VOID VMS20_UCODE::use(COUNT dsp_no, STS &)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms20
 * 
 *      Uses the ucode from a dsp control vector
 */

VOID  VMS20_UCODE::use (COUNT dev_no, STS &)
    {
    if (sym_ptr)
        {
            if (sym_ptr->input_blk_no()) {
                pc_info->inc_20iblk_use((WORD)dev_no, sym_ptr->input_blk_no());
                if (!(sym_ptr->conflict_flags() & is_not_new))
                    pc_info->set_20iblk_new((WORD)dev_no, sym_ptr->input_blk_no());
            }
        }
    }

/*-h-VOID VMS20_UCODE::print (INT dev, STRM &strm, STS &sts)
 *
 *      INT          dev        - device number of the vms20
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print the contents of the CPM ucode.  
 */
VOID VMS20_UCODE::print (INT dev, STRM &strm, STS &sts)
    {
    WORD            *w_ptr;
    BLK_ENTRY       *ibe;
    PSYM            *sym = 0;
    PSYM_DSP        *dsp_sym;

    w_ptr = (WORD *)this;
    strm.printf ("VMS20 MICROCODE: ");
    strm.printf ("[%d] ", dev);
    if (!cmf_test)
        strm.printf ("%04X %04X %04X\n", *w_ptr, *(w_ptr + 1), (cmf_test ? 0 : *(w_ptr +2)));
    else
        {
        if (cpy_sel == CPY_DSPCMD)
            strm.printf ("BLK# %04X %04X\n", *(w_ptr + 1), (cmf_test ? 0 : *(w_ptr +2)));
        else
            strm.printf ("%04X %04X %04X\n", *w_ptr, *(w_ptr + 1), (cmf_test ? 0 : *(w_ptr +2)));
        }

    if (!cmf_test)
        {
        if (cpy_sel == CPY_DSPCMD)
            { // gnu didn't like \I
            strm.printf ("Input Block:");
            strm.printf (" # %d\n", cpm_data_word);
            if (dev)
                {
                if ( (ibe = vms20i[cpm_data_word]) )
                    sym = ibe->sym();
                }

            if (!sym)   
                strm.printf ("OH OH, I can't find the input block definition!\n");
            else
                {
                if (sym->val->psym_type() != DSP_PTYPE)
                    {
                    strm.printf ("Found symbol %s, but it's not a dsp symbol!\n", sym->name()); 
                    return;
                    }
                else   
                    {
                    dsp_sym = (PSYM_DSP *)sym->val;
                    dsp_sym->print(strm, sts);
                    }
                }
            }
        }
    }

/*-h-   VOID VMS20_UCODE::patch_dsp()
 *
 *      patches the dsp input block address in the microcode field (if any)
 */

VOID VMS20_UCODE::patch_dsp()
{
    if (cpy_sel == CPY_DSPCMD)
        cpm_data_word = ((PSYM_DSP *)(prog_info->vms20_input[cpm_data_word]->val))->input_blk_no();
}


