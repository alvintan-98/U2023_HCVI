#ifdef CLASS_DOC 
 
NAME
    PAT_INFO        - global pattern information (pat_info.hxx)
 
BASE CLASS 
    LL_ENTRY

SYNOPSIS 
    PAT_INFO        PAT_INFO (BOOL debug = NO)
                INT             dpm_data_a_offset()      
                INT             dpm_data_b_offset()      
                INT             dpm_offset_use()         
                INT             cpm_data_a_offset()      
                INT             cpm_data_b_offset()      
                INT             cpm_offset_use()         
                INT             vms20_offset (INT vms20) 
                INT             vms8_offset (INT vms8) 
                INT             spgs_offset (INT spgs) 
                INT             spgr_offset (INT spgr) 
                INT             cpm_use_size() 
                PIN_DATA_LL     *cpm_pin_def()        
                PIN_DATA_LL     *dpm_pin_def()        
                UCODE_DATA_LL   *ucode_def()         
                DSP_FUNC_TBL    *get_dsp_table()     
                WCM             *get_wcm_table()
                WORD            get_num_pins()      
                WORD            get_num_cols()      
                INT             get_pin_data_size()     
                INT             cpm_data_size()     
                INT             dpm_data_size()     
                VOID            define_hdr (PAT_HDR &pat_hdr, STS &sts)
                VOID            undefine_hdr()
                DECL            *lookup_hdr() 
                BOOL            hdr_defined ();
                VOID            no_header (BOOL hdr)   
                DECL            *lookup_ssd_rate() 
                DECL            *declare_ssd_rate() 
                DECL            *declare_hdr() 
                DECL            *declare_pname()
                BOOL            declare_pname_ok()
                DECL            *find_pname()
                DECL            *declare_dsp_lib (TEXT *pathname, STS &sts)
                VOID            inc_20iblk_use(WORD vms_no, WORD block_no)
                VOID            dec_20iblk_use(WORD vms_no, WORD block_no)
                VOID            zero_20iblk_use(WORD block_no)
                WORD            iblk_20use_cnt(WORD vms_no, WORD block_no)
                VOID            set_20iblk_new(WORD vms_no, WORD block_no)
                VOID            inc_8iblk_use(WORD vms_no, WORD block_no)
                VOID            dec_8iblk_use(WORD vms_no, WORD block_no)
                VOID            zero_8iblk_use(WORD block_no)
                WORD            iblk_8use_cnt(WORD vms_no, WORD block_no)
                VOID            set_8iblk_new(WORD vms_no, WORD block_no)
                VOID            inc_8mblk_use(WORD vms_no, WORD block_no)
                VOID            dec_8mblk_use(WORD vms_no, WORD block_no)
                VOID            zero_8mblk_use(WORD block_no)
                WORD            mblk_8use_cnt(WORD vms_no, WORD block_no)
                VOID            set_8mblk_new(WORD vms_no, WORD block_no)
                VOID            inc_spgr_use(WORD spg_no, WORD block_no)
                VOID            dec_spgr_use(WORD spg_no, WORD block_no)
                VOID            zero_spgr_use(WORD block_no)
                WORD            spgr_use_cnt(WORD spg_no, WORD block_no)
                VOID            inc_spgs_use(WORD spg_no, WORD block_no)
                VOID            dec_spgs_use(WORD spg_no, WORD block_no)
                VOID            zero_spgs_use(WORD block_no)
                WORD            spgs_use_cnt(WORD spg_no, WORD block_no)
                VOID            grow_use_set (INT increase)        
                INT             dpm_use_size ()
                VOID            unuse_decl (INT bit) 
                INT             alloc_use_bit (DECL *decl) 
                DECL            *find_bit_decl (INT bit) 
                PIN_DECL        *lookup_pin (WORD pin, STS &sts)
                PIN_DECL        *declare_pin (WORD pin, STS &sts)
                BOOL            declare_pin_ok (WORD pin)
                FMT_DECL        *lookup_fmt (TEXT ch, STS &sts)
                FMT_DECL        *declare_fmt (TEXT ch, STS &sts)
                BOOL            declare_fmt_ok (TEXT ch)
                LEX_VAL         get_format_tok (TBOOL spc_ok)
                PSYM            *lookup_sym (TEXT *name, STS &sts)
                PSYM            *declare_sym (TEXT *name, STS &sts)
                PSYM            *temp_sym (TEXT *name)
                VOID            del_temp_syms()
                BOOL            declare_sym_ok (TEXT *name)
                PSYM_LL         *get_temp_syms()
                DSP_FUNC        *lookup_dsp (TEXT *name, STS &sts)
                DSP_FUNC        *declare_dsp (TEXT *name, STS &sts)
                PSYM            *find_sym (TEXT *name) 
                PIN_DECL        *find_pin (WORD pin) 
                FMT_DECL        *find_fmt (TEXT fmt) 
                DSP_FUNC        *find_dsp (TEXT *name)
                PSYM            *declare_label (TEXT *name, LAB_TYPE typ, STS &sts)
                VOID            free_label (WORD label) 
                PSYM_LABEL      *find_label (WORD label) 
                VOID            dump_lbl_tab (STRM &strm) 
                SMALL_HEAP      &heap() 
                S_HEAP          &cpm_vd_heap() 
                S_HEAP          &dpm_vd_heap() 
                VOID            new_vd_heaps (S_HEAP *new_cpm_heap, S_HEAP *new_dpm_heap)
                VOID            new_vd_heaps ()
                BOOL            is_module()
                PMOD_BUFF       *module_buff();
                VOID            process_pins(PAT_HDR &pat_hdr);
                VOID            process_wcms();
                VOID            process_dsps();
                VOID            process_exprs();
                VOID            process_spg_blks();
                VOID            process_ssd_blks(STS &sts);
                VOID            process_labels();
                VOID            process_ioblks_20(STS &sts);
                VOID            process_ioblks_8(STS &sts);
                LCOUNT          num_oblks(BOOL vms20_8);
                LCOUNT          num_spg_oblks(BOOL spgs_bool);
                LCOUNT          num_iblks(BOOL vms20_8, LCOUNT *size);
                VOID            set_c_data_size(COUNT num)
                VOID            set_d_data_size(COUNT num)
                PM_HEADER       &pm_hdr()
                VOID            active_list(LCOUNT_LIST & list, PAT_STMT *stmt); 
                VOID            write_blk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                                               BLK_ENTRY_TBL &btbl, BOOL tc, STRM &strm, STS &sts) 
                VOID            write_vms_oblk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                                               LWORD *blk_cnt, BLK_ENTRY_TBL &btbl, STRM &strm, STS &sts) 
                BOOL            new_blks (BLK_USE_LL *bul, WORD *pin_list) 
                VOID            write_meas_mcode(STRM &obj, STS &sts);
                VOID            recr_iblk_tbl(BOOL vms20_8, WORD *tbl_record);
                VOID            recr_inp_blks(OBJ_TBLS & pat_obj_tbls);
                VOID            recr_lbl_tbl(LWORD *tbl_record);
                VOID            recr_sym_tbl (STRM &po, STS & sts);
                VOID            recr_fmt_tbl (STRM &po, STS & sts);
                VOID            recr_expr_tbl (STRM &po, STS &sts); 
                INT            *recr_link(PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, OBJ_TBLS &pat_obj_tbls, WORD &lb_index, STS &sts);
                VOID            free_expr (LCOUNT index)
                LCOUNT          add_expr_to_table (E_REF_LIST *er, STS & sts);
                E_REF_LIST      *e_ref (LCOUNT index)
                VOID            recr_vect_links (PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts)
                VOID            recr_blk_use (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts);
                VOID            dump_wcm (STRM &strm)
                VOID            dump_expr (STRM &strm)
                VOID            dump_blk_use (STRM &strm)
                VOID            dump_use_set (STRM &strm)
                WORD            ssd_rate()
                VOID            ssd_rate(WORD rate)
 
    extern PAT_INFO         *pc_info;           // pattern wide info for current pat
    extern DECLP_LIST       pc_use_decl;        // declarations used by current stmt
    extern DECLP_LIST       pc_make_decl;       // declarations made by current stmt
    extern PAT_STMT         *pc_curs;           // current statement

DATA TYPES 
    PAT_HDR         - Pattern statement data that describes a pattern header.

    PIN_DATA_LL     - list of pins with information describing each pin.  This 
                      includes the pin number, whether the pin is constant 
                      or tracking, the format for a constant pin and the pin 
                      number to track for a tracking pin.  Defined in pat_data.hxx
 
    UCODE_DATA_LL   - List of microcode fields to expect in each vector.  Each 
                      entry includes the microcode type (vms8, vms20, cpm etc) 
                      and the device number (2nd vms20, 1st vms8 etc). Defined 
                      in pat_data.hxx
 
    DSP_FUNC_TBL    - table of dsp function call definitions 
 
    DECL            - Declaration information such as users of the declaration, 
                      use count, and makers of the declaration

    FMT_DECL        - Information about a particular format character.  Includes
                      all of the information necessary to parse the character 
                      in a vector (how many data bits (1 or 2), is it a hex 
                      format etc).  Also includes the physical format that  
                      should be loaded into the WCM.  Defined in include/fmt.hxx
 
    PIN_DECL        - Information about a particular channel.  Includes all the 
                      information needed by the header to use the pin. 
 
    LEX_VAL         - token returned by the tokenizer

    PSYM            - symbol definition class.  A separate class is derived for 
                      each type of symbol (constant, label, etc).  Defined in 
                      include/psym.hxx
 
    LAB_TYPE        - type of label (normal or cycle count) 
 
    SMALL_HEAP      - heap for small items of various sizes.  Used for all 
                      variable sized allocations within the pattern 
 
    S_HEAP          - heap for items of the same size.  Used within the pattern 
                      for the varying data sections of cpm and dpm vectors

DESCRIPTION
    The PAT_INFO class contains global information about a pattern (both dpm 
    and cpm).  This information is used to find data within the varying data 
    section of vectors and to find pattern global information such as symbols 
    and formats. 
 
    There is also a PMOD_BUFF class that contains similar module wide information.
    This is accessed by some of the PAT_INFO methods (such as lookup_fmt).   
    These methods normally look for information within the pattern and if it 
    is not found then go to the module. 

    The information contained in PAT_INFO is used by routines throughout the 
    remainder of the compiler.  (particurally by the PAT_DATA routines). 
    Becasue of the need to reduce data space as much as possible, a pointer was  
    not kept in each vector (saving 400 Kbytes in a 100K pattern).  Instead,  
    PAT_INFO is accessed through a global.  To insure correct operation, anytime  
    a compile operation is performed, the corresponding PAT_INFO must be set.   
    This is similar to the operation of the PINFO *pinfo (procedure information)  
    pointer in the previous editor.
    
    PAT_INFO provides separate methods for dpm and cpm vectors in most cases.  
    This is not necessary in the current implementation, but may be necessary 
    in the future.  For example, the pattern header defines the pattern pins 
    for both cpm and dpm vectors.  PAT_INFO, however, provides two methods to 
    return the pin definition: one for cpm and one for dpm.  This will make it 
    easy to implement separate pin definitions in the future if so desired.
 
    The statements for a pattern are handled in the PAT_BUFF class.  This class 
    is derived from PAT_INFO.  It would have been possible to have just one 
    class that performed both functions.  Two classes are used in an effort to 
    organize the large number of methods.  In general, PAT_BUFF contains 
    methods that are concerned with manipulating the statements in the buffer, 
    while PAT_INFO contains methods concerning the pattern-wide data.

METHODS 
    PAT_INFO (BOOL debug = NO)
         
        Sets up all of the class variables to denote an empty pattern.  Methods
        to find offset within varying data will fail until define_hdr() is  
        called to correctly initialize the variables. 

    INT cpm_data_a_offset()     
 
        Returns the offset of the data for channel A within a cpm vector in  
        the varying data area.  This is determined from the pattern header. 
        Used by cpm vectors to implement the data_a() method.

    INT cpm_data_b_offset()      
 
        Returns the offset of the data for channel B within a cpm vector in
        the varying data area.  This is determined from the pattern header. 
        Used by cpm vectors to implement the data_b() method.

    INT dpm_data_a_offset()     
 
        Returns the offset of the data for channel A within a dpm vector in  
        the varying data area.  This is determined from the pattern header. 
        Used by dpm vectors to implement the data_a() method.

    INT dpm_data_b_offset()      
 
        Returns the offset of the data for channel B within a dpm vector in
        the varying data area.  This is determined from the pattern header. 
        Used by dpm vectors to implement the data_b() method.

    INT cpm_offset_use()         
 
        Returns the offset of the use set within the varying data area of a 
        cpm vector.  This is determined from the pattern header.  Used by 
        cpm vectors to implement the use_set() method. 
 
    INT dpm_offset_use()         
 
        Returns the offset of the use set within the varying data area of a 
        dpm vector.  This is determined from the pattern header.  Used by 
        dpm vectors to implement the use_set() method. 
 
    INT vms20_offset (INT vms20) 
 
        Returns the offset of the specified vms20 within the varying data  
        area of a cpm vector.  Determined from the pattern header.  Used by 
        cpm vectors to implement the vms20_ucode() method.  If the specified 
        vms20 does not exist in this pattern, crashes the program.

    INT vms8_offset(INT vms8) 

        Returns the offset of the specified vms8 within the varying data  
        area of a cpm vector.  Determined from the pattern header.  Used by 
        cpm vectors to implement the vms8_ucode() method. If the specified 
        vms8 does not exist in the pattern, crashes the program.

    INT spgs_offset (INT spgs) 

        Returns the offset of the specified spgs within the varying data  
        area of a cpm vector.  Determined from the pattern header.  Used by 
        cpm vectors to implement the spgs_ucode() method. If the specified 
        spgs does not exist in the pattern, crashes the program

    INT spgr_offset (INT spgr) 

        Returns the offset of the specified spgr within the varying data  
        area of a cpm vector.  Determined from the pattern header.  Used by 
        cpm vectors to implement the spgr_ucode() method. If the specified 
        spgr does not exist in the pattern, crashes the program.
 
    INT cpm_use_size() 
 
        Returns the size (in bytes) the cpm use set.

    PIN_DATA_LL *cpm_pin_def()      
 
        Returns the definition of each pin in a cpm vector. 

    PIN_DATA_LL *dpm_pin_def()      
 
        Returns the definition of each pin in a dpm vector. 

    UCODE_DATA_LL   *ucode_def()     
 
        Returns the list of microcode(s) that should be present in a  
        cpm vector.  

    DSP_FUNC_TBL *get_dsp_table()

        Returns a pointer to the dsp function table.  This table contains all 
?       of the dsp functions made available through the 'use dsp function' 
        statement

    WORD get_num_pins() 
 
?       Returns the number of pins specified in the pattern header 
 
    WORD num_cols() 
 
?       Number of format characters expected?? 
 

    INT cpm_data_size() 
 
        Returns the size of the varying data area cpm that is used for the storage
        of the pin data, and the microcode for the various other pin types.

    INT dpm_data_size() 
 
        Returns the size of the varying data area dpm that is used for 
        the storage of the pin data.

    WORD            inc_20iblk_use(WORD vms_no, WORD block_no);
    WORD            dec_20iblk_use(WORD vms_no, WORD block_no);
    WORD            iblk_20use_cnt(WORD vms_no, WORD block_no);
    WORD            inc_8iblk_use(WORD vms_no, WORD block_no);
    WORD            dec_8iblk_use(WORD vms_no, WORD block_no);
    WORD            iblk_8use_cnt(WORD vms_no, WORD block_no);
    VOID            inc_8mblk_use(WORD vms_no, WORD block_no);
    VOID            dec_8mblk_use(WORD vms_no, WORD block_no);
    VOID            zero_8mblk_use(WORD block_no);
    WORD            mblk_8use_cnt(WORD vms_no, WORD block_no);


        Increment, decrement and report the use count for the input blocks for
        both vms8s and vms20s, and measure blocks for the vms8s.  The vms# 
        is used as an index into an array of BLK_USE_LL linked lists.  Each 
        entry in the list contains the input block number and use count for 
        that input block by the vms whose number was the index into the array.

    VOID define_hdr (PAT_HDR &pat_hdr, STS &sts) 
 
        Sets up all of the pattern information that relies on the pattern 
        header.  This includes the pin definitions, the microcode definitions, 
        and the offsets in the varying data for both cpm and dpm.  This routine 
        cannot be called without recompiling each vector in the pattern.
 
    VOID undefine_hdr() 
 
        Sets all of the header information back to its default state.  After 
        making this call, compiling any vector in the pattern will result in 
        an error (no pattern header defined).  Each vector should be recompiled 
        after making this call. 

    DECL *lookup_hdr() 
 
        Returns a DECL for the pattern header.  This is the call that should be 
        made when trying to determine if there is an active pattern header for 
        the pattern.  The DECL_DEFINED bit of the flags field should be  
        queried to make the determination.  lookup_hdr() will always return a 
        valid pointer, it never returns NULL
 
    DECL *declare_hdr() 
 
        Used within the use() method of PAT_HDR to declare a pattern header. 
        The caller should always check the DECL_DEFINED bit to insure that a 
        pattern header has not already been declared. 

    BOOL hdr_defined ();

        Returns YES if there is a defined header for this pattern.  This returns NO
        if there is no current header or if no_header() has been called with a YES
        parameter.

    VOID no_header (BOOL hdr)   

        Forces the pattern to believe that there is no header.  This is used when
        recompiling pattern headers to force an error on each vector without actually
        removing the pattern header itself.  The pattern header is maintained because
        the information it has is necessary to access the varying data area of each
        vector (for VECTOR::unuse)

    DECL *declare_ssd_rate() 
 
        Used within the use() method of PAT_SSD_RATE to declare an ssd rate value.
        The caller should always check the DECL_DEFINED bit to insure that there
        is only one active definition of an ssd rate.  Modifying this instruction 
        will cause the pattern header to recompile.

    DECL *declare_pname()

        Used within the use() method of PAT_START to declare the pattern
        name (dp_pattern <name>).  It does not actually declare the name
        itself (this is a PSYM_PNAME), but is used to insure that no more
        than one name is declared for the pattern.  It is a decl, because
        the pattern name (like a pattern header) behaves like a declaration.
        There can only be one active one and if the active one is deleted,
        others must be recompiled to create a new active one.

    BOOL declare_pname_ok()

        Returns YES if there is no current pattern name declaration, NO
        otherwise.

    DECL *find_pname()

        Returns the DECL corresponding to the active dp_pattern statement.
        Returns NULL if there is no active statement.

    DECL *declare_dsp_lib (TEXT *pathname, STS &sts)
 
        Used within the use() method of PAT_USE_DSP to declare a dsp library.
        A bad status is returned if a dsp library has already been declared 
        within this module or if a different dsp library has been used in 
        another module within this program.  Currently, due to loading 
        constraints, only one dsp library can be used per program.

    VOID grow_use_set (INT increase)

        grow_use_set changes all of the offset information with varying data 
        to reflect the new size of the use_info set.  Since the set is always  
        the last item in the varying data, this is an easy change to make.
 
        Note that this routine does not change any of the vectors to reflect 
        the new size, it only changes the offsets of data within the varying 
        data segment maintained by PAT_INFO

    VOID unuse_decl (INT bit) 
 
        Removes one use from the declaration identified by bit in the use_set. 
        unuse_decl() is called when a vector using the declaration is deleted 
        from the pattern. 
 
    INT alloc_use_bit (DECL *decl) 
 
        Allocates a bit to identify the specified declaration with the use set 
        for this pattern. 
 
    DECL *find_bit_decl (INT bit) 
 
        Returns a pointer to the declaration identified by bit in the use set 
 
    PIN_DECL *lookup_pin (WORD pin, STS &sts) 
    FMT_DECL *lookup_fmt (TEXT ch, STS &sts) 
    PSYM     *lookup_sym (TEXT *name, STS &sts)
    DSP_FUNC *lookup_dsp (TEXT *name, STS &sts)
  
        Looks up the specified declaration in the pattern table and if not found 
        there, in the module table.  If not found in either place an entry for  
        it is created in the local (pattern) table.  lookup_<type>() always  
        returns a valid pointer, it never returns NULL.  The caller must  
        look at the DECL_DEFINED bit in the flags field to determine if the  
        declaration is declared.   
 
        lookup_<type>() should be called in parse() for every declaration used  
        by a statement.  They maintains a list of what declarations are used by  
        the statement so that if the definition is changed, all of the depending  
        statements can be recompiled. 
 
        lookup_<type>() should NOT be called if the statement is making (rather 
        than using) the declaration.  See declare_<type> below.

    PIN_DECL *declare_pin (WORD pin, STS &sts) 
    FMT_DECL *declare_fmt (TEXT ch, STS &sts) 
    PSYM     *declare_sym (TEXT *name, STS &sts)
    DSP_FUNC *declare_dsp (TEXT *name, STS &sts)
 
        declare_<type>() creates an entry for the declaration in the local  
        (pattern) table and returns a pointer to it.  The caller should examine  
        the DECL_DEFINED bit to determine if the declaration has already been  
        declared.  
 
        declare_<type>() should be called in use() for each declaration made 
        by the statement.  If more than one statement makes this declaration,  
        declare_type() maintains a list of those statements.  If the active  
        declaration is deleted, one of the other statements will be recompiled.

        If more than one declaration is made in a single statement, none should  
        be declared unless all of the declarations can be made without error.   
        Use declare_<type>_ok() on each declaration to determine if the  
        declaration can be made.  See the example below  
 
    BOOL declare_pin_ok (WORD pin) 
    BOOL declare_fmt_ok (TEXT ch) 
    BOOL declare_sym_ok (TEXT *name)
 
        Checks to see if the specified declaration can be made (ie, it is not 
        already declared).  Returns YES if it can be declared, NO otherwise.
 
        declare_<type>_ok() should only be called in the use() method of a  
        statement that is making multiple declarations to insure that no  
        declarations will be made if all declarations cannot be made.   
        See the example below.

    PSYM     *find_sym (TEXT *name) 
    PIN_DECL *find_pin (WORD pin) 
    FMT_DECL *find_fmt (TEXT fmt) 
    DSP_FUNC *find_dsp (TEXT *name)

        Performs a simple lookup of the specified declaration.  Returns the 
        declaration if it finds it, NULL otherwise.  Does not keep track of 
        incremental linkages or look in the module table.  The find_<typ> 
        routines can be used for any non-parsing purpose throughout the 
        compiler.  Parsing routines should always use the lookup_<typ> methods 
        described above

    PSYM *temp_sym (TEXT *name) 
 
        Creates a temporary symbol that is accessible during the remainder of 
        the parse() of this statement.  Will be found by later calls to  
        lookup_sym() before any other symbol (even symbols of the same name). 
 
        temp_sym() is used by statements that declare more than one symbol, and 
        can use symbols declared in the beginning of the statement later in the 
        same statement.  The temporary symbols must be removed (see  
        del_temp_syms()) before exiting the parse. 
 
    VOID del_temp_syms() 
 
        Deletes the active temporary symbols (if any) 
 
    PSYM *declare_label (TEXT *name, LAB_TYPE typ, STS &sts) 
 
        Declares the specified label by calling declare_sym and allocating a 
        label number from the label table. 
 
    VOID free_label (WORD label) 
 
        frees up the specified label number in the label index for later use. 
        Should be called when the label is undefined (eg, its vector is deleted 
        or modified)
 
    PSYM_LABEL *find_label (WORD label) 
 
        Returns the label definition that corresponds to label

    VOID dump_lbl_tab (STRM &strm) 
 
        Dumps the label table to the specified strm

    SMALL_HEAP &heap() 
 
        Returns the heap that is used for all varying size data within the pattern. 
        Allocations of types PAT_STMT, PAT_DATA and the text associated with each 
        statement should all be allocated from this heap.  new should NOT be used 
        within a pattern

    S_HEAP &cpm_vd_heap() 
 
        returns the heap that stores varying data for cpm vectors in the pattern. 
         
    S_HEAP &dpm_vd_heap() 
 
        returns the heap that stores varying data for dpm vectors in the pattern. 
 
    VOID new_vd_heaps (S_HEAP *new_cpm_heap, S_HEAP *new_dpm_heap) 
 
        Replaces the current varying data heaps with the specified heaps.  The 
        current heaps must be empty

    VOID new_vd_heaps ()
 
        Replaces the current varying data heaps with new ones heaps.  The 
        current heaps must be empty.  This should be called whenever the
        pattern header is changed.

    BOOL is_module() 
 
        Returns yes if this is the global information for a module, NO if it 
        is for a pattern.

    PMOD_BUFF *module_buff() 
 
        Returns the module buffer that includes this pattern.  Returns NULL if 
        this is a module

    PSYM_LL  *get_temp_syms()
    
        Returns a pointer to temporary symbol table

    VOID  process_pins(PAT_HDR &pat_hdr);
    VOID  process_wcms();
    VOID  process_dsps();
    VOID  process_exprs();
    VOID  process_spg_blks();
    VOID  process_ssd_blks(STS &sts);
    VOID  process_labels();
    VOID  process_ioblks_20(STS &sts);
    VOID  process_ioblks_8(STS &sts);

        Fill in fields of PM_HEADER pm_header structure 
        for this pattern.

    LCOUNT num_oblks(BOOL vms20_8);
    
        Returns the number of output blocks allocated for all VMS20 or VMS8

    LCOUNT num_spg_oblks(BOOL spgs_bool);
    
        Returns the number of output blocks allocated for all spgs

    LCOUNT num_iblks(BOOL vms20_8, LCOUNT *size);

       Returns the number of input blocks allocated for all VMS20 or VMS8

    VOID    write_blk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                           BLK_ENTRY_TBL &btbl, BOOL tc, STRM &strm, STS &sts) 

        Writes a block table (vms input or spg output) to the specified strm.

    VOID    write_vms_oblk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                                LWORD *blk_cnt, BLK_ENTRY_TBL &btbl, STRM &strm, STS &sts) 
 
        writes a vms output block table to the specified strm

    BOOL    new_blks (BLK_USE_LL *bul, WORD *pin_list) 
 
        Returns YES if there are any new blocks in the lists of 'bul', NO otherwise.

    VOID write_meas_mcode(STRM &obj, STS &sts)
    
        Writes into object file vms8 measure microcodes

    VOID   set_c_data_size(COUNT num)
    
        Sets c_data_size member to num
           
    VOID   set_d_data_size(COUNT num) 

        Sets d_data_size member to num

    PM_HEADER   &pm_hdr()
    
        Returns reference to PM_HEADER pm_header member

    VOID   recr_iblk_tbl(BOOL vms20_8, WORD *tbl_record);
                                                       
        Recreates VMS input block table information for this pattern

    VOID   recr_inp_blks(OBJ_TBLS & pat_obj_tbls);

        Calls functions to recreate information in various input-output block tables for this pattern.

    VOID   recr_sym_tbl (STRM &po, STS & sts);

        Recreates the patterns symbol table using information read from an object file.

    VOID   recr_fmt_tbl (STRM &po, STS & sts);

        Recreates the patterns format table using information read from an object file.

    VOID   recr_expr_tbl (STRM &po, STS &sts); 

        Recreates a patterns label expression table while reading from an object file.

    INT    *recr_link(PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, OBJ_TBLS &pat_obj_tbls, WORD &lb_index, STS &sts);

        Recreates links between stmt and symbols in the pattern

    VOID   active_list(LCOUNT_LIST & list, PAT_STMT *stmt);
    
        Returns the list with numbers of declarations active for the statement.

    VOID free_expr (LCOUNT index)
 
        frees up the specified expression number in the expression table for later use. 
        Should be called when the expression is deleted (eg, its vector is deleted 
        or modified)
 
    LCOUNT add_expr_to_table (E_REF_LIST *er, STS & sts);
 
        Adds the specified expression to the expression table and returns its 
        index in the table 

    E_REF_LIST *e_ref (LCOUNT index)
 
        Returns the expression that corresponds to the specified index

    VOID recr_vect_links (PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts)
 
        Recreates the links between vector stmts and symbols in the pattern 

    VOID recr_blk_use (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts);
 
        Recreates all of the vms and spg block use lists for the pattern by 
        reading their respective tables. 

    VOID dump_wcm (STRM &strm) 
 
        Dumps the wcm table to the specified strm

    VOID dump_expr (STRM &strm) 
 
        Dumps the expression table to the specified strm

    VOID dump_blk_use (STRM &strm) 
 
        Dumps the list of used vms and spg blocks to the specified strm

    VOID dump_use_set (STRM &strm) 
 
        Dumps the use set to the specified strm 

    WORD            ssd_rate()
    VOID            ssd_rate(WORD rate)

        Set or read the SSD data rate from the dp_header struct

EXAMPLES 
 
  // 
  // The following is an example of how to handle a statement that makes  
  // multiple declarations.  It is important that no declarations be made  
  // unless all of the declarations of the statement can be made. 
  // 
  // The same methods are used for all of the declaration types (pins,  
  // formats, and symbols).  The example uses pins, buth the same methods
  // (declare_<type>() and declare_<type>_ok() exist for all of the possible 
  // declaration types. 
  // 
  // Note that if a pin cannot be declared, declare_pin() must be called for 
  // that pin but not for any other pins in the statement.  Calling declare_pin()
  // insures that if the original declaration of that pin is deleted, that this 
  // statement will be recompiled.  
  // 

  //don't make any declarations unless all declarations can be safely made 
    for (index = 0; index < chans.len(); index++)
        { 
        if (!pc_info->declare_pin_ok (chans[index]))
            { 
            pc_info->declare_pin (chans[index]); // make sure we get on list of declaring stmts
            sts.error (MULTIPLY_DEF, "channel %d is already defined", chans[index]); 
            return; 
            }
        }

  //All pins can be safely declared 
    for (index = 0; index < chans.len(); index++)
        { 
        pin_decl = pc_info->declare_pin (chans[index]); 
        pin_decl->flags |= DECL_DEFINED 
        :   //fill in the other information necessary for the declaration
        : 
        }        


SEE ALSO 
    lman PAT_BUFF 
    lman PAT_STMT 
    lman PAT_DATA

KEYWORDS 
    pat_info    - global pattern information 
 
NOTES 

REVISION HISTORY 

    96-06-27    rfw     SPR-8897 Added STS &sts arg to process_ioblk 20 and 8
                        and to process_ssd_blk for error handling
    09-08-94    Leo     Added set_*blk_new declarations.
    16-May-94	bsa	Minor changes to accomodate the gnu compiler.
    05-09-94    Ken     Added process_ssd_bloks to set pattern header info
    02-11-94    alski   Removed quote chars that cause problems on the Sun.
    07-29-93    JHP     Added no_header() to force vectors to parse error
                        when a header is removed w/out actually removing
                        all of the header information.
    07-20-93    Ken     Added ssd capability
                        Modified declare_pin and declare_fmt to be virtual
    03-19-93    JHP     changed old methods for writing block tables to 
                        new more general purpose ones (write_blk_tbl() and 
                        write_vms_oblk_tbl()).  Added MAX_BLOCK_CHANS
    03-02-93    Ken     Added Free_expr method for *PM_VECTOR::unuse
    02-06-93    alb     Removed export_syms member and append_export_sym
    01-20-93    alb     Added export_syms member, append_export_sym, changed
                        export_sym_to_cadence return type to SYMBOL *
    03-08-92    JHP     Added find_label(), dump_lbl_tab(), dump_wcm(), 
                        dump_expr(), dump_blk_use(), and dump_use_set()
                        Changed the recr... routines to read from a strm 
                        rather than from memory.
                        Added decl_tbl to keep track of declaration number while 
                        reading object files
    03-02-92    Ken     Added VMS8 measure block support
    01-24-92    Ken     Added support for "define spgr/s block" statements
    24-Dec-91   JHP     Added e_ref() method
    16-Dec-91   JHP     Changed F_STRM to STRM
    29-Oct-91   JHP     Added declare_pname(), declare_pname_ok(), and
                        find_pname()
    23-Sep-91   JHP     Added declare_dsp_lib() and export_sym_to_cadence()
    15-Sep-91   EYM     Added object file routines
    12-Sep-91   EYM     Added PM_HEADER member to PAT_INFO.
    11-Sep-91   Ken     Added input block usage methods
    30-Aug-91   JHP     changed MOD_BUFF to PMOD_BUFF
    16-Aug-91   Ken     Changed routines  & names for variable data area
    08-Aug-91   Ken     Added routines for dpm variable data area
    30-Jun-91   JHP     Added support for modules
    28-Jun-91   Ken     Got rid of the 0 index in the offset arrays
    06-Jun-91   EYM     Added PSYM_LL *get_temp_syms() method
    06-Jun-91   EYM     Moved get_fmt_tok(TBOOL spc_ok) into pat_util.cxx
    07-Jun-91   JHP     Updated the comments.  Removed unnecessary set methods
    04-Jun-91   JHP     Added use set, cpm_use_size(), undefine_hdr(),  
                        lookup_hdr(), declare_hdr(), declare_fmt_ok(), 
                        temp_sym(), delete_temp_syms(), declare_sym_ok(), 
                        free_label(), new_vd_heaps() 
                        Changed heaps
    23-May-91   Ken     Added expression table
    03-May-91   EYM     Added DSP_FUNC_TBL dsp_table
    03-May-91   Ken     Added declare_label & label table definition
    02-May-91   EYM     Added set_num_pins(), set_num_cols(),
                              set_data_size(), set_offset_data_a(),
                              set_offset_data_a(),set_offset_data_b(),
                              set_offset_use(),set_offset_vms20(),
                              set_offset_vms8(),set_offset_spgr(),
                              set_offset_spgs()  methods

    02-May-91   JHP     Added txt_heap(), stmt_heap(), and pdata_heap() methods
    23-Apr-91   EYM     Added get_fmt_tbl()    method to PAT_INFO
    04-Apr-91   EYM     Added get_format_tok() method to PAT_INFO 
    22-Jan-91   JHP     Created 

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PAT_INFOHXX 
#define PAT_INFOHXX  


#include <util/ltx_trans_path.h>
#include "include/symbol.h"                              
#ifndef TBL_HXX
#   include "include/tbl.hxx"  
#endif 
#ifndef STS_HXX
#   include "include/sts.hxx" 
#endif 
#ifndef WCM_HXX
#   include "include/wcm.hxx" 
#endif
#ifndef FMT_TBL_HXX
#   include "include/fmt_tbl.hxx" 
#endif
#ifndef PIN_TBL_HXX
#   include "include/pin_tbl.hxx" 
#endif 
#ifndef PSYM_HXX
#   include "include/psym.hxx" 
#endif 
#ifndef HDR_DATA_HXX
#   include "include/hdr_data.hxx"
#endif 
#ifndef S_HEAP_HXX
#   include "include/s_heap.hxx" 
#endif 
#ifndef SMALL_HEAP_HXX
#   include "include/small_heap.hxx"
#endif
#include "include/psym_table.hxx"
#ifndef DSP_FUNC_HXX
#   include "include/dsp_func.hxx"
#endif 
#ifndef USE_SET_HXX
#   include "include/use_set.hxx"
#endif 
#ifndef E_REF_HXX
#   include "include/e_ref.hxx"
#endif
#include "include/io_blk_entry.hxx"
#include "include/decl_tbl.hxx"  
#include "include/f_strm.hxx"
#include "include/label_table.hxx"
#include "include/expr_table.hxx"
#include "include/obj_record_type.h"

/* if you change any of these please change MAX_BLOCK_CHANS below */ 

#define MAX_VMS20   8
#define MAX_VMS8    8
#define MAX_SPG     4
 
/* the following should be set to the maximum of MAX_VMS20, MAX_VMS8, or MAX_SPG,
 * or any another device with input, output, and/or measure blocks.  It must 
 * be kept up to date with modifying any of the above defines.
 */
 
#define MAX_BLOCK_CHANS     8 


class PAT_HDR;
class PMOD_BUFF;
typedef struct wcm_head WCM_HEAD;
typedef struct obj_tbls OBJ_TBLS;
class STMT_OBJ_ENTRY;
class PAT_HDR_REC_CXX; 

class PAT_INFO : public LL_ENTRY
    { 
  // size of the varying data segment of each vector
    INT     c_data_size;                    // Data size of CPM vectors
    INT     d_data_size;                    // Data size of DPM vectors

  //offsets [IN # WORDS] in the varying data section for all pattern data
    INT     offset_data_a;                  // offset of channel A data 
    INT     offset_data_b;                  // offset of channel B data
    INT     offset_ssd_drv;                 // offset of the ssd drive data
    INT     offset_ssd_cmp;                 // offset of the ssd compare data
    INT     offset_ssd_rec;                 // offset of the ssd record data
    INT     offset_use_cpm;                 // offset of the use set in cpm 
    INT     offset_use_dpm;                 // offset of the use set in dpm
    INT     offset_vms20[MAX_VMS20+1];      // offset of all vms20s 
    INT     offset_vms8[MAX_VMS8+1];        // offset of all vms8s 
    INT     offset_spgr[MAX_SPG+1];         // offset of all receive spgs 
    INT     offset_spgs[MAX_SPG+1];         // offset of all send spgs 

  //number of optional devices present 
    INT     num_vms20;                      // number of vms20s in pattern 
    INT     num_vms8;                       // number of vms8s in pattern 
    INT     num_spgs;                       // number of send spgs in pattern 
    INT     num_spgr;                       // number of receive spgs in pattern
 
  //vector definition (from pattern header) 

    WORD             num_pins;              // Number of [non ssd] pins referenced in header
    WORD             num_cols;              // Number of columns of fmt characters req'd
                                            // for both ssd & normal
//--    PIN_DATA_LL     *pins;                  // list of pin definitions
//--    UCODE_DATA_LL   *ucode;                 // list of ucode definitions
    WORD_LIST       *display;               // List of hdr formatting
                                           
protected:
    BLK_USE_LL       iblks20[MAX_VMS20+1];  // Array of lists of input block usage for this pattern
    BLK_USE_LL       iblks8[MAX_VMS20+1];   // Array of lists of input block usage for this pattern
    BLK_USE_LL       mblks8[MAX_VMS20+1];   // Array of lists of measure block usage for this pattern
    BLK_USE_LL       oblk_spgs[MAX_SPG+1];  // Array of lists of output block usage 
    BLK_USE_LL       oblk_spgr[MAX_SPG+1];  // Array of lists of output block usage 
    WORD_LIST        ssd_blks;              // List of ssd blks indices defined by this pattern
    BOOL             ssd_blk_modified;      // Used in incremental loading

    WCM              wcm_table;             // Table of wcm's for this pattern

    DECL_TBL         decl_tbl;              // table that relates declaration 
                                            // numbers (used in the obj file) to 
                                            // the actual declaration.  Built 
                                            // while reading the object file

    LABEL_TABLE      lbl_table;             // Table of pattern labels
    EXPR_TABLE       expr_table;            // Table of expressions [table of E_REF_LISTs]

  //various declaration tables
    PSYM_TABLE       sym_table;             // locally defined symbols
    PSYM_LL          temp_syms;             // list of temporary symbols
    FMT_TBL          fmt_table;             // locally defined formats
    DSP_FUNC_TBL     dsp_table;             // dsp functions used in the module
    PIN_TBL          pin_table;             // locally defined channels (pins)
    DECL             *ssd_rate_decl;        // treat ssd data rate as a declaration
    DECL             *pat_hdr;              // treat pattern header as a declaration
    BOOL             no_active_hdr;         // used to force the pattern to appear to be 
                                            // w/out a header
    DECL             *pat_name;             // treat pattern name as a declaration
    DECL             *dsp_lib;              // treat dsp library as a declaration
                                           
    PMOD_BUFF        *module;               // module wide information (environment page)
                                           
  //pattern specific heaps -- will probably be changed to use module wide heap
    SMALL_HEAP      i_heap;                 // heap used for varying size items 
    S_HEAP          *i_cpm_vd_heap;         // heap used for varying data of cpm vectors 
    S_HEAP          *i_dpm_vd_heap;         // heap used for varying data of dpm vectors

  //use set information 
    USE_SET         use_set;         

  //header for this pattern in an object file
    PM_HEADER       pm_header;

  //stubs for unnecessary temporary declarations 
    PIN_DECL        *lookup_pin_temp (WORD)   { return (NULL); } 
    FMT_DECL        *lookup_fmt_temp (TEXT)   { return (NULL); } 
    DSP_FUNC        *lookup_dsp_temp (TEXT *) { return (NULL); }

public:  
    PAT_INFO (PMOD_BUFF *module_buff = NULL, BOOL debug = NO);
    ~PAT_INFO ()
    {
        delete i_cpm_vd_heap;
        delete i_dpm_vd_heap;
    }

// ------------Routines to manage the input/output block usage --------------------------
     
    VOID            inc_20iblk_use(WORD vms_no, WORD block_no);
    VOID            dec_20iblk_use(WORD vms_no, WORD block_no);
    VOID            zero_20iblk_use(WORD block_no);
    WORD            iblk_20use_cnt(WORD vms_no, WORD block_no);
    VOID            set_20iblk_new(WORD vms_no, WORD block_no);
    
    VOID            inc_8iblk_use(WORD vms_no, WORD block_no);
    VOID            dec_8iblk_use(WORD vms_no, WORD block_no);
    VOID            zero_8iblk_use(WORD block_no);
    WORD            iblk_8use_cnt(WORD vms_no, WORD block_no);
    VOID            set_8iblk_new(WORD vms_no, WORD block_no);

    VOID            inc_8mblk_use(WORD vms_no, WORD block_no);
    VOID            dec_8mblk_use(WORD vms_no, WORD block_no);
    VOID            zero_8mblk_use(WORD block_no);
    WORD            mblk_8use_cnt(WORD vms_no, WORD block_no);
    VOID            set_8mblk_new(WORD vms_no, WORD block_no);

    VOID            inc_spgs_use(WORD spg_no, WORD block_no);
    VOID            dec_spgs_use(WORD spg_no, WORD block_no);
    VOID            zero_spgs_use(WORD block_no);
    WORD            spgs_use_cnt(WORD spg_no, WORD block_no);

    VOID            inc_spgr_use(WORD spg_no, WORD block_no);
    VOID            dec_spgr_use(WORD spg_no, WORD block_no);
    VOID            zero_spgr_use(WORD block_no);
    WORD            spgr_use_cnt(WORD spg_no, WORD block_no);

    VOID            ssd_add_blk(WORD index) { ssd_blks.append_uniq (index); }
    BOOL            ssd_del_blk(WORD index)  { return(ssd_blks.del_elem (index)); }
    WORD            ssd_get_blk(WORD count) {return ssd_blks[count]; }
    LCOUNT          ssd_blk_count() { return (ssd_blks.len()); }

  //routines that return offsets in data section - die on invalid selection 
    INT     dpm_data_a_offset()     { return (offset_data_a); } 
    INT     dpm_data_b_offset()     { return (offset_data_b); } 
    INT     dpm_offset_use()        { return (offset_use_dpm); } 
    INT     cpm_data_a_offset()     { return (offset_data_a); } 
    INT     cpm_data_b_offset()     { return (offset_data_b); } 
    INT     cpm_offset_use()        { return (offset_use_cpm); } 
    INT     ssd_drv_offset()        { return (offset_ssd_drv); }
    INT     ssd_cmp_offset()        { return (offset_ssd_cmp); }
    INT     ssd_rec_offset()        { return (offset_ssd_rec); }

    INT     vms20_offset (INT vms20) 
                { 
                if ((vms20 <= 0) || (vms20 > MAX_VMS20) || (offset_vms20[vms20] == -1)) 
                    crash (STS_ERROR, "vms20 %d out of range in offset_vms20", vms20);
                return (offset_vms20[vms20]); 
                }                             
    INT     vms8_offset (INT vms8) 
                { 
                if ((vms8 <= 0) || (vms8 > MAX_VMS8) || (offset_vms8[vms8] == -1)) 
                    crash (STS_ERROR, "vms8 %d out of range in offset_vms8", vms8);
                return (offset_vms8[vms8]); 
                }                             
    INT     spgs_offset (INT spgs) 
                { 
                if ((spgs <= 0) || (spgs > MAX_SPG) || (offset_spgs[spgs] == -1)) 
                    crash (STS_ERROR, "spgs %d out of range in offset_spgs", spgs);
                return (offset_spgs[spgs]); 
                }                             
    INT     spgr_offset (INT spgr) 
                { 
                if ((spgr <= 0) || (spgr > MAX_SPG) || (offset_spgr[spgr] == -1)) 
                    crash (STS_ERROR, "spgr %d out of range in offset_spgr", spgr);
                return (offset_spgr[spgr]); 
                }                             
 
  //routines that return the size of variable size items in the variable data 
    INT     cpm_use_size ()     { return (use_set.byte_size()); }
    INT     dpm_use_size ()     { return (use_set.byte_size()); }

    WORD            ssd_rate()
                        { return (pm_header.ssd_rate); }
    VOID            ssd_rate(WORD rate)
                        { pm_header.ssd_rate = rate; }

  //routines that return the vector definition  
    PIN_DATA_LL     *cpm_pin_def();
    PIN_DATA_LL     *dpm_pin_def();
    UCODE_DATA_LL   *ucode_def(); 

    WCM             *get_wcm_table()    { return (&wcm_table);}
    DSP_FUNC_TBL    *get_dsp_table()    { return (&dsp_table);}
    WORD             get_num_pins()     { return (num_pins);  }
    WORD             get_num_cols()     { return (num_cols);  }
    INT              cpm_data_size()    { return (c_data_size); }
    INT              dpm_data_size()    { return (d_data_size); }
    WORD             get_num_ssd_drv()     { return (pm_header.number_ssd_drv);  }
    WORD             get_num_ssd_cmp()     { return (pm_header.number_ssd_cmp);  }
    WORD             get_num_ssd_rec()     { return (pm_header.number_ssd_rec);  }
    WORD             get_num_ssd_mstr()     { return (pm_header.number_ssd_mstr);  }
    WORD             get_num_ssd_cols()     
                        {
                        return (pm_header.number_ssd_drv + pm_header.number_ssd_cmp +
                                pm_header.number_ssd_rec);
                        }       
    WORD             get_ssd_drv (INT n)
            { return (pm_header.ssd_pins[(1 + n)]);  }
    WORD             get_ssd_cmp (INT n)
            { return (pm_header.ssd_pins[(pm_header.number_ssd_drv + 2 + n)]);  }
    WORD             get_ssd_rec (INT n)
            { return (pm_header.ssd_pins[(pm_header.number_ssd_drv + 
                                          pm_header.number_ssd_cmp + 3 + n)]);  }

  //routine that sets up all of this information from a pattern header 

    VOID define_hdr(PAT_HDR &pat_hdr, STS &sts);
    VOID undefine_hdr();
    DECL *lookup_hdr(); 
    BOOL hdr_defined ();
    VOID no_header (BOOL hdr)   { no_active_hdr = hdr; }
    DECL *declare_hdr(); 
    DECL *lookup_ssd_rate(); 
    DECL *declare_ssd_rate(); 
 
  //notes the fact that the pattern has a name
    DECL *declare_pname();
    BOOL declare_pname_ok()
            { return (!(pat_name && pat_name->defined())); }
    DECL *find_pname()
            { return (pat_name); }

  //declares the dsp library to be used in this module
    DECL *declare_dsp_lib (TEXT *pathname, STS &sts);
 
  // ---------------- U S E   S E T  routines -------------------------------------------
    VOID grow_use_set (INT increase);        
    VOID unuse_decl (INT bit) 
            { use_set.find_decl (bit)->unuse_bit(); }
    INT alloc_use_bit (DECL *decl) 
            { return (use_set.alloc_bit (decl)); }
    DECL *find_bit_decl (INT bit) 
            { return (use_set.find_decl (bit)); }

  // ----------------- P I N  routines ---------------------------------------------------
    virtual PIN_DECL *lookup_pin (WORD pin, STS &sts);
    virtual PIN_DECL *declare_pin (WORD pin, STS &sts);
            BOOL      declare_pin_ok (WORD pin);

  // ----------------- F O R M A T  character routines ----------------------------------
    virtual FMT_DECL    *lookup_fmt (TEXT ch, STS &sts);
    virtual FMT_DECL    *declare_fmt (TEXT ch, STS &sts);
            BOOL        declare_fmt_ok (TEXT ch);
            LEX_VAL     get_format_tok(TBOOL spc_ok);
 
  // -----------------S Y M B O L  routines ---------------------------------------------
    virtual PSYM    *lookup_sym (TEXT *name, STS &sts);
    virtual PSYM    *declare_sym (TEXT *name, STS &sts);
            PSYM    *temp_sym (TEXT *name);
            VOID    del_temp_syms();
            BOOL    declare_sym_ok (TEXT *name);
            PSYM_LL *get_temp_syms() {return (&temp_syms);}

  //Dsp functions routines
    virtual DSP_FUNC *lookup_dsp (TEXT *name, STS &sts);
            DSP_FUNC *declare_dsp (TEXT *name, STS &sts);

  //Label routines
    PSYM *declare_label (TEXT *name, LAB_TYPE typ, STS &sts);
    VOID free_label (WORD label) 
            { STS sts; lbl_table.free (label, sts); }
    virtual PSYM_LABEL *find_label (WORD label) 
            { return (lbl_table[label]); }
    VOID dump_lbl_tab (STRM &strm) 
            { lbl_table.dump (strm); }

  //simple (no side effects) declaration lookup routines
    PSYM        *find_sym (TEXT *name) 
                    { return (sym_table.lookup (name)); }
    PIN_DECL    *find_pin (WORD pin) 
                    { return (pin_table.lookup (pin)); }
    FMT_DECL    *find_fmt (TEXT fmt) 
                    { return (fmt_table.lookup (fmt)); }
    DSP_FUNC    *find_dsp (TEXT *name)
                    { return (dsp_table.lookup (name)); }

  //pattern related heaps
    SMALL_HEAP  &heap() 
                    { return (i_heap); } 
    S_HEAP      &cpm_vd_heap() 
                    { return (*i_cpm_vd_heap); } 
    S_HEAP      &dpm_vd_heap() 
                    { return (*i_dpm_vd_heap); }
    VOID        new_vd_heaps (S_HEAP *new_cpm_heap, S_HEAP *new_dpm_heap);
    VOID        new_vd_heaps ();
 
    BOOL        is_module() 
                    { return (module == NULL); }
    PMOD_BUFF   *module_buff() 
                    { return (module); }
    VOID        process_pins(PAT_HDR &pat_hdr);
    VOID        process_wcms();
    VOID        process_dsps();
    VOID        process_exprs();
    VOID        process_spg_blks();
    VOID        process_ssd_blks(STS &sts);
    VOID        process_labels();
    VOID        process_ioblks_20(STS &sts);
    VOID        process_ioblks_8(STS &sts);
    LCOUNT      num_oblks(BOOL vms20_8);
    LCOUNT      num_spg_oblks(BOOL spgs_bool);
    LCOUNT      num_iblks(BOOL vms20_8, LCOUNT *size);
 
    VOID        write_blk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                               BLK_ENTRY_TBL &btbl, BOOL tc, STRM &strm, STS &sts);
    VOID        write_vms_oblk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                                    LWORD *blk_cnt, BLK_ENTRY_TBL &btbl, STRM &strm, STS &sts);
    VOID        write_ssd_oblk_tbl (STRM &strm, STS &sts);
    BOOL        new_blks (BLK_USE_LL *bul, WORD *pin_list);

    VOID        write_meas_mcode(STRM &obj, STS &sts);
    VOID        set_c_data_size(COUNT num)
                    {c_data_size = num;}
    VOID        set_d_data_size(COUNT num)
                    {d_data_size = num;}
    PM_HEADER   &pm_hdr()
                    {return pm_header;}
    VOID        recr_iblk_tbl(BOOL vms20_8, WORD *tbl_record);
    VOID        recr_inp_blks(OBJ_TBLS & pat_obj_tbls);
    VOID        recr_sym_tbl (STRM &po, STS & sts);
    VOID        recr_fmt_tbl (STRM &po, STS & sts);
    VOID        recr_expr_tbl (STRM &po, STS &sts); 
    INT        *recr_link(PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, OBJ_TBLS &pat_obj_tbls, WORD &lb_index, STS &sts);
    VOID        active_list(LCOUNT_LIST & list, PAT_STMT *stmt);
    VOID        recr_vect_links (PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts);
    VOID        recr_blk_use (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts);

    // ---------------- E X P R E S S I O N  Table routines ------------------------------

    VOID            free_expr (LCOUNT index) 
                        { STS sts; expr_table.free (index, sts); }

    LCOUNT          add_expr_to_table (E_REF_LIST *er, STS & sts)
                        { return (expr_table.add_expr (er, sts)); }

    E_REF_LIST      *e_ref (LCOUNT index) 
                        { 
                        return (expr_table[index]); 
                        }


    // ---------------- D U M P   R O U T I N E S ---------------------------------------

    VOID         dump_wcm (STRM &strm = strm_stdout)
                    { wcm_table.dump (strm); }
    VOID         dump_expr (STRM &strm = strm_stdout)
                    { expr_table.dump (strm); }
    VOID         dump_blk_use (STRM &strm = strm_stdout);
    VOID         dump_use_set (STRM &strm = strm_stdout) 
                    { use_set.dump (strm); }  
    };
 
extern PAT_INFO         *pc_info;           // pattern wide info for current pat
extern DECLP_LIST       pc_use_decl;        // declarations used by current stmt
extern DECLP_LIST       pc_make_decl;       // declarations made by current stmt
extern PAT_STMT         *pc_curs;           // current statement
 
#endif
