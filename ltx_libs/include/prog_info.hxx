#ifdef CLASS_DOC 
 
NAME 
    PROG_INFO  -  program wide information class 
 
BASE CLASS 
    None
 
SYNOPSIS 
    PROG_INFO       PROG_INFO (MOD_BUFF **mbuff_ptr = NULL)
                MOD_BUFF        *mod_buff() 
                VOID            module_buff (MOD_BUFF *)
                MOD_BUFF        *find_mod_buff (TEXT *pathname)
                MOD_BUFF        *find_pmod (PMOD_BUFF *pmod)
                MOD_BUFF        *create_mbuff (PMOD_BUFF *pmod, PMOD_BUFF *user) 
                VOID            declare_dsp_lib (TEXT *pathname, PAT_STMT *s,  
                                                 STS &sts) 
                TEXT            *dsp_lib_path()               
                VOID            dsp_lib_loaded() 
                BOOL            is_dsp_lib_loaded() 
                VOID            unuse_dsp_lib (PAT_STMT *s) 
                WORD            alloc_pat_num (PAT_BUFF *pb)
                WORD            alloc_pat_num (WORD pat_num, PAT_BUFF *pb)
                WORD            realloc_pat_num (WORD cur_pat_num, WORD new_pat_num, PAT_BUFF *pb) 
                VOID            dealloc_pat_num (pat_num)
                PAT_BUFF_TBL    &ptbl() 
                LCOUNT          max_pat_num()
                BOOL            compile()
                VOID            compile (BOOL) 
OBSOLETE        VOID            remove_from_list (MOD_BUFF *)

    extern      VOID            add_mbuff_user (MOD_BUFF *mbuff, PMOD_BUFF *user)
                MOD_LIST        *del_mod_list(MOD_LIST *mlist, MOD_BUFF *mbuff) 

DATA TYPES 
    MOD_BUFF            - cadence/pattern module
    PMOD_BUFF           - pattern module
    MOD_LIST            - list of module buffers and the statements that declare 
                          the modules

DESCRIPTION  
    PROG_INFO contains all of the information that is global to the entire 
    Cadence program.  It is used to make it easier for test programs to manag 
    two cadence programs simultaneously.  It also provides a single place for 
    all global information.

PROG_INFO METHODS 

    PROG_INFO (MOD_BUFF **mbuff_ptr = NULL)
 
        Initializes an empty set of global information.  If mbuff_ptr is specified 
        it should point to a global used as the head of the modules in the 
        program.  If NULL, an internal pointer will be used.
 
    MOD_BUFF *module_buff() 
 
        Returns a pointer to the first module in the list of modules in the 
        program 
 
    VOID module_buff (MOD_BUFF *mbuff) 
 
        Sets the global module buffer list to mbuff

    MOD_BUFF *find_mod_buff (TEXT *pathname)
 
        Looks for a module with the same network pathname (//node/...) as 
        pathname.  Returns it if found, otherwise returns NULL 

    MOD_BUFF *find_pmod (PMOD_BUFF *pmod)

        Looks for he module that contains the pattern module 'pmod'.  Returns 
        NULL if not found.

    MOD_BUFF *create_mbuff (PMOD_BUFF *pmod, PMOD_BUFF *user) 

        Creates a generic (cadence/pattern) module buffer, initializes it from 
        pmod and adds it into the list modules in the program.   

    VOID declare_dsp_lib (TEXT *pathname, PAT_STMT *s, STS &sts) 
 
        Insures that only one dsp library is included per program.  Returns 
        a bad status if the pathname is different from the active dsp 
        library for the program. 

    TEXT *dsp_lib_path()

        Returns address of string storing pathname of dsp library pathname

    VOID dsp_lib_loaded() 
 
        Marks the current dsp library as loaded into the hardware 
 
    BOOL is_dsp_lib_loaded() 
 
        Returns YES if the current dsp library is loaded into the hardware, NO 
        otherwise.  Depends on the timely calling of dsp_lib_loaded() (above) 

    VOID unuse_dsp_lib (PAT_STMT *s) 
 
        Removes the declaration of the dsp library from s.  Should be called 
        for any use dsp_function statement that called declare_dsp_lib()

    WORD alloc_pat_num (PAT_BUFF *pb) 
 
        Allocates a pattern number for the specified pattern buffer.  Returns  
        the pattern number and adds pb into the global pattern table.
 
    WORD alloc_pat_num (WORD pat_num, PAT_BUFF *pb) 
 
        Allocates the specified pattern number for the specified pattern buffer.  Returns  
        the pattern number and adds pb into the global pattern table.
 
    WORD realloc_pat_num (WORD cur_pat_num, WORD new_pat_num, PAT_BUFF *pb) 

        Frees the current pattern number and allocates the specified pattern number
        for this pattern.  pb is places into the new location in the global pattern
        table.

    VOID dealloc_pat_num (pat_num) 
 
        Deallocates the specified pattern number from the pattern table and 
        frees it for future use 

    PAT_BUFF_TBL &ptbl() 
 
        Returns a reference to the global pattern table.
 
    LCOUNT max_pat_num() 
 
        Returns the maximum pattern number that has been used

    FILENAME &program_name (VOID)

        Returns a reference to the Cadence program FILENAME.
        The name string is obtained as prog_info->program_file().name()

    FILENAME &program_name (TEXT *pname)

        Sets the Cadence program file name to pname.  If there is
        already a name, it is replaced with pname. Returns a reference to
        the name. 

    BOOL recompile ()

        Returns the value of the recompile flag.

    VOID recompile (BOOL arg)

        Sets the value of the recompile flag to 'arg'.

    VOID remove_from_list (MOD_BUFF *mbuff) -- OBSOLETE

        Removes mbuff from the global modules list stored by this object.

EXTERNS
    VOID add_mbuff_user (MOD_BUFF *mbuff, PMOD_BUFF *user)
 
        Adds user to the list of modules that use mbuff.

    MOD_LIST *del_mod_list(MOD_LIST *mlist, MOD_BUFF *mbuff) 
 
        Deletes the element from MOD_LIST that contains mbuff.  Returns the new 
        list.  


SEE ALSO 
    lman pat_buff
    lman pat_info 
    lman pmod_buff 
 
KEYWORDS 
    prog_info       - program global information 

NOTES: 
     
    13-Aug-91   JHP     Needs to have other global information added (such 
                        as input and output block tables) 
 
REVISION HISTORY 

    02-05-13    ming    Changed PROG_INFO to use MOD_BUFF_LL. -- ALIGNMENT project
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    16-May-94	bsa	Changed mod_buff() to module_buff() to make the
			gnu compiler happy.
    02-17-94    Leo     Removed remove_from_list.
    07-26-93    jhp     Added alloc_pat_num(pat_num, pat_buff), and 
                        realloc_pat_num (cur_pat_num, pat_num, pat_buff).
                        These are used to recreate pattern buffers from
                        object files with their original pattern numbers
    07-20-93    Ken     Added ssd capability
    03-24-93    jhp     added dsp_lib_loaded() and is_dsp_lib_loaded()
    12-09-92    alb     obsoleted remove_from_list
    11-18-92    alb     added recompile member and inlines, remove_from_list
    11-05-92    alb     added FILENAME member and methods
    10-19-92    alb     added menber function dsp_lib_path()
    08-Mar-92   JHP     Added vms20_input vms8_measure, spgs_blks and spgr_blks 
                        tables for use when reading object files
    29-Oct-91   JHP     Added pattern table
    13-Aug-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC
 
#ifndef PROG_INFO_HXX
#define PROG_INFO_HXX 
 
#include <util/ltx_trans_path.h>
#include "include/pat_buff.hxx"
#include "include/tbl.hxx" 
#include "include/filename.hxx"
#include "include/cmanag.h"

class PSYM; 
DEFINE_TBL (PSYM);

class PROG_INFO { 
    MOD_BUFF_LL     *mod_buff_ptr;          // pointer to actual module list
    MOD_BUFF_LL     i_mod_buff;             // module list to use if non specified
    BOOL            new_dsp_lib;            // YES if dsp library name has changed 
                                            // since it was last loaded
    TEXT            *dsp_lib;               // active dsp li
    PAT_STMTP_LIST  active_dsp_lib_stmts;   // statements that declare the active 
                                            // dsp library name
    PAT_STMTP_LIST  other_dsp_lib_stmts;    // statements that declare other 
                                            // dsp libraries.
    PAT_BUFF_TBL    pat_tbl;                // pattern table
    FILENAME        prog_file;              // Cadence program file name 
    BOOL            compile;                // YES if any pattern module
                                            // required recompilation  
 
public:
        PROG_INFO (TEXT *filename, MOD_BUFF_LL *mbuff_ptr = NULL); 
        PROG_INFO (MOD_BUFF_LL *mbuff_ptr = NULL); 
    
    VOID            module_buff (MOD_BUFF_LL *mbuff_ptr) 
                        { mod_buff_ptr = mbuff_ptr; } 
    MOD_BUFF        *find_mod_buff (TEXT *pathname);
    MOD_BUFF        *find_pmod (PMOD_BUFF *pmod);
    MOD_BUFF        *create_mbuff(PMOD_BUFF *pmod, PMOD_BUFF *user);
    VOID            declare_dsp_lib (TEXT *pathname, PAT_STMT *s, STS &sts);
    VOID            unuse_dsp_lib (PAT_STMT *s);
    WORD            alloc_pat_num (PAT_BUFF *pb) 
        {
        STS sts(STS_DIE);
                        LCOUNT pat_num = pat_tbl.alloc(sts); 
                        pat_tbl.set (pat_num, pb, sts);  
                        return ((WORD) pat_num); 
                        }
    WORD            alloc_pat_num (WORD pat_num, PAT_BUFF *pb) 
        {
        STS sts(STS_DIE);
                        pat_tbl.alloc (pat_num, sts); 
                        pat_tbl.set (pat_num, pb, sts);  
                        return ((WORD) pat_num); 
                        }
    WORD            realloc_pat_num (WORD cur_pat_num, WORD new_pat_num, PAT_BUFF *pb) 
        {
        STS sts(STS_DIE);
                        pat_tbl.free (cur_pat_num, sts);
                        pat_tbl.alloc (new_pat_num, sts); 
                        pat_tbl.set (new_pat_num, pb, sts);  
                        return ((WORD) new_pat_num); 
                        }
    VOID            dealloc_pat_num (WORD pat_num) 
                        { STS sts(STS_DIE); pat_tbl.free (pat_num, sts); }
    PAT_BUFF_TBL    &ptbl() 
                        { return (pat_tbl); }
    LCOUNT          max_pat_num() 
                        { return (pat_tbl.max_alloc()); }

    TEXT            *dsp_lib_path (void)
                        {
                         return dsp_lib;
                        }

    VOID            dsp_lib_loaded() 
                        { new_dsp_lib = NO; } 
 
    BOOL            is_dsp_lib_loaded() 
                        { return (!new_dsp_lib); }

    FILENAME        &program_name (VOID)
                        { return prog_file;} 

    FILENAME        &program_name (TEXT *pname, STS &sts)
                        { 
                        prog_file = pname; 
                                          // NULL: change in place
                        prog_file.full_path ((TEXT *)NULL, sts);
                        return prog_file;
                        } 

    BOOL            recompile ()
                        { return compile; }

    VOID            recompile (BOOL arg)
                        { compile = arg; }

        

  //tables that relate the original vms20 input, vms8 measure and spg block  
  //numbers to their new symbols. Used when reading in pattern object modules
    PSYM_TBL        vms20_input;            // vms20 input blocks 
    PSYM_TBL        vms8_measure;           // vms8 measure blocks 
    PSYM_TBL        spgs_blks;              // spg send blocks 
    PSYM_TBL        spgr_blks;              // spg receive blocks
    PSYM_TBL        ssd_blks;               // ssd record blocks
    }; 
 
extern PROG_INFO *prog_info;        // current global information
 
extern VOID add_mbuff_user (MOD_BUFF *mbuff, PMOD_BUFF *user);
extern MOD_LIST *del_mod_list (MOD_LIST *mlist, MOD_BUFF *mbuff);
 
#endif
