#ifdef CLASS_DOC 
 
NAME
    PAT_DATA  - statement type specific data class (pat_data.hxx)  
 
BASE CLASS 
    none

SYNOPSIS 
    PAT_DATA    PAT_STYPE       stype()  
                BOOL            operator== (PAT_DATA &pdata)
                BOOL            need_use_info()
                VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
                VOID            use (VOID *use_info, STS &sts);
                PAT_SCOPE_TYP   scope_typ()
                LCOUNT          object_file_data (INT, INT, STRM &, STS &)                
                LCOUNT          object_file_mcode (STRM &, STS &)                

    friend      PAT_DATA        *parse_pat_stmt (TEXT *stmt, PAT_STYPE clev, 
                                            SYMP_LIST &used, VOID *&use_info,  
                                            STS &sts);

    extern      TEXT *pat_scope_typ_txt (PAT_SCOPE_TYP scope);

DATA TYPES 
    PAT_STYPE       - The type of the particular pattern statment

    PAT_SCOPE_TYP   - the lexical scoping type of a statement.  The possible 
                      values are described below in the scope_typ() method 
                      description.

DESCRIPTION
    PAT_DATA contains all of the data that is related to the particular  
    statement type.  Each statement type inherits from PAT_DATA and adds in 
    its specific information.  At a minimum each inheritor must provide an  
    stype() function that returns its type.   
 
    PAT_DATA is implemented in three parts: parse() and use() .  Parsing parses 
    the line, but does not make any inter-statement changes (such as declaring 
    formats, channels, dsp functions etc).  Inter-statement effects are handled 
    by use() .  The collection of parse() implementations makes up the compiler 
    section of the class.  The use() method make up the incremental part of 
    the class.
    

METHODS 
    friend PAT_DATA *parse_pat_stmt (TEXT *stmt, PAT_STYPE clev,  
                                    SYMP_LIST &used, VOID *&use_info, STS &sts); 
 
        parse_pat_stmt() parses a pattern statement and return the PAT_DATA 
        structure that defines it.  It also returns a list of symbols used 
        by the statement and the status of the parse.  It utilizes the parse 
        functions defined by each statement type to complete the parse after 
        it has determined what the statement type is. 
 
        use_info is data required by the use() method for this statement that 
        is not contained in PAT_DATA.  Normally all of the necessary data is  
        in PAT_DATA and this is not used.  Vectors, however, cannot afford any 
        unnecessary space in PAT_DATA.  They use use_info to pass information 
        such as label names. 

        It does not create or modify any incremental linkages.  It can thus 
        be called whenever desired without creating multiple defines or other 
        related problems.      

    virtual operator== (PAT_DATA &pdata) 
 
        The == operator compares to PAT_DATA structures to determine if they 
        are equal.  This operator must be implemented by any derivation of 
        PAT_DATA.  Each derivation checks first to see that pdata and itself 
        are the same derivation and then that they have the same value.  They 
        are defined to have the same value if there is no reason to change 
        anything if one is substituted for another.   
 
        PAT_DATA objects are compared when a line is modified in the editor. 
        If the current line is of a type that affects other lines (such as  
        define format, define header etc), it is advantageous if the other lines 
        are not affected unless there has been a real change in the current 
        line. Comparing the PAT_DATA structures can determine if the change is 
        cosmetic or real.

        The base class (PDATA) provides a default implementation of == that 
        always returns NO.  Thus, if a derivation does not implement the  
        operator, no optimization will be attempted.

    VOID parse (PAT_STYPE clev, VOID *&use_info, STS &sts) 
 
        parse() is implemented for each of the derivations of PAT_DATA.  It is 
        called by parse_pat_stmt() after it has determined the statement type. 
        Each implementation of parse() assumes that the statement is already 
        set up in lex and that the tokens necessary to determine the statement 
        type have already been read.

        use_info is returned if there is information not included in PAT_DATA 
        itself that is necessary for the use method.  See parse_pat_stmt() 
        above for a more complete explanation of use_info 
 
        If the statement is declaring any symbols, it should NOT check for 
        multiply-defined errors here.  They should be handled in use().  This 
        is necessary because even if the symbol is already declared, this  
        statement should be added to the declared list (used to find other 
        declarations if the active one is deleted)

    VOID use (PAT_STMT *s, VOID *use_info, STS &sts)
 
        use() is implemented for each of the derivations of PAT_DATA.  It  
        manages any inter-statement linkages necessary for the statment.

        use_info is used if there is information not included in PAT_DATA 
        itself that is necessary for the use method.  See parse_pat_stmt() 
        above for a more complete explanation of use_info 

        The statement pointer is provided so that use() can set the active_decl 
        and/or declared variables of any symbols that it declares.  As noted 
        under parse() multiply-defined errors are checked for here.  After 
        looking up the declaration, use DECL::define() to attempt to define 
        it.

    BOOL need_use_info() 
 
        need_use_info() returns YES if the use() method requires use_info from 
        parse() and NO if it does not.  The default implementation for this 
        function is NO.  Any derivation that requires use_info must provide 
        an implementation that returns YES
        
    PAT_SCOPE_TYP scope_typ() 
 
        returns the scoping type of the statement.  The possibilities are 
        START_SCOPE (opens up a new level of lexical scoping (eg, the  
        cpm_pattern and dpm_pattern statements)), END_SCOPE (closes a level 
        of lexical scoping (eg, end_cpm_patter and end_dpm_pattern), and 
        NO_SCOPE (has no affect upon scoping).  The default is NO_SCOPE. 
        Scoping statements override the default

    LCOUNT object_file_data (INT, INT, STRM &, STS &)   
      
        Writes data into the strm, Returns the number of 
        bytes written.

    LCOUNT object_file_mcode (STRM &, STS &)                

        Writes microcode into the strm, Returns the number of 
        bytes written.


EXAMPLES 

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    08-23-94    Leo     added virtual reset_new() which will be non-nil
                        only for PAT_VMS*_FCT where it will reset the
                        is_not_new flag. the definition is in pat_dsp.cxx.
    03-22-94    alb     fix time stamp
    03-15-94    alb     added static_BEGIN and static_END statements
	02-11-94    alski   Removed quote chars that cause problems on the Sun.
    01-26-94    Ken     ifdefd  SPG_IMPLEMENTED  SPG blocks
    02-02-94    alski   Moved write_hdr in STMT_OBJ_ENTRY into the .cxx file.
    12-21-93    alski   Un-inlined write_hdr in STMT_OBJ_ENTRY since some
                        compilers can not handle it because of return statement.
    08-24-93    alb     Added PAT_USE::check_eq_mod and prototype for
                        operator==
    06-15-93    Ken     Added "define ssd block"  and "define ssd rate"
                           statements
    06-08-93    JHP     Added read() method to STMT_OBJ_ENTRY
    05-12-93    Ken     Removed the EXP_DESCR class
    04-07-93    Ken     Added unuse method to pat_dp_export
    03-08-92    JHP     Changed STMT_OBJ_ENTRY to a class with methods
    03-02-92    Ken     Changed inline use to explicit method
    01-24-92    Ken     Added "define spgr/s block" statements
    12-16-91    JHP     Changed f_strm to strm
    11-22-91    Ken     Added STMT_OBJ_ENTRY struct & defines
    29-Oct-91   JHP     Added support for use errors.  Changed use_err to 
                        accept the current statement (PAT_STMT *) as a 
                        parameter.
    23-Sep-91   JHP     Modified unuse() to accept a PAT_STMT * parameter, 
                        added check_eq_mod(), changed PAT_USE_DSP to keep 
                        track of the last bad use status, changed PAT_DP_
                        to handle things other than labels.
    11-Sep-91   Ken     Modified the use & unuse methods of PAT_VMS*_BLK 
    05-Sep-91   EYM     Added object_file_data() and object_file_mcode() methods                
    30-Aug-91   JHP     Added use_path to PAT_USE, changed MOD_BUFF to  
                        PMOD_BUFF, changed DSP_DATA to DSP_PDATA
    17-Jul-91   JHP     Added mbuff class variable to PAT_USE to keep track 
                         of the module used by the statement. 
                        Added unuse() method to PAT_USE
    30-Jun-91   JHP     Added support for PAT_DP_
                        Changed use_err() to return a STS rather than just 
                         the error message
    27-Jun-91   Ken     Changed VMSxx USE/PRINT for FCT & BLk to inlines
    27-Jun-91   Ken     Added VMS8_FCT and VMS8_BLK classes
    19-Jun-91   EYM     Added parse_hdr_code() mrthod to PAT_HDR class
    17-Jun-91   EYM     Moved PAT_CHAN class into pat_chan.hxx
    13-Jun-91   Ken     Added a dsp_data entry to PAT_VMS20_BLK
    13-Jun-91   Ken     Changed PAT_DPM_VECT to DPM_VECTOR
    09-Jun-91   JHP     Added virtual destructor for PAT_DATA
    04-Jun-91   JHP     Added pat_scope_typ_txt() routine, changed use of 
                         pc_info heaps for stmt new() and delete(). 
                        Added unuse(), use_set(), and use_err()  methods
    15-May-91   EYM     Added DSP_DATA class for dsp macro definitions
    07-May-91   JHP     Added PAT_BEGIN_SCOPE class as a base class for all 
                        statements that begin a lexical scope
    02-May-91   JHP     Added PAT_SCOPE_TYP scope_typ() to PAT_DATA.  
    01-May-91   JHP     Added PAT_SCOPE and PAT_SCOPE_STMT
    26-Apr-91   JHP     Changed definition of print to include arguments 
                        STRM and STS
    19-Apr-91   EYM     Implemented use() method for PAT_FMT class.
    15-Apr-91   EYM     Implemented use() method for PAT_CHAN class.
    13-Apr-91   EYM     Implemented use() method for PAT_CONST class.
    28-Mar-91   EYM     Made  CONST_DATA :: val of type PSYM_CONST ;
                        added include/psym.hxx
    04-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PAT_DATAHXX 
#define PAT_DATAHXX
 
#include <util/ltx_trans_path.h>
#include "include/sts.hxx"
#include "include/fmt_decl.hxx"
#include "include/list.hxx"
#include "include/ll.hxx"
#include "include/hdr_data.hxx"
#include "include/psym.hxx"
#include "include/f_strm.hxx"
#include "include/string.hxx"
#include "include/use_sts.hxx"

#include "include/pat_info.hxx"

class PAT_STMT;
 
class PSYM; 
DEFINE_LIST (PSYM *, PSYM_LIST, NULL);
// 
// Each possible pattern statement type 
//
enum PAT_STYPE  
    { 
    NO_STMT = 0,             //  0 not a statement
    CONST_STMT = 1,          //  1 constant declaration 
    BEGIN_CONST_STMT,        //  2 Start of CONST block
    END_CONST_STMT,          //  3 End of CONST block
    USE_STMT,                //  4 use statement 
    DEF_FMT_STMT,            //  5 define format statement
    DEF_HDR_STMT,            //  6 define header statement
    DEF_CHAN_STMT,           //  7 define channel statement
    DEF_VMS20_FCT,           //  8 define vms20 function statement
    DEF_VMS20_BLK,           //  9 define vms20 block statement
    DEF_VMS8_FCT,            // 10 define vms8 function statement
    DEF_VMS8_BLK,            // 11 define vms8 block statement
    DEF_SPGR_BLK,            // 12 define vms8 block statement
    DEF_SPGS_BLK,            // 13 define vms8 block statement
    PAT_MOD_STMT,            // 14 pattern module statement
    USE_DP_STMT,             // 15 use dp [pinset] statement
    USE_DSP_FCT,             // 16 use dsp function statement
    DP_EXPORT_STMT,          // 17 Surprise! a dp_export statement
    PAT_START_STMT,          // 18 dp_pattern <name> statement
    PAT_END_STMT,            // 19 end_dp_pattern
    CPM_START_STMT,          // 20 start of dp control pattern
    CPM_END_STMT,            // 21 end_dp_control_pattern 
    DPM_START_STMT,          // 22 start of dp data pattern
    DPM_END_STMT,            // 23 end_dp_data_pattern 
    CPM_VECTOR_STMT,         // 24 Vector within the cpm scope
    DPM_VECTOR_STMT,         // 25 Vector within the dpm scope
    NEW_MODULE_SCOPE,        // 26 Synthetic statement type for new module scope
    NULL_STMT,               // 27 Blank line or comment
    PAT_SCOPE_STMT,          // 28 Synthetic scoping statement for entire pattern
    DEF_SSD_RATE_STMT,       // 29 Define the ssd data rate
    DEF_SSD_BLK_STMT,        // 30 Define the ssd block 
    BEGIN_static_STMT,      // 31 start of private block
    END_static_STMT         // 32 end of private block
    };

// 
// Possible Scoping Values 
// 
enum PAT_SCOPE_TYP 
    { 
    BEGIN_SCOPE = 1,        // Opens a new scope 
    END_SCOPE,              // Closes an existing scope 
    NO_SCOPE                // has no effect on current scope
    }; 

extern      const char *pat_scope_typ_txt (PAT_SCOPE_TYP scope);

// 
// The base PAT_DATA class.  Should not be instantiated itself 
//
class PAT_DATA { 
        BOOL pat_private;
public: 
            PAT_DATA()
                            {pat_private = NO;}
    virtual  ~PAT_DATA()
                            {}
    virtual PAT_STYPE   stype() = 0;      // returns statement type
    
            VOID        *operator new (size_t sz) 
                            { return (pc_info->heap().malloc (sz)); } 
            VOID        operator delete (VOID *p) 
                            { STS sts; pc_info->heap().free (p, sts); }
    virtual VOID        print (STRM &strm, STS &sts) = 0;           // dump of class data
    virtual VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts) = 0;
    virtual BOOL        operator== (PAT_DATA &)
                            { return (NO); } // default is: not equal
    virtual BOOL        need_use_info()
                            { return (NO); } // default is: not need use_info
    virtual VOID        use (VOID *&use_info, STS &sts) = 0;
    virtual VOID        unuse (PAT_STMT *)
                            {}
    virtual VOID        reset_new()
                            {}
    virtual PAT_STYPE   begin_stype() 
                            { return (NO_STMT); }

    virtual PAT_SCOPE_TYP   scope_typ() 
                                { return (NO_SCOPE); }
    virtual WORD        *use_set (INT &len) 
                            { len = 0; return (NULL); }
    virtual VOID        use_err (PAT_STMT *, STS &sts) 
                            { sts.clear(); }
    virtual BOOL        check_eq_mod() 
                            { return (NO); }

    virtual LCOUNT      object_file_data (INT, INT, STRM &, STS &)                
                            {return(0);}

    virtual LCOUNT      object_file_mcode (STRM &, STS &)                
                            {return(0);}  
    VOID                set_private()
                            {pat_private = YES; }
    BOOL                is_private()
                            { return pat_private == YES; }


    }; 
 
// 
//  The begin scope class.  This class is used as a base class for all  
//  statements that begin a lexical scoping level (such as dp_control_pattern,  
//  dp_pattern etc).  It provides some features that are needed by the  
//  incremental portion of the compiler 
// 
 
class PAT_BEGIN_SCOPE : public PAT_DATA 
    {
public: 
    PAT_STMT            *end;       // statement that closes this scope 

            PAT_BEGIN_SCOPE() 
                            { end = (PAT_STMT *)NULL; } 
    PAT_SCOPE_TYP       scope_typ() 
                            { return (BEGIN_SCOPE); } 
    virtual PAT_STYPE   stype() = 0;      // returns statement type
    virtual VOID        print (STRM &strm, STS &sts) = 0;           // dump of class data
    virtual VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts) = 0;
    virtual VOID        use (VOID *&use_info, STS &sts) = 0;
    };    

// 
// The use statement class 
// 
class PAT_USE : public PAT_DATA { 
    USE_STS             use_sts;        // current use error
public: 
    TEXT                *name;          // full network pathname of module 
    TEXT                *use_path;      // name of module specified in use stmt
    BOOL                shared;         // YES if module is shared, NO otherwise 
    PMOD_BUFF           *pmod;          // pattern module created by this stmt

    PAT_STYPE   stype() { return (USE_STMT); }
    PAT_USE(); 
     ~PAT_USE();
    VOID        print (STRM &strm, STS &);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *);
    BOOL        check_eq_mod ()
                    { return YES; }
    BOOL        operator==(PAT_DATA &pdata);
    }; 
 
// 
// The constant statement class 
// 
 
// per constant data
class CONST_DATA : public LL_ENTRY
    { 
public: 
    TEXT           name[MAX_TC_NAME_LEN+1];    // name of constant 
    PSYM_CONST     val;                        // value of the constant 
    BOOL           const_private;              // private constant

    VOID        print (STRM &strm, STS &)  
                    { strm.printf ("CONST_DATA\t\t"); }
    }; 
 
DEFINE_LL (CONST_DATA);
    
class PAT_CONST : public PAT_DATA { 
public: 
    CONST_DATA_LL   const_ll;            // list of constants defined by this stmt 
 
    PAT_STYPE   stype() { return (CONST_STMT); };
    VOID        print (STRM &strm, STS &);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    }; 
 
// 
// The define format statement class 
// 


class PAT_FMT : public PAT_DATA 
    { 
public: 
    FMT_CH_DATA fmt_chs[4];     // format data for each character defined.
    FMT_VAL     fmt_val;        // hardware representation of format

    PAT_STYPE   stype() { return (DEF_FMT_STMT); };
    VOID        print (STRM &strm, STS &);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);  
    VOID        use_err (PAT_STMT *, STS &sts);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

    
// 
// The define ssd rate scaler statement class 
// 

class PAT_SSD_RATE : public PAT_DATA 
    { 
    USE_STS         use_sts;    // current use error    
public: 
    WORD        data_rate;      // data rate specified

    PAT_STYPE   stype() { return (DEF_SSD_RATE_STMT); }
    VOID        print (STRM &strm, STS &)
                    {strm.printf ("SSD data scaler = %d\n", data_rate); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);  
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *)
                    { pc_info->ssd_rate(0); }
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

    
// 
// The define Header statement class 
// 
class PAT_HDR : public PAT_DATA 
    { 
    USE_STS         use_sts;    // current use error    
public: 
    PIN_DATA_LL     pins;       // the pins in the pattern 
    UCODE_DATA_LL   ucode;      // all of the microcode in the pattern 
    WORD_LIST       display;    // each odd word in the list 
                                //  equals the number of spaces
                                // preceding the number of channels in even
                                // word to display while listing vectors

    PAT_STYPE   stype()  { return (DEF_HDR_STMT); };
    VOID        print (STRM &strm, STS &);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        parse_hdr_code(STS &sts);
    PIN_DATA   *make_hdr_pin(LCOUNT val, WORD &num_pins, WORD &num_ssd, STS &sts);
    VOID        sort_reference_pin(STS & sts);
    VOID        use (VOID *&use_info, STS &sts); 
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *)
                    { pc_info->undefine_hdr(); }
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    BOOL        delete_chan (TEXT *txt, WORD chan, COUNT *p, WORD *c);
    };

// 
// The define ssd block statement class 
// 

class PAT_SSD_BLK : public PAT_DATA 
    { 
    USE_STS        use_sts;                    // current use error
public: 
    TEXT           name[MAX_TC_NAME_LEN+1];    // name of block
    PSYM_SSD_BLK  *ssd_sym;
    UCODE_DATA    *ucode_data;                 //pointer to ssdr <pin_no> structure
    LCOUNT         dim;                        // output block dimension

    PAT_SSD_BLK(UCODE_DATA *u_data = 0) {ucode_data = u_data; dim = 0;ssd_sym = 0;}
    PAT_STYPE   stype() { return (DEF_SSD_BLK_STMT); }
    VOID        print (STRM &strm, STS &sts);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts); 
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };


// data from 'define dp vms20' statement
class PSYM_DSP; 

class DSP_PDATA : public LL_ENTRY
    { 
public: 
    TEXT        name[MAX_TC_NAME_LEN+1];       // name of macro
    PSYM_DSP   *dsp_val;
 
    DSP_PDATA() 
                    { dsp_val = (PSYM_DSP *)NULL; }
    VOID        print (STRM &strm, STS &);
    VOID        unuse_vms_fct();
    VOID        use_vms_blk(LCOUNT &dim, STS &sts);
    VOID        print_vms_fct(UCODE_DATA *ucode_data, LCOUNT dim, TEXT *output_name, STRM &strm, STS &sts);
    VOID        print_vms_blk(UCODE_DATA *ucode_data, LCOUNT dim, STRM &strm, STS &sts);
    BOOL        operator==(const DSP_PDATA &dsp_data);
    BOOL        check_eq_mod() 
                    { return (YES); }
    }; 
 
// 
// The define vms20 function statement class 
// 

class PAT_VMS20_FCT : public PAT_DATA 
    { 
    USE_STS     use_sts;                    // current use error
public: 
    DSP_PDATA   dsp_data;
    UCODE_DATA  *ucode_data;                 //pointer to vms20 <pin_no> structure
    TEXT        output_name[MAX_TC_NAME_LEN+1]; // name of output block
    LCOUNT      dim;                                  // output block dimension

    PAT_VMS20_FCT(UCODE_DATA *u_data)
                    {
                    ucode_data = u_data; 
                    *output_name = '\0'; 
                    dim = 0;
                    dsp_data.dsp_val = 0;
                    *dsp_data.name = '\0'; 
                    }
    PAT_STYPE   stype() { return (DEF_VMS20_FCT); }
    VOID        print (STRM &strm, STS &sts)
                    { dsp_data.print_vms_fct(ucode_data, dim, output_name, strm, sts); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&, STS &sts);
    VOID        reset_new();
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { 
                    use_sts.get_err (sts); 
                    }
    VOID        unuse (PAT_STMT *)  { dsp_data.unuse_vms_fct(); } 
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

// 
// The define vms20 block statement class 
// 

class PAT_VMS20_BLK : public PAT_DATA 
    { 
    USE_STS     use_sts;                    // current use error
public: 
    DSP_PDATA   dsp_data;
    UCODE_DATA  *ucode_data;                 //pointer to vms20 <pin_no> structure
    LCOUNT      dim;                                  // output block dimension

    PAT_VMS20_BLK(UCODE_DATA *u_data = 0)  
                    { 
                    ucode_data = u_data;  
                    dim = 0; 
                    }
    PAT_STYPE   stype() { return (DEF_VMS20_BLK); }
    VOID        print (STRM &strm, STS &sts)
                    { dsp_data.print_vms_blk(ucode_data, dim, strm, sts); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { 
                    use_sts.get_err (sts);  
                    }
    VOID        unuse (PAT_STMT *) { dsp_data.unuse_vms_fct();  }
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };


// 
// The define vms8 function statement class 
// 

class PAT_VMS8_FCT : public PAT_DATA 
    { 
    USE_STS     use_sts;                    // current use error
public: 
    DSP_PDATA   dsp_data;
    UCODE_DATA  *ucode_data;                 //pointer to vms8 <pin_no> structure
    TEXT        output_name[MAX_TC_NAME_LEN+1]; // name of output block
    LCOUNT      dim;                                  // output block dimension

    PAT_VMS8_FCT(UCODE_DATA *u_data) 
                    {
                    ucode_data = u_data; 
                    *output_name = '\0'; 
                    dim = 0;
                    dsp_data.dsp_val = 0;
                    *dsp_data.name = '\0'; 
                    }
    PAT_STYPE   stype() { return (DEF_VMS8_FCT); }
    VOID        print (STRM &strm, STS &sts)
                    { dsp_data.print_vms_fct(ucode_data, dim, output_name, strm, sts); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&, STS &sts);
    VOID        reset_new();
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { 
                    use_sts.get_err (sts); 
                    }
    VOID        unuse (PAT_STMT *) { dsp_data.unuse_vms_fct();  } 
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

// 
// The define vms8 block statement class 
// 

class PAT_VMS8_BLK : public PAT_DATA 
    { 
    USE_STS     use_sts;                    // current use error
public: 
    DSP_PDATA   dsp_data;
    UCODE_DATA  *ucode_data;                 //pointer to vms8 <pin_no> structure
    LCOUNT      dim;                                  // output block dimension

    PAT_VMS8_BLK(UCODE_DATA *u_data = 0) {ucode_data = u_data; dim = 0;}
    PAT_STYPE   stype() { return (DEF_VMS8_BLK); }
    VOID        print (STRM &strm, STS &sts)
                    { dsp_data.print_vms_blk(ucode_data, dim, strm, sts); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { 
                    use_sts.get_err (sts); 
                    }
    VOID        unuse (PAT_STMT *) { dsp_data.unuse_vms_fct();  }
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

#ifdef SPG_IMPLEMENTED
// 
// The define spgr block statement class 
// 

class PAT_SPGR_BLK : public PAT_DATA 
    { 
    USE_STS        use_sts;                    // current use error
public: 
    TEXT           name[MAX_TC_NAME_LEN+1];    // name of block
    PSYM_SPG_BLK  *spg_sym;
    UCODE_DATA    *ucode_data;                 //pointer to spgr <pin_no> structure
    LCOUNT         dim;                        // output block dimension

    PAT_SPGR_BLK(UCODE_DATA *u_data = 0) {ucode_data = u_data; dim = 0;spg_sym = 0;}
    PAT_STYPE   stype() { return (DEF_SPGR_BLK); }
    VOID        print (STRM &strm, STS &sts);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts); 
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };


// 
// The define spgs block statement class 
// 

class PAT_SPGS_BLK : public PAT_DATA 
    { 
    USE_STS     use_sts;                      // current use error
public: 
    TEXT           name[MAX_TC_NAME_LEN+1];   // name of block
    PSYM_SPG_BLK  *spg_sym;
    UCODE_DATA    *ucode_data;                //pointer to spgs <pin_no> structure
    LCOUNT         dim;                       // output block dimension

    PAT_SPGS_BLK(UCODE_DATA *u_data = 0) {ucode_data = u_data; dim = 0;spg_sym = 0;}
    PAT_STYPE   stype() { return (DEF_SPGS_BLK); }
    VOID        print (STRM &strm, STS &sts);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts); 
    VOID        use_err (PAT_STMT *, STS &sts)
                    { use_sts.get_err (sts); }
    VOID        unuse (PAT_STMT *);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };
#endif


// 
// The Pattern Module statement class 
// 


class PAT_MOD : public PAT_BEGIN_SCOPE 
    { 
public: 
    PAT_STYPE   stype() { return (PAT_MOD_STMT); };
    VOID        print (STRM &strm, STS &)  
                    { strm.printf ("PAT_MOD\t\t\t"); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };

// 
// The Use dp[chans] statement class 
// 


class PAT_USE_DP : public PAT_DATA 
    { 
    USE_STS     use_sts;        // current use error
public: 
    PAT_STYPE   stype() { return (USE_DP_STMT); };
    VOID        print (STRM &strm, STS &)  
                        { strm.printf ("PAT_USE_DP\t\t"); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { use_sts.get_err (sts); }
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };


// 
// The Use dsp_function statement class 
// 


class PAT_USE_DSP : public PAT_DATA 
    { 
    USE_STS     use_sts;        // current use error
public: 
    TEXT       *full_path;      // pathname of a dsp functions file
    USE_DSP_DATA dsp_use_val;   // structure to fill out while parsing 'use dsp_functions' stmt
    PAT_USE_DSP() 
                    { full_path = (TEXT *)NULL; }
     ~PAT_USE_DSP()
                    { if(full_path)
		        delete [] full_path;}
    PAT_STYPE   stype() { return (USE_DSP_FCT); };
    VOID        print (STRM &strm, STS &);
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        unuse (PAT_STMT *s);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { 
                    use_sts.get_err (sts); 
                    }
    };


class PAT_DP_: public PAT_DATA 
    { 
    PSYM_LIST    exports;     // list of labels exported by this stmt
public: 
    PAT_DP_EXPORT() {}  
     ~PAT_DP_EXPORT(){}
    PAT_STYPE   stype() { return (DP_EXPORT_STMT); };
    VOID        print (STRM &strm, STS & );
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        unuse (PAT_STMT *);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        use_err (PAT_STMT *, STS &sts);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    };


// 
// The dp pattern <name> statement class 
// 


class PAT_START : public PAT_BEGIN_SCOPE
    { 
    USE_STS     use_sts;        // current use error
    TEXT        *pname;         // Pattern name
    WORD        pnum;           // Pattern number
public: 
    PAT_STYPE   stype() { return (PAT_START_STMT); };
    VOID        print (STRM &strm, STS &)  
                    { strm.printf ("PAT_START\t\t"); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        unuse (PAT_STMT *stmt);
    BOOL        operator==(PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    VOID        use_err (PAT_STMT *, STS &sts) 
                    { use_sts.get_err (sts); }
    };


// 
// The end_dp_pattern statement class 
// 


class PAT_END : public PAT_DATA 
    { 
public: 
    PAT_STYPE       stype() { return (PAT_END_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("PAT_END\t\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
 
    PAT_SCOPE_TYP   scope_typ() 
                        { return (END_SCOPE); }
    PAT_STYPE       begin_stype()    
                        { return (PAT_START_STMT); }

    BOOL            operator==(PAT_DATA &pdata); 
    BOOL            check_eq_mod() 
                        { return (YES); }
    };



// 
// The dp_control_pattern statement class 
// 


class PAT_CPM_START : public PAT_BEGIN_SCOPE
    { 
public: 
    PAT_STYPE       stype() { return (CPM_START_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("PAT_CPM_START\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    BOOL            operator==(PAT_DATA &pdata);
    BOOL            check_eq_mod() 
                        { return (YES); }
    };


// 
// The end_dp_control_pattern statement class 
// 


class PAT_CPM_END : public PAT_DATA 
    { 
public: 
    PAT_STYPE       stype() { return (CPM_END_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("PAT_CPM_END\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    PAT_SCOPE_TYP   scope_typ() 
                        { return (END_SCOPE); }
    PAT_STYPE       begin_stype() 
                        { return (CPM_START_STMT); }
    BOOL            operator==(PAT_DATA &pdata);
    BOOL            check_eq_mod() 
                        { return (YES); }
    };



// 
// The dp_data_pattern statement class 
// 


class PAT_DPM_START : public PAT_BEGIN_SCOPE
    { 
public: 
    PAT_STYPE       stype() { return (DPM_START_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("PAT_DPM_START\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    BOOL            operator==(PAT_DATA &pdata);
    BOOL            check_eq_mod() 
                        { return (YES); }
    };


// 
// The end_dp_data_pattern statement class 
// 


class PAT_DPM_END : public PAT_DATA 
    { 
public: 
    PAT_STYPE       stype() { return (DPM_END_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("PAT_DPM_END\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    PAT_SCOPE_TYP   scope_typ() 
                        { return (END_SCOPE); }
    PAT_STYPE       begin_stype() 
                        { return (DPM_START_STMT); }
    BOOL            operator==(PAT_DATA &pdata);
    BOOL            check_eq_mod() 
                        { return (YES); }
    };


// 
// The begin const block statement class 
// 


class CONST_BEGIN : public PAT_BEGIN_SCOPE
    { 
public: 
    PAT_STYPE       stype() { return (BEGIN_CONST_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("CONST_BEGIN\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    };


// 
// The end const block statement class 
// 


class CONST_END : public PAT_DATA 
    { 
public: 
    PAT_STYPE       stype() { return (END_CONST_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("CONST_END\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    PAT_SCOPE_TYP   scope_typ() 
                        { return (END_SCOPE); }
    PAT_STYPE       begin_stype() 
                        { return (BEGIN_CONST_STMT); }
    };

// 
// The begin private block statement class 
// 


class static_BEGIN : public PAT_BEGIN_SCOPE
    { 
public: 
    PAT_STYPE       stype() { return (BEGIN_static_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("static_BEGIN\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    };

// 
// The end private block statement class 
// 


class static_END : public PAT_DATA 
    { 
public: 
    PAT_STYPE       stype() { return (END_static_STMT); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("static_END\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    PAT_SCOPE_TYP   scope_typ() 
                        { return (END_SCOPE); }
    PAT_STYPE       begin_stype() 
                        { return (BEGIN_static_STMT); }
    };


// 
// The null statement class 
// 


class PAT_NULL : public PAT_DATA 
    { 
public: 
    PAT_STYPE   stype() { return (NULL_STMT); };
    VOID        print (STRM &strm, STS &)  
                    { strm.printf ("NULL_STMT\t\t"); }
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    };



// 
// The synthetic module level class.  Used to initiate a scope level.
// 


class NEW_MODULE : public PAT_BEGIN_SCOPE
    { 
public: 
    PAT_STYPE       stype() { return (NEW_MODULE_SCOPE); };
    VOID            print (STRM &strm, STS &)  
                        { strm.printf ("NEW_MODULE\t\t"); }
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    };

// 
// The synthetic pattern level class.  Used as the uppermost scope in a 
// pattern 
// 
 
class PAT_BUFF;

class PAT_SCOPE : public PAT_BEGIN_SCOPE
    { 
    PAT_BUFF    *pbuff;     // pattern buffer that holds this statement
public: 
        PAT_SCOPE (PAT_BUFF *buff = NULL) 
                        { pbuff = buff; }
    PAT_STYPE       stype()  
                        { return (PAT_SCOPE_STMT); }
    VOID            print (STRM &strm, STS &) 
                        { strm.printf ("PAT_SCOPE\t\t"); } 
    VOID            parse (PAT_STYPE , VOID *&, STS &)
                        {}
    VOID            use (VOID *&, STS &)
                        {}
    PAT_BUFF        *pat_buff() 
                        { return (pbuff); }
    };

/* statement flags definition */
#define  NOT_COMPILE  0x0001   /* do not compile statement while reading an object file  */
#define  START_PAT    0x0002   /* statement opens new pattern */
#define  DO_DECLS     0x0004   /* statement has lists of decls */
#define  DO_LABEL     0x0010   /* statement has a label */
#define  ERR_STMT     0x0020   /* statement with an error */

class STMT_OBJ_ENTRY
    {
public:
    LWORD       *active_decl;       // list of active decls (length in first lword)
    LWORD       *decl;              // list of decls (length in first lword)
    LWORD       *use;               // list of used decls (length in first lword)
    WORD        *use_set;           // use set (length in first word)
    WORD        lbl_index;          // label index
    LAB_TYPE    lab_type;           // type of label
    PAT_STYPE   stmt_type;          // statement type                            
    WORD        flags;              // statement flag  (see definition above    
    WORD        src_len;            // length of the statement's source in bytes 
                         
    STMT_OBJ_ENTRY() 
                    { 
                    active_decl = decl = use = (LWORD *)NULL; 
                    use_set = (WORD *)NULL;    
                    } 
    VOID        write_hdr (STRM &strm, STS &sts);
    VOID        read (STRM &strm, STS &sts); 
    VOID        read (STRM &strm, BYTE *buff, INT size, STS &sts);
    VOID        write (STRM &strm, STS &sts); 
    VOID        dump (STRM &strm);
    WORD        *use_set_val (INT &len) 
                    { 
                    if (use_set) 
                        {
                        len = *use_set; 
                        return (use_set + 1);
                        } 
                    else 
                        {
                        len = 0; 
                        return (NULL); 
                        }                    
                    }
    }; 

#endif
