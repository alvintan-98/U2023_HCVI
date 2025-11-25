// tmethod.hxx
// Include file for tmethod.cxx

// Revision History:
//
// 00-10-17  bobg     Initial coding.

#ifndef _TMETHOD_HXX 
#define _TMETHOD_HXX 

extern BOOL   belongs_to_cur_tmethod(SYMBOL *sym);
extern BOOL   parse_display_decl(STMT *s);
extern BOOL   parse_tmethod_decl(STMT *s);
extern BOOL   parse_tmethod_stmt(STMT *s, LEX_VAL s_type, LEX_VAL type_needed);
extern COUNT  tmethod_decl_error(STMT *s);

extern BOOL   parse_allocate(STMT *s, BOOL allocate);
extern VOID   parse_set_stored_state_ids(STMT *s, WORD dev);

extern VOID   p_log_param_error(BOOL func, STMT *s);

#endif // _TMETHOD_HXX
