/* VMS8.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  95-11-28    jfs     Changed calls to PSYM_CONST::[int|real]_val() to pass sts 
 *                          and handle error returns for SPR 6766.
 *  08-23-94    Leo     Add a call to set_8*blk_new in VMS8_UCODE::use. Also fixed
 *                      up one of the errors in the 03-29-94 change to work with
 *                      the new use of conflict_data for the is_not_new flag.
 *  03-29-94    Leo     Added four new errors in get_ucode for cases where there is
 *                      a dsp function with not enough measurement controls or
 *                      measurement controls with no dsp function, or mc= clause
 *                      with a dsp function, or one of vms8 state arguments but not
 *                      all of them. Allowed division of measurement values into
 *                      several functions by masking out meas_flg when checking for
 *                      conflicts. Added two new constants meas_mask and state_mask
 *                      which check for all measurement flags and state flags
 *                      respectively.
 *  03-22-94    Ken     Fixed control fields operators for vms8 ucode
 *  03-09-94    Leo     Added VMS8_MBLOCK::operator==. [SPR 5105]
 *  09-17-93    RTP     SPR 4424 Check for not pattern before creating default mcb
 *  07-19-93    RTP     Changed error message for ctrl =
 *  07-13-93    Ken     Added new syntax & check for mc value
 *  05-21-93    alb     get_ucode: add catch for illegal trailing tokens
 *                      suggesting missing delimiters
 *  05-05-93    alb     get_ucode_instructions: added more error exits
 *  03-19-93    JHP     changed IBLK_ENTRY to BLK_ENTRY
 *  12-11-92    Ken     Added VMS8 user measure control blocks. 
 *  03-08-92    JHP     Set the high bit of meas_ctrl_blk to differentiate  
 *                      between our table indices and user set addresses
 *                      Added VMS8_UCODE::patch_dsp()
 *  03-02-92    Ken     Added VMS8 measure blocks. 
 *  09-12-91    Ken     Changes in the i/o block storage
 *  08-15-91    Ken     Fixed use count for dsp functions
 *  06-30-91    JHP     changed calls to lookup_sym to pass sts parameter
 *  06-27-91    Ken     Rewritten, Added support for measure opcodes 
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-11-91    Ken     Created file from cpm_vect.cxx
 *******************************************************************************
 */

 
#include <util/ltx_trans_path.h>
#include "include/ltx2_error.h" 
#include "include/lex.h"
#include "include/ltx_std.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/psym_dsp.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/cpm_vector.hxx"
#include "include/pat_stmt.hxx"
#include "include/sts.hxx"
#include "include/kset.hxx"
#include "include/pat_util.hxx"
#include "include/vms8.hxx"
#include "include/prog_info.hxx"

#define meas_mask    ctrl_flg + burst_flg + tgen_flg + loop_flg
#define state_mask   luma_flg + phase_flg + freq_flg + chroma_flg

IMPORT (pat_expr)    PSYM_CONST     *pat_get_expr(STS &sts);
IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char *id);
IMPORT(expr)         E_TERM         *get_simple_expr(TDEF, WORD );
}

PRIVATE TEXT    arg_mstb_con_or_lit[] = "VMS8 argument must be a constant or literal";
PRIVATE TEXT    vms8_ctrl_mesg[] = "VMS8 control argument must be 'active_meas', 'meas_nop', 'stop_all', 'stop_adr', 'lvp_post', or a word <= 255";

/*-h-  CONSTRUCTOR VMS8_UCODE::VMS8_UCODE (const VMS8_UCODE &uc)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms8
 *      STS         &sts        - status class for errors
 * 
 *      Uses the ucode from a dsp control vector
 */

CONSTRUCTOR VMS8_UCODE::VMS8_UCODE (const VMS8_UCODE &uc)
    { 
    *(VMS8_UCODE_ENTRY *)this = *(VMS8_UCODE_ENTRY *)&uc; 
    if (uc.sym_ptr)
        sym_ptr = new PSYM_DSP(*(uc.sym_ptr));
    else
        sym_ptr = NULL;

    } 

/*-h-   BOOL VMS8_UCODE::get_ucode_instructions(VMS8_MBLOCK **mblk, WORD *conflict, BOOL pattern, STS &sts)
 *                                  
 *      VMS8_MBLOCK** mblk  - Ptr to vms8 measure ucode ptr, ucode ptr is initially zero, allocated
 *                              if and when a measure opcode is found. (used by caller
 *                              to determine if measure block is required.
 *      WORD *  conflict    - Keeps track of the different sections of the ucode
 *                              and prevents duplicate definition.
 *      BOOL    pattern     - Indicates that the caller is parsing a pattern vector if
 *                              true, and a dsp function instr otherwise
 *      STS     &sts        - status class for errors
 * 
 *      Parses the ucode from a vms8 control vector. Returns a YES if the microcode
 *          is followed by an identifier that is not ucode indicating a DSP function
 *          function reference follows.  Returns NO if it detects a microcode error
 *          or the end of the ucode field without an unidentified IDENT.
 */

BOOL VMS8_UCODE::get_ucode_instructions (VMS8_MBLOCK **mblk, WORD *conflict, BOOL pattern, STS &sts)
    {
    PSYM_CONST  *con_term;  
    LEX_VAL     t;
    DOUBLE      dval;
    LCOUNT      ival;
    
    do
        {
        if (found_id ("c") || found_id ("chroma") || found_id ("ac_amp"))
            {
            if ((*conflict) & chroma_flg)
                {
                sts.error (BAD_VCTR_FMT, "Chroma value [c] is multiply defined");
                return (NO);
                }
            *conflict |= chroma_flg;

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts); 
            if (!sts.ok())
                return NO;

            if (con_term->type() == INT_TYPE)
                {
                chroma = (COUNT)con_term->int_val(sts);
                if (!sts.ok())
                    return NO;
                }
            else if (con_term->type() == REAL_TYPE)
                {
                dval = con_term->real_val(sts);
                if (!sts.ok())
                    return NO;
                
                if ( dval > 1.0 || dval < -1.0 )
                    {
                    sts.error (BAD_VCTR_FMT, "VMS8 chroma argument must be between 1.0 and -1.0");
                    return (NO);
                    }
                else
                    chroma = (COUNT)(dval * 32767.5);
                }
            else 
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit );
                return (NO);
                }
            }
        else if (found_id ("f") || found_id ("freq") || found_id ("frequency"))
            {
            if (*conflict & freq_flg)
                {
                sts.error (BAD_VCTR_FMT, "Frequency value [f] is multiply defined");
                return (NO);
                }
            *conflict |= freq_flg;
 
            if (!(pat_need(O_GETS ,sts)))
                return (NO);

            con_term = pat_get_expr(sts);
            if (!sts.ok())
                return NO;

            if (con_term->type() != INT_TYPE)
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            freq = con_term->int_val(sts);
            if (!sts.ok())
                return NO;
            }
        else if (found_id ("y") || found_id ("luma") || found_id ("dc_amp"))
            {
            if (*conflict & luma_flg)
                {
                sts.error (BAD_VCTR_FMT, "Luma value [y] is multiply defined");
                return (NO);
                }
            *conflict |= luma_flg;

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts); 
            if (!sts.ok())
                return NO;

            if (con_term->type() == INT_TYPE)
                {
                luma = (COUNT)con_term->int_val(sts);
                if (!sts.ok())
                    return NO;
                }
            else if (con_term->type() == REAL_TYPE)
                {
                dval = con_term->real_val(sts);
                if (!sts.ok())
                    return NO;
                if ( dval > 1.0 || dval < -1.0 )
                    {
                    sts.error (BAD_VCTR_FMT, "VMS8 luma argument must be between 1.0 and -1.0");
                    return (NO);
                    }
                else
                    luma = (COUNT)(dval * 32767.5);
                }
            else 
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            }
        else if (found_id ("a") || found_id ("phase"))
            {
            if (*conflict & phase_flg)
                {
                sts.error (BAD_VCTR_FMT, "Phase value [a] is multiply defined");
                return (NO);
                }
            *conflict |= phase_flg;

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts);
            if (!sts.ok())
                return NO;

            if (con_term->type() == INT_TYPE)
                {
                phase = (COUNT)con_term->int_val(sts);
                if (!sts.ok())
                    return NO;
                }
            else if (con_term->type() == REAL_TYPE)
                {
                dval = con_term->real_val(sts);
                if (!sts.ok())
                    return NO;
                if ( dval > PI || dval < -PI )
                    {
                    sts.error (BAD_VCTR_FMT, "VMS8 phase argument must be between PI and -PI");
                    return (NO);
                    }
                else
                    phase = (COUNT)((dval / PI) * 32767.5);
                }
            else 
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            }
        else if ((!(*conflict & meas_flg)) && (found_id ("mc")))
            {
            if (*conflict & mc_flg)
                {
                sts.error (BAD_VCTR_FMT, "Measure control address [mc] is multiply defined");
                return (NO);
                }
            *conflict |= mc_flg;

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts);
            if (!sts.ok())
                return NO;

            if (con_term->type() != INT_TYPE)
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }

            ival = con_term->int_val(sts);
            if (!sts.ok())
                return NO;
            
            if (ival > 0X0FFF)
                {
                sts.error (BAD_VCTR_FMT, "Measure control address > 4095");
                return (NO);
                }

            /* left justified word in lword field */
            meas_ctrl_blk = (WORD)(ival & 0X0FFF);  // limit is 4095

          //set the high bit of the meas ctrl blk to indicate that its user specified
            meas_ctrl_blk |= 0x8000;
            }
        else if (!pattern && (found_id ("dly") || found_id ("delay")))
            {
            if (!(*mblk))
                *mblk = new (VMS8_MBLOCK);
            if (*conflict & (burst_flg | mc_flg))
                {
                sts.error (BAD_VCTR_FMT, "Delay control value [dly] is multiply defined");
                return (NO);
                }
            *conflict |= (meas_flg + burst_flg);

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts); 
            if (!sts.ok())
                return NO;

            if (con_term->type() != INT_TYPE)
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            (*mblk)->burst_ctrl = (WORD)(con_term->int_val(sts));
            if (!sts.ok())
                return NO;
            }
        else if (!pattern && (found_id ("d") || found_id ("div") || found_id ("divider")))
            {
            if (!(*mblk))
                (*mblk) = new (VMS8_MBLOCK);
            if (*conflict & (tgen_flg | mc_flg))
                {
                sts.error (BAD_VCTR_FMT, "Divider count value [d] is multiply defined");
                return (NO);
                }
            *conflict |= (meas_flg + tgen_flg);

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts); 
            if (!sts.ok())
                return NO;

            if (con_term->type() != INT_TYPE)
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            (*mblk)->tgen_count = (WORD)(con_term->int_val(sts));
            if (!sts.ok())
                return NO;
            }
        else if (!pattern && (found_id ("l") || found_id ("len") || found_id ("length")))
            {
            if (!(*mblk))
                (*mblk) = new (VMS8_MBLOCK);
            if (*conflict & (loop_flg | mc_flg))
                {
                sts.error (BAD_VCTR_FMT, "Loop control value [loop] is multiply defined");
                return (NO);
                }
            *conflict |= (meas_flg + loop_flg);

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            con_term = pat_get_expr(sts);
            if (con_term->type() != INT_TYPE)
                {
                sts.error (BAD_VCTR_FMT, arg_mstb_con_or_lit);
                return (NO);
                }
            (*mblk)->loop_ctrl = (WORD)(con_term->int_val(sts));
            if (!sts.ok())
                return NO;
            }
        else if (!pattern && (found_id ("ctrl") || found_id ("control")))
            {
            if (!(*mblk))
                (*mblk) = new (VMS8_MBLOCK);
            if (*conflict & (ctrl_flg | mc_flg))
                {
                sts.error (BAD_VCTR_FMT, "Control value [ctrl] is multiply defined");
                return (NO);
                }
            *conflict |= (meas_flg + ctrl_flg);

            if (!(pat_need(O_GETS,sts)))
                return (NO);

            if (found_id ("active_meas"))
                (*mblk)->control = 0XE0;
            else if (found_id ("meas_nop"))
                (*mblk)->control = 0XAF;
            else if (found_id ("stop_all"))
                (*mblk)->control = 0X0F;
            else if (found_id ("stop_adr"))
                (*mblk)->control = 0X8C;
            else if (found_id ("lvp_post"))
                (*mblk)->control = 0XE3;
            else
                {
                con_term = pat_get_expr(sts); 
                if (!sts.ok())
                    return NO;
    
                if (con_term->type() != INT_TYPE)
                    {
                    sts.error (BAD_VCTR_FMT, vms8_ctrl_mesg);
                    return (NO);
                    }
                else 
                    {
                    ival = (con_term->int_val(sts));
                    if (!sts.ok())
                        return NO;
                    if ( (WORD)ival & ~255 )
                        {
                        sts.error (BAD_VCTR_FMT, vms8_ctrl_mesg);
                        return (NO);
                        }
                    (*mblk)->control = (WORD)(ival);
                    }
                }
            }
        else if ((t = get_tok()) == L_IDENT)
            {
            back_tok(t);
            if (!pattern)
                {
    /* if dsp function but control still initialized, force active_meas */
                if (!(*mblk))
                    {
                    (*mblk) = new (VMS8_MBLOCK);
                    (*mblk)->control = 0xe0;
                    }
                else if ( (*mblk)->control == (0x80af) )
                    (*mblk)->control = 0xe0;
                }
            return (YES);
            } 
        else 
            {
            back_tok(t);
            return(NO);
            }
        }while (found (O_COMMA));
    return (NO);
    }
/*-h-   VOID VMS8_UCODE::get_ucode(COUNT dsp_no, VOID *&use_info, STS &sts)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms8
 *      VOID       *&use_info   - general purpose temporary storage for the 'use'
 *                                  section of the compilation
 *      STS         &sts        - status class for errors
 * 
 *      Parses the ucode from a dsp control vector
 */

VOID  VMS8_UCODE::get_ucode (COUNT , STS &sts)
    {
    WORD            conflict = 0;
    PSYM            *sym;
    VMS8_UCODE      *vms8;
    LEX_VAL         t;
    
    BOOL            dsp_func_present = NO;
    //Gets set to YES when we parse an instruction that calls a DSP function, which
    //will mean that we need measurement controls.
    
    do
        {
        if (get_ucode_instructions(NULL, &conflict, YES , sts))
            {
            if (!sts.ok()) return;          //---------------- ERROR EXIT ---->>
            if ((t = get_tok()) == L_IDENT)
                {
                sym = pc_info->lookup_sym(curval.vals.id, sts);
                if (!sts.ok()) 
                    return;

                sym_ptr = (PSYM_DSP *)sym->val;

                // Check for presence of a dsp function by checking the input block
                if (sym_ptr->input_block())
                    dsp_func_present = YES;
                
                // Check for conflict between current code * fct code
                // if the conflict is in meas_flg only, no error.

                if (conflict & sym_ptr->conflict_flags() & (~meas_flg) & (~is_not_new))
                    {
                    sts.error(BAD_VCTR_FMT,"multiple definition of dsp microcode instructions");
                    return;
                    }
                
                vms8 = sym_ptr->vms8_mcode();    
                if (vms8->meas_ctrl_blk) 
                    meas_ctrl_blk      = vms8->meas_ctrl_blk;
                freq              |= vms8->freq;
                phase             |= vms8->phase;
                chroma            |= vms8->chroma;
                luma              |= vms8->luma;
                conflict          |= sym_ptr->conflict_flags();
                }
            else 
                {
                back_tok(t);
                break;
                }
            }
        else
            break;
        }while (found (O_COMMA)); 

    // Check that if there was an mc= clause, there was no function
    if ((conflict & mc_flg) && dsp_func_present)
        {
        sts.error (BAD_VCTR_FMT,
                   "Cannot have a mc= statement together with a DSP function call");
        return;
        }
    
    // Check that if there was a dsp function mentioned, there are all the
    // measurements available.
    if (dsp_func_present && (!((conflict & meas_mask) == meas_mask)))
        {
        sts.error (BAD_VCTR_FMT,
                   "Not all measurement controls are present");
        return;
        }

    // Check that if there was no function, there were no measurements.
    if (!dsp_func_present && (conflict & meas_flg)) 
        {
        sts.error (BAD_VCTR_FMT,
                   "Measurement controls require a DSP function to be specified");
        return;
        }

    // check that if one of VMS8 arguments is set, all of them are set
    if ((conflict & state_mask) && ((conflict & state_mask) != state_mask))
        {
        sts.error (BAD_VCTR_FMT,
                   "Definition of VMS8 drive state is incomplete");
        return;
        }
                 
        t = get_tok();
        if (t != O_SEMI && t != L_EOL)
            sts.error (BAD_VCTR_FMT, 
                       "'%s' seen where ',' , ';' or end of line expected",
                       cur_lex_txt (t));
        back_tok(t);

    }   

/*-h-   VOID VMS8_UCODE::use(COUNT dsp_no, STS &sts)
 *                                  
 *      COUNT       dsp_no;     - device number of the vms8
 *      STS         &sts        - status class for errors
 * 
 *      Uses the ucode from a dsp control vector
 */

VOID  VMS8_UCODE::use (COUNT dev_no, STS &)
    {
    WORD            m_num,i_num;

    if (sym_ptr)
        {
        if ( (m_num = sym_ptr->meas_blk_no()) )  // if there's no meas block then there's
            {                                // no input or output block
            pc_info->inc_8mblk_use((WORD)dev_no, m_num);
            if (!(sym_ptr->conflict_flags() & is_not_new))
                pc_info->set_8mblk_new((WORD)dev_no, m_num);
            
            meas_ctrl_blk = m_num;

            // Even though its redundant, incr the iblk use also
            if ( (i_num = sym_ptr->input_blk_no()) ) {
                pc_info->inc_8iblk_use((WORD)dev_no, i_num);
                if (!(sym_ptr->conflict_flags() & is_not_new))
                    pc_info->set_8iblk_new((WORD)dev_no, i_num);
            }
            }
        }
    }

/*-h-VOID VMS8_UCODE::print (INT dev, STRM &strm, STS &)
 *
 *      INT          dev        - device number of the vms20
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print the contents of the vms8 ucode.  
 */
VOID VMS8_UCODE::print (INT dev, STRM &strm, STS &)
    {
    BLK_ENTRY       *mbe;
    PSYM            *sym = 0;
    PSYM_DSP        *dsp_sym;


    if (dev)
        strm.printf ("VMS8 %d MICROCODE: ", dev);
    else 
        strm.printf ("VMS8 MICROCODE:    ");
   
        strm.printf (" [C] 0X%04X [F] 0X%08X  [Y] 0X%04X  [A] 0X%04X", chroma, freq, luma, phase);
    if (meas_ctrl_blk & 0x8000) 
        strm.printf ("  [USER MC] 0X%04X \n", meas_ctrl_blk & 0x7FFF);
    else if (meas_ctrl_blk)
        {
        strm.printf ("  [MC] 0X%04X \n", cmf_test ? 0 : meas_ctrl_blk);

        //------------ Long chain to find the actual measure code ---------------------------
        if (dev)
            {
            strm.printf ("\nMeasure Control:   ");
            if ( (mbe = vms8m[meas_ctrl_blk]) )
                {
                if (!(sym = mbe->sym()))
                    {
                    strm.printf ("OH OH, I can't find the measure block definition!\n");
                    return;
                    }
                if (sym->val->psym_type() != DSP_PTYPE)
                    {
                    strm.printf ("Found symbol %s, but it's not a dsp symbol!\n", sym->name()); 
                    return;
                    }
                dsp_sym = (PSYM_DSP *)sym->val;
                if (dsp_sym->meas_block())
                    dsp_sym->meas_block()->print();
                }
            }
        }
    else
        {
        strm.printf ("  [MC] 0X%04X \n", meas_ctrl_blk);
        }
    }

/*-h-VOID VMS8_MBLOCK::print (STRM &strm)
 *
 *      STRM        &strm       - stream to dump to 
 *
 *      Print the contents of the vms8 measure block
 */
VOID VMS8_MBLOCK::print (STRM &strm)
    {
    strm.printf("[B] 0X%04X [T] 0X%08X  [L] 0X%04X  [IBLK] 0X%04X  [CTRL] 0X%04X\n",
                      burst_ctrl, tgen_count, loop_ctrl, 
                     ((!cmf_test && debug_sq) ? vms8_input_adr : 0), control); 
    }
 
/*-h-   VOID VMS8_UCODE::patch_dsp() 
 * 
 *      patches the dsp measure block address in the microcode field (if any) 
 */ 
 
VOID VMS8_UCODE::patch_dsp() 
{  
  //if there is an index into the measure control block table, patch it
    if (meas_ctrl_blk && !(meas_ctrl_blk & 0x8000)) 
        meas_ctrl_blk = ((PSYM_DSP *)(prog_info->vms8_measure [meas_ctrl_blk]->val))->meas_blk_no(); 
}

/*-h-   BOOL VMS8_MBLOCK::operator== (const VMS8_MBLOCK &mb)
 *      
 *      VMS8_MBLOCK    &mb      - measure block to compare this to
 *
 *      returns YES if the measure blocks are the same, NO otherwise.  Every
 *      entry of VMS8_MBLOCK_ENTRY must match.
 */

BOOL VMS8_MBLOCK::operator== (const VMS8_MBLOCK &mb)
{
    if ((burst_ctrl != mb.burst_ctrl) ||
        (tgen_count != mb.tgen_count) ||
        (loop_ctrl != mb.loop_ctrl) ||
        (control != mb.control))
        return (NO);
    return (YES);
}
