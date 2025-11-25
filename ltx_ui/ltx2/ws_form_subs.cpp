/* ws_form_subs.c - Parser for LTX2 WS test statements. 
 */ 
/*  
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 */

/* 
 *  Revision History:  
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *      05-Nov-91   Wendy	ANSI task force
 *      15-Mar-89   DAW     Fixed bug with loading wm cal factors instead of
 *                              ws cal factors.
 *      01-Mar-89   DAW     Added ws_form_set ().
 *      27-Feb-89   DAW     Added ws_form_read ().
 *      13-Feb-89   DAW     Created file.
 *
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/ws_form_subs.h"

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/ms_fcttab.h"
#include "include/ms_ap_const.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/tsc_form_subs.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/subs.h"
#include "include/ws_eval_subs.h"

/*-h- VOID ws_form_conn (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "connect ws ..." test statement and returns it.               :
 *                                                                             :
 *.............................................................................:
 */
VOID ws_form_conn (STMT    *s)
    {
    E_LIST      *el_conn;
    FP_LIST     *fp_conn;


    /*
     *  CONNECT WS:     to chan/matrix/wm/dvm/test ... kelvin/non-kelvin ;
     */

    need (K_TO);

    /*
     *  CONNECT WS TO:  chan <wexpr> ... ;
     */

    if (found_id ("chan"))
        {
        el_conn = tsc_fill_int_el (ST_WORD, WS_CHAN); 
        tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
        }

    /*
     *  CONNECT WS TO:  matrix ... ;
     */

    else if (found_id ("matrix"))   
        {
        el_conn = tsc_fill_int_el (ST_WORD, WS_MATRIX); 
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
        }

    /*
     *  CONNECT WS TO:  wm ... ;
     */

    else if (found_id ("wm"))   
        {
        el_conn = tsc_fill_int_el (ST_WORD, WS_WM); 
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
        }

    /*
     *  CONNECT WS TO:  dvm ... ;
     */

    else if (found_id ("dvm"))   
        {
        el_conn = tsc_fill_int_el (ST_WORD, WS_DVM); 
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
        }

    /*
     *  CONNECT WS TO:  test head ... ;
     */

    else if (found (K_TEST))   
        {
        need_id ("head");
        el_conn = tsc_fill_int_el (ST_WORD, WS_TEST_HEAD); 
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'chan', 'matrix', 'wm', 'dvm', or 'test'");

    /*
     *  CONNECT WS TO ...:  kelvin/non-kelvin ;
     */

    if (found_id ("kelvin"))
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, WS_KELVIN);

    else if (found_id ("non"))
        {
        need (O_MINUS);
        need_id ("kelvin");   
        tsc_fill_and_append_int_el (&el_conn, ST_WORD, WS_NON_KELVIN);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'kelvin', or 'non-kelvin'");
                                                         
    fp_conn = tsc_build_fp (WS_CONNECT, el_conn);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    return;
    }

/*-h- VOID ws_form_load (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "load ws ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID ws_form_load (STMT    *s)
    {

    TSC_OPT     def_opt;
    E_LIST      *el_load;
    E_LIST      *el_ptn;
    E_LIST      *el_tmp;
    FP_LIST     *fp_load; 
    TSC_OPT     max_opt;

     
    el_ptn = (E_LIST *)NULL;

    /*
     *  LOAD WS:    [prescaled] x/b/ha ... ;
     */

    if (found_id ("prescaled"))
        {
        /*
         *  LOAD WS PRESCALED:  x <warray> into mem a/b adr <int_expr> ;
         */

        if (found_id ("x"))
            {
            el_load         = tsc_fill_int_el (ST_WORD, WS_X); 
            el_ptn          = tsc_get_el (wd_array_typ, DEFAULT_TC);
            el_ptn->flags   = PTN_DATA;

            el_tmp = ws_eval_into_mem (); 
            
            tsc_append_el (&el_load, el_tmp);

            fp_load = tsc_build_fp (WS_LOAD_PS_ARRAY, el_load);
            }

        /*
         *  LOAD WS PRESCALED:  b <warray> into mem a/b adr <int_expr> ;
         */

        else if (found_id ("b"))
            {
            el_load         = tsc_fill_int_el (ST_WORD, WS_B); 
            el_ptn          = tsc_get_el (wd_array_typ, DEFAULT_TC);
            el_ptn->flags   = PTN_DATA;

            el_tmp = ws_eval_into_mem (); 
            
            tsc_append_el (&el_load, el_tmp);

            fp_load = tsc_build_fp (WS_LOAD_PS_ARRAY, el_load);
            }

        /*
         *  LOAD WS PRESCALED:  ha <warray> into mem a/b adr <int_expr> ;
         */

        else if (found_id ("ha"))
            {
            el_load         = tsc_fill_int_el (ST_WORD, WS_HA); 
            el_ptn          = tsc_get_el (wd_array_typ, DEFAULT_TC);
            el_ptn->flags   = PTN_DATA;

            el_tmp = ws_eval_into_mem (); 
            
            tsc_append_el (&el_load, el_tmp);

            fp_load = tsc_build_fp (WS_LOAD_PS_ARRAY, el_load);
            }

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'x', 'b', or 'ha'");
        } 

    /*
     *  LOAD WS:    x <farray> into mem a/b adr <int_expr> ... ;
     */

    else if (found_id ("x"))
        {
        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;
        el_load         = tsc_fill_int_el (ST_WORD, WS_X); 

        el_tmp = ws_eval_into_mem (); 
            
        tsc_append_el (&el_load, el_tmp);

        /*
         *  LOAD WS ... ADR <WEXPR>:    lpf off/'to <fexpr>' r to <fexpr> ;
         */

        need_id ("lpf");   
             
        if (found_id ("off"))
            tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);
   
        else if (found (K_TO))
            tsc_get_and_append_el (&el_load, float_typ, DEFAULT_TC);              

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off', or 'to'");
         
        need_id ("r");
        need (K_TO);
        tsc_get_and_append_el (&el_load, float_typ, DEFAULT_TC);              
        tsc_fill_and_append_flt_el (&el_load, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);

        fp_load = tsc_build_fp (WS_LOAD_MXB, el_load);
        }

    /*
     *  LOAD WS:    b <farray> into mem a/b adr <wexpr> ... ;
     */

    else if (found_id ("b"))
        {
        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;
        el_load         = tsc_fill_int_el (ST_WORD, WS_B); 

        el_tmp = ws_eval_into_mem (); 
            
        tsc_append_el (&el_load, el_tmp);

        /*
         *  LOAD WS ... ADR <INT_EXPR>:     lpf off/'to <fexpr>' r to <fexpr> ;
         */

        need_id ("lpf");   
             
        if (found_id ("off"))
            tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);
   
        else if (found (K_TO))
            tsc_get_and_append_el (&el_load, float_typ, DEFAULT_TC);              

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off', or 'to'");
         
        need_id ("r");
        need (K_TO);
        tsc_get_and_append_el (&el_load, float_typ, DEFAULT_TC);              
        tsc_fill_and_append_flt_el (&el_load, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);

        fp_load = tsc_build_fp (WS_LOAD_MXB, el_load);
        }

    /*
     *  LOAD WS:    ha <farray> into mem a/b adr <int_expr> ... ;
     */

    else if (found_id ("ha"))
        {
        def_opt.found   = YES;
        max_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'max', or 'end of line'");
        sprintf (max_opt.err_txt, "%s", "'end of line'");

        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;
        el_load         = tsc_fill_int_el (ST_WORD, WS_HA); 

        el_tmp = ws_eval_into_mem (); 
            
        tsc_append_el (&el_load, el_tmp);

        /*
         *  LOAD WS HA ... ADR <int_EXPR>:  lpf off/'to <fexpr>' [max <fexpr>] ;
         */

        need_id ("lpf");   
             
        if (found_id ("off"))
            tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);
   
        else if (found (K_TO))
            tsc_get_and_append_el (&el_load, float_typ, DEFAULT_TC);              

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off', or 'to'");

        fp_load = tsc_build_fp (WS_LOAD_TYPE, el_load);

        if (found_id ("max"))
            {
            max_opt.found   = YES;
            el_load         = tsc_get_el (float_typ, DEFAULT_TC); 
    
            tsc_build_and_append_fp (&fp_load, WS_Y_MAX, el_load);
            }

        el_load = tsc_fill_flt_el (ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_load, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_load, WS_LOAD_ARRAY, el_load);
        }

    /*
     *  LOAD WS:    [nominal] cal factors ;
     */

    else if (found_id ("nominal"))  
        {
        need_id ("cal");
        need_id ("factors");

        fp_load = tsc_build_fp (WS_LOAD_NOMINALS, (E_LIST *)NULL);
        }

    else if (found_id ("cal"))  
        {
        need_id ("factors");

        fp_load = tsc_build_fp (WS_LOAD_CAL_FACTORS, (E_LIST *)NULL);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'prescaled', 'x', 'b', 'ha', 'nominal', or 'cal'");

    tsc_build_write_ap (s, el_ptn, fp_dev, fp_load, fp_end);
    return;
    }

/*-h- VOID ws_form_read (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read ws ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID ws_form_read (STMT    *s)
    { 
    FP_LIST *fp_read;
    LVAL    lval_read;
                  

    /*
     *  READ WS:    w_adr/l_adr/f_adr into ... ;
     */

    if (tsc_form_read_adr (s))
        ;

    /*
     *  READ WS:    stat [fixed into <l_array> float into <f_array>] ;
     */

    else if (found_id ("stat"))
        {
        if (found_id ("fixed"))
            {
            need_id ("into");

            get_lval (&int_array_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            need (K_FLOAT);
            need_id ("into");

            get_lval (&flt_array_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            fp_read = tsc_build_fp (WS_READ_STAT_INTO, (E_LIST *)NULL);
            }

        else
            fp_read = tsc_build_fp (WS_READ_STAT, (E_LIST *)NULL);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }   

    /*
     *  READ WS:    cal stat/factors ... ;
     */

    else if (found_id ("cal"))
        {
        /*
         *  READ WS:    cal stat [into <int_array>] ;
         */

        if (found_id ("stat"))
            {
            if (found_id ("into"))
                {
                get_lval (&int_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

                fp_read = tsc_build_fp (WS_READ_CAL_STAT_INTO, (E_LIST *)NULL);
                }

            else
                fp_read = tsc_build_fp (WS_READ_CAL_STAT, (E_LIST *)NULL);
            }

        /*
         *  READ WS:    cal factors adr into <lexpr> ;
         */

        else   
            {
            need_id ("factors");
            need_id ("adr");
            need_id ("into");

            get_lval (&long_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);

            fp_read = tsc_build_fp (WS_READ_CALS_ADR, (E_LIST *)NULL);
            }

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read ws...");

    return;
    }

/*-h- VOID ws_form_set (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set ws ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID ws_form_set (STMT    *s)
    { 
    TSC_OPT         b_opt;
    TSC_OPT         def_opt;
    E_LIST          *el_set;
    FP_LIST         *fp_b;
    FP_LIST         *fp_m;
    FP_LIST         *fp_set;
    FP_LIST         *fp_x;
    TSC_OPT         lpf_opt;
    TSC_OPT         m_opt;
    TSC_OPT         max_opt;
    TSC_OPT         r_opt;
    TSC_OPT         x_opt;


    fp_set = (FP_LIST *)NULL;

    /*
     *  SET WS:     l_adr/w_adr/f_adr ... ;
     */

    if (tsc_form_set_adr (s))   
        return;

    /*
     *  SET WS:     debug flag on/off/'to <wexpr>' ;
     */

    else if (found_id ("debug"))   
        {
        need_id ("flag");

        if (found_id ("on"))
            el_set = tsc_fill_int_el (ST_WORD, 1);

        else if (found_id ("off"))   
            el_set = tsc_fill_int_el (ST_WORD, 0);

        else if (found (K_TO))
            el_set = tsc_get_el (word_typ, DEFAULT_TC);

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'on', 'off',  or 'to'");

        fp_set = tsc_build_fp (WS_SET_DEBUG, el_set);
        }

    /*
     *  SET WS:     timeout to <fexpr> ;
     */

    else if (found_id ("timeout"))
        {
        need (K_TO);

        el_set  = tsc_get_el (float_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (WS_TIMEOUT, el_set);
        }

    /*
     *  SET WS:     ha to <fexpr> [lpf off/'to <wexpr>'] [max <fexpr>]
     */

    else if (found_id ("ha"))   
        {
        def_opt.found   = YES;
        lpf_opt.found   = NO;
        max_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'lpf', 'max', or 'end of line'");
        sprintf (lpf_opt.err_txt, "%s", "'max', or 'end of line'");
        sprintf (max_opt.err_txt, "%s", "'end of line'");

        need (K_TO);

        el_set  = tsc_get_el (float_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (WS_SET_HA, el_set);

        if (found_id ("lpf"))   
            {
            lpf_opt.found = YES;

            if (found (K_TO))
                el_set = tsc_get_el (float_typ, DEFAULT_TC);

            else if (found_id ("off"))
                el_set = tsc_fill_flt_el (ST_FLOAT, 0.0); 

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'to', or 'off'");

            tsc_build_and_append_fp (&fp_set, WS_SET_LPF, el_set);
            }

        if (found_id ("max"))
            {
            max_opt.found   = YES;
            el_set          = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_set, WS_Y_MAX, el_set);
            }

        tsc_check_opt_errs (&max_opt, &lpf_opt, &def_opt);
        }

    /*
     *  SET WS:     [m to <fexpr> [,]] [x to <fepxr> [,]] [b to <fexpr> [,]] ...
     *              ... [r to <fexpr> [,]] [lpf off/'to <wexpr>']
     */

    else
        {
        def_opt.found   = YES;
        m_opt.found     = NO;
        x_opt.found     = NO;
        b_opt.found     = NO;
        r_opt.found     = NO;
        lpf_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'m', 'x', 'b', 'r', or 'lpf'");
        sprintf (m_opt.err_txt, "%s", "'x', 'b', 'r', 'lpf', or 'end of line'");
        sprintf (x_opt.err_txt, "%s", "'b', 'r', 'lpf', or 'end of line'");
        sprintf (b_opt.err_txt, "%s", "'r', 'lpf', or 'end of line'");
        sprintf (r_opt.err_txt, "%s", "'lpf', or 'end of line'");
        sprintf (lpf_opt.err_txt, "%s", "'end of line'");

        /*
         *  SET WS:     [m to <fexpr> [,]] ... ;
         */

        if (found_id ("m"))
            {
            need (K_TO);
            
            m_opt.found = YES;
            el_set      = tsc_get_el (float_typ, DEFAULT_TC);
            fp_m        = tsc_build_fp (WS_SET_M, el_set);

            found (O_COMMA);
            }

        /*
         *  SET WS ...:     [x to <fexpr> [,]] ... ;
         */

        if (found_id ("x"))
            {
            need (K_TO);

            x_opt.found = YES;
            el_set      = tsc_get_el (float_typ, DEFAULT_TC);
            fp_x        = tsc_build_fp (WS_SET_X, el_set);

            found (O_COMMA);
            }

        /*
         *  SET WS ...:     [b to <fexpr> [,]] ... ;
         */

        if (found_id ("b"))
            {
            need (K_TO);

            b_opt.found = YES;
            el_set      = tsc_get_el (float_typ, DEFAULT_TC);
            fp_b        = tsc_build_fp (WS_SET_B, el_set);

            found (O_COMMA);
            }

        /*
         *  SET WS ...:     [r to <fexpr> [,]] ... ;
         */

        if (found_id ("r"))
            {
            need (K_TO);

            r_opt.found = YES;
            el_set      = tsc_get_el (float_typ, DEFAULT_TC);
            fp_set      = tsc_build_fp (WS_SET_R, el_set);

            found (O_COMMA);
            }

        /*
         *  SET WS ...:     [lpf off/'to <wexpr>'] ;
         */

        if (found_id ("lpf"))   
            {
            lpf_opt.found = YES;

            if (found (K_TO))
                el_set = tsc_get_el (float_typ, DEFAULT_TC);

            else if (found_id ("off"))
                el_set = tsc_fill_flt_el (ST_FLOAT, 0.0); 

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'to', or 'off'");

            tsc_build_and_append_fp (&fp_set, WS_SET_LPF, el_set);
            }

        if (m_opt.found)
            tsc_append_fp (&fp_set, fp_m);

        else if (r_opt.found || lpf_opt.found)   
            tsc_build_and_append_fp (&fp_set, WS_FIX_M, (E_LIST *)NULL);

        if (x_opt.found)
            tsc_append_fp (&fp_set, fp_x);

        else if (r_opt.found || lpf_opt.found)   
            tsc_build_and_append_fp (&fp_set, WS_FIX_X, (E_LIST *)NULL);

        if (b_opt.found)
            tsc_append_fp (&fp_set, fp_b);

        else if (r_opt.found || lpf_opt.found)   
            tsc_build_and_append_fp (&fp_set, WS_FIX_B, (E_LIST *)NULL);

        if (fp_set == NULL)
            p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "'set ws ...'");

        tsc_check_opt_errs (&lpf_opt, &r_opt, &b_opt, &x_opt, &m_opt, &def_opt);
        }   
   
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    return;
    }
