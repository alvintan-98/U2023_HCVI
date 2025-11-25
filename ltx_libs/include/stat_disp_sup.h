/**************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 **************************************************************
 *
 *  stat_disp_sup.h - function prototypes for file ../editor/stat_disp_sup.c
 *  
 *  05/21/02    ming    Changed SYMBOL_LIST to use LL. -- ALIGNMENT project
 *  03/05/94    alb     R5.0: added IPC_MSG& parameters, removed find_group
 *  05/20/93    alb     spr 2166: added prototype for discard_tokens  &
 *                      include for token.h
 *  11/15/91    Ruth    TASK FORCE ANSI
 */

#ifndef STAT_DISP_SUP_H 
#define STAT_DISP_SUP_H 

#include <util/ltx_trans_path.h>
#include "include/conf.h"
#include "include/sd_line.h"
#include "include/token.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern  "C" {
#endif

extern  LWORD      assign_dsize (ARRAY_INFO *arr_info_ptr, SYMBOL *sym, DIM_LIST *dim);
extern  VOID       assign_fw (SYMBOL *s, COUNT *fw, COUNT *dp);
extern  DIM_LIST   *conf_to_dim (CONF_DESCR *conf); 
extern  VOID       delete_brkpt (BRK_PT *bp);
extern  VOID       discard_tokens (TOK_LINE *, TOK_DEF *, TOK_VAL *);
extern  VOID       disp_grp (SDBUF *grp);
extern  VOID       disp_list (BRK_PT *bp);
extern  VOID       display_sd_screen (SDBUF *scr);
extern  VOID       do_dm_cmd (TEXT *cmd, BOOL dialog);
extern  BOOL       error_state (TOK_VAL val, TOK_LINE *line);
extern  VOID       examine_struct(SYMBOL *sym, COUNT fw, COUNT dp, COUNT base, WORD flags, WORD um);
extern  VOID       free_sw_grp_buffers ();
extern  DIM_LIST   *get_arr_offset (ARRAY_INFO *arr, SYMBOL *s, LCOUNT *offset, BOOL *error);
extern  CONF_DESCR *get_conf_descr (SYMBOL *sym);
extern  BYTE       *get_ref_len (LCOUNT offset, INT dclass, LCOUNT size);
extern  LWORD      get_ref_var_size (SYMBOL *sym);
extern  COUNT      get_sd_var_count (BOOL hidden);
extern  BOOL       get_sw_grp_from_tc (HEAD *grp_ptr);
extern  VOID       get_sw_list_from_tc (IPC_MSG &msg, SYMBOL_LIST_LL *head_ptr, LCOUNT *offset_ptr);
extern  COUNT      get_up_byt (WORD wrd);
extern  COUNT      get_visible_var_count (SYMBOL_LIST_LL *head_ptr, BOOL get_ref, BOOL tmod=0);
extern  BOOL       is_sd_icon (TEXT *window_name);
extern  BOOL       look_for_end (TOK_VAL val, TOK_LINE *line, SYMBOL **sym);
extern  VOID       make_sd_visible ();
extern  LWORD      req_value (IPC_MSG &msg, SYMBOL *sym, ARRAY_INFO *arr_info_ptr, LWORD ref_size);
extern  VOID       set_sd_font (TEXT *norm, TEXT *bold);
extern  VOID       update_sd_pinmap(); 
#ifdef  _LTX_CXX
   }
#endif

#endif /* STAT_DISP_SUP_H */
