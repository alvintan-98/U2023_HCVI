/* 
 *  prog_info.cxx  --  global information for cadence programs 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  02-05-13    ming    ALIGNMENT project: Changed to use MOD_BUFF_LL.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  Nov-01-94   jfs     Altered exit routine from 'exit' to 'abort' in the constructor
 *  25-Sep-94   alb     PROG_INFO constructor: added sts argument to call to
 *                      FILENAME::full_path
 *  16-May-94	bsa	Made some minor changes to make the gnu compiler
 *			happy.
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  02-17-94    Leo     Removed the PC_OBSOLETE remove_from_list.
 *  03-29-93    alb     fixed create_mbuff: changed way mbuff->path is
 *                      initialized
 *  03-24-93    jhp     added support for incremental loading of dsp libraries. 
 *                      new_dsp_lib is correctly initialized and set
 *  01-18-93    alb     fixed find_mod_buff: hoisted loop invariant statement
 *  12-09-92    alb     obsoleted remove_from_list
 *  11-18-92    alb     initialized compile member in constructors,
 *                      changed find_mod_buff to compare physical files
 *                      rather than strings, defined remove_from_list
 *  11-05-92    alb     added constructor that initializes program name
 *  10-31-91    EYM     Casted args for gen_insert().
 *  10-29-91    JHP     Addeed pattern table
 *  09-23-91    JHP     Added routines to handle the restrictions on using 
 *                      dsp libraries in pattern modules (only one use statement 
 *                      per module and only one library can be used per program)
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <string.h>

#include "include/ltx_std.h" 
 
#include "include/pmod_buff.hxx"
#include "include/prog_info.hxx" 
#include "include/math.hxx" 

#include "include/cmanag.h" 
#include "include/heap.h"
/*#include "include/gen_ll.h"*/
#include "include/ltx2_error.h" 
#include "include/pat_stmtp_list.hxx"
#include "include/pat_buff.hxx" 
 
EXPORT PROG_INFO *prog_info; 
 
/*-h-   CONSTRUCTOR PROG_INFO::PROG_INFO (mbuff_ptr) 
 * 
 *      MOD_BUFF        **mbuff_ptr         - pointer to head of global module  
 *                                            list 
 * 
 *      Creates global program information.  If mbuff_ptr is not specified  
 *      creates an internal one.  The filename is initialized to the NULL
 *      string. 
 */ 
 
CONSTRUCTOR PROG_INFO::PROG_INFO (MOD_BUFF_LL *mbuff_ptr) 
                : pat_tbl (64 * 1024, 10, 0, SKIP_INDEX_0)
{ 
    new_dsp_lib = YES;
    dsp_lib = (TEXT *)NULL;
    if (mbuff_ptr)
        mod_buff_ptr = mbuff_ptr; 
    else 
        mod_buff_ptr = &i_mod_buff;
    compile = NO; 
} 


/*-h-   CONSTRUCTOR PROG_INFO::PROG_INFO (filename, mbuff_ptr) 
 * 
 *      TEXT *filename                      - Cadence program file name
 *      MOD_BUFF        **mbuff_ptr         - pointer to head of global module  
 *                                            list 
 * 
 *      Creates global program information.  If mbuff_ptr is not specified  
 *      creates an internal one. Initializes stored filename as the full
 *      pathname of the Cadence program file name.
 */ 
 
CONSTRUCTOR PROG_INFO::PROG_INFO (TEXT *filename, MOD_BUFF_LL *mbuff_ptr) 
                : pat_tbl (64 * 1024, 10, 0, SKIP_INDEX_0), 
                  prog_file (filename)
{   
    STS sts; 
    new_dsp_lib = YES;
    dsp_lib = (TEXT *)NULL;
    if (mbuff_ptr)
        mod_buff_ptr = mbuff_ptr; 
    else 
        mod_buff_ptr = &i_mod_buff;
    prog_file.full_path ((TEXT *)NULL , sts);  // NULL: change in place  
    if (!sts.ok())
        {
        fprintf (stderr, 
        "FATAL_ERROR: bad pathname '%s', does not exist or cannot be accessed",
         filename);
        abort ();
        }
    compile = NO;
} 

 
/*-h-   MOD_BUFF *PROG_INFO::find_mod_buff (TEXT *pathname) 
 * 
 *      TEXT            *pathname       - full network pathname (//node/...) 
 *                                        of module to look for 
 * 
 *      find_mod_buff looks for a module in the global module list with the  
 *      path pathname.  If found it returns a pointer to it, otherwise it 
 *      returns NULL.  Physical files are compared (inodes) rather than
 *      strings. 
 */ 
 
MOD_BUFF *PROG_INFO::find_mod_buff (TEXT *pathname) 
{ 
    MOD_BUFF    *mbuff; 
    FILENAME    tmp1;
    FILENAME    tmp2 (pathname);
 
    for (mbuff = mod_buff_ptr->iterate(); mbuff; mbuff = mod_buff_ptr->next()) 
        { 
        tmp1 = mbuff->path;
        if (eq (tmp1, tmp2)) 
            return (mbuff); 
        } 
 
    return (NULL); 
} 

/*-h-   MOD_BUFF *PROG_INFO::create_mbuff (pmod, user) 
 * 
 *      PMOD_BUFF       *pmod       - pattern module to create module from 
 *      PMOD_BUFF       *user       - pattern module that is using pmod
 * 
 *      Creates a generic (cadence/pattern) module buffer, initializes it from 
 *      pmod and adds it into the list modules in the program.   
 */ 

MOD_BUFF *PROG_INFO::create_mbuff (PMOD_BUFF *pmod, PMOD_BUFF *user) 
{ 
/*    MOD_BUFF    *mbuff = (MOD_BUFF *) calloc (1, sizeof (MOD_BUFF)); */
    MOD_BUFF    *mbuff = new MOD_BUFF;
    if (!mbuff)
        return NULL;
    
  //fill in name information and the like 
    strcpy (mbuff->use_path, pmod->use_path());
    strcpy (mbuff->path, pmod->full_path()); 
    mbuff->flags = 0; 
    mbuff->tmethod_sym = NULL;
    mbuff->tmethod_mod_id = 0;
    mbuff->tmethod_phases = 0;
    set_bit (mbuff->flags, MOD_NOWRITE, pmod->readonly()); 
    set_bit (mbuff->flags, MOD_READONLY, pmod->readonly());
    add_mbuff_user (mbuff, user); 

  //fill in the pattern module associated with this module
/* BOBG:
    mbuff->pmod = pmod;
*/

  //add the module buffer into the global list of modules
    //    gen_insert ((LINK *)mbuff, (LINK **)mod_buff_ptr);
    mod_buff_ptr->append(mbuff);
    
    return (mbuff);
} 
 
 
/*-h-   MOD_BUFF *PROG_INFO::find_pmod (PMOD_BUFF *pmod)
 * 
 *      PMOD_BUFF       *pmod       - pattern module to find
 * 
 *      Searches for pmod in the global list of modules and returns the module buffer 
 *      that corresponds to it.  If not found, returns NULL
 */ 
 
MOD_BUFF *PROG_INFO::find_pmod (PMOD_BUFF *) 
{ 
/* BOBG:
    MOD_BUFF    *mbuff; 
    for (mbuff = mod_buff_ptr->iterate(); mbuff; mbuff = mod_buff_ptr->next()) 
        if (mbuff->pmod == pmod) 
            return (mbuff); 
*/
 
    return (NULL); 
}
 
/*-h-   VOID add_mbuff_user (MOD_BUFF *mbuff, PMOD_BUFF *user) 
 * 
 *      MOD_BUFF        *mbuff      - module that is being used 
 *      PMOD_BUFF       *pmod_buff  - pattern module that is using mbuff 
 * 
 *      Adds the user to the list of users of mbuff. 
 */ 
 
VOID add_mbuff_user (MOD_BUFF *mbuff, PMOD_BUFF *user) 
{ 
    MOD_LIST *ml = (MOD_LIST *) calloc (1, sizeof (MOD_LIST));
    ml->mbuff = prog_info->find_pmod (user); 
    ml->next = mbuff->users; 
    mbuff->users = ml; 
}
 
/*-h-   MOD_LIST *del_mod_list (mlist, mbuff)
 *
 *      MOD_LIST    *mlist - current head of list
 *      MOD_BUFF    *mbuff - module buffer to delete from list
 *
 *      Deletes a MOD_BUFF from a MOD_LIST, and returns the head of the list.
 */

MOD_LIST *del_mod_list(MOD_LIST *mlist, MOD_BUFF *mbuff)
{
    MOD_LIST                *ml;
    MOD_LIST                *last_ml;

  //look for thie module
    for (ml = mlist, last_ml = (MOD_LIST *)NULL; ml; last_ml = ml, ml = ml->next)
        if (ml->mbuff == mbuff)
            {
            if (last_ml)
                last_ml->next = ml->next;
            else
                mlist = ml->next;

            lfree ((TEXT *)ml);
            break;
            }

    return (mlist);
}

/*-h-   VOID PROG_INFO::declare_dsp_lib (TEXT *pathname, PAT_STMT *s, STS &sts) 
 * 
 *      TEXT        *pathname       - full pathname of dsp library 
 *      PAT_STMT    *s              - statement making declaration 
 *      STS         &sts            - returned status 
 *
 *      Insures that only one dsp library is included per program.  Returns 
 *      a bad status if the pathname is different from the active dsp 
 *      library for the program.
 * 
 *      Two lists are used to keep track of the the various dsp library 
 *      use statements.  The active_dsp_lib_stmts keeps track of those 
 *      use statements that use the active dsp library name.  The  
 *      other_dsp_lib_stmts list keeps track of all other names.  This is 
 *      necessary so that unuse_dsp_lib() can find a new library to declare 
 *      when necessary.
 */ 
 
VOID PROG_INFO::declare_dsp_lib (TEXT *pathname, PAT_STMT *s, STS &sts) 
{
    if (!dsp_lib)
        {
        dsp_lib = alloc_str (pathname); 
        active_dsp_lib_stmts.append (s); 
        new_dsp_lib = YES;
        }
    else if (strcmp (pathname, dsp_lib) == 0) 
        active_dsp_lib_stmts.append (s); 
    else // different library specified 
        { 
        other_dsp_lib_stmts.append (s); 
        sts.error (MULTIPLY_DEF,
            "Only one dsp library/program: '%s' already used in %s", dsp_lib,
            active_dsp_lib_stmts[0]->find_pat_buff()->name()); 
        } 
 
} 
 
/*-h-   VOID PROG_INFO::unuse_dsp_lib (PAT_STMT *s) 
 * 
 *      PAT_STMT            *s          - statement no longer declaring a dsp 
 *                                        library 
 * 
 *      unuse_dsp_lib removes s from the dsp library declaration lists.  If 
 *      s was the last declaration of the current name it will recompile 
 *      statements that use different names.  The recompilation stops when 
 *      a valid declaration is found or there are no other declaring  
 *      statements left
 */ 
 
VOID PROG_INFO::unuse_dsp_lib (PAT_STMT *s) 
{ 
    PAT_BUFF    *pbuff;
    PAT_STATE   pat_state; 
    LCOUNT      elem;

  //if s declares the active name
    if (active_dsp_lib_stmts.del_elem (s)) 
        { 
      //if no more statements declare the active library
        if (!active_dsp_lib_stmts.len()) 
            { 
            delete dsp_lib; 
            dsp_lib = (TEXT *)NULL;
            new_dsp_lib = YES;

            //  Loop through the other statements looking for one that can 
            //  declare a dsp library.  The list is traversed in the odd 
            //  manner (from back to front) because the list can be modified 
            //  by the recompile() call.  
            //
            while ( (elem = other_dsp_lib_stmts.len()) ) 
                { 
              //recompile this declaration
                s = other_dsp_lib_stmts[elem-1];
                pbuff = s->find_pat_buff();
                pbuff->new_pat_state (pat_state);
                s->recompile(); 
                pbuff->restore_pat_state (pat_state);
 
              //if the declaration succeeded we are all done
                if (dsp_lib) 
                    return; 
                } 
            } 
        }
    else 
      //remove the statement from the other declarations list
        other_dsp_lib_stmts.del_elem(s); 
} 
