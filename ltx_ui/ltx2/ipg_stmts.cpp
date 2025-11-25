/*******************************************************************************
 *  ipg_stmts.c - Parser for LTX2 IPG test statements. 
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  IPG_STMTS.C - Parser for LTX2 IPG test statements. 
 *      
 *      EXPORT  VOID    ipg_clear_stmts (s)
 *      EXPORT  VOID    ipg_conn_stmts (s)
 *      EXPORT  VOID    ipg_dcon_stmts (s)
 *      EXPORT  VOID    ipg_read_stmts (s, fp_chan)
 *      EXPORT  VOID    ipg_set_stmts (s, fp_chan)
 *      EXPORT  VOID    ipg_start_stmts (s)
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  94-May-17	bsa	made some minor changes to make the gnu compiler happy.
 *  94-Dec-19   RTP     Added set dp ipg <ch_expr> simulator debug flag to <wexpr>
 *  94-Apr-14   Ken     Added read dp [ipg <ipg_num>] failing chans...
 *  93-Oct-26   RTP     SPR 4025 pass novmst0cal as ( apkt->start_2_ipgs & 0x8000 )
 *  93-Aug-21   RTP     SPR 4025 added unpublished novmst0cal token to the start ipg ... stmt
 *  02-Nov-92   Dan     Modified ipg_read_stmts() to fix the cycle counter readback
 *                      and the cycle counter & violation log readback (sprs 3423 & 3424).
 *  28-Oct-92   SKIP    Modifed ipg_read_stmts() to support reading of dpa log.
 *  01-Sep_92   SKIP    Added new option "calfactor" to ipg_read_stmts(), 
 *                      and ipg_set_stmts(). The syntax "set dp ipg <ipg_id> calfactor"
 *                      calls dp_form_set_calfactor(), and read dp ipg <ipg_id>
 *                      calfactor calls dp_form_read_calfactor(). For DP high accuracy.
 *  25-Jun-92   SKIP    Modified ipg_start_stmts() to accept and lword as well
 *                      as a word expression for the cpm address. The address
 *                      expression is implicitly typecast to a word before being
 *                      appended to the expression list. Also modified ipg_set_stmts()
 *                      to accept an lword as well as a word for the cpm address
 *                      in the syntax "set dp ipg <ipg_id> jsri to cpm adr ...".
 *                      Again the cpm address is implicitly typecast to a word before
 *                      being appended to the expression list. See function headers
 *                      for details.
 *  04-Feb-16   BET     Fixed count option in stmt #8 to ipg_read_stmts()
 *  01-Jan-17   BET     ADDED stmt #8 to ipg_read_stmts()
 *  12-Dec-91   BET     Added stmt #7 to ipg_read_stmts()
 *  04-Nov-91  Wendy    ANSI task force
 *  01-Nov-91  Wendy    Added include/streq.h
 *  13-Mar-90   ALEX    Added in the routine "ipg_read_stmts()":
 *                      in stmt #4 "dp_crate" option and made "count into ..."
 *                      optional, in stmt #6 "log counter" option, in stmt #1
 *                      "sync_flag" option.
 *                      Added in routine "ipg_set_stmts()" the option
 *                      "sync_flag" in stmt #4.
 *  07-Feb-90   ALEX    Changed error reporting in the case of stmts #3 and #4
 *                      in "ipg_read_stmts()" after parsing the word "fail".
 *  02-Feb_90   ALEX    Added parsing of statement #6 in "ipg_read_stmts()".
 *  12-Jan_90   ALEX    Added option "fail" in statement #4 above and included
 *                      "include/dp_ap_ipg_const.h".
 *  18-Dec-89   ALEX    Made 'line' and 'page' interchangable in stmt 6 of the
 *                      'ipg_set_stmts()'.
 *  17-Oct-89   ALEX    Added "ipg_start_stmts()" routine, and moved in it
 *                      existing syntax from "dp_start_stmts()" in dp_stmts.c.
 *  05-Oct-89   ALEX    Created original file containing the following routines:
 *                      "ipg_clear_stmts()","ipg_conn_stmts()",
 *                      "ipg_dcon_stmts()","ipg_read_stmts()","ipg_set_stmts()"
 *******************************************************************************
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"

#include "include/ipg_stmts.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_debug.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_ipg_const.h"
#include "include/expr.h"
#include "include/tsc_subs.h"
#include "include/streq.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/dp_form_subs.h"
#include "include/dp_subs.h"
#include "include/subs.h"



/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */

/* fct */

/*-h- EXPORT VOID ipg_clear_stmts (s) ..........................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "CLEAR DP IPG"
 *
 *  SYNTAX:
 *  1.  'clear dp ipg <ch_expr> serial match (memory)/(line <wexpr>)/
 *                    (line <wexpr> page <wexpr>)/(page <wexpr> line <wexpr>)'.
 *..............................................................................
 */

EXPORT VOID ipg_clear_stmts (STMT    *s)
    {

    E_LIST  *el_clear;
    E_LIST  *el_line;
    FP_LIST *fp_chan;
    FP_LIST *fp_clear;

    el_clear = el_line = (E_LIST *)NULL;
    fp_clear = fp_chan = (FP_LIST *)NULL;

    /*
     * First thing expected is the <CH_EXPR> (word or set or list).
     */
    fp_chan = dp_parse_chan (DP_IPG_BD);

    need_id ("serial");
    need_id ("match");

    if (found_id ("memory"))
        {
        el_clear = tsc_fill_int_el (ST_WORD, YES);
        tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);
        tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);
        }

    else if (found_id ("line"))
        {
        el_line  = tsc_get_el (word_typ, DEFAULT_TC);
        el_clear = tsc_fill_int_el (ST_WORD, NO);

        if (found_id ("page"))
            {
            tsc_get_and_append_el (&el_clear, word_typ, DEFAULT_TC);
            tsc_append_el (&el_clear, el_line);
            }
        else if (found (L_EOL))
            {
            tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);
            tsc_append_el (&el_clear, el_line);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'page', or 'end of line'");
        }

    else if (found_id ("page"))
        {
        el_clear = tsc_fill_int_el (ST_WORD, NO);
        tsc_get_and_append_el (&el_clear, word_typ, DEFAULT_TC);

        if (found_id ("line"))
            tsc_get_and_append_el (&el_clear, word_typ, DEFAULT_TC);
        else if (found (L_EOL))
            tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'line', or 'end of line'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'memory', 'line', or 'page'");

    fp_clear = tsc_build_fp (DP_CLR_SMATCH, el_clear);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clear, fp_end);
    }



/*-h- EXPORT VOID ipg_conn_stmts (s) ...........................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "CONNECT DP IPG"
 *
 *  SYNTAX:
 *  1.  'connect dp ipg <ch_expr> serial match to fail line <wexpr>/<set>/<list>
 *..............................................................................
 */

EXPORT VOID ipg_conn_stmts (STMT    *s)
    {

    E_LIST  *el_conn;
    FP_LIST *fp_chan;
    FP_LIST *fp_conn;

    el_conn = (E_LIST *)NULL;
    fp_conn = fp_chan = (FP_LIST *)NULL;

    /*
     * First thing expected is the <CH_EXPR> (word or set or list).
     */
    fp_chan = dp_parse_chan (DP_IPG_BD);

    need_id ("serial");
    need_id ("match");
    need (K_TO);
    need_id ("fail");
    need_id ("line");

    el_conn = tsc_get_el (word_typ, DEFAULT_TC);
    fp_conn = tsc_build_fp (DP_SM_CONNECT, el_conn);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_conn, fp_end);
    }



/*-h- EXPORT VOID ipg_dcon_stmts (s) ...........................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "DISCONNECT DP IPG"
 *
 *  SYNTAX:
 *  1.  'disconnect dp ipg <ch_expr> serial match to fail line <wexpr>'.
 *..............................................................................
 */

EXPORT VOID ipg_dcon_stmts (STMT    *)
    {

    E_LIST  *el_dcon;
    FP_LIST *fp_chan;
    FP_LIST *fp_dcon;

    el_dcon = (E_LIST *)NULL;
    fp_dcon = fp_chan = (FP_LIST *)NULL;

    /*
     * First thing expected is the <CH_EXPR> (word or set or list).
     */

/*******************************************************************************
 ************* NOT REQUESTED YET THEREFORE NOT IMPLEMENTED *********************
 *******************************************************************************

    fp_chan = dp_parse_chan (DP_IPG_BD);

    need_id ("serial");
    need_id ("match");
    need_id ("from");
    need_id ("fail");
    need_id ("line");

 *******************************************************************************
 *******************************************************************************
 *******************************************************************************
 */
    }



/*-h- EXPORT VOID ipg_read_stmts (s, fp_chan) ..................................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *
 *
 *  NOTE:    Already parsed "SET DP IPG <CH_EXPR>"
 *
 *  SYNTAX:
 *  1.  "read dp ipg <ch_expr> flag f1/f2/f3/sync_flag into <boolexpr>"
 *  2.  "read dp ipg <ch_expr> running flag into <boolexpr>"
 *  3.  "read dp ipg <ch_expr> pattern fail flag into <boolexpr>"
 *  4.  "read dp ipg <ch_expr> pattern fail/cpa/wca/dp_crate log into <warray>
 *            [count into <wexpr>"]
 *  5.  "read dp ipg <ch_expr> reg/smem/dmem [r818/l818] msb/lsb
 *            [hold/incr/decr] adr <lexpr> [packed <wexpr>]  mem width <wexpr>
 *            data width <wexpr> [for <wexpr> times] (into (<wexpr>)/(warray))/
 *            (seq into <warray>)"
 *  6.  "read dp ipg <ch_expr> (counter 1/2/3/4)/((log)/(repeat) counter)
 *            into <wexpr>"
 *  7.  "read dp ipg <ipg_num> cycle counter | a/b | into <l_word>"
 *
 *  8.  "read dp ipg <ipg_num> pattern | cycle counter log into <word_array>  |"
 *                                     | violation     log into <lword_array> |"
 *
 *  9.  "read dp ipg <ipg_id> pattern dpa log into <lword_array>"
 *
 * 10.  "read dp [ipg <ipg_num>] failing chans...
 *
 *  REVISION HISTORY:
 *
 *  04-07-94    Ken     Added Statement #10
 *  02-Nov-92   Dan     Modified statement #7 & 8 above. (spr 3423 & 3424)
 *  28-Oct-92   SKIP    Added statement# 9 above.
 *  17-Jan-92   BET     Added stmt #8 rd ipg cycle log 
 *  12-Dec-91   BET     Added stmt #7 rd ipg cycle counter 
 *  13-Mar-90   ALEX    Added in stmt #4 "dp_crate" option and made "count ..."
 *                      optional, in stmt #6 "log counter" option, in stmt #1
 *                      "sync_flag" option.
 *  07-Feb-90   ALEX    Added else clause for better error reporting in the case
 *                      of stmts #3 and #4 after parsing the word "fail".
 *  02-Feb_90   ALEX    Added parsing of statement #6 above.
 *  12-Jan_90   ALEX    Added option "fail" in statement #4 above.
 *  06-Oct-89   ALEX    Moved the code from file 'dp_form_subs.c' ex-routine
 *                      "dp_form_read_ipg(s, fp_chan)".
 *  18-Sep-89   ALEX    Added the following syntax:
 *                      "Read dp ipg <ch_expr> running flag into <bool>"
 *..............................................................................
 */

EXPORT VOID ipg_read_stmts (STMT *s, FP_LIST *fp_chan)
    {

    E_LIST  *el_read;
    FP_LIST *fp_read;
    LVAL     lval_read;
    LEX_VAL  tk = NO;
    WORD     mem_type;
    WORD     cntr_a_or_b;
    TEXT     id[MAX_FNAME];
    WORD     cntr_log_rpt_opt = NO;
    TDEF    *array_type_ptr;
    WORD     flag_word = 0;
    WORD     into_word_opt = NO;
    BOOL     cycle_log = FALSE;
    BOOL     vio_log = FALSE;
    BOOL     dpa_log = FALSE;
    WORD     opcode;

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;


    /*
     * If "failing" chans is found, it branches off to another routine.
     */
    if (found_id ("failing"))
        dp_read_failing_chans (s, fp_chan);

    /*
     *  READ DP {IPG <CH_EXPR>: {flag f1/f2/f3 into <bool>} [,{}]} [,{}] ;
     *                       STATEMENT #1
     */

    else if (found_id ("flag"))
        {
        if (found_id ("f1"))
            el_read = tsc_fill_int_el (ST_WORD, DP_IPG_F1);
        else if (found_id ("f2"))
            el_read = tsc_fill_int_el (ST_WORD, DP_IPG_F2);
        else if (found_id ("f3"))
            el_read = tsc_fill_int_el (ST_WORD, DP_IPG_F3);
        else if (found_id ("sync_flag"))
            el_read = tsc_fill_int_el (ST_WORD, DP_IPG_SYNC_FLAG);
        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'f1', 'f2', 'f3' or 'sync_flag'");

        fp_read = tsc_build_fp (DP_IPG_READ_FLAG, el_read);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        need_id ("into");
        get_lval (&bool_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }

    /*
     *  READ DP {IPG <CH_EXPR>: {running flag into <bool>} [,{}]} [,{}] ;
     *                   STATEMENT #2
     */

    else if (found_id ("running"))
        {
        need_id ("flag");
        fp_read = tsc_build_fp (DP_IPG_RUN_FLAG, (E_LIST *)NULL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        need_id ("into");
        get_lval (&bool_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }

    /*
     *  READ DP IPG <CH_EXPR>:   reg/smem/dmem ... ; STATEMENT #5
     */

    else if (dp_found_memory_options (&mem_type))
        dp_form_read_memory (s, fp_chan, mem_type);

   /*
    *  READ DP IPG <CH_EXPR>: calfactor <wexpr> into <wexpr>
    *                               
    */
    else if (found_id("calfactor"))
        dp_form_read_calfactor(s, fp_chan);

    /*
     *  READ DP IPG <CH_EXPR>:  pattern fail/cpa/wca/dp_crate ...;
     *                                                  STATEMENTS #3 OR #4
     */

    else if (found (K_PATTERN))
        {
        if (found_id ("fail"))
            {
            /*
             *  READ DP IPG <CH_EXPR> PATTERN:  fail flag into <bool_expr> ;
             *           STATEMENT #3
             */
            if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "flag")) )
                {
                need_id ("flag");
                need_id ("into");
                fp_read = tsc_build_fp (DP_IPG_READ_PAT_FLAG, (E_LIST *)NULL);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
                get_lval (&bool_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_BOOLEAN, &lval_read);
                }

            /*
             *  READ DP IPG <CH_EXPR> PATTERN:  fail log into <warray> ... ;
             *               STATEMENT #4
             */
            else if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "log")) )
                dp_form_read_pat_log (s, fp_chan, DP_FAIL_LOG);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'flag', or 'log'");
            }

        /*
         *  READ DP ... PATTERN:   cpa/wca/dp_crate log into <warray> ...;
         *               STATEMENT #4
         */
        else if (found_id ("cpa"))
            dp_form_read_pat_log (s, fp_chan, DP_CPA_LOG);

        else if (found_id ("wca"))
            dp_form_read_pat_log (s, fp_chan, DP_WCA_LOG);

        else if (found_id ("dp_crate"))
            dp_form_read_pat_log (s, fp_chan, DP_CRATE_LOG);

        else if ( (dpa_log = found_id("dpa")) || (vio_log = found_id("violation"))
                                              || (cycle_log = found_id("cycle")) )
            {
            if (dpa_log)
                {
                array_type_ptr = &unsgn_array_typ;
                opcode = DP_RD_DPA_LOG;
                }
            else if (cycle_log)
                {
                need_id("counter");
                array_type_ptr = &unsgn_array_typ;
                flag_word = DP_IPG_CYCLE_COUNTER_LOG;
                opcode = DP_SPG_RD_LOG_MEM;
                }
            else
                {
                array_type_ptr = &wd_array_typ;
                flag_word = DP_IPG_VIOLATION_LOG;
                opcode = DP_SPG_RD_LOG_MEM;
                }

            need_id("log");
            need_id("into");

            get_lval(array_type_ptr, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            el_read = tsc_fill_int_el(ST_WORD, flag_word);
            tsc_fill_and_append_int_el(&el_read, ST_WORD, 0);
            tsc_fill_and_append_int_el(&el_read, ST_WORD, 0);
            fp_read = tsc_build_fp (opcode, el_read);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
            }
        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'fail', 'cpa', 'wca', 'dp_crate', 'dpa', 'cycle' or 'violation'");
        }

    /*
     *  READ DP IPG <CH_EXPR>:  (counter 1/2/3/4) into <wexpr>; STATEMENT #6
     *                  NOTE :  We set a BOOL and finish the job at the end.
     */
    else if (found_id ("counter"))
        {
        if ( !((tk = get_tok ()) == L_ICON) )
            {
            back_tok (tk);
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'1', '2', '3' or '4'");
            }           
        if ( (curval.vals.val != 1) && (curval.vals.val != 2) &&
             (curval.vals.val != 3) && (curval.vals.val != 4) )
            {       
            back_tok (tk);
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'1', '2', '3' or '4'");
            }           
        else
            {
            if (curval.vals.val == 1)
                el_read = tsc_fill_int_el (ST_WORD, IPG_CTR1);
            else if (curval.vals.val == 2)
                el_read = tsc_fill_int_el (ST_WORD, IPG_CTR2);
            else if (curval.vals.val == 3)
                el_read = tsc_fill_int_el (ST_WORD, IPG_CTR3);
            else if (curval.vals.val == 4)
                el_read = tsc_fill_int_el (ST_WORD, IPG_CTR4);
            }   

        cntr_log_rpt_opt = YES;
        }

    /*
     *  READ DP IPG <CH_EXPR>:  (repeat counter) into <wexpr>; STATEMENT #6
     *                  NOTE :  We set a BOOL and finish the job at the end.
     */
    else if (found_id ("repeat"))
        {
        need_id ("counter");
        el_read = tsc_fill_int_el (ST_WORD, IPG_REPEAT_CTR);
        cntr_log_rpt_opt = YES;
        }

    /*
     *  READ DP IPG <CH_EXPR>:  (log counter) into <wexpr>; STATEMENT #6
     *                  NOTE :  We set a BOOL and finish the job at the end.
     */
    else if (found_id ("log"))
        {
        need_id ("counter");
        el_read = tsc_fill_int_el (ST_WORD, IPG_LOG_CTR);
        cntr_log_rpt_opt = YES;
        }


    /*                 STATEMENT #7
     *  READ DP IPG <ipg_num> CYCLE COUNTER | A | INTO <l_count> 
     *                                      | B |
    */            
    else if (found_id ("cycle"))
        {
        need_id("counter");

        if (found_id ("a") )
            cntr_a_or_b = DP_IPG_A_CYCLE_COUNTER;
        else if (found_id ("b") )
            cntr_a_or_b = DP_IPG_B_CYCLE_COUNTER;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a' or 'b'");
                    
        need_id ("into");
        get_lval (&lword_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);

        el_read = tsc_fill_int_el(ST_WORD, cntr_a_or_b);
        fp_read = tsc_build_fp (DP_SPG_RD_CYCLE_CNTRS, el_read);       
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'flag', 'running', 'pattern', 'counter', 'repeat', 'cycle', 'calfactor', 'reg', 'smem', or 'dmem'");

    /*  Now finish the job for all options of stmt #6.
     */
    if (cntr_log_rpt_opt)
        {
        fp_read = tsc_build_fp (DP_READ_CTR, el_read);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        need_id ("into");
        get_lval (&word_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }

    return;
    }


/*-h- EXPORT VOID ipg_set_stmts (s, fp_chan) ...................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "SET DP IPG <CH_EXPR>"
 *
 *  SYNTAX:
 *  1.  "set dp ipg <ch_expr> crystal rate scaler to <wexpr>"
 *  2.  "set dp ipg <ch_expr> pattern rate <word> scaler to <wexpr>"
 *  3.  "set dp ipg <ch_expr> jsri to cpm adr <wexpr>"
 *  4.  "set dp ipg <ch_expr> flag f1/f2/f3/sync_flag on/off to <boolexpr>"
 *  5.  "set dp ipg <ch_expr> reg/smem/dmem [r818/l818] msb/lsb
 *              [hold/incr/decr] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *              data width <wexpr> [for <wexpr> times] (to (<wexpr>)/(warray))/
 *              (seq to <warray>)"
 *  6.  "set dp ipg <ch_expr> serial match (line <wexpr>)/(page <wexpr>) to
 *              <wexpr> [mask <wexpr>]"
 *  7.  "set dp ipg <ch_expr> simulator debug flag to <wexpr>"
 *
 *  REVISION HISTORY:
 *
 *  06-Jun-92   SKIP    Modfied statement #3 above to accept an lword type
 *                      in addtion to word type as the cpm adr. The expression
 *                      is implicitly typecast to a word before being appended to
 *                      to the function packet expression list. This allows users
 *                      utilize pattern labels without typecasting. For SPR# 306
 *                      in SR4.4.
 *  13-Mar-90   ALEX    Added option "sync_flag" in stmt #4.
 *  18-Dec-89   ALEX    Made line and page interchangable in stmt 6 above.
 *  06-Oct-89   ALEX    Moved the code from file 'dp_form_subs.c' ex-routine
 *                      "dp_form_set_ipg(s, fp_chan)" and added parsing
 *                      for SERIAL MATCH LINE ... (6. above).
 *  04-Oct-89   ALEX    Fixed code to send "fp_chan" for "ipg" stuff.
 *  22-Sep-89   ALEX    Added the following syntax "set dp ipg <ch_expr>
 *                      crystal rate scaler to <wexpr>"
 *  20-Jul-89   ALEX    Included the parsing of 'set dp ipg <wexpr> pattern
 *                      rate <word> scaler to <wexpr>'.
 *  07-Jul-89   ALEX    Included the parsing of 'set dp ipg <wexpr> jsri to
 *                      cpm adr <wexpr>'.
 *..............................................................................
 */

EXPORT VOID ipg_set_stmts (STMT *s, FP_LIST *fp_chan)
    {

    WORD     mem_type;
    E_LIST  *el_set;
    E_LIST  *el_tmp;
    FP_LIST *fp_flag;
    FP_LIST *fp_ipg;

    el_set  = el_tmp = (E_LIST *)NULL;
    fp_flag = fp_ipg = (FP_LIST *)NULL;

    /*
     *  SET DP IPG  <CH_EXPR>:  calfactor <wexpr> to | <wexpr> | 
     *                                               | w_array | 
     */
    if (found_id("calfactor"))
        dp_form_set_calfactor(s, fp_chan);
    /*
     *  SET DP {IPG <CH_EXPR>: {flag f1/f2/f3 on/off/'to <bool>'} [,{}]} [,{}] ;
     */

    else if (found_id ("flag"))
        {
        fp_ipg = dp_parse_ipg_flags (DP_IPG_SET_FLAG); /** ross **/

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   jsri to cpm adr <word> ;
     */

    else if (found_id ("jsri"))
        {
        need (K_TO);
        need_id ("cpm");
        need_id ("adr");
        /* allow lword or word expression for CPM address since
           CPM labels are returned as lwords.
        */
        el_set = tsc_get_el(uns_typ,DEFAULT_TC);

        /* cast expression to word expression */
        el_set->expr=cast_expression(word_typ,el_set->expr,CAST_NUMERIC);
            
        fp_ipg = tsc_build_fp (DP_JSRI_SET, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   pattern rate <word> scaler to <word> ;
     */

    else if (found (K_PATTERN))
        {
        need_id ("rate");
        el_set = tsc_get_el (word_typ, DEFAULT_TC);
        need_id ("scaler");
        need (K_TO);
        tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
        fp_ipg = tsc_build_fp (DP_SET_IPG_PTTRN_SCLR, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   crystal rate scaler to <wexpr> ;
     */

    else if (found_id ("crystal"))
        {
        need_id ("rate");
        need_id ("scaler");
        need (K_TO);
        el_set = tsc_get_el (word_typ, DEFAULT_TC);
        fp_ipg = tsc_build_fp (DP_SET_IPG_CRYSTAL_RATE, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   serial match line <wexpr>
     *                              page <wexpr> to <wexpr> [mask <wexpr>];
     */

    else if (found_id ("serial"))
        {
        need_id ("match");

        if (found_id ("line"))
            {
            el_set = tsc_get_el (word_typ, DEFAULT_TC);
            need_id ("page");
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            }
        else if (found_id ("page"))
            {
            el_tmp = tsc_get_el (word_typ, DEFAULT_TC);
            need_id ("line");
            el_set = tsc_get_el (word_typ, DEFAULT_TC);
            tsc_append_el (&el_set, el_tmp);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'line' or 'page'");

        need (K_TO);
        tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);

        if (found (K_MASK))
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
        else if (found (L_EOL))
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'mask', or 'end of line'");

        fp_ipg = tsc_build_fp (DP_LD_SMATCH, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   simulator debug flag to <wexpr> ;
     */

    else if (found_id ("simulator"))
        {
        need_id ("debug");
        need_id ("flag");
        need (K_TO);
        el_set = tsc_get_el (word_typ, DEFAULT_TC);
        fp_ipg = tsc_build_fp (DP_IPG_SIM_DEBUG, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ipg, fp_end);
        }

    /*
     *  SET DP IPG <CH_EXPR>:   reg/smem/dmem ... ;
     */

    else if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
        "'calfactor', 'flag', 'reg', 'smem', 'dmem', 'jsri', 'pattern', 'crystal' or 'serial'");
    return;
    }



/*-h- EXPORT VOID ipg_start_stmts (s) ..........................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "START DP IPG"
 *
 *  SYNTAX:
 *  1.  "start dp ipg <wexpr> at cpm adr <wexpr>
 *             [, ipg <wexpr> at cpm adr <wexpr>] [novmst0cal]"
 *
 *  REVISION HISTORY:
 *
 *  06-Jun-92   SKIP    Modfied statement #1 above to accept an lword type
 *                      in addtion to word type as the cpm adr. The expression
 *                      is implicitly typecast to a word before being appended to
 *                      to the function packet expression list. This allows users
 *                      utilize pattern labels without typecasting. For SPR# 306
 *                      in SR4.4.
 *  17-Oct-89   ALEX    Moved the code from file 'dp_stmts.c' ex-routine
 *                      "dp_start_stmts(s)" and added parsing of START DP IPG
 *                      <WEXPR> AT CPM ADR [, ...]
 *..............................................................................
 */

EXPORT VOID ipg_start_stmts (STMT *s)
    {

    E_LIST  *el_adr;
    E_LIST  *el_chan;       /* Used temporarily for channal_expression. */
    E_LIST  *el_start;
    E_LIST  *el_tmp;        /* Used for temporary storage. */
    FP_LIST *fp_chan;       /* Not used yet, since LIST not accepted. */
    FP_LIST *fp_start;
    el_start = el_chan = el_tmp = el_adr = (E_LIST *)NULL;
    fp_start = fp_chan = (FP_LIST *)NULL;


    /*
     *  START DP IPG:   <word_expr> ...;
     *  NOTE :    Get the word, put it in the 'el_chan' and later
     *  ------    individually append whatever is necessary to 'el_start'.
     */

    el_chan = tsc_get_el (word_typ, DEFAULT_TC);

/*    Removed by ALEX for statement (1). Used to accept set_word_typ"".
 *    el_chan->size = DP_IPG_SET_SIZE;
 */
    
    /*
     *  ... IPG <CH_EXPR>:  pattern <str_expr> at adr <lexpr> ;
     */

    if (found (K_PATTERN))
        {
        p_error (GENERIC,
            "'start dp ipg ... pattern' option not yet implemented.");
        }

    /*
     *  ... IPG <CH_EXPR>:  at cpm/label ;
     */

    else if (found (K_AT))
        {
        /*
         *  START DP IPG ... AT:    cpm adr <wexpr> ;
         */ 
        if (found_id ("cpm"))
            {
            need_id ("adr");

            /* allow lword or word expression for start address since
               CPM labels are returned as lwords.
            */
            el_tmp = tsc_get_el(uns_typ,DEFAULT_TC);

            /* cast expression to word expression */
            el_tmp->expr=cast_expression(word_typ,el_tmp->expr,CAST_NUMERIC);
            
            /* append start value to el_chan expression list */
            tsc_append_el(&el_chan,el_tmp);

            if (found (O_COMMA))
                {
                need_id ("ipg");
                el_adr = tsc_get_el ( word_typ, DEFAULT_TC);
                need (K_AT);
                need_id ("cpm");
                need_id ("adr");
    /* allow lword or word expression for start address since CPM labels are returned as lwords. */
                el_tmp = tsc_get_el(uns_typ,DEFAULT_TC);
                if (found_id ("novmst0cal"))
                    el_start = tsc_fill_int_el ( ST_WORD, 0x8000 | YES );
                else
                    el_start = tsc_fill_int_el ( ST_WORD, YES );

    /* cast expression to word expression */
                el_tmp->expr=cast_expression(word_typ,el_tmp->expr,CAST_NUMERIC);
            
    /* append start value to el_start expression list */
                tsc_append_el (&el_start, el_chan);
                tsc_append_el (&el_start, el_adr);
                tsc_append_el (&el_start, el_tmp);
                }
            else if (found_id ("novmst0cal"))
                {
                if (!(found (L_EOL)))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'end of line'");
                el_start = tsc_fill_int_el ( ST_WORD, 0x8000 );
                tsc_append_el (&el_start, el_chan);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                }
            else if (found (L_EOL))
                {
                el_start = tsc_fill_int_el ( ST_WORD, NO );
                tsc_append_el (&el_start, el_chan);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "',', or 'end of line'");

            fp_start = tsc_build_fp (DP_START_IPG_CPM, el_start);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
            }

        /*
         *  START DP ... AT:    label <str_expr> ;
         */ 
        else if (found_id ("label"))
            {
            p_error (GENERIC,
                "'start dp ipg ... label' option not yet implemented.");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'cpm', or 'label'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'pattern', or 'at'");

    return;
    }
