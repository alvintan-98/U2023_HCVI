/* include file for ifsubs.cxx (formerly: include file for edsubs.c)
 *
 *  97-05-12    bobg    Removed "#ifdef _LTX_PROTOTYPES", display_msg(), and
 *                        scroll_up().
 *  96-05-22    rfw     Changed on_screen from COUNT to INT return to handle
 *                      changes in the functions returns.
 *  11/24/93    alb     added prototype for cur_char_num
 *  10-15-93    alski   added led_error_print
 *  10-08-93    alski   added get_screen_line_numbers
 *  11/06/91    Wendy   ANSI task force
 *  01/29/91    rah created
*/

#ifndef EDSUBS_H
#define EDSUBS_H

#include <util/ltx_trans_path.h>
#include "include/editor.h"
#include "include/util.h"

extern LEX_VAL cword_tok;
extern TEXT    cword_txt[];

// Don't use extern "C" on printm() because the GuiServer code sets its PrintFn
// variable print_fn to printm() and PrintFn is defined without extern "C".  
// Actually, all the function externs in this header file (and other files)
// can probably be declared without the extern "C".

extern  VOID   printm (const TEXT *format, ...);

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern  VOID   bell();
extern  COUNT  cline_fid (void);
extern  COUNT  cur_char_num (TEXT *lline, COUNT cursor);
extern  VOID   discard_input (void);
extern  VOID   erase_line (COUNT line);
extern  VOID   error_check (void);
extern  VOID   error_msg (void);
extern  TEXT   *get_cword (void);
extern  VOID   get_screen_values (INT *nTopLineNumber, INT *nNumberOfLines);
extern  VOID   init_cmd_logging (TEXT *fname);
extern  VOID   led_error_print (BOOL bBoth, WORD wErrType, const char *szFmt, ...);
extern  VOID   led_print(const char *msg, ...);
extern  VOID   led_print_time (void);
extern  VOID   log_command (TEXT *cmd_str);
extern  VOID   mod_check (void);
extern  VOID   move_window (COUNT top, COUNT left, COUNT width, COUNT height);
extern  INT    on_screen (COUNT mark);
extern  VOID   panic(const char *format, ...);
extern  VOID   put_cline_screen (COUNT line);
extern  VOID   put_line_screen (COUNT line, COUNT pos, TEXT *ln);
extern  VOID   put_real_cline_screen (COUNT line);
extern  INT    read_log_int (void);
extern  TEXT   *read_log_str (TEXT *buff);
extern  VOID   set_bottom_mark (void);
extern  VOID   write_log_cancel (void);
extern  VOID   write_log_int (INT val);
extern  VOID   write_log_str (TEXT *str);

#ifdef  _LTX_CXX
    }
#endif

#endif /* EDSUBS_H */
