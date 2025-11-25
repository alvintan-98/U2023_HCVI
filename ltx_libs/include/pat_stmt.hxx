#ifdef CLASS_DOC 
 
NAME
    pat_stmt  - pattern statement class (pat_stmt.hxx)  
 
BASE CLASS 
    none

SYNOPSIS 
    PAT_STMT    TEXT        *txt;        
                PAT_STMT    *scope;      
                WORD        flags;       
                WORD        *udlist;     
                PAT_DATA    *pdata;      
 
                    PAT_STMT (TEXT *stmt = NULL, 
					PAT_STMT *scope_stmt = NULL, 
					PAT_DATA *pd = NULL); 
                     ~PAT_STMT(); 
                VOID            *operator new (size_t sz) 
                VOID            operator delete (VOID *p) 
                PAT_STMT        *next() 
                PAT_STMT        *prev() 
                PAT_BUFF        *find_pat_buff();
                PAT_DATA        *parse (VOID *&use_info, STS &sts);
                VOID            unuse() 
                PAT_STMT        *following_scope(); 
                VOID            change_scope (PAT_STMT *new_scope);
                VOID            uncompile(); 
                VOID            compile (STS &sts); 
                VOID            recompile ();
                PAT_STYPE       stype() 
                PAT_SCOPE_TYP   scope_typ() 
                PAT_STYPE       begin_stype() 
                VOID            use_err_msg (STS &sts) 
                PAT_STMT        *end_scope()
                VOID            set_end_scope (PAT_STMT *end)
                BOOL            closed() 
                VOID            decl_list (DECLP_LIST &dlist);      
                VOID            use_list (DECLP_LIST &ulist);
                VOID            set_use_decl_list (const DECLP_LIST &decl_list,
                                                   const DECLP_LIST &use_list);
                BOOL            is_vector() 
                BOOL            is_header() 
                BOOL            error(); 
                TEXT            *err_msg();
                VOID            dump (STRM &strm = strm_stdout);
                BOOL            parse_err() 
                BOOL            use_err()
                TEXT            *pat_name(); 
                VOID            change_decl (DECLP_LIST &list, BOOL define)
                TEXT            *err_msg (INT &pos);
                BOOL            check_eq_mod()      
                VOID            write_obj_stmt(F_STRM &obj, STS &sts)
                CPM_VECTOR      *cpm_vect() 
                DPM_VECTOR      *dpm_vect()
                PAT_STMT        *next_cpm() 
                PAT_STMT        *next_dpm() 
                BOOL            mod() 
                VOID            clear_mod();
                PIN_DATA        *parse_format_chars (COUNT char_num)

DATA TYPES 
    PAT_DATA        - data that is specific to the pattern statement type 
 
    PAT_BUFF        - buffer of pattern statements 
 
    PAT_STYPE       - pattern statement types 
 
    PAT_SCOPE_TYP   - the scoping property of a pattern statement.  
			Possibilities are begin scope, no scope, 
			end scope, etc 
 
    STRM            - input/output mechanism 
 
    DECLP_LIST      - list of pointers to declarations 
 

DESCRIPTION
    The PAT_STMT class is used for each statement in a pattern.  This includes 
    definition statements (define format, define vms function etc), vectors, 
    and comments.  It contains the text of the statement, a pointer to the 
    statement that lexically scopes the current statement (eg, for vectors 
    the dp_pattern statement), use and declare information, and a pointer to  
    the statement type specific data for the statement. 
 
    The type specific data is a pointer to a separate type (PAT_DATA) rather
    than a derivation of the PAT_STMT type so that the statement is not 
    dependent upon its contents.  If it were a derived class, modifying the 
    text of the statement would require the current statement to be deleted 
    and a new one created.  Any outstanding pointers to the statement would 
    have to be found and changed.  In the incremental compiler, there are 
    too many external references to a statement (pointers) to be able to 
    easily do this.  Using a separate object to store the type specific data 
    allows the statement itself to always retain the same address.
 
    Currently, all of the class variables of PAT_STMT are public.  This is 
    probably not necessary.

METHODS 
    PAT_STMT (TEXT *stmt = NULL, PAT_STMT *scope_stmt = NULL, 
				PAT_DATA *pd = NULL) 
 
        Creates a pattern statement.  It is best to fill in the pdata field in 
        this call or soon thereafter.  Many of the following methods assume 
	that pdata exists without checking 
 
    ~PAT_STMT() 
 
        Deletes all of the memory used by the statement.  This includes the 
        text of the statement, the udlist (list of declarations referenced by 
        the statement), and the statement type specific data (pdata).

    VOID *operator new (size_t sz) 
         
        new allocates a statement from the pattern heap.  The global pc_info 
        must be set to the current pattern for this to work correctly.  The 
        statement and all of its contents are allocated from pattern heaps 
        so that good locality is maintained within the pattern and so that the 
        memory used by the pattern can be easily freed if the pattern is 
	deleted.
 
    /* override of class destructor removed

    VOID operator delete (VOID *p) 
 
        delete returns the statement to the pattern heap.  It relies on the 
        same global (pc_info) as does new().
    */

    PAT_STMT *next()  
 
        Returns the next pattern statement in a doubly linked list.  If 
	statement is not in a list, it should return NULL. 
 
    PAT_STMT *prev() 

        Returns the previous pattern statement in a doubly linked list.  If 
	statement is not in a list, it should return NULL. 

    PAT_BUFF *find_pat_buff()
 
        Finds the pattern buffer that contains the statement.  This is done by 
        following the scope pointer starting at this statement.   
 
    PAT_DATA *parse (VOID *&use_info, STS &sts)
 
        Parses the statement.  use_info contains any information necessary for  
        the use() method that is not contained in the class variables of 
	PAT_DATA. The PAT_DATA that corresponds to this statment is returned.  
	The txt and scope of the statement must be set up correctly before 
	calling parse().

    VOID unuse()  
 
        Performs any necessary actions before deleting this statement from the 
        pattern.   unuse() simple calls the PAT_DATA uhuse() which does nothing 
        by default.  Specific statement types (such as define header) must 
        implement unuse when necessary 
 
    PAT_STMT *following_scope()  
 
        Returns the correct scope for a statement that immediately follows 
        this one. 
 
    VOID change_scope (PAT_STMT *new_scope) 
 
        Change the scope of this statement to the specified scope.  Recompiles 
        the statement if necessary 
 
    VOID uncompile()  
 
        Removes the specified statement from the pattern.  This consists of 
        removing all incremental linkages to the statement and calling unuse() 
        for the statement.  It does not remove the statement from the 
	pattern buffer
 
    VOID compile (STS &sts) 
 
        Compiles the statement and adds it into the pattern.  Fills in whatever 
        incremental linkages are necessary and recompiles any other statements 
        that this one might affect. 
 
    VOID recompile ()
 
        recompiles an already existing pattern statement.  This is done when 
        an external event (such as changing a declaration) affects the 
	statement.
 
    PAT_STYPE stype() 
 
        Returns the statement type of the statement 
 
    PAT_SCOPE_TYP scope_typ()  
 
        Returns the scope type of the statement 

    PAT_STYPE begin_stype()  
 
        Returns the statement type that is the corresponding beginning scope 
        to this statement.  The statement must be an ending socpe statement  
        (such as end_dp_pattern) 
 
    VOID use_err_msg (STS &sts)  
 
        Returns the the use error message for this statement.  Should 
        only be called if the USE_ERR bit of the flags field is set.   
 
    PAT_STMT *end_scope() 
 
        Returns the statement that closes off the scope began with this 
	statement or NULL if this statement is not closed.  Only valid on 
	statements that begin a scope (such as dp_pattern) 
 
    VOID set_end_scope (PAT_STMT *end) 
 
        Sets the end scope for this statement.  Only valid on statements that 
        begin a scope (such as dp_pattern) 
 
    BOOL closed() 
 
        Returns YES if this is a scoping statement (begin or end) and it has 
        a matching begin or end statement (ie, it is closed) 
 
    VOID decl_list (DECLP_LIST &dlist)      
 
        Sets dlist to contain the list of declarations made by this statement. 
 
    VOID use_list (DECLP_LIST &ulist)
 
        Sets ulist to contain the list of declarations used by this statement 
        that are not in the use set. 
 
    VOID set_use_decl_list (const DECLP_LIST &decl_list, 
				const DECLP_LIST &use_list)
 
        Stores the data contained in the used and made declarations list into  
        the statement. 
 
    BOOL is_vector()  
     
        Returns YES if the statement is a cpm or dpm vector, NO otherwise 
 
    BOOL is_header()  
     
        Returns YES if the statement is a define header, NO otherwise 
 
    BOOL error()  
 
        Returns YES if there is an error on this statement, NO otherwise 
 
    TEXT *err_msg() 
 
        Returns the parse error (if any) on this statement.  If the statement 
        is not in error, returns NULL 
 
    VOID dump (STRM &strm = strm_stdout)
 
        Performs a fairly complete dump of the statement to the specified 
        strm.

    BOOL parse_err() 
 
        Returns YES if the statement has a parse error, NO otherwise 
 
    BOOL use_err()
 
        Returns YES if the statement has a use error, NO otherwise

    TEXT *pat_name() 
 
        Returns the pattern or module name that contains this statement.  
	Pattern names are specified in the dp_pattern statement.  Module names 
	are the filename that the module was read from.

    VOID change_decl (DECLP_LIST &list, BOOL define) 
 
        Handles the side effects of having changed the declarations in list. 
        The declarations are newly defined if 'define' is YES, otherwise they 
        have been undefined.

    TEXT *err_msg (INT &pos) 
 
        Returns the message that describes the error on the current line.  
	If the line is not in error, it returns NULL.  It also returns the 
	position of the error in the line (if known).

    BOOL check_eq_mod()
 
        Returns YES if the PAT_DATA associated with this statement implements 
        the == operator for use when the statment is being modified. 

    VOID write_obj_stmt(F_STRM &obj, STS &sts)
    
        Writes pattern statement info into the object file

    CPM_VECTOR *cpm_vect() 
 
        Returns the pattern data field cast to a CPM_VECTOR.  Does not check 
        the type of the vector before doing this. 

    DPM_VECTOR *dpm_vect() 
 
        Returns the pattern data field cast to a DPM_VECTOR.  Does not check 
        the type of the vector before doing this.
 
    PAT_STMT *next_cpm() 
 
        Returns the next cpm vector in the pattern, or NULL if there are no 
        more 
 
    PAT_STMT *next_dpm() 
 
        Returns the next dpm vector in the pattern, NULL if there are not any

    BOOL mod() 
 
        Returns YES if the statement has been modified since its last load, 
        NO otherwise. 

    VOID clear_mod() 
 
        Resets the modified flag.

    PIN_DATA *parse_format_chars (COUNT char_num)
        
        Returns the address of a PIN_DATA object corresponding to
        the format character numbered char_num counting from the
        first line in a vector.

SEE ALSO 
    lman PAT_INFO 
    lman PAT_BUFF 
    lman PAT_DATA     

KEYWORDS 
    pat_stmt        - pattern statement data 
 
REVISION HISTORY 

  00-01-31      wbm     Removed operator override of distructor
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
  23-Sep-94 alb added extended_text
  11-May-94	bsa	Fixed some indenting problems and gave PAT_STMT
			a virtual destructor so the compiler would quit
			complaining.
  02-11-94	alski	Removed the quote chars that cause problems on the Sun.
  11-24-93	alb     added parse_format_chars
  8-23-93	alb     added extern declaration of dummy_stmt
  08-Jun-93	JHP     removed error_message and error_position.
			Changed constructors
  14-Dec-92	alb     Removed clear_err_msg(), err_msg_b()
  26-Oct-92	alb     Added clear_err_msg(), text ()
  23-OCT-92	alb     Added err_msg_b methods and related members
  08-Mar-92	JHP     Added cpm_vect(), dpm_vect(), next_cpm(), next_dpm(), 
			mod(), and clear_mod()
  29-Oct-91	JHP     Changed use_err_msg() to pass the stmt to
			pat_data->use_err()
  26-Sep-91	EYM     added write_obj_stmt()
  23-Sep-91	JHP     added check_eq_mod()
  30-Aug-91	JHP     added err_msg(), changed stype() to return NO_STMT 
			rather than crashing when there is no pdata field
  17-Jul-91	JHP     Added change_decl()
  30-Jun-91	JHP     Changed use_err() to use_err_msg() 
			Added parse_err(), use_err() and pat_name() methods
  07-Jun-91	JHP     Updated comments
  04-Jun-91	JHP     Added is_vector() unuse(), change_scope(), 
			uncompmile(), compile(), recompile(), begin_stype(), 
			use_err(), decl_list(), use_list(), 
			set_use_decl_list(), and dump()
			Added udlist (use,decl list) to stmt structure 
			Deleted parse_pat_stmt
  03-May-91   Ken     Added parse_pat_stmt
  02-Jan-91   JHP     Created

Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PAT_STMTHXX 
#define PAT_STMTHXX
 
#ifndef PAT_DATA_HXX
#include <util/ltx_trans_path.h>
#include "include/pat_data.hxx"
#endif 
#ifndef DLL_HXX
#include "include/dll.hxx"
#endif 
#ifndef PAT_STMTP_LIST_HXX
#include "include/pat_stmtp_list.hxx"
#endif
#ifndef PAT_INFO_HXX
#include "include/pat_info.hxx"
#endif 
#include "include/hdr_data.hxx"
                  
//extern "C" { extern BOOL batch_vti; }
extern BOOL batch_vti;

class CPM_VECTOR; 
class DPM_VECTOR;

// 
// Flag definitions for PaT_STMT 
//
const WORD PARSE_ERR    = 0x0001;        // parse error on statement 
const WORD USE_ERR      = 0x0002;        // use error on statement        
const WORD SCOPE_CLOSED = 0x0004;        // this stament closes off the  
const WORD STMT_MOD     = 0x0008;        // statement has been modified since 
                                         // it was last loaded

class PAT_STMT : public DLL_ENTRY {
public: 
    TEXT        *txt;       // statement text 
    PAT_STMT    *scope;     // statement that provides the enclosing scope
    WORD        flags;      // Pattern statement flags (see definitions above)
    WORD        *udlist;    // pointer to list of used and declared declarations 
                            // for this statement
    PAT_DATA    *pdata;     // data that corresponds to stype
 
    
        PAT_STMT (const TEXT *stmt, PAT_STMT *scope_stmt = NULL, 
                              PAT_DATA *pd = NULL); 
        PAT_STMT () 
        { txt = (TEXT *)NULL; scope = (PAT_STMT *)NULL;
        flags = 0; pdata = (PAT_DATA *)NULL; udlist = (WORD *)NULL; }

    virtual      ~PAT_STMT(); 
    VOID            *operator new (size_t sz) 
                        { return (pc_info->heap().malloc (sz)); } 
    VOID            operator delete (VOID *p) 
                        { STS sts; pc_info->heap().free (p, sts); }
    PAT_STMT        *next() 
                        { return ((PAT_STMT *)DLL_ENTRY::next()); } 
    PAT_STMT        *prev() 
                        { return ((PAT_STMT *)DLL_ENTRY::prev()); }
    PAT_BUFF        *find_pat_buff();
    PAT_DATA        *parse (VOID *&use_info, STS &sts);
    VOID            unuse() 
                        { if (pdata) pdata->unuse (this); }
    PAT_STMT        *following_scope(); 
    VOID            change_scope (PAT_STMT *new_scope);
    VOID            uncompile(); 
    VOID            compile (STS &sts); 
    VOID            recompile ();
    PAT_STYPE       stype() 
                        { return (pdata ? pdata->stype() : NO_STMT); }
    PAT_SCOPE_TYP   scope_typ() 
                        { return (pdata->scope_typ()); }
    PAT_STYPE       begin_stype() 
                        { return (pdata->begin_stype()); }
    VOID            use_err_msg (STS &sts) 
                        { pdata->use_err (this, sts); }
    PAT_STMT        *end_scope()
                        { 
                        if (scope_typ() != BEGIN_SCOPE) 
                            crash (STS_ERROR, "Accessing end_scope in non-BEGIN_SCOPE stmt"); 
                        return (((PAT_BEGIN_SCOPE *)pdata)->end); 
                        }
    VOID            set_end_scope (PAT_STMT *end)
                        { 
                        if (scope_typ() != BEGIN_SCOPE) 
                            crash (STS_ERROR, "Setting end_scope in non-BEGIN_SCOPE stmt"); 
                        ((PAT_BEGIN_SCOPE *)pdata)->end = end; 
                        }
    BOOL            closed() 
                        { return (flags & SCOPE_CLOSED); }
    VOID            decl_list (DECLP_LIST &dlist);      
    VOID            use_list (DECLP_LIST &ulist);
    VOID            set_use_decl_list (const DECLP_LIST &decl_list,  
                                       const DECLP_LIST &use_list);
    BOOL            is_vector() 
                        { return ((pdata->stype() == CPM_VECTOR_STMT)  
                                  || (pdata->stype() == DPM_VECTOR_STMT)); }
    BOOL            is_header() 
                        { return (pdata->stype() == DEF_HDR_STMT); }
    TEXT            *err_msg();
    VOID            dump (STRM &strm = strm_stdout); 
    BOOL            parse_err() 
                        { return (flags & PARSE_ERR); } 
    BOOL            use_err() 
                        { return (flags & USE_ERR); }
    BOOL            error() 
                        { return (flags & (PARSE_ERR | USE_ERR)); } 
    TEXT            *pat_name(); 
    VOID            change_decl (DECLP_LIST &list, BOOL define);
    TEXT            *err_msg (INT &pos);
    BOOL            check_eq_mod() 
                        { return (pdata ? pdata->check_eq_mod() : NO); }
    VOID            write_obj_stmt(F_STRM &obj, STS &sts);
    CPM_VECTOR      *cpm_vect()  
                        { return ((CPM_VECTOR *)pdata); }
    DPM_VECTOR      *dpm_vect()  
                        { return ((DPM_VECTOR *)pdata); }
    PAT_STMT        *next_cpm() 
                        {
                        PAT_STMT    *s; 
                        for (s = next(); s && (s->pdata->stype() != CPM_VECTOR_STMT); )
                            s = s->next();
                        return (s);
                        }
    PAT_STMT        *next_dpm() 
                        {
                        PAT_STMT    *s; 
                        for (s = next(); s && (s->pdata->stype() != DPM_VECTOR_STMT); )
                            s = s->next();
                        return (s);
                        }
    BOOL            mod() 
                        { return (flags & STMT_MOD); } 
    VOID            clear_mod() 
                        { flags &= ~STMT_MOD; } 

    TEXT *text ()
        {return txt;} 

    PIN_DATA *parse_format_chars (COUNT char_num); 

    TEXT *extended_text (TEXT *buffer, COUNT buffer_size);

    }; 
 
DEFINE_DLL (PAT_STMT); 
extern PAT_STMT *dummy_stmt;  // declared in pat_stmt.cxx

#endif
