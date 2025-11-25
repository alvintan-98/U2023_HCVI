/* This source file is the Property of LTX Corporation    */
/*    Copyright 1991 LTX Corporation, Westwood, MA        */
/*               All rights reserved                      */
 
/* include file for argument initialization and structures for
 * X11 version of LTX editor/Debugger
*/

/* REVISION HISTORY
 *
 *  97-07-08    bobg    Added editor_visible and want_whiz to editor_args. 
 *                      Added using_xserver.
 *  97-06-04    bobg    Changed global "fname" to "test_program".
 *  96-05-03    Ken     Added debug_text_widget flag.
 *  96-04-18    Ken     Added force rw and disable po chk debug flags
 *  95-01-24    sherryl SPR 8045 - added alternate_module_dir list to editor_args
 *  95-01-23    sherryl SPR 8053 - added save_cmd_enabled to editor_args
 *  02/14/94    alski   Removed some stuff that brought in Xos.h (bad!).
 *  02/25/91    Ruth    Initial creation
 */

#ifndef X_ED_INIT_H
#define X_ED_INIT_H

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/list.hxx"
#include <Xm/Xm.h>

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif                                        
extern TEXT test_program[MAX_PNAME];
extern TEXT tmp_dir[MAX_PNAME];
extern BOOL using_xserver;

/* extern BOOL   dialog_waiting;
extern BOOL   dialog_menu;
extern BOOL   modify_line_waiting;
extern EDBUFF *tmp_buff;
*/


/* structure to contain all editor arguments */
typedef struct 
    {
    Boolean     cmd_logging;
    Boolean     conditional_input;
    Boolean     input_rel_acq;
    Boolean     object;        
    Boolean     status_page;  
    Boolean     force_debug;  
    Boolean     build_info; 
    Boolean     chk_unsigned;
    Boolean     chk_index;
    Boolean     force_use_stmts;
    Boolean     shell_connect;
    Boolean     batch_vti;
    Boolean     module_mode;  
    Boolean     debug_search;
    Boolean     debug_cursor; 
    Boolean     debug_screen;
    Boolean     debug_input;  
    Boolean     debug_window;  
    Boolean     debug_modify;
    Boolean     debug_color;
    Boolean     debug_log; 
    Boolean     debug_log_a;
    Boolean     ndebug_log_a;
    Boolean     debug_log_ch; 
    Boolean     debug_signals;
    Boolean     debug_help;
    Boolean     debug_mode;  
    Boolean     debug_run; 
    Boolean     debug_exec;
    Boolean     debug_immed;
    Boolean     debug_proc;
    Boolean     debug_cdec;
    Boolean     fsp;
    Boolean     debug_sdisp;
    Boolean     debug_auto;
    Boolean     debug_mread;
    Boolean     debug_mwrite;
    Boolean     time_modules;
    Boolean     debug_sq;
    Boolean     help;
    Boolean     save_cmd_enabled;
    Boolean     debug_text_widget;
    Boolean     editor_visible;
    Boolean     status_page_visible;
    Boolean     want_whiz;
    Boolean     prod_mode; /* NO - Engineer, YES - Production */
    COUNT       max_banners; 
    COUNT       head;
    String      logfile;  /* look for log_recover in editor */ 
    String      main_win_geom;    
    String      status_win_geometry;
    String      wdir_name;
    String      user_help_dir; 
    String      app_help_dir; 
    String      tester_name; 
    String      std_module; 
    String      font_pattern; 
    String      config_file;
    String      background;
    String      foreground;
    TEXTP_LIST  alternate_module_dir;
    } editor_args, *editor_args_ptr;  

extern editor_args  ed_args; /* global instance of the above structure */
extern Widget outer_shell;  /* the application shell */

extern VOID x_get_args (int *, char **); 

#ifdef  _LTX_CXX
    }
#endif          

#endif
