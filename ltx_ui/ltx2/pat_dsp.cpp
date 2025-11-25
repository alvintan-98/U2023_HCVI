/* PAT_DSP.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  96-02-22    Ken     Added a check to make sure make_inputs succeeds 
 *                          Fixes various SPRs for vms20.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  95-04-19    jfs     Fixed lack of initialization found by Purify in copy constructor.
 *  02-14-95    Ken     Fixed potential problem in PSYM_DSP constructor found by Purify
 *  02-06-95    Ken     Cosmetic changes to help diff with previous versions
 *  11-30-94    Leo     in PAT_USE_DSP::use, made it so that it passes the 
 *                      actual filename it scanned, without the links to the
 *                      set_dsp_file_name function. [SPR 6090], see
 *                      object_file.hxx for more info.
 *  10-28-94    Leo     Fixed up reset_new to have more checks.
 *  08-23-94    Leo     added PAT_VMS*_FCT::reset_new() method. It gets called
 *                      from PAT_STMT::recompile after the incremental traversal
 *                      is finished. This is to correctly handle the incremental
 *                      loading of input output and measure blocks.
 *  08-19-94    Leo     in alloc_*blk_entry changed the second parameter to the
 *                      constructor from NULL to YES to mark all newly created
 *                      blocks as new. Note: the new_flags never actually get
 *                      checked right now, but it still did not make sense the
 *                      way it was before.
 *  
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  07-26-94    Leo     PAT_USE_DSP::print now does not print the file name
 *                      if called from pced. This is done to avoid creating
 *                      differences due to the changes to the ltx link.
 *  05-25-94    Ken     Fixed another problem with vms8's I/O block unuse
 *  04-13-94    Ken     Fixed problem with psym's in input/output blocks
 *  19-May-94   alb     fixed another couple of gnu warnings in alloc_iblk_entry
 *                      and alloc_oblk_entry
 *  16-May-94	bsa	Changed some NULLs to zero since we were setting 
 *			integers and not pointers.  This made the gnu 
 *			compiler much happier.
 *  03-25-94    Leo     Changed the way PAT_USE_DSP::parse finds files if it is
 *                      called from pced. Locate_module didn't make sense in that
 *                      situation.
 *  03-09-94    Leo     Added the check of mblk in PAT_VMS8_FCT::operator==. [SPR 5105]
 *  02-18-94    Leo     Changed include of subs.hxx to include of pat_subs.hxx.
 *  02-14-94    alski   Added some love from Cupid and some type casts.
 *  02-03-94    Leo     Added the variable name in PSYM_DSP::PSYM_DSP header. 
 *  11-15-93    alb     PAT_USE_DSP::parse - changed the way the dsp library file is 
 *                      located.  Could not find it under certain circumstances.
 *  07-30-93    Ken     Fixed problem with repeated into <ob> for vms's
 *  07-20-93    Ken     Removed duplicate 'pat_get_dimension' procedure
 *  06-03-93    alb     get_output_block: was not providing return value
 *                      if output_block dimension > 0.  Fixed this.
 *  05-24-93    alb     DSP_PDATA::operator== , reversed sense of test on
 *                      equality of dsp function names so remainder of test
 *                      will be run (because not recompiling vector after
 *                      removing vms8 ucode clause causing conflict with that
 *                      vector) .
 *                      PSYM_DSP::operator== , add comparison of conflict data
 *                      for same reason.
 *  05-21-93    alb     get_dsp_func, PAT_VMS8_FCT::parse: added error exits,
 *                      DSP_PDATA::unuse_vms_fct: reset conflict_data to 0. 
 *  05-13-93    JHP     Changed alloc_mblk_entry() to return measure blocks
 *  05-11-93    Ken     Fixed copy constructor for psym_dsp to include 'conflict_data'
 *  04-28-93    Ken     Moved input block creation to 'parse' instead of 'use'
 *  03-19-93    JHP     Changed to use BLK_ENTRY rather than IBLK_ENTRY and  
 *                      OBLK_ENTRY (where appropriate).
 *  03-02-92    Ken     Added VMS8 measure block code
 *  01-24-92    Ken     Added patrn_defs.h to include list
 *  10-30-91    JHP     Fixed decl_txt() so that it correctly distinguishes 
 *                      blocks from functions
 *  10-30-91    EYM     Created new_val in use_vms_fct(); changed dsp_val to new_val;
 *  10-29-91    JHP     Added decl_txt method from PSYM_DSP
 *  10-17-91    JHP     Added support for use errors
 *  10-11-91    JHP     changed use_vms_fct() to allocate a new PSYM_DSP rather 
 *                      than using the one allocated during parse.  This is done 
 *                      so that the decl pointer in PSYM_DSP can be set correctly. 
 *                      It also seems risky to have items in the symbol table 
 *                      pointing back into statements.
 *  09-23-91    JHP     changed use_vms_fct() to export the functions to cadence.
 *                      implemented use_err for PAT_USE_DSP.  Changed the 
 *                      'use dsp_function' statement use to declare the library 
 *                      itself (to enforce restrictions on library usage).  Added
 *                      an unuse() for PAT_USE_DSP.  Added  
 *                      PSYM_DSP::make_cadence_sym()
 *  09-12-91    Ken     Changes in the i/o block storage
 *  09-08-91    EYM     Set dsp functions file name.
 *  08-15-91    Ken     Added unuse for dsp functions & some debug printing
 *  07-01-91    EYM     Implemented operator==() for PAT_VMS20_FCT,PAT_VMS20_BLK, e.t.c
 *  06-30-91    JHP     Changed calls to lookup_dsp(), lookup_sym(), 
 *                       declare_sym() and declare_dsp() to pass sts parameter
 *  06-28-91    Ken     Added dealloc io blk_entry, changes VMS8_BLK scoping
 *  06-27-91    Ken     Added vms8 support - parse, use and print to vms8 fct and blk
 *                      Added get_dsp_function, get_macro_name, get_output_block
 *                      Substantially modified vms20 routines
 *  06-13-91    Ken     Added alloc_iblk_entry and alloc_oblk_entry methods to PSYM_DSP
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-11-91    Ken     Added PSYM_DSP::print, changed parse & use of dsp fcts
 *  06-04-91    EYM     Reformatted
 *  06-04-91    Ken     Added print method to VMS20_FCT
 *  05-08-91    Ken     Created file from pat_data.cxx reorganization
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/files.h"
#include "include/strlib.h"
#include "include/ltx2_error.h"
#include "include/patrn_defs.h"
#include "include/cmanag.h"

#include "include/pat_subs.hxx"
#include "include/pat_data.hxx"
#include "include/cpm_vector.hxx"
#include "include/psym_tbl.hxx"
#include "include/pat_expr.hxx"
#include "include/dsp_func.hxx"
#include "include/psym_dsp.hxx"
#include "include/vms20.hxx"   
#include "include/vms8.hxx"   
#include "include/pat_buff.hxx"   
#include "include/pmod_buff.hxx"
#include "include/pat_util.hxx"
#include "include/io_blocks.hxx"
#include "include/prog_info.hxx" 
#include "include/filename.hxx"

IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

#define CHECK_STS   if(!sts.ok()) return
#define CHECK_STS_RTN_NULL   if(!sts.ok()) return(NULL)

extern "C" {

IMPORT(dsp_functions)  VOID dsp_convert_trans(LWORD, TRANSFORMATIONS *, E_TERM *, PROC *, ARG_LIST *);
IMPORT(dsp_functions)  VOID dsp_convert_dims(LWORD, OUTPUT_PARAMETERS *, E_TERM *, PROC *, ARG_LIST *);
}

/*-h- PRIVATE DSP_FUNC *get_dsp_func(STS &sts)
 *
 *  STS &sts  - returned status
 *  
 *  Returns a ptr to a dsp function whose name is the next token in 
 *      in the line.  Processes the input arguments with a call to parse_dsp_inputs.
*/
PRIVATE DSP_FUNC *get_dsp_func(STS &sts)
    {
    DSP_FUNC    *func;

    if (!pat_need (L_IDENT, sts))       // Lookup the function name
        return(0);

    // lookup the function in the function symbol table
    func = pc_info->lookup_dsp(curval.vals.id, sts);
    CHECK_STS_RTN_NULL;

    if (!pat_need (O_LPAREN, sts))
        return(0);

    // process parameters to the dsp function call
    parse_dsp_inputs(func->finfo, sts); 
    CHECK_STS_RTN_NULL;

    if (!pat_need (O_RPAREN, sts)) 
        return(0);

    return(func);
    }
/*-h- PRIVATE PSYM *get_output_block(LCOUNT &dim, STS &sts)
 *
 *  LCOUNT &dim  - returned dimension
 *  STS &sts     - returned status
 *  
 *  Returns a ptr to an output block symbol whose name is the next token in 
 *      in the line.  Processes the optional dimension argument
*/
PRIVATE PSYM *get_output_block(LCOUNT &dim, STS &sts)
    {
    PSYM    *out_sym;

    // check for an output block name and dimension
    if(found_id("into"))
        {
        if(!pat_need(L_IDENT,sts))
            return(0);
        
        out_sym = pc_info->lookup_sym(curval.vals.id, sts);
        CHECK_STS_RTN_NULL;

        // check for dimension of output block if we don't already have one
        if (!dim)
            {
            if (!(dim = pat_get_dimension(sts)))
                dim = 1;
            CHECK_STS_RTN_NULL;
            else    
                return(out_sym);
            }
        else
            return(out_sym);
        }
    else   
        return(0);
    }
/*-h- PRIVATE VOID get_macro_name(DSP_PDATA &dsp_data, LCOUNT &dim, STS &sts)
 *
 *  DSP_PDATA &dsp_data  - Reference to the dsp_data structure of the dsp symbol.
 *  LCOUNT   &dim       - Dimension of the output area
 *  STS      &sts       - returned status
 *  
 *  Sets the macro name for a defined function and the optional dimension
 *  of the output area.
 *  
*/
PRIVATE VOID get_macro_name(DSP_PDATA &dsp_data, LCOUNT &dim, STS &sts)
    {
    // get id of a macro <fname>
    if(!pat_need(L_IDENT, sts))
        return;

    // assign the name to DSP_PDATA for this statement
    strcpy(dsp_data.name, curval.vals.id);     // copy the name

    // check for dimension of output block
    dim = pat_get_dimension(sts);
    CHECK_STS;

    if(!pat_need(O_GETS,sts))
        return;
    }

/*-h- PRIVATE WORD alloc_iblk_entry (BLK_ENTRY_TBL *ibet, PSYM * sym, STS &sts)
 *
 *  BLK_ENTRY_TBL   *ibet   - ptr to global input block table
 *  STS             &sts    - returned status
 *  
 *  Allocates space for and creates an input block entry for a new input block
 *  
 *  
*/
PRIVATE WORD alloc_iblk_entry (BLK_ENTRY_TBL *ibet, PSYM * sym, STS &sts)
    { 
    WORD              ib_idx;                // Input block # 
    IBLK_ENTRY       *ib_entry;     

    ib_idx = (WORD)ibet->alloc(sts);               // Allocate an input block #
    // gnu won't except macro since it returns NULL, routine returns WORD
    //CHECK_STS_RTN_NULL; 

    if (!sts.ok())
        return 0;

    ib_entry = new IBLK_ENTRY(sym, (INT) YES);
    ibet->set(ib_idx, ib_entry, sts);               // Fill in the input block entry
    if (!sts.ok())
        {
        delete ib_entry;
        ibet->free(ib_idx, sts);
        return(0);
        }
    return (ib_idx);
    }

/*-h- PRIVATE WORD alloc_oblk_entry (BLK_ENTRY_TBL *obet, PSYM * sym, STS &sts)
 *
 *  BLK_ENTRY_TBL   *obet   - ptr to global input block table
 *  STS             &sts    - returned status
 *  
 *  Allocates space for and creates an output block entry for a new output block
 *  
 *  
*/
PRIVATE WORD alloc_oblk_entry (BLK_ENTRY_TBL *obet, PSYM * sym, STS &sts)
    { 
    WORD             ob_idx;                  // Input block # 
    OBLK_ENTRY      *ob_entry;     

    ob_idx = (WORD)obet->alloc(sts);         // Allocate an input block #

    // gnu won't accept macro since it returns NULL, routine returns WORD
    //CHECK_STS_RTN_NULL;

    if (!sts.ok())
        return 0;

    ob_entry = new OBLK_ENTRY(sym, (INT) YES);
    obet->set(ob_idx, ob_entry, sts);               // Fill in the input block entry
    if (!sts.ok())
        {
        delete ob_entry;
        obet->free(ob_idx, sts);
        return(0);
        }
    return (ob_idx);
    }
/*-h-   PRIVATE WORD alloc_mblk_entry (BLK_ENTRY_TBL *mbet, PSYM * sym, STS &sts)
 *
 *      BLK_ENTRY_TBL   *mbet   - ptr to measure block table
 *      STS             &sts    - returned status
 *  
 *      Allocates space for and creates an measure block entry for a new
 *      measure block.  Returns the measure block number
 */

PRIVATE WORD alloc_mblk_entry (BLK_ENTRY_TBL *mbet, PSYM * sym, STS &sts)
    {
    WORD             mb_idx;            
    MBLK_ENTRY       *mb_entry;     

  /*allocate a measure block index*/
    mb_idx = (WORD)mbet->alloc(sts);                
    if (!sts.ok()) return (0);

  /*create the entry and put it in the table*/
    mb_entry = new MBLK_ENTRY (sym, (INT) YES);
    mbet->set(mb_idx, mb_entry, sts);       
    if (!sts.ok())
        {
        delete mb_entry;
        mbet->free(mb_idx, sts);
        return(0);
        }

  /*return the index*/
    return (mb_idx);
    }

/*-h- VOID PAT_VMS20_FCT::reset_new()
 *
 *      This looks at the PSYM_DSP for the function and resets the is_not_new
 *      flag in it to indicate that the function should no longer be
 *      considered changed. This flag gets checked in the incremental
 *      traversal and is used to set the new_blk flag for the correct
 *      blocks in the BLK_USE structure. The flag gets set to 0 <meaning it
 *      is new> in the constructor and gets reset to 1 here.
 *
 *      Note: There are two important PSYM_DSP's to set the flag in. One is
 *      local to the function and one is in the symbol table. I need to set
 *      the conflict flag in both of them. new_val is the global one,
 *      dsp_data.dsp_val is the local.
 *
 */
VOID PAT_VMS20_FCT::reset_new() {
    WORD conflict_temp;
    PSYM_DSP *new_val;
    PSYM *sym;

    if (dsp_data.dsp_val)
        if ((sym=(PSYM *)pc_info->find_sym(dsp_data.name)))
            if ((new_val=(PSYM_DSP *)(sym->val))) {
                conflict_temp = dsp_data.dsp_val->conflict_flags();
                dsp_data.dsp_val->conflict_flags(conflict_temp | is_not_new);
                new_val->conflict_flags(conflict_temp | is_not_new);
                if(debug_sq && (!cmf_test))
                    printf("Reset the is_not_new flag from reset_new, \
conflict_flags is now %d\n", dsp_data.dsp_val->conflict_flags());
            } else {
                if(debug_sq && (!cmf_test))
                    printf("PAT_VMS20_FCT::reset_new() not executed because of null new_val.\n"); }
        else {
            if(debug_sq && (!cmf_test))
                printf("PAT_VMS20_FCT::reset_new() not executed because of null sym.\n"); }
    else 
        if(debug_sq && (!cmf_test))
            printf("PAT_VMS20_FCT::reset_new() not executed because of null dsp_data.dsp_val.\n");

    }

/*-h- VOID PAT_VMS20_FCT::use(VOID *&, STS &sts)
 *                                           
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for dsp macros declared in the 
 *      'define dp vms20...' statement.
 *      If dsp function call is present , makes the input blocks
 *      for the functions' parameters
 */

VOID PAT_VMS20_FCT::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;

    INPUT_BLOCK     *iblock = NULL;        
    WORD             ib_idx = 0;            // Input block # 
    BLK_ENTRY       *ib_entry = NULL;     

    OUTPUT_BLOCK    *oblock = NULL;
    WORD             ob_idx = 0;            // Output block #
    LWORD            ob_size;

    PSYM            *osym; 
    PSYM_DSP        *ob_sym;


  //assume good status 
    use_sts.clear();

    //------------- Declare symbol for dsp macro & set its val = PAT_VMS20_FCT.dsp_val

    sym = pc_info->declare_sym(dsp_data.name, sts);
    CHECK_STS;
    PSYM_DSP *new_val = new PSYM_DSP (*(dsp_data.dsp_val), sym);
    sym->val = new_val; 

    //------------- See if there is an dsp function defined - There's no input or output block if not.
    if (dsp_data.dsp_val->info_block())
        {
        ib_idx = alloc_iblk_entry(&vms20i, sym, sts);
        CHECK_STS;

        //------------- Set up the input block inside the PSYM_DSP for the macro symbol

        new_val->input_blk_no(ib_idx);
        iblock = new_val->input_block();

        //------------- Define & set up the output block if 'into <name>...' hasn't been used

        if (!(ob_idx = new_val->output_blk_no()))              // No 'into <name>...    
            {
            ob_idx = alloc_oblk_entry (&vms20o, sym, sts);
            CHECK_STS;

            new_val->output_blk_no(ob_idx); 
    
            if (iblock)
                ob_size = (LWORD)iblock->oblk_size();
            else
                ob_size = (LWORD)dim;
    
            if (ob_size)
                oblock = new OUTPUT_BLOCK(ob_size, (LWORD)ob_idx);
            new_val->output_block(oblock);
            }
        else if ((osym = new_val->output_ptr()))
            {
            ob_sym = (PSYM_DSP *)osym->val;
            ob_idx = ob_sym->output_blk_no();
            }
        iblock->output_start(ob_idx);
        }
    if(debug_sq && (!cmf_test))
        printf("PAT_VMS20_FCT::use Macro %s IBLK # %d OBLK # %d\n",
                sym->name(), ib_idx, ob_idx);
    else if (debug_sq)
        printf("PAT_VMS20_FCT::use Macro %s\n", sym->name());

    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }

/*-h- VOID PAT_VMS8_FCT::reset_new()
 *
 *      This looks at the PSYM_DSP for the function and resets the is_not_new
 *      flag in it to indicate that the function should no longer be
 *      considered changed. This flag gets checked in the incremental
 *      traversal and is used to set the new_blk flag for the correct
 *      blocks in the BLK_USE structure. The flag gets set to 0 <meaning it
 *      is new> in the constructor and gets reset to 1 here.
 *
 *      Note: There are two important PSYM_DSP's to set the flag in. One is
 *      local to the function and one is in the symbol table. I need to set
 *      the conflict flag in both of them. new_val is the global one,
 *      dsp_data.dsp_val is the local.
 *
 */
VOID PAT_VMS8_FCT::reset_new()
    {
    WORD conflict_temp;
    PSYM_DSP *new_val;
    PSYM *sym;

    if (dsp_data.dsp_val)
        {
        if ((sym=(PSYM *)pc_info->find_sym(dsp_data.name)))
            {
            if ((new_val=(PSYM_DSP *)(sym->val)))
                {
                conflict_temp = dsp_data.dsp_val->conflict_flags();
                dsp_data.dsp_val->conflict_flags(conflict_temp | is_not_new);
                new_val->conflict_flags(conflict_temp | is_not_new);
                if(debug_sq && (!cmf_test))
                    printf("Reset the is_not_new flag from reset_new, \
                        conflict_flags is now %d\n", dsp_data.dsp_val->conflict_flags());
                }
            else
                {
                if(debug_sq && (!cmf_test))
                    printf("PAT_VMS8_FCT::reset_new() not executed because of null new_val.\n"); 
                }
            }
        else
            {
            if(debug_sq && (!cmf_test))
                printf("PAT_VMS8_FCT::reset_new() not executed because of null sym.\n");
            }
        }   
    else 
        if(debug_sq && (!cmf_test))
            printf("PAT_VMS8_FCT::reset_new() not executed because of null dsp_data.dsp_val.\n");
    }

/*-h- VOID PAT_VMS8_FCT::use(VOID *&, STS &sts)
 *                                           
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for dsp macros declared in the 
 *      'define dp vms8...' statement.
 *      If dsp function call is present , makes the meas blocks, input blocks &
 *      output blocks for the functions' parameters
 */

VOID PAT_VMS8_FCT::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;

    VMS8_MBLOCK     *mblock = 0;
    WORD             mb_idx = 0;

    INPUT_BLOCK     *iblock = NULL;        
    WORD             ib_idx = 0;            // Input block # 
    BLK_ENTRY       *ib_entry = NULL;     

    OUTPUT_BLOCK    *oblock = NULL;
    WORD             ob_idx = 0;            // Output block #
    LWORD            ob_size;

    PSYM            *osym; 
    PSYM_DSP        *ob_sym;

  //assume good status 
    use_sts.clear();

    //------------- Declare symbol for dsp macro & set its val = PAT_VMS8_FCT.dsp_val

    sym = pc_info->declare_sym(dsp_data.name, sts);
    CHECK_STS;
    PSYM_DSP *new_val = new PSYM_DSP (*(dsp_data.dsp_val), sym);
    sym->val = new_val; 

    //------------- See if there is a meas block defined, or a finfo that would force a 
    //                  measure block.  If there is, allocate the mblock #
    if (new_val->meas_block())
        {
        mb_idx = alloc_mblk_entry(&vms8m, sym, sts);
        CHECK_STS;
        new_val->meas_blk_no(mb_idx);
        dsp_data.dsp_val->meas_blk_no(mb_idx);
        }

    //------------- See if there is an dsp function defined - There's no input or output block if not.
    if (dsp_data.dsp_val->info_block())
        {
        ib_idx = alloc_iblk_entry(&vms8i, sym, sts);
        CHECK_STS;
        new_val->meas_block()->vms8_input_adr = ib_idx;
        dsp_data.dsp_val->meas_block()->vms8_input_adr = ib_idx;

        //------------- Set up the input block inside the PSYM_DSP for the macro symbol

        new_val->input_blk_no(ib_idx);
        dsp_data.dsp_val->input_blk_no(ib_idx);
        iblock = new_val->input_block();

        //------------- Define & set up the output block if 'into <name>...' hasn't been used

        if (!(ob_idx = new_val->output_blk_no()))              // No 'into <name>...    
            {
            ob_idx = alloc_oblk_entry (&vms8o, sym, sts);
            CHECK_STS;

            new_val->output_blk_no(ob_idx); 
            dsp_data.dsp_val->output_blk_no(ob_idx); 
    
            if (iblock)
                ob_size = (LWORD)iblock->oblk_size();
            else
                ob_size = (LWORD)dim;
    
            if (ob_size)
                oblock = new OUTPUT_BLOCK(ob_size, (LWORD)ob_idx);
            new_val->output_block(oblock);
            dsp_data.dsp_val->output_block(oblock);
            }
        else if ((osym = new_val->output_ptr()))
            {
            ob_sym = (PSYM_DSP *)osym->val;
            ob_idx = ob_sym->output_blk_no();
            }
        iblock->output_start(ob_idx);
        }
    if(debug_sq && (!cmf_test))
        printf("PAT_VMS8_FCT::use Macro %s IBLK # %d,  OBLK # %d, MBLK # %d\n",
                sym->name(), ib_idx, ob_idx, mb_idx);
    else if (debug_sq)
        printf("PAT_VMS8_FCT::use Macro %s\n", sym->name());

    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- VOID DSP_PDATA::unuse_vms_fct()
 *                                           
 *      Deletes the entry in the pattern symbol table for dsp macros declared in the 
 *      'define dp vms20...' or 'define dp vms8...' statement.
 */

VOID DSP_PDATA::unuse_vms_fct()
    {                           
    PSYM_DSP   *psym = dsp_val;
    WORD        idx = 0;
    BLK_ENTRY   *ibe;
    BLK_ENTRY   *obe;
    BLK_ENTRY   *mbe;
    BLK_ENTRY_TBL   *ibet = &vms20i;
    BLK_ENTRY_TBL   *obet = &vms20o;
    BLK_ENTRY_TBL   *mbet = &vms8m;
    WORD        vms_type = 20;
    BOOL        iblock_present = NO;
    BOOL        oblock_present = NO;
    BOOL        mblock_present = NO;
    STS         sts;
    
    if (psym)
        { 
        psym->conflict_flags(0);
        if (psym->input_block())
            {
            idx = psym->input_blk_no();
            iblock_present = YES;
            delete psym->input_block();
            psym->input_block(0);
            }
        if (psym->output_block())   
            {
            oblock_present = YES;
            delete psym->output_block();
            psym->output_block(0);
            }

        if (psym->udata()->ucode == VMS8_UCODE_TYP)     // Default is vms20 (see inits)
            {
            ibet = &vms8i;
            obet = &vms8o;
            vms_type = 8;
            }

        if (iblock_present)
            {
            psym->input_blk_no(0);

            if (vms_type == 8)
                pc_info->zero_8iblk_use(idx); 
            else
                pc_info->zero_20iblk_use(idx); 

            if ((ibe = (*ibet)[idx]))
                {
                if (!cmf_test && debug_sq)
                    printf("DEALLOCATING VMS%d IBLK # %d BLK_ENTRY ADDR %04X\n", 
                           vms_type, idx, (int)ibe);
                delete ibe;
                ibet->free(idx, sts);
                if (oblock_present)
                    {
                    idx = psym->output_blk_no();
                    if ((obe = (*obet)[idx]))
                        {
                        if (!cmf_test && debug_sq)
                            printf("DEALLOCATING VMS%d OBLK # %d BLK_ENTRY ADDR %04X\n", 
                                   vms_type, idx, (int)obe);
                        delete obe;
                        obet->free(idx, sts);
                        if (vms_type == 8)
                            {
                            idx = psym->meas_blk_no();
                            if ((mbe = (*mbet)[idx]))
                                {
                                delete mbe;
                                mbet->free(idx, sts);
                                if (!cmf_test && debug_sq)
                                    printf("DEALLOCATING VMS%d MBLK # %d BLK_ENTRY ADDR %04X\n", 
                                           vms_type, idx, (int)mbe);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

/*-h- VOID DSP_PDATA::print_vms_fct(UCODE_DATA *ucode_data, LCOUNT dim, TEXT *output_name, STRM &strm, STS &sts)
 *                                           
 *      UCODE_DATA  *ucode_data - pointer to vmsxx info structure
 *      WORD        &dim        - declared dimension for the function output
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a vms function definition
 */

VOID DSP_PDATA::print_vms_fct (UCODE_DATA *ucode_data, LCOUNT dim, TEXT *output_name, STRM &strm, STS &sts)
    {                           
    FCT_INFO    *fct;
    TEXT        *oname;

    fct = dsp_val->info_block();

    strm.printf("%s Function Definition: %s\n", ucode_data->txt(sts),
                     name);

    if (fct)    // ------------ Print out the DSP56K Function information ---------------
        fct->print(strm, sts);
    else
        strm.printf("\tFunction: NONE DEFINED\n");

    print(strm, sts);

    if (output_name)    // ------------ Display the output block info -------------------------
        oname = output_name;
    else   
        oname = name;

        strm.printf("\tOutput Block: %s[%d]\n", oname, dim);

    }
/*-h- VOID DSP_PDATA::print_vms_blk(UCODE_DATA *ucode_data, LCOUNT dim, STRM &strm, STS &sts)
 *                                           
 *      UCODE_DATA  *ucode_data - pointer to vmsxx info structure
 *      WORD        &dim        - declared dimension for the function output
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a vms8 output block definition
 */

VOID DSP_PDATA::print_vms_blk(UCODE_DATA *ucode_data, LCOUNT dim, STRM &strm, STS &sts)
    {                           
    strm.printf("%s Output Block Definition: %s[%d]\n", ucode_data->txt(sts),
                     name, dim);
    }
/*-h- VOID PAT_VMS20_FCT::parse(PAT_STYPE clev, VOID *&, STS &sts)
 *
 *      PAT_STYPE  clev   - the scope of this statement.
 *      VOID *&           - data required by the use() method for this
 *                           statement that is not contained in DSP_PDATA. (not used)
 *      STS        &sts   - returned status 
 *
 *      Parses 'define dp vms20 <pin_no> function' statement. Creates DSP_PDATA object 
 *      to represesnt vms20 microcode and function declared in the statement. All the 
 *      information about microcode and dsp function is kept in PSYM_DSP object.
 *      If dsp function is present , looks up the name of the function in the dsp_func 
 *      symbol table created while processing 'use dsp_function' statement.
 *      The beginning of the statement 'define dp vms20 <chan_no> function'
 *      is assummed to have been already read. 
 *
 *      The syntax of the statement:
 *
 *      define dp vms20 [<chan_no>] function <name> [<dim>] = <ucode_list> [,<dsp_call>] 
 *      <chan_no>    => positive integer;
 *      <ucode_list> => ucode [,ucode] ...
 *      <dsp_call>   => dsp_fct(arguments) [into<name>[[<int>]]]
 *
 *      NOTE:  By the time we get here we have already parsed: 
 *              'define dp vms8 <pin_no> function' and are looking for <name>
 */
VOID PAT_VMS20_FCT::parse (PAT_STYPE  clev, VOID *&, STS &sts)
    {                          
    DSP_FUNC       *func  = NULL;           // pointer to dsp function in the dsp symbol table
    VMS20_UCODE    *mcode = NULL;           //pointer to ucode_list
    WORD            oblk_number = 0;
    WORD            conflict = 0;
    PSYM            *out_sym = 0;
    PSYM_DSP        *psym;
    INPUT_BLOCK     *iblock;

    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && (clev != PAT_MOD_STMT) 
                                  && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }

    get_macro_name(dsp_data, dim, sts);             // 'function <name> [<dim>]' parsed
    if(!sts.ok())
        return;

    // Get the ucode, and if there is an IDENT left over assume its a dsp function
    mcode = new VMS20_UCODE;
    if((mcode->get_ucode_instructions (&conflict, NO, sts)) && !(conflict & TYPE1_CONFLICT))
        {
        func = get_dsp_func(sts);                   // '<dsp_fct> (args...)' parsed
        if(!sts.ok() || !func)
            return;

        if ((out_sym = get_output_block(dim, sts)))    // 'into <name> [<dim>]' parsed
            {
            psym = (PSYM_DSP *)out_sym->val;
            if (psym->oblk_size() == 0)
                {
                delete mcode;
                sts.error(GENERIC, "Destination function has no output block");
                return;
                }
            if ((!(psym->psym_type() == DSP_PTYPE)) || (!out_sym->defined()) || (psym->udata()->ucode != VMS20_UCODE_TYP))
                {
                delete mcode;
                sts.error(GENERIC, "Undefined vms20 function");
                return;
                }

            strcpy(output_name, out_sym->name());
            oblk_number = psym->output_blk_no();
            }
        else                   // make the output block name the same as macro name
            {
            strcpy(output_name,dsp_data.name );                                    
            if (!dim)
                dim = 1;
            }   

        // Add in CPY_DSPCMD for dsp fct call and add type1 conflict flag
        mcode->cpy_sel = CPY_DSPCMD;
        conflict |= TYPE1_CONFLICT;

        //Create the input block from the parsed parameters
        iblock = make_inputs(func->finfo, dim, sts);  // Create actual iblock

        // Check the status because the make inputs could fail with
        //   bad arguments.
        if(!sts.ok())
            return;

        // create PSYM_DSP symbol for the macro
       dsp_data.dsp_val = new PSYM_DSP(ucode_data, mcode, func->finfo, oblk_number, 
                                        out_sym, iblock);
        }   
    else       // create PSYM_DSP symbol for the macro without dsp call
        dsp_data.dsp_val = new PSYM_DSP(ucode_data, mcode, NULL, NULL);

    dsp_data.dsp_val->conflict_flags(conflict);
    }

/*-h- VOID PAT_USE_DSP::parse(PAT_STYPE clev, VOID *&, STS &sts)
*  
*    PAT_STYPE  clev           - the scope of this statement.
*    VOID     *&               - data required by the use() method for this
*                                   statement that is not contained in DSP_PDATA. 
*                                  (not used)
*    STS        &sts           - returned status
*              
*   Parses 'use dsp_functions' statement;             
*   Checks the pathname of a dsp functions file
*
*   The syntax of the stetement:
*  
*       use dsp_function <pathname>
*       
*       <pathname> => pathname of a dsp functions file
*/
VOID PAT_USE_DSP::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {                        
    TEXT                    *use_path; 
    TEXT                    dir_path[MAXPATHLEN]; 
    FILENAME                f;


    // check the scope

    if( (clev != PAT_MOD_STMT) && (clev !=  NEW_MODULE_SCOPE))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }


    // take the dsp file name from the current line

    if(!pat_need(L_SCON,sts))
        return;

    // NOTE: the name assigned to dsp_use_val.name may be the name of
    // of a non-existent file.  the call to locate_module below
    // figures out the actual path after searching various directories. 
    // see editor/cmanag.cxx for definition of locate_module()
                      
    use_path = dsp_use_val.name = strmake(curval.vals.str.sptr);
    dsp_use_val.name_pos = curval.pos;

    if (cmf_test)
        f = strcpy (dir_path, use_path);
    else
        f = locate_module (use_path, dir_path, cur_mod);

    if (!f.exists())
        {
        sts.error (CANT_USE_MODULE, "Cannot locate file %s\n", use_path);
        return;
        }
    f.full_path (dir_path, sts);     // full_path: FILENAME method 

    // in the previous version, full_path was returned by get_pathname_stat
    // which stored the name in a private buffer
    // now it is allocated by new but not ever deallocated since
    // there is no destructor for the PAT_USE_DSP class.
    // if desirable, a destructor can be provided that deletes the
    // the full_path member

    full_path = str_make (dir_path); // full_path: PAT_DSP_USE member
    if (!sts.ok())
        {
        sts.error (CANT_USE_MODULE, "Cannot locate file %s", use_path);
        return;
        }
     if (!f.is_reg())
        sts.error (INVALID_MODULE, "Cannot use file %s", use_path);

    }

/*-h- VOID PAT_VMS20_BLK::parse(PAT_STYPE clev, VOID *&, STS &sts)
 *
 *      PAT_STYPE  clev           - the scope of this statement.
 *
 *      VOID *&                   - data required by the use() method for this
 *                                   statement that is not contained in DSP_PDATA. 
 *                                  (not used)
 *
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp vms20 <chan_no> block' statement.
 *      Looks up the name of the block in the common symbol
 *      table for the pattern. The beginning of the statement 
 *      'define dp vms20 <chan_no> block' is assummed
 *      to have been already read. 
 *
 *      The syntax of the stetement:
 *
 *      define dp vms20 <chan_no> block [<dim>] as <name> 
 *
 *      <chan_no>    => positive integer
 *      <dim>        => positive integer
 *      <name>       => any id
 */

VOID PAT_VMS20_BLK::parse (PAT_STYPE  clev, VOID *&, STS &sts)
    {                          
    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && 
       (clev != PAT_MOD_STMT) && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }

    // check for dimension of output block
    if (!(dim = pat_get_dimension(sts)))
        dim = 1;
    if(!sts.ok())
        return;

    // get the name of the block
    if(!pat_need_id("as",sts))
        return;

    if(!pat_need(L_IDENT,sts))
        return;

    strcpy(dsp_data.name, curval.vals.id);

    // create PSYM_DSP symbol for the macro
    dsp_data.dsp_val = new PSYM_DSP(ucode_data, NULL, NULL, NULL);
    }
 
/*-h- VOID PAT_VMS20_BLK::use(VOID *&, STS &sts)
 *                                           
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for dsp macros declared in the 
 *      'define dp vms20 block...' statement.
 */

VOID PAT_VMS20_BLK::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;
    WORD             ib_idx = 0;            // Input block # 
    OUTPUT_BLOCK    *oblock = NULL;
    WORD             ob_idx = 0;            // Output block #

    //assume good status 
    use_sts.clear();
    //------------- Declare symbol for dsp macro & set its val = PAT_VMS20_FCT.dsp_val

    sym = pc_info->declare_sym(dsp_data.name, sts);
    CHECK_STS;
    PSYM_DSP *new_val = new PSYM_DSP (*(dsp_data.dsp_val), sym);
    sym->val = new_val; 

    //------------- Define & set up the output block 

    ob_idx = alloc_oblk_entry (&vms20o, sym, sts);
    CHECK_STS;
                  
    new_val->output_blk_no(ob_idx); 

    if (dim)
        oblock = new OUTPUT_BLOCK(dim, (LWORD)ob_idx);

    new_val->output_block(oblock);

    if(debug_sq && (!cmf_test))
        printf("PAT_VMS20_BLK::use Macro %s OBLK # %d\n",
                sym->name(), ob_idx);
    else if (debug_sq)
        printf("PAT_VMS20_BLK::use Macro %s\n", sym->name());

    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- VOID PAT_USE_DSP::use (VOID *&, STS &sts)
 *
 *   VOID   *&               - data that is not contained in DSP_PDATA. 
 *                                  (not used)
 *   STS     &sts            - returned status
 *
 *   The use() method of PAT_USE_DSP
 *   Reads in the dsp functions code file, and creates entries 
 *   in the modules' dsp functions symbol table for every dsp function read.
*/

VOID PAT_USE_DSP::use (VOID *& , STS &sts)
    {
    FILE *input_file;
    LWORD   i = 0;
    FCT_INFO *finfo;
    COUNT retval = 0;
    LWORD remainder;
    LWORD rem_ptr;
    DSP_FUNC *dsp;

  //assume no errors during use 
    use_sts.clear();

  //declare the dsp library itself 
    pc_info->declare_dsp_lib (full_path, sts); 
    if (!sts.ok()) 
        { 
        use_sts.set (sts);
        return;
        }

    if (!(input_file = ltxhome_fopen(full_path,"r")))
        {
        sts.error(CANT_USE_MODULE, "Can not open file %s  for reading", full_path);
        use_sts.set (sts);
        return;
        }

    dsp_use_val.header = new DSPFILE_HDR;
                   
    if (!(fread(dsp_use_val.header,sizeof(DSPFILE_HDR),1,input_file)) ||
        dsp_use_val.header->version_number != DSP_VERSION_NUMBER ||
        dsp_use_val.header->signature != DSP_SIGNATURE)
        {
        fclose (input_file);
        sts.error(CANT_USE_MODULE, "Can not use module %s" , full_path);
        use_sts.set (sts);
        return;
        }

    // read in dsp functions images 
    dsp_use_val.header->dsp_load_image = new TEXT[dsp_use_val.header->sizeof_dsp_load_image];
    if (!(fread(dsp_use_val.header->dsp_load_image, (int)(dsp_use_val.header->sizeof_dsp_load_image),1,input_file)))
        {
        sts.error(CANT_USE_MODULE, "load image file too short");
        use_sts.set (sts);
        return;
        }

     pc_info->pm_hdr().size_of_dsp_image_file=dsp_use_val.header->sizeof_dsp_load_image;

    // read in function_info's and place them into 
    // symbol table for dsp functions
    for (i=0; i< dsp_use_val.header->number_of_measure_functions; i++)
        {               
        finfo = new FCT_INFO;
        if (!fread(finfo,sizeof(FCT_INFO),1,input_file))
            {
            retval = CANT_USE_MODULE;
            break;                   
            }
        dsp = pc_info->declare_dsp(finfo->name, sts);
        if (!sts.ok()) 
            {
            use_sts.set (sts);
            return;
            } 

        // assign the finfo to dsp symbol in the table
        dsp->finfo = finfo;
        finfo->header_pointer = dsp_use_val.header;
        remainder = finfo->sizeof_record - sizeof(FCT_INFO);

        rem_ptr = (LWORD) new char[(int)remainder];
        finfo->order_list = (IOT_TYPE *) rem_ptr;

        rem_ptr += finfo->number_of_iots * sizeof(IOT_TYPE);
        finfo->input_parms = (INPUT_PARAMETERS *) rem_ptr;

        rem_ptr += finfo->number_of_inputs * sizeof(INPUT_PARAMETERS);
        finfo->output_parms = (OUTPUT_PARAMETERS *) rem_ptr;
    
        rem_ptr += finfo->number_of_outputs * sizeof(OUTPUT_PARAMETERS);
        finfo->transforms = (TRANSFORMATIONS *) rem_ptr;

        rem_ptr += finfo->number_of_transformations * sizeof(TRANSFORMATIONS);
        finfo->expressions = (E_TERM *) rem_ptr;
    
        rem_ptr += finfo->number_of_transformation_terms * sizeof(E_TERM);
        finfo->procs = (PROC *) rem_ptr;

        rem_ptr += finfo->number_of_transformation_procs * sizeof(PROC);
        finfo->arguments = (ARG_LIST *) rem_ptr;

        fread( (VOID *)(finfo->order_list), (int)remainder, 1, input_file );

        dsp_convert_dims( finfo->number_of_outputs, finfo->output_parms, finfo->expressions, finfo->procs, finfo->arguments );
        dsp_convert_trans( finfo->number_of_transformations, finfo->transforms, finfo->expressions, finfo->procs, finfo->arguments );
        }  // end of reading in finfos

    retval |= fclose(input_file);

    // if there was an error unload dsp functions
    if (retval)
        {                               
        // undecl dsp symbols and remove all finfo
        for (dsp = pc_info->get_dsp_table()->iterate(); dsp;pc_info->get_dsp_table()->next())
            {                     
            dsp->flags = (dsp->flags & ~DECL_DEFINED);             
            delete dsp->finfo;
            dsp->finfo = NULL;
            } // end of for loop

        // remove header and functions code
        delete dsp_use_val.header->dsp_load_image;
        dsp_use_val.header->dsp_load_image = NULL;
        delete dsp_use_val.header;
        dsp_use_val.header = NULL;
        return;
        } // end of unload dsp functions

    //save the name of the dsp file
    ((PMOD_BUFF *)pc_info)->set_dsp_file_name(dsp_use_val.name);

    return;
    }      

/*-h-   VOID PAT_USE_DSP::unuse (PAT_STMT *s)  
 *  
 *      PAT_STMT        *s      - use dsp_function statement 
 * 
 *      unuse removes this declaration of the dsp library.  The dsp functions 
 *      themselves are removed by the normal mechanisms for unusing declarations 
 *      made by a statement.  The dsp library itself requires a special mechanism 
 *      because of the restrictions on the 'use dsp_functions' statement (only 
 *      one allowed per module and all must be the same) 
 */ 
 
VOID PAT_USE_DSP::unuse (PAT_STMT *s) 
    { 
    prog_info->unuse_dsp_lib (s); 
    }

/*-h- VOID PAT_USE_DSP::print (STRM &strm, STS & sts)
 *
 *      STRM       &strm  -  stream file for printing
 *      STS        &sts   - returned status; not used
 *      
 *      Print method of PAT_USE_DSP class
 */
VOID PAT_USE_DSP::print (STRM &strm, STS &)
    {
    DSP_FUNC     *dsp_func;
    DSP_FUNC_TBL *dsp_table;

    if (!cmf_test)
        strm.printf("DSP Functions file : %s\n\n", full_path);
    dsp_table = pc_info->get_dsp_table();
    for(dsp_func = dsp_table->iterate(); dsp_func; dsp_func = dsp_table->next())
        strm.printf("\tFunction: %s, Symbol %s, # Inputs %d, # Outputs %d, % Transforms %d, Code Adr %04X\n",
                        dsp_func->finfo->name, dsp_func->finfo->symbol_name, dsp_func->finfo->number_of_inputs,
                        dsp_func->finfo->number_of_outputs, dsp_func->finfo->number_of_transformations,
                        dsp_func->finfo->pointer_to_code);
    }


/*-h-   TEXT *PSYM_DSP::decl_txt () 
 * 
 *      Returns a short (one line) textual description of the dsp symbol 
 */ 
 
TEXT *PSYM_DSP::decl_txt() 
    { 
    static TEXT dtxt[150];
    TEXT        dsp_typ[20]; 
    TEXT        function[20];
    TEXT        ucode[20];
    TEXT        typ[20];
 
    if (ucode_data->ucode == VMS8_UCODE_TYP) 
        strcpy (dsp_typ, " vms8"); 
    else 
        strcpy (dsp_typ, "vms20"); 
 
    if (microcode) 
        strcpy (ucode, "   <ucode>"); 
    else 
        strcpy (ucode, "<no ucode>");
 
    if (finfo) 
        sprintf (function, "function %s", finfo->name); 
    else 
        strcpy (function, "no function"); 
 
    if (!finfo && oblk) 
        strcpy (typ, "block"); 
    else 
        strcpy (typ, "funct");

    if (decl) 
        sprintf (dtxt, "%s %s %s (%s %s) %s", 
                 dsp_typ, typ, decl->name(), ucode, function, decl->flag_txt()); 
    else 
        sprintf (dtxt, "%s %s (%s %s)", 
                dsp_typ, typ, ucode, function); 
    return (dtxt); 
    }
    
/*-h- VOID PSYM_DSP::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints information about a PSYM_DSP symbol.
 */

VOID PSYM_DSP::print (STRM &strm, STS &sts)
    {                           
    if (microcode)
        {
        if(ucode_data->ucode == VMS8_UCODE_TYP) 
            {
            vms8_mcode()->print(ucode_data->dev_num, strm, sts);
            }
        else if(ucode_data->ucode == VMS20_UCODE_TYP)    
            {
            vms20_mcode()->print(ucode_data->dev_num, strm, sts);
            }
        else 
            strm.printf ("Unknown microcode type in psym_dsp\n");
        }   
    else
        strm.printf ("\tMicrocode ptr is null\n");

    strm.printf("Conflict flags = [%02X]\n", conflict_data);

    if (finfo)
        finfo->print(strm, sts);
    else
        strm.printf ("Finfo ptr is null\n");

    if(debug_sq && !cmf_test)
        {
        strm.printf("INPUT BLOCK # %d\n", iblk_no);
        if (iblk)
            iblk->print (strm);

        if(ucode_data->ucode == VMS8_UCODE_TYP) 
            {
            strm.printf("MEASURE BLOCK # %d\n", mblk_no);
            if (mblk)
                mblk->print (strm);
            }

        strm.printf("OUTPUT BLOCK # %d\n", oblk_no);

        if (oblk)
            oblk->print(strm);

        else if (oblk_ptr)
            {
            strm.printf ("OUTPUT SYMBOL FOUND:\n");
            oblk_ptr->print(strm, sts);
            }
        }
    }

/*-h- VOID DSP_PDATA::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints information about a DSP_PDATA symbol.
 */

VOID DSP_PDATA::print (STRM &strm, STS &sts)
    {                           
    strm.printf ("\nDSP Symbol Reference:   [ %s ] --------------------------\n", name);
    dsp_val->print(strm, sts);
    strm.printf ("\nEnd of Symbol Reference ---------------------------------------\n\n");
    }
/*-h- VOID PAT_VMS8_FCT::parse(PAT_STYPE clev, VOID *&use_info, STS &sts)
 *
 *      PAT_STYPE  clev       - the scope of this statement.
 *      VOID *&    use_info   - data required by the use() method for this
 *                               statement that is not contained in DSP_PDATA.  (not used)
 *      STS        &sts       - returned status 
 *
 *      Parses 'define dp vms8 <pin_no> function' statement. Creates DSP_PDATA object 
 *      to represesnt vms8 microcode and function declared in the statement. All the 
 *      information about microcode and dsp function is kept in PSYM_DSP object.
 *      If dsp function is present , looks up the name of the function in the dsp_func 
 *      symbol table created while processing 'use dsp_function' statement.
 *      The beginning of the statement 'define dp vms8 <chan_no> function'
 *      is assummed to have been already read. 
 *
 *      The syntax of the statement:
 *
 *      define dp vms8 [pin_no] function <name> [<dim>] = <ucode_list> [,<dsp_call>] 
 *                                               [,<meas_list>] [into <name> {[<int>]} ]
 *                              
 *      <pin_no>     => integer;
 *      <ucode_list> => ucode [,ucode] ...
 *      <meas_list>  => meas_ucode [,meas_ucode] ...
 *      <dsp_call>   => dsp_fct(arguments) [into<name>[[<int>]]]
 *
 *      NOTE:  By the time we get here we have already parsed: 
 *              'define dp vms8 <pin_no> function' and are looking for <name>
 */

VOID PAT_VMS8_FCT::parse (PAT_STYPE  clev, VOID *& /*use_info*/, STS &sts)
    {                          
    DSP_FUNC       *func  = NULL;           // pointer to dsp function in the dsp symbol table
    VMS8_UCODE    *mcode = NULL;           //pointer to ucode_list
    WORD            oblk_number = 0;
    VMS8_MBLOCK    *mblock = NULL;           //pointer to ucode_list
    BOOL            result = NO;                 
    WORD            conflict = 0;
    PSYM            *out_sym = 0;
    PSYM_DSP        *psym;
    INPUT_BLOCK     *iblock = NULL;

    // check the scope
    if( (clev != PAT_START_STMT) && (clev != PAT_SCOPE_STMT) && (clev != PAT_MOD_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }

    // get id of a macro <fname>
    get_macro_name(dsp_data, dim, sts);                 // 'function <name> [<dim>]' parsed
    if(!sts.ok())
        return;

    // get the microcodes                        
    mcode = new VMS8_UCODE;
    if (mcode->get_ucode_instructions ( &mblock, &conflict, NO, sts))
        { 
        if (!sts.ok())
            return;
        func = get_dsp_func(sts);                       // '<dsp_fct> (args...)' parsed
        if(!sts.ok())
            return;

        if (func && (!mblock))
            mblock = new (VMS8_MBLOCK);
       
        // check for an output block name and dimension
        if ((out_sym = get_output_block(dim, sts)))       // 'into <name> [<dim>]' parsed
            { 
            if (!sts.ok())
                return;
            psym = (PSYM_DSP *)out_sym->val;
            if ((!(out_sym->val->psym_type() == DSP_PTYPE)) || (!out_sym->defined()) || 
                                              (psym->udata()->ucode != VMS8_UCODE_TYP))
                {
                delete mcode;
                if (mblock)
                    delete mblock;
                sts.error(GENERIC, "Undefined vms8 function");
                return;
                }
            if (psym->oblk_size() == 0)
                {
                delete mcode;
                if (mblock)
                    delete mblock;
                sts.error(GENERIC, "Destination function has no output block");
                return;
                }
            strcpy(output_name, out_sym->name());
            oblk_number = psym->output_blk_no();
            }
        else                   // make the output block name the same as macro name
            {
            strcpy(output_name,dsp_data.name );                                    
            if (!dim)
                dim = 1;
            }   
        }
    if (func)
        {
        //Create the input block from the parsed parameters
        iblock = make_inputs(func->finfo, dim, sts);  // Create actual iblock

        // Don't assume the make inputs will succeed
        if (!sts.ok())
            return;

        dsp_data.dsp_val = new PSYM_DSP(ucode_data, mcode, mblock, func->finfo, 
                                       oblk_number, out_sym, iblock);
        }
    else
        dsp_data.dsp_val = new PSYM_DSP(ucode_data, mcode, mblock, (FCT_INFO *) NULL, (WORD) NULL, NULL);

    dsp_data.dsp_val->conflict_flags(conflict);
    }
 
/*-h- VOID PAT_VMS8_BLK::parse(PAT_STYPE clev, VOID *&use_info, STS &sts)
 *
 *      PAT_STYPE  clev           - the scope of this statement.
 *
 *      VOID *&    use_info       - data required by the use() method for this
 *                                   statement that is not contained in DSP_PDATA. 
 *                                  (not used)
 *
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp vms8 <pin_no> block' statement.
 *      Looks up the name of the block in the common symbol
 *      table for the pattern.
 *
 *      The syntax of the stetement:
 *
 *      define dp vms8 <pin_no> block [<dim>] as <name> 
 *
 *      <pin_no>     => integer
 *      <dim>        => integer
 *      <name>       => any id
 */

VOID PAT_VMS8_BLK::parse (PAT_STYPE  clev, VOID *& /*use_info*/, STS &sts)
    {                          
    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && 
       (clev != PAT_MOD_STMT) && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }

    // check for dimension of output block
    if (!(dim = pat_get_dimension(sts)))
        dim = 1;
    if(!sts.ok())
        return;

    // get the name of the block
    if (!pat_need_id("as", sts))
        return;

    if (!pat_need(L_IDENT, sts))
        return;

    strcpy(dsp_data.name, curval.vals.id);     // copy the name

    // create PSYM_DSP symbol for the macro
    dsp_data.dsp_val = new PSYM_DSP(ucode_data, NULL, NULL, NULL);
    }
     
/*-h- VOID PAT_VMS8_BLK::use(VOID *&, STS &sts)
 *                                           
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for dsp macros declared in the 
 *      'define dp vms8 block...' statement.
 */

VOID PAT_VMS8_BLK::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;
    WORD             ib_idx = 0;            // Input block # 
    OUTPUT_BLOCK    *oblock = NULL;
    WORD             ob_idx = 0;            // Output block #

    //assume good status 
    use_sts.clear();
    //------------- Declare symbol for dsp macro & set its val = PAT_VMS8_FCT.dsp_val

    sym = pc_info->declare_sym(dsp_data.name, sts);
    CHECK_STS;
    PSYM_DSP *new_val = new PSYM_DSP (*(dsp_data.dsp_val), sym);
    sym->val = new_val; 

    //------------- Define & set up the output block 

    ob_idx = alloc_oblk_entry (&vms8o, sym, sts);
    CHECK_STS;
                  
    new_val->output_blk_no(ob_idx); 

    if (dim)
        oblock = new OUTPUT_BLOCK(dim, (LWORD)ob_idx);

    new_val->output_block(oblock);

    if(debug_sq && (!cmf_test))
        printf("PAT_VMS8_BLK::use Macro %s OBLK # %d\n",
                sym->name(), ob_idx);
    else if (debug_sq)
        printf("PAT_VMS8_BLK::use Macro %s\n", sym->name());

    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- BOOL PAT_VMS20_FCT::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_VMS20_FCT struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_VMS20_FCT type, then that 
 *  pdata and current pat_vms20_fct have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_VMS20_FCT::operator==(PAT_DATA &pdata)
    {
    PAT_VMS20_FCT   *pd = (PAT_VMS20_FCT *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_VMS20_FCT)
        return(NO);
        
    //check the name and dimension of output block
    if(strcmp(output_name, pd->output_name) || (dim != pd->dim))
        return(NO);
          
    //check the dsp_data
    if(! (dsp_data == pd->dsp_data) )
        return(NO);
    
    return(YES);
    }

/*-h- BOOL PAT_VMS20_BLK::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_VMS20_BLK struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_VMS20_BLK type, then that 
 *  pdata and current pat_vms20_blk have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_VMS20_BLK::operator==(PAT_DATA &pdata)
    {
    PAT_VMS20_BLK   *pd = (PAT_VMS20_BLK *) &pdata;

    //check the type of pdata
    if(pdata.stype() != DEF_VMS20_BLK)
        return(NO);
        
    //check dimension of output block
    if(dim != pd->dim)
        return(NO);
          
    //check the dsp_data
    if(! (dsp_data == pd->dsp_data) )
        return(NO);
    
    return(YES);
    }


/*-h- BOOL PAT_VMS8_FCT::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_VMS8_FCT struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_VMS8_FCT type, then that 
 *  pdata and current pat_vms8_fct have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_VMS8_FCT::operator==(PAT_DATA &pdata)
    {            
    PAT_VMS8_FCT   *pd = (PAT_VMS8_FCT *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_VMS8_FCT)
        return(NO);
        
    //check the name and dimension of output block
    if(strcmp(output_name, pd->output_name) || (dim != pd->dim))
        return(NO);
          
    //check the dsp_data
    if(! (dsp_data == pd->dsp_data) )
        return(NO);
    
    return(YES);
    }


/*-h- BOOL PAT_VMS8_BLK::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_VMS8_BLK struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_VMS8_BLK type, then that 
 *  pdata and current pat_vms8_blk have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_VMS8_BLK::operator==(PAT_DATA &pdata)
    {
    PAT_VMS8_BLK   *pd = (PAT_VMS8_BLK *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_VMS8_BLK)
        return(NO);
        
    //check dimension of output block
    if(dim != pd->dim)
        return(NO);
          
    //check the dsp_data
    if(! (dsp_data == pd->dsp_data) )
        return(NO);
    
    return(YES);
    }


/*-h- BOOL PAT_USE_DSP::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_USE_DSP struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has USE_DSP_FCT type, then that 
 *  pdata and current pat_dsp_fct have the same data.  They 
 *  are defined to have the same data if the names of
 *  dsp functions files they declare for use are the same.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_USE_DSP::operator==(PAT_DATA &pdata)
    {
    PAT_USE_DSP   *pd = (PAT_USE_DSP *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != USE_DSP_FCT)
        return(NO);
        
    //check the names of dsp functions files
    if(strcmp(dsp_use_val.name, pd->dsp_use_val.name))
        return(NO);

    return(YES);
    }

/*-h- BOOL PSYM_DSP::operator==(const PSYM_DSP &psym_dsp)
 *
 *   PSYM_DSP &psym_dsp  - PSYM_DSP to compare with
 *
 *   Returns YES if this dsp symbol is equal to psym_dsp.
 *   Returns NO otherwise.
 *   
 *   NOT ALL ENTRIES CHECKED; make the final return(YES)
 *                            when finished
 */
BOOL PSYM_DSP::operator==(const PSYM_DSP &psym_dsp)
    {
    WORD i;
    WORD *mic = (WORD *)microcode;
    WORD *new_mic = (WORD *)psym_dsp.microcode;
    COUNT mcode_size;
    
    if( (!(*ucode_data == *psym_dsp.ucode_data)) ||
          (finfo != psym_dsp.finfo)            ||
          (conflict_data != psym_dsp.conflict_data) ||
          (oblk_ptr != psym_dsp.oblk_ptr)       )
        return(NO);
    
  /*both function must have/not have an input block*/
    if ((iblk && !psym_dsp.iblk) || (!iblk && psym_dsp.iblk))
        return (NO); 

  /*if both functions have an input block, the block must match*/ 
    if (iblk && psym_dsp.iblk) 
        if (!(*iblk == *psym_dsp.iblk))
            return (NO);
    
  /*both function must have/not have a measure block*/
    if ((mblk && !psym_dsp.mblk) || (!mblk && psym_dsp.mblk))
        return (NO); 

  /*if both functions have an measure block, the block must match*/ 
    if (mblk && psym_dsp.mblk)
        if (!(*mblk == *psym_dsp.mblk))
            return (NO);

    mcode_size = (ucode_data->ucode == VMS20_UCODE_TYP) ?
                 sizeof(VMS20_UCODE_ENTRY) / sizeof(WORD) :
                 sizeof(VMS8_UCODE_ENTRY) / sizeof(WORD) ;

    if( (mic != NULL) && (new_mic != NULL) )     // not 'define dp vms block'
        {
        for(i = 0; i < mcode_size; i++)
            if( *mic++ != *new_mic++ )
                return(NO);
        }
    return (YES);
    }

/*-h- BOOL DSP_PDATA::operator==(const DSP_PDATA &dsp_data)
 *
 *   DSP_PDATA &dsp_data  - DSP_PDATA to compare with
 *
 *   Returns YES if this dsp data is equal to dsp_data.
 *   Returns NO otherwise.
 */
BOOL DSP_PDATA::operator==(const DSP_PDATA &dsp_data)
    {
    if( strcmp(name, dsp_data.name) != 0         ||
        (!( *dsp_val == *dsp_data.dsp_val))   )
        return(NO);
    
    return(YES);
    } 
 
/*-h-   VOID PSYM_DSP::make_cadence_sym (SYMBOL *csym) 
 * 
 *      SYMBOL      *csym       - symbol to fill with dsp function or block 
 *                                definition 
 * 
 *      Sets csym to describe this dsp function or block.  A pointer is left 
 *      in csym to this symbol. 
 */ 
 
VOID PSYM_DSP::make_cadence_sym (SYMBOL *csym) 
    { 
    //csym->value.vals.psym_dsp = this;
    csym->sym_class = SC_CONST; 
    //csym->typ.base_typ = ST_DSP_INPUT; 
    csym->typ.dim = NULL; 
    csym->flags |= ST_DEFINED; 
    } 

/*-h-   CONSTRUCTOR PSYM_DSP::PSYM_DSP (const PSYM_DSP &dsp, DECL *decl = NULL)
 * 
 *      Copy constructor for PSYM_DSP.  Included here due to conflict with VMS's
 */ 
 
CONSTRUCTOR PSYM_DSP::PSYM_DSP (const PSYM_DSP &dsp, DECL *decl)
    : PSYM_DATA (decl) 
    { 
    //make new copies of everything deleted in the destructor
    if (dsp.ucode_data)
        ucode_data = new UCODE_DATA (*dsp.ucode_data); 
    else 
        ucode_data = NULL;
    if (dsp.microcode) 
        {
        if (ucode_data->ucode == VMS8_UCODE_TYP)                     
            microcode = new VMS8_UCODE (*(VMS8_UCODE *)dsp.microcode); 
        else 
            microcode = new VMS20_UCODE (*(VMS20_UCODE *)dsp.microcode);                    
        } 
    else 
        microcode = NULL;
    finfo = dsp.finfo; 
    if (dsp.iblk)
        iblk = new INPUT_BLOCK(*(INPUT_BLOCK *)dsp.iblk);
    else
        iblk = NULL; // 95-04-19 jfs Unitialized memory ref from Purify
    iblk_no = dsp.iblk_no; 
    if (dsp.oblk)
        oblk = new OUTPUT_BLOCK(*(OUTPUT_BLOCK *)dsp.oblk); 
    else
        oblk = 0;   // 95-04-19 jfs Unitialized memory ref from Purify
    oblk_ptr = dsp.oblk_ptr;
    oblk_no = dsp.oblk_no; 
    if ((ucode_data->ucode == VMS8_UCODE_TYP) &&(dsp.mblk))
        {
        mblk = new VMS8_MBLOCK(*(VMS8_MBLOCK *)dsp.mblk); 
        mblk_no = dsp.mblk_no;
        }
    else   
        {
        mblk = 0;
        mblk_no = 0;
        }
       
    conflict_data = dsp.conflict_data;
    }
/*-h-   LWORD PSYM_DSP::oblk_size()
 * 
 *      Returns the value of the ultimate output block.  Follows the chain
 *      of 'into <name>' clauses until it finds a block
 */ 
 
LWORD PSYM_DSP::oblk_size()
    {
    if (oblk_ptr)   
        return ( ((PSYM_DSP *)(oblk_ptr->val))->oblk_size() );
    else if (oblk)
        return (oblk->oblk_size());
    else   
        return (0);
    }   

