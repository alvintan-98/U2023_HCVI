/*******************************************************************************

 *  dpg_stmts.c - Parser for LTX2 DPG test statements. 
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  DPG_STMTS.C - Parser for LTX2 DPG test statements. 
 *      
 *      EXPORT  VOID    dpg_read_stmts (s)
 *      EXPORT  VOID    dpg_set_stmts (s, fp_chan)
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  05-Nov-91	judd	ANSI Task Force
 *  09-May-90   ALEX    Added statement 1 in routine "dpg_read_stmts()", removed
 *                      processing of statement #0 and parameter 'fp_chan'.
 *  30-Mar-90   ALEX    Created original file containing the following routines:
 *                      "dpg_read_stmts()" and "dpg_set_stmts()"
 *******************************************************************************
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/dpg_stmts.h"
#include "include/dp_form_subs.h"
#include "include/dp_subs.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/statement.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_ipg_const.h"
#include "include/tsc_subs.h"



/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */



/*-h- EXPORT VOID dpg_read_stmts (s) ...........................................
 *
 *      STMT    *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED :  "READ DP DPG"
 *  SYNTAX:
 *  0.  "read dp dpg <ch_expr> reg/smem/dmem [r818/l818] msb/lsb
 *            [hold/incr/decr] adr <lexpr> [packed <wexpr>]  mem width <wexpr>
 *            data width <wexpr> [for <wexpr> times] (into (<wexpr>)/(warray))/
 *            (seq into <warray>)".
 *  1.  "read dp dpg pattern dpa log into <lword_array>".
 *
 *  REVISION HISTORY:
 *  09-May-90   ALEX    Added statement #1, and removed stmt #0 (which is
 *                      processed by "dp_form_read_device()" in dp_form_subs.c).
 *..............................................................................
 */

EXPORT VOID dpg_read_stmts (STMT  *s)
    {
    E_LIST  *el_read;
    FP_LIST *fp_read;
    LVAL     lval_read;

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    /*                  STATEMENT #1
     *  READ DP DPG:  pattern dpa log into <lword_array>;
     */
    if (found (K_PATTERN))
        {
        need_id("dpa");
        need_id("log");
        fp_read = tsc_build_fp (DP_DPG_DPA_LOG, (E_LIST *)NULL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);

        need_id("into");
        get_lval (&unsgn_array_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'pattern'");

    return;
    }


/*-h- EXPORT VOID dpg_set_stmts (s, fp_chan) ...................................
 *
 *      STMT    *s          - the statement that is parsed
 *      FP_LIST *fp_chan    - function packet for the chan expr
 *
 *  NOTE:    Already parsed "SET DP DPG <CH_EXPR>"
 *
 *  SYNTAX:
 *  1.  "set dp dpg <ch_expr> reg/smem/dmem [r818/l818] msb/lsb
 *              [hold/incr/decr] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *              data width <wexpr> [for <wexpr> times] (to (<wexpr>)/(warray))/
 *              (seq to <warray>)"
 *..............................................................................
 */

EXPORT VOID dpg_set_stmts (STMT *s, FP_LIST *fp_chan)
    {

    WORD     mem_type;
    E_LIST  *el_set;
    FP_LIST *fp_set;

    el_set = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;

    /*
     *  SET DP DPG <CH_EXPR>:   reg/smem/dmem ... ;
     */

    if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
        "'reg', 'smem' or 'dmem'");

    return;
    }

