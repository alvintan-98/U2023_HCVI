#ifdef CLASS_DOC 
 
NAME
    PAT_BUFF - one editor buffer of pattern statements  
 
BASE CLASS 
    PAT_INFO

SYNOPSIS 
    PAT_BUFF    PAT_BUFF(); 
                 ~PAT_BUFF()
                STS         &add (const TEXT *stmt); 
                VOID        insert (const TEXT *stmt);
                VOID        modify (TEXT *stmt); 
                VOID        del(); 
                VOID        continuation_check (BOOL force, BOOL goto_prev)
                TEXT        *next();     
                TEXT        *prev(); 
                TEXT        *top(); 
                TEXT        *bottom(); 
                PAT_STMT    *top_s();
                BOOL        empty();
                BOOL        at_top(); 
                BOOL        at_bottom();
                VOID        dump_listing (STRM &strm = strm_stdout);
                VOID        dump_scope (STRM &strm = strm_stdout);
                VOID        dump_stmts (STRM &strm = strm_stdout);
                VOID        delete_chan (WORD chan);
                VOID        resize_vect_use_set (INT increase);
                VOID        header_change();
                VOID        recompile_bit (INT bit);
                VOID        recompile_set (KSET &set);
                VOID        cross_check (BOOL verbose = NO);
                VOID        new_pat_state (PAT_STATE &pstate); 
                VOID        restore_pat_state (PAT_STATE &pstate);
                VOID        update_bit_decls();
                VOID        update_label_nums();
                PAT_STMT    *cur_s();
                VOID        set_pat_name (PSYM *sym)
                TEXT        *name();
                WORD        pat_no()
                VOID        pat_no(WORD p_num)
                VOID        mark (INT id. INT pos) 
                BOOL        marked (INT id)
                TEXT        *find (INT id)
                BOOL        find_error (BOOL buff_top) 
                BOOL        find_string (TEXT *string, BOOL ignore_case,
                                         BOOL buff_top, StopFunct stop = NULL)
                BOOL        find_cpm_vect (LCOUNT vect, BOOL reset_cs)
                BOOL        find_dpm_vect (LCOUNT vect, BOOL reset_cs)
                VOID        find_label (TEXT *label, LCOUNT offset, STS &sts)
                LCOUNT      line_no();
                LCOUNT      line_no (INT id);
                LCOUNT      line_pos (INT id);
                TEXT        *cur_txt();
                BOOL        ripple();
                VOID        set_ripple();
                TEXT        *err_msg (INT &pos, INT &line)
                BOOL        cur_err()
                BOOL        stmt_err(PAT_STMT *s);
                PAT_BUFF    *next_pat();
                BOOL        readonly () 
                VOID        readonly (BOOL val) 
                BOOL        pb_new()
                VOID        pb_new (BOOL val)
                VOID        write_ascii (STRM &strm, STS &sts )
                LCOUNT      write_ascii_to_file (FILE *fp)
                INT         err_cnt()
                LWORD       slist_size()
                PAT_HDR_REC *write_pattern (F_STRM & obj, STS &sts);
                COUNT       dsp_channels(WORD chan_list[], UCODE_TYP ucode_typ);
                VOID        count_symbols();
                VOID        fill_tc_globals(STS &sts);
                VOID        write_pattern_header(PAT_HDR_REC *pat_hdr, STRM &obj, STS &sts);
                VOID        write_pattern_data(PAT_HDR_REC *pat_hdr, F_STRM &obj , STS &sts);
                VOID        write_pattern_data (STRM &strm , STS &sts);
                VOID        reload_pattern_data (STRM &strm, STS &sts);
                VOID        write_chan_list (STRM &obj, STS &sts);
                VOID        write_ucode_list (STRM &obj, STS &sts);
                VOID        write_wcm_table (STRM &obj, STS &sts);
                VOID        write_acm_table (STRM &obj, STS &sts);
                VOID        write_ssd_data (OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
                VOID        incr_load_ssd_data (VECT_INFO_LL &cpm, OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
                VOID        write_cpm_data (BOOL side, STRM &obj, STS &sts);
                VOID        incr_load_cpm_data (VECT_INFO_LL &cpm, BOOL side, STRM &obj, STS &sts)
                VOID        write_dpm_data (BOOL side, STRM &obj, STS &sts);
                VOID        incr_load_dpm_data (VECT_INFO_LL &dpm, BOOL side, STRM &obj, STS &sts)
                VOID        write_cpm_mcode (STRM &obj, STS &sts);
                VOID        incr_load_cpm_mcode (VECT_INFO_LL &cpm, STRM &obj, STS &sts)
                VOID        write_dpm_mcode (STRM &obj, STS &sts);
                VOID        incr_load_dpm_mcode (VECT_INFO_LL &dpm, STRM &obj, STS &sts)
                VOID        write_label_table (STRM &obj, STS &sts);
                VOID        write_expr_table (STRM &obj, STS &sts);
                VOID        write_dsp_mcode (OBJ_REC_TYPE rec_type, STRM &obj, STS &sts);
                VOID        incr_load_dsp_mcode (VECT_INFO_LL &cpm, OBJ_REC_TYPE rec_type, 
                                                 STRM &obj, STS &sts);
                VOID        write_sym_tbl (F_STRM &obj, STS &sts);
                VOID        write_fmt_tbl (F_STRM &obj, STS &sts);
                VOID        write_pat_text (F_STRM &obj, STS &sts);
                VOID        find_num_stmt();
                VOID        find_name();
                LCOUNT      num_cpm_vectors();
                LCOUNT      num_dpm_vectors();
                VOID        read_pat_data(OBJ_STMTS_DATA &stmts_data, OBJ_TBLS &pat_obj_tbls, /*PM_HEADER &pm_header,*/ F_STRM &obj, STS &sts);
                VOID        read_po_pattern (BOOL mod, F_STRM &obj, F_STRM &inp, PAT_HDR_REC_CXX *pat_hdr, STS &sts)
                VOID        recr_stmt(TEXT *stmt, INT stmt_len, STMT_OBJ_ENTRY *stmt_obj_entry, 
                                      STS &sts);
                PAT_DATA    *recr_cpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
                PAT_DATA    *recr_dpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
                VOID        update_pm_header(STS &sts) 
                VOID        write_pm_header (STRM &strm, STS &sts)
                VOID        read_vector_data (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts) 
                VOID        read_vms20_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
                VOID        read_vms8_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
                VOID        read_spgs_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
                VOID        read_spgr_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
                VOID        incr_load_vects (VECT_INFO_LL &cpm, VECT_INFO_LL &dpm)
                INT         dump_errors (STRM &strm = strm_stdout)
                TEXT       *inquire_format (TEXT ch)
                TEXT       *inquire_ssd_format (TEXT ch)
                VOID        unload()
                WORD        resolve_expression (E_REF_LIST *expr, LWORD cur_adr, LWORD cpm_start, LWORD dpm_start, STS &sts)
                LWORD       write_wcm_image (STRM &image1, LWORD wcm_load_adr, WORD wca_mux_off, PM_HEADER *image2, STS &sts)
                VOID        write_cpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
                VOID        write_dpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
                VOID        print_label_vals(BOOL pr_scrn, BOOL lbl, STRM &lbl_file, PAT_IMAGE_ARGS *args)
                VOID        write_vms_blk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD vms_adrs[NO_DSP_PINS],
                              BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *oadrs, STRM &strm, STS &sts) 
                VOID        write_vms_mblk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD vms_adrs[NO_DSP_PINS],
                              BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *ibadrs[NO_DSP_PINS], STRM &strm, STS &sts) 
                VOID        write_vms_mcode_image(OBJ_REC_TYPE rec_type, WORD *pin_list, 
                               WORD *vms_adrs[NO_DSP_PINS], STRM &obj, STS &sts)         
                LCOUNT      statement_to_offset (PAT_STMT *s = NULL)
                PIN_DATA    *parse_format_chars (COUNT char_num);
                TEXT        *stmt_attr (PAT_STMT *s, BOOL current);
                TEXT        *line_attributes(TEXT *buf, LCOUNT start_offset, 
                                             LCOUNT num_lines, STS &sts);

DATA TYPES 
    PAT_STATE   - holds copies of the globals (pc_info and pat_buff) needed 
                  by the compiler
 

DESCRIPTION
    PAT_BUFF is the class used for a single window of pattern statments (module 
    environment page or single pattern).  It provides all of the methods used 
    to communicate between the front and back end of the editor.  

    PAT_BUFF provides the concept of a current line.  The caller can move from 
    to the previous line, the next line, or to a previously marked line.  PAT_BUFF
    always keeps track of the current position.

    PAT_BUFF and its base class PAT_INFO are responsible for handling all 
    incremental (inter-statement) effects of editing.


METHODS 
    PAT_BUFF() 
 
        Creates a pattern buffer and its corresponding PAT_INFO.

    ~PAT_BUFF() 
 
        Deletes the pattern buffer

    STS  &add (const TEXT *stmt) 
 
        Add the specified statement into the buffer immediately after the 
        current statement. 

    VOID insert (const TEXT *stmt);

        Inserts the specified statement into the buffer immediately above the 
        current statement

    VOID modify (TEXT *stmt); 
 
        Modifies the current statement to the specified statement.

    VOID del(); 
 
        Deletes the current statement from the buffer 

    VOID continuation_check ((BOOL force, BOOL goto_prev)

        Checks the current statement to see if it is a continuation line.  If
        it is, calls modify() on the first line of the statement

    TEXT *next();     
 
        Moves the current statement to the next statement in the buffer.   
        Returns NULL if current statement is last statement in buffer.  Returns 
        the text of the new current statement 

    TEXT *prev(); 
 
        Moves the current statement to the previous statement in the buffer. 
        Returns NULL if the current statement is the first statement in the 
        buffer.  Returns the text of the new current statement
 
    TEXT *top(); 
 
        Moves the current statement to the top of the buffer.  Returns the 
        text of the first statement in the buffer or NULL if the buffer is 
        empty

    TEXT *bottom();
 
        Moves the current statement to the bottom of the buffer.  Returns the 
        text of the last statement in the buffer or NULL if the buffer is empty.

    BOOL empty(); 
 
        Returns YES if the pattern buffer is empty, NO otherwise

    BOOL at_top() 
 
        Returns YES if the current statement is the first one in the buffer, NO otherwise. 
 
    BOOL at_bottom() 
 
        Returns YES if the current statement is the last one in the buffer, NO otherwise.

    PAT_STMT *top_s()

        Returns address of top statement in buffer.

    VOID dump_listing (STRM &strm = strm_stdout);
 
        Dumps a listing of the buffer to the specifie strm. 
 
    VOID dump_scope (STRM &strm = strm_stdout); 
 
        Dumps information about scoping within the buffer to the specified 
        stream. 
 
    VOID dump_stmts (STRM &strm = strm_stdout); 
 
        Fairly complete dump of all statement information to the specified 
        strm.

    VOID resize_vect_use_set (INT increase);
     
        Increases the size of the use set of every vector in the pattern 
        buffer by increase bytes.  The use_set stored in PAT_INFO should 
        have already been adjusted to the new size. 
 
        Since the use set is stored as part of the varying data for each  
        vector, this routine must reallocate the varying data for each 
        vector in the pattern.  All of the current data is copied to the 
        new area and the set size is increased 
 
    VOID header_change();
 
        Handles all the incremental effects of changing the pattern header. 
        In general, this requires recompiling each vector in the pattern. 
 
    VOID recompile_bit (INT bit) 
 
        Recompiles all of the vectors in the pattern that use the declaration 
        referred to by bit (bit is stored in the use set of each vector)

    VOID recompile_set (KSET &set) 
 
        Recopmiles all of the vectors in the pattern that use any of the 
        declarations referred to by the elements of set.  The set is 'ored' 
        with the use set of each vector to determine if a recompile is necessary.

    VOID cross_check (BOOL verbose = NO); 
 
        Performs a fairly thorough cross check of all of the incremental 
        linkages in the pattern buffer.  Any errors will terminate the 
        program. 
 
    VOID new_pat_state (PAT_STATE &pstate); 
 
        Stores the current pattern buffer global information in pstate and 
        then sets the globals to this pattern buffer 
 
    VOID restore_pat_state (PAT_STATE &pstate);
 
        Restores the pattern state information to that specified in pstate.
 
    VOID update_bit_decls();
 
        When a declaration crosses a certain use count threshold, it is  
        converted from storing each statement that uses the declaration in 
        a list to using a bit in the use set.  When this crossover occurs, 
        however, existing users of the declaration are not changed to the 
        new method.  update_bit_decls() performs any updates necessary  
        throughout the pattern buffer.  This is done by test programs to 
        insure that comparing buffers will get consistent answers.  It should 
        not be necessary for normal operations.

    VOID update_label_nums();
 
        Deletes all of the vectors that declare labels from the pattern and then 
        reinserts them at the same position.  Thus guarantees that label numbers will 
        increment from 1 to N throughout the pattern and allows the pattern dumps 
        to be compared.  This call is only used by test programs

    PAT_STMT *cur_s() 
 
        Returns a pointer to the current statement in the pattern buffer

    VOID set_pat_name (PSYM *sym)

        Sets the pattern name symbol to the specified symbol.  This is called
        when the dp_pattern statement is used sucessfully.

    TEXT *name() 
 
        Returns the name of the pattern.

    WORD pat_no() 
 
        Returns the number used to identify this pattern

    VOID pat_no(WORD p_num)
    
        Sets pattern number to p_num

    VOID mark (INT id, INT pos) 
 
        marks the current statement with id, so that it can be found later.  Also stores 
        the current position in the statement.
 
    BOOL marked (INT id) 
 
        Returns YES if the current statement is marked as 'id', NO otherwise.  

    VOID set_mark (PAT_STMT *s, INT id)

        Sets the 'id' mark to statement s.

    TEXT *find (INT id) 
 
        finds the statement previously marked as 'id' and makes it the current 
        statement.  Returns the text of that statement.

    BOOL find_error (BOOL buff_top) 
 
        Looks for a line with an error in the buffer.  If buff_top is YES starts 
        at the top of the buffer, otherwise starts at the current line.

    BOOL find_string (TEXT *string, BOOL ignore_case, BOOL buff_top, StopFunct
                      stop) 
 
        Looks for a string in the buffer ignoring case if ignore_case is YES. 
        If buff_top is YES, starts at the top of the buffer, 
        otherwise starts at the current line. StopFunct is the address of
        a BOOL (*)() function which stops the search if it returns YES.

    BOOL find_cpm_vect (LCOUNT vect, BOOL reset_cs = YES) 
 
        Looks for cpm vector number 'vect' in the pattern.  If it is found,  
        returns YES and moves current line to it, otherwise returns NO and  
        does not change current line. Also does not change current line
        if 'reset_cs' is NO

    BOOL find_dpm_vect (LCOUNT vect, BOOL reset_cs = YES) 
 
        Looks for dpm vector number 'vect' in the pattern.  If it is found,  
        returns YES and moves current line to it, otherwise returns NO and  
        does not change current line. Also does not change current line
        if 'reset_cs' is NO

    VOID find_label (TEXT *label, LCOUNT offset, STS &sts)
 
        Looks for label in this pattern and attempts to position the current 
        line offset vectors from label.  Returns a bad status and leaves the 
        current line unchanged if label does not exist or if there is no 
        vector offset vectors from it. 

    LCOUNT line_no() 
 
        Returns the line number of the current statement.  The first statement in the 
        buffer has line number 1.

    LCOUNT line_no (INT id) 
 
        Returns the line number of the statement marked with 'id'.  Returns 0 if there 
        is no statement with this mark.

    LCOUNT line_pos (INT id) 
 
        Returns the character position within the statement marked with 'id' when
        the mark was made.  Crashes if no statement is marked with id.

    TEXT *cur_txt() 
 
        Returns the text of the current line

    BOOL ripple() 
 
        Returns true if the last change (modify, add, or del) caused changes to other 
        lines in the buffer.

    VOID set_ripple() 
 
        Sets ripple to true (called by routines that cause a ripple).

    TEXT *err_msg (INT &pos, INT &line) 
 
        Returns a message describing the error on the current statement.  If the 
        current statement is not in error, returns NULL.  Also returns the position 
        (pos) and relative line number (line) of the error in the statement (if known)

    BOOL stmt_err (PAT_STMT *s)
        Returns YES if s is in error, NO otherwise.

    BOOL cur_err() 
 
        Returns YES if the current statement is in error, NO otherwise

    PAT_BUFF *next_pat() 
 
        Returns the next pattern in a linked list
 
    BOOL readonly() 
 
        Returns YES if the pattern buffer is readonly, NO otherwise 
 
    VOID readonly (BOOL val) 
 
        Sets the readonly flag according to val. 
 
    BOOL pb_new()

        Returns YES if the pattern buffer is new to the TC (ie, the TC is
        unaware of this pattern buffer

    VOID  pb_new (BOOL val)

        Sets the pb_new flag according to val.

    VOID write_ascii (STRM &strm, STS &sts ) 

        Writes the buffer in ascii format to the specified strm. 

    LCOUNT write_ascii_to_file (FILE *fp) 

        Writes the buffer in ascii format to the specified file. 

    INT err_cnt() 
 
        Returns the number of lines with errors

    LWORD   slist_size()

        Returns the number of statements in the pattern

    PAT_HDR_REC *write_pattern (F_STRM &obj, STS &)
    
        Creates and writes into the pattern object file
        the pattern header followed by the pattern related
        information as defined for the file format.

    VOID  count_symbols();

        Assigns unique numbers to patterns declared symbols and formats

    VOID  fill_tc_globals(STS &sts)
           
        Fills out the PM_HEADER structure with pattern information 
        for TC.

    VOID write_pattern_header(PAT_HDR_REC *pat_hdr, STRM &obj, STS &sts)

        Writes the pattern header into object file.

    VOID write_pattern_data (PAT_HDR_REC *pat_hdr, F_STRM &obj , STS &sts)

        Writes the pattern related information into object file.  Updates 
        the offsets of each item in the pattern header.

    VOID write_pattern_data (STRM &strm, , STS &sts)

        Writes the pattern related information to the specified strm.  Does 
        not update the offsets in the pattern header. 

    VOID reload_pattern_data (STRM &strm, STS &sts);
 
        Writes modified pattern information to the specified strm.  Should be 
        used when reloading a pattern that is currently loaded.  Incrementally 
        loads what is possible, reloads the rest. 

    VOID write_chan_list(STRM &obj, STS &sts);

        Writes into object file the list of pin numbers defined
        in pattern header.

    VOID write_ucode_list(STRM &obj, STS &sts);

        Writes into object file the list of ucodes defined
        in pattern header.

    VOID write_wcm_table(STRM &obj, STS &sts);
         
        Writes into object file the wcm table

    VOID write_acm_table(STRM &obj, STS &sts);
         
        Writes into object file the acm table

    VOID write_cpm_data (BOOL side, STRM &obj, STS &sts);

        Writes into object file cpm data side A or B record

    VOID incr_load_cpm_data (VECT_INFO_LL &cpm, BOOL side, STRM &obj, STS &sts)
 
        Writes the cpm data in 'cpm' to the specified strm. 
 
    VOID write_dpm_data (BOOL side, STRM &obj, STS &sts);

        Writes into object file dpm data side A or B record

    VOID incr_load_dpm_data (VECT_INFO_LL &dpm, BOOL side, STRM &obj, STS &sts)
 
        Writes the dpm data for the modified dpm vectors to the specified strm. 

    VOID write_cpm_mcode(STRM &obj, STS &sts);

        Writes cpm microcode record into the object file.

    VOID incr_load_cpm_mcode (VECT_INFO_LL &cpm, STRM &obj, STS &sts)
 
        Writes modified cpm vectors into the object file

    VOID write_dpm_mcode(STRM &obj, STS &sts);

        Writes dpm microcode record into the object file.

    VOID incr_load_dpm_mcode (VECT_INFO_LL &dpm, STRM &obj, STS &sts)
 
        Writes the microcode of each of the list of modified dpm vectors. 

    VOID write_label_table(STRM &obj, STS &sts);

        Writes into object file the label table 

    VOID write_expr_table(STRM &obj, STS &sts);
        
        Writes into object file the expression table 

    VOID write_dsp_mcode(OBJ_REC_TYPE rec_type, STRM &obj, STS &sts)
    
        Writes into object file dsp microcodes

    VOID incr_load_dsp_mcode (VECT_INFO_LL &cpm, OBJ_REC_TYPE rec_type, 
                              STRM &obj, STS &sts)
    
        Writes incremental changes to the specified ucode

    COUNT dsp_channels(WORD chan_list[], UCODE_TYP ucode_typ);
    
        Creates a list of pin numbers for object file

    VOID  find_num_stmt();
    
        Calculates the number of statements in the pattern.        

    VOID  find_name();
    
        Fills in pattern name information of the PM_HEADER structure 
        for this pattern.

    LCOUNT num_cpm_vectors();
    
        Calculates the number of cpm vectors in the pattern.        

    LCOUNT num_dpm_vectors();

        Calculates the number of dpm vectors in the pattern.        

    VOID   write_sym_tbl (F_STRM &obj, STS &sts);

        Writes into an object file a symbol table for a module or pattern.

    VOID   write_fmt_tbl (F_STRM &obj, STS &sts);

        Writes into an object file a format table for a module or pattern.

    VOID   write_pat_text (F_STRM &obj, STS &sts);

        Writes pattern statements record into the object file

    VOID   read_pat_data(OBJ_STMTS_DATA &stmts_data, OBJ_TBLS &pat_obj_tbls, /*PM_HEADER &pm_header,*/ F_STRM &obj, STS &sts);
        
        Reads pattern data from an object file.

    VOID read_po_pattern (BOOL mod, F_STRM &obj, F_STRM &inp, PAT_HDR_REC_CXX *pat_hdr, STS &sts)

        Recreates the pattern from the module object file.

    VOID recr_stmt(TEXT *stmt, INT stmt_len, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts);

        Recreates the statement from the information read from an object file 

    PAT_DATA *recr_cpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 

        Recreates the CPM vector statement information read from an object file.

    PAT_DATA *recr_dpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 

        Recreates the DPM vector statement information read from an object file.

    VOID        update_pm_header(STS &sts) 
 
        Updates the pattern manager header associated with this pattern to reflect the 
        current state of the pattern.  This must be done before writing the header with 
        write_pm_header().

    VOID write_pm_header (STRM &strm, STS &sts)
 
        writes the pattern manager header associated with the pattern to the specified 
        strm.  update_pm_header(STS &sts) should be called before doing this. 

    VOID read_vector_data (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts) 
 
        Reads the compiled data for each vector in the pattern into the vector.  The 
        varying data area is assummed to be already allocated

    VOID read_vms20_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
 
        reads in the vms20 microcode for all of the vms20 channels in the pattern

    VOID read_vms8_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
 
        reads in the vms8 microcode for all of the vms8 channels in the pattern

    VOID read_spgs_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
 
        reads in the spg send microcode for all of the spg send channels in the pattern

    VOID read_spgr_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts) 
 
        reads in the spg receive microcode for all of the spg receive channels in the pattern

    VOID incr_load_vects (VECT_INFO_LL &cpm, VECT_INFO_LL &dpm)
 
        builds the lists of modified cpm and pm vectors used for incremental 
        loading 

    INT dump_errors(STRM &strm = strm_sdout)

        Writes out descriptions of errors in pattern statements in the
        style used with -batch compiles.  Returns the number of errors
        dumped.                                           

    TEXT *inquire_format (TEXT ch)

        Returns a one-line description of a format character for use
        by editor routine 'inform' when user clicks on a format character 
          
    TEXT *inquire_ssd_format (TEXT ch)

        Same as inquire_format but for an ssd format character.

    VOID unload (VOID)

        Asks the TC to unload the pattern.  Assumes the pattern is loaded.

    WORD  resolve_expression (E_REF_LIST *expr, LWORD cur_adr, LWORD cpm_start, LWORD dpm_start, STS &sts)

        Given an e_ref_list [expression] and using the [hopefully updated] values
        of the label offsets, this method will return the value of the expression.
        This method is only intended to be called from create_image, but if we
        ever get a C++ compiler for the TC it could be used there also.

    LWORD write_wcm_image (STRM &image1, LWORD wcm_load_adr, WORD wca_mux_off, PM_HEADER *image2, STS &sts)
   
        Controls writing the WCM data to the STRM image.  Writes both A and B data as
        well as calculating load addresses based on a starting address of 'wcm_load_adr'

    VOID write_cpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
    VOID write_dpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)

        Controls writing the cpm/dpm microcode data to the image file.  This differs from
        writing the object in that all expressions and label references are resolved
        and patched before the microcode is written.  Any reference to external 
        [other pattern] labels are resolved as zero!

    VOID print_label_vals(BOOL pr_scrn, BOOL lbl, STRM &lbl_file, PAT_IMAGE_ARGS *args)

        Once the label offsets have been updated, this method will print out the
        values of the labels given the load addresses in args.

    VOID        write_vms_blk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS],
                 BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *oadrs, WORD mux_in_off, WORD mux_out_off, STRM &strm, STS &sts) 

        Writes out vms input block tables.  It allocates the output block addresses as
        it comes across them in traversing the input blocks.

    VOID        write_vms_mblk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD vms_adrs[NO_DSP_PINS],
                  BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *ibadrs[NO_DSP_PINS], WORD mux_in_off, WORD mux_meas_off, STRM &strm, STS &sts) 

        Writes out the vms8 measure block images for the make image command.
    VOID        write_vms_mcode_image(OBJ_REC_TYPE rec_type, WORD *pin_list, 
                                         WORD *vms_adrs[NO_DSP_PINS], WORD mux_in_off, STRM &obj, STS &sts)
                                        
        Writes out the vms microcode... resolving addresses of input & measure blks
   
    LCOUNT statement_to_offset (PAT_STMT *s = NULL); 
        Given the address of a statement, returns the offset of the statement
        in the control or data pattern that contains it.  If 's' is NULL, 
        the current statement is assumed.  Returns -1 if the statement is not
        a vector. 

    -- Errorcount methods
    INT error_count (VOID)  -- returns number of errors in pattern
    VOID incr_errors (VOID) -- increases number of errors by one
    VOID decr_errors (VOID) -- decreases number of errors by one
    VOID clear_errors (VOID) -- sets error count to zero 


    PIN_DATA *parse_format_chars (COUNT char_num)

        Returns the address of a PIN_DATA object corresponding to the
        format character number char_num in the current statement.

    TEXT *stmt_attr (PAT_STMT *s, BOOL current);

        Returns the attributes for the specified statement. 

    TEXT *line_attributes(TEXT *buf, LCOUNT start_offset, 
                          LCOUNT num_lines, STS &sts);

        Returns in "buf" a string containing the stmt attributes starting at the
        stmt that is "start_offset" from the current stmt and continuing for 
        "num_lines" stmts.  Attributes for each line are separated by newlines.
  

SEE ALSO 
    lman pat_info 
    lman pat_stmt 
    lman pat_data
    lman decl 

KEYWORDS 
    pat_buff    - pattern buffer statement incrementality 
 
REVISION HISTORY 
    97-06-02    bobg    SPR 10363: write_ascii_to_file() now returns LCOUNT.
    97-04-22    bobg    SPR 10203: Added stmt_err(), stmt_attr(), and 
                          line_attributes().  
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    96-06-27    rfw     SPR-8897 Added STS &sts arg to update_pm_header and
                        fill_tc_globals to handle
                        bad pattern file errors from ltx2 routines
    95-06-20    alb     added find_string, StopFunct type
    03-16-95    Ken     Changed decl of print_label_vals to add npr flag
    28-Jan-94   alb     added top_s(), set_mark()
    12-06-94    Leo     changed return type of add to STS &. All the old usages of
                        add should still work because they were VOID.
    23-Sep-94   alb     added additional parameters to inquire_format
    03-31-94    Leo     added write_ascii_to_file
	02-14-94    alski   Added some love from Cupid and removed quote chars that
	                    cause problems on the Sun.
	11-26-93    alb     added inquire_ssd_format
    11-24-93    alb     added parse_format_chars
    11-11-93    alb     constructor: changed type of second argument 
                        from WORD to COUNT, same with member pat_num
    10-12-93    Ken     Changed prototype for "write_vcm_image"
    10-09-93    Ken     Changed prototype for "write_vms_mcode_image"
    07-31-93    alb     Added errorcount and related inlines
    07-26-93    jhp     Added pat_no parameter to constructor
    07-21-93    jhp     Added line parameter to err_msg and added continuation_check()
    06-29-93    alb     Added statement_to_offset, reset_cs args to
                        find_c/dpm_vect
    06-08-93    JHP     Added parameter to recr_stmt()
    05-27-93    Ken     Added argument to resolve_expression
    05-13-93    JHP     Added incr_load_dsp_mcode()
    03-22-93    Ken     Added write_vms_blk_image
    03-22-93    Ken     Added write_wcm_image, resolve_expression, write_wcm_image 
                              write_cpm_mcode_image, write_dpm_mcode_image, print_label_vals
    01-27-93    alb     added unload()
    12-11-92    Ken     Removed modified(), loaded(), inc_load_ok() & clear_mod()
                        because these are now included in the inc_load class
    12-17-92    alb     Added inquire_format
    10-23-92    alb     Added dump_errors() 
    03-08-92    JHP     Added reload_pattern_data(), incr_load_cpm_data(), 
                        incr_load_dpm_data(), incr_load_cpm_mcode(), 
                        incr_load_dpm_mcode(), read_vector_data(),  
                        read_vms20_ucode(), read_vms8_ucode(), read_spgs_ucode(),
                        read_spgr_ucode(), incr_load_vects() and clear_mod()
                        Changed recr... methods to read from a strm rather than 
                        from memory.
    03-02-92    Ken     Added delete_chan method
    16-Dec-91   JHP     Changed F_STRM to STRM
    29-Oct-91   JHP     Added set_pat_name() and pb_new().  Deleted the global
                        pattern table it is now part of prog_info
    05-Sep-91   EYM     added object file routines.                        
    04-Sep-91   EYM     added slist_size() method to get the number of stmt in the pattern
    30-Aug-91   JHP     added at_top(), at_bottom(), mark(), marked(), find(), 
                        find_error(), find_cpm_vect(), find_dpm_vect(), 
                        find_label(), line_no(), line_pos(), cur_txt(),  
                        ripple(), set_ripple(), err_msg(), cur_err(), next_pat(), 
                        readonly(), write_ascii() and err_cnt()
    29-Jul-91   JHP     Changed outer_scope to be a pointer rather than a member 
                        Deleted pat_scope.  When outer_scope is now allocated 
                        in the constructor the PAT_SCOPE pdata is also allocated.
    30-Jun-91   JHP     Added support for modules
    09-Jun-91   JHP     Added full comments
    02-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC
 
#ifndef PAT_BUFF_HXX
#define PAT_BUFF_HXX 

#ifndef PAT_STMT_HXX
#include <util/ltx_trans_path.h>
#include "include/pat_stmt.hxx"
#endif 
#ifndef PAT_INFO_HXX
#include "include/pat_info.hxx"
#endif 
#ifndef STRM_HXX
#include "include/strm.hxx"
#endif
#ifndef TBL_HXX 
#include "include/tbl.hxx" 
#endif

#include "include/obj_record_type.h"
#include "include/inc_load.hxx" 
#include "include/hdr_data.hxx"
 
const WORD MAX_STMT_MARK = 5;        // maximum number of statements that can be marked
struct MARK { 
    PAT_STMT    *stmt;      // pointer to marked statement 
    INT         pos;        // position in statement at time of mark 
    };  

typedef BOOL (*StopFunct)();

class PAT_STATE;  
class STMT_OBJ_ENTRY;
class PAT_HDR_REC_CXX;
typedef struct pat_hdr_rec PAT_HDR_REC;
typedef struct obj_stmts_data OBJ_STMTS_DATA;
typedef struct obj_tbls OBJ_TBLS;
typedef struct text_header TEXT_HEADER;

// 
// Pattern buffer flags 
// 
const WORD PB_READONLY = 0x0001;        // pattern buffer is readonly
const WORD PB_NEW      = 0x0002;        // TC does not know about this pattern
                                        // buffer
const WORD PB_MAX_FLAG = PB_NEW;        // maximum flag, so that pmod_buff
                                        // can use this flag word too

class PAT_BUFF : public PAT_INFO { 
protected:
    WORD            flags;           
    PAT_STMT_DLL    slist;          // pattern statement list 
    PAT_STMT        *cs;            // current statement in pattern 
    PAT_STMT        *outer_scope;   // statement used for outermost scope of 
                                    // pattern
    BOOL            debug;          // print debug information
    COUNT           pat_num;        // number that identifies this pattern
    PSYM            *pat_name;      // pointer to symbol declared by the active
                                    // dp_pattern statement
    MARK            mark_arr[MAX_STMT_MARK]; 
                                    // points to the statement that corresponds 
                                    // to mark

    BOOL            ch_ripple;      // boolean used to keep track of whether or not the 
                                    // last change (modify, add, or del) caused changes 
                                    // to other statements
    INT             errorcount;    // number of statements (slist) with errors 
    PAT_STMT    *following_scope (PAT_STMT *);
    VOID        scope_check (PAT_STMT *s);
    LCOUNT      calc_stmt_num (PAT_STMT *stmt);
    VOID        continuation_check (BOOL force, BOOL goto_prev);
public: 
    INC_LOAD        inc_load;       // keeps track of information necessary for 
                                    // incremental loading

    PAT_BUFF (PMOD_BUFF *mod_buff = NULL, COUNT pat_no = -1);
     ~PAT_BUFF();
    STS         &add (const TEXT *stmt); 
    VOID        insert (const TEXT *stmt);
    VOID        modify (TEXT *stmt); 
    VOID        del(); 
    TEXT        *next();     
    TEXT        *prev(); 
    TEXT        *top(); 
    TEXT        *bottom();
    BOOL        empty()
                    { return (slist.empty()); }
    BOOL        at_top() 
                    { return (slist.head() == cs); } 
    BOOL        at_bottom() 
                    { return (slist.tail() == cs); }
    VOID        dump_listing (STRM &strm = strm_stdout);
    VOID        dump_scope (STRM &strm = strm_stdout);
    VOID        dump_stmts (STRM &strm = strm_stdout);
    VOID        resize_vect_use_set (INT increase);
    VOID        header_change();
    VOID        recompile_bit (INT bit);
    VOID        recompile_set (KSET &set);
    virtual VOID cross_check (BOOL verbose = NO);
    VOID        new_pat_state (PAT_STATE &pstate); 
    VOID        restore_pat_state (PAT_STATE &pstate);
    virtual VOID update_bit_decls();
    virtual VOID update_label_nums();
    PAT_STMT    *cur_s() 
                    { return (cs); }
    VOID        set_pat_name (PSYM *sym)
                    { pat_name = sym; }
    virtual TEXT *name()
                    { return ((TEXT *)(pat_name ? pat_name->name() : "noname")); }
    WORD        pat_no() 
                    { return (pat_num); }
    VOID        pat_no(WORD p_num)
                    {pat_num = p_num; }
    PAT_BUFF    *next_pat() 
                    { return ((PAT_BUFF *)nxt); }
    VOID        mark (INT id, INT pos); 
    BOOL        marked (INT id) 
                    { return (mark_arr[id].stmt == cs); }
    TEXT        *find (INT id);
    BOOL        find_error (BOOL buff_top); 
    BOOL        find_string (TEXT *string, BOOL ignore_case,
                             BOOL buff_top, StopFunct stop = NULL);
    BOOL        find_cpm_vect (LCOUNT vect, BOOL reset_cs = YES); 
    BOOL        find_dpm_vect (LCOUNT vect, BOOL reset_cs = YES); 
    VOID        find_label (TEXT *label, LCOUNT offset, STS &sts);

    //aln_rebase -- to get rid of WS6 warnings
    virtual PSYM_LABEL *find_label (WORD label) {return PAT_INFO::find_label(label);}
        
    LCOUNT      line_no()
                    { return (slist.index (cs) + 1); }
    LCOUNT      line_no (INT id);
    LCOUNT      line_pos (INT id);
    TEXT        *cur_txt() 
                    { return (cs ? cs->txt : (TEXT *) NULL); }
    BOOL        ripple() 
                    { return (ch_ripple); }
    VOID        set_ripple() 
                    { ch_ripple = YES; }
    TEXT        *err_msg (INT &pos, INT &line);
    BOOL        cur_err();
    BOOL        stmt_err(PAT_STMT *s);
    BOOL        readonly () 
                    { return (flags & PB_READONLY); } 
    VOID        readonly (BOOL val) 
                    { 
                    if (val) 
                        flags |= PB_READONLY; 
                    else 
                        flags &= ~PB_READONLY; 
                    }
    BOOL        pb_new()
                    { return (flags & PB_NEW); }
    VOID        pb_new (BOOL val)
                    {
                    if (val)
                        flags |= PB_NEW;
                    else
                        flags &= ~PB_NEW;
                    }
    virtual VOID write_ascii (STRM &strm, STS &sts);
    LCOUNT      write_ascii_to_file (FILE *fp);
    INT         err_cnt(); 

    // inlines for manipulating errorcount member
    INT         error_count()
                    { return errorcount; }
    VOID        incr_errors ()
                    { errorcount ++; }
    VOID        decr_errors ()
                    {
                    if (errorcount > 0)
                        errorcount --;
                    }
    VOID        clear_errors ()
                    { errorcount = 0; }

    LWORD   slist_size()
                {return(slist.size());}  

    PAT_STMT *top_s()
                { return slist.head(); } 

    VOID set_mark (PAT_STMT *s, INT id)
                {  
                mark_arr[id].stmt = s;
                mark_arr[id].pos = 0;
                }

    PAT_HDR_REC *write_pattern (F_STRM & obj, STS &sts);
    COUNT       dsp_channels(WORD chan_list[], UCODE_TYP ucode_typ);
    VOID        count_symbols();
    VOID        fill_tc_globals(STS &sts);
    VOID        write_pattern_header(PAT_HDR_REC *pat_hdr, STRM &obj, STS &sts);
    VOID        write_pattern_data(PAT_HDR_REC *pat_hdr, F_STRM &obj , STS &sts);
    VOID        write_pattern_data (STRM &strm, STS &sts);
    VOID        reload_pattern_data (STRM &strm, STS &sts);
    VOID        write_chan_list(STRM &obj, STS &sts);
    VOID        write_ucode_list(STRM &obj, STS &sts);
    VOID        write_wcm_table(STRM &obj, STS &sts);
    VOID        write_acm_table(STRM &obj, STS &sts);
    VOID        write_ssd_data (OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts);
    VOID        incr_load_ssd_data (VECT_INFO_LL &cpm, OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts);
    VOID        write_cpm_data (BOOL side, STRM &obj, STS &sts);
    VOID        incr_load_cpm_data (VECT_INFO_LL &cpm, BOOL side, STRM &obj, STS &sts);
    VOID        write_dpm_data (BOOL side, STRM &obj, STS &sts);
    VOID        incr_load_dpm_data (VECT_INFO_LL &dpm, BOOL side, STRM &obj, STS &sts);
    VOID        write_cpm_mcode(STRM &obj, STS &sts);
    VOID        incr_load_cpm_mcode (VECT_INFO_LL &cpm, STRM &obj, STS &sts);
    VOID        write_dpm_mcode(STRM &obj, STS &sts);
    VOID        incr_load_dpm_mcode (VECT_INFO_LL &dpm, STRM &obj, STS &sts);
    VOID        write_label_table(STRM &obj, STS &sts);
    VOID        write_expr_table(STRM &obj, STS &sts);
    VOID        write_dsp_mcode(OBJ_REC_TYPE rec_type, STRM &obj, STS &sts);
    VOID        incr_load_dsp_mcode (VECT_INFO_LL &cpm, OBJ_REC_TYPE rec_type, STRM &obj, STS &sts);
    VOID        find_num_stmt();
    VOID        find_name();
    LCOUNT      num_cpm_vectors();
    LCOUNT      num_dpm_vectors();
    VOID        write_sym_tbl (F_STRM &obj, STS &sts);
    VOID        write_fmt_tbl (F_STRM &obj, STS &sts);
    VOID        write_pat_text (F_STRM &obj, STS &sts);
    VOID        read_pat_data(OBJ_STMTS_DATA &stmts_data, OBJ_TBLS &pat_obj_tbls, /*PM_HEADER &pm_header,*/ F_STRM &obj, STS &sts);
    VOID        read_po_pattern (BOOL mod, F_STRM &obj, F_STRM &inp, PAT_HDR_REC_CXX *pat_hdr, STS &sts);
    VOID        recr_stmt(TEXT *stmt, INT stmt_len, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts);
    PAT_DATA    *recr_cpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry);
    PAT_DATA    *recr_dpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry);
    VOID        update_pm_header(STS &sts);
    VOID        write_pm_header (STRM &strm, STS &sts);
    VOID        delete_chan (WORD chan);
    VOID        read_vector_data (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr, STS &sts);
    VOID        read_vms20_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts);
    VOID        read_vms8_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts);
    VOID        read_spgs_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts);
    VOID        read_spgr_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr, F_STRM &obj, STS &sts);
    INT         dump_errors (STRM &strm = strm_stdout); 
    TEXT       *inquire_format (TEXT ch, TEXT *buffer, COUNT buffer_size); 
    TEXT       *inquire_ssd_format (TEXT ch, PIN_DATA *pin_data = NULL);
    VOID        unload (VOID); 
    WORD        resolve_expression (E_REF_LIST *expr, LWORD cur_adr, LWORD cpm_start, LWORD dpm_start, STS &sts);
    LWORD       write_wcm_image (STRM &image1, LWORD wcm_load_adr, WORD wca_mux_off, PM_HEADER *image2, STS &sts);
    VOID        write_cpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts);
    VOID        write_dpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts);
    VOID        print_label_vals(BOOL pr_scrn, BOOL lbl_f, STRM &lbl_file, VOID *args);
    VOID        write_vms_blk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS],
                  BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *oadrs, WORD mux_in_off, WORD mux_out_off, STRM &strm, STS &sts);
    VOID        write_vms_mblk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS],
                  BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *ibadrs[NO_DSP_PINS], WORD mux_in_off, WORD mux_meas_off, STRM &strm, STS &sts);
    VOID        write_vms_mcode_image(OBJ_REC_TYPE rec_type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS], WORD mux_in_off, STRM &obj, STS &sts);
    LCOUNT      statement_to_offset (PAT_STMT *s = NULL);
    PIN_DATA   *parse_format_chars (COUNT char_num);
    const char       *stmt_attr (PAT_STMT *s, BOOL current);
    TEXT       *line_attributes(TEXT *buf, LCOUNT start_offset, 
                                LCOUNT num_lines, STS &sts);
    

  //pattern load state
    VOID        incr_load_vects (VECT_INFO_LL &cpm, VECT_INFO_LL &dpm);
    };
 
struct PAT_STATE 
    { 
    PAT_INFO    *pc_info; 
    PAT_BUFF    *pat_buff; 
    };
 
extern PAT_BUFF *pat_buff; 
  
DEFINE_LL (PAT_BUFF);
 
DEFINE_TBL (PAT_BUFF);
 
#endif
