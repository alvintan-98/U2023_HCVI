/* Include file for led_cmds.cxx
 *
 *  96-07-30    rfw     SPR-8914 - Added 3 new routines to handle jump_set outside led_cmds.
 *  09-07-95    dano    Changed show_buffer to return BOOL.  SPR 7063.
 *  03-02-92    Ken     Added dp_delete_chan
 *  01/31/91    Ruth    created
*/

#ifndef LED_CMDS_H
#define LED_CMDS_H

/* EYM copied from <apollo/base.h> */
#define stream_$errin   2


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern VOID     init_led_cmds (void);

#ifndef FED_CMDS_H
extern BOOL     led_cmds (TOK_VAL *tok, TOK_LINE *cmd_line, TEXT *buffer, BOOL *quit);
#endif

// SPR-8914 - Added 3 new led_jump... routines
extern BOOL     led_jump_check(void);
extern VOID     led_jump_clear(void); 
extern BOOL     led_jump_set(TEXT *buffer);
extern BOOL     show_buffer (TEXT *name);
extern VOID     print_cmd (TOK_LINE *line);
extern VOID     minibug (TOK_LINE *cmd_line);
extern VOID     dp_create_image (TOK_LINE *line);
extern VOID     dp_dump_image (TOK_LINE *line);
extern VOID     led_error (COUNT errnum, ... );
extern VOID     led_warn (COUNT warn_no, ... );
extern TEXT    *led_fill_msg (COUNT msgno, TEXT *arg1, ... );
extern const char    *led_msg (COUNT msgno);
extern VOID     dp_delete_chan (TOK_LINE    *line );
extern INT      okay_to_examine_or_set(SYMBOL *sym, const char* &mod_name);

extern jmp_buf  led_cmd_jmp;
#ifdef  _LTX_CXX
    }
#endif

#endif
