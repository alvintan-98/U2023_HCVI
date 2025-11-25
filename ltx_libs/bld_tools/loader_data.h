/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 */
 
/* loader_data.c -- The data file for the loader
 *
 * 93-09-15  swt  Ansified.
 *
 *
 *
 *
 *
 */       

/*
 * File data
 */

extern  FILE        *fp[];
extern  WORD         no_of_object_files;
extern  TEXT        *object_file[MAX_OBJ_FILE];
extern  WORD         obj_file;
extern  TEXT         output_file[MAXLEN_FILE_NAME];
extern  TEXT        *temp_output_file;
extern  LWORD        code_length;

/*
 * Error detection flags
 */

extern  BOOL         error_flag;
extern  TEXT         multi_def_sym[MAXLEN_SYMBOL_NAME];
extern  TEXT         undef_sym[MAXLEN_SYMBOL_NAME];
extern  WORD         no_undef_sym;
extern  WORD         no_multi_def_sym;


/*
 * symbol table data
 */

extern  WORD         no_seg_glb_sym;
extern  WORD         no_glb_sym;
extern  WORD         first_glb_sym;
extern  GLB_SYM_PTR  sym_tab[MAX_GLB_SYM];

extern  SYM_REF        *adr_ref_tab[MAX_SYM_REF];

extern  WORD         no_adr_ref;
extern  WORD         seg_xref_tab[MAX_SEG_REF];

extern  WORD         no_lcl_adr_ref;
extern  WORD         lcl_ref_tab[MAX_SEG_REF];


/* 
 * Code relocation data
 */ 

extern  BYTE        *code_buffer;
extern  WORD         code_size;
extern  WORD         origin;
extern  WORD         segment_address;

/*
 * xref flag
 */

extern  BOOL         xref;
extern  TEXT         xref_file[MAXLEN_FILE_NAME];
extern  BOOL         indx;
extern  TEXT         index_file[MAXLEN_FILE_NAME];
extern  TEXT        *temp_index_file;
extern  BOOL         cadence;
extern  TEXT         cadence_file[MAXLEN_FILE_NAME];
extern  BOOL         print_sym;
extern  TEXT         print_sym_file[MAXLEN_FILE_NAME];
extern  BOOL         smart_obj;
extern  TEXT         smart_obj_file[MAXLEN_FILE_NAME];
 
/*
 * loader type
 */

extern  WORD         adr_fld_off;
extern  WORD         machine_size;
extern  WORD         loader_type;
