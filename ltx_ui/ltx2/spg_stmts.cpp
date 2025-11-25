/*******************************************************************************
 *      spg_stmts.c - Parser for LTX2 SPG test statements. 
 *
 *      Copyright 1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY: 
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  08-16-94    Ken     Added stdio & stdlib include files
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  08/26/92    Dan     In spg_dcon_stmts(), changed the ipg number to 1 in 'disconnect
 *                      violation' instead of defaulting to a 1 or 2.  The non-simulator 
 *                      driver code now ignores this number so we don't care what it is. 
 *                      The simulator checks for IPG 1 (spr #3079).
 *  08/17/92    Dan     Added the [on ipg <word>] option at the end of the 'connect violation'
 *                      statement.  Also added the default values to the disconnect action
 *                      packet.
 *  08/11/92    Dan     Made dp_parse_spg() a PRIVATE since it is used only in this file.
 *                      Changed the 'read paused flag' statement into 'read running flag'.
 *  08/03/92    Dan     - Restructured the action packets everywhere to eliminate extra
 *                        info (spr 2955).
 *                      - Made the preprocessor functions mandatory in the 'set recv bit mode'
 *                        statement.  They used to be optional.
 *  07/28/92    Dan     - Fixed dp_parse_spg() to work with variable sets & lists (spr 2957).
 *                      - Fixed parsing in spg_conn_stmts() to limit the channel selection
 *                        to only words in the 'connect send to recv'.
 *                      - Fixed parsing everywhere to produce better error reporting.
 *  07/01/92    Dan     Fixed the "read paused flag" statement in spg_read_stmts().
 *                      Also added the capability of channel sets and lists to
 *                      be used (SPR #2665).
 *  02/04/92    BET     Added read pause statement to spg_rd_stmts()
 *  11/05/91	judd	ANSI Task Force
 *  12/09/91    BET     Removed AMI_VIOLATIONS2 from spg_conn_stmts()
 *                      and removed <word> from disconnect spg send from recv 
 *  07/24/91    BET     Added spg spg_conn_stmts() & spg_dcon_stmts()
 *  07/16/91    BET     Added Connect Spg send to Spg receive
 *  07/12/91    BET     Added Disconnect receive violations
 *  07/08/91    BET     Added Set receive channel parity
 *  06/04/91    BET     Added Send/Recv One/Two bit mode with preprocessor
 *                      functions.
 *  03/26/91    Dan     Created original containing the following routines:
 *                      "spg_read_stmts()", "spg_load_stmts()",
 *                      "spg_set_stmts()", and "spg_conn_stmts()".
 *
 *******************************************************************************
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include "include/spg_stmts.h"
#include "include/statement.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/dp_form_subs.h"
#include "include/ltx2_debug.h"
#include "include/lex.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/streq.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_spg_const.h"
#include "include/tsc_subs.h"

PRIVATE E_LIST *dp_parse_spg ();

/*-h- VOID spg_read_stmts (s) ...................................................
 *                                                                              :
 *      STMT    *s          - the statement that is parsed                      :
 *                                                                              :
 *  NOTE:    Already parsed "READ DP SPG"                                       :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  1.  "read dp spg <ch_expr> (reg)/(smem)/(dmem) [(r818)/(l818)] (msb)/(lsb)  :
 *       [(incr)/(decr)/(hold)] adr <lexpr> [packed <wexpr>] mem width <wexpr>  :
 *       data width <wexpr> (into <wexpr>)/([for <wexpr> times] into <warray>)/ :
 *       ([for <wexpr> times] seq into <warray>)"                               :
 *                                                                              :
 *  2.     READ DP SPG | SEND | <wexpr> [TWO BIT MODE] FROM <lexpr> ...         :
 *                     | RECV |                                                 :
 *                                                                              :
 *     ... [WITH OFFSET <lexpr>] [FOR <wexpr> POINTS] INTO |<w_array>| ...      :
 *                                                         |<l_array>|          :
 *                                                                              :
 *     ... [MODULO <shexpr>  [SHIFTED <wexpr>] [SIGN EXTEND] ]                  :
 *                                                                              :
 *  3.  READ DP SPG | SEND | <wexpr> RUNNING FLAG INTO <bool_flag>              :
 *                  | RECV |                                                    :
 *                                                                              :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  02/04/92    BET     Added parsing of statement 3.                           :
 *  02/22/91    Dan     Added parsing of statement 2.                           :
 *..............................................................................:
 */
EXPORT VOID spg_read_stmts (STMT    *s)
    {
    E_LIST  *el_read;
    E_LIST  *el_spg;
    FP_LIST *fp_read;
    LVAL    lval_read;
    TSC_OPT def_opt1;
    TSC_OPT def_opt2;
    TSC_OPT def_opt3;
    WORD    mode;
    WORD    read_info = 0;
    BOOL    no_points = NO;
    COUNT   id_pos;   

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    /*
     *  READ DP SPG: (send)/(recv) <wexpr> [two bit mode] from <lexpr> [with offset <lexpr>]
     *               [for <wexpr> points] into (<w_array>)/(<l_array>) 
     *               [modulo <shexpr> [shifted <wexpr>] [sign extend] ];
     */

    if (found (K_SEND))
        mode = DP_SPG_SEND;
    else if (found_id ("recv"))
        mode = DP_SPG_RECV;
    else
        {
        dp_form_read_device (s, DP_SPG_BD);     /* STATEMENT #1 */
        return;
        }

    id_pos = next_pos();
    el_spg = dp_parse_spg();  /* el_type = data_type, data_size, data */

    /*
     *  READ DP SPG: (send/recv) <spg_expr> running flag <bool_expr>
     */
    if ( found_id ("running") )
        {
        need_id ("flag");
        need_id ("into");

        get_lval(&bool_typ, &lval_read, SCALAR);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);

        el_read = tsc_fill_int_el (ST_WORD, mode);
        tsc_append_el(&el_read,el_spg);
        fp_read = tsc_build_fp (DP_SPG_RUNNING_FLAG, el_read);
        }

    else
        {
        /*
         * ... [two bit mode] ...
         */
        if (found_id ("two"))
            {
            need_id ("bit");
            need (K_MODE);
            need_id ("from");
            read_info = DP_SPG_TWO_BIT_MODE;
            }
        else if (found_id ("from"))
            read_info = DP_SPG_ONE_BIT_MODE;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'running', 'two', or 'from'");

        /* continue with the 'read data mem' instruction */

        /* spg channel type must have been a word by here */
        if (el_spg->expr->value.vals.val == DP_SPG_SET_ID) 
            p_error_pos(WRONG_TYPE, id_pos, "set", "word");
        else if ( (el_spg->expr->value.vals.val == DP_SPG_LIST_ID) 
               || (el_spg->expr->value.vals.val == DP_SPG_VAR_LIST_ID) )
            p_error_pos(WRONG_TYPE, id_pos, "list", "word");


        el_read = tsc_fill_int_el (ST_WORD, mode);
        tsc_append_el(&el_read,el_spg->next);  /* just take off the word */

        /* from <lexpr> */
        tsc_get_and_append_el (&el_read, unsigned_typ, DEFAULT_TC);  /* a label in 4.3 */

        /* set up the error strings */
        def_opt1.found = YES;
        def_opt2.found = def_opt3.found = NO;
        sprintf (def_opt1.err_txt, "%s", "'with', 'for', or ");
        sprintf (def_opt2.err_txt, "%s", "'for', or ");
        sprintf (def_opt3.err_txt, "%s", "");

        /*
         * ... [with offset <lexpr>] ...
         */
        if (found_id ("with"))
            {
            need_id("offset");
            tsc_get_and_append_el (&el_read, unsigned_typ, DEFAULT_TC);
            def_opt2.found = YES;
            }
        else
            tsc_fill_and_append_int_el (&el_read, ST_LWORD, 0); /* no offset */
    
        /*
         * ... [for <wexpr> points] ...
         */
        if (found (K_FOR))
            {
            tsc_get_and_append_el (&el_read, word_typ, DEFAULT_TC);
            need_id ("points");
            def_opt3.found = YES;
            }
        else
            no_points = YES;

        /*
         * ... into (<w_array>)/(<l_array>) ...
         */
        tsc_need_id_ck_opt_errs ("into", &def_opt3, &def_opt2, &def_opt1);

        /*
         * !!!!!!!!!  ADD IN THE LONG_WORD ARRAY OPTION LATER  !!!!!!!!! 
         *            The rest of this routine works fine.  Just replace
         *            the get_lval call below.
         * get_lval (&wd_lwd_array_typ, &lval_read, ANY_ARRAY);
         */
        get_lval (&wd_array_typ, &lval_read, ANY_ARRAY);
        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
    
        if (lval_read.typ.base_typ == ST_WORD)
            {
            read_info |= DP_SPG_WORD_ARRAY;
            if (no_points && lval_read.typ.dim)
                tsc_fill_and_append_int_el (&el_read, ST_WORD,
                             (lval_read.typ.dim->hi *
                              lval_read.typ.dim->size / sizeof(WORD)) );
            }
        else if (lval_read.typ.base_typ == ST_LWORD)
            {
            read_info |= DP_SPG_LWORD_ARRAY;
            if (no_points && lval_read.typ.dim)
                tsc_fill_and_append_int_el (&el_read, ST_WORD,
                             (lval_read.typ.dim->hi *
                              lval_read.typ.dim->size / sizeof(LWORD)) );
            }
        else
            p_error (WRONG_TYPE, d_find_type (lval_read.typ.base_typ),
                     "'word array', or 'lword array'");
    
        /*
         * ... [modulo <shexpr> [shifted <wexpr>] [sign extend] ] ...
         */
        if (found_id ("modulo"))
            {
            tsc_get_and_append_el (&el_read, short_typ, DEFAULT_TC);
    
            /* set up the error strings */
            def_opt1.found = YES;
            def_opt2.found = def_opt3.found = NO;
            sprintf (def_opt1.err_txt, "%s", "'shifted', 'sign', or 'end of line'");
            sprintf (def_opt2.err_txt, "%s", "'sign', or 'end of line'");
            sprintf (def_opt3.err_txt, "%s", "'end of line'");

            if (found_id ("shifted"))
                {
                tsc_get_and_append_el (&el_read, word_typ, DEFAULT_TC);
                def_opt2.found = YES;
                }
            else
                tsc_fill_and_append_int_el (&el_read, ST_WORD, 0); /* no shifted */

            if (found_id ("sign"))
                {
                need_id ("extend");
                read_info |= DP_SPG_SIGN_EXT;
                def_opt3.found = YES;
                }
            else
                read_info |= DP_SPG_NO_SIGN_EXT;
    
            tsc_check_opt_errs (&def_opt3, &def_opt2, &def_opt1);
            }
        else
            {
            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                 "'end of line', or 'modulo'");

            if (lval_read.typ.base_typ == ST_WORD)
                tsc_fill_and_append_int_el (&el_read, ST_SHORT, 16); /* default modulo */
            else
                tsc_fill_and_append_int_el (&el_read, ST_SHORT, 32); /* default modulo */
    
            /* if no modulo, then no shifted AND no sign extend must be used */
            tsc_fill_and_append_int_el (&el_read, ST_WORD, 0); /* no shifted */
            read_info |= DP_SPG_NO_SIGN_EXT;
            }
    
        tsc_fill_and_append_int_el (&el_read, ST_WORD, read_info);
        fp_read = tsc_build_fp (DP_READ_SPG_DATA_MEM, el_read);
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
    }


/*-h- VOID spg_load_stmts (s) ...................................................
 *                                                                              :
 *      STMT    *s          - the statement that is parsed                      :
 *                                                                              :
 *  NOTE:    Already parsed "LOAD DP SPG"                                       :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  1.     LOAD DP SPG | SEND | <wexpr> [TWO BIT MODE] AT <lexpr> ...           :
 *                     | RECV |                                                 :
 *                                                                              :
 *     ... [WITH OFFSET <lexpr>] [FOR <wexpr> POINTS] WITH |<w_array>| ...      :
 *                                                         |<l_array>|          :
 *                                                                              :
 *     ... [MODULO <shexpr>  [SHIFTED <wexpr>] ]                                :
 *                                                                              :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  02/22/91    Dan     Created with statement 1.                               :
 *..............................................................................:
 */
EXPORT VOID spg_load_stmts (STMT    *s)
    {
    E_LIST  *el_load;
    E_LIST  *el_ptr;
    FP_LIST *fp_load;
    WORD    load_info = 0;
    BOOL    no_points = NO;

    el_load = el_ptr = (E_LIST *)NULL;
    fp_load = (FP_LIST *)NULL;

    /*
     *  LOAD DP SPG: (send)/(recv) <wexpr> [two bit mode] at <lexpr> [with offset <lexpr>]
     *               [for <wexpr> points] with (<w_array>)/(<l_array>) 
     *               [modulo <shexpr> [shifted <wexpr>] ];
     */

    if (found (K_SEND))
        el_load = tsc_fill_int_el (ST_WORD, DP_SPG_SEND);
    else if (found_id ("recv"))
        el_load = tsc_fill_int_el (ST_WORD, DP_SPG_RECV);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'send', or 'recv'");

    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);

    /*
     * ... [two bit mode] at <lexpr> ...
     */
    if (found_id ("two"))
        {
        need_id ("bit");
        need (K_MODE);
        need (K_AT);
        load_info = DP_SPG_TWO_BIT_MODE;
        }
    else if (found (K_AT))
        load_info = DP_SPG_ONE_BIT_MODE;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at', or 'two'");

    tsc_get_and_append_el (&el_load, unsigned_typ, DEFAULT_TC);  /* a label in 4.3 */


    /*
     *   NOTE: If the [with offset <lexpr>] AND the [for <wexpr> points] options
     *         are BOTH left out, then the compiler expects an array variable to
     *         be specified and never checks for the 'points' option.
     */
    /*
     * ... [with offset <lexpr>] ...
     */
    if (found_id ("with"))
        {
        if (found_id ("offset"))
            tsc_get_and_append_el (&el_load, unsigned_typ, DEFAULT_TC);
        else
            {
            tsc_fill_and_append_int_el (&el_load, ST_LWORD, 0); /* no offset */
            no_points = YES;    /* assumes the 'points' option was not used */
            }
        }
    else
        tsc_fill_and_append_int_el (&el_load, ST_LWORD, 0); /* no offset */

    /*
     * ... [for <wexpr> points] ...
     */
    if (!no_points)    /* check only if 'with array_var' was not already used */
        {
        if (found (K_FOR))
            {
            tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
            need_id ("points");
            need_id ("with");
            }
        else if (found_id ("with"))
            no_points = YES;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'with', or 'for'");
        }

    /*
     * ... with (<w_array>)/(<l_array>) ...
     */
        /*
         * !!!!!!!!!  ADD IN THE LONG_WORD ARRAY OPTION LATER  !!!!!!!!! 
         *            The rest of this routine works fine.  Just replace
         *            the tsc_get_el call below.
         * el_ptr = tsc_get_el (wd_lwd_array_typ, ANY_ARRAY);
         */
    el_ptr = tsc_get_el (wd_array_typ, ANY_ARRAY);
    el_ptr->flags = BLK_DATA;

    if (el_ptr->expr->typ.base_typ == ST_WORD)
        {
        load_info |= DP_SPG_WORD_ARRAY;
        if (no_points && el_ptr->expr->typ.dim)
            tsc_fill_and_append_int_el (&el_load, ST_WORD,
                         (el_ptr->expr->typ.dim->hi *
                          el_ptr->expr->typ.dim->size / sizeof(WORD)) );
        }
    else if (el_ptr->expr->typ.base_typ == ST_LWORD)
        {
        load_info |= DP_SPG_LWORD_ARRAY;
        if (no_points && el_ptr->expr->typ.dim)
            tsc_fill_and_append_int_el (&el_load, ST_WORD,
                         (el_ptr->expr->typ.dim->hi *
                          el_ptr->expr->typ.dim->size / sizeof(LWORD)) );
        }
    else
        p_error (WRONG_TYPE, d_find_type (el_ptr->expr->typ.base_typ),
                 "'word array', or 'lword array'");

    /*
     * ... [modulo <shexpr> [shifted <wexpr>] ] ...
     */
    if (found_id ("modulo"))
        {
        tsc_get_and_append_el (&el_load, short_typ, DEFAULT_TC);

        if (found_id ("shifted"))
            tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
        else if (found (L_EOL))
            tsc_fill_and_append_int_el (&el_load, ST_WORD, 0); /* no shifted */
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "'end of line', or 'shifted'");
        }
    else
        {
        if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "'end of line', or 'modulo'");

        if (el_ptr->expr->typ.base_typ == ST_WORD)
            tsc_fill_and_append_int_el (&el_load, ST_SHORT, 16); /* default modulo */
        else
            tsc_fill_and_append_int_el (&el_load, ST_SHORT, 32); /* default modulo */

        /* if no modulo, then no shifted must be used */
        tsc_fill_and_append_int_el (&el_load, ST_WORD, 0); /* no shifted */
        }

    tsc_fill_and_append_int_el (&el_load, ST_WORD, load_info);

    fp_load = tsc_build_fp (DP_LOAD_SPG_DATA_MEM, el_load);
    tsc_build_write_ap (s, el_ptr, fp_dev, fp_load, fp_end);
    }

/*-h- VOID spg_set_stmts (s) ....................................................
 *                                                                              :
 *      STMT    *s          - the statement that is parsed                      :
 *                                                                              :
 *  NOTE:    Already parsed "SET DP SPG"                                        :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  1.     SET DP SPG | SEND | <wexpr> START ADR TO <lexpr> ...                 :
 *                    | RECV |                                                  :
 *                                                                              :
 *     ... [WITH OFFSET <lexpr>]                                                :
 *                                                                              :
 *  2.     SET DP SPG | SEND | | <wexpr> | TO | ONE BIT MODE WITH ...           :
 *                    | RECV | | <set>   |    | TWO BIT MODE WITH ...           :
 *                             | <list>  |                                      :
 *                                                                              :
 *     ... FUNC[TION] <spg_func1>                                       |       :
 *     ... RECV_H FUNC[TION] <spg_func2> RECV_L FUNC[TION] <spg_func3>  |       :
 *                                                                              :
 *                                                                              :
 *  3.     SET DP SPG RECV <spg_expr> PARITY TO | ODD  |                        :
 *                                              | EVEN |                        :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  07/08/91    BET     Added parsing of statement 3                            :
 *  06/04/91    BET     Added preprocessor parsing to statement 2               :
 *  06/09/91    BET     Added parsing of statement 2                            :
 *  02/22/91    Dan     Added parsing of statement 1.                           :
 *..............................................................................:
 */
EXPORT VOID spg_set_stmts (STMT *s) 
    {
    E_LIST  *el_set;
    E_LIST  *el_type;
    FP_LIST *fp_set;
    WORD    sel_bit_md;
    WORD    func_sel    = 0;   /* no function default */
    WORD    mode;
    COUNT   id_pos;

    el_set = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;
    
    if (found (K_SEND))
        mode = DP_SPG_SEND;
    else if (found_id ("recv"))
        mode = DP_SPG_RECV;
    else
        {
        /*
         *  SET DP SPG <CH_EXPR>:     reg/smem/dmem/ ... ;    STATEMENT #1
         */
        dp_form_set_device (s, DP_SPG_BD); 
        return;
        }

    /*
     *  SET DP SPG :  examine send/recv <expr>;
     */
    id_pos = next_pos ();
    el_type = dp_parse_spg();  /* el_type = data_type, data_size, data */

    /*
     *  SET DP SPG :  send <wexpr> to (one/two) bit mode;
     */
    if ( found (K_TO) )         /* We found the ONE or TWO BIT MODE */
        {
        if (found_id ("one") )
            sel_bit_md =  DP_SPG_ONE_BIT_MODE;
        else if (found_id ("two") )
            sel_bit_md =  DP_SPG_TWO_BIT_MODE;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'one' or 'two'");

        need_id ("bit");
        need (K_MODE);

        if (mode == DP_SPG_RECV)
            {
            need_id ("with");
            func_sel =  DP_SPG_FUNC_SET;

            if (sel_bit_md == DP_SPG_ONE_BIT_MODE)
                {
                if (!found (K_FUNCTION) && !found_id ("func"))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'func', or 'function'");

                if (found_id ("nor"))
                    func_sel |= DP_SPG_NOR_1;
                else if (found_id ("h_not"))
                    func_sel |= DP_SPG_H_NOT_1;
                else if (found_id ("l_not"))
                    func_sel |= DP_SPG_L_NOT_1;
                else if (found (K_XOR))
                    func_sel |= DP_SPG_XOR_1;
                else if (found_id ("nand"))
                    func_sel |= DP_SPG_NAND_1;
                else if (found (K_AND))               
                    func_sel |= DP_SPG_AND_1;
                else if (found_id ("xnor"))
                    func_sel |= DP_SPG_XNOR_1;
                else if (found_id ("l"))
                    func_sel |= DP_SPG_L_1;
                else if (found_id ("h"))
                    func_sel |= DP_SPG_H_1;
                else if (found (K_OR))
                    func_sel |= DP_SPG_OR_1;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'nor', 'h_not', 'l_not', 'xor', 'nand', 'and', 'xnor', 'l', 'h', or 'or'");

                }
            else      /* 2-bit mode */
                {
                need_id ("recv_h");

                if (!found (K_FUNCTION) && !found_id ("func"))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'func', or 'function'");

                if (found_id ("h") )
                    func_sel |= DP_SPG_H_2H;
                else if (found_id ("h_not") )
                    func_sel |= DP_SPG_H_NOT_2H;
                else if (found (K_AND) )
                    func_sel |= DP_SPG_AND_2H;
                else if (found_id ("nand") )
                    func_sel |= DP_SPG_NAND_2H;
                else if (found (K_OR) )
                    func_sel |= DP_SPG_OR_2H;
                else if (found_id ("nor") )
                    func_sel |= DP_SPG_NOR_2H;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                          "'h', 'h_not', 'and', 'nand', 'or', or 'nor'");

                need_id ("recv_l");

                if (!found (K_FUNCTION) && !found_id ("func"))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'func', or 'function'");

                if (found_id ("l") )
                    func_sel |= DP_SPG_L_2L;
                else if (found_id ("l_not") )
                    func_sel |= DP_SPG_L_NOT_2L;
                else if (found (K_AND) )
                    func_sel |= DP_SPG_AND_2L;
                else if (found_id ("nand") )
                    func_sel |= DP_SPG_NAND_2L;
                else if (found (K_OR) )
                    func_sel |= DP_SPG_OR_2L;
                else if (found_id ("nor") )
                    func_sel |= DP_SPG_NOR_2L;
                else if (found (K_XOR) )
                    func_sel |= DP_SPG_XOR_2L;
                else if (found_id ("xnor") )
                    func_sel |= DP_SPG_XNOR_2L;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                          "'l', 'l_not', 'and', 'nand', 'or', 'nor', 'xor', or 'xnor'");
                }
            }

        el_set = tsc_fill_int_el (ST_WORD, mode);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, sel_bit_md | func_sel);
        tsc_append_el(&el_set,el_type);

        fp_set = tsc_build_fp (DP_SPG_SET_BIT_MODE, el_set);
        }

    /*
     *  SET DP SPG :  (send/recv) <wexpr> start adr to <lexpr>;
     */
    else if ( found (K_START) ) 
        {
        if (el_type->expr->value.vals.val == DP_SPG_SET_ID) 
            p_error_pos(WRONG_TYPE, id_pos, "set", "word");
        else if ( (el_type->expr->value.vals.val == DP_SPG_LIST_ID) 
               || (el_type->expr->value.vals.val == DP_SPG_VAR_LIST_ID) )
            p_error_pos(WRONG_TYPE, id_pos, "list", "word");

        need_id ("adr");
        need (K_TO);

        el_set = tsc_fill_int_el (ST_WORD, mode);
        tsc_append_el(&el_set,el_type->next);   /* put on just the word */
        tsc_get_and_append_el (&el_set, unsigned_typ, DEFAULT_TC);

        if (found_id ("with"))
            {
            need_id("offset");
            tsc_get_and_append_el (&el_set, unsigned_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            tsc_fill_and_append_int_el (&el_set, ST_LWORD, 0); /* no offset */
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'with', or 'end of line'");

        fp_set = tsc_build_fp (DP_SET_SPG_START_ADR, el_set);
        }
    /*
     *  SET DP SPG :  recv <expr> parity to (odd/even)
     */
    else if ( (mode == DP_SPG_RECV) && (found_id ("parity")) )
        {
        need (K_TO);
        if ( found_id ("odd") )
            func_sel = DP_SPG_ODD_PARITY;
        else if ( found_id ("even") )
            func_sel = DP_SPG_EVEN_PARITY;
        else
           p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'odd' or 'even'");

        el_set = tsc_fill_int_el (ST_WORD, mode);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, func_sel);
        tsc_append_el(&el_set,el_type);

        fp_set = tsc_build_fp (DP_SPG_SET_BIT_MODE, el_set);
        }

    else
        if (mode == DP_SPG_SEND)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                          "'to', or 'start'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                          "'to', 'start' or 'parity'");


    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }

/*-h- VOID spg_dcon_stmts (s) ...................................................
 *                                                                              :
 *      STMT    *s          - the statement that is parsed                      :
 *                                                                              :
 *  NOTE:    Already parsed "DISCONNECT DP SPG"                                 :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  1.     DISCONNECT DP SPG RECV <spg_expr> FROM | SPGF1 |                     :
 *                                                | SPGF2 |                     :
 *                                                                              :
 *  2.     DISCONNECT DP SPG SEND FROM RECV <spg_expr> COMPARE DATA             :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  07/12/91    BET     Created for statement 1                                 :
 *  07/18/91    BET     Added statement 2                                       :
 *..............................................................................:
 */
EXPORT VOID spg_dcon_stmts (STMT *s)
    {
    E_LIST  *el_conn;
    E_LIST  *el_spg;
    FP_LIST *fp_conn;

    el_conn = el_spg = (E_LIST *)NULL;
    fp_conn = (FP_LIST *)NULL;

    /*
     *  DISCONNECT DP SPG: send ...
     */

    if (found (K_SEND))
        {
        /*
         *  DISCONNECT DP SPG SEND FROM RECV <word> COMPARE DATA
         */
        need_id ("from");
        need_id ("recv");
        el_spg = dp_parse_spg(); 
        need_id ("compare");
        need_id ("data");

        fp_conn = tsc_build_fp (DP_SPG_DCON_SEND_RECV, el_spg);  /* only needs chan info */
        }

    /*
     *  DISCONNECT DP SPG: recv <spg_expr> FROM...
     */
    else if ( found_id ("recv"))
        {
        el_spg = dp_parse_spg();
        need_id ("from");
        
        /*
         *  DISCONNECT DP SPG: recv <spg_expr> FROM SPGF1 | SPGF2 ...
         */
        /* SPG_FAIL1 or SPG_FAIL2 will set the violations bits 3 - 0 to zero,     */
        /* this will allow the smart routine SPG_CONN_VIOL to act as a disconnect */
        /* routine as well.                                                       */
        if (found_id ("spgf1") )
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, SPG_FAIL1 );
        else if (found_id ("spgf2") )
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, SPG_FAIL2 );
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'spgf1' or 'spgf2'");

         /* fill in the IPG # field with 1 so the simulator check won't barf */
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, 1);
                                      
        tsc_append_el(&el_conn,el_spg);
        fp_conn = tsc_build_fp (DP_SPG_CONN_VIOL, el_conn);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'send', or 'recv'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    } 

/*-h- VOID spg_conn_stmts (s) ...................................................
 *                                                                              :
 *      STMT    *s          - the statement that is parsed                      :
 *                                                                              :
 *  NOTE:    Already parsed "CONNECT DP SPG"                                    :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  1.     CONNECT DP SPG | SEND | <spg_expr> TO IPG <wexpr>                    :
 *                        | RECV |                                              :
 *                                                                              :
 *  SYNTAX:                                                                     :
 *  2.     CONNECT DP SPG RECV <spg_expr> | COMPARE          | TO | SPGF1 | ... :
 *                                        | DIFF[ERENTIAL]   |    | SPGF2 |     :
 *                                        | PARITY           |                  :
 *                                        | AMI[_VIOLATION]1 |                  :
 *                                                                              :
 *                                                        ... [ON IPG <wexpr>]  :
 *                                                                              :
 *  3.     CONNECT DP SPG SEND <wexpr> TO RECV <wexpr> COMPARE DATA             :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  07/16/91    BET     Added SEND TO RECV COMPARE DATA                         :
 *  06/14/91    BET     Added Recv. Violation with statement                    :
 *  03/28/91    Dan     Created with statement 1.                               :
 *..............................................................................:
 */
EXPORT VOID spg_conn_stmts (STMT *s)
    {
    E_LIST  *el_conn;
    E_LIST  *el_spg;
    FP_LIST *fp_conn;
    COUNT   pos;   
    WORD    viol_set     = 0;
    WORD    set_spg_flag = 0;
    WORD    num = 0;
    TEXT    *err_msg;
    TEXT    txt_buf[MAX_ERR_SIZE];
    WORD    count;
    WORD    mask;
    WORD    i;

    el_conn = el_spg =  (E_LIST *)NULL;
    fp_conn = (FP_LIST *)NULL;

    /*
     *  CONNECT DP SPG: send ...
     */

    if (found (K_SEND))
        {
        pos = next_pos();          /* save for error recording */
        el_spg = dp_parse_spg();  /* el_spg = data_type, data_size, data */
        need (K_TO);

        /*
         *  CONNECT DP SPG: send <spg_id> to ipg ...
         */
        if (found_id ("ipg"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_SPG_SEND);
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            tsc_append_el(&el_conn,el_spg);
            fp_conn = tsc_build_fp (DP_SPG_CONN_IPG, el_conn);
            }
        /*
         *  CONNECT DP SPG: send <wexpr> to recv wexpr compare data ...
         */
        else if (found_id ("recv") )
            {
            if (el_spg->expr->value.vals.val == DP_SPG_SET_ID) 
                p_error_pos(WRONG_TYPE, pos, "set", "word");
            else if ( (el_spg->expr->value.vals.val == DP_SPG_LIST_ID) 
                   || (el_spg->expr->value.vals.val == DP_SPG_VAR_LIST_ID) )
                p_error_pos(WRONG_TYPE, pos, "list", "word");

            tsc_append_el(&el_conn,el_spg->next);    /* just take off the word */

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);

            need_id ("compare");
            need_id ("data");
            fp_conn = tsc_build_fp (DP_SPG_SEND_RECV, el_conn);
            }                         

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'ipg', or 'recv'");
        }

    /*
     *  CONNECT DP SPG: recv ...
     */
    else if ( found_id ("recv") )
        {
        el_spg = dp_parse_spg();

        /*
         *  CONNECT DP SPG: recv <expr> to ...
         */
        if (found (K_TO) )
            {
            /*
             *  CONNECT DP SPG: recv <spg_id> to ipg ...
             */
            need_id ("ipg");
            el_conn = tsc_fill_int_el (ST_WORD, DP_SPG_RECV);
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            tsc_append_el(&el_conn,el_spg);
            fp_conn = tsc_build_fp (DP_SPG_CONN_IPG, el_conn);
            }
          
        
        /*
         *  CONNECT DP SPG: recv <expr> violations ....
         */
        else
            {
            do       /* evaluate the violation options */
                {
                if (viol_set == SPG_ALL_VIOLATIONS)
                    p_error (ALL_OPTIONS, "violations");

                if (found_id ("compare"))
                    {
                    if (viol_set & SPG_COMPARE)
                        p_error (MULT_OPTION, "compare");
                    viol_set  |= SPG_COMPARE;
                    num++;
                    }
        
                else if ( found_id ("diff") || found_id ("differential") )
                    {
                    if (viol_set & SPG_DIFF)
                        p_error (MULT_OPTION, "diff or differential");
                    viol_set  |= SPG_DIFF;
                    num++;
                    }
        
                else if (found_id ("parity"))
                    {
                    if (viol_set & SPG_PARITY)
                        p_error (MULT_OPTION, "parity");
                    viol_set  |= SPG_PARITY;
                    num++;
                    }
        
                else if ( found_id ("ami1") || found_id ("ami_violation1") )
                    {
                    if (viol_set & SPG_AMI1)
                        p_error (MULT_OPTION, "ami1 or ami_violation1");
                    viol_set  |= SPG_AMI1;
                    num++;
                    }
                else
                    {
                    txt_buf[0]  = (TEXT)0;
                    err_msg     = txt_buf;
                    count       = 0;

                    if (viol_set == 0)
                        strcat (err_msg, "'to', ");

                    for (i = 0, mask = 1; i < SPG_NUM_VIOLATIONS; i++, mask <<= 1)
                        if ((viol_set & mask) == 0)
                            {
                            count++;
                            if (count == (SPG_NUM_VIOLATIONS - num))
                                switch (mask) 
                                    {
                                    case SPG_COMPARE:
                                        strcat (err_msg, "or 'compare'");
                                        break;
                                    case SPG_DIFF:
                                        strcat (err_msg, "'diff', or 'differential'");
                                        break;
                                    case SPG_PARITY:
                                        strcat (err_msg, "or 'parity'");
                                        break;
                                    case SPG_AMI1:
                                        strcat (err_msg, "'ami1', or 'ami_violation1'");
                                        break;
                                    }
                            else
                                switch (mask) 
                                    {
                                    case SPG_COMPARE:
                                        strcat (err_msg, "'compare', ");
                                        break;
                                    case SPG_DIFF:
                                        strcat (err_msg, "'diff', 'differential', ");
                                        break;
                                    case SPG_PARITY:
                                        strcat (err_msg, "'parity', ");
                                        break;
                                    case SPG_AMI1:
                                        strcat (err_msg, "'ami1', ami_violation1', ");
                                        break;
                                    }
                            } 
        
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                    }
                }   while (found (O_COMMA));


            if (viol_set == SPG_ALL_VIOLATIONS)
                need (K_TO);
            else
                if (!found (K_TO))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',', or 'to'");

            if (found_id ("spgf1") )
                set_spg_flag = SPG_FAIL1;
            else if (found_id ("spgf2") )
                set_spg_flag = SPG_FAIL2;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'spgf1', or 'spgf2'");
    
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, set_spg_flag | viol_set );

            if (found_id ("on"))        /* look for the [on ipg #] option */
                {
                need_id ("ipg");
                tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                if ((set_spg_flag & SPG_FAIL2) == SPG_FAIL2)
                    tsc_fill_and_append_int_el (&el_conn, ST_WORD, 2); /* default to IPG2 */
                else
                    tsc_fill_and_append_int_el (&el_conn, ST_WORD, 1); /* default to IPG1 */
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line', or 'on'");

                    
            tsc_append_el(&el_conn,el_spg);
            fp_conn = tsc_build_fp (DP_SPG_CONN_VIOL, el_conn);
            }
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'send', or 'recv'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    return;
    }

/*-h- PRIVATE E_LIST *dp_parse_spg () ..........................................
 *                                                                             :
 *      Parses a "<spg_expr>" test statement clause.  It returns an expression :
 *      list where the first WORD is the type, the second WORD represents the  :
 *      number of words to follow, and the third WORD and beyond is the data.  :
 *                                                                             :
 *                el -> data_type        [WORD]  * WORD, SET, or LIST   *      :
 *                      data_size        [WORD]  * # of words to follow *      :
 *                      data_element 1   [WORD]  * data                 *      :
 *                      data_element 2   [WORD]                                :
 *                            :                                                :
 *                            :                                                :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE E_LIST *dp_parse_spg ()
    {
    E_LIST  *el_tmp;
    E_LIST  *el;
    COUNT   pos;   

    el = el_tmp = (E_LIST *)NULL;

    /*
     *  ... DP SPG (SEND/RECV): <spg_expr> ... ;
     */

    pos = next_pos();
    el_tmp = tsc_get_el (chid_typ, DEFAULT_TC);

    switch (el_tmp->expr->typ.base_typ) 
        {
        case ST_WORD:
            el = tsc_fill_int_el (ST_WORD, DP_SPG_WORD_ID);
            break;

        case ST_SET:
            el = tsc_fill_int_el (ST_WORD, DP_SPG_SET_ID);

            if (el_tmp->expr->e_type == X_SETCON)
                {
                if (el_tmp->expr->value.vals.set.setlen > DP_SPG_SET_SIZE)
                    p_error_pos(GENERIC, pos, "Invalid SPG specifier!");
                else
                    el_tmp->size = (LCOUNT) el_tmp->expr->value.vals.set.setlen;
                }
            else
                el_tmp->size = DP_SPG_SET_SIZE;
            break;

        case ST_LIST:
            if (el_tmp->expr->e_type == X_LISTCON)
                el = tsc_fill_int_el (ST_WORD, DP_SPG_LIST_ID);
            else
                {
                el = tsc_fill_int_el (ST_WORD, DP_SPG_VAR_LIST_ID);
                el_tmp->flags = VD_DATA;
                }
            break;
        }
    tsc_append_el (&el,el_tmp);
    return (el);
    }
 

