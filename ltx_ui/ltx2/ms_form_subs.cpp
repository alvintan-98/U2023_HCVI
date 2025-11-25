/* ms_form_subs.c - Parser for LTX2 MS test statements. 
 */ 
/*  
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 */

/* 
 * MS_FORM_SUBS.C - Parser for LTX2 MS test statements. 
 * 
 *      EXPORT  VOID    ms_form_conn (s)
 *      EXPORT  VOID    ms_form_load (s)
 *      EXPORT  VOID    ms_form_read (s)
 *      EXPORT  VOID    ms_form_set (s)
 *
 *  Revision History:  
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  05-Nov-91   Wendy	ANSI task force
 *  12-05-90    FLB     Changed routine ms_form_load to check for tsc_form_load_proc_mem (s)
 *                          to allow block memory loads into the ms
 *  16-Mar-89   DAW     Added 'with relays' option to load state syntax.
 *  28-Feb-89   DAW     Added ms_form_set ().
 *  27-Feb-89   DAW     Added ms_form_read ().
 *  13-Feb-89   DAW     Created file.
 *
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>

#include "include/ltx_std.h"
#include "include/ms_form_subs.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/ms_fcttab.h"
#include "include/ms_ap_const.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/globals.h"
#include "include/tsc_form_subs.h"


/*-h- VOID ms_form_conn (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "connect ms ..." test statement and returns it.               :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_form_conn (STMT    *s)
    { 
    FP_LIST *fp_conn;


    /*
     *  CONNECT MS:     ref/reference to dvm/'test head' ;
     */

    if (!(found_id ("reference") || found_id ("ref")))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'ref' or 'reference'");

    need (K_TO);
   
    if (found_id ("dvm"))
        {
        fp_conn = tsc_build_fp (MS_CONNECT_REF, (E_LIST *)NULL);   
         
        tsc_build_and_append_fp (&fp_conn, MS_REF_TO_DVM, (E_LIST *)NULL);
        }

    else if (found (K_TEST))   
        {
        need_id ("head");

        fp_conn = tsc_build_fp (MS_CONNECT_REF, (E_LIST *)NULL);
         
        tsc_build_and_append_fp (&fp_conn, MS_REF_TO_TH, (E_LIST *)NULL);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'dvm', or 'test'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    return;
    }

/*-h- VOID ms_form_load (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "load ms ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_form_load (STMT    *s)
    {
    TSC_OPT def_opt;
    E_LIST  *el_load;
    FP_LIST *fp_load;
    TSC_OPT with_opt;


    /*
     *  LOAD MS:    [nominal] cal factors ;
     */

    if (found_id ("nominal"))  
        {
        need_id ("cal");
        need_id ("factors");

        fp_load = tsc_build_fp (WM_LOAD_NOMINALS, (E_LIST *)NULL);
        tsc_build_and_append_fp (&fp_load, WS_LOAD_NOMINALS, (E_LIST *)NULL);
        }

    else if (found_id ("cal"))  
        {
        need_id ("factors");

        fp_load = tsc_build_fp (WM_LOAD_CAL_FACTORS, (E_LIST *)NULL);
        tsc_build_and_append_fp (&fp_load, WS_LOAD_CAL_FACTORS, (E_LIST *)NULL);
        }

    /*
     *  LOAD MS:    state <wexpr> ;
     */

    else if (found_id ("state"))
        {
        def_opt.found   = YES;
        with_opt.found  = NO;

        sprintf (def_opt.err_txt, "%s", "'with', or 'end of line'");
        sprintf (with_opt.err_txt, "%s", "'end of line'");

        el_load = tsc_get_el (word_typ, DEFAULT_TC);

        if (found_id ("with"))
            {
            need_id ("relays");

            with_opt.found = YES;
            }

        tsc_fill_and_append_int_el (&el_load, ST_WORD, (WORD) with_opt.found);
        tsc_check_opt_errs (&with_opt, &def_opt);

        fp_load = tsc_build_fp (MS_LD_STATE, el_load);
        }
    /*
     *  LOAD MS:    processor memory for <lexpr> points [hold] at
     *                  w_adr/l_adr/f_adr with <array> ;
     */

    else if (tsc_form_load_proc_mem (s))
        return;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'nominal', 'cal', or 'state'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);

    return;
    }

/*-h- VOID ms_form_read (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read ms ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_form_read (STMT    *s)
    {
    TSC_OPT         def_opt;
    FP_LIST         *fp_read;
    LVAL            lval_read;
    TSC_OPT         into_opt;


    /*
     *  READ MS:    w_adr/l_adr/f_adr into ... ;
     */

    if (tsc_form_read_adr (s))
        ;

    /*
     *  READ MS:    stat [into <l_array>] ;
     */

    else if (found_id ("stat"))
        {
        def_opt.found   = YES;
        into_opt.found  = NO; 

        sprintf (def_opt.err_txt, "%s", "'into', or 'end of line'");
        sprintf (def_opt.err_txt, "%s", "'end of line'");

        if (found_id ("into"))
            { 
            into_opt.found = YES;

            get_lval (&int_array_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            fp_read = tsc_build_fp (MS_READ_STAT_INTO, (E_LIST *)NULL);
            }

        else
            fp_read = tsc_build_fp (MS_READ_STAT, (E_LIST *)NULL);

        tsc_check_opt_errs (&into_opt, &def_opt);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "'read ms...'");

    return;
    }

/*-h- VOID ms_form_set (s) .....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set ms ..." test statement and returns it.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_form_set (STMT    *s)
    {
    TSC_OPT     def_opt;
    TSC_OPT     div_opt;
    E_LIST      *el_set;
    FP_LIST     *fp_set;


    /*
     *  SET MS:     l_adr/w_adr/f_adr ... ;
     */

    if (tsc_form_set_adr (s))   
        return;

    /*
     *  SET MS:     debug flag on/off/'to <wexpr>' ;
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

        fp_set = tsc_build_fp (MS_SET_DEBUG, el_set);
        }

    /*
     *  SET MS:     stored state size to <wexpr> ;
     */

    else if (found_id ("stored"))
        {
        need_id ("state");
        need_id ("size");
        need (K_TO);

        el_set  = tsc_get_el (word_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (MS_SET_STATE_SIZE, el_set);
        }

    /*
     *  SET MS:     reference/ref to ref/divide/gnd ... ;
     */

    else if (found_id ("reference") || found_id ("ref"))
        {
        def_opt.found   = YES;
        div_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'divide', or 'end of line'");
        sprintf (div_opt.err_txt, "%s", "'end of line'");

        need (K_TO);

        /*
         *  SET MS REFERENCE/REF TO:    ref <wexpr> [divide by <fexpr>] ;
         */

        if (found_id ("ref"))
            {
            el_set = tsc_fill_int_el (ST_WORD, MS_REF);

            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
 
            fp_set = tsc_build_fp (MS_SET_REF, el_set);

            if (found_id ("divide"))
                {
                need (K_BY);

                div_opt.found   = YES;
                el_set          = tsc_get_el (float_typ, DEFAULT_TC);

                tsc_build_and_append_fp (&fp_set, MS_SET_REF_DIV, el_set);
                }

            tsc_check_opt_errs (&div_opt, &def_opt);
            }

        /*
         *  SET MS REFERENCE/REF TO:    divide by <fexpr> ;
         */

        else if (found_id ("divide"))
            {
            need (K_BY);

            el_set  = tsc_get_el (float_typ, DEFAULT_TC);
            fp_set  = tsc_build_fp (MS_SET_REF_DIV, el_set);
            }

        /*
         *  SET MS REFERENCE/REF TO:    gnd <wexpr> ;
         */

        else if (found_id ("gnd"))
            {
            el_set = tsc_fill_int_el (ST_WORD, MS_REF_GND);

            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);

            fp_set = tsc_build_fp (MS_SET_REF, el_set);
            }

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'ref', 'divide', or 'gnd'");
        }

    else 
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "'set ms...'");
                
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    return;
    }
      

