#ifdef CLASS_DOC 
 
NAME 
    PMOD_BUFF  -  pattern module 
 
BASE CLASS 
    PAT_BUFF 
 
SYNOPSIS 
    PMOD_BUFF   PMOD_BUFFP_LIST  modules;         
                PAT_BUFF_LL     patterns;        

                    PMOD_BUFF (TEXT *pathname, TEXT *use_path,  
                                           PMOD_BUFF *parent, STS &sts) 
                    PMOD_BUFF (PMOD_BUFF *parent_mod = NULL,  
                                          TEXT *mod_name = NULL,   
                                          TEXT *mod_dir = NULL,
                                          TEXT *use_path = NULL);
                     ~PMOD_BUFF();
                VOID            read_ascii (STS &sts);
                PIN_DECL        *lookup_pin (WORD pin, STS &sts);
                FMT_DECL        *lookup_fmt (TEXT ch, STS &sts);
                PSYM            *lookup_sym (TEXT *name, STS &sts);
                DSP_FUNC        *lookup_dsp (TEXT *name, STS &sts);
                PSYM            *declare_sym (TEXT *name, STS &sts); 
                VOID            export_sym (PSYM *sym);
                VOID            dump_listing (STRM &strm = strm_stdout);
                VOID            dump_stmts (STRM &strm = strm_stdout);
                VOID            cross_check (BOOL verbose = NO);
                VOID            update_bit_decls();
                VOID            update_label_nums();
                TEXT            *name() 
                TEXT            *mod_dir()
                TEXT            *use_path()
                VOID            use_path (TEXT *upath)
                TEXT            *full_path()
                PMOD_BUFFP_LIST &parents() 
                VOID            remove_exports (PMOD_BUFF *parent);
                PSYM            *lookup_import_sym (TEXT *name) 
                PIN_DECL        *lookup_import_pin (WORD)    
                FMT_DECL        *lookup_import_fmt (TEXT)    
                DSP_FUNC        *lookup_import_dsp (TEXT *) { return (NULL); }
                PMOD_BUFF       *next_mod() 
                BOOL            is_pattern_mod (TEXT *pname)
                BOOL            readonly() 
                VOID            readonly (BOOL val)
                VOID            write_ascii (STRM &strm, STS &sts)
                INT             mod_use_cnt (PMOD_BUFF *pmod)            
                MOD_BUFF        *module_buff();
                VOID            change_cad_decl (DECLP_LIST &list, BOOL define) 
                VOID            create_po_file(STS &sts)  
                LWORD           get_num_module_stmt()
                MOD_HDR_REC     *create_mod_header() 				
                LWORD           write_mod_header(MOD_HDR_REC *mod_hdr_rec,STS &sts) 				
                VOID            create_pat_offsets (PAT_OFF_LIST &off_list)
                VOID            make_source_stamps (MOD_HDR_REC *mod_hdr_rec)
                VOID            dump_po_file(STRM & strm, STS &sts) ;
                LCOUNT          dump_mod_header(STRM & strm, STS &sts) ;
                PAT_BUFF        *add_pattern()
                VOID            dump_wcm (STRM &strm)
                VOID            dump_expr (STRM &strm)
                VOID            dump_labels (STRM &strm)
                VOID            dump_blk_use (STRM &strm)
                VOID            dump_use_set (STRM &strm)
                VOID            clear_mod()
                BOOL            needs_recompile() 
                BOOL            check_timestamps_strictly (MOD_HDR_REC &) 
                BOOL            check_source_path (MOD_HDR_REC &) 
                BOOL            check_program_path (MOD_HDR_REC &)
                BOOL            check_used_modules () 
                BOOL            obj_exists()
                BOOL            time_stamp_ok (FILENAME &, STS &)
                VOID            export_symbols_to_cadence ()
                VOID            export_symbols_to_cadence (MOD_BUFF *mbuff)
                VOID            unexport_symbols_to_cadence ()
                VOID            unexport_symbols_to_cadence (MOD_BUFF *mbuff)
                VOID            export_symbols_to_pattern (PMOD_BUFF *pattern)
                VOID            dump_sym_table (TEXT *msg) 
                BOOL            recompiled()
                VOID            recompiled(BOOL r) 
                BOOL            check_use_stamps (MOD_HDR_REC &)
                BOOL            stamps_checked()
                                                          
DATA TYPES 
    PMOD_BUFFP_LIST     - list of modules 
    PAT_BUFF_LL         - linked list of patterns 
    PIN_DECL            - pin (channel) declaration 
    FMT_DECL            - format declaration 
    PSYM                - pattern symbol declaration 
    DSP_FUNC            - dsp function call declaration 
    MOD_BUFF            - generic cadence/pattern module buffers
 
DESCRIPTION  
    PMOD_BUFF is the class used for a pattern module.  It contains all of the 
    patterns (PAT_BUFF) that make up the module.  Its own statement queue, itself, contains the 
    environment page for the module.  It also keeps track of all of the parent 
    modules for this module (all of the modules that use this one)
 
    PMOD_BUFF provides implementations for all of the lookup functions and the 
    declare_sym() function.  It does not need to provide the other declare 
    functions because only symbols are exported to using modules.
 
    Since PMOD_BUFF is derived from PAT_BUFF (and thus PAT_INFO) it provides 
    all of the capabilities of those classes.  In most instances, it is 
    treated like a PAT_INFO (most code doesnt care whether it is in a module 
    or not).
     
METHODS 
    PMOD_BUFFP_LIST  modules;         
 
        List of modules used by this one.  Public because it is used all over 
        the place. 
 
    PAT_BUFF_LL patterns;        
 
        List of patterns included in this module.  Public because it is used 
        all over the place 
 
    INT first_read;        
 
        Variable only used by playback.  Set to NOT_READ in constructors.  
        Function load_file() will be set this variable to PO_EXISTS if po file 
        exists at first read of pattern module.   Otherwise, load_file() sets 
        it to PO_DOESNT_EXIST.  First read usually occurs at startup, but can 
        happen later--such as, when a "use module" statement is uncommented.
 
    PMOD_BUFF (TEXT *pathname, TEXT *use_path, PMOD_BUFF *parent, STS &sts) 
 
        Creates a pattern module and fills in the pattern name information from pathname 
        and use_path.  Pathname must exist and be readable.  If it is not, a bad status 
        will be returned.  The readonly attribute of the module is set based on whether  
        or not pathname is writable.  This call is preferred over the following constructor 
        because it is more thorough.  The following constructor is used by test programs.

    PMOD_BUFF (PMOD_BUFF *parent_mod = NULL, TEXT *mod_name = NULL,   
                          TEXT *mod_dir = NULL, TEXT *use_path = NULL); 
 
        Creates a module buffer whose parent (using module) is parent_mod, 
        filename is mod_name, directory is mod_dir and specified use path 
        is use_path. 
 
    ~PMOD_BUFF();
 
        Deletes the module and all of its patterns.   
 
    VOID read_ascii (STS &sts);
 
        Forms the module from the ascii file specified in the constructor.  Returns a good  
        status unless there is trouble opening the file (ie, a good status does not 
        imply that each line of the module compiled correctly).  
 
    PIN_DECL *lookup_pin (WORD pin, STS &sts);
    FMT_DECL *lookup_fmt (TEXT ch, STS &sts);
    PSYM     *lookup_sym (TEXT *name, STS &sts);
    DSP_FUNC *lookup_dsp (TEXT *name, STS &sts);
 
        Looks up the specified declaration in the module symbol table.  Sets 
        the status if the declaration is not defined or it is a multiply 
        defined imported declaration.  In any case, a pointer to the declaration 
        is returned.

    PSYM *declare_sym (TEXT *name, STS &sts); 
 
        Declares the symbol into the module table.  Also exports the symbol 
        into any using modules. 
 
    VOID export_sym (PSYM *sym);
 
        Exports the specified symbol into all the modules that use this 
        one.  The symbol must already be declared in this module. 
 
    VOID dump_listing (STRM &strm = strm_stdout);
 
        Prints a listing to the specified strm.  Includes all of the patterns 
        in this module and all of the modules used by this module.
 
    VOID dump_stmts (STRM &strm = strm_stdout);
 
        Prints a dump of each statement to the specified stream.  Includes all  
        of the patterns in this module and all of the modules used by this  
        module.

    VOID cross_check (BOOL verbose = NO);
 
        Performs a fairly thorough cross check of all of the incremental 
        linkages in the pattern buffer.  Any errors will terminate the 
        program.  Includes all of the patterns in this module. 

    VOID update_bit_decls();
 
        When a declaration crosses a certain use count threshold, it is  
        converted from storing each statement that uses the declaration in 
        a list to using a bit in the use set.  When this crossover occurs, 
        however, existing users of the declaration are not changed to the 
        new method.  update_bit_decls() performs any updates necessary  
        throughout the pattern buffer.  This is done by test programs to 
        insure that comparing buffers will get consistent answers.  It should 
        not be necessary for normal operations.  Also performed on all of the 
        patterns in this module 
 
    VOID update_label_nums();
 
        Deletes all of the vectors that declare labels from the pattern and then 
        reinserts them at the same position.  Thus guarantees that label numbers will 
        increment from 1 to N throughout the pattern and allows the pattern dumps 
        to be compared.  This call is only used by test programs.  Also performed
        on all of the patterns in this module

    TEXT *name() 
 
        Returns the name of the module (the leafname of the file the module 
        was read from). 
 
    TEXT *mod_dir()
 
        Returns the name of the directory in which this module was found 
 
    TEXT *use_path() 
 
        Returns the path of the module as specified in the using module 

    VOID use_path (TEXT *upath) 
 
        Sets the use path to the specified name.  Allocates its own space for 
        the path.

    TEXT *full_path() 
 
        Returns the full network pathname (//node/...) of the module.  Can be 
        safely used to compare module names to one another to determine if 
        the modules are the same.

    PMOD_BUFFP_LIST  &parents() 
 
        Return a list of modules that use this one. 
 
    VOID remove_exports (PMOD_BUFF *parent);
 
        Removes all of the declarations exported by this module into parent 
 
    PSYM     *lookup_import_sym (TEXT *name) 
    PIN_DECL *lookup_import_pin (WORD)    
    FMT_DECL *lookup_import_fmt (TEXT)    
    DSP_FUNC *lookup_import_dsp (TEXT *)  
 
        Looks up the specified declaration in the import table of this module. 
        Since there is only an import table for symbols, pins & fmts the 
        dsp versions always return NULL.

    PMOD_BUFF *next_mod() 
 
        Returns the next module in a linked list.  Should normally be used 
        rather than iterate because iterate does not allow nested loops

    BOOL is_pattern_mod (TEXT *pname) 
 
        Returns YES if the pathname contains a pattern module, NO otherwise
    
    BOOL readonly() 
 
        Returns YES if the module file cannot be written to, NO otherwise 
 
    VOID readonly (BOOL val) 
 
        Sets the readonly flag according to val

    VOID write_ascii (STRM &strm, STS &sts)  
 
        Writes the module in ascii format to the specified strm. 
 
    VOID write_ascii (FILE *file, STS &sts) 
 
        Writes the module in ascii format to the specified FILE. 

    INT mod_use_cnt (PMOD_BUFF *pmod) 
 
        Returns the number of 'use module' statements in this module for 
        pmod.

    MOD_BUFF *module_buff() 
 
        Returns the module buffer that corresponds to this pattern module.

    VOID change_cad_decl (DECLP_LIST &list, BOOL define) 
 
        Handles changes made to the list of declarations in any Cadence modules 
        that are using this pattern module.  define is YES if the items in the 
        list are being defined, NO if they are being undefined.  The items in 
        the list are declarations within the pattern module.  They are looked 
        up in each using Cadence module. 

    VOID create_po_file(STS &sts)  
    
        Creates an object file for the module.    
                                      
    LWORD get_num_module_stmt()

        Returns the number of statements in the module

    MOD_HDR_REC *create_mod_header() 				

        Creates the module header record for the object file;

    LWORD write_mod_header(MOD_HDR_REC *mod_hdr_rec,STS &sts) 				
 
        Writes into the object file the module header record;

    VOID create_pat_offsets (PAT_OFF_LIST &off_list)

        Creates the list of pattern offset records for the object file
  
    VOID make_source_stamps (MOD_HDR_REC *mod_hdr_rec) 

        fills in the names and modification dates of pattern module,
        program and used modules sources.

    VOID dump_po_file(STRM & strm, STS &sts) ;

        Prints out the information from a pattern module object file 
        on standard output.
         
    LCOUNT dump_mod_header(STRM & strm, STS &sts) ;

       Dumps pattern module object file heaer 

    BYTE   *read_mod_header(BYTE ** src_rec, BYTE ** pat_offsets, STRM &strm, STS &sts);

        Reads the Pattern Module Header record from the object file into allocated memory.

    VOID   write_sym_tables(STS &sts);

        Calls routines to write into object file the symbol and format tables
        for a module and patterns in the module .

    VOID   write_obj_text(STS &sts);

        Calls routines to write into an object file pattern statements records 

    BOOL  read_po_file (STS &sts);

        Reads in a pattern object file when it does not require recompilation.

    BOOL  read_po_file (F_STRM &src, STS &sts);

        Reads in an object file for a pattern module.  src is the stream
        object bound to the module source

    VOID   open_po_file(F_STRM &obj, STS &sts);
    
        Checks for the existence of the object file for the module,
        and opens it for reading. 

    VOID  open_po_source (F_STRM &src, STS &sts)

        Checks for the existence for the source file for the module,
        and opens it for reading.

    TEXT *debugger_obj_file_name (FILENAME &prog_file)

        Returns the object file name with the appropriate extension
        for pattern object files created and read by the debugger.
        The directory component is obtained from the program FILENAME
        passed as 'prog_file'.  If the program name is unset, the current
        working directory is used.

    TEXT *debugger_leaf_name (TEXT *buf)

        Copies into buf, the module leaf name with the extension appropriate for
        object files created during loading into the debugger and save.  Returns
        the address of buf.

    TEXT *vti_leaf_name (char *buf)

        Copies into buf, the module leaf name with the extension appropriate for
        object files created during make.

    PAT_BUFF *add_pattern()

        Adds a pattern to the module and returns a pointer to its buffer
        description.

    VOID dump_wcm (STRM &strm)
 
        Dumps the wcm tables for each of the patterns in the module to the 
        specified strm 

    VOID dump_expr (STRM &strm)
 
        Dumps the expression tables for each of the patterns in the module to the 
        specified strm 

    VOID dump_labels (STRM &strm) 
 
        Dumps the label tables for each of the patterns in the module to the 
        specified strm. 

    VOID dump_blk_use (STRM &strm) 
 
        Dumps the block use tables (vms and spg) for each of the patterns in  
        the module to the specified strm. 

    VOID dump_use_set (STRM &strm)
 
        Dumps the use set for each of the patterns in the module to the 
        specified strm 

    VOID clear_mod() 
 
        Clears out all of the lists of modified data for incremental load. 
        After this call, everything will appear to be up to date with the 
        tester. 

    BOOL needs_recompile()

        Returns YES if the object module requires recompilation.

    BOOL check_timestamps_strictly (MOD_HDR_REC &)

        Returns YES if the modification time of the module source stored
        in the object file header is exactly the same as the file system
        modification time of the module source file.

    BOOL check_source_path (MOD_HDR_REC &)

        Returns YES if the module source path stored in the object file header
        represents the same file as the pattern module source file. 

    BOOL check_program_path (MOD_HDR_REC &)

        Returns YES if the program path stored in the object file header
        represents the same file as the program attempting to read the object
        file.

    BOOL check_used_modules ()

        Returns YES if any previously encountered module used by the
        current module requires recompilation or has been recompiled. 

    BOOL obj_exists ()

        Returns YES if the object file for this module exists in the
        current Cadence program directory 

    BOOL time_stamp_ok (FILENAME &file, STS &sts)

        Returns YES if the object file for this module exists and
        its time stamp matches the Cadence program source path and
        modification time. 

     VOID export_symbols_to_cadence (VOID)  or (MOD_BUFF *)

        Exports appropriate symbols from one pattern module to one or more
        Cadence modules.  The version with no arguments exports to all
        Cadence users of the pattern module.  The version with the
        MOD_BUFF * argument exports to a single Cadence user.        

       (This method is called when a Cadence use module statement is uncommented,
        the module name is the name of a pattern module, the pattern module
        has been loaded by virtue of the same use module statement appearing
        in a pattern module.  Under these conditions, the pattern names would
        not become known to Cadence since the pattern module is not reloaded
        and Cadence was not known as a user at the time the pattern module was
        loaded.)

    VOID unexport_symbols_to_cadence (VOID) or (MOD_BUFF *)

        Reverses the effect of export_symbols_to_cadence() or (MOD_BUFF *)

    VOID export_symbols_to_pattern (PMOD_BUFF *pattern)

        Exports appropriate symbols from the pattern module to a using
        pattern module 'pattern'.  This method is necessary when the
        use module statement in a pattern is uncommented and the using
        module is already compiled.

    VOID dump_sym_table (TEXT *msg)

        Dumps the module level symbol table to standard out preceded by
        printing of 'msg' if non-null. 

    BOOL recompiled ()

        Returns YES if the pattern module was recompiled and NO if read from
        pattern object file.

    VOID recompiled (BOOL r)

        Sets the recompiled flag. 

    BOOL check_used_stamps (MOD_HDR_REC &)

        Checks the source, program, and dsp_lib source and time stamps
        for modules used by this module.  Returns YES if all stamps
        are up to date. 

    BOOL stamps_checked

        Returns YES if the modules source, program, and dsp_lib stamps
        have been checked

    FILENAME &fname()

        Returns the FILENAME that stores the full module path name.


SEE ALSO 
    lman pat_info 
    lman pat_buff 
    lman pat_stmt 
    lman pat_data 
    lman decl 
 
KEYWORDS 
    pmod_buff        - module buffer statement incrementality

NOTES: 
 
REVISION HISTORY 

    96-12-13    bobg    Added first_read
    02-09-95    Ken     Removed obsolete vti_obj_file_name
    11-30-94    Leo     moved dsp_file() to pmod_buff.cxx, added 
                        get_dsp_file_name() to get the name without following
                        the link. See more info in object_file.hxx. [SPR 6090]
    16-May-94	bsa	Changed mod_buff() to module_buff() to make the
			gnu compiler happy.
    02-14-94    alski   Added some love from Cupid and removed some quote chars
			            that cause problems on the Sun.
    02-02-94    alski   removed inlines that used the static varaibles. This
                        is because declaring the private variables in the header
                        causes the compiler to create storage in every module
                        that inlcudes this file! Moved the staticS into the
                        .cxx file.
    12-22-93    alski   made TEXT *vti_leaf_name (TEXT *buf) non-inlined since
                        some compilers cant handle an automatic array.
	11-09-93    alb     added prototypes for third constructor, check_used_stamps,
                        inline fname(), stamps_checked, delete_used_plist
                        added prototype for check_use_stamps
    10-25-93    alb     spr 4478: Added prototype for check_program_path().
    08-18-93    alb     Added 'multiple' parameter to export_sym_to_cadence
    07-29-93    alb     Changed vti_leaf_name() so it prepends the
                        program_name followed by "_" to the pattern name
                        to solve problem of programs sharing patterns and
                        overwriting .pvti files
    07-24-93    alb     Added recomp member, and recompiled() in-lines
    07-20-93    Ken     Added ability to export fmts & pins from used modules
    23-Apr-93   alb     fixed vti_leaf_name and debugger_leaf_name, were
                        mangling names with dots in them
    08-Feb-93   alb     added export_symbols_to_pattern ()
    04-Feb-93   alb     added dump_sym_table()
    01-Jan-93   alb     added (un)export_symbols_to_cadence, changed return type
                        of export_sym_to_cadence to SYMBOL *
    07-Dec-92   alb     added time_stamp_ok
    12-Nov-92   alb     added  BOOL return value for read_po_file,
                        added check_timestamps_strictly(),
                        obj_exists(),  check_source_path(), 
    09-Nov-92   alb     Added open_po_source ()
    05-Nov-92   alb     Changed to use of FILENAME objects for storing names
    08-Mar-92   JHP     Added dump_wcm(), dump_expr(), dump_labels(), 
                        dump_blk_use(), dump_use_set() and clear_mod()
    29-Oct-91   JHP     Added add_pattern()
    23-Sep-91   JHP     Added mod_buff(), export_sym_to_cadence(), and 
                        change_cad_decl()
    03-Sep-91   EYM     Added methods and members to PMOD_BUFF class
                        for pattern object files support
    31-Jul-91   JHP     Changed name to PMOD_BUFF
    17-Jul-91   JHP     Created 

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC
 
#ifndef PMOD_BUFF_HXX
#define PMOD_BUFF_HXX            
#include <util/ltx_trans_path.h>
#include "include/tp.h"
#include "include/symbol.h"
#include "include/pat_buff.hxx" 
#include "include/math.hxx"
#include "include/prog_info.hxx" 
#include "include/filename.hxx"

//object file classes
class MOD_HDR_REC;
class PAT_OFF_LIST;
 
// list of modules  
class PMOD_BUFF;
DEFINE_LIST (PMOD_BUFF *, PMOD_BUFFP_LIST, NULL);

// create a linked list of modules
class PMOD_BUFF_LL; 
 
typedef struct mod_buff MOD_BUFF; 

extern "C"
    {
    VOID delete_used_plist();
    }


// 
// Module Flags 
// 
const WORD MB_READONLY = (PB_MAX_FLAG << 1);    // no write access to module file

const WORD NOT_READ  = 0;                       // Used by "first_read"
const WORD PO_EXISTS = 1;
const WORD PO_DOESNT_EXIST = 2;


class PMOD_BUFF : public PAT_BUFF { 
    PMOD_BUFFP_LIST  pat_parents;   // parent module(s)
    FILENAME        m_name;         // full module name
    FILENAME        m_use_path;     // module path (from use stmt)
    FILENAME        *m_dir;         // module directory path
    FILENAME        *m_leaf;         // module leaf name
    FILENAME        *dsp_file_name; // pathname of dsp functions file 
                                    // used in the module 
    FILENAME        *d_obj_name;    // object file name (debugger, save)
    FILENAME        *v_obj_name;    // object file name (make)

  //symbol table for symbols defined in modules used by this one 
    PSYM_TABLE      sym_import;

  // tables for entries import from used modules
    FMT_TBL          fmt_import;            // imported formats
    PIN_TBL          pin_import;            // imported channels (pins)


    F_STRM          obj;            //an object file created for this pattern module
    BOOL            recomp;         // flags if recompiled or read from obj file


    //     TEXT *buf            -- constructed name copied here
    //     FILENAME &prog_file  -- prog_info global
    //     TEXT *extension      -- file name extension to use
    // copies into buf, the object file name constructed from program file node and directory name,
    // module leafname, and appropriate extension 
    // if prog_file is uninitialized (from constructor without args), the full name
    // of the current working directory is used for the path component.
    // Later methods assume that prog_file contains an expanded path name.


public: 

    PMOD_BUFFP_LIST modules;        // list of modules used by this module
    PAT_BUFF_LL     patterns;       // list of patterns contained in this module 
    INT             first_read;     // po file exists at first read of module

        PMOD_BUFF (TEXT *pathname, TEXT *use_path, PMOD_BUFF *parent, STS &sts);
        PMOD_BUFF (PMOD_BUFF *parent_mod = NULL, TEXT *mod_name = NULL,  
                              TEXT *mod_dir = NULL, TEXT *use_path = NULL); 
        PMOD_BUFF (TEXT *pathname);
         ~PMOD_BUFF();
    VOID            read_ascii (STS &sts);
    PIN_DECL        *lookup_pin (WORD pin, STS &sts);
    FMT_DECL        *lookup_fmt (TEXT ch, STS &sts);
    PSYM            *lookup_sym (TEXT *name, STS &sts);
    DSP_FUNC        *lookup_dsp (TEXT *name, STS &sts);
    PSYM            *declare_sym (TEXT *name, STS &sts); 
    FMT_DECL        *declare_fmt (TEXT ch, STS &sts);
    PIN_DECL        *declare_pin (WORD pin, STS &sts);
    VOID            export_sym (PSYM *sym);
    VOID            export_pin (PIN_DECL *pin);
    VOID            export_fmt (FMT_DECL *fmt);
    VOID            dump_listing (STRM &strm = strm_stdout);
    VOID            dump_stmts (STRM &strm = strm_stdout);
    VOID            cross_check (BOOL verbose = NO);
    VOID            update_bit_decls();
    VOID            update_label_nums();


    TEXT            *name() 
                        { 
                        return m_leaf->name();
                        }

    TEXT            *mod_dir()
                        { 
                        return m_dir->name(); 
                       }

    TEXT            *use_path() 
                        { return m_use_path.name(); }

    VOID            use_path (TEXT *upath)
                       { m_use_path = upath;}

    TEXT            *full_path()
                      { return m_name.name();} 

    VOID             full_path(TEXT *pathname, STS &sts);
    FILENAME       &fname()
                    { return m_name; }

    PMOD_BUFFP_LIST  &parents() 
                        { return (pat_parents); } 

    VOID            remove_exports (PMOD_BUFF *parent);
 
  //methods that lookup declarations that have been imported from other modules.  This 
  //is currently only supported for symbols, the other tables always return NULL 

    PSYM            *lookup_import_sym (TEXT *name) 
                        { return (sym_import.lookup (name)); }
    PIN_DECL        *lookup_import_pin (WORD pin)
                        { return (pin_import.lookup (pin)); } 
    FMT_DECL        *lookup_import_fmt (TEXT ch) 
                        { return (fmt_import.lookup (ch)); } 
    DSP_FUNC        *lookup_import_dsp (TEXT *) { return (NULL); }

    PMOD_BUFF       *next_mod() 
                        { return ((PMOD_BUFF *)nxt); }
    BOOL            is_pattern_mod (TEXT *pname);
    BOOL            readonly() 
                        { return (flags & MB_READONLY); } 
    VOID            readonly (BOOL val) 
                        { set_bit (flags, MB_READONLY, val); }
    VOID            write_ascii (STRM &strm, STS &sts);
    VOID            write_ascii (FILE *file, STS &sts)  
                        {  
                        F_STRM  strm (file); 
                        write_ascii (strm, sts); 
                        }
    INT             mod_use_cnt (PMOD_BUFF *pmod);
    MOD_BUFF        *module_buff() 
                        { return (prog_info->find_pmod (this)); }

    TEXT            *dsp_file();

    TEXT            *get_dsp_file_name()
                        {return dsp_file_name->name();}


    TEXT            *set_dsp_file_name(TEXT *dname)
                        {
                        *dsp_file_name = dname;
                        return(dname);
                        }

  //object file support functions 

    VOID            create_po_file(WORD, STS &sts);  
    LWORD           get_num_module_stmt();
    MOD_HDR_REC     *create_mod_header();
    LWORD           write_mod_header(MOD_HDR_REC *mod_hdr_rec,STS &sts) ;
    VOID            create_pat_offsets (PAT_OFF_LIST &off_list);
    VOID            make_source_stamps (MOD_HDR_REC *mod_hdr_rec); 
    VOID            dump_po_file(STRM & strm, STS &sts) ;
    VOID            dump_po_file(STRM & strm = strm_stdout)
        { STS sts(STS_DIE); dump_po_file(strm, sts); }
    LCOUNT          dump_mod_header(STRM & strm, STS &sts) ;
    LCOUNT          dump_mod_header(STRM & strm = strm_stdout)
        { STS sts(STS_DIE); return dump_mod_header(strm, sts); }
    BYTE            *read_mod_header(BYTE ** src_rec, BYTE ** pat_offsets, STRM &strm, STS &sts);
    VOID            write_sym_tables(STS &sts);
    VOID            write_obj_text(STS &sts);
    BOOL            read_po_file (STS &sts);
    VOID            open_po_file(F_STRM &obj, STS &sts); 
    VOID            open_po_source (F_STRM &src, STS &sts); 
    BOOL            check_timestamps_strictly (MOD_HDR_REC &);
    BOOL            check_source_path (MOD_HDR_REC &); 
    BOOL            check_program_path (MOD_HDR_REC &);
    TEXT            *debugger_obj_file_name (FILENAME &prog_file);
    VOID            obj_file_name (TEXT *, FILENAME &, const char  *); 
    BOOL            time_stamp_ok (FILENAME &file, STS &sts);
    BOOL            check_use_stamps (MOD_HDR_REC &);
    BOOL            stamps_checked();


    TEXT          *debugger_leaf_name (TEXT *buf);
    TEXT          *vti_leaf_name (TEXT *buf);
    PAT_BUFF        *add_pattern()
                        {
                        PAT_BUFF *pb = new PAT_BUFF (this);
                        patterns.append (pb);
                        return (pb);
                        } 

    BOOL           obj_exists (VOID)
                        {
			  FILENAME tmp;
			  tmp = debugger_obj_file_name (prog_info->program_name());
			  return tmp.exists();
                        }  

     BOOL         recompiled (VOID)
                        { return recomp; }

     VOID         recompiled (BOOL r)
                        { recomp = r; }


 
    VOID            dump_wcm (STRM &strm = strm_stdout);
    VOID            dump_expr (STRM &strm = strm_stdout);
    VOID            dump_labels (STRM &strm = strm_stdout);
    VOID            dump_blk_use (STRM &strm = strm_stdout);
    VOID            dump_use_set (STRM &strm = strm_stdout);
    VOID            clear_mod();
    VOID            export_symbols_to_cadence (VOID); 
    VOID            export_symbols_to_cadence (MOD_BUFF *);
    VOID            unexport_symbols_to_cadence (VOID);
    VOID            unexport_symbols_to_cadence (MOD_BUFF *);
    VOID            export_symbols_to_pattern (PMOD_BUFF *);
    VOID            export_pins_to_pattern (PMOD_BUFF *);
    VOID            export_fmts_to_pattern (PMOD_BUFF *);
    VOID            dump_sym_table (TEXT *msg = NULL);           

}; 
 
// DEFINE_LL (PMOD_BUFF); 
 
#endif //PMOD_BUFF_HXX
