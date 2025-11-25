/* PAT_SCOPE.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  98-06-30    jhj     SPR 10800:
 *                        PAT_DP_EXPORT::parse (PAT_STYPE, VOID*&, STS&):
 *                          Added check making sure label being exported is
 *                          not being used in the pattern module by a statement
 *                          that would cause the export to be recompiled.
 *  98-06-23    jhj     SPR 10216:
 *                        PAT_DP_EXPORT::parse (PAT_STYPE, VOID*&, STS&):
 *                          Changed sym->is_label() to sym->is_exportable(),
 *                          since labels are exportable, but not all exportable
 *                          symbols are labels.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  16-May-94	bsa	Changed relevant mod_buf() to module_buff() calls
 *			to make the gnu compiler happy
 *  03-15-94    alb     added parse methods for PRIVATE_BEGIN and PRIVATE_END
 *                      classes
 *  01-26-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  11-08-93    alb     Rewrote PAT_DP_EXPORT::use_err so it works correctly if symbol 
 *                      reused in same dp_export statement
 *  10-17-93    alb     Added some scope checking for end... statements
 *  05-12-93    Ken     Changed EXP_DESCR from containing a ptr to PSYM_DATA to
 *                          a ptr to PSYM.... and since a PSYM was EXACTLY the 
 *                          same as a EXP_DESCR now, I deleted EXP_DESCR & replaced
 *                          it by a PSYM_LIST
 *  04-07-93    Ken     Added set export bit in dp_export::use 
 *                          Added dp_export::unuse to reset the bit
 *  02-17-93    alb     added scope type, sts formal parameters to 
 *                      PAT_MOD::parse so check and report bad position for
 *                      "pattern module" statement.
 *  02-04-93    alb     added calls to dump_sym_table conditionally on
 *                      DUMP_SYM_TABLE
 *  01-11-93    alb     Prevented changing banner name when pattern not 
 *                      actively displayed.
 *  01-24-92    Ken     Added support for spg block labels
 *  29-Oct-91   JHP     Changed PAT_START to declare pattern names as symbols 
 *                      and to insure that there is only one dp_pattern stmt 
 *                      per pattern
 *  21-Oct-91   JHP     Finished work to handle dsp functions in dp_export 
 *                      statements
 *  23-Sep-91   JHP     Changed PAT_DP_EXPORT to handle dsp functions and 
 *                      labels.  Work is not yet done, should still work on 
 *                      labels, but not yet on functions
 *  30-Jul-91   JHP     Changed MOD_BUFF to PMOD_BUFF, reworded some error 
 *                      messages
 *  06-Jul-91   JHP     Fixed no-use warnings
 *  01-Jul-91   EYM     Added operator==(const PAT_DATA &pdata) to classes
 *  06-30-91    JHP     Added PAT_DP_EXPORT and PAT_START routines, removed 
 *                       PAT_USE routines (moved to pat_use.cxx)
 *  06-25-91    EYM     Changed scope for PAT_START to MODULE.
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
#include <util/ltx_trans_path.h>
 *  06-04-91    Ken     Deleted #include's not needed
 *  05-08-91    Ken     Created file from pat_data.cxx
 *******************************************************************************
 */

#include <stdarg.h>
#include <setjmp.h>
#include <string.h>
#include <malloc.h>
 
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/subs.h"
#include "include/sts.hxx"
#include "include/pat_data.hxx"
#include "include/string.hxx"
#include "include/pat_util.hxx"
#include "include/pmod_buff.hxx"
#include "include/pat_expr.hxx"
#include "include/psym_dsp.hxx"
#include "include/cmanag.h" 
#include "include/tw.h"

//uncomment following line to dump module symbol table at strategic points
//#define DUMP_SYM_TABLE

VOID PAT_MOD::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
      if (clev != PAT_SCOPE_STMT)
        sts.error (BAD_STMT_POSITION, 
               "pattern module statement not legal in this position");
    }

/*-h-   VOID PAT_USE_DP::parse (PAT_STYPE clev, VOID *&use_info, STS &sts) 
 * 
 *      PAT_STYPE       clev        - current scope level 
 *      VOID            *&use_info  - information to passed to use().  Not 
 *                                    needed by PAT_USE_DP 
 *      STS             &sts        - returned status of parse 
 * 
 *      parses a 'use dp' statement.  Input should be positioned immediatly 
 *      after 'dp' token. 
 *      Note: this statement is parsed only to check the 'use dp []' stmt syntax
 *      for compatibility with the existing cadens programs; a set 
 *      created while parsing gets deleted before return.
 */
VOID PAT_USE_DP::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    KSET *set;

    // check the scope
    if( (clev != PAT_MOD_STMT) && (clev !=  NEW_MODULE_SCOPE))
        {
        sts.error(BAD_STMT_POSITION, "use dp statement not legal in this scope"); 
        return;
        }

    if(!pat_need(O_LBRACK,sts))
        return;
    
    set = pat_set(sts);
    delete set;
    return;
    }
 
/*-h-   VOID PAT_DP_EXPORT::parse (clev, use_info, sts) 
 * 
 *      PAT_STYPE       clev        - current scope level 
 *      VOID            *&use_info  - information to passed to use().  Not 
 *                                    needed by PAT_DP_EXPORT 
 *      STS             &sts        - returned status of parse 
 * 
 *      parses a dp_export statement.  Input should be positioned immediatly 
 *      following the dp_export token.  Accepts a single item to be exported 
 *      or a comma separated list.  Only labels and dsp functions/blocks can  
 *      be exported 
 */ 
 
VOID PAT_DP_EXPORT::parse (PAT_STYPE clev, VOID *&, STS &sts)
{
    PSYM    *sym; 
    PSYM    *tmpsym; 

  //make sure statement is in valid position
    if (clev != PAT_START_STMT) 
        {
        sts.error (BAD_STMT_POSITION, "dp_export statement not legal in this scope"); 
        return;
        }
 
  //loop over each item 
    do 
        { 
      //get the next item 
        if (!pat_need (L_IDENT, sts)) 
            return; 
 
      //make sure the item is in the symbol table 
        sym = pc_info->lookup_sym (curval.vals.id, sts); 
        if (!sts.ok()) 
            return;
        if (sym->module_tbl()) 
            {
            //sts.error (LABEL_UNDEFINED, "%s must be defined in this pattern", curval.vals.id);
            return; 
            }
        if (sym->is_exportable())
            {

            // make sure label being exported is not used by statements which
            // could cause export to be recompiled (SPR 10800)
 
            if (sym->is_label())
                {
                tmpsym = pc_info->module_buff()->find_sym (curval.vals.id);
                if (tmpsym && tmpsym->used_as_non_label())
                    {
                    sts.error (STS_ERROR,
                         "%s is used in the pattern module as a different type",
                         curval.vals.id);
                    return;
                    }
                }

            exports.append (sym);
            }
        else
            { 
            sts.error (STS_ERROR, "%s is not a label or dsp function/block", curval.vals.id);
            return; 
            } 
        } 
    while (found (O_COMMA));
}

/*-h-   VOID PAT_DP_EXPORT::use (use_info, sts) 
 * 
 *      VOID        *&use_info      - use info from parse (not needed by  
 *                                    PAT_DP_EXPORT) 
 *      STS         &sts            - returned status 
 * 
 *      declares the list of items found in parse in the module level 
 *      table.
 */ 

VOID PAT_DP_EXPORT::use (VOID *&, STS &sts)
{
    PMOD_BUFF   *mbuff = pc_info->module_buff();
    PSYM        *sym;
    INT         i, max = (INT)exports.len();

  //make sure none of the items is already declared
    for (i = 0 ; i < max; i++)
        { 
        if (!mbuff->declare_sym_ok (exports[i]->name())) 
            { 
            mbuff->declare_sym (exports[i]->name(), sts); 
            if (!sts.ok()) 
                return;
            } 
        }

  //declare the items and export them to any using cadence modules
    for (i = 0 ; i < max; i++)
        { 
        exports[i]->val->exported (YES);     // Set the flag in the symbol
        sym = mbuff->declare_sym (exports[i]->name(), sts); 
        sym->defined (YES);
        if (exports[i]->val->psym_type() == LABEL_PTYPE)
            sym->val = new PSYM_LABEL (*(PSYM_LABEL *)exports[i]->val, sym); 
        else if (exports[i]->val->psym_type() == DSP_PTYPE)
            sym->val = new PSYM_DSP (*(PSYM_DSP *)exports[i]->val, sym); 
        else 
            sym->val = new PSYM_SSD_BLK (*(PSYM_SSD_BLK *)exports[i]->val, sym); 
#ifdef SPG_IMPLEMENTED
        else 
            sym->val = new PSYM_SPG_BLK (*(PSYM_SPG_BLK *)exports[i]->val, sym); 
#endif
        //mbuff->export_sym_to_cadence (sym);
        }
}

/*-h-   VOID PAT_DP_EXPORT::unuse (PAT_STMT *stmt) 
 * 
 *      PAT_STMT    *       - associated stmt, unused here
 * 
 *      Resets the exported bit for all symbols exported by this statement. The 
 *      actual unexporting of the symbol occurs in led_pmod_buff.cxx
 */ 

VOID PAT_DP_EXPORT::unuse (PAT_STMT *)
    {
    INT         max = (INT)exports.len();

    // Mark all the symbols referenced by this statment as un exported
    for (INT i = 0 ; i < max; i++)
        { 
        exports[i]->exported (NO);     // Reset the flag in the symbol
        }
    }

/*-h-   VOID PAT_DP_EXPORT::use_err (stmt, sts) 
 * 
 *      PAT_STMT    *stmt       - associated stmt, unused here
 *      STS         &sts        - Returned status
 * 
 *      use_err returns the error message from the last use() of this statement 
 */ 
  
VOID PAT_DP_EXPORT::use_err (PAT_STMT *, STS &sts) 
{ 
    PMOD_BUFF   *mbuff = pc_info->module_buff();
    INT         max = (INT)exports.len(); 
    PSYM        *psym;
    DECL        *decl;  
    TEXT        *p;
 

    for (INT i = 0 ; i < max; i++)
        {
        p = exports[i]->name(); 
        psym = pc_info->find_sym (p); 
        decl = psym->find_decl (mbuff);
         
        if (!mbuff->declare_sym_ok (p) && !decl->active(pc_curs)) 
            { 
            sts.error (MULTIPLY_DEF, 
                        "%s appears in more than one dp_export statement", p); 
            return; 
            }  

        for (INT j = i+1; j < max; j++)
            {
            if (strcmp (p, exports[j]->name()) == 0)
                {
                sts.error (MULTIPLY_DEF,
                       "%s appears more than once in this statement", p);
                return;
                }
            }
        } 

    sts.clear();
}    

/*-h-   VOID PAT_DP_EXPORT::print (strm, sts) 
 * 
 *      STRM        &strm       - strm to print to 
 *      STS         &sts        - returned status 
 * 
 *      dumps out the exported labels and their values  
 */ 
 
VOID PAT_DP_EXPORT::print (STRM &strm, STS &) 
{ 
    PMOD_BUFF   *mbuff = pc_info->module_buff();
    INT         max = (INT)exports.len();

    strm.printf ("PAT_DP_EXPORT:\n"); 
    for (INT i = 0 ; i < max; i++)
        strm.printf ("    %s: %s\n", exports[i]->name(), exports[i]->val->decl_txt());

} 
#ifdef JUNK
/*-h-   DESTRUCTOR PAT_DP_EXPORT::~PAT_DP_EXPORT() 
 * 
 *      Destructor for dp_export statement.  Frees the LBL_DESCRs that were 
 *      allocated in parse() 
 */ 
 
DESTRUCTOR PAT_DP_EXPORT::~PAT_DP_EXPORT() 
{ 
    EXP_DESCR *exp;

    while (exp = exports.del_head()) 
        delete (exp); 
} 
#endif
/*-h-   VOID PAT_START::parse (clev, use_info, sts) 
 * 
 *      PAT_STYPE       clev        - current scope level 
 *      VOID            *&use_info  - special information needed by use 
 *                                    (not used by PAT_START) 
 *      STS             &sts        - returned status 
 *
 *      parses a dp_pattern statement.  Expects input immediately following 
 *      the dp_pattern keyword.  The syntax of dp_pattern is: 
 * 
 *      dp_pattern <pattern name> 
 */ 
 
VOID PAT_START::parse (PAT_STYPE clev, VOID *&, STS &sts)
{
  //make sure statement is in valid position
    if (clev != PAT_SCOPE_STMT)
        {
        sts.error (BAD_STMT_POSITION, "dp_pattern statement not legal in this scope"); 
        return;
        }

  //get the pattern name 
    if (!pat_need (L_IDENT, sts)) 
        return; 
 
    pname = alloc_str (curval.vals.id); 
}

/*-h-   VOID PAT_START::use (use_info, sts) 
 * 
 *      VOID        *&use_info      - use info from parse (not used here) 
 *      STS         &sts            - returned status 
 * 
 *      declares the pattern name in the module level table and exports it 
 *      to any using cadence modules 
 */

VOID PAT_START::use (VOID *&, STS &sts)
{
    PMOD_BUFF   *mbuff = pc_info->module_buff(); 
    PSYM        *sym; 
    TEXT        buff[256];
    DECL        *pn;

    use_sts.clear();

    // 
    //  The ordering of the next three items is carefully done.  The goal 
    //  is to not declare the pattern name as a symbol if there is already 
    //  a 'dp_pattern <name>' statement in the pattern.  However, the pattern 
    //  name itself cannot be declared if the pattern symbol is already 
    //  defined.   
    // 
    //  Thus, the first item checks to insure that this is the only 
    //  'dp_pattern <name>' statement, the second declares the pattern name 
    //  as a symbol and the last marks this statement as the active dp_pattern 
    //  statement.  This allows unuse() (below) to assume that if this stmt 
    //  is the active decl of dp_pattern, that it is responsible for the 
    //  value of pat_buff->set_pat_name()

  //make sure there is only one dp_pattern statement for this pattern 
    if (!pc_info->declare_pname_ok()) 
        { 
        pc_info->declare_pname();   // get on the decl list
        sts.error (MULTIPLY_DEF, "More than one 'dp_pattern' statement"); 
        use_sts.set (sts); 
        return; 
        }    

  //declare the symbol
#ifdef DUMP_SYM_TABLE
    TEXT msg[256];
    sprintf (msg, "Prior to declaring %s", pname);
    mbuff->dump_sym_table (msg); 
#endif

    sym = mbuff->declare_sym (pname, sts); 

#ifdef DUMP_SYM_TABLE 
    sprintf (msg, "After declaring %s", pname);
    mbuff->dump_sym_table (msg);
#endif

    if (!sts.ok()) 
        {
        use_sts.set (sts);
        return; 
        } 
    sym->defined (YES); 
    sym->val = new PSYM_PNAME (pat_buff->pat_no(), sym); 

  //declare the pattern name from this statement.   
    pn = pc_info->declare_pname(); 
    pn->defined (YES); 
  
  //export the symbol to any using cadence modules 
    //mbuff->export_sym_to_cadence (sym);

#ifdef DUMP_SYM_TABLE
    sprintf (msg, "After export_sym_to_cadence (%s)", sym->name());
    mbuff->dump_sym_table (msg);
#endif

  //set the name of this pattern in pat_buff
    pat_buff->set_pat_name (sym); 

  //change the banner name for this pattern (editor only)
  //this should be done only if the active edit buffer corresponds to the
  //pattern

/* BOBG: So it compiles
    if (cbuff && (cbuff->binfo->pat_buff == pat_buff))
        {
        sprintf (buff, "dp_pattern %s", pname);
        banner_name (cbuff, pname, buff); 
        }
*/
}

/*-h-   VOID PAT_START::unuse (PAT_STMT *stmt) 
 * 
 *      If this is the active declarations of the pattern name, the pattern 
 *      name is set to NULL 
 */ 
 
VOID PAT_START::unuse (PAT_STMT *stmt) 
{ 
    DECL    *pn; 
 
    pn = pc_info->find_pname(); 
    if (pn && pn->active (stmt)) 
        pat_buff->set_pat_name ((PSYM *)NULL); 
}

VOID PAT_END::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != PAT_START_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "end_dp_pattern statement not legal in this scope"); 
    } 

VOID PAT_CPM_START::parse (PAT_STYPE clev , VOID *&, STS &sts)
    { 
    if (clev != PAT_START_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "dp_control_pattern statement not legal in this scope"); 
    }

VOID PAT_CPM_END::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != CPM_START_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "end_dp_control_pattern statement not legal in this scope"); 
    }  

VOID PAT_DPM_START::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != PAT_START_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "dp_data_pattern statement not legal in this scope"); 
    }

VOID PAT_DPM_END::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != DPM_START_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "end_dp_data_pattern statement not legal in this scope"); 
    }

VOID CONST_BEGIN::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != PAT_START_STMT && clev != PAT_SCOPE_STMT &&
        clev != PAT_MOD_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "const statement not legal in this scope"); 
    }

VOID CONST_END::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != BEGIN_CONST_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "end_const statement not legal in this scope"); 
    }                            

VOID PRIVATE_BEGIN::parse (PAT_STYPE clev, VOID *&, STS &sts)
    { 
    // may want to disallow PAT_START_STMT for environment scope only
    if (clev != PAT_START_STMT && clev != PAT_SCOPE_STMT &&
        clev != PAT_MOD_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "private statement not legal in this scope"); 
    }

VOID PRIVATE_END::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    if (clev != BEGIN_PRIVATE_STMT)
        sts.error
         (BAD_STMT_POSITION, 
            "end_private statement not legal in this scope"); 
    }                            


VOID PAT_NULL::parse (PAT_STYPE , VOID *&, STS &)
    {

    }
VOID NEW_MODULE::parse (PAT_STYPE , VOID *&, STS &)
    {

    }


VOID PAT_MOD::use (VOID *&, STS &)
    {

    }
VOID PAT_USE_DP::use (VOID *&, STS &)
    {

    }
VOID PAT_END::use (VOID *&, STS &)
    {

    }
VOID PAT_CPM_START::use (VOID *&, STS &)
    {

    }
VOID PAT_CPM_END::use (VOID *&, STS &)
    {

    }
VOID PAT_DPM_START::use (VOID *&, STS &)
    {

    }
VOID PAT_DPM_END::use (VOID *&, STS &)
    {

    }
VOID CONST_BEGIN::use (VOID *&, STS &)
    {

    }
VOID CONST_END::use (VOID *&, STS &)
    {

    }

VOID PRIVATE_BEGIN::use (VOID *&, STS &)
    {

    }
VOID PRIVATE_END::use (VOID *&, STS &)
    {

    }

VOID PAT_NULL::use (VOID *&, STS &)
    {

    }
VOID NEW_MODULE::use (VOID *&, STS &)
    {

    }

/*-h- BOOL PAT_MOD::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_MOD structure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has PAT_MOD_STMT type. In this case operator returns 'YES'. 
 *  In other case it returns 'NO'.
 */
BOOL PAT_MOD::operator==(PAT_DATA &pdata)
    {       
    //check the type of pdata
    if(pdata.stype() != PAT_MOD_STMT)
        return(NO);

    return(YES);
    }

/*-h- BOOL PAT_USE_DP::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_USE_DP struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has USE_DP_STMT type, then that 
 *  pdata and current pat_use_dp have the same data.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_USE_DP::operator==(PAT_DATA &pdata)
    {
    //check the type of pdata
    if(pdata.stype() != USE_DP_STMT)
        return(NO);

    return(NO);
    }

/*-h- BOOL PAT_DP_EXPORT::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_DO_EXPORT struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DP_EXPORT_STMT type, then that 
 *  pdata and current pat_dp_export have similar list of 
 *  labels. In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_DP_EXPORT::operator==(PAT_DATA &pdata)
    {           
    PSYM *export_descr, *new_export_descr;
    PAT_DP_EXPORT  *pd = (PAT_DP_EXPORT *) &pdata;
    INT    i, max = (INT)exports.len();

    //check the type of pdata
    if(pdata.stype() != DP_EXPORT_STMT)
        return(NO);

    //check the size of LBL_DESCR_LL lists for both PAT_DP_EXPORT
    if(exports.len() != pd->exports.len())
        return(NO);

    for (i = 0, new_export_descr = pd->exports[i]; i < max; i++)
        {
        export_descr = exports[i];
        new_export_descr = pd->exports[i];
        if(strcmp(export_descr->name(), new_export_descr->name()))
            return(NO);
        }              
                                 
    return(YES);
    }             

/*-h- BOOL PAT_START::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_START struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has PAT_START_STMT type, then that 
 *  pdata and current pat_start have the same data.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_START::operator==(PAT_DATA &pdata)
    {
    PAT_START  *pd = (PAT_START *) &pdata;

    //check the type of pdata
    if(pdata.stype() != PAT_START_STMT)
        return(NO);

    //check the data
    if(strcmp(pname, pd->pname) || (pnum != pd->pnum) )
        return(NO);

    return(YES);
    }

/*-h- BOOL PAT_END::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_END struncure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has PAT_END_STMT type.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_END::operator==(PAT_DATA &pdata)
    {

    //check the type of pdata
    if(pdata.stype() != PAT_END_STMT)
        return(NO);

    return(YES);
    }

/*-h- BOOL PAT_CPM_START::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_CPM_START struncure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has CPM_START_STMT type.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_CPM_START::operator==(PAT_DATA &pdata)
    {

    //check the type of pdata
    if(pdata.stype() != CPM_START_STMT)
        return(NO);

    return(YES);
    }

/*-h- BOOL PAT_CPM_END::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_CPM_END struncure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has CPM_END_STMT type.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_CPM_END::operator==(PAT_DATA &pdata)
    { 

    //check the type of pdata
    if(pdata.stype() != CPM_END_STMT)
        return(NO);

    return(YES);
    }


/*-h- BOOL PAT_DPM_START::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_DPM_START struncure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has DPM_START_STMT type.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_DPM_START::operator==(PAT_DATA &pdata)
    {

    //check the type of pdata
    if(pdata.stype() != DPM_START_STMT)
        return(NO);

    return(YES);
    }

/*-h- BOOL PAT_DPM_END::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_DPM_END struncure
 *  and pdata structure of type PAT_DATA. It checks to see
 *  that pdata has DPM_END_STMT type.
 *  In this case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_DPM_END::operator==(PAT_DATA &pdata)
    { 

    //check the type of pdata
    if(pdata.stype() != DPM_END_STMT)
        return(NO);

    return(YES);
    }


