/* 
 *  pat_use.cxx  --  use module "pathname" instruction 
 * 
 *  Revision History:  
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
#include <util/ltx_trans_path.h>
 *  02-01-94    judd    Commented out unnecessary #includes.
 *  11-16-93    alb     PAT_USE::parse - changed the way pattern modules
 *                      are located.  Wasn't working when user was a link
 *                      and used module was not a link
 *  08-24-93    alb     added PAT_USE::operator==
 *  08-21-93    alb     set current statement to dummy statement before
 *                      calling export_xxx_to_pattern
 *  07-20-93    Ken     Fixed bug of unable to import fmts & pins from a 
 *                          used module.
 *  05-11-93    alb     parse() -- got rid of call to get_pathname_stat
 *  02-17-93    alb     called export_symbols_to_pattern in PAT_USE::use.  
 *                      added pmod to parent's modules list under conditions
 *                      in which used module is not recompiled.
 *  1-15-93     alb     dealt with case where pmod_buff is NULL when mbuff
 *                      is not.
 *  28-Dec-92   alb     use::Added using module to used modules parent list
 *                      if not already there under conditions where first
 *                      user was a Cadence module since parent list is
 *                      not set under those conditions
 *  09-Dec-92   alb     Set mod buff type in use()
 *  29-Oct-91   JHP     Changed PAT_USE to use use_sts to save an use errors
 *  23-Sep-91   JHP     Changed PAT_USE::unuse to accept the PAT_STMT as 
 *                      a parameter
 *  30-Aug-91   JHP     Integrated with editor.  Now uses MOD_BUFF from 
 *                      cmanag.h. Also insures that each module is only 
 *                      included once and that multiple uses of the same 
 *                      module from the same module are simply ignored.
 *  16-Jul-91   JHP     fixed bug in use(), added unuse()
 *  28-Jun-91   JHP     Created 
 */ 
 
#include <stdio.h>
//#include <apollo/base.h>

#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/subs.h"
#include "include/util.h"
#include "include/files.h"
#include "include/cmanag.h"
#include "include/sts.hxx"
#include "include/pat_data.hxx"
#include "include/string.hxx"
#include "include/pat_util.hxx"
#include "include/pmod_buff.hxx"
#include "include/prog_info.hxx"

#include "include/cmanag.h" 


/*-h-   CONSTRUCTOR PAT_USE::PAT_USE() 
 * 
 *      Creates an empty PAT_USE 
 */ 
 
CONSTRUCTOR PAT_USE::PAT_USE() 
{ 
    use_path = (TEXT *)NULL;
    name = (TEXT *)NULL;
    shared = NO; 
    pmod = (PMOD_BUFF *)NULL;
} 
 
/*-h-   DESTRUCTOR PAT_USE::~PAT_USE() 
 * 
 *      Deletes the space (if any) used by the module name 
 */ 
 
DESTRUCTOR PAT_USE::~PAT_USE() 
{ 
    delete (name); 
}

/*-h-   VOID PAT_USE::parse (clev, use_info, sts) 
 * 
 *      PAT_STYPE       clev        - current scoping level 
 *      VOID            *&use_info  - information to be passed to use() method 
 *                                    (not used) 
 *      STS             &sts        - returned status 
 * 
 *      parse() parses the statement that uses another module.  The module 
 *      must be a pattern module.  The syntax is: 
 * 
 *          use module <string constant> 
 * 
 *      The 'use' token should have already been read. 
 */ 

VOID PAT_USE::parse (PAT_STYPE clev, VOID *&, STS &sts)
{    
    TEXT    pname[MAXPATHLEN];
    FILENAME f;

  //can only use modules from the module environment page
    if (clev != PAT_MOD_STMT) 
        { 
        sts.error (BAD_STMT_POSITION, "use module statement not legal in this scope"); 
        return; 
        } 

    if (!pat_need (K_MODULE, sts)) 
        return; 
 
    if (!pat_need (L_SCON, sts)) 
        return; 
 
  //remember the name specified 
    use_path = alloc_str (curval.vals.str.sptr);

    f = locate_module (use_path, pname, cur_mod);

    if (!f.exists())
        {
        sts.error (CANT_USE_MODULE, "Cannot locate file %s", use_path);
        return;
        }

    f.full_path (pname, sts);
    name = alloc_str (pname); 

    if (!sts.ok())
        {
        sts.error (CANT_USE_MODULE, "Cannot locate file %s", use_path);
        return;
        }
    if (!f.is_reg())
        {
        sts.error (INVALID_MODULE, "Cannot use file %s", use_path);
        return;
        }


  //make sure we can open the file 
    F_STRM  modf; 
    modf.open (name, "r", sts); 
    if (sts.ok()) 
        modf.close(); 
}

/*-h-   VOID PAT_USE::use (use_info, sts) 
 * 
 *      VOID        *&use_info      - information from parse (not used) 
 *      STS         &sts            - returned status 
 * 
 *      reads in the module and incorporates it into the program 
 */

VOID PAT_USE::use (VOID *&, STS &sts)
{   

    PAT_STMT *curs = pc_curs;
 
  //assume no use errors 
    use_sts.clear();

  //since use is only legal in modules, we must be in one...
    PMOD_BUFF *parent = (PMOD_BUFF *)pat_buff; 

  //if the module has already been used by this module, just point to it 
    for (INT i = 0; i < parent->modules.len(); i++)
        { 
        pmod = parent->modules[i];
        if (strcmp (name, pmod->full_path()) == 0) 
            return; 
        }

  //if the module has already been used by another module, just point to it.
  // But if the earlier user was a Cadence module, must also set the
  // used module's parent list.  Otherwise symbols from used module don't
  // get exported to this  using module properly (alb, 12/28/92).  This fixes a 
  // bug that arises if a module is used both by Cadence and by a pattern module.

  // Same issue extended to formats & channels
 
    MOD_BUFF *mbuff = prog_info->find_mod_buff (name); 
/* BOBG: So code will compile
    if (mbuff)
        { 
        add_mbuff_user (mbuff, parent);
        pmod = mbuff->pmod;
        if (pmod)
            {
            if (pmod->parents().find_elem (parent) == -1)
                {  
  // pc_curs is now a use module statement -- the actual declaring statement
  // is unknown at this point.  As a result, if the exporting statement is
  // recompiled, DECL::unexport does not work properly and statements using
  // symbols exported by the exporting statement  will wind up multiply defined.
  // DECL::unexport will look for the dummy_statement and treat it as if
  // it matches the actual exporting statment

                pc_curs = dummy_stmt;
                pmod->parents().append (parent);
                pmod->export_symbols_to_pattern (parent); 
                pmod->export_pins_to_pattern (parent); 
                pmod->export_fmts_to_pattern (parent); 
                pc_curs = curs;
                }

            // next statement allows loop above to cause a return
            // when trying to include same module twice
            // append statement below not executed when
            // returning from this segment
            parent->modules.append_uniq (pmod);
 
            mbuff->type = MT_DIGPAT;
            return;
            }
        }        
*/


    pmod = new PMOD_BUFF (name, use_path, parent, sts);

    if (!sts.ok()) 
        {
        use_sts.set (sts);
        delete (pmod); 
        pmod = (PMOD_BUFF *)NULL;
        return; 
        }
    parent->modules.append (pmod);   // add new module to uses list
    // add parent to new module's used by list - done by constructor above

  //add the module into the list of module buffers 
    if (!mbuff) 
        mbuff = prog_info->create_mbuff (pmod, parent); 
/* So code will compile
    mbuff->pmod = pmod;
    mbuff->type = MT_DIGPAT;
*/

  //read in the module 
    pmod->read_ascii (sts);
    if (!sts.ok()) 
        use_sts.set (sts);
 
  //add this module into the global list of edit buffers
    // Obsolete (in fact, this whole file is obsolete): fill_pat_mbuff (mbuff, pmod);

  //this statement makes no declarations and uses no declarations 
  //(read_ascii may have left things in these lists)
    pc_make_decl.clear();
    pc_use_decl.clear();

}
 
/*-h-   VOID PAT_USE::print (strm, sts) 
 * 
 *      STRM        &strm       - strm to print to 
 *      STS         *sts        - returned status 
 * 
 *      dumps out the module pathname 
 */ 
 
VOID PAT_USE::print (STRM &strm, STS &) 
{ 
    strm.printf ("PAT_USE:\n"); 
    strm.printf ("    Pathname = %s\n", name); 
    if (use_sts()) 
        strm.printf ("    Use Status   = %s\n", use_sts.msg());
} 
 
 
/*-h-   VOID PAT_USE::unuse (PAT_STMT *s) 
 * 
 *      PAT_STMT        *s      - use module statement (unuse here)
 * 
 *      removes all references to the module from the parent 
 */ 
 
VOID PAT_USE::unuse (PAT_STMT *) 
{ 
    PMOD_BUFF   *parent = (PMOD_BUFF *)pat_buff;
    INT         cnt;
 
  //if there was no module created (due to errors), do nothing 
    if (!pmod) 
        return;

  //if this module is used by another line within the parent, no need to do anything 
    if ((cnt = parent->mod_use_cnt (pmod)) == 0)  
        crash (STS_ERROR, "0 use count for existing module in PAT_USE::unuse()");        
    else if (cnt > 1) 
        return;

  //remove this module from the list of modules used by the parent
    parent->modules.del_elem (pmod); 
 
  //remove all of the exported symbols of this module from parent
    pmod->remove_exports (parent); 
 
  //remove the parent from the list of parents for this module 
    pmod->parents().del_elem (parent);      
 
  //remove the parent from the list of users in the module buffer 
    MOD_BUFF *mbuff = prog_info->find_pmod (pmod);
    if (!mbuff) 
        crash (STS_ERROR, "Can't find module buffer that corresponds to pmod %s\n", 
                pmod->name()); 
    mbuff->users = del_mod_list (mbuff->users, prog_info->find_pmod (parent));
 
  //if there are no more users of this module, delete the module 
    if (!mbuff->users) 
        { 
        // Obsolete (in fact, this whole file is obsolete): delete_pmod_edbuffs (pmod);
        delete (pmod); 
        }
} 

/*-h-   BOOL operator== (PAT_DATA &pdata)
 *
 *      Returns YES if this->name (the used module's name) is the same
 *      as pdata.name (used module specified in unedited version of
 *      use module statement.
 */

BOOL PAT_USE::operator==(PAT_DATA &pdata)
    { 
    PAT_USE *pd = (PAT_USE *) &pdata; 

    if (pdata.stype() != USE_STMT)
        return NO;

    if ( !pd->name)
        {
        if (name)
            return NO;
        else
            return YES;
        }
    return strcmp (name, pd->name) == 0; 
    }

