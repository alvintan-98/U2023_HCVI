#ifdef CLASS_DOC 
 
NAME                (psym.hxx)
    PSYM
    PSYM_DATA
    PSYM_CONST
    PSYM_LABEL
 
BASE CLASS 
    DECL

SYNOPSIS 
    PSYM        PSYM_DATA       *val 
 
                    PSYM()
                    PSYM (TEXT *symbol_name) 
                    PSYM (TEXT *symbol_name, PSYM_DATA *sym_val) 
                     ~PSYM() 
                INT             compare (const char *str)          
                TEXT            *name()
                VOID            name (TEXT *symbol_name) 
                TEXT            *decl_txt();
                VOID            undecl();
                DECL            *find_decl (PAT_INFO *pc_info)
                DECL            *find_import_decl (PMOD_BUFF *mbuff)
                VOID            print(STRM &strm, STS &sts)
                VOID            make_cadence_sym (SYMBOL *csym)
                BOOL            cad_export()
                BOOL            psym()
                TEXT           *ascii()
                BOOL            exported()
                VOID            exported(BOOL flag)
                BOOL            is_label()
                BOOL            is_exportable()
                BOOL            used_as_non_label()

    PSYM_DATA       PSYM_DATA (DECL *decl)  
                     ~PSYM_DATA()  
                PSYM_TYPE       psym_type()    
                TEXT            *decl_txt ()
                VOID            make_cadence_sym (SYMBOL *csym)

    PSYM_PNAME      PSYM_PNAME (INT pat_num, DECL *decl) 
                     ~PSYM_PNAME() 
                PSYM_TYPE       psym_type() 
                TEXT            *decl_txt() 
                VOID            make_cadence_sym (symbol *csym) 
                BOOL            cad_export() 
                VOID            print (STRM &strm)

    PSYM_CONST      PSYM_CONST (DECL *decl = NULL)  
                    PSYM_CONST (LCOUNT const val, DECL *decl = NULL)
                    PSYM_CONST (DOUBLE const val, DECL *decl = NULL)
                    PSYM_CONST (KSET const &val, DECL *decl = NULL) 
                    PSYM_CONST (WORD_LIST const &val, 
						DECL *decl = NULL) 
                    PSYM_CONST (const PSYM_CONST &, 
						DECL *decl = NULL);
                     ~PSYM_CONST()  
                PSYM_TYPE       psym_type() 
                DATA_TYPE       type() 
                LCOUNT          &int_val() 
                DOUBLE          &real_val() 
                KSET            &set_val()
                WORD_LIST       &list_val()   
                DOUBLE          real_int_val()                 
                VOID            operator= (const LCOUNT &val)
                VOID            operator= (const DOUBLE &val)
                VOID            operator= (const KSET &val)
                VOID            operator= (const WORD_LIST &val)
                VOID            operator= (const PSYM_CONST &val) 
                BOOL            operator== (const PSYM_CONST &pconst)
                TEXT            *decl_txt (DECL *decl);
                VOID            print (STRM &strm)
                TEXT            *const_txt();
                VOID            make_cadence_sym (SYMBOL *csym)
                BOOL            cad_export()

    PSYM_LABEL      PSYM_LABEL (WORD pat_no, WORD index, 
					LAB_TYPE type,  DECL *decl = NULL) 
                    PSYM_LABEL (WORD pat_no, WORD index, 
					DECL *decl = NULL) 
                    PSYM_LABEL (const PSYM_LABEL &lab, 
					DECL *decl = NULL)  
                     ~PSYM_LABEL();
                TYPECAST        operator WORD() 
                LCOUNT          addr() 
                VOID            addr (LCOUNT laddr) 
                LAB_TYPE        label_type() 
                VOID            label_type (LAB_TYPE type) 
                WORD            lbl_index()
                WORD            pat_no()
                VOID            lbl_index (WORD index)
                PSYM_TYPE       psym_type() 
                TEXT            *decl_txt ();
                BOOL            operator==(const PSYM_LABEL &plabel);
                VOID            make_cadence_sym (SYMBOL *csym)
                BOOL            cad_export()
                LCOUNT          object_file_entry(STRM & obj, STS &sts)


   PSYM_SPG_BLK     PSYM_SPG_BLK (UCODE_DATA *ucd, WORD dim_sz, 
					DECL *decl) 
                    PSYM_SPG_BLK ()
                    PSYM_SPG_BLK (const PSYM_SPG_BLK &blk, 
					DECL *decl = NULL)  
                     ~PSYM_SPG_BLK()
                PSYM_TYPE       psym_type()        
                TEXT            *decl_txt() 
                VOID            make_cadence_sym (symbol *csym) 
                BOOL            cad_export() 
                VOID            print (STRM &strm) 
                WORD            dim_size()
                VOID            dim_size(WORD dval)
                WORD            index()
                VOID            index(WORD ival)
                VOID            inc_use()
                VOID            dec_use()
                LAB_TYPE        label_type() 

   PSYM_SSD_BLK     PSYM_SSD_BLK (WORD pat_no, WORD dim_sz, 
						DECL *decl) 
                    PSYM_SSD_BLK ()
                    PSYM_SSD_BLK (const PSYM_SSD_BLK &blk, 
						DECL *decl = NULL)  
                     ~PSYM_SSD_BLK()
                PSYM_TYPE       psym_type()        
                TEXT            *decl_txt() 
                VOID            make_cadence_sym (symbol *csym) 
                BOOL            cad_export() 
                VOID            print (STRM &strm) 
                WORD            dim_size()
                VOID            dim_size(WORD dval)
                WORD            index()
                VOID            index(WORD ival)
                LAB_TYPE        label_type() 


DESCRIPTION
    The PSYM class is the class for all pattern symbols.  It contains the name 
    of the symbol and a pointer to symbol type specific (PSYM_DATA) data for 
    that symbol. 
 
    PSYM_DATA is also defined in this file.  It is a base type and is not 
    meant to be directly invoked.  Derived types are created for each of the 
    pattern symbols.  These include constants, labels, vms functions etc. 
    Currently, pattern names, spg blocks, constants and labels are defined. 
 
    PSYMs are stored and accessed through a symbol table. (see psym_tbl.hxx) 
    It provides calls to lookup and declare symbols.  There is one symbol
    symbol table for each pattern and one at the module level.  For a 
    complete explanation of how declarations such as symbols are handled 
    with these two tables see include/decl.hxx. 

==============================================================================

PSYM METHODS 

==============================================================================

    PSYM()
 
        Creates an empty symbol (no name and no value) 
 
    PSYM (TEXT *symbol_name) 
 
        Creates a symbol with name symbol_name 
 
    PSYM (TEXT *symbol_name, PSYM_DATA *sym_val) 
 
        Creates a symbol with name symbol_name and value sym_val 
 
    ~PSYM() 
 
        Deletes the symbol name and symbol value 
 
    INT compare (const char *str)          
 
        Returns 0 if str is the same as symbol name, -1 if str is lexically 
        less than symbol name, 1 otherwise.  Used by LL class to lookup 
        PSYM in a linked list (see include/ll.hxx for a more complete 
        explanation) 
 
    TEXT *name()
 
        Returns the name of the symbol 
 
    VOID name (TEXT *symbol_name) 
 
        Sets the symbol name 
 
    TEXT *decl_txt();
 
        returns a short (one line) description of the symbol.

    VOID undecl();
 
        Performs any actions necessary when removing a symbol declaration. 
        Achieves this by deleting the PSYM_DATA val field.  Its destructor 
        must handle the rest.

    DECL *find_decl (PAT_INFO *pc_info) 
 
        Looks for this declaration in the specified pattern (or module).

    DECL *find_import decl (PMOD_BUFF *mbuff) 
 
        Looks for this declaration in the specified modules import table 
        Returns NULL if not found. 

    VOID print(STRM &strm, STS &sts)

        Prints to stream strm the name of the symbol, and depending on the
        the type of the symbol will call val->print [for DSP_PTYPE] or will
        use the decl_txt methods of the PSYM_DATA classes to print the 
        type and value[s].

    VOID make_cadence_sym (SYMBOL *csym)
 
        Creates a cadence symbol that corresponds to the pattern symbol and 
        fills csym with its value. 

    BOOL cad_export()
 
        Returns YES if the symbol should be exported to cadence, NO otherwise. 

    BOOL psym() 
 
        Return YES because it is a pattern symbol. 

    TEXT *ascii()

        Returns the address of a string that describes a declaration.  The
        string is suitable for use with inform.

    BOOL exported()

        Returns whether or not the PSYM_EXPORTED bit is set in the flags word
        of the PSYM.  This flag should be set by DP_EXPORT::use and reset
        by DP_EXPORT::unuse.

    VOID export (BOOL flag)
   
        Sets the PSYM_EXPORTED bit in the flags word if flag is TRUE and resets
        the bit if it is FALSE.

    BOOL    is_label()

        Returns YES if PSYM is of type LABEL_PTYPE, SPG_PTYPE, or SSD_PTYPE

    BOOL    is_exportable()

        Returns YES if PSYM is a label or of type DSP_PTYPE

    BOOL    used_as_non_label()

        Returns YES if PSYM is used by a statement, but not as a label.

==============================================================================

PSYM_DATA METHODS

==============================================================================

    PSYM_DATA (DECL *decl)  
 
        constructor for PSYM_DATA abstract base class.  Fills in the 
	declaration (always a PSYM) that contains this PSYM_DATA.  Should be 
	NULL if this is not going to be contained in a PSYM. 
 
    virtual ~PSYM_DATA()  
 
        destructor for various derivations of PSYM_DATA.  Must perform any 
        actions that should occur when a declaration is removed (such as 
        freeing up any resources allocated to the declaration) 
 
    virtual PSYM_TYPE psym_type()    
 
        returns the type of the PSYM_DATA 
 
    virtual TEXT *decl_txt () 
 
        returns a short (one line) description of the PSYM_DATA and its 
        declaration.  By convention this description always includes the 
        type (constant, label etc), name, value, and DECL flags of the 
        declaration.

    VOID make_cadence_sym (SYMBOL *csym)
 
        Creates a cadence symbol that corresponds to the pattern symbol and 
        fills csym with its value. 

    BOOL cad_export()
 
        Returns YES if the symbol should exported to Cadence, NO otherwise


==============================================================================

PSYM_CONST METHODS 

==============================================================================

    PSYM_CONST (DECL *decl = NULL)  
 
        Creates an unitialized constant 
 
    PSYM_CONST (LCOUNT const val, DECL *decl = NULL)  
    PSYM_CONST (DOUBLE const val, DECL *decl = NULL) 
    PSYM_CONST (KSET const &val, DECL *decl = NULL) 
    PSYM_CONST (WORD_LIST const &val, DECL *decl = NULL) 
 
        Creates a constant of the specified type and initial value.  Decl 
        should be specified if the constant is to be part of a declaration
 
    PSYM_CONST (const PSYM_CONST &val, DECL *decl = NULL);
 
        Creates a constant with the same value as val.  Decl should be 
	specified if the constant is going to be part of a declaration
 
    ~PSYM_CONST() 
 
        Removes the constant and releases any global resources held by it 

    PSYM_TYPE psym_type() 
 
        Returns the type of this symbol (constant) 
 
    DATA_TYPE type() 

        Returns the type of tthe constant (integer, real, set, etc) 

    LCOUNT    &int_val(STS &sts) 
    DOUBLE    &real_val(STS &sts) 
    KSET      &set_val(STS &sts)
    WORD_LIST &list_val(STS &sts)                    

        Returns a reference to the specified value of the constant. Returns with 
        sts argument set if incorrect access is attempted, e.g., if a FLOAT
        constant is being accessed as if it were of integer type.
    
    DOUBLE real_int_val(STS &sts)

        Returns the value of the constant as a double.  Valid constant types
        are integer or real.  If the constant is an integer, it is converted
        to a double. Any other type of access returns with an error in sts.
     
    VOID operator=(const LCOUNT &val)
    VOID operator=(const DOUBLE &val)
    VOID operator=(const KSET &val)
    VOID operator=(const WORD_LIST &val)
    VOID operator= (const PSYM_CONST &val) 
 
       Allows the constant to be set equal to the specified value.  

    BOOL operator==(const PSYM_CONST &pconst)
    
        Allows two constants to be compared

    TEXT *decl_txt (DECL *decl)
 
        Returns a short (one line) description of the constant.  This includes 
        the name of the constant, the value of the constant and the declaration 
        flags. 
                                       
    VOID print(STRM &strm)

        Prints to stream strm the value of a constant 

    TEXT *const_txt() 
 
        Returns the value of the constant as a string.  Does not include the 
        name of the constant or the declaration flags

    VOID make_cadence_sym (SYMBOL *csym)
 
        Creates a cadence symbol that corresponds to the constant and 
        fills csym with its value. 

    BOOL cad_export()
 
        Always returns YES (because all constants should be exported to cadence) 


==============================================================================

PSYM_LABEL METHODS 

==============================================================================

    PSYM_LABEL (WORD pat_no, WORD index, LAB_TYPE type, 
				DECL *decl = NULL) 
 
        Creates a label with the specified pattern number, index, type, and 
        declaration.  Decl should be specified if the label is going to be part 
        of a declaration 
 
    PSYM_LABEL (WORD pat_no, WORD index, DECL *decl = NULL) 
 
        Creates a label with the specified pattern number and index.  Decl  
        should be specified if the label is going to be part of a declaration 
 
    PSYM_LABEL (const PSYM_LABEL &lab, DECL *decl = NULL)  
 
        Creates a label from the specified label.  Decl should be specified if 
        the label is going to be part of a declaration.

    ~PSYM_LABEL();
 
        Frees up the index (if any) in the label table 
 
    TYPECAST operator WORD() 
 
        Converts the label to a word (index) 
 
    LCOUNT addr() 
 
        Returns the relative address of the label from the top of the pattern. 
        only valid after it is set during pattern loads 
 
    VOID addr (LCOUNT laddr) 
 
        Sets the relative address of the label from the top of the pattern.

    LAB_TYPE label_type() 
 
        Returns the type of the label (normal or cycle count) 
 
    VOID label_type (LAB_TYPE type) 
 
        Sets the type of the label 
 
    WORD lbl_index()
 
        Returns the index of this label into the label table 
 
    VOID lbl_index (WORD index)
 
        Sets the index into the label table 
 
    WORD pat_no() 
 
        Returns the pattern number of this label 

    PSYM_TYPE psym_type() 
 
        Returns the type of the symbol (label) 
 
    TEXT *decl_txt()
 
        Returns a short (one line) description of the label.  This includes 
        the name of the label, the index of the label, the type of the 
        label and the declaration flags

    BOOL operator==(const PSYM_LABEL &plabel)
    
        Allows two labels to be compared

    VOID make_cadence_sym (SYMBOL *csym)
 
        Creates a cadence symbol that corresponds to the label and 
        fills csym with its value. 

    BOOL cad_export()
 
        Always returns YES (because all labels should be exported to Cadence) 

    LCOUNT object_file_entry(STRM & obj, STS &sts)

        Writes label entry into stream file 'obj'.


==============================================================================
 
PSYM_PNAME Methods: 

==============================================================================


    PSYM_PNAME (INT pat_num, DECL *decl)  
 
        Creates a pattern name symbol with the specified pattern number.  Decl  
        should be specified if the label is going to be part of a declaration. 
 
    ~PSYM_PNAME()  
 
        Frees up everything associated with PSYM_PNAME 
 
    PSYM_TYPE psym_type()  
 
        Return the pattern symbol type (PAT_PTYPE) 
 
    TEXT *decl_txt()  
 
        Returns a short (one line) description of the pattern symbol 
 
    VOID make_cadence_sym (symbol *csym)  
 
        Creates a cadence symbol that corresponds to the pattern name and fills 
        in csym with its value. 
 
    BOOL cad_export()  
 
        Returns YES because pattern symbols should be exported to cadence 
 
    VOID print (STRM &strm) 
 
        Prints information about the pattern symbol to the specified strm


==============================================================================

   PSYM_SPG_BLK methods:

==============================================================================

        PSYM_SPG_BLK (UCODE_DATA *ucd, WORD dim_sz, DECL *decl) 

        Creates a psym_spg_block, ucd identifies the type and number of SPG
        (see hdr_data.hxx), and dim_size contains the size of the block.  
	Decl should be specified if the label is going to be part of a 
	declaration. 


        PSYM_SPG_BLK ()

        Creates an empty psym_spg_blk with all members set to 0.


        PSYM_SPG_BLK (const PSYM_SPG_BLK &blk, DECL *decl = NULL)  

        This is the copy constructor required to export the SPG symbol to 
	Cadence.  It copies all data, and replicates the UCODE_DATA class to 
	point to.


         ~PSYM_SPG_BLK()

        Frees up the memory for this class, and the UCODE_DATA pointed to 
	by it.

    PSYM_TYPE       psym_type()        

        Returns the type of symbol (SPG_PTYPE).


    TEXT            *decl_txt() 

        Returns a short (one line) description of the block symbol.  
	This includes the name of the block symbol, the index of the output 
	block, the type of the block and its size.


    VOID            make_cadence_sym (symbol *csym) 

        Creates a cadence symbol that corresponds to the output block and 
            fills csym with its value. 

    BOOL            cad_export() 

        Currently always returns YES


    VOID            print (STRM &strm) 

        Prints information about the spg output block to the specified strm
                                               

    WORD            dim_size()

        Returns the declared size of the output block

    VOID            dim_size(WORD dval)

        Sets the size of the output block

    WORD            index()

        Returns the output block number.

    VOID            index(WORD ival)

       Sets the output block number.

    VOID            inc_use()

       Using the info in the UCODE_DATA class it calls the PAT_INFO method
            inc_spg[s/r]_use.  (See pat_info.hxx)

    VOID            dec_use()

       Using the info in the UCODE_DATA class it calls the PAT_INFO method
            inc_spg[s/r]_use.  (See pat_info.hxx)

    LAB_TYPE        label_type() 

        Returns the type of label (SPGS_LTYPE or SPGR_LTYPE)

    WORD        dev_no()

        Returns the SPG device number

==============================================================================

   PSYM_SSD_BLK methods:

==============================================================================

        PSYM_SSD_BLK (WORD pat_no, WORD dim_sz, DECL *decl) 

        Creates a psym_ssd_block, pat_num identifies the pattern associated
        with the block, and dim_size contains the size of the block.  Decl  
        should be specified if the label is going to be part of a declaration. 


        PSYM_SSD_BLK ()

        Creates an empty psym_ssd_blk with all members set to 0.


        PSYM_SSD_BLK (const PSYM_SSD_BLK &blk, DECL *decl = NULL)  

        This is the copy constructor required to export the SSD symbol to 
	Cadence.  It copies all data, and replicates the UCODE_DATA class to 
	point to.


         ~PSYM_SSD_BLK()

        Frees up the memory for this class.


    PSYM_TYPE       psym_type()        

        Returns the type of symbol (SSD_PTYPE).


    TEXT            *decl_txt() 

        Returns a short (one line) description of the block symbol.  
	This includes the name of the block symbol, the index of the 
	output block, the type of the block and its size.


    VOID            make_cadence_sym (symbol *csym) 

        Creates a cadence symbol that corresponds to the output block and 
        fills csym with its value. 

    BOOL            cad_export() 

        Currently always returns YES


    VOID            print (STRM &strm) 

        Prints information about the ssd output block to the specified strm
                                               

    WORD            dim_size()

        Returns the declared size of the output block

    VOID            dim_size(WORD dval)

        Sets the size of the output block

    WORD            index()

        Returns the output block number.

    VOID            index(WORD ival)

       Sets the output block number.

    VOID            inc_use()

       Using the info in the UCODE_DATA class it calls the PAT_INFO method
            inc_ssd[s/r]_use.  (See pat_info.hxx)

    VOID            dec_use()

       Using the info in the UCODE_DATA class it calls the PAT_INFO method
            inc_ssd[s/r]_use.  (See pat_info.hxx)

    LAB_TYPE        label_type() 

        Returns the type of label (SSDS_LTYPE or SSDR_LTYPE)

    WORD        dev_no()

        Returns the SSD device number


SEE ALSO 
    lman decl 
    lman psym_tbl

KEYWORDS 
    psym        - pattern symbol constant label dsp 
    spg         - Serial Pattern Generator

NOTES 
    This class still needs definitions for VMS functions and output blocks

REVISION HISTORY 

  98-06-30      jhj     SPR 10800:
                          class PSYM:
                            Added used_as_non_label() method to check if a
                            symbol is used as a non-label type.
  98-06-23      jhj     SPR 10216:
                          class PSYM:
                            Removed checking for DSP_PTYPE in is_label() method
                            to prevent labels from having the same name as dsp
                            functions/blocks.
                            Added is_exportable() method to serve original
                            function of is_label() method.
  96-09-17      tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
  95-11-28  jfs Changed the argument lists on int_val, real_val, list_val and set_val
                to accept a STS &argument so errors in type access can be reported as
                compilation errors instead of calling crash().
  11-May-94	bsa	Fixed some indenting problems.  Changed some of the
			comments to C++ style.  Changed some assignments
			that were X=NULL to X=0 because X was an integer.
			Since NULL on the Sun is defined to be (void *) this
			was causing the compiler to complain.
  03-30-94	alski	Removed include of decl.hxx since it appears to 
			not be needed. Added ALIGN_WORD to structs.
  03-22-94	alb	repl to fix time stamp
  03-15-94	alb	added support for private constants in psym_data
  02-11-94	alski	Removed quote chars that cause problems on the Sun.
  02-04-94	Ken	Added ssd commented out spg
  12-21-93	alski	Made the exported() member return a value in all cases.
  11-4-93	alb	Added PSYM_CONST casting constructors
  06-17-93	Ken	Added SSD_PTYPE to is_label method 
  05-12-93	Ken	Added is_label method to PSYM class
  03-26-93	Ken	Added exported methods to PSYM class
  1-12-93	Alb	Added ascii()
  12-11-92	Ken	Added dev_no() to PSYM_SPG_BLK class
  02-11-92	Ken	Updated & corrected the documentation
  01-24-92	Ken	Added support for spg block labels
  12-16-91	JHP	Changed F_STRM to STRM
  10-29-91	JHP	Added pattern name symbol (PAT_PNAME) class
  09-23-91	JHP	Added make_cadence_sym(), cad_export(), and psym()
  09-08-91	EYM	Made it possible this file to be included
			into C and C++ code.  Created LBL_OBJ_ENTRY structure
			and included it into PSYM_LABEL.
			Added PSYM_LABEL::object_file_entry() & 
			virtual PSYM_DATA::object_file_entry().
  30-Aug-91	JHP	changed MOD_BUFF to PMOD_BUFF
  17-Jul-91	JHP	Added PSYM_CONST::const_txt() and 
			PSYM::find_import_decl() methods
  09-Jul-91	EYM	Added operator==(const PSYM_LABEL &plabel)
  01-Jul-91	EYM	Added operator==(const PSYM_CONST &pconst)
  30-Jun-91	JHP	Added support for modules
  19-Jun-91	EYM	Added operator=(PSYM_CONST &, PSYM_CONST &) to 
			PSYM_CONST calss
  16-Jun-91	EYM	Added print method to PSYM_CONST class
  11-Jun-91	Ken	Added print method to PSYM class
  09-Jun-91	JHP	Completed class documentation
  06-Jun-91	EYM	Added method real_int_val() to PSYM_CONST class
			returning both int_data or real_data as DOUBLE
  04-Jun-91	JHP	Added constructor, virtual destructor, psym_typ(), and 
			decl_txt() to abstract base class PSYM_DATA
			Changed PSYM destructor to delete the PSYM_DATA field 
			Added copy constructor to PSYM_CONST 
			Added destructor to PSYM_LABEL (to free up label index)
  15-May-91	EYM	Added PSYM_DSP symbol of type DSP_PTYPE for dsp 
			codes macros
  30-Apr-91	Ken	Added label_index set & retrieve methods to PSYM_LABEL
  26-Apr-91	JHP	Fixed constructor for PSYM_CONST, removed C++ warnings
  07-Apr-91	EYM	Added operators  operator= 
  28-Mar-91	EYM	Added PSYM_CONST() constructor
  25-Jan-91	JHP	Created

Copyright 1990-1994, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef PSYMHXX 
#define PSYMHXX
                      
/*                        */
/* various label types    */
/*                        */
enum LAB_TYPE { 
    NO_LTYPE = 0,           
    CPM_LTYPE,             /* labels value is cpm vector address */
    DPM_LTYPE,             /* labels value is dpm vector address */
    CYCLE_LTYPE,           /* labels value is cycle count from pattern start  */
                           /* valid only in DPM patterns */

/*------  Labels beyond this point may NOT be referenced in a pattern or  */
/*        else the expression routines in the pattern manager will break! */

    SPGS_LTYPE,            /* spgs output block name  */
    SPGR_LTYPE,            /* spgr output block name */
    SSD_LTYPE              /* ssd learn block name  */
    };



typedef struct lbl_obj_entry
    {
    enum LAB_TYPE    lab_type ALIGN_WORD; /* type of label (see enum above) */
    WORD	  label_index ALIGN_WORD; /* index that identifies the */
					  /* label in label expressions*/
    LCOUNT         label_addr ALIGN_WORD; /* relative offset of label from */
					  /* pattern start.*/
                                          /* filled in when pattern is loaded.*/
					  /* TC will determine absolute */
					  /* address of this value */
    WORD        pat_num ALIGN_WORD;       /* pattern number of this label*/
    } LBL_OBJ_ENTRY;



#if defined (_LTX_CXX) && !defined (_TC_PMGR)

#include <util/ltx_trans_path.h>
#include <string.h> 

#include "include/list.hxx"
#include "include/kset.hxx"
#include "include/hdr_data.hxx"
 
#ifndef TYPECAST
#define TYPECAST 
#endif 

class DECL;
class PMOD_BUFF;
class PAT_BUFF;
class SYMBOL;

//==========================================================================
// GENERIC PATTERN SYMBOL FLAG DEFINITIONS
//==========================================================================

const WORD     PSYM_EXPORTED   = 0x0001;     // Set by DP_EXPORT::use to indicate 
                                             //   that the symbol has been exported
                                             //   to Cadence. 
const WORD     PSYM_static    = 0x0002;     // private symbol (for constants)
// 
//  The various types of pattern symbols.  Other types will be added as  
//  necessary.  Formats are not symbols because they do not share the same 
//  name space 
//
enum PSYM_TYPE 
    { 
    CONST_PTYPE = 1,                    // constant symbol 
    LABEL_PTYPE,                        // pattern label 
    DSP_PTYPE,                          // dsp macro definition
    PAT_PTYPE,                          // pattern name
#ifdef SPG_IMPLEMENTED
    SPG_PTYPE,                          // spg block name
#endif
    SSD_PTYPE                           // SSD learn block 
    }; 

// Base class for type specific symbol data
class PSYM_DATA {  
protected: 
    DECL    *decl;
    WORD     sym_flags     ;    // generic pattern symbol flags
                                // PSYM_EXPORTED 
public:
    PSYM_DATA (DECL *decl_arg)  
                    { decl = decl_arg; sym_flags = 0;}
    virtual ~PSYM_DATA() {}
    virtual PSYM_TYPE psym_type() = 0;    
    virtual TEXT *decl_txt () = 0;
    virtual VOID make_cadence_sym (SYMBOL *csym) = 0;
    virtual BOOL cad_export() 
                { return (NO); }
    BOOL    exported()
                {return ((sym_flags & PSYM_EXPORTED) != 0); }
    VOID    exported (BOOL ex)
                {
                if (ex)
                    sym_flags = sym_flags | PSYM_EXPORTED;
                else   
                    sym_flags = sym_flags & (~PSYM_EXPORTED);
                }
    BOOL    psym_private()
             {   return ((sym_flags & PSYM_static) != 0); }
    VOID    psym_private (BOOL priv)
                {
                if (priv)
                    sym_flags = sym_flags | PSYM_static;
                else
                    sym_flags = sym_flags & (~PSYM_static); 
                }
   
    TEXT    *name()
            { return (decl->name()); }
    };

// 
//  SSD Block Class 
// 
//      This class contains information about SSD blocks.  SSD block names are
//      defined in a pattern and used in Cadence instructions.

class PSYM_SSD_BLK : public PSYM_DATA 
    { 
    UCODE_DATA      *ucode_data;    // Pointer to ucode_data structure which contains
                                    //  the type of pin, and the pin number.
    WORD     dim;                   // block dimension
    WORD     b_idx;                 // block index
public:
    WORD        pat_num;            // pattern number of this label               

    PSYM_SSD_BLK (WORD pat_no = 0, WORD dim_sz = 0, DECL *decl = 0) 
                    : PSYM_DATA (decl)
                    { 
                    dim = dim_sz;
                    pat_num = pat_no;
                    } 
    PSYM_SSD_BLK ()
                    : PSYM_DATA (decl)
                    { 
                    ucode_data = (UCODE_DATA *)NULL;
                    dim = 0;
                    b_idx = 0;
                    pat_num = 0;
                    } 

    PSYM_SSD_BLK (const PSYM_SSD_BLK &blk, DECL *decl = NULL)  
                    : PSYM_DATA (decl)
                    {  
                    ucode_data = (UCODE_DATA *)NULL;
                    dim     = blk.dim; 
                    b_idx   = blk.b_idx; 
                    pat_num = blk.pat_num;
                    }

    PSYM_TYPE   psym_type()        
                    { return (SSD_PTYPE); }
    TEXT        *decl_txt(); 
    VOID        make_cadence_sym (SYMBOL *csym); 
    BOOL        cad_export() 
                    { return (YES); } 
    VOID        print (STRM &strm) 
                    { strm.printf ("%s", decl_txt()); }    
    WORD        dim_size()
                    {return dim;}
    VOID        dim_size(WORD dval)
                    {dim = dval;}
    WORD        index()
                    {return b_idx;}
    VOID        index(WORD ival)
                    {b_idx = ival;}
    LAB_TYPE    label_type() 
                    { 
                    return (SSD_LTYPE);
                    } 
    }; 
// 
//  Pattern Symbol Class 
// 
//      This class contains all of the declaration information and the name 
//      of the symbol.  It also contains a pointer to the symbol type specific 
//      data (PSYM_DATA *).  The symbol table routines don't use that data 
//      at all. 
//
class PSYM : public DECL 
    { 
    TEXT        *sym_name;      // symbol name 
public: 
    PSYM_DATA   *val;           // value of the symbol  
   
  //constructors and destructors
    PSYM()  
                    { sym_name = (TEXT *)NULL; val = (PSYM_DATA *)NULL;} 
    PSYM (TEXT *symbol_name) 
                    {  
                    name (symbol_name);
                    val = (PSYM_DATA *)NULL; 
                    }
    PSYM (TEXT *symbol_name, PSYM_DATA *sym_val) 
                    {
                    name (symbol_name);
                    val = sym_val; 
                    }
     ~PSYM() 
                    { if (sym_name) delete [] (sym_name); delete (val); }

    BOOL    exported()
                {
				return (defined () && val->exported ());
                }
    VOID    exported (BOOL ex)
                {
                if (defined())
                    val->exported(ex);
                }   


  //compare routines (defined in LL_ENTRY)
    INT     compare (const char *str)         { return (strcmp(str, name())); } 
    INT     compare (INT)               { return (-1); }   // not supported
    INT     compare (const LL_ENTRY *)  { return (-1); }   // not supported

  // to get rid of WS6 warning
    INT     compare (VOID *value, WORD num)  {return LL_ENTRY::compare(value, num);}
 
  //symbol name routines
    TEXT    *name()
                { return (sym_name); } 
    VOID    name (TEXT *symbol_name) 
                {
                sym_name = new TEXT[strlen (symbol_name) + 1];
                strcpy (sym_name, symbol_name); 
                }
    TEXT    *decl_txt();
 
    VOID    undecl();

    DECL    *find_decl (PAT_INFO *pc_info);
    DECL    *find_import_decl (PMOD_BUFF *mbuff);
    VOID    print(STRM &strm, STS &sts);
    VOID    make_cadence_sym (SYMBOL *csym);
    BOOL    is_label()
                {
                if ((val->psym_type() == LABEL_PTYPE) ||
#ifdef SPG_IMPLEMENTED
                (val->psym_type() == SPG_PTYPE)   ||
#endif
                (val->psym_type() == SSD_PTYPE) )
                    return (YES);
                else   
                    return (NO);
                }   
    BOOL    is_exportable()
                { return (is_label() || (val->psym_type() == DSP_PTYPE)); }
    BOOL    used_as_non_label();
    BOOL    cad_export() 
                { return (val ? val->cad_export() : NO); }
    BOOL    psym() 
                { return (YES); }
    TEXT *ascii(); 

    };

DEFINE_LL (PSYM);

// 
//  Possible data types
// 
enum DATA_TYPE 
    { 
    NO_TYPE = 0,                 
    INT_TYPE,                   // signed 4 byte integers 
    REAL_TYPE,                  // floating point (8 bytes)
    SET_TYPE,                   // bit sets (up to 32K bits)
    LIST_TYPE                   // lists of WORDs (up to 32K elements) 
    }; 

// 
//  Constant Class 
//  
//      This class contains all of the constant specific symbol data.  Only  
//      integer, set, and list constants are supported.  We don't use a union 
//      because WORD_LIST and SET both have constructors and we can't put those 
//      in a union.  If space is an issue we can do something else later
//
 
class PSYM_CONST : public PSYM_DATA 
    { 
    DATA_TYPE   con_type;       // constant type (see definition above)
    LCOUNT      int_data;       // value of an integer 
    DOUBLE      real_data;      // value of a real
    KSET        set_data;       // bit set 
    WORD_LIST   list_data;      // list of word values 

    private:
    // Type name converter routine - keep in synch with enum above!
    const TEXT *con_type_name ()
                    {
                    if      (con_type == INT_TYPE)  return "Integer";
                    else if (con_type == REAL_TYPE) return "Real";
                    else if (con_type == SET_TYPE)  return "Set";
                    else if (con_type == LIST_TYPE) return "List";
                    else                            return "Unknown";
                    }
    

public: 
                                                             
    PSYM_CONST (DECL *decl = NULL) : PSYM_DATA (decl), set_data (0),  
                                                 list_data()
                    {  
                    con_type = NO_TYPE;  
                    int_data  = 0;  
                    real_data = 0;
                    } 

    PSYM_CONST (LCOUNT const val, DECL *decl = NULL) : PSYM_DATA (decl)
                    { con_type = INT_TYPE; int_data = val; } 
    PSYM_CONST (DOUBLE const val, DECL *decl = NULL) : PSYM_DATA (decl) 
                    { con_type = REAL_TYPE; real_data = val; } 

    // casting constructors to implement casting operators: 'word', etc.
    PSYM_CONST (WORD const val, DECL *decl = NULL) : PSYM_DATA (decl)
                    { con_type = INT_TYPE; int_data = val; } 
    PSYM_CONST (LWORD const val, DECL *decl = NULL) : PSYM_DATA (decl)
                    { con_type = INT_TYPE; int_data = val; } 
    PSYM_CONST (COUNT const val, DECL *decl = NULL) : PSYM_DATA (decl)
                    { con_type = INT_TYPE; int_data = val; } 
    PSYM_CONST (FLOAT const val, DECL *decl = NULL) : PSYM_DATA (decl)
                    { con_type = REAL_TYPE; real_data = val; } 

    PSYM_CONST (KSET const &val, DECL *decl = NULL) : PSYM_DATA (decl) 
                    { con_type = SET_TYPE; set_data = val; } 
    PSYM_CONST (WORD_LIST const &val, DECL *decl = NULL) : PSYM_DATA (decl) 
                    { con_type = LIST_TYPE; list_data = val; } 
    PSYM_CONST (const PSYM_CONST &, DECL *decl = NULL);
     ~PSYM_CONST() {}
    PSYM_TYPE   psym_type() 
                    { return (CONST_PTYPE); }
    DATA_TYPE   type() 
                    { return (con_type); } 
    LCOUNT      &int_val(STS &sts) 
                    {  
                    if (con_type != INT_TYPE)
                        sts.error (STS_ERROR, "%s constant accessed as integer", 
                                   con_type_name());
                    return (int_data); 
                    } 
    DOUBLE      &real_val(STS &sts) 
                    {  
                    if (con_type != REAL_TYPE)  
                        sts.error (STS_ERROR, "%s constant accessed as real", 
                                   con_type_name());
                    return (real_data); 
                    } 
    KSET        &set_val(STS &sts)
                    {  
                    if (con_type != SET_TYPE)  
                        sts.error (STS_ERROR, "%s constant accessed as set", 
                                   con_type_name());
                    return (set_data); 
                    } 
    WORD_LIST   &list_val(STS &sts)                    
                    {  
                    if (con_type != LIST_TYPE)  
                        sts.error (STS_ERROR, "%s constant accessed as list", 
                                   con_type_name());
                    return (list_data); 
                    } 
    DOUBLE      real_int_val(STS &sts);

    VOID        operator=(const LCOUNT &val)
                    {                   
                    con_type = INT_TYPE;
                    int_data = val;
                    }
    VOID        operator=(const DOUBLE &val)
                    {
                    con_type = REAL_TYPE;
                    real_data = val;
                    }
    VOID        operator=(const KSET &val)
                    {
                    con_type = SET_TYPE;
                    set_data.operator=(val);
                    }
                    
    VOID        operator=(const WORD_LIST &val)
                    {            
                    con_type = LIST_TYPE;
                    list_data.operator=(val);
                    }

    BOOL        operator==(const PSYM_CONST &pconst);
    VOID        operator=(const PSYM_CONST &val);
    TEXT        *decl_txt ();
    VOID         print(STRM &strm);
    TEXT        *const_txt();
    VOID        make_cadence_sym (SYMBOL *csym);
    BOOL        cad_export()
                    { return (YES); }
    };


// 
//  Label Class 
//
//      This class contains information about labels.  The vector that declares 
//      the label is kept in the DECL part of the symbol.
// 
class PSYM_LABEL : public PSYM_DATA , public LBL_OBJ_ENTRY
    { 
public: 
    PSYM_LABEL (WORD pat_no, WORD index, LAB_TYPE type,  
                            DECL *decl = NULL) : PSYM_DATA (decl)
                    { pat_num = pat_no, label_index = index; label_addr = 0; lab_type = type; }
    PSYM_LABEL (WORD pat_no, WORD index, DECL *decl = NULL)  
                    : PSYM_DATA (decl)
                    { pat_num = pat_no, label_index = index; label_addr = 0; lab_type = NO_LTYPE; } 
    PSYM_LABEL (const PSYM_LABEL &lab, DECL *decl = NULL)  
                    : PSYM_DATA (decl)
                    {  
                    pat_num     = lab.pat_num; 
                    label_addr  = lab.label_addr; 
                    label_index = lab.label_index; 
                    lab_type    = lab.lab_type;
                    }
     ~PSYM_LABEL();
    TYPECAST    operator WORD() 
                    { return (label_index); }
    LCOUNT      addr() 
                    { return (label_addr); } 
    VOID        addr (LCOUNT laddr) 
                    { label_addr = laddr; } 
    LAB_TYPE    label_type() 
                    { return (lab_type); } 
    VOID        label_type (LAB_TYPE type) 
                    { lab_type = type; }
    WORD        lbl_index()
                    { return (label_index);}
    WORD        pat_no() 
                    { return (pat_num); }
    VOID        lbl_index (WORD index)
                    { label_index = index; }
    PSYM_TYPE   psym_type() 
                    { return (LABEL_PTYPE); }
    TEXT        *decl_txt ();
    BOOL        operator==(const PSYM_LABEL &plabel);
    VOID        make_cadence_sym (SYMBOL *csym);
    BOOL        cad_export()
                    { return (YES); }
    LCOUNT      object_file_entry(STRM & obj, STS &sts);
    };            

// 
//  Pattern Class 
// 
//      This class contains information about pattern names.  Pattern names 
//      are exported as symbols to cadence so that the load statement can access 
//      the pattern by name.  

class PSYM_PNAME : public PSYM_DATA 
    { 
    INT     pnum;           // pattern number
public:
    PSYM_PNAME (INT pat_num, DECL *decl) 
                    : PSYM_DATA (decl)
                    { pnum = pat_num; } 
    ~PSYM_PNAME() 
                    { } 
    PSYM_TYPE   psym_type()        
                    { return (PAT_PTYPE); }
    TEXT        *decl_txt(); 
    VOID        make_cadence_sym (SYMBOL *csym); 
    BOOL        cad_export() 
                    { return (YES); } 
    VOID        print (STRM &strm) 
                    { strm.printf ("%s", decl_txt()); }    
    }; 

#ifdef SPG_IMPLEMENTED
// 
//  SPG Block Class 
// 
//      This class contains information about SPG blocks.  SPG block names are
//      used both in a pattern [PXD] and in Cadence instructions.

class PSYM_SPG_BLK : public PSYM_DATA 
    { 
    UCODE_DATA      *ucode_data;    // Pointer to ucode_data structure which contains
                                    //  the type of pin, and the pin number.
    WORD     dim;                   // block dimension
    WORD     b_idx;                 // block index
public:
    PSYM_SPG_BLK (UCODE_DATA *ucd = 0, WORD dim_sz = 0, DECL *decl = 0) 
                    : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    dim = dim_sz;
                    } 
    PSYM_SPG_BLK ()
                    : PSYM_DATA (decl)
                    { 
                    ucode_data = NULL;
                    dim = NULL;
                    b_idx = NULL;
                    } 

    PSYM_SPG_BLK (const PSYM_SPG_BLK &blk, DECL *decl = NULL)  
                    : PSYM_DATA (decl)
                    {  
                    //make new copies of everything deleted in the destructor
                    if (blk.ucode_data)
                        ucode_data = new UCODE_DATA (*blk.ucode_data); 
                    else 
                        ucode_data = NULL;
                    dim     = blk.dim; 
                    b_idx   = blk.b_idx; 
                    }

    ~PSYM_SPG_BLK() 
                    { 
                    if (ucode_data)
                        delete ucode_data;
                    }
    PSYM_TYPE   psym_type()        
                    { return (SPG_PTYPE); }
    TEXT        *decl_txt(); 
    VOID        make_cadence_sym (SYMBOL *csym); 
    BOOL        cad_export() 
                    { return (YES); } 
    VOID        print (STRM &strm) 
                    { strm.printf ("%s", decl_txt()); }    
    WORD        dim_size()
                    {return dim;}
    VOID        dim_size(WORD dval)
                    {dim = dval;}
    WORD        index()
                    {return b_idx;}
    VOID        index(WORD ival)
                    {b_idx = ival;}
    VOID        inc_use();
    VOID        dec_use();
    WORD        dev_no()
                    {
                    return (ucode_data->dev_num);
                    }
    LAB_TYPE    label_type() 
                    { 
                    if (ucode_data->ucode == SPGS_UCODE_TYP)
                        return (SPGS_LTYPE);
                    else
                        return (SPGR_LTYPE);
                    } 
    }; 
#endif

extern const char *psym_type_txt (PSYM_TYPE typ);

#endif /* _LTX_CXX */
#endif /* PSYM */
