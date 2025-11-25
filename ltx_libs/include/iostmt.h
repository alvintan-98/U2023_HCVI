/* 
 *  iostmt.h  --  prototypes for iostmt.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  02-Jul-08   Albert  Added p_chmod BIf
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef IOSTMT_H 
#define IOSTMT_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2.h"
#include "include/ltx2_dlog.h"
#include "include/fiofct.h"
#include "include/iostmt.h"

/******************************************************************************/
/*                  external declarations                                     */
/******************************************************************************/

typedef struct p_frec P_FREC;
struct p_frec {
    P_FREC      *next;
    WORD        type;       /* type of item to be printed */
    WORD        io_call;    /* type of i/o call */
    LWORD       size;       /* size of format in bytes */
    IO_IREC     *format;    /* format record corresponding to the
                               item -- typecast for records other 
                               than IO_IREC */
    STMT        *s;         /* statement that calculates any variable 
                               parts of the format */
    }; 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX

extern ARG_LIST *need_lval_arg (TDEF *typ, WORD flags = DEFAULT_TC);

extern "C" {

#endif

extern VOID p_chmod (BOOL func_call, STMT *s);
extern VOID p_open (BOOL func_call, STMT *s);
extern VOID p_close (BOOL func_call, STMT *s);
extern VOID p_print (BOOL func_call, STMT *s);
extern VOID p_println (BOOL func_call, STMT *s);
extern VOID p_dlog (BOOL func_call, STMT *s);
extern VOID p_dlog_mc (BOOL func_call, STMT *s);
extern VOID handle_dlog_setup (BOOL func_call, STMT *s, COUNT proc_num);
extern VOID p_dlog_setup (BOOL func_call, STMT *s);
extern VOID p_dlog_setup_mc (BOOL func_call, STMT *s);
extern VOID p_define_map (BOOL func_call, STMT *s);
extern VOID p_dlog_header (BOOL func_call, STMT *s);
extern VOID p_dlog_file_header (BOOL func_call, STMT *s);
extern VOID p_summary_lot_header (BOOL func_call, STMT *s);
extern VOID p_dlog_sublot_header (BOOL func_call, STMT *s);
extern VOID p_summary_sublot_header (BOOL func_call, STMT *s);
extern ARG_LIST *p_println_args( BOOL any_args, INT *frec_size);
extern ARG_LIST *p_print_args (WORD call, BOOL println, BOOL any_args, INT *frec_size);
extern VOID sprint (BOOL func_call, E_TERM *term);
extern VOID sinput (BOOL func_call, STMT *s);
extern VOID p_input (BOOL func_call, STMT *s);
extern VOID p_read (BOOL func_call, STMT *s);
extern VOID p_write (BOOL func_call, STMT *s);
extern VOID p_aread (BOOL func_call, STMT *s);
extern VOID p_awrite (BOOL func_call, STMT *s);
extern VOID p_read_args (COUNT   callnum, ARG_LIST *arg1, STMT *s);
extern VOID p_write_args (COUNT   callnum, ARG_LIST *arg1, STMT *s);
extern ARG_LIST *bld_format_arg (P_FREC *frec, COUNT   size);
extern DINIT *bld_format_di (P_FREC  *frec, COUNT   size);
extern DL_FREC *bld_dl_frec (P_FREC *frec, INT size);
extern ARG_LIST *p_print_arg (WORD call, WORD pos, P_FREC  *frec);
extern BOOL p_print_format (WORD call, WORD /* pos*/ , E_TERM *expr, P_FREC *frec, TEXT *key_name);
extern IO_CSREC *bld_csrec (const char *str, LWORD  *size);
extern COUNT get_expr_val (E_TERM *expr, COUNT deflt);
extern ARG_LIST *p_input_arg (WORD /* pos*/, P_FREC *frec);
extern ARG_LIST *p_read_arg (WORD /*pos*/, P_FREC *frec);
extern ARG_LIST *p_write_arg (WORD /*pos*/, P_FREC *frec);
extern VOID p_form_chars (WORD call, BASE_TYP typ, DIM_LIST *dim, WORD *base, 
                          WORD *flags, UNIT_VAL *unit, TEXT *key, TEXT *out_chars);
extern WORD ch_to_base (TEXT ch);
extern WORD st_to_io (BASE_TYP typ);
extern ARG_LIST *need_filevar();
extern ARG_LIST *need_filexpr();
extern ARG_LIST *need_array_lval();
extern ARG_LIST *copy_lval_arg (ARG_LIST *arg);

#ifdef  _LTX_CXX
    }
#endif

#endif /* IOSTMT_H */
