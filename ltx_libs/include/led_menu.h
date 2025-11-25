/* include file for led_menu.c 
 *  97-05-30    sgorin  SPR 10449: New prototype for update_modules_list(), so
 *                      that a module can be replaced.
 *  97-04-10    sgorin  Deleted prototype of update_rtn_menu().
 *                       Added prototypes for delete_from_routine_list() and
 *                       add_to_routine_list().
 *  95-04-18    alb     Added prototype of update_rtn_menu
 *  03-Feb-95   alb     Added prototype for get_pattern_decl
 *  11/24/93    alski   Changed prototype of popup_item.
 *  11/15/93    alski   Added the popup_item function
 *  11/19/91    Ruth    TASK FORCE ANSI
 *  02/01/91    Ruth    created for ansi
*/  
#ifndef LED_MENU_H
#define LED_MENU_H  

#include <util/ltx_trans_path.h>
#include "include/psym.hxx"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern BOOL popup_item (TEXT *szItemName, TEXT *szArgs [], COUNT cArgs);
extern TEXT *get_cmdf (VOID);  
extern TEXT *get_help_path (VOID);
extern TEXT *get_help_path_root (TEXT *root); 
extern BOOL is_dir(FAST TEXT*);
extern  TEXT *unformat_dir_entry (char *fname) ;
extern TEXT *get_rtn_name (VOID);
extern VOID syntax_menu (VOID);
extern BOOL inform (char *id, BOOL explain);
extern BOOL get_new_val (TEXT *buf, SYMBOL *sym, TEXT *id);
extern VOID led_popdown_all (VOID);
extern VOID led_previous (VOID);  
extern PSYM *get_pattern_decl (TEXT *buf, TEXT *id);  
extern VOID update_modules_list (char *deletem, char* add);
extern VOID add_to_routine_list(void);
extern VOID delete_from_routine_list(void);

#else /* not_LTX_PROTOTYPES */ 
extern BOOL popup_item ();
extern TEXT *get_cmdf (); 
extern TEXT *get_help_path ();
extern TEXT *get_help_path_root (); 
extern BOOL is_dir ();
extern TEXT    *unformat_dir_entry () ;
extern TEXT    *get_rtn_name ();   
extern VOID syntax_menu ();
extern BOOL inform ();  
extern BOOL get_new_val ();  
extern VOID led_popdown_all ();
extern VOID led_previous (); 
extern PSYM *get_pattern_decl ();

#endif                            


#ifdef  _LTX_CXX
    }
#endif 
#endif


