/* for edbuffs.cxx
 *
 *  02-05-23    ming    Changed FLIST to use LL. -- ALIGNMENT project
 * 2/26/2002    mrose   replaced global variable legal_exit with method
 *                      exit_legally()
 *  97-04-03    jtao    Modified display_line().
 *  97-01-14    jtao    SPR 7340 - added window_resize_callback in display_line().
 *  96-04-30    lembo   SPR 6741,8348 - Added exit_handler, legal_exit.
 *  22-Feb-96   dano    Added led_crash.  Removed unused ifdef'd code.
 *  20-Sep-94   alb     Changed prototype for led_quit and user_keys
 *  29-Aug-94   alb     Removed argument from led_start, added prototype for
 *                      user_keys
 *  07-14-94    Ken     Added batch_stdin_cmds declaration
 *  02-July-94  alb     Added prototype for createEdbuffName
 *  06/08/94    alski   Changed add_buff to accept a template file.
 *  05/06/94    alski   Changed the prototype for add_buff to include whether
 *                      the buffer being added is a function or a procedure.
 *  12/15/93    alski   Removed all apollo specific stuff. 
 *  11/29/93    alski   Added remove_mod_buff_from_banner() and
 *                      remove_edbuff_from_banner().
 *  11/24/93    alski   Added put_mod_buff_in_banner and put_edbuff_in_banner.
 *  11/11/93    alski   Added the prototypes for display_buffer_list.
 *  10/18/93    alski   Added the prototypes for led_start.
 *  10/17/93    alski   Added the prototypes for redisplay_att.
 *  10/14/93    alski   Added the prototypes for led_set_title.
 *  10/13/93    alski   Added the prototypes for led_quit.
 *  09/02/93    alb     spr 4330: added BOOL parameter to save_cmd()
 *  10/31/91    EYM     Put include/screen.h after include/dialog.h
 *  02/05/91    Ruth    Created for ansi and c++
*/


#ifndef TW_H 
#define TW_H 

#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/fnlist.hxx" 

#include <setjmp.h>
#include "include/udm.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern BOOL   put_edbuff_in_banner (EDBUFF *eb);
extern BOOL   put_mod_buff_in_banner (MOD_BUFF *mbuff);  
extern VOID   createEdbuffName (MOD_BUFF *mbuff, TEXT *routine_name,
                                TEXT *display_name);
extern MOD_BUFF *findUniqueModule (const char *module_name);
extern BOOL   remove_edbuff_from_banner (EDBUFF *eb);
extern BOOL   remove_mod_buff_from_banner (MOD_BUFF *mbuff);
extern VOID   display_buffer_list (BOOL bPopup);
extern VOID   led_start (VOID);
extern VOID   user_keys ();
extern VOID   redisplay_att (STMT *s);
extern VOID   led_set_title (VOID);
extern BOOL   led_quit (BOOL ok_to_quit=YES);
extern VOID   get_ed_args (INT argc, TEXT **argv, const char  **debug_usage_text);
extern VOID   init_ed (FNLIST *fl, const char **sp, ...);
extern VOID   create_cadence_debug_window (void);
extern VOID   new_window (COUNT window);
extern VOID   refresh_screen (TBOOL *unobs, TBOOL *moved);
extern VOID   null_proc (TBOOL arg1, TBOOL arg2);
extern VOID   shift_screen (COUNT offset);
extern VOID   display_pos (COUNT pos);
extern const char *save_cmd (TOK_LINE *line, BOOL *nowrite);
extern TEXT   *translate_cmd (char *program_name, LWORD flags, char *alt_save_path);
extern VOID   set_attribute (COUNT line, TEXT *str);
extern COUNT  display_line (BOOL page_change);
extern COUNT  ed_lines (void);
extern VOID   pop (void);
extern VOID   add_buff (const char *str, EDBUFF *ed_buffs, BOOL tmplt,
                        TEXT *tmplt_file);
extern VOID   del_edbuff (EDBUFF *eb, EDBUFF *rb);
extern EDBUFF *new_edbuff (const char *name, const char *btxt, const char *cline);
extern VOID   get_buff (TEXT *name, EDBUFF *ed_buffs);
extern EDBUFF *find_buffer (const char *name, EDBUFF *ed_buffs);
extern VOID   list_buff (EDBUFF *ed_buffs, const char *prefix);
extern TEXT   *readonly_buff (BOOL ro);
extern TEXT   *ro_toggle (void);
extern VOID   display_buff (EDBUFF *eb);
extern VOID   save_edbuff_vars (EDBUFF *edbuff);
extern VOID   banner_name (EDBUFF *eb, const char *name, const char *txt);
extern VOID   establish_fault_handler (BOOL handlers);
extern VOID   led_crash (const char *format, ...);
extern VOID   signal_editor_err_handler (int sig);
extern VOID   sigapollo_editor_err_handler (LCOUNT sig, LCOUNT code);
extern VOID   exit_legally (int status);
extern VOID   save_modified_file (const char *);
extern VOID   ed_usage (const char **usage_text, BOOL debug_usage);
extern VOID   exit_handler (VOID);

extern jmp_buf editor_recovery_jmp;
extern TBOOL w_obscured;
extern TBOOL w_moved;
extern TEXT ed_help_dir[];
extern PASCAL_SET keyset[];
extern PASCAL_SET buttons[];
extern TEXT white_space[];
extern TEXT delims[];
extern COUNT ufid;
extern COUNT gfid;
extern COUNT cfid;
extern COUNT att_fid;
extern COUNT bfid;
extern TEXT font_dir[];
extern TEXT normal_font[];
extern TEXT error_font[];
extern TEXT banner_font[];
extern LINEB cline;
extern COUNT line;
extern COUNT pos;
extern BOOL  modified;
extern COUNT screen_shift;
extern WORD  buff_flags;
extern BOOL  insert;
extern EDBUFF *banners[];
extern COUNT  num_banners;
extern COUNT  max_banners;
extern LWORD  ban_date;
extern COUNT  delay;
extern COUNT  init_delay;
extern COUNT  slice;
extern COUNT  tab_stops;
extern BOOL   checking;
extern BOOL   debug_search;
extern BOOL   debug_cursor;
extern BOOL   debug_screen;
extern BOOL   debug_window;
extern BOOL   debug_modify;
extern BOOL   debug_color;
extern BOOL   debug_log;
extern BOOL   debug_log_ch;
extern BOOL   debug_input;
extern BOOL   debug_internal;
extern BOOL   debug_exec_only;
extern BOOL   conditional_input;
extern BOOL   input_rel_acq;
extern BOOL   create_pad;
extern BOOL   auto_close;
extern BOOL   screen_too_small;
extern TEXT   again_def[];
extern BOOL   batch_stdin_cmds;
extern BOOL   startup;
extern BOOL   dialog_waiting;
extern BOOL   dialog_menu;
extern BOOL   modify_line_waiting;
extern TEXT   logfile[];
extern BOOL   log_recover;
extern BOOL   cmd_logging;
extern BOOL   logging_out;    
extern FNLIST_LL search_path;
extern char *cmd_typ_names[];

#ifdef  _LTX_CXX
    }
#endif          

#endif
