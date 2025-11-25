/* tsc_form_subs.c  - Parser utilities for LTX2 generic test statements. 
 */ 
/*  
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 */

/*
 *  TSC_FORM_SUBS.C     - Parser utilities for LTX2 generic test statements. 
 *
 *      EXPORT  VOID    tsc_form_init_tm (s)
 *      EXPORT  BOOL    tsc_form_load_proc_mem (s)
 *      EXPORT  BOOL    tsc_form_read_adr (s)
 *      EXPORT  BOOL    tsc_form_read_proc_mem (s)
 *      EXPORT  BOOL    tsc_form_set_adr (s)
 *      EXPORT  BOOL    tsc_form_set_debug_flag (s)
 *
 *  Revision History:  
 *
 *	98-01-08    pk      support d_adr in tsc_form_read_proc_mem(), tsc_form_load_proc_mem()
 *	97-12-31    pk      support set/read f_adr (as FLOAT, not LWORD), d_adr (DOUBLE)
 *       96-09-24   tomb    Resolve compilation messages reported by insight of
 *                          insure++ 3.0 (SPR 9306).
 *	04-Nov-91   judd    ANSI Task Force
 *      04-Dec-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                              flags.
 *      16-Nov-88   DAW     Changed names of read_addr and write_addr, got rid
 *                              of all unnecessary imports and includes.
 *      24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *      19-Aug-88   DAW     Created file.
 *                          Moved rd_addr () from t_stmts_util.c and changed
 *                              name to read_addr ().
 *                          Added write_addr ().
 */ 

#include <util/ltx_trans_path.h>
#include "include/tsc_form_subs.h"
#include "include/tsc_subs.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/saps.h"
#include "include/tm_status_page.h"
#include "include/tm_data_types.h" 
#include "include/statement.h"

/*-h- VOID tsc_form_init_tm (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Forms a "Initialize tm" test statement's cookie packet.                :
 *                                                                             :
 *.............................................................................:
 */
VOID tsc_form_init_tm (STMT *s)
    {
    FP_LIST *fp_gbl;
    FP_LIST *fp_gbl_dev;
    FP_LIST *fp_cookie;


    /*
     *  INITIALIZE TM ;
     */

    fp_gbl      = tsc_build_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
    fp_gbl_dev  = tsc_build_fp_fast (TC_GLB_TMID_SET_VAL, ST_WORD, 
                                        (WORD) fp_dev->opcode);   
    fp_cookie   = tsc_build_fp (CK_REINITIALIZE, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_gbl, fp_gbl_dev, fp_cookie, fp_end);
  
    }

/*-h- BOOL tsc_form_load_proc_mem (s) ..........................................
 *                                                                             :
 *      STMT        *s              - the statement that is parsed             : 
 *                                                                             :
 *      Forms a "set tm processor memory..." test statement's action packets.  :
 *                                                                             :
 *.............................................................................:
 */
BOOL tsc_form_load_proc_mem (STMT    *s)
    {
    TDEF    arr_typ;
    E_LIST  *el_array;
    E_LIST  *el_load;
    E_LIST  *el_points;
    FP_LIST *fp_load;
    BOOL    hold_bool;
    WORD    type;

    /*
     *  LOAD TM:    processor memory for <lexpr> points [hold] at
     *                  w_adr/l_adr/f_adr/d_adr with <array> ;
     */

    if (found_id ("processor"))   
        {
        need_id ("memory");
        need (K_FOR);

        el_points = tsc_get_el (long_typ, DEFAULT_TC);

        need_id ("points");

        if (found_id ("hold"))
            hold_bool = YES;

        else   
            hold_bool = NO;

        /*
         *  ... PROCESSOR ... [HOLD]:    at w_adr/l_adr/f_adr with <array> ;
         */

        need (K_AT); 

        if (found_id ("w_adr"))
            {
            type    = TM_WORD;
            arr_typ = wd_array_typ;
            }

        else if (found_id ("l_adr"))   
            {
            type    = TM_LWORD;
            arr_typ = int_array_typ;
            }

        else if (found_id ("f_adr"))   
            {
            type    = TM_FLOAT;
            arr_typ = flt_array_typ;
            }

        else if (found_id ("d_adr"))   
            {
            type    = TM_DOUBLE;
            arr_typ = dbl_array_typ;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'w_adr', 'l_adr', 'f_adr' or 'd_adr'");

        el_load = tsc_get_el (long_typ, DEFAULT_TC); 

        tsc_append_el (&el_load, el_points);
        tsc_fill_and_append_int_el (&el_load, ST_WORD, hold_bool);
        tsc_fill_and_append_int_el (&el_load, ST_WORD, type);

        /*
         *  ... PROCESSOR ... AT ?_ADR:     with <array> ;
         */

        need_id ("with");
        el_array        = tsc_get_el (arr_typ, DEFAULT_TC);
        el_array->flags = BLK_DATA;

        fp_load = tsc_build_fp (TM_SET_ARRAY, el_load);

        tsc_build_write_ap (s, el_array, fp_dev, fp_load, fp_end);
        }

    else
        return (NO);

    return (YES);
    }

/*-h- BOOL tsc_form_read_adr (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Forms a "read tm ?_adr .." test statement's action packets.            :
 *                                                                             :
 *.............................................................................:
 */
BOOL tsc_form_read_adr (STMT    *s)
    {
    FP_LIST *fp_read;
    E_LIST  *el_read; 
    LVAL    lval;


    /*
     *  READ TM :   w_adr <lexpr> into <w_var> ;
     */

    if (found_id ("w_adr"))   
        {
        el_read = tsc_get_el (long_typ, DEFAULT_TC);
        fp_read = tsc_build_fp (TM_READ_WORD, el_read);

        need_id ("into"); 
        get_lval (&word_typ, &lval, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_read, fp_end);
        }

    /*
     *  READ TM :   l_adr <lexpr> into <l_var> ;
     */

    else if (found_id ("l_adr"))   
        {
        el_read = tsc_get_el (long_typ, DEFAULT_TC);
        fp_read = tsc_build_fp (TM_READ_LWORD, el_read);

        need_id ("into"); 
        get_lval (&long_typ, &lval, DEFAULT_TC);
 
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_read, fp_end);
        }

    /*
     *  READ TM :   f_adr <lexpr> into <f_var> ;
     */

    else if (found_id ("f_adr"))   
        {
        el_read = tsc_get_el (long_typ, DEFAULT_TC);
        fp_read = tsc_build_fp (TM_READ_FLOAT, el_read);

        need_id ("into"); 
        get_lval (&float_typ, &lval, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_read, fp_end);
        }

    else if (found_id ("d_adr"))   
        {
        el_read = tsc_get_el (long_typ, DEFAULT_TC);
        fp_read = tsc_build_fp (TM_READ_DOUBLE, el_read);

        need_id ("into"); 
        get_lval (&double_typ, &lval, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_read, fp_end);
        }

    else 
        return (NO);

    return (YES);
    }

/*-h- BOOL tsc_form_read_proc_mem (s) ..........................................
 *                                                                             :
 *      STMT        *s              - the statement that is parsed             : 
 *                                                                             :
 *      Forms a "read tm processor memory..." test statement's action packets. :
 *                                                                             :
 *.............................................................................:
 */
BOOL tsc_form_read_proc_mem (STMT    *s)
    {
    E_LIST  *el_points;
    E_LIST  *el_read;
    FP_LIST *fp_read;
    BOOL    hold_bool;
    LVAL    lval_read;
    WORD    type;

    /*
     *  READ TM:    processor memory for <lexpr> points [hold] at
     *                  w_adr/l_adr/f_adr/d_adr <lexpr> into <warray> ;
     */

    if (found_id ("processor"))
        {
        need_id ("memory");
        need (K_FOR);

        el_points = tsc_get_el (long_typ, DEFAULT_TC);

        need_id ("points");

        /*
         *  ... FOR <LEXPR> POINTS:   [hold] at ... ;
         */

        if (found_id ("hold"))
            hold_bool   = YES;

        else
            hold_bool   = NO;

        if (!found (K_AT))
            {
            if (hold_bool)
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'hold, or 'at'");
            }

        /*
         *  ... POINTS [HOLD] AT:   w_adr <lexpr> into <warray> ;
         */

        if (found_id ("w_adr"))
            {
            el_read = tsc_get_el (long_typ, DEFAULT_TC);
            type    = TM_WORD;

            need_id ("into");
            get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
            }

        /*
         *  ... POINTS [HOLD] AT:   l_adr <lexpr> into <warray> ;
         */

        else if (found_id ("l_adr"))   
            {
            el_read = tsc_get_el (long_typ, DEFAULT_TC);
            type    = TM_LWORD;

            need_id ("into");
            get_lval (&int_array_typ, &lval_read, DEFAULT_TC);
            }

        /*
         *  ... POINTS [HOLD] AT:   f_adr <lexpr> into <flt_arayr> ;
         */

        else if (found_id ("f_adr"))   
            {
            el_read = tsc_get_el (long_typ, DEFAULT_TC);
            type    = TM_FLOAT;

            need_id ("into");
            get_lval (&flt_array_typ, &lval_read, DEFAULT_TC);
            }

        /*
         *  ... POINTS [HOLD] AT:   d_adr <lexpr> into <dbl_arayr> ;
         */

        else if (found_id ("d_adr"))   
            {
            el_read = tsc_get_el (long_typ, DEFAULT_TC);
            type    = TM_DOUBLE;

            need_id ("into");
            get_lval (&dbl_array_typ, &lval_read, DEFAULT_TC);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'w_adr', 'l_adr', 'f_adr', or 'd_adr'");

        tsc_append_el (&el_read, el_points);
        tsc_fill_and_append_int_el (&el_read, ST_WORD, hold_bool);
        tsc_fill_and_append_int_el (&el_read, ST_WORD, type);

        fp_read = tsc_build_fp (TM_READ_ARRAY, el_read);

        tsc_build_and_append_read_ap (s, RD_RCV_BLOCK, &lval_read);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        } 

    else
        return (NO);

    return (YES);
    }

/*-h- BOOL tsc_form_set_adr (s) ................................................
 *                                                                             :
 *      STMT        *s              - the statement that is parsed             : 
 *                                                                             :
 *      Forms a "read tm ?_adr .." test statement's action packets.            :
 *                                                                             :
 *.............................................................................:
 */
BOOL tsc_form_set_adr (STMT    *s)
    { 
    E_LIST      *el_set;
    E_LIST      *el_tmp;
    FP_LIST     *fp_event;
    FP_LIST     *fp_set;


    fp_event = 0;

    /*
     *  SET <TM_ID>:    w_adr <lexpr> to <wexpr> [at event <wexpr>] ;
     */

    if (found_id ("w_adr"))   
        {
        el_set = tsc_get_el (long_typ, DEFAULT_TC);

        need (K_TO);

        el_tmp = tsc_get_el (word_typ, DEFAULT_TC);

        tsc_append_el (&el_set, el_tmp);

        fp_set = tsc_build_fp (TM_SET_WORD, el_set);
        }

    /*
     *  SET <TM_ID>:    l_adr <lexpr> to <lexpr> [at event <wexpr>] ;
     */

    else if (found_id ("l_adr"))   
        {
        el_set = tsc_get_el (long_typ, DEFAULT_TC);

        need (K_TO);

        el_tmp = tsc_get_el (long_typ, DEFAULT_TC);

        tsc_append_el (&el_set, el_tmp);

        fp_set = tsc_build_fp (TM_SET_LWORD, el_set);
        }

    /*
     *  SET <TM_ID>:    f_adr <lexpr> to <fexpr> [at event <wexpr>] ;
     */

    else if (found_id ("f_adr"))   
        {
        el_set = tsc_get_el (long_typ, DEFAULT_TC);

        need (K_TO);

        el_tmp = tsc_get_el (float_typ, DEFAULT_TC);

        tsc_append_el (&el_set, el_tmp);

        fp_set = tsc_build_fp (TM_SET_FLOAT, el_set);
        }

    else if (found_id ("d_adr"))   
        {
        el_set = tsc_get_el (long_typ, DEFAULT_TC);

        need (K_TO);

        el_tmp = tsc_get_el (double_typ, DEFAULT_TC);

        tsc_append_el (&el_set, el_tmp);

        fp_set = tsc_build_fp (TM_SET_DOUBLE, el_set);
        }

    else 
        return (NO);

    /*
     *  SET <TM_ID> ?_ADR <LEXPR> TO <?EXPR>:   [at event <wexpr>] ;
     */

    if (found (K_AT))
        {
        need_id ("event");

        el_tmp      = tsc_get_el (word_typ, DEFAULT_TC);
        fp_event    = tsc_build_fp (TM_EV_PREPARE_TO, el_tmp);
        }

    if (!found (L_EOL))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'at', or 'end of line'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_set, fp_end);

    return (YES);
    }

/*-h- BOOL tsc_form_set_debug_flag (s) .........................................
 *                                                                             :
 *      STMT        *s              - the statement that is parsed             : 
 *                                                                             :
 *      Forms a "read tm ?_adr .." test statement's action packets.            :
 *                                                                             :
 *.............................................................................:
 */
BOOL tsc_form_set_debug_flag (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    if (found_id ("debug"))
        {
        need_id ("flag");
        need (K_TO);
        
        el  = tsc_get_el (word_typ, DEFAULT_TC);
        fp  = tsc_build_fp (TM_SET_DEBUG_FLAG, el);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
        }

    else 
        return (NO);

    return (YES);
    }
