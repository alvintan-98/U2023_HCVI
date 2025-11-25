/* for sd_parser.c
 *  00-11-01    yam     Added "add/del -tmlocal sms/dpro support" LTXun11457
 *  10-Aug-94   alam    moved prototype for tkn_units() to include/plot_subs.h
 *  02/04/91    Ruth    modified for ansi and c++
*/

#ifndef SD_PARSER_H 
#define SD_PARSER_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern BOOL     state_mach (TOK_LINE *line, STA_TYP *s, COUNT *fw, COUNT *dp, COUNT *base, WORD *flags, WORD *um, ARRAY_INFO **arr);
extern WORD     char_to_base (TEXT ch);
extern WORD     char_to_flags (TEXT ch);

/* T M L O C A L   p r o j e c t */
/* TML functions */

TML_SYMBOL_LIST_HEAD *TML_init_stat_ptr (VOID) ;
VOID TML_add_stat_item ( TML_SYMBOL_LIST_HEAD *head, TML_LIST *newlist ) ;

TML_LIST *TML_Resolve_Arg_To_Possible_List( TEXT *whole_string ) ;
VOID TML_Convert_Name_To_Sym ( TML_LIST *tmlist ) ;
VOID TML_Set_SDValue_To_Sym( TML_LIST **tmlist );
SYMBOL *TML_Get_Actual_Sym_From_TM(TML_ATOM *atom_in ) ;

// SD functions
SYMBOL_LIST_HEAD *TML_SD_create_dummy_symbol_list_head( TML_LIST *chmodlist  ) ;
VOID TML_SD_title_for_chmodlist ( TEXT *textbuf, TML_LIST *chmodlist ) ;
WORD TML_SD_WhichTM ( WORD tmid ) ;
VOID TML_SD_free_symbol_list_head( SYMBOL_LIST_HEAD *head ) ;
VOID TML_ascii_list (SYMBOL_LIST_HEAD *head_ptr) ;
VOID TML_ascii_stat_item (SYMBOL_LIST_HEAD *head_ptr, SYMBOL_LIST *item_ptr ) ;
    //COUNT TML_print_list (SYMBOL_LIST_HEAD *head_ptr, COUNT row_pos, 
    //                 COUNT col_pos, COUNT *scroll_row) ;
//VOID TML_Query_Var_To_TM (TYPE_LIST *generic_value, SYMBOL_LIST *item_ptr ) ;

// Array Functions
ANSI COUNT TML_print_list (SYMBOL_LIST_HEAD *head_ptr, COUNT row_pos, COUNT col_pos, COUNT *scroll_row) ; 
ANSI TYPE_LIST* TML_ascii_array_item (SYMBOL_LIST *item_ptr) ;
ANSI TYPE_LIST* TML_ascii_entire_array ( SYMBOL_LIST *item_ptr, DIM_LIST *dim) ;
BOOL TML_Query_Array_To_TM (SYMBOL_LIST *item_ptr, VOID *buf, LWORD bSize);
ANSI VOID TML_ascii_array_element (SYMBOL_LIST *item_ptr, TYPE_LIST *val ) ;
ANSI COUNT TML_print_array_item (SYMBOL_LIST *item_ptr, TYPE_LIST *vals, COUNT row, COUNT col ) ;
ANSI VOID TML_cat_name (TEXT *str, SYMBOL_LIST *item, TYPE_LIST* vals, COUNT col, COUNT columns,
                        COUNT col_width );
ANSI VOID TML_print_val (TEXT *str, SYMBOL_LIST *item, COUNT *row, COUNT col, TYPE_LIST *val) ;

extern BOOL TML_print_stat_item (SYMBOL_LIST_HEAD *head_ptr, SYMBOL_LIST *item_ptr, COUNT *row, COUNT col);
extern VOID TML_compute_array_maxes (SYMBOL_LIST *arr_item);
// Hardware rotine
BOOL TML_Get_Module_From_Channel ( TML_ATOM *atom_ch, TC_MOD_NAME_LIST *buf, LWORD bSize) ;
BOOL TML_Get_Module_For_DPRO_From_PG (TML_ATOM *atom_pg, LWORD *num_mod, TEXT ***mods);    
BOOL TML_Get_Var_From_Channel ( TML_ATOM *atom_ch_mod,  TC_VAR_INFO_LIST *buf, LWORD bSize) ;
BOOL TML_Get_Var_For_DPRO_From_PG ( TML_ATOM *, LWORD *, DproVars **);   

TML_ATOM *TML_Create_Atom_From_TC_VAR_INFO ( TC_VAR_INFO *tc_var_info ) ;
TML_ATOM *TML_Create_Atom_From_DPRO_VAR_INFO (DproVars *dpro_var_info);
    
BASE_TYP TML_from_TM_to_ST ( WORD TM_type ) ;
WORD TML_from_ST_to_TM ( BASE_TYP ST_type ) ;
BASE_TYP TML_from_DV_to_ST ( WORD TM_type ) ;
WORD TML_from_ST_to_DV ( BASE_TYP ST_type ) ;
ANSI VOID TML_assign_fw (TML_SYMBOL *s, COUNT *fw, COUNT *dp) ;
VOID TML_destroy_atom ( TML_ATOM **atom ) ;

BOOL TML_Set_Indexes_For_Array( TEXT *varname, TML_LIST *list) ;
INT  TML_Get_Indexes_For_Array( TEXT *varname, LCOUNT *n, LCOUNT *m );
INT TML_Get_Digit ( TEXT digit ) ;
LCOUNT TML_Convert_Str_To_N ( TEXT *str ) ;
BOOL TML_IsNumaric( TEXT chara ) ;
INT power( INT  Base,INT  n) ;
VOID TML_Replace_Atom_In_List( TML_LIST *list, TML_ATOM *org, TML_ATOM *sub ) ;

BOOL TML_IsBangThere( TEXT *text_tested ) ;
BOOL TML_Get_Option_For_Text( TEXT *varname, SYMBOL_LIST *sl ) ;
BOOL TML_Set_Text_Option( TEXT *varname, TML_LIST *list )  ;

    // Graphic
    SYMBOL_LIST_HEAD *TML_SD_create_dummy_symbol_list_head_for_g( TML_LIST *chmodlist  ) ;
    BOOL TML_Set_Graphic_Option( TOK_LINE *line, TML_LIST *list )  ;
    BOOL TML_Get_Option_For_Graphic( TOK_LINE *line, WORD *gt ) ;
    BOOL TML_Set_Default_Option( TML_LIST *list ) ;
    VOID TML_Create_Strings_From_tmmodule ( TEXT *textbuf, TML_ATTRIBUTE *attr ) ;
    TML_LIST *TML_append( TML_LIST *root_list, TML_LIST *branch_list );
    TML_ATOM *TML_Create_Atom_For_Delete( TEXT *tm, TEXT *ch, TEXT *mod, TEXT
                                          *var, int site = 1 ) ;
    
    TML_LIST  *TML_Create_Dull_List ( INT n ) ;

    BOOL TML_IsTMArgment( TEXT *text_tested ) ;
    BOOL TML_Resolve_Pinname_To_Pin_list(TML_ATOM *atom_pinname, TC_PIN_LIST *buf, LWORD bSize ); 


// Delete Functions
VOID TML_Delete (TML_LIST *dlt_list, TML_SYMBOL_LIST_HEAD *head ) ;
TML_ATOM *TML_Find_Atom_In_List( TML_ATOM *atom, TML_LIST *list ) ;
BOOL TML_IsNullChmodlist ( TML_LIST *list );
VOID TML_free( TML_ATOM *atom ) ;
BOOL TML_IsTMLArgument( TEXT *text_tested );

TML_LIST *TML_Get_Ch_List( TML_LIST *list_ch_num ) ;
TML_LIST *TML_Get_Mod_List( TML_LIST *list_ch, TML_ATOM *module_name ) ;
TML_LIST *TML_Get_Var_List( TML_LIST *list_ch_mod, TEXT *var_name, WORD varType ) ;
TML_LIST *TML_Get_Actual_Mod( TML_ATOM *atom_ch, TML_ATOM *atom_mod ) ;
TML_LIST *TML_Get_Actual_Var( TML_ATOM *atom_ch_mod, TEXT *atom_var, WORD varType ) ;
TML_LIST *TML_Interpret_Ch_Expression ( TML_atom *atom_pinname ) ;

VOID TML_str_strip ( TEXT *inputstr, INT position, TEXT *r_v ) ;
WORD TML_Convert_To_Tmid( TEXT *tm, TEXT *ch ) ;
WORD TML_Get_tmidbase ( TEXT *tm ) ;
WORD TML_Get_tmidoffset ( TEXT *ch ) ;
VOID TML_assign_ds ( SYMBOL *input_sym, DEF_FORMAT **output_ds ) ;
BOOL TML_IsArrayBracketThere( TEXT *text_tested ) ;

INT TML_Compare_Attribute_tmid_mod( TML_ATTRIBUTE *a, TML_ATTRIBUTE *b ) ;
INT TML_Compare_Attribute_var( TML_ATTRIBUTE *a, TML_ATTRIBUTE *b ) ;
BOOL TML_IsAtomArray( TML_ATOM *atom ) ;

/* Lisp functions */
TML_LIST *TML_parse_string ( TEXT *whole_string, const char *delimiter ) ;

    BOOL TML_Insert_Into_Chmodlist ( TML_LIST *chmodlist, TML_ATOM *atom ) ;
VOID TML_Insert_Before( TML_LIST *list, TML_ATOM *cur, TML_ATOM *newborn ) ;
    
VOID      TML_println ( TML_LIST *list ) ;
INT       TML_length ( TML_LIST *list ) ;
WORD      TML_type ( TML_ATOM *atom_to_be_tested ) ;
TML_ATOM *TML_last ( TML_LIST *list );
TML_ATOM *TML_car ( TML_LIST *list ) ;
TML_LIST *TML_cdr ( TML_LIST *list ) ;
TML_ATOM *TML_cadr ( TML_LIST *list );
TML_ATOM *TML_caddr ( TML_LIST *list ) ;

TML_ATOM *TML_cadddr ( TML_LIST *list ) ;
VOID TML_remove(  TML_ATOM **atom, TML_LIST *list ) ;

BOOL      TML_nullstrp( const char *text_to_be_tested ) ;
BOOL      TML_nullp( TML_ATOM *atom_to_be_tested );
BOOL      TML_nulllistp( TML_LIST *list_to_be_tested ) ;

TML_ATOM *TML_nthElement( TML_LIST *list, INT nth ) ;
    
/* basic functions */
TML_LIST  *TML_Create_Null_List ( VOID );
TML_ATOM  *TML_Create_Atom_From_TEXT ( const char *text_element );
    VOID TML_Copy_Pinname_Site_Data( TML_ATOM *dst, TML_ATOM *src );

    
VOID       TML_Add_Atom_To_List ( TML_LIST *list, TML_atom *atom ) ;
VOID       TML_destroy_listhead (TML_LIST *list ) ;
VOID       TML_destroy_list ( TML_LIST **list );

TML_ATTRIBUTE *TML_Create_Attribute( VOID )  ;
TML_LIST *TML_Create_chmodlist( TML_ATOM *attribute ) ;
TML_ATOM *TML_Create_Atom_From_List( TML_LIST *List ) ;
TML_SYMBOL *TML_Create_TML_SYMBOL( LWORD array_len, INT varname_len )  ;
TML_ATOM *TML_Duplicate_Atom ( TML_ATOM *org_atom ) ;
TML_SYMBOL *TML_Duplicate_Sym( TML_SYMBOL *org_sym ) ;
TML_LIST *TML_Duplicate_List( TML_LIST *org_list ) ;
TML_ATTRIBUTE *TML_Duplicate_Attribute( TML_ATTRIBUTE *org_attr ) ;



#else /* not_LTX_PROTOTYPES */ 
extern BOOL     state_mach ();
extern WORD     char_to_base ();
extern WORD     char_to_flags ();

/* T M L O C A L   p r o j e c t */
    
/* TML functions */
TML_LIST *TML_Resolve_Arg_To_Possible_List () ;
VOID TML_Convert_Name_To_Sym () ;

TML_LIST *TML_Get_Ch_List () ;
TML_LIST *TML_Get_Mod_List () ;
TML_LIST *TML_Get_Var_List () ;
TML_LIST *TML_Get_Actual_TM () ;
TML_LIST *TML_Get_Actual_Mod () ;
TML_LIST *TML_Get_Actual_Var () ;
TML_LIST *TML_Interpret_Ch_Expression () ;

TML_Convert_To_Tmid() ;
TML_Get_tmidbase () ;
TML_Get_tmidoffset () ;

    

/* List functions */
TML_LIST *TML_parse_string () ;
VOID      TML_println () ;
INT       TML_length () ;
WORD      TML_type () ;
TML_ATOM *TML_last ();
TML_ATOM *TML_car ();
TML_LIST *TML_cdr ();
TML_ATOM *TML_cadr ();
TML_ATOM *TML_caddr ();

TML_ATOM *TML_cadddr ();

BOOL      TML_nullstrp() ;
BOOL      TML_nullp();
BOOL      TML_nulllistp() ;
    
/* basic functions */
TML_LIST  *TML_Create_Null_List ();
TML_ATOM  *TML_Create_Atom_From_TEXT ();
VOID       TML_Add_Atom_To_List () ;
VOID       TML_destroy_listhead () ;
VOID       TML_destroy_list () ;


#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif








