/* SPG.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  07-20-93    Ken     Moved 'pat_get_dimension' to pat_util.cxx
 *  04-21-93    alb     changed get_ucode routines so default cases are
 *                      triggered with bad opcode so error will be reported
 *  03-19-93    JHP     changed OBLK_ENTRY to BLK_ENTRY and SPG_BLK_ENTRY 
 *                      as appropriate.
 *  03-02-92    Ken     Added use_sts.clear & use_sts.set method use
 *  01-24-92    Ken     Added "define spgr/s block" statements
 *  06-13-91    Ken     Changed parsing routines to methods
 *  05-23-91    Ken     Created from cpm_vect.cxx
 *******************************************************************************
 */

 
#include <util/ltx_trans_path.h>
//#include <stdio.h>
//#include <stdarg.h>
//#include <setjmp.h>
//#include <string.h>

#include "include/ltx2_error.h"
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lbl_term.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_util.hxx"
#include "include/sts.hxx"
#include "include/spg.hxx"
#include "include/psym.hxx"
#include "include/io_blk_entry.hxx"

extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char *id);
IMPORT(expr)         E_TERM         *get_simple_expr(TDEF, WORD );
}
IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;


/*  Parsing table for SPG microcode field ... uses scntab routine
 */

/*-f- PRIVATE DEF_TAB spg_code_tab[]
 */
PRIVATE DEF_TAB spg_code_tab[] = { 
    {"\02ma",    SPG_OP_MOVE_ADR},
    {"\02sp",    SPG_OP_STEP},
    {"\02tb",    SPG_OP_TBIT},
    {"\02tw",    SPG_OP_TWORD},
    {"\03lal",   SPG_OP_LAL},
    {"\03lau",   SPG_OP_LAU},
    {"\03pse",   SPG_OP_PAUSE},
    {"\03res",   SPG_OP_RESUME},
    }; 

#define NSPGCODE (sizeof (spg_code_tab) / sizeof (DEF_TAB))

/*-h-   VOID SPGS_UCODE::get_ucode(STS &sts)
 *                                  
 *      STS         &sts        - status class for errors
 * 
 *      Parses the ucode from a spg send control vector
 */

VOID SPGS_UCODE::get_ucode(STS &sts)
    {
    LEX_VAL      t;
    LEX_VAL      ccode;

    do
        {
        if ((t = get_tok()) == L_IDENT)
            {
            ccode = scntab (spg_code_tab, NSPGCODE, curval.vals.id, strlen(curval.vals.id));

            switch (ccode)
                {
                case SPG_OP_MOVE_ADR:
                    if (code & (SPGS_STEP | SPGS_MOVE_ADR))
                        {
                        sts.error (BAD_VCTR_FMT, "ma cannot be on the same vector as another step or ma");
                        return;
                        }
                    code += SPGS_MOVE_ADR;
                    break;
                case SPG_OP_STEP:
                    if (code & (SPGS_STEP | SPGS_MOVE_ADR))
                        {
                        sts.error (BAD_VCTR_FMT, "step cannot be on the same vector as another step or ma");
                        return;
                        }
                    code += SPGS_STEP;
                    break;
                case SPG_OP_LAU:                                  
                    if (code & SPGS_LAL)
                        {
                        sts.error (BAD_VCTR_FMT, "lau is already programmed for this vector");
                        return;
                        }
                    code += SPGS_LAU;
                    break;
                case SPG_OP_LAL:                                  
                    if (code & SPGS_LAL)
                        {
                        sts.error (BAD_VCTR_FMT, "lal is already programmed for this vector");
                        return;
                        }
                    code += SPGS_LAL;
                    break;

                case SPG_OP_PAUSE:                                  
                    if (code & SPG_OP_MASK)
                        {
                        sts.error (BAD_VCTR_FMT, "The PSE opcode is incompatible with other SPGS opcodes");
                        return;
                        }
                    code += SPGS_PAUSE;
                    break;

                case SPG_OP_RESUME:                                  
                    if (code & SPG_OP_MASK)
                        {
                        sts.error (BAD_VCTR_FMT, "The RES opcode is incompatible with other SPGS opcodes");
                        return;
                        }
                    code += SPGS_RESUME;
                    break;

                default:
                    sts.error (BAD_VCTR_FMT, "unrecognized SPGS opcode: %s",
                               curval.vals.id );
                    return;

                }
                
            }   
        else
            {
            back_tok(t);
            break;
            }
        }while (found (O_COMMA));
    }       


/*-h- VOID  SPGR_UCODE::get_ucode(STS &sts)
 *                                  
 *      COUNT       spg_no;
 *      STS         &sts        - status class for errors
 * 
 *      Parses the ucode from a spg recv control vector
 */

VOID  SPGR_UCODE::get_ucode(STS &sts)
    {
    LEX_VAL      t;
    LEX_VAL      ccode;

    do
        {
        if ((t = get_tok()) == L_IDENT)
            {
            ccode = scntab (spg_code_tab, NSPGCODE, curval.vals.id, strlen(curval.vals.id));

            switch (ccode)
                {
                case SPG_OP_MOVE_ADR:
                    if (code & (SPGR_STEP | SPGR_MOVE_ADR))
                        {
                        sts.error (BAD_VCTR_FMT, "ma cannot be on the same vector as another step or ma");
                        return;
                        }
                    code += SPGR_MOVE_ADR;
                    break;
                case SPG_OP_STEP:
                    if (code & (SPGR_STEP | SPGR_MOVE_ADR))
                        {
                        sts.error (BAD_VCTR_FMT, "step cannot be on the same vector as another step or ma");
                        return;
                        }
                    code += SPGR_STEP;
                    break;
                case SPG_OP_LAU:                                  
                    if (code & SPGR_LAL)
                        {
                        sts.error (BAD_VCTR_FMT, "lau is already programmed for this vector");
                        return;
                        }
                    code += SPGR_LAU;
                    break;
                case SPG_OP_LAL:                                  
                    if (code & SPGR_LAL)
                        {
                        sts.error (BAD_VCTR_FMT, "lal is already programmed for this vector");
                        return;
                        }
                    code += SPGR_LAL;
                    break;
                case SPG_OP_TBIT:
                    if (code & SPGR_TBIT)
                        {
                        sts.error (BAD_VCTR_FMT, "tb is already programmed for this vector");
                        return;
                        }
                    code += SPGR_TBIT;
                    break;
                case SPG_OP_TWORD:
                    if (code & SPGR_TWORD)
                        {
                        sts.error (BAD_VCTR_FMT, "tw is already programmed for this vector");
                        return;
                        }
                    code += SPGR_TWORD;
                    break;

                case SPG_OP_PAUSE:                                  
                    if (code & SPG_OP_MASK)
                        {
                        sts.error (BAD_VCTR_FMT, "The PSE opcode is incompatible with other SPGR opcodes");
                        return;
                        }
                    code += SPGR_PAUSE;
                    break;

                case SPG_OP_RESUME:                                  
                    if (code & SPG_OP_MASK)
                        {
                        sts.error (BAD_VCTR_FMT, "The RES opcode is incompatible with other SPGR opcodes");
                        return;
                        }
                    code += SPGR_RESUME;
                    break;

                default:
                    sts.error (BAD_VCTR_FMT, "unrecognized SPGR opcode: %s",
                               curval.vals.id );
                    return;

                }
                
            }   
        else
            {
            back_tok(t);
            break;
            }
        }while (found (O_COMMA));
    }       


#ifdef SPG_IMPLEMENTED
/*-h- VOID PAT_SPGR_BLK::print(STRM &strm, STS &sts)
 *                                           
 *      UCODE_DATA  *ucode_data - pointer to vmsxx info structure
 *      WORD        &dim        - declared dimension for the function output
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a spgr block definition
 */

VOID PAT_SPGR_BLK::print(STRM &strm, STS &sts)
    {                           
    strm.printf("%s Block Definition: %s[%d]\n", ucode_data->txt(sts),
                     name, dim);
    }

/*-h- VOID PAT_SPGS_BLK::print(STRM &strm, STS &sts)
 *                                           
 *      UCODE_DATA  *ucode_data - pointer to vmsxx info structure
 *      WORD        &dim        - declared dimension for the function output
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a spgr block definition
 */

VOID PAT_SPGS_BLK::print(STRM &strm, STS &sts)
    {                           
    strm.printf("%s Block Definition: %s[%d]\n", ucode_data->txt(sts),
                     name, dim);
    }

/*-h- VOID PAT_SPGR_BLK::parse(PAT_STYPE clev, VOID *&, STS &sts)
 *
 *      PAT_STYPE  clev           - the scope of this statement.
 *
 *      VOID *&                   - data required by the use() method for this
 *                                   statement that is not contained in the class.
 *                                  (not used)
 *
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp spgr <n> data block <name>[<dim>]' statement.
 *      Looks up the name of the block in the common symbol
 *      table for the pattern. The beginning of the statement 
 *      'define dp spgr ' is assummed
 *      to have been already read. 
 *
 *      The syntax of the stetement:
 *
 *      define dp spgr <chan_no> data block <name>[<dim>] 
 *
 *      <chan_no>    => positive integer
 *      <dim>        => positive integer
 *      <name>       => any id
 */

VOID PAT_SPGR_BLK::parse (PAT_STYPE  clev, VOID *&, STS &sts)
    {                          
    PSYM_CONST  *term  = NULL;   
    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && 
       (clev != PAT_MOD_STMT) && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }
    ucode_data->dev_num = (WORD)pat_get_int(MAX_SPG,1,sts);
    if (!sts.ok())
        return;         

    // get the word 'data'
    if(!pat_need_id("data",sts))
        return;

    // get the word 'block'
    if(!pat_need_id("block",sts))
        return;

    if(!pat_need(L_IDENT,sts))
        return;

    strcpy(name, curval.vals.id);

    // check for dimension of output block
    if (!(dim = pat_get_dimension(sts)))
        dim = 1;
    if(!sts.ok())
        return;
    } 
/*-h- VOID PAT_SPGS_BLK::parse(PAT_STYPE clev, VOID *&, STS &sts)
 *
 *      PAT_STYPE  clev           - the scope of this statement.
 *
 *      VOID *&                   - data required by the use() method for this
 *                                   statement that is not contained in DSP_PDATA. 
 *                                  (not used)
 *
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp spgs <n> data block <name>[<dim>]' statement.
 *      Looks up the name of the block in the common symbol
 *      table for the pattern. The beginning of the statement 
 *      'define dp spgs ' is assummed
 *      to have been already read. 
 *
 *      The syntax of the stetement:
 *
 *      define dp spgs <chan_no> data block <name>[<dim>] 
 *
 *      <chan_no>    => positive integer
 *      <dim>        => positive integer
 *      <name>       => any id
 */

VOID PAT_SPGS_BLK::parse (PAT_STYPE  clev, VOID *&, STS &sts)
    {                          
    PSYM_CONST  *term  = NULL;   
    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && 
       (clev != PAT_MOD_STMT) && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }
    ucode_data->dev_num = (WORD)pat_get_int(MAX_SPG,1,sts);
    if (!sts.ok())
        return;

    // get the word 'data'
    if(!pat_need_id("data",sts))
        return;

    // get the word 'block'
    if(!pat_need_id("block",sts))
        return;

    if(!pat_need(L_IDENT,sts))
        return;

    strcpy(name, curval.vals.id);

    // check for dimension of output block
    if (!(dim = pat_get_dimension(sts)))
        dim = 1;
    if(!sts.ok())
        return;
    } 

/*-h- VOID PAT_SPGS_BLK::use(VOID *&, STS &sts)
 *                                           
 *      WORD       &dim           - Declared dimension for the function output
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for spg blocks declared in the 
 *      'define dp spgs <n> data block...' statement.
 */

VOID PAT_SPGS_BLK::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;
    LCOUNT           b_index;
    SPG_BLK_ENTRY   *ob_entry;
    BLK_ENTRY_TBL   *obet = &spgso;

    //assume good status 
    use_sts.clear();
  
    // declare symbol for spg block

    sym = pc_info->declare_sym(name, sts);
    if (!sts.ok()) 
        return;

    // assign the value to symbol in the table

    PSYM_SPG_BLK *psym = new PSYM_SPG_BLK (ucode_data, (WORD)dim);
    sym->val = psym; 

    // Create the block entry

    b_index = obet->alloc(sts); 
    if (!sts.ok())
        return;

    ob_entry = new SPG_BLK_ENTRY;
    obet->set(b_index, ob_entry, sts);
    if (!sts.ok())
        {
        delete ob_entry;
        obet->free(b_index);  
        return;
        }
    psym->index((WORD) b_index);
    ob_entry->sym(sym);                             // Set sym ptr in table

    if(debug_sq && !cmf_test)
        {
        printf("Output Entry created: SYMBOL %s [%04X] OBLK # %d [%04X] SIZE: %d  BLK_ENTRY ADDR: %04X\n",
                sym->name(), sym, b_index, b_index, dim, ob_entry);
        }
    pc_info->inc_spgs_use(ucode_data->dev_num, (WORD)b_index);

//export the function to cadence 
    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- VOID PAT_SPGR_BLK::use(VOID *&, STS &sts)
 *                                           
 *      WORD       &dim           - Declared dimension for the function output
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for spg blocks declared in the 
 *      'define dp spgr <n> data block...' statement.
 */

VOID PAT_SPGR_BLK::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;
    LCOUNT           b_index;
    OUTPUT_BLOCK    *oblock = 0;
    SPG_BLK_ENTRY   *ob_entry;


    BLK_ENTRY_TBL  *obet = &spgro;

    //assume good status 
    use_sts.clear();

    // declare symbol for spg block

    sym = pc_info->declare_sym(name, sts);
    if (!sts.ok()) 
        return;

    // assign the value to symbol in the table

    PSYM_SPG_BLK *psym = new PSYM_SPG_BLK (ucode_data, (WORD)dim);
    sym->val = psym; 

    // Create the block entry

    b_index = obet->alloc(sts); 
    if (!sts.ok())
        return;

    ob_entry = new SPG_BLK_ENTRY;
    obet->set(b_index, ob_entry, sts);
    if (!sts.ok())
        {
        delete ob_entry;
        obet->free(b_index);  
        return;
        }
    psym->index((WORD) b_index);
    ob_entry->sym(sym);                             // Set sym ptr in table

    if(debug_sq && !cmf_test)
        {
        printf("Output Entry created: SYMBOL %s [%04X] OBLK # %d [%04X] SIZE: %d  BLK_ENTRY ADDR: %04X\n",
                sym->name(), sym, b_index, b_index, dim, ob_entry);
        }
    pc_info->inc_spgr_use(ucode_data->dev_num, (WORD)b_index);
 
//export the function to cadence 
    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- VOID PAT_SPGR_BLK::unuse(PAT_STMT *)
 *                                           
 *      Deletes the entry in the pattern symbol table for spg blocks declared in the 
 *      'define dp spgr <n> data block...' statement.
 */

VOID PAT_SPGR_BLK::unuse(PAT_STMT *)
    {                           
    PSYM_SPG_BLK    *psym = spg_sym;
    WORD            idx;
    BLK_ENTRY       *obe;
    BLK_ENTRY_TBL   *obet = &spgro;

    if (psym)
        {
        if (dim)   
            {
            dim = 0;
            }
        idx = psym->index();
        obe = (*obet)[idx];
        if (!cmf_test && debug_sq)
            printf("DEALLOCATING SPGR OBLK # %d BLK_ENTRY ADDR %04X\n", idx, obe);
    
        pc_info->zero_spgr_use(idx);
        delete obe;
        obet->free(idx);
        }
    }
/*-h- VOID PAT_SPGS_BLK::unuse(PAT_STMT *)
 *                                           
 *      Deletes the entry in the pattern symbol table for spg blocks declared in the 
 *      'define dp spgs <n> data block...' statement.
 */

VOID PAT_SPGS_BLK::unuse(PAT_STMT *)
    {                           
    PSYM_SPG_BLK   *psym = spg_sym;
    WORD        idx;
    BLK_ENTRY  *obe;
    BLK_ENTRY_TBL  *obet = &spgso;

    if (psym)
        {
        if (dim)   
            {
            dim = 0;
            }
        idx = psym->index();
        obe = (*obet)[idx];
    
        if (!cmf_test && debug_sq)
            printf("DEALLOCATING SPGS OBLK # %d BLK_ENTRY ADDR %04X\n", idx, obe);
    
        pc_info->zero_spgs_use(idx);

        delete obe;
        obet->free(idx);
        }
    }
/*-h- BOOL PAT_SPGS_BLK::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_SPGS_BLK structure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_SPGS_BLK type, then that 
 *  pdata and current pat_spgs_blk have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_SPGS_BLK::operator==(PAT_DATA &pdata)
    {
    PAT_SPGS_BLK   *pd = (PAT_SPGS_BLK *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_SPGS_BLK)
        return(NO);
        
    //check dimension of output block
    if(dim != pd->dim)
        return(NO);
          
    //check the ucode_data
    if(! (ucode_data == pd->ucode_data) )
        return(NO);
    
    return(YES);
    }

/*-h- BOOL PAT_SPGR_BLK::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_SPGR_BLK structure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_SPGR_BLK type, then that 
 *  pdata and current pat_spgr_blk have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_SPGR_BLK::operator==(PAT_DATA &pdata)
    {
    PAT_SPGR_BLK   *pd = (PAT_SPGR_BLK *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_SPGR_BLK)
        return(NO);
        
    //check dimension of output block
    if(dim != pd->dim)
        return(NO);
          
    //check the ucode_data
    if(! (ucode_data == pd->ucode_data) )
        return(NO);
    
    return(YES);
    }
#endif

