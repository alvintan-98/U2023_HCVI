/* 
 *  pmod_buff.cxx  --  module level pattern buffer (environment page)  
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-12-15    bobg    SPR 9258: In PMOD_BUFF constructors: Initialize
 *                          first_read to NOT_READ.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  02-14-95    Ken     Added initializer to one of PMOD_BUFF constructors that is recursive.
 *  02-08-95    Ken     Changed PMOD_BUFF::dsp_file so that it does not expand the
 *                          to fullpath if there is no dsp file.  Also fixed it so
 *                          that it was not returning a pointer to an array on the stack
 *  02-07-95    Ken     Changed PMOD_BUFF::object_file_name and PMOD_BUFF::vti_leaf_name
 *                         so the .pmod extension is removed before the .po or .pvti 
 *                         is added.
 *  02-03-95    Ken     Added a sts.clear to the read loop, so it doesn't stop reading
 *                         input when a parse error occurs.
 *  24-Jan-95   alb     read_ascii: write bad po file messages to stderr if bomb
 *                      since transcript pad is not up yet
 *  12-06-94    Leo     Changed dsp_file to return dsp_file_name->name() if the
 *                      link cannot be followed.
 *  11-30-94    Leo     Changed check_timestamps_strictly to check whether 
 *                      the symbolic link has changed since the last .po file
 *                      creation. Also moved dsp_file() from pmod_buff.hxx.
 *                      dsp_file() will follow the link to emulate the way the
 *                      old dsp_file() worked, for backwards compatibility.
 *                      [SPR 6090]. See object_file.hxx for more info.
 *  03-15-94    alb     check for private symbols in export_symbols_to_pattern
 *                      and export_sym
 *  02-25-94    alski   Added include of <sys/types.h>.
 *  02-18-94    Leo     Removed unnecessary include of ll.h.
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  02-02-94    alski   Moved in some inline functions that required the use
 *                      of the PRIVATES that I also move here. The inlines
 *                      proved to be too complex for some compilers.
#include <util/ltx_trans_path.h>
 *  01-27-94    judd    Removed #include <apollo/base.h>.
 *                      Changed getwd to getcwd.
 *  12-08-93    alb     spr 4716: corrected error in cadence_users,
 *                      added line in PMOD_BUFF destructor to skip over
 *                      used module if it is already deleted
 *  11-09-93    alb     defined third constructor with only pathname argument
 *                       defined check_use_stamps, check_used_plist, on_plist,
 *                      delete_used_plist
 *  11-04-93    alb     added define NO_CHECK_PO_STAMPS  to suppress checking
 *                      of po file stamps for po files  debugging
 *  10-25-93    alb     spr 4478: Added check_program_path() method and called
 *                      it in time_stamps_ok()
 *  09-10-93    Ken     Added comment explaining the significance of the recompile bit
 *                          in prog info.
 *  09-01-93    alb     export_sym: call import_decl unconditionally as before
 *  08-20-93    alb     export_sym: return if argument equals address returned
 *                      from lookup in import table; mark symbol undefined
 *                      if already defined and declarer is dummy_stmt
 *  08-17-93    alb     export_symbols_to_pattern:  added case for constants
 *  07-24-93    alb     set recompiled flag in read_ascii, and initialized it
 *                      to NO in constructors
 *  07-20-93    Ken     Added exporting of fmts & pins from modules
 *  07-15-93    JHP     Added checks for incompatible object modules
 *  07-10-93    JHP     Added printout to indicate when a pattern module
 *                      is being compiled
 *  06-08-93    JHP     Added debug_read_timing printouts
 *  05-11-93    alb     constructor: change m_name.dir to m_name.path
 *  04-23-93    alb     corrected mistake in obj_file_name causing mangling
 *                      of names containing '.'
 *  04-08-93    alb     support for dsp_lib stamp in object file:
 *                      - constructor: replaced "not defined" with NO_PATH
 *                      - check_timestamps_strictly: added comparison of
 *                        dsp library mod time
 *  04-07-93    alb     is_pattern_mod: initialized local pdata to NULL to
 *                      prevent crash when debugger started with empty file
 *  04-01-93    alb     fixed error message when object file can't be read,
 *                      was reporting wrong file name
 *  03-29-93    alb     made destructor check for Cadence users before
 *                      deleting a pattern module which has no pattern
 *                      module users
 *  02-22-93    alb     bomb if read_po_file fails
 *  02-08-93    alb     added export_symbols_to_pattern
 *  02-04-93    alb     Added dump_sym_table 
 *  02-03-93    alb     Added trace in declare_sym conditional on 
 *                      TRACE_DECLARE_SYM
 *  01-27-93    alb     Added deletion of edbuffs and mod_buff in destructor
 *                      by delete_pmod_edbuffs() there..
 *  01-04-93    Ken     Changed clear_mod() to use the inc_load method
 *  12-7-92     alb     added time_stamp_ok
 *  11-12-92    alb     added call to read_po_file,
 *                      defined check_time_stamps_strictly, check_source_path
 *  11-5-92     alb     changed methods to use FILENAME type names
 *                      supercedes 10-15-92 change
 *  10-15-92    alb     corrected full_path(); was adding extra slash to pathname
 *  03-08-92    JHP     Added dump_wcm(), dump_expr(), dump_labels(),  
 *                      dump_blk_use(), dump_use_set(), and clear_mod()
 *  09-23-91    JHP     Changed is_pattern_mod() to also stop on the first line
 *                      with an error (so it wouldn't continue for a long time 
 *                      in files without valid statements).  Set the pattern 
 *                      state globals correctly in dump_listing().
 *  09-05-91    EYM     Added dsp_file_name to PMOD_BUFF constructors.
 *  08-15-91    Ken     Added new_state and restore state around mod_buff destructor
 *  31-Jul-91   JHP     Changed name to pmod_buff
 *  17-Jul-91   JHP     Added destructor and remove_exports()
 *  10-Jun-91   JHP     Created 
 */ 
 
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/file.h> 

#include "include/ltx_std.h" 
#include "include/util.h"
#include "include/strlib.h" 
#include "include/files.h"
#include "include/editor.h"
#include "include/tw.h"
#include "include/ltx2_error.h"
#include "include/cmanag.h" 
#include "include/edsubs.h"
#include "include/cedsubs.h"
#include "include/pmod_buff.hxx" 
#include "include/string.hxx"
#include "include/indent_strm.hxx"
#include "include/pat_data.hxx"
#include "include/object_file.hxx" 
#include "include/prog_info.hxx"

extern BOOL debug_read_timing;
PRIVATE BOOL check_used_plist (SRC_STAMP_LIST &ulist, PMOD_BUFFP_LIST &plist);
PRIVATE BOOL on_plist (FILENAME &fn, PMOD_BUFFP_LIST &plist);
PRIVATE const char  *DEBUGGER_EXTENSION = ".po";       // for object files loaded in debugger 
                                                // and created by "save"
PRIVATE const char *VTI_EXTENSION = ".pvti";          // for object files created by "make"
PRIVATE TEXT ubuf[MAX_PNAME];
PRIVATE TEXT tmp_path[MAX_PNAME];

PMOD_BUFFP_LIST plist; // used by check_use_stamps below


// uncomment following line to suppress checking of po file path and time stamps
//#define NO_CHECK_PO_STAMPS
                              
/*-h- BOOL cadence_users (pbuff)
 *    PMOD_BUFF *pbuff      -- address of pattern module object
 *
 *  returns YES if a pattern module is used by at least one
 *  Cadence module.
 */

PRIVATE BOOL cadence_users (PMOD_BUFF *pbuff)
    {
    MOD_BUFF *mbuff = prog_info->find_pmod (pbuff); 
    if (!mbuff)
        return NO; 
    // spr 4716: was not checking for Cadence module specifically
/* BOBG: So code compiles:
    for (ml = mbuff->users; ml; ml = ml->next)
        if (ml->mbuff->type != MT_DIGPAT)
            return YES;
*/
    return NO;
    }

//#define TRACE_DECLARE_SYM
 
/*-h-   CONSTRUCTOR PMOD_BUFF::PMOD_BUFF (parent_mod, mod_name, mod_dir)
 * 
 *      PMOD_BUFF   *parent_mod     - module that uses this one
 *      TEXT        *mod_name       - name of this module 
 *      TEXT        *mod_dir        - directory of this module
 * 
 *      creates a module buffer with parent_mod, mod_name, and mod_dir.   
 */ 
 
CONSTRUCTOR PMOD_BUFF::PMOD_BUFF (PMOD_BUFF *parent_mod, TEXT *mod_name,  
                                TEXT *mod_dir, TEXT *use_path):
                         m_name (mod_name), m_use_path (use_path) 
    {
    if (parent_mod)
        pat_parents.append (parent_mod);
    
    m_leaf = new FILENAME (m_name.leaf(ubuf));
    m_dir = new FILENAME (mod_dir);
    dsp_file_name = new FILENAME (NO_PATH);
    d_obj_name = (FILENAME *)NULL;
    v_obj_name = (FILENAME *)NULL;
    recomp = NO;
    first_read = NOT_READ;
    } 

/*-h-   CONSTRUCTOR PMOD_BUFF::PMOD_BUFF (pathname, use_path, parent, sts) 
 * 
 *      TEXT        *pathname       - pathname of pattern module (can be relative
 *                                    or absolute) Pathname should exist and 
 *                                    be readable.  A bad status will be  
 *                                    returned if it does not exist
 *      TEXT        *use_path       - pathname as specified by use statement 
 *      PMOD_BUFF   parent          - module that contains use statement 
 *      STS         &sts            - returned status
 *
 *      Creates a pattern module and fills in all of the name information from 
 *      pathname and use_path.  This call is preferred over the above  
 *      constructor.
 */ 
 
CONSTRUCTOR PMOD_BUFF::PMOD_BUFF (TEXT *pathname, TEXT *use_path,  
                                  PMOD_BUFF *parent, STS &sts):
                   m_name (pathname), m_use_path (use_path) 
    { 

    if (parent) 
        pat_parents.append (parent); 
 
  //determine if the module can be written back 
    readonly (access (pathname, W_OK) == -1);

    m_leaf = new FILENAME;
    m_dir  = new FILENAME;
    d_obj_name = (FILENAME *)NULL;
    v_obj_name = (FILENAME *)NULL;
    dsp_file_name = new FILENAME (NO_PATH); 
 
  //determine the module name, directory, and leafname
    m_name.full_path ((TEXT *)NULL, sts);  // NULL: change name in place
    if (!sts.ok())
        return; 
    // when next 2 lines are combined like third line, they don't work
    m_name.path (ubuf);
    *m_dir = ubuf;
    *m_leaf = m_name.leaf (ubuf);
    recomp = NO;
    first_read = NOT_READ;
    }     


/*-h-  PMOD_BUFF::PMOD_BUFF (pathname)
 *     TEXT *pathname            -- pathname of of used module
 *
 *  Special constructor used in checking used module stamps in po files.
 *  It tells parent class PAT_BUFF constructor not to allocate a pattern
 *  number since the object remains in memory.  The only accessed members
 *  are the pattern object file name (d_obj_name) and m_name which is
 *  used in determining that file name.  Also, the PAT_BUFF destructor does
 *  nothing when the pattern number is -2.  A further refinement would
 *  be to tell the superclass PAT_INFO constructor to do nothing.
 */

CONSTRUCTOR PMOD_BUFF::PMOD_BUFF (TEXT *pathname): m_name (pathname),
                        PAT_BUFF (NULL, -2) // must not allocate pattern number
    { 
    d_obj_name = (FILENAME *)NULL; /* debugger_obj_file_name checks this & its uninitialized! */
    d_obj_name = new FILENAME 
                    ( debugger_obj_file_name (prog_info->program_name()));
    recomp = NO;
    }

/*-h-   DESTRUCTOR PMOD_BUFF::~PMOD_BUFF() 
 * 
 *      Deletes the module and all of its patterns 
 */ 
 
DESTRUCTOR PMOD_BUFF::~PMOD_BUFF() 
    { 
    PMOD_BUFF    *mbuff; 
    PAT_BUFF    *pbuff;
    PAT_STATE   save_state; 
    MOD_BUFF    *mb;

    new_pat_state (save_state);

   // destructors for m_name and m_use_path run automatically
   // since these are type FILENAME rather than FILENAME *

    if (m_dir)
        delete m_dir;  
    if (m_leaf)
        delete m_leaf;
    if (dsp_file_name)
        delete dsp_file_name;
    if (d_obj_name)
        delete d_obj_name;
    if (v_obj_name)
        delete v_obj_name;
 
  //delete all of the modules used by this one that have no other parents 

    for (INT i = 0; i < modules.len(); i++)
        {  
        mbuff = modules[i];
        // spr 4716: in cases of circular usages, a used module may have
        //           been deleted already -- delete_pmod_edbuffs would
        //           call crash in this case 
        mb = prog_info->find_pmod (mbuff);
        if (!mb)
            continue;
        mbuff->parents().del_elem (this); 
        // spr 4716: if all users are also used by the module, it should
        //           be deleted even if its parents list is non-null.
        //           Otherwise, there will be dangling use module statements
        if ((!mbuff->parents().len() || only_circular_users (mb)) // cmanag.cxx
             && ! cadence_users (mbuff))
            { 
            // Obsolete (in fact, this whole file is obsolete): delete_pmod_edbuffs (mbuff);
            delete (mbuff); 
            }
        } 
 
  //delete all the patterns contained in this module
  //in destructor, TC will be asked to unload any that are currently loaded 
    while ( (pbuff = patterns.del_head()) ) 
        delete (pbuff); 

    restore_pat_state (save_state);

    } 


/*-h-    TEXT *PMOD_BUFF::dsp_file()
 *
 *  Moved from pmod_buff.cxx. This will return full_path of the dsp_file_name
 *  as long as a dsp file was defined.  Otherwise it will return NO_PATH
 *
 */
TEXT *PMOD_BUFF::dsp_file()
    { 
    STS sts;

    // Short circuit the whole thing if there's no dsp library -----------------------
    if (!(strcmp (dsp_file_name->name(), NO_PATH)))
        return dsp_file_name->name();

    tmp_path[0]=EOS;
    dsp_file_name->full_path(tmp_path,sts);
    if (sts.ok())
        return tmp_path;
    else
        return dsp_file_name->name();
    }

#ifndef NO_CHECK_PO_STAMPS  // defined at top of this file

/*-h-   BOOL check_timestamps_strictly (hdr)
 *      MOD_HDR_REC &hdr        -- pattern object file header
 *
 *  Returns YES if the time stamp of the module object file is exactly
 *  the same as the file system modification date of the module source
 *  file. 
 *  Using this test will force a recompile after a module
 *  source file is moved even if the object file is moved as well. 
 *  Applies same tests to dsp library file.
 */

BOOL PMOD_BUFF::check_timestamps_strictly (MOD_HDR_REC &hdr)
    { 
    FILENAME path,link;
    TEXT flink[1024];
    STS sts;
    // check time stamp for pattern module
    if (hdr.mod_time() != m_name.mod_time())
        return NO; 
    path = hdr.dsp_path();
    link = hdr.dsp_link();

    // if the pathname is == NO_PATH then just exit with a YES

    if ((!strcmp(path.name(), NO_PATH)) && (!strcmp(link.name(), NO_PATH)))
        return YES;

    flink[0]=EOS;
    link.full_path(flink,sts);
    if (!sts.ok())
        return NO;
    // if link is no longer pointing to what it used to point to, return NO
    if (flink && strlen(flink) && strcmp(flink,hdr.dsp_path()))
        return NO;
    // check time stamp for dsp library
    return hdr.dsp_mod_time() == path.mod_time();
    }

/*-h-   BOOL PMOD_BUFF::check_source_path (hdr)
 *      MOD_HDR_REC &hdr    -- pattern object file header
 *
 *      Returns YES if the module source path stored in the object file header
 *      represents the same file as the pattern module source file.
 */

BOOL PMOD_BUFF::check_source_path (MOD_HDR_REC &hdr)
    {
    FILENAME tmp(hdr.path());
    return eq (tmp, m_name);
    }  

/*-h-   BOOL PMOD_BUFF::check_program_path (MOD_HDR_REC &hdr)
 *      MOD_HDR_REC &hdr    -- pattern object file header
 *
 *  Returns YES if the pathname of the program from which the pattern
 *  object file was created matches the pathname of the program reading
 *  the pattern object file.
 */

BOOL PMOD_BUFF::check_program_path (MOD_HDR_REC &hdr)
    {
    FILENAME tmp(hdr.program_path());
    return eq (tmp, prog_info->program_name()); 
    } 

/*-h-   BOOL PMOD_BUFF::check_use_stamps (MOD_HDR_REC &hdr)
 *      MOD_HDR_REC &hdr   -- pattern object file header
 *
 *  Returns YES if no used module requires recompiling.  Recurses throughout
 *  chain of used modules.
 */

BOOL PMOD_BUFF::check_use_stamps (MOD_HDR_REC &hdr)
    {
    // plist stores list of modules already checked
    // put self on plist to avoid infinite recursion if a used module
    // uses the caller (plist is declared globally)

    plist.append (new PMOD_BUFF (m_name.name()));
    return check_used_plist (hdr.used_mod_src, plist); 
    }

#else 

BOOL PMOD_BUFF::check_timestamps_strictly (MOD_HDR_REC &)
    { return YES; }
BOOL PMOD_BUFF::check_source_path (MOD_HDR_REC &) 
    { return YES; }
BOOL PMOD_BUFF::check_program_path (MOD_HDR_REC &) 
    { return YES; }  
BOOL PMOD_BUFF::check_use_stamps (MOD_HDR_REC &)
    { return YES; }

#endif  // NO_CHECK_PO_STAMPS  
	
/*-h-   TEXT *PMOD_BUFF::vti_leaf_name (TEXT *buf)
 *
 *      TEXT *buf      -- where to put the leaf name
 *
 *      Copies into buf, the module leaf name with the extension appropriate
 *      for object files created during make.
 */
	
TEXT *PMOD_BUFF::vti_leaf_name (char *buf)
	{ 
		char buf1[MAXPATHLEN]; 
		prog_info->program_name().leaf(buf);
        remove_extension (buf, ".tp");
		strcat (buf, "_");
		m_name.leaf (buf1);
        remove_extension (buf1, ".pmod");
		strcat (buf, buf1);
		strcat (buf, VTI_EXTENSION);
		return buf;
	}

/*-h-   TEXT *PMOD_BUFF::debugger_leaf_name (TEXT *buf)
 *
 *      TEXT *buf      -- where to put the leaf name
 *
 *      Copies into buf, the module leaf name with the extension appropriate
 *      for object files created during save.
 */
	
TEXT *PMOD_BUFF::debugger_leaf_name (TEXT *buf)
	{ 
		m_name.leaf (buf); 
		strcat (buf, DEBUGGER_EXTENSION);
		return buf;
	}

/*-h-   VOID PMOD_BUFF::full_path (TEXT *pathname, STS &sts)
 *
 *      TEXT *pathname   -- the full path of the pattern module
 *      STS  &sts        -- indicates success or failure
 *
 *      Returns the full network pathname (//node/...) of the module. Can be 
 *      safely used to compare module names to one another to determine if 
 *      the modules are the same.
 */

VOID PMOD_BUFF::full_path(TEXT *pathname, STS &sts)
	{
		m_name = pathname;
		m_name.full_path ((TEXT *)NULL, sts);
		*m_dir = m_name.dir (ubuf);
		*m_leaf = m_name.leaf (ubuf);
	} 

/*-h-   BOOL PMOD_BUFF::check_used_plist (ulist, plist)
 *      SRC_STAMP_LIST &ulist           -- used module source stamp list
 *      PMOD_BUFFP_LIST *plist          -- list built so far
 *
 *  Checks the time stamps of modules used by the caller.
 *  Recurses through the entire used module chain
 *  taking care to check each module only once.
 */
 
PRIVATE BOOL check_used_plist (SRC_STAMP_LIST &ulist, PMOD_BUFFP_LIST &plist_arg)
    {
    F_STRM obj;
    MOD_HDR_REC hdr; 
    FILENAME fn;
    PMOD_BUFF *pmod;
    STS sts;

    for (INT i = 0; i < ulist.len(); i++)
        {
        fn = ulist[i].upath();
        if (on_plist (fn, plist_arg))
            continue;
        pmod = new PMOD_BUFF (fn.name()); 
        fn = pmod->debugger_obj_file_name (prog_info->program_name());
        if (!pmod->time_stamp_ok (fn, sts)) 
            {
            delete pmod;
            return NO;  
            }
        plist_arg.append (pmod);
        obj.open (fn.name(), "r", sts); // sts has to be ok
        hdr.read (obj, sts);            // sts has to be ok 
        obj.close ();
        if (!check_used_plist (hdr.used_mod_src, plist))
            return NO;
        }
    return YES;
    }
        
/*-h-   BOOL on_plist (fn, plist)
 *      FILENAME &fn            -- name of a used module
 *      PMOD_BUFFP_LIST &plist  -- list of used module buffers built so far
 *
 *  Returns YES if a module is already represented on the plist.
 */

PRIVATE BOOL on_plist (FILENAME &fn, PMOD_BUFFP_LIST &plist_arg)
    {
    for (INT i = 0; i < plist_arg.len(); i++)
        if (eq (plist_arg[i]->fname(), fn))
            return YES;
    return NO;
    }
    
/*-h-   VOID delete_used_plist ()
 *      PMOD_BUFFP_LIST &plist      -- list of used module buffers
 *
 *  Deletes the module buffers stored in the global used module list
 *  used in checking used module stamps
 */

VOID delete_used_plist (VOID)
    {
    for (INT i = 0; i < plist.len(); i++)
        delete plist[i];
    }  

/*-h-   BOOL PMOD_BUFF::stamps_checked (VOID)
 *
 *  Return YES if a modules source, program, dsp_lib have been checked.
 */

BOOL PMOD_BUFF::stamps_checked (VOID)
    {
    return on_plist (fname(), plist);
    }

                        

/*-h-   BOOL time_stamp_ok (file, sts)
 *      FILENAME &file      -- object file whose stamp is being checked
 *      STS &sts            -- error object (default sts_die)
 *
 *  Returns YES if the an object file stamp matches its source 
 *  file in terms of stored path name and modification time.
 *  Applies same test to dsp library file, if defined.
 */

BOOL PMOD_BUFF::time_stamp_ok (FILENAME &file, STS &sts)
    {
    F_STRM s_obj;
    MOD_HDR_REC hdr;

    if (!file.exists())
        return NO;

    s_obj.open (file.name(), "r", sts); 
    if (!sts.ok())
        return NO;

    hdr.read (s_obj, sts);
    s_obj.close();
    if (sts.code() == INVALID_MODULE)
        {
        sts.clear();
        return (NO);
        }
    if (!sts.ok())
        return NO;

    return check_timestamps_strictly (hdr) && check_source_path (hdr)
           && check_program_path (hdr);
    }

    

/*-h-   VOID PMOD_BUFF::read_ascii (STS &sts) 
 * 
 *      STS         &sts        - returned status
 * 
 *      read_ascii reads the specified module from the pathname specified in 
 *      the module.  It returns a bad status if there are any problems opening  
 *      or reading the file.  A good status should not be interpreted that every  
 *      line of the file compiled correctly, only that the file could be opened 
 *      and read 
 */ 
 
VOID PMOD_BUFF::read_ascii (STS &sts) 
    { 
    F_STRM      inp; 
    TEXT        buff[MAX_LINE_SIZE];
    PAT_BUFF    *pbuff;
    PAT_STATE   pstate;
    

    if (!prog_info->recompile())
        {
        if (read_po_file (sts) && sts.ok())
            return;
        
        else if (sts.ok()) // object file doesn't exist or is out-of-date
            prog_info->recompile (YES);
        
        else if (sts.code() == INVALID_MODULE)
            {
            debug_pf ("Warning: %s: %s - Recompiling\n", 
                      debugger_obj_file_name (prog_info->program_name()), sts.msg());
            prog_info->recompile (YES);
            }
        else // couldn't read object file
            {
            sts.error(DBG_STS, 
"FATAL ERROR: Pattern object file \"%s\" is unusable.\n\
Please delete this file and rerun the debugger.\n",
                      debugger_obj_file_name (prog_info->program_name()));
            return;
            }
        }   

    // Done reading in the .po file.  recompile needs to be set back to YES in order
    //  to re-enable checking previous lines for continuation character.  If this is 
    //  not done, a line with continuation lines which has a new line inserted in the
    //  middle of it WILL NOT BE RECOMPILED!
    sts.clear(); 
    recompiled (YES);

    if (debug_read_timing)
        print_time ("read_ascii: started reading ascii\n");

    open_po_source (inp, sts); 
    if (!sts.ok()) 
      return;

  //setup the buffer globals 
    new_pat_state (pstate);

  //initially, lines are added into the module buffer 
    pbuff = this;

    while (inp.readln (buff, MAX_LINE_SIZE, sts)) 
        { 
      //add the line into the buffer
        pbuff->add (buff); 
 
      //if the line starts a new pattern -- create a new pattern buffer
        if (pbuff->cur_s()->stype() == PAT_START_STMT) 
            {
            pbuff->del(); 
            pbuff = new PAT_BUFF (this); 
            patterns.append (pbuff); 
            pc_info = pbuff; 
            pat_buff = pbuff;
            pbuff->add (buff);
            }                                    
        sts.clear();
        } 
 
    inp.close();

    restore_pat_state (pstate);    

    if (debug_read_timing)
       print_time ("read_ascii: completed reading module %s\n", name());
    }

/*-h-   BOOL PMOD_BUFF::is_pattern_mod (TEXT *pathname) 
 * 
 *      TEXT        *pathname   - pathname of module to read 
 * 
 *      returns YES if the specified file contains an ascii pattern module, 
 *      NO otherwise.  It will return NO if there is any error in opening the 
 *      file.  A file is assummed to be a pattern module if the first non-empty 
 *      line (a line with just comments is considered to be empty) of the file 
 *      is a pattern module declaration
 */ 
 
BOOL PMOD_BUFF::is_pattern_mod (TEXT *pathname) 
{
    F_STRM      inp; 
    STS         sts;
    TEXT        buff[MAX_LINE_SIZE];
    PAT_STATE   pstate;
    PAT_STMT    stmt;
    PAT_DATA    *pdata = NULL; 
    VOID        *use_info;
    BOOL        pat_mod;
 
  //open the prospective pattern module file
    inp.open (pathname, "r", sts); 
    if (!sts.ok()) 
        return (NO); 
 
    new_pat_state (pstate);

  //setup the statement to use buff for its contents 
    stmt.scope = outer_scope;
    stmt.txt = buff;

  //look for the first non-blank line in the file
    while (inp.readln (buff, MAX_LINE_SIZE, sts)) 
        { 
      //parse the line -- terminating the loop on the first non-blank line
        sts.clear();
        pdata = stmt.parse (use_info, sts);
        if (pdata && ((pdata->stype() != NULL_STMT) || !sts.ok()))
            break; 
        delete (pdata); 
        pdata = (PAT_DATA *)NULL;
        } 
 
    inp.close();

    pat_mod = (pdata && (pdata->stype() == PAT_MOD_STMT));
    delete (pdata); 
 
  //set the text pointer for stmt back to NULL, so it won't try and delete it 
    stmt.txt = (TEXT *)NULL;

    restore_pat_state (pstate);

    return (pat_mod); 
} 
    
/*-h-   VOID PMOD_BUFF::dump_listing (strm) 
 * 
 *      STRM        &strm       - stream to write to 
 * 
 *      dumps out a listing of the module and all of its patterns 
 */ 
 
VOID PMOD_BUFF::dump_listing (STRM &strm) 
{ 
    INDENT_STRM istrm (&strm);
    INT         i;
    PAT_STATE   pstate;

    new_pat_state (pstate);

    istrm.printf ("Module %s:\n", name()); 
    istrm.push_indent();
    PAT_BUFF::dump_listing (istrm); 
 
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
        { 
        istrm.printf ("\nPattern %s\n", pbuff->name()); 
        istrm.push_indent();
        pbuff->dump_listing (istrm); 
        istrm.pop_indent();
        } 
    for (i = 0; i < modules.len(); i++) 
        modules[i]->dump_listing (istrm);
 
    restore_pat_state (pstate);
} 
 
/*-h-   VOID PMOD_BUFF::dump_stmts (strm) 
 * 
 *       STRM           &strm       - stream to write to 
 * 
 *      dumps out information about each statement in the module and all of its 
 *      patterns 
 */ 
 
VOID PMOD_BUFF::dump_stmts (STRM &strm) 
{
    INDENT_STRM istrm (&strm);

    istrm.printf ("Module %s:\n", name()); 
    istrm.push_indent();
    PAT_BUFF::dump_stmts (istrm); 
 
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
        { 
        istrm.printf ("\nPattern %s:\n", pbuff->name()); 
        istrm.push_indent();
        pbuff->dump_stmts (istrm); 
        istrm.pop_indent();
        } 
 
    for (INT i = 0; i < modules.len(); i++) 
        { 
        istrm.printf ("\n");
        modules[i]->dump_stmts (istrm);
        }
} 

/*-h-   MACRO LOOKUP (name, val_typ, decl_typ, lookup_rtn, temp_lookup, import_lookup, err_fmt) 
 * 
 *      routine name    name        - name of routine to create.  All routines 
 *                                    are assummed to methods of PAT_INFO
 *      type name       val_typ     - type of the value to be looked up (TEXT 
 *                                    for formats, WORD for pins etc) 
 *      type name       decl_typ    - type of declaration (FMT_DECL for formats, 
 *                                    PIN_DECL for pins, etc) 
 *      decl table      table       - table that contains declarations of this 
 *                                    type.  The table must provide lookup() and 
 *                                    decl() methods that each accept on parameter 
 *                                    of type 'val_type' and return a pointer to 
 *                                    'decl_type'           
 *      method          temp_lookup - method that will perform a lookup in the 
 *                                    list of temporary declarations for this 
 *                                    type. Should return NULL if not 
 *                                    found or (decl_typ *) if found
 *      method          import_lookup 
 *                                  - method that will perform a lookup in the 
 *                                    table of imported declarations.  Should 
 *                                    return NULL if not found or (decl_typ *)  
 *                                    if found.
 *      TEXT            *err_fmt    - format string to use when there is an error
 *                                    in the declaration.  Should consist of the 
 *                                    type of the declaration (format, symbol etc) 
 *                                    followed by the printf conversion character
 *                                    (%c, %s etc) appropriate for val_typ, 
 *                                    followed by a %s for the actual error 
 *                                    message.   
 * 
 *      LOOKUP creates a routine named 'name' that accepts one parameter (named 
 *      val) of type 'val_typ'.  It returns a pointer to 'decl_typ'.
 * 
 *      The routine looks up val using 'lookup_rtn'.  If it does not exist it 
 *      is created.  It also adds the declaration corresponding to val to the  
 *      global list pc_use_decl which keeps track of all of the  
 *      declarations used by the current statement.   
 * 
 *      Note that the 'lookup_rtn' should ONLY be called when the statement is  
 *      going to use the specified declaration. 
 */ 
 
#define LOOKUP(name, val_typ, decl_typ, table, temp_lookup, import_lookup, err_fmt) \
\
decl_typ *PMOD_BUFF::name (val_typ val, STS &sts) \
{ \
    decl_typ    *temp;      /* declaration of val */ \
    decl_typ    *use_temp;  /* declaration that tracks users of val */ \
\
  /*lookup up the declaration in the temporary list */ \
    if ( (temp = temp_lookup (val)) ) \
        return (temp); \
\
  /*lookup the declaration in the module table */ \
    use_temp = temp = table.lookup (val); \
\
  /*if name does not currently exist */ \
    if (!temp || !temp->defined()) \
        { \
      /*if no entry, create the name in the module table*/ \
        if (!temp) \
            use_temp = temp = table.decl (val); \
\
      /*look for the name in the table of imported declarations*/ \
        temp = import_lookup (val); \
        if (temp && temp->defined()) \
            { \
            if (temp->multiple_imports()) \
                sts.error (MULTIPLY_RESOLVED, err_fmt, val, \
                    "is resolved in multiple modules that are used by this one"); \
            temp = (decl_typ *)temp->import_decl(); \
            } \
        else \
            temp = use_temp; \
        } \
\
  /*append the declaration to the global list of declarations used by this stmt */ \
    pc_use_decl.append_uniq (use_temp); \
\
  /*return an error if the decl is not defined*/ \
    if (!temp->defined()) \
        sts.error (UNDEF_VAR, err_fmt, val, "is not defined"); \
\
    return (temp); \
}

/*-h-   PIN_DECL *PAT_INFO::lookup_pin (pin, sts) 
 * 
 *      WORD        pin         - pin to look up
 *      STS         &sts        - returned status
 * 
 *      pin version of lookup.  See complete explanation of lookup... above
 */ 
 
LOOKUP (lookup_pin, WORD, PIN_DECL, pin_table, lookup_pin_temp,  
        lookup_import_pin, "pin '%d' %s") 

/*-h-   PSYM *PAT_INFO::lookup_sym (name, sts) 
 * 
 *      TEXT        *name       - symbol name to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_sym looks up name in the symbol table.  If it does not exist 
 *      it is created.  It also adds sym to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_sym() should ONLY be called when the statement is going to use 
 *      the specified symbol. 
 * 
 *      For a more complete explanation of lookup see the LOOKUP macro above
 */

LOOKUP (lookup_sym, TEXT *, PSYM, sym_table, temp_syms.find,  
        sym_import.lookup, "Symbol '%s' %s") 

/*-h-   DSP_FUNC *PAT_INFO::lookup_dsp (name, sts) 
 * 
 *      TEXT        *name       - dsp function name to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_dsp looks up name in the dsp table.  If it does not exist 
 *      it is created.  It also adds it to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_dsp() should ONLY be called when the statement is going to use 
 *      the specified dsp function. 
 * 
 *      for a more complete explanation, see the LOOKUP macro above
 */

LOOKUP (lookup_dsp, TEXT *, DSP_FUNC, dsp_table, lookup_dsp_temp,  
        lookup_import_dsp, "DSP Function '%s' %s") 

/*-h-   FMT_DECL *PAT_INFO::lookup_fmt (ch, sts) 
 * 
 *      TEXT        ch       - fmt to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_fmt looks up ch in the format table.  If it does not exist 
 *      it is created.  It also adds it to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_fmt() should ONLY be called when the statement is going to use 
 *      the specified format character. 
 * 
 *      For a more complete explanation, see the LOOKUP macro above
 */

LOOKUP (lookup_fmt, TEXT, FMT_DECL, fmt_table, lookup_fmt_temp,  
        lookup_import_fmt, "Format char '%c' %s") 

/*-h-   PSYM *PMOD_BUFF::declare_sym (name, sts) 
 * 
 *      TEXT        *name       - name of symbol to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_sym looks up name in the symbol table.  If it does not exist, 
 *      it is created.  The declaration is added to the global list pc_make_decl 
 *      which keeps track of all of the declarations made by the current 
 *      statement. 
 * 
 *      The name is also added to the symbol tables of all of the modules that 
 *      use this one.  If the name is already defined in the using module,  
 *      nothing is done.  If the name is not defined, this declaration is used 
 *      to define it.
 */ 
 
PSYM *PMOD_BUFF::declare_sym (TEXT *name, STS &sts) 
{ 
    PAT_STATE   pstate; 
    PSYM        *temp;
    INT         i;
 
    new_pat_state (pstate);
 
  //declare the symbol in the module table
    temp = sym_table.decl (name);
    temp->define (pc_curs); 

#ifdef TRACE_DECLARE_SYM
    printf ("Adding %0x %s (pattern name) to module symbol table\n", temp, name);
    sym_table.dump();
#endif
 
  //check for errors in the definition 
    if (temp->defined()) 
        {
        sts.error (MULTIPLY_DEF, "Symbol '%s' is already defined", name); 
        restore_pat_state (pstate);
        return (temp); 
        } 
 
  //Mark the symbol as defined
    temp->defined (YES); 
 
  //export the symbol to all the pattern modules that use this one 
    for (i = 0; i < pat_parents.len(); i++) 
        pat_parents[i]->export_sym (temp);
  
    restore_pat_state (pstate); 
 
    return (temp);
}
/*-h-   VOID PMOD_BUFF::export_sym (sym) 
 * 
 *      PSYM        *sym       - symbol declaration to export 
 * 
 *      exports sym from the module it is declared in to this module.  export() 
 *      should only be called if sym was successfully declared in the original 
 *      module.
 * 
 *      Exported symbols do not cause an error in their declarations if they 
 *      are declared by more than one module.  This allows modules that declare 
 *      the same symbols to be used together.  The error only occurs when a 
 *      multiply defined symbol is used in the using module.  Thus export 
 *      does not return a status.  There are no error conditions.
 */ 
 
VOID PMOD_BUFF::export_sym (PSYM *sym) 
{ 
    PAT_STATE   pstate; 
    PSYM        *temp; 
 
    if (sym->val && sym->val->psym_private())
        return;

    new_pat_state (pstate); 
 
  //declare the symbol in the import table 
    temp = sym_import.decl (sym->name());
    if (temp != sym)
        {
        temp->imported (YES); 
        if (temp->defined() && temp->declarer() == dummy_stmt)
            temp->defined(NO);
        temp->define (pc_curs); 
 
      //if this is the first definition of this symbol
        if (!temp->defined()) 
            { 
          //mark the symbol as defined 
            temp->defined (YES); 
 
          //provide the pointer to the actual definition 
            temp->import_decl (sym); 
            }
        }
 
    restore_pat_state (pstate); 
}
    

/*-h-   VOID PMOD_BUFF::cross_check (verbose) 
 * 
 *      BOOL        verbose         - if YES print interesting messages about 
 *                                    what we're doing
 * 
 *      cross_check checks all of the incremental linkages in the module
 *      buffer for consistency.  It calls error() if it finds any mistakes 
 *      It also calls cross_check for each of the patterns in the module
 * 
 *      The cross checks are: 
 * 
 *          Each statement that references a decl is referenced by the decl 
 *          Each decl that references a stmt is referenced by the stmt 
 *          parse error flag will result in parse error 
 *          use error flag will result in use error (must be checked last) 
 */ 
 
VOID PMOD_BUFF::cross_check (BOOL verbose) 
{ 
    PAT_BUFF::cross_check (verbose); 
     
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
        pbuff->cross_check (verbose); 
} 
 
/*-h-   VOID PMOD_BUFF::update_bit_decls() 
 * 
 *      Executes the update_bit_decls() function on each pattern contained  
 *      within this module.  There is no need to execute it on the module itself 
 *      because a module can contain no vectors.  See PAT_BUFF::update_bit_decls() 
 *      for more explanation.
 * 
 *      This is generally not necessary to do.  it is done to facilitate 
 *      comparing two buffers in the test program 
 */ 
 
VOID PMOD_BUFF::update_bit_decls() 
{ 
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat()) 
        pbuff->update_bit_decls(); 
} 
 
/*-h-   VOID PMOD_BUFF::update_label_nums() 
 * 
 *      Executes the update_label_nums() method on each pattern contained 
 *      within this module.  See PAT_BUFF::update_label_nums() for more 
 *      explanation 
 */ 
 
VOID PMOD_BUFF::update_label_nums() 
{ 
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        pbuff->update_label_nums(); 
} 
 
/*-h-   VOID PMOD_BUFF::remove_exports (parent) 
 * 
 *      PMOD_BUFF        *parent     - parent to remove exports from
 * 
 *      Removes all of the declarations exported from this pattern to parent 
 * 
 *      [Ken 7/16/93] Extended to include removal of pin and fmt definitions
 */ 
 
VOID PMOD_BUFF::remove_exports (PMOD_BUFF *parent) 
{ 
    PSYM        *psym; 
    PSYM        *parent_sym;
    PIN_DECL    *pin; 
    PIN_DECL    *parent_pin;
    FMT_DECL    *fmt; 
    FMT_DECL    *parent_fmt;
    DECLP_LIST  list;
 
  //unexport each symbol, keeping track of ones that are changed in the parent
    for (psym = sym_table.iterate(); psym; psym = sym_table.next()) 
        { 
      //look for the symbol in the import table of the parent
        parent_sym = (PSYM *) psym->find_import_decl (parent); 
 
      //if symbol exists (won't exist if symbol is not defined here)
        if (parent_sym)
            { 
          //unexport the symbol and keep track of changed symbols in the parent
            if (parent_sym->unexport (psym->active())) 
                { 
                DECL *mod_d = parent_sym->find_decl (parent); 
                if (!mod_d) 
                    list.append (parent_sym); 
                else if (!mod_d->defined())
                    list.append (mod_d); 
                }
            }
        } 
  //unexport each pin, keeping track of ones that are changed in the parent
    for (pin = pin_table.next(0); pin; pin = pin_table.next(pin->pin_no + 1)) 
        { 
      //look for the pin in the import table of the parent
        parent_pin = (PIN_DECL *) pin->find_import_decl (parent); 
 
      //if pin exists (won't exist if pin is not defined here)
        if (parent_pin)
            { 
          //unexport the pin and keep track of changed decls in the parent
            if (parent_pin->unexport (pin->active())) 
                { 
                DECL *mod_d = parent_pin->find_decl (parent); 
                if (!mod_d) 
                    list.append (parent_pin); 
                else if (!mod_d->defined())
                    list.append (mod_d); 
                }
            }
        } 
  //unexport each format, keeping track of ones that are changed in the parent
    for (fmt = fmt_table.next(0); fmt; fmt = fmt_table.next(fmt->ch_data.fmt_ch + 1)) 
        { 
      //look for the format in the import table of the parent
        parent_fmt = (FMT_DECL *) fmt->find_import_decl (parent); 
 
      //if format exists (won't exist if format is not defined here)
        if (parent_fmt)
            { 
          //unexport the format and keep track of changed decls in the parent
            if (parent_fmt->unexport (fmt->active())) 
                { 
                DECL *mod_d = parent_fmt->find_decl (parent); 
                if (!mod_d) 
                    list.append (parent_fmt); 
                else if (!mod_d->defined())
                    list.append (mod_d); 
                }
            }
        } 
   
  //modify all of the users of these symbols 
    if (list.len() > 1) 
        change_decl_list (list); 
    else if (list.len() == 1) 
        list[0]->changed_decl(); 
}  
 
/*-h-   VOID PMOD_BUFF::write_ascii (STRM &strm, STS &sts = sts_die)  
 * 
 *      STRM        &strm       - stream to write to 
 *      STS         &sts        - returned status 
 * 
 *      writes the module in ascii format to the specified strm
 */ 
 
VOID PMOD_BUFF::write_ascii (STRM &strm, STS &sts) 
{ 
  //write out the module buffer
    PAT_BUFF::write_ascii (strm, sts); 
 
  //write out each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        pbuff->write_ascii (strm, sts); 

} 
 
/*-h-   INT PMOD_BUFF::mod_use_cnt (PMOD_BUFF *pmod) 
 * 
 *      PMOD_BUFF       *pmod       - module whose use count is desired 
 * 
 *      mod_use_cnt determines the number of valid use statements in this 
 *      module for pmod.  This is determined by looking at each line in the 
 *      environment page for use statements and counting the number that  
 *      point to pmod.  This should be relatively efficient because environment 
 *      pages are fairly small.  If not, a reference count can always be 
 *      added. 
 */ 
 
INT PMOD_BUFF::mod_use_cnt (PMOD_BUFF *pmod) 
{ 
    INT cnt = 0; 
 
    for (PAT_STMT *s = slist.head(); s; s = s->next()) 
        { 
        if (!s->parse_err() && (s->stype() == USE_STMT))
            if (((PAT_USE *)(s->pdata))->pmod == pmod) 
                cnt++; 
        } 
 
    return (cnt); 
} 
 
// use_path() and full_path() are now inline methods
// see pat_buff.hxx

/*-h-   VOID PMOD_BUFF::use_path (TEXT *upath) 
 * 
 *      TEXT        *upath      - the pathname of the module exactly as specified
 *                                in the use statement 
 * 
 *      sets the use_path for the module to the specified name.    
 */ 
 
 
/*-h-   TEXT *PMOD_BUFF::full_path () 
 * 
 *      Returns the full network pathname (//node/...) of the module.   
 */ 
 
 
/*-h-   VOID PMOD_BUFF::dump_wcm (STRM &strm) 
 * 
 *      dumps the wcm tables for each of the patterns to the specified 
 *      strm 
 */ 
 
VOID PMOD_BUFF::dump_wcm (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);

  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        { 
        iout.printf ("WCM table for pattern %s\n\n", pbuff->name());
        iout.push_indent();
        pbuff->dump_wcm (iout); 
        iout.pop_indent();
        } 
 
} 
 
/*-h-   VOID PMOD_BUFF::dump_expr (STRM &strm) 
 * 
 *      dumps the expr tables for each of the patterns to the specified 
 *      strm 
 */ 
 
VOID PMOD_BUFF::dump_expr (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);

  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        { 
        iout.printf ("Expression table for pattern %s\n\n", pbuff->name());
        iout.push_indent();
        pbuff->dump_expr (iout); 
        iout.pop_indent();
        } 
 
} 
/*-h-   VOID PMOD_BUFF::dump_labels (STRM &strm) 
 * 
 *      dumps the label tables for each of the patterns to the specified 
 *      strm 
 */ 
 
VOID PMOD_BUFF::dump_labels (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);

  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        { 
        iout.printf ("Label table for pattern %s\n\n", pbuff->name());
        iout.push_indent();
        pbuff->dump_lbl_tab (iout); 
        iout.pop_indent();
        } 
 
} 
 
/*-h-   VOID PMOD_BUFF::dump_blk_use (STRM &strm) 
 * 
 *      dumps the block use tables (vms and spg) for each of the patterns to  
 *      the specified strm 
 */ 
 
VOID PMOD_BUFF::dump_blk_use (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);

  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        { 
        iout.printf ("Block use tables for pattern %s\n\n", pbuff->name());
        iout.push_indent();
        pbuff->dump_blk_use (iout); 
        iout.pop_indent();
        } 
 
}

/*-h-   VOID PMOD_BUFF::dump_use_set (STRM &strm) 
 * 
 *      dumps the use set for each of the patterns to the specified strm 
 */ 
 
VOID PMOD_BUFF::dump_use_set (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);

  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        { 
        iout.printf ("use set for pattern %s\n\n", pbuff->name());
        iout.push_indent();
        pbuff->dump_use_set (iout); 
        iout.pop_indent();
        } 
 
} 
 
/*-h-   VOID PMOD_BUFF::clear_mod() 
 * 
 *      Clears out all of the lists of modified data for incremental load. 
 *      After this call, everything will appear to be up to date with the 
 *      tester.
 */ 
 
VOID PMOD_BUFF::clear_mod() 
{ 
  //process each pattern
    for (PAT_BUFF *pbuff = patterns.head(); pbuff; pbuff = pbuff->next_pat())
        pbuff->inc_load.clear_mod();
 
} 
 


/*-h-  VOID PMOD_BUFF::obj_file_name (buf, prog_file, extension)
 *     TEXT *buf            -- constructed name copied here
 *     FILENAME &prog_file  -- prog_info global
 *     const char  *extension      -- file name extension to use 
 *
 *   copies into buf, the object file name constructed from program file node and directory name,
 *   module leafname, and appropriate extension. 
 *   if prog_file is uninitialized (from constructor without args), the full name
 *   of the current working directory is used for the path component.
 *   Later methods assume that prog_file contains an expanded path name.
 *
 *   NOTE: Ken 2/7/95 the .pmod extension is removed before the .po or .pvti is added.
 */

VOID PMOD_BUFF::obj_file_name (TEXT *buf, FILENAME &prog_file, const char *extension)
    {
    char tmp[MAXPATHLEN];
    FILENAME f;

    m_name.leaf (tmp);
    remove_extension (tmp, ".pmod");
    strcat (tmp, extension);
    f = tmp;
    if (prog_file.null())
        getcwd(tmp, MAXPATHLEN);
    else
        prog_file.path (tmp);
    f.new_path (buf, tmp);
    }

/*-h-   TEXT *PMOD_BUFF::debugger_obj_file_name (prog_file)
 *      FILENAME &prog_file  --  global program file
 *
 *  Returns the name of the object file constructed from the directory of
 *  the main Cadence program, the pattern module leaf name, and the extension
 *  used for object files created other than by MAKE.
 */

TEXT *PMOD_BUFF::debugger_obj_file_name (FILENAME &prog_file)
    {
    FILENAME tmp1, tmp2;
    TEXT buf[MAXPATHLEN];
    if (! d_obj_name)   // unitialized
        {
        obj_file_name (ubuf, prog_file, DEBUGGER_EXTENSION);
        d_obj_name = new FILENAME (ubuf);
        }
    // user saved main module to new directory ?
    else 
        {
        d_obj_name->path (buf);
        prog_file.path (ubuf);
        tmp1 = buf;
        tmp2 = ubuf;
        if (! eq (tmp1, tmp2))
            {
            obj_file_name (ubuf, prog_file, DEBUGGER_EXTENSION);
            *d_obj_name = ubuf;
            }
        }
        return d_obj_name->name();
    }

/*-h-   VOID dump_sym_table (msg)
 *      dumps the module level symbol table to stdout after printing 'msg'
 *      if non-null.
 */

VOID PMOD_BUFF::dump_sym_table (TEXT *msg)
    { 
    if (msg)
        printf ("%s\n", msg);
    sym_table.dump();
    }

 

/*-h-   VOID PMOD_BUFF::export_symbols_to_pattern (pattern)
 *      PMOD_BUFF *pattern;   -- pattern to which symbols are exported
 *
 *  Exports all appropriate symbols from pattern module M to another
 *  pattern module P that uses M.  This is necessary when a use module statement
 *  in P is uncommented but both P and M are already compiled.
 *  Since M is not recompiled, its symbols would not be
 *  exported to P otherwise.  
 */

VOID PMOD_BUFF::export_symbols_to_pattern (PMOD_BUFF *pattern)
    { 

    DECL *decl;

    // symbols in the module level table have appeared in dp_export statements
    // or are automatically exported.  (The automatic ones [pattern names]
    // are ignored.)                                      

    for (PSYM *sym = sym_table.iterate(); sym; sym = sym_table.next())
        {

        if (!sym->val || !sym->defined() || sym->val->psym_private())
            continue;

        switch (sym->val->psym_type())
            { 
            // export those symbols which have module-wide scope
            case CONST_PTYPE:
            case LABEL_PTYPE:
            case DSP_PTYPE:
#ifdef SPG_IMPLEMENTED
            case SPG_PTYPE:
#endif
            case SSD_PTYPE:
                pattern->export_sym (sym);
                decl = sym->find_import_decl (pattern);
                if (decl)
                    decl->changed_decl();
                break;
            
            // added to suppress 6.9 compiler warning
            case PAT_PTYPE:
                break;

            default:
                continue;
            }
        }   // for PSYM
    }

/*-h-   VOID PMOD_BUFF::export_pins_to_pattern (pattern)
 *      PMOD_BUFF *pattern;   -- pattern to which pins are exported
 *
 *  Exports all appropriate pins from pattern module M to another
 *  pattern module P that uses M.  This is necessary when a use module statement
 *  in P is uncommented but both P and M are already compiled.
 *  Since M is not recompiled, its pins would not be
 *  exported to P otherwise.  
 */

VOID PMOD_BUFF::export_pins_to_pattern (PMOD_BUFF *pattern)
    { 

    DECL *decl;

    for (PIN_DECL *pin = pin_table.next(0); pin; pin = pin_table.next(pin->pin_no + 1))
        {
        if (!pin->defined())
            continue;

        pattern->export_pin (pin);
        decl = pin->find_import_decl (pattern);
        if (decl)
            decl->changed_decl();
        }
    }

/*-h-   PIN_DECL *PMOD_BUFF::declare_pin (WORD pin, sts) 
 * 
 *      WORD        pin         - pin to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_pin looks up pin in the pin table.  If it does not exist, 
 *      it is created.  It also adds the pin to the global list pc_make_decl  
 *      which keeps track of all of the declarations made by the current  
 *      statement.  It uses the global pc_curs to allow the declaration to keep  
 *      track of the statement making the declaration.  
 * 
 *      The name is also added to the pin tables of all of the modules that 
 *      use this one.  If the pin is already defined in the using module,  
 *      nothing is done.  If the pin is not defined, this declaration is used 
 *      to define it.
 */ 
 
PIN_DECL *PMOD_BUFF::declare_pin (WORD pin, STS &sts) 
{ 
    PAT_STATE   pstate; 
    PIN_DECL   *temp;
    INT         i;
 
    new_pat_state (pstate);
 
  //declare the pin in the module table
    temp = pin_table.decl (pin);
    temp->define (pc_curs); 

  //check for errors in the definition 
    if (temp->defined()) 
        {
        sts.error (MULTIPLY_DEF, "PIN '%d' is already defined", pin); 
        restore_pat_state (pstate);
        return (temp); 
        } 
 
  //Mark the pin as defined
    temp->defined (YES); 
 
  //export the pin to all the pattern modules that use this one 
    for (i = 0; i < pat_parents.len(); i++) 
        pat_parents[i]->export_pin (temp);
  
    restore_pat_state (pstate); 
 
    return (temp);
}
/*-h-   VOID PMOD_BUFF::export_pin (pin) 
 * 
 *      PIN_DECL      *pin       - pin declaration to export 
 * 
 *      exports pin from the module it is declared in to this module.  export() 
 *      should only be called if pin was successfully declared in the original 
 *      module.
 * 
 *      Exported pins do not cause an error in their declarations if they 
 *      are declared by more than one module.  This allows modules that declare 
 *      the same pins to be used together.  The error only occurs when a 
 *      multiply defined pin is used in the using module.  Thus export 
 *      does not return a status.  There are no error conditions.
 */ 
 
VOID PMOD_BUFF::export_pin (PIN_DECL *pin) 
{ 
    PAT_STATE   pstate; 
    PIN_DECL        *temp; 
 
    new_pat_state (pstate); 
 
  //declare the pin in the import table 
    temp = pin_import.decl (pin->pin_no); 
    temp->imported (YES);
    temp->define (pc_curs); 
 
  //if this is the first definition of this pin
    if (!temp->defined()) 
        { 
      //mark the pin as defined 
        temp->defined (YES); 
 
      //provide the pointer to the actual definition 
        temp->import_decl (pin); 
        } 
 
    restore_pat_state (pstate); 
}
    

/*-h-   VOID PMOD_BUFF::export_fmts_to_pattern (pattern)
 *      PMOD_BUFF *pattern;   -- pattern to which fmts are exported
 *
 *  Exports all appropriate formats from pattern module M to another
 *  pattern module P that uses M.  This is necessary when a use module statement
 *  in P is uncommented but both P and M are already compiled.
 *  Since M is not recompiled, its formats would not be
 *  exported to P otherwise.  
 */

VOID PMOD_BUFF::export_fmts_to_pattern (PMOD_BUFF *pattern)
    { 

    DECL *decl;

    for (FMT_DECL *fmt = fmt_table.next(0); fmt; fmt = fmt_table.next(fmt->ch_data.fmt_ch + 1))
        {
        if (!fmt->defined())
            continue;

        pattern->export_fmt (fmt);
        decl = fmt->find_import_decl (pattern);
        if (decl)
            decl->changed_decl();
        }
    }

/*-h-   FMT_DECL *PMOD_BUFF::declare_fmt (WORD fmt, sts) 
 * 
 *      WORD        fmt         - fmt to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_fmt looks up fmt in the fmt table.  If it does not exist, 
 *      it is created.  It also adds the fmt to the global list pc_make_decl  
 *      which keeps track of all of the declarations made by the current  
 *      statement.  It uses the global pc_curs to allow the declaration to keep  
 *      track of the statement making the declaration.  
 * 
 *      The name is also added to the fmt tables of all of the modules that 
 *      use this one.  If the fmt is already defined in the using module,  
 *      nothing is done.  If the fmt is not defined, this declaration is used 
 *      to define it.
 */ 
 
FMT_DECL *PMOD_BUFF::declare_fmt (TEXT fmt, STS &sts) 
{ 
    PAT_STATE   pstate; 
    FMT_DECL   *temp;
    INT         i;
 
    new_pat_state (pstate);
 
  //declare the fmt in the module table
    temp = fmt_table.decl (fmt);
    temp->define (pc_curs); 

  //check for errors in the definition 
    if (temp->defined()) 
        {
        sts.error (MULTIPLY_DEF, "FMT '%d' is already defined", fmt); 
        restore_pat_state (pstate);
        return (temp); 
        } 
 
  //Mark the fmt as defined
    temp->defined (YES); 
 
  //export the fmt to all the pattern modules that use this one 
    for (i = 0; i < pat_parents.len(); i++) 
        pat_parents[i]->export_fmt (temp);
  
    restore_pat_state (pstate); 
 
    return (temp);
}
/*-h-   VOID PMOD_BUFF::export_fmt (fmt) 
 * 
 *      FMT_DECL      *fmt       - format declaration to export 
 * 
 *      exports format from the module it is declared in to this module.  export() 
 *      should only be called if format was successfully declared in the original 
 *      module.
 * 
 *      Exported formats do not cause an error in their declarations if they 
 *      are declared by more than one module.  This allows modules that declare 
 *      the same formats to be used together.  The error only occurs when a 
 *      multiply defined format is used in the using module.  Thus export 
 *      does not return a status.  There are no error conditions.
 */ 
 
VOID PMOD_BUFF::export_fmt (FMT_DECL *fmt) 
{ 
    PAT_STATE   pstate; 
    FMT_DECL        *temp; 
 
    new_pat_state (pstate); 
 
  //declare the fmt in the import table 
    temp = fmt_import.decl (fmt->ch_data.fmt_ch); 
    temp->imported (YES);
    temp->define (pc_curs); 
 
  //if this is the first definition of this fmt
    if (!temp->defined()) 
        { 
      //mark the fmt as defined 
        temp->defined (YES); 
 
      //provide the pointer to the actual definition 
        temp->import_decl (fmt); 
        } 
 
    restore_pat_state (pstate); 
}
    


