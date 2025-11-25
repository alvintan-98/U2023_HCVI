/* include file for comline.c
 * 23-May-02    ming    Changed FLIST to use LL. -- ALIGNMENT project
 * 31-Jan-95    alb     added prototype for do_not_count_error()
 * 27-Oct-94    alb     added extern declaration of command_error_count
 * 11-19-93     alski   added prototype for process_cmdf.
 * 01/28/91     Ruth    created
*/

#ifndef COMLINE_H
#define COMLINE_H

#include <util/ltx_trans_path.h>
#include "include/token.h"
#include "include/files.h"
#include "include/fnlist.hxx"


extern TOK_DEF cmd_def; 
extern LCOUNT  command_error_count;


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern const char  *cmd_invalid (COUNT, WORD*);
extern BOOL  cmdf (TOK_LINE*, BOOL*);
extern BOOL  command_end (TOK_VAL*, TOK_LINE*);
extern BOOL  csp (TOK_LINE*);
extern BOOL  display_help (TEXT*);
extern BOOL  do_kd (TOK_LINE*);
extern void  do_not_count_error ();
extern void  free_sp (FNLIST_LL*);
extern BOOL  execute_command (const char*);
extern void  help_cmd (TOK_LINE*);
extern void  init_commands (void);
extern TEXT  *inquire (TEXT*, const char *, ...);
extern BOOL  process_cmdf (TEXT *file, BOOL *not_found);
extern void  shell (TOK_LINE*);

#ifdef  _LTX_CXX
    } 
#endif

#endif
