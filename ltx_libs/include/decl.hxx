#ifdef CLASS_DOC 
 
NAME
    USE_INFO    - class that keeps track of what other statements use a symbol 
    DECL        - class for generic symbol information (use, active_decl etc) 
 
BASE CLASS 
    LL_ENTRY

SYNOPSIS 
    USE_INFO    LCOUNT          use_cnt;             
                INT             use_bit;             
                PAT_STMTP_LIST  use_list;            

                    USE_INFO() 

    DECL        WORD            flags;               

                    DECL() 
                BOOL            defined()
                VOID            defined (BOOL def_flag)
                BOOL            imported() 
                VOID            imported (BOOL def_flag) 
                BOOL            multiple_imports() 
                BOOL            module_tbl();
                BOOL            define (PAT_STMT *s);
                BOOL            redefine();
                BOOL            undefine (PAT_STMT *s);
                BOOL            unexport (PAT_STMT *s)
                BOOL            active (PAT_STMT *s) 
                PAT_STMT        *active ();
                virtual VOID    *get_def() 
                virtual BOOL    def_eq (VOID *)
                virtual VOID    free_def() 
                virtual TEXT    *name()
                virtual TEXT    *decl_txt();
                virtual VOID    undecl() 
                virtual DECL    *find_decl (PAT_INFO *pinfo)
                virtual DECL    *find_import_decl (PMOD_BUFF *mbuff)
                INT             use (PAT_STMT *stmt); 
                VOID            unuse (PAT_STMT *stmt) 
                VOID            unuse_bit () 
                VOID            changed_decl();
                VOID            cross_check();
                TEXT            *flag_txt();
                TEXT            *decl_mod_txt();
                VOID            dump_otherdecl (STRM &strm)
                INT             otherdecl_cnt()
                VOID            import_decl (DECL *decl) 
                DECL            *import_decl () 
                PAT_INFO        *pat_info() 
                INT             import_decl_cnt() 
                BOOL            psym()
                LCOUNT          use_count() 
                LCOUNT          decl_number() 
                VOID            set_num(LCOUNT num)
                INT             u_bit()
                VOID            set_use_count(LCOUNT num)
                VOID            set_use_bit(INT num)
                PAT_STMT       *declarer()
                VOID            unuse_vectors()
                

    friend      VOID            change_decl_list (DECLP_LIST &dlist)

DATA TYPES 
    PAT_STMT            - pattern statement

    PAT_STMTP_LIST      - list of pointers to pattern statements.   
 
    PAT_INFO            - pattern (or module)-wide information

DESCRIPTION
    DECL provides all of the bookeeping information necessary to keep track 
    of a pattern declaration.  This includes the statement that currently defines 
    the declaration, other statements that could define the declaration if 
    the active one were deleted, and the data required to determine what  
    statements use the declaration. 
 
    Two methods are used to keep track of what other statements are using the 
    declaration.  The first is to simply keep a list of all of the statements 
    using the declaration.  This can get very memory intensive, however, if the 
    declaration is used on thousands of statements in the pattern (formats are 
    a good example of this).  Once a threshold is crossed, the method is 
    changed to the set method.  Each declaration using this method is assigned 
    a unique bit.  A set is kept with each vector that indicates which  
    declarations it uses.

    DECL is the base class for several basic derivations, Among these are 
    pattern symbols (PSYM), formats (FMT_DECL), channels (PIN_DECL) and dsp 
    function calls (DSP_FUNC).  They are separate because their name space is 
    different (ie, it is legal to have both a format called 'a' and a symbol 
    named 'a').  PSYM contains a variety of different symbol types such as 
    constants, labels, vms function definitions etc. 
 
    The pattern compiler provides two levels of declarations.  Pattern and 
    module.  Pattern level declarations are available only in a pattern and 
    override module level declarations of the same name. The handling of these 
    levels in the incremental compiler can be complex.  The possible situations 
    and their responses are below.  Note that the same technique is used for 
    all declarations even though they are stored in separate tables. 
 
    The list of statements that use a module level declaration are kept  
    separately for each pattern.  This allows the choice of a list or set for  
    determining which statements use a declaration (discussed above) to be made  
    on a pattern by pattern basis.  Module level declarations thus require a 
    matching declaration in each pattern that uses the declaration in the module

        o Adding a new module level declaration 
 
          The declaration is added to the module table.  Nothing else need be 
          done.  There is no need to add pattern level declarations.  If there 
          is no pattern level declaration, it can be safely assummed that the 
          pattern does not use the declaration.  The lookup routines will 
          create a pattern-level declaration the first time a declaration 
          is used in a pattern.
 
        o Adding a new pattern level declaration 
 
          The declaration is added to the pattern specific table.  If a module 
          declaration of the same name already existed, the name will already 
          be in the table as an undefined.  The declaration will simply define 
          it.

        o Deleting a module level declaration 
 
          The declaration is marked as undefined in the module.  Nothing needs 
          to be done in the pattern tables 
 
        o Deleting a pattern level declaration 
 
          The declaration is marked as undefined in the pattern.  Nothing needs 
          to be done in the module table 
 
        o Adding a new pattern 
 
          All the pattern-level tables are initially empty.  Module level 
          declarations will be added as they are used.
 
        o Deleting a pattern 
 
          Nothing need be done in the module tables
 
        o Side affects of changing declarations 
 
          Whenever a declaration is changed all of the statements that use the 
          declaration must also be changed (recompiled).  Pattern declarations 
          are only concerned with the current pattern.  Module declarations must 
          lookup their name in each pattern in the module.  If the name is not 
          defined in that pattern, then each statement using the name is 
          recompiled.  If the name is defined in the pattern, then the module 
          name cannot be seen in the pattern and nothing needs to be done. 
          The DECL_DEFINED flag is used to determine if the pattern declaration  
          overrides the module declaration.

        o looking up a declaration in a pattern 
             
          If the declaration does not exist in the pattern, it is created as 
          undefined in the pattern.  If the declaration does exist but is 
          undefined, it must be looked for in the module.  If it is defined 
          in the module, that declaration is used, otherwise the pattern  
          level declaration is used. 
 
        o tracking the declarations used by a statement 
 
          The pat_info and mod_info lookup routines are responsible for keeping 
          track of the declarations used by a statement.  Each time one is 
          called it adds the correct DECL to a global list.  If the decl is 
          found at the module level, the DECL at the pattern level is still 
          added to the global list.  This is necessary because use information 
          is kept track of with the pattern specific declaration

          The lookup routine should not be called unless the name being looked 
          up is used by the statement.  For example, it should not be used if 
          the name is being declared by the statement. 
 
        o tracking the declarations declared by a statement 
 
          The declare methods perform the same task for making declarations as  
          lookup() does for using them.  The declaration will be created at 
          the level of the declare() call (pattern or module).  declare() also 
          handles the active_decl and declared information.  It assumes that  
          this statement will be making the declaration if DECL_DEFINED is not 
          currently set.  If DECL_DEFINED is already set, it will add the 
          statement to the declared list (other declarations).  It is still 
          the responsibility of the caller to set DECL_DEFINED correctly.
 
          the declare() methods should not be called unless the caller desires 
          to make the declaration.  If the declaration is not made after making 
          the call, the incremental linkages will be incorrect.

    DECL also provides support for tracking whether or not a declaration was 
    changed when a statement is recompiled.  The primary use for this is labels 
    in patterns.  Pattern statements can be recompiled as the result of a  
    number of other changes (format definitions, pattern header etc).  If the 
    statement still compiles correctly, users of its label (if any) do not 
    have to be recompiled.  The virtual methods get_def(), def_eq() and 
    free_def() support this.  get_def() returns a description of the current 
    declaration and def_eq() compares this description against the new definition. 
    If the definitions are the same, none of the users of the declaration need 
    be recompiled.  Originally, these routines will only be implemented for 
    labels, however, this can be expanded for all declaration types

    The incremental compiler keeps all of the incremental linkages discussed 
    above up to date with each editing operation.  The following activities  
    are the most basic ones.  The DECL related actions that are necessary for 
    each activity are discussed:
    
        o Inserting a statement 
         
            To be inserted, a statement must be parsed (parse()) and used 
            (use()).  All of the incremenal linkages must be created.  During 
            parse(), the various PAT_INFO lookup() routines create a list
            of all of the declarations used by the statement.  Each declaration  
            is examined in turn.  If the declaration uses the set method, and  
            the statement is a vector, the appropriate bit is turned on.   
            Otherwise, the declaration is kept on udlist associated with the  
            statement and the statement is added to the pat_stmtp_list  
            associated with the declaration. 
 
            If the statement is successfully parsed, use() is called.  During 
            use(), the various PAT_INFO declare() routines create a list of 
            all of the declarations made by the statement.  The declare()  
            routines set active_decl and the declared list according to  
            whether or not the statement successfully made the declaration. 
            After use() is complete each declaration is added to the udlist 
            for the statement.  Making declarations is never tracked with the 
            set method. 
 
            Note that parse() never attempts a declaration (calls declare()) and  
            use() never uses a declaration (calls lookup()).

        o Deleting a statement 
 
            When deleting a statement all of its incremental linkages must be 
            removed.  Most of the time this can be done generically, but some 
            statements (such as channel definitions and header statement) require  
            special treatment.  The PAT_DATA method unuse() provides this 
            capability.  The default implementation does nothing, however, 
            individual derivations can implement any required actions. 
 
            After unuse() is called, each declaration made by the statement 
            is examined.  If the statement is the active declaration, and 
            other statements are on the declared list, the first statement 
            on the declared list is recompiled (to provide its definition for 
            the statement).  If there are no other declarations, the declaration 
            is marked as undefined.  In either case, each user of the declaration
            is recompiled.  If the statement is not the active declaration, it 
            simply removed from the declaration list.  Since the declaration 
            did not change, no further recompilation is necessary. 
 
            After all declarations are handled, each declaration used by the 
            statement is examined.  The use_cnt is decremented and the statement 
            is removed from the use list (if the set method is not used).  Note 
            that for vectors, each declaration that appears in the use set 
            must be found.  PAT_INFO provides methods for allocating and  
            searching for use set bit masks.
            
        o Modifying a statement 
 
            While modifying may well be optimized, its essential task is 
            to delete the statement and the insert it.

        o recompiling a statement due to external changes 
 
            When a declaration used by a statement changes, the statement must 
            be recompiled.  If the recompilation changes other declarations, 
            the users of those declarations must also be recompiled.  As noted 
            above, DECL provides some virtual routines (get_def(), def_eq(), and  
            free_def()) that allow the editor to cut off this recompilation 
            chain when the declaration was not actually changed.  This same 
            technique could also be used when modifying a statement.   
 
            Other than the optimization noted above, however, recompiling a 
            statement has the same incremental effect as deleting the statement 
            and then re-inserting it.  This can be optimized as necessary 

            Changing declarations is not the only reason that statements may 
            recompile.  Statements must also be recompile if their scope  
            changes.  The same rules for recompilation apply in this case as 
            well.
            

METHODS 
    USE_INFO() 
 
        Initializes the USE_INFO object to have no users.  The statement list 
        method (rather than the use set) is always used initially to track 
        users

    DECL() 
 
        Initializes the DECL object to be undeclared.

    BOOL defined(); 
 
        Returns YES if the declaration is defined (DECL_DEFINED is turned on 
        in flags) 
 
    BOOL module_tbl() 
 
        Returns YES if the declaration is defined in a module, NO if it 
        defined in a pattern

    VOID defined (BOOL def_flag) 
 
        Sets the defined flag to def_flag.  The defined flag should be set when 
        a statement makes the declaration, and undefined when the active 
        declaration is removed 

    BOOL define (PAT_STMT *s) 
 
        Attempts to define the declaration.  If the declaration is already 
        declared, it adds s to the declared list and returns NO.  If the  
        declaration has not yet been defined, it sets active_decl to s and 
        return YES.  It is the callers responsibility to set DECL_DEFINED 
        if the call returns YES. 
 
    BOOL redefine() 
 
        Attempts to redefine the declaration by recompiling statements on the 
        declared list.  Should be called when the active_decl is removed. 
        All of the statements on the declared list will be tried until there 
        are no more statements or one succeeds in making the declaration.  
 
        redefine() returns YES if the statement was successfully declared, 
        NO otherwise.
 
    BOOL undefine (PAT_STMT *s);
          
        removes the declaration associated with s.  Returns YES if s was the 
        active declaration, NO otherwise.  If s was the active declaration,  
        The DECL_DEFINED flag is turned off and declaration specific method 
        undecl() is called.

    BOOL active (PAT_STMT *s)  
 
        Returns YES if s is the active declaration, NO otherwise 
 
    PAT_STMT *active () 
 
        Returns the statement that is currently making this declaration.  Returns 
        NULL if the declaration is undefined.

    virtual VOID *get_def() 
 
        Returns a definition of the declaration.  The definition contains 
        enough information to completely describe the declaration.  get_def() 
        is implemented by the types derived from DECL 
 
    virtual BOOL def_eq (VOID *def) 
 
        Returns YES if the definition (def) matches the current value of the 
        declaration.  If they match it is not necessary to recompile statements 
        using the declaration (because it did not change) 
 
    virtual VOID free_def (VOID *def) 
 
        frees the definition returned by get_def().  Should be called for  
        very definition allocated by get_def(). 
 
    virtual TEXT *name() 
 
        Returns the name of the declaration (must be implemented by the 
        derivations of decl) 
 
    virtual DECL *find_decl (PAT_INFO *pc_info) 
 
        Returns the declaration (if any) that corresponds to this one in 
        the pattern (or module) specified by pc_info.

    virtual DECL *find_import_decl (PMOD_BUFF *mbuff) 
 
        Returns the declaration (if any) that corresponds to this one in 
        the modules import table (declarations imported from used modules)
        Returns NULL if not found

    virtual TEXT *decl_txt();
 
        Returns a short (one line) textual description of the declaration  
        (implemented by the derivations of decl)

    TEXT *decl_mod_txt() 
 
        Returns the same description as does decl_txt() unless this is a 
        local declaration that is defined at the module level.  In that case 
        it returns the decl_txt() of the module level definition

    virtual VOID undecl() 
         
        undecl performs declaration type specific undeclare operations.  It 
        should be used to free up any resources (such as label table indices) 
        allocated to the declaration

    INT use (PAT_STMT *stmt) 
 
        use() indicates to the declaration that the specified stmt uses the 
        declaration.  If the declaration is using the use set method and 
        stmt is a vector, use() returns the bit of this declaration in the 
        use set.  Otherwise it returns 0. 
 
        If this call of use() exceeds the threshold for converting to a use_set, 
        a new bit will be allocated for this declaration.  If the bit exceeds 
        the current size of the use set, the use set in every vector in the 
        pattern will be grown.  The caller should be careful not to keep a 
        pointer to the use set around this call. 
 
    VOID unuse (PAT_STMT *stmt)  
 
        Deletes stmt from the list of statements using this declaration and 
        decrements the use count by one. 
 
    VOID unuse_bit ()  
 
        unuse that is called when the statement is a vector and the declaration 
        is using the use bit method.  Simply decrements the use count by 1. 
 
    VOID changed_decl();
 
        Called to recompile all the users of the declaration when the declaration
        has changed. 
 
    VOID cross_check();
 
        Checks the contents of the DECL to insure that they are consistent. 
        Specifically is checks the contents of the use_list and declared lists 
        to insure that those statements also reference this declaration.

    TEXT *flag_txt(); 
 
        Returns a textual descrption of the declaration flags.

    VOID dump_otherdecl (STRM &strm) 
 
        dumps out a list of all of the other statements that make the same 
        declaration. 

    INT otherdecl_cnt() 
 
        Returns the number of alternative declarations for this declaration

    PAT_INFO *pat_info() 
 
        Returns the pattern that contains this declaration.

    BOOL psym() 
 
        Returns YES if this decl is a symbol, NO otherwise

    LCOUNT use_count()
    
        Returns use_cnt member

    LCOUNT decl_number()
    
        Returns the number of this decl
        
    VOID  set_num(LCOUNT num)
    
        Sets the decl_num to num
        
    INT    u_bit()
    
        Returns use_bit member

    VOID   set_use_count(LCOUNT num)
    
        Sets use_cnt to num
         
    VOID   set_use_bit(INT num)
                           
        Sets use_bit to num                 

    VOID   set_active(PAT_STMT *s)
    
        Sets active_decl pointer to s 

    PAT_STMT *declarer()

        Returns the address of the statement that made the declaration. 

    VOID unuse_vectors()

        Removes from the use_list, those statements that are vectors.

        
SEE ALSO 
    lman psym 
    lman fmt_decl 
    lman pin_decl 
    lman dsp_func

KEYWORDS 
    decl    - declaration use class 

NOTES 
    It is not at all obvious that USE_INFO needs to be a separate class from 
    DECL.

REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    11-Feb-94   alski   Removed quote chars that cause a problem on the Sun.
    30-Apr-93   alb     added dump(), dump_decl_list()
    25-Apr-93   alb     added unuse_vectors()
    16-Feb-93   alb     added declarer()
    25-Sep-91   EYM     added use_count(), u_bit(), set_num(), decl_number(),
                        set_active() methods and decl_num member
    23-Sep-91   JHP     added psym()
    30-Aug-91   JHP     changed MOD_BUFF to PMOD_BUFF
    30-Jun-91   JHP     Added support for modules
    07-Jun-91   JHP     Completed the comments
    04-Jun-91   JHP     Modified and improved decl description 
                        Added MAX_LIST_CNT 
                        Changed use mask to use_bit, removed decl_use (all uses 
                         are kept on use_list)                         
                        Added define(), redefine(), undefine(), active(), use() 
                         unuse(), unuse_bit(), changed_decl(), cross_check and 
                         flag_txt() methods 
                        Added get_def() def_eq(), free_def(), name(), and e 
                         decl_txt() virtual methods (to be implemented by 
                         derived types
    15-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef DECLHXX 
#define DECLHXX
 
#include <util/ltx_trans_path.h>
#include "include/ll.hxx"
#include "include/list.hxx"
#include "include/kset.hxx"
#include "include/pat_stmtp_list.hxx"
 
class PMOD_BUFF;
class PAT_INFO;
class PAT_BUFF;
class DECLP_LIST;
extern PAT_INFO *pc_info; 

extern "C" {
VOID dump_decl_list(DECLP_LIST &list, STRM &strm = strm_stdout); 
}

const INT MAX_LIST_CNT  = 10;       // maximum number of vectors that will 
                                    // be kept in use_list before switching 
                                    // to the set method         

// 
// The USE_INFO class keeps track of what statements use a symbol.  This is 
// done by either marking each statement that uses the symbol or keeping 
// a list of each statement that uses the symbol.  The list method is used 
// for symbols that are not used often, the set method for symbols that are 
// used often. 
// 
// A separate list is kept for header statements that use a symbol.  This is 
// always a list. 
//
class USE_INFO : public LL_ENTRY
    {
protected:                                    
    LCOUNT          decl_num;           //the number of this declaration 
    LCOUNT          use_cnt;            // number of statements that use this decl
    INT             use_bit;            // bit used to identify decl in vector 
                                        // use sets, 0 if set method not used
    PAT_STMTP_LIST  use_list;           // list of statements that use this  
                                        // declaration.  Not used if the mask 
                                        // method is used.
public:
        USE_INFO() 
                        { use_cnt = 0; use_bit = 0; }
    };

// 
// Declaration class contains information necessary to keep track of inter- 
// statement connects for declarations.  These include all the users of a symbol,
// the active declaration of a symbol, and other declarations for a symbol. 
//
 
// contents of flags field
const WORD DECL_DEFINED = 0x0001;       // symbol is defined 
const WORD DECL_IMPORT  = 0x0002;       // symbol is imported 
const WORD DECL_ = 0x0004;       // symbol is exported  

VOID change_decl_list (DECLP_LIST &dlist);

class DECL : public USE_INFO
    { 
    PAT_INFO        *pinfo;             // pattern information for this decl
    PAT_STMT        *active_decl;       // active declaration 
    PAT_STMTP_LIST  declared;           // all the declarations of this symbol 
//    PAT_STMTP_LIST  mod_decls;          // list of declarations from used 
                                        // modules
    DECL            *mod_decl;          // declaration imported used module (if any)
public:
    WORD            flags;              // Declaration flags (see above)

        DECL (PAT_INFO *pat_info = pc_info) 
                        {  
                        flags = 0;  
                        active_decl = (PAT_STMT *)NULL;  
                        pinfo = pat_info;  
                        mod_decl = (DECL *)NULL; 
                        }
    BOOL            defined() 
                        { return (flags & DECL_DEFINED); } 
    VOID            defined (BOOL def_flag) 
                        {  
                        if (def_flag) 
                            flags |= DECL_DEFINED; 
                        else
                            flags &= ~DECL_DEFINED; 
                        }
    BOOL            imported() 
                        { return (flags & DECL_IMPORT); } 
    VOID            imported (BOOL def_flag) 
                        {  
                        if (def_flag) 
                            flags |= DECL_IMPORT; 
                        else
                            flags &= ~DECL_IMPORT; 
                        }
    BOOL            multiple_imports() 
                        { return (imported() && defined() && (declared.len() > 0)); }
    BOOL            module_tbl();
    BOOL            define (PAT_STMT *s);
    BOOL            redefine();
    BOOL            undefine (PAT_STMT *s);
    BOOL            unexport (PAT_STMT *s);
    BOOL            active (PAT_STMT *s) 
                        { return (s == active_decl); }
    PAT_STMT        *active ()
                        { return (active_decl); }
    virtual VOID    *get_def() 
                        { return (NULL); } 
    virtual BOOL    def_eq (VOID *)
                        { return (NO); } 
    virtual VOID    free_def (VOID *) 
                        { }
    virtual TEXT    *name()
                        { return ((TEXT *) "No Name"); }
    virtual TEXT    *decl_txt();
    virtual VOID    undecl() 
                        { }
    virtual DECL    *find_decl (PAT_INFO *)
                        { return (NULL); }
    virtual DECL    *find_import_decl (PMOD_BUFF *) 
                        { return (NULL); }
    INT             use (PAT_STMT *stmt); 
    VOID            unuse (PAT_STMT *stmt) 
                        { use_list.del_elem (stmt); use_cnt--; } 
    VOID            unuse_bit () 
                        { use_cnt--; }  
    VOID            changed_decl();
    VOID            cross_check();
    TEXT            *flag_txt();
    TEXT            *decl_mod_txt();
    VOID            dump_otherdecl (STRM &strm);
    INT             otherdecl_cnt() 
                        { return (declared.len()); }
    VOID            import_decl (DECL *decl) 
                        { mod_decl = decl; } 
    DECL            *import_decl () 
                        { return (mod_decl); }
    PAT_INFO        *pat_info() 
                        { return (pinfo); }
    INT             import_decl_cnt() 
                        { return (declared.len() + (active_decl ? 1 : 0)); }
    virtual BOOL    psym() 
                        { return (NO); }
    friend class PAT_BUFF; 
    friend VOID change_decl_list (DECLP_LIST &dlist);
    LCOUNT          use_count()
                        {return(use_cnt);}
    LCOUNT          decl_number() 
                        {return(decl_num);}
    VOID            set_num(LCOUNT num)
                        {decl_num = num;}
    INT             u_bit()
                        {return(use_bit);}
    VOID            set_use_count(LCOUNT num)
                        {use_cnt = num;}
    VOID            set_use_bit(INT num)
                        {use_bit = num;}
    VOID            set_active(PAT_STMT *s)
                        {active_decl = s;}
    PAT_STMT       *declarer()
                        { return active_decl;}
    LCOUNT         unuse_vectors();
    VOID           dump(STRM &strm = strm_stdout);
    };
 
// 
// List of declarations 
// 
DEFINE_LIST (DECL *, DECLP_LIST, NULL);

#endif // DECL
