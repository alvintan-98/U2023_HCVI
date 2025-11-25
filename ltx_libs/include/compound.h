/* include file for compound.c
 *                      
 *  96-08-01    bobg    SPR 9023: Changed delete_stmt() declaration; 
 *                        removed _LTX_PROTOTYPES ifdef's.
 *  95-12-27    sherryl SPR 7686 - added passing list of current ed buffs 
 *                        to duplicate_banner_name
 *  27-Feb-95   alb     added prototype for duplicate_banner_name
 *  01/28/91    RAH     created for ansi
*/

#ifndef COMPOUND_H
#define COMPOUND_H 
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern TEXT   current_tp_module[];

extern VOID   add_stmt (STMT *s, BOOL force, STMT_LIST *jmp_list);
extern VOID   compound_check (STMT *s);
extern STMT  *close_curr_stmt (STMT *s, STMT *scope, STMT *prev, BOOL *match);
extern VOID   delete_stmt(STMT *del, BOOL *compound, STMT_LIST **jmp_list);
extern VOID   remove_stmt (STMT *s, BOOL *compound, STMT_LIST **jmp_list);
extern STMT  *determine_scope (STMT *s);
extern VOID   parse_module (MOD_BUFF *mbuff, STMT *sq, WORD flags);
extern STMT  *close_stmt (STMT *s, STMT *scope, STMT *prev);
extern BOOL   bad_exec_position (STMT *s, LEX_VAL clev);
extern VOID   check_position (STMT *s, STMT *scope);
extern VOID   fix_jmp_list (STMT *s);
extern STMT  *jmp_scope (STMT *s, LEX_VAL *pst);
extern VOID   fix_old_jmp_list (STMT *s, STMT_LIST *jmp_list);
extern VOID   use_jmp_list (STMT_LIST *sl);
extern LWORD  special_buff (EDBUFF *eb); 
extern VOID   duplicate_banner_name (const char *name, TEXT *dupname, EDBUFF *edbuff);

#ifdef  _LTX_CXX
    }
#endif
#endif
