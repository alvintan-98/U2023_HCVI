
/* wm_form_subs.c - Parser for LTX2 WM test statements. 
 */ 
/*  
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 */

/*  Revision History:  
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  17-May-94	bsa	Made some minor changes to make the gnu compiler happy.
 *	05-Nov-91   judd    ANSI Task Force
 *      16-Mar-89   DAW     Added 'read wm range' syntax.
 *      28-Feb-89   DAW     Added wm_form_set ().
 *      27-Feb-89   DAW     Added wm_form_read ().
 *      13-Feb-89   DAW     Created file.
 *
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>

#include "include/wm_form_subs.h"
#include "include/ltx2.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/statement.h"

#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/ms_fcttab.h"
#include "include/ms_ap_const.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/tsc_form_subs.h"


/*-h- VOID wm_form_conn (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "connect..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID wm_form_conn (STMT    *s)
    {

    TSC_OPT         def_opt;
    E_LIST          *el_conn;
    FP_LIST         *fp_conn;
    TSC_OPT         lpf_opt;
    TSC_OPT         max_opt;
    TSC_OPT         maxdev_opt;
    TSC_OPT         notch_opt;
    TSC_OPT         pm_opt;


    pm_opt.found        = NO;
    notch_opt.found     = NO;
    lpf_opt.found       = NO;
    maxdev_opt.found   = NO;
    max_opt.found       = NO;
    def_opt.found       = YES;

    sprintf (pm_opt.err_txt, "%s", "'divide', or 'end of line'");
    sprintf (notch_opt.err_txt, "%s", "'pm', or 'end of line'");
    sprintf (lpf_opt.err_txt, "%s", "'notch', 'pm', or 'end of line'");
    sprintf (maxdev_opt.err_txt, "%s", "'lpf', 'notch', 'pm', or 'end of line'");
    sprintf (max_opt.err_txt, "%s",
                "'max_dev', 'lpf', 'notch', 'pm', or 'end of line'");
    sprintf (def_opt.err_txt, "%s",
                "'max', 'max_dev', 'lpf', 'notch', 'pm', or 'end of line'");

    /*
     *  CONNECT WM:     dc chan <wexpr> to dvm ;
     */

    if (found_id ("dc"))
        {
        need_id ("chan");

        el_conn = tsc_get_el (word_typ, DEFAULT_TC);

        need (K_TO);
        need_id ("dvm");

        fp_conn = tsc_build_fp (WM_CONNECT_DC_CHAN_TO_DVM, el_conn);
        }

    /*
     *  CONNECT WM: to hv/dc/direct/ac/test/ws/th/reference/temp/node/64v ... ;
     */

    else if (found (K_TO))
        {
        /*
         *  CONNECT WM TO:  hv ... ;
         */

        if (found_id ("hv"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, WM_HV); 

            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

        /*
         *  CONNECT WM TO:  dc 'chan <wexpr>'/'ws voltage'/reference ... ;
         */

        else if (found_id ("dc"))
            {
            if (found_id ("chan"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_DC_CHAN); 

                tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
                }

            else if (found_id ("ws"))   
                {
                need_id ("voltage");

                el_conn = tsc_fill_int_el (ST_WORD, WM_DC_WS_VOLTAGE); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else if (found_id ("reference"))   
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_DC_REF); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'chan', 'ws', or 'reference'");
            }

        /*
         *  CONNECT WM TO:  direct 'ws voltage'/reference ... ;
         */

        else if (found_id ("direct"))
            {
            if (found_id ("ws"))   
                {
                need_id ("voltage");

                el_conn = tsc_fill_int_el (ST_WORD, WM_DIR_WS_VOLTAGE); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else if (found_id ("reference"))   
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_DIR_REF); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'ws' or 'reference'");
            }

        /*
         *  CONNECT WM TO:  ac chan <wexpr> ... ;
         */

        else if (found_id ("ac"))
            {
            need_id ("chan");

            el_conn = tsc_fill_int_el (ST_WORD, WM_AC_CHAN); 

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            }

        /*
         *  CONNECT WM TO:  test head [hv] ... ;
         */

        else if (found (K_TEST))
            {
            need_id ("head");

            if (found_id ("hv"))
                el_conn = tsc_fill_int_el (ST_WORD, WM_TH_HV); 

            else   
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_TH); 

                sprintf (def_opt.err_txt, "%s",
                    "'hv', 'max', 'max_dev', 'lpf', 'notch', 'pm', or 'end of line'");
                }

            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

        /*
         *  CONNECT WM TO:  ws voltage/current ... ;
         */

        else if (found_id ("ws"))
            {
            if (found_id ("voltage"))   
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_DC_WS_VOLTAGE); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else if (found_id ("current"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_WS_CURRENT); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'voltage', or 'current'");
            }   

        /*
         *  CONNECT WM TO:  th temp ... ;
         */

        else if (found_id ("th"))
            {
            need_id ("temp");

            el_conn = tsc_fill_int_el (ST_WORD, WM_TH_TEMP); 

            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

        /*
         *  CONNECT WM TO:  reference ... ;
         */

        else if (found_id ("reference"))   
            {
            el_conn = tsc_fill_int_el (ST_WORD, WM_DC_REF); 

            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

        /*
         *  CONNECT WM TO:  temp <wexpr> ... ;
         */

        else if (found_id ("temp"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, WM_TEMP);         

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            }

        /*
         *  CONNECT WM TO:  node <wexpr> ... ;
         */

        else if (found_id ("node"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, WM_NODE); 

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            }

        /*
         *  CONNECT WM TO:  64v 'chan <wexpr>'/'ws voltage'/reference ... ;
         */

        else if ((get_tok () == L_FCON) && (curval.vals.dn == 64.0))
            {
            if (found_id ("chan"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_64V_CHAN); 

                tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
                }

            else if (found_id ("ws"))   
                {
                need_id ("voltage");

                el_conn = tsc_fill_int_el (ST_WORD, WM_64V_WS_VOLTAGE); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else if (found_id ("reference"))   
                {
                el_conn = tsc_fill_int_el (ST_WORD, WM_64V_REF); 

                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
                }

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'chan', 'ws', or 'reference'");
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'hv', 'dc', 'direct', 'ac', 'test', 'ws', 'th', 'reference', 'temp', or '64v'");

        fp_conn = tsc_build_fp (WM_PORT, el_conn);   
                                                  
        /*
         *  CONNECT WM TO <>:   [max <fexpr>] ... ;
         */

        if (found_id ("max"))
            { 
            max_opt.found   = YES;
            el_conn         = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_conn, WM_INPUT_MAX, el_conn);   
            }

        /*
         *  CONNECT WM TO <>:   ... [max_dev <fexpr>] ... ;
         */

        if (found_id ("max_dev"))   
            { 
            maxdev_opt.found    = YES;
            el_conn             = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_conn, WM_INPUT_MAX_DEV, el_conn);   
            }

        /*
         *  CONNECT WM TO <>:   ... [lpf off/'to <fexpr>'] ... ;
         */

        if (found_id ("lpf"))
            {
            lpf_opt.found = YES;

            if (found_id ("off"))
                el_conn = tsc_fill_flt_el (ST_FLOAT, 0.0); 

            else if (found (K_TO))
                el_conn = tsc_get_el (float_typ, DEFAULT_TC);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'to', or 'off'");

            tsc_build_and_append_fp (&fp_conn, WM_INPUT_LPF, el_conn);   
            }   

        /*
         *  CONNECT WM TO <>:   ... [notch off/'to <fexpr>'] ... ;
         */

        if (found_id ("notch"))
            {
            notch_opt.found = YES;

            if (found_id ("off"))
                el_conn = tsc_fill_flt_el (ST_FLOAT, 0.0); 

            else if (found (K_TO))
                el_conn = tsc_get_el (float_typ, DEFAULT_TC);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'to', or 'off'");

            tsc_build_and_append_fp (&fp_conn, WM_INPUT_NOTCH, el_conn);   
            }   

        /*
         *  CONNECT WM TO <>:   ... [pm clk <wexpr> [divide by <wexpr>]] ... ;
         */

        if (found_id ("pm"))   
            {
            need_id ("clk");

            pm_opt.found    = YES;
            el_conn         = tsc_get_el (word_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_conn, WM_INPUT_PM_CLK, el_conn);   

            if (found_id ("divide"))
                {
                sprintf (pm_opt.err_txt, "%s", "'end of line'");

                need (K_BY);

                el_conn = tsc_get_el (word_typ, DEFAULT_TC);

                tsc_build_and_append_fp (&fp_conn, WM_INPUT_PM_CLK_DIVIDE, 
                                            el_conn);   
                }
            }

        tsc_check_opt_errs (&pm_opt, &notch_opt, &lpf_opt, &maxdev_opt,
                                &max_opt, &def_opt);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'dc', or 'to'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    return;
    }

/*-h- VOID wm_form_load (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "load wm ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID wm_form_load (STMT    *s)
    { 
    FP_LIST *fp_load;


    /*
     *  LOAD WM:    [nominal] cal factors ;
     */

    if (found_id ("nominal"))  
        {
        need_id ("cal");
        need_id ("factors");

        fp_load = tsc_build_fp (WM_LOAD_NOMINALS, (E_LIST *)NULL);
        }

    else if (found_id ("cal"))  
        {
        need_id ("factors");

        fp_load = tsc_build_fp (WM_LOAD_CAL_FACTORS, (E_LIST *)NULL);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nominal', or 'cal'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);

    return;
    }

/*-h- VOID wm_form_read (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read wm ..." test statement and returns it.                  :
 *                                                                             :
 *.............................................................................:
 */
VOID wm_form_read (STMT    *s)
    { 
    E_LIST  *el_read;
    FP_LIST *fp_read;
    LVAL    lval_read;
    WORD    mode;


    /*
     *  READ WM:    w_adr/l_adr/f_adr into ... ;
     */

    if (tsc_form_read_adr (s))
        return;
         
    /*
     *  READ WM:    range into <fexpr> ;
     */
        
    if (found_id ("range"))
        { 
        need_id ("into");

        get_lval (&float_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        
        fp_read = tsc_build_fp (WM_RD_FS_VAL, (E_LIST *)NULL);
        }

    /*
     *  READ WM:    stat [fixed into <l_array> float into <f_array>] ;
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

            fp_read = tsc_build_fp (WM_READ_STAT_INTO, (E_LIST *)NULL);
            }

        else
            fp_read = tsc_build_fp (WM_READ_STAT, (E_LIST *)NULL);
        }   

    /*
     *  READ WM:    cal stat/factors ... ;
     */

    else if (found_id ("cal"))
        {
        /*
         *  READ WM:    cal stat [into <int_array>] ;
         */

        if (found_id ("stat"))
            {
            if (found_id ("into"))
                {
                get_lval (&int_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

                fp_read = tsc_build_fp (WM_READ_CAL_STAT_INTO, (E_LIST *)NULL);
                }

            else
                fp_read = tsc_build_fp (WM_READ_CAL_STAT, (E_LIST *)NULL);
            }

        /*
         *  READ WM:    cal factors adr into <lexpr> ;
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
        }

    /*
     *  READ WM:    pass2 gain into <wexpr> ;
     */

    else if (found_id ("pass2"))
        {
        need_id ("gain");
        need_id ("into");

        fp_read = tsc_build_fp (WM_RD_P2_GAIN, (E_LIST *)NULL);

        get_lval (&word_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }


    /*
     *  READ WM:    ha/hr/hs/hsnc/hslw/diff for <wexpr> points ... ;
     */

    else   
        {
        if (found_id ("ha"))
            mode = WM_HA;

        else if (found_id ("hr"))
            mode = WM_HR;

        else if (found_id ("hs"))
            mode = WM_HS;       

        else if (found_id ("hsnc"))
            mode = WM_HSNC;

        else if (found_id ("hslw"))
            mode = WM_HSLW;

        else if (found_id ("diff"))
            mode = WM_DF;

        else   
            p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read wm...");

        el_read = tsc_fill_int_el (ST_WORD, mode);

        /*
         *  READ WM <MODE>:     for <wexpr> points from mem a/b adr ... ;
         */

        need (K_FOR);

        tsc_get_and_append_el (&el_read, word_typ, DEFAULT_TC);

        need_id ("points");    
        need_id ("from");    
        need_id ("mem");    

        if (found_id ("a"))
            tsc_fill_and_append_int_el (&el_read, ST_WORD, MS_PAGE_A);

        else if (found_id ("b"))
            tsc_fill_and_append_int_el (&el_read, ST_WORD, MS_PAGE_B);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a' or 'b'");

        need_id ("adr");

        /*
         *  READ WM <MODE> ... ADR:     <wexpr> into array <?array> ;
         */

        tsc_get_and_append_el (&el_read, word_typ, DEFAULT_TC);

        need_id ("into");
        need (K_ARRAY);

        get_lval (&int_flt_array_typ, &lval_read, DEFAULT_TC); 

        if (lval_read.typ.base_typ == ST_FLOAT)
            {
            tsc_fill_and_append_int_el (&el_read, ST_WORD, WM_FLOAT_DATA);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            fp_read = tsc_build_fp (WM_READ, el_read);
            }

        else
            {
            if (lval_read.typ.base_typ == ST_WORD)
                switch (mode) 
                    {
                    case WM_HA:
                        p_error (BAD_OPTION, "'array of WORD'", 
                                    "'measure wm ha...'"); 
                        break;

                    case WM_HR:
                        p_error (BAD_OPTION, "'array of WORD'", 
                                    "'measure wm hr...'");
                        break;

                    case WM_HSLW:
                        p_error (BAD_OPTION, "'array of WORD'", 
                                    "'measure wm hslw...'"); 
                        break;

                    }

            else
                switch (mode)
                    {
                    case WM_HS:
                        p_error (BAD_OPTION, "'array of INTEGER'", 
                                    "'measure wm hs...'"); 
                        break;

                    case WM_DF:
                        p_error (BAD_OPTION, "'array of INTEGER'", 
                                    "'measure wm diff...'");
                        break;

                    case WM_HSNC:
                        p_error (BAD_OPTION, "'array of INTEGER'", 
                                    "'measure wm hsnc...'"); 
                        break;
                    }

            tsc_build_and_append_read_ap (s, RD_RCV_BLOCK, &lval_read);
            tsc_fill_and_append_int_el (&el_read, ST_WORD, WM_RAW_DATA); 

            fp_read = tsc_build_fp (WM_READ, el_read);
            }
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
    return;
    }

/*-h- VOID wm_form_set (s) .....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set wm ..." test statement and returns it.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID wm_form_set (STMT    *s)
    {
    TSC_OPT         def_opt;
    TSC_OPT         div_opt;
    E_LIST          *el_set;
    FP_LIST         *fp_set;
    TSC_OPT         lpf_opt;
    TSC_OPT         max_opt;
    TSC_OPT         maxdev_opt;
    TSC_OPT         notch_opt;
    TSC_OPT         pm_opt;


    fp_set = (FP_LIST *)NULL;

    /*
     *  SET WM:     l_adr/w_adr/f_adr ... ;
     */

    if (tsc_form_set_adr (s))   
        return;

    /*
     *  SET WM:     debug flag on/off/'to <wexpr>' ;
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

        fp_set = tsc_build_fp (WM_SET_DEBUG, el_set);
        }

    /*
     *  SET WM:     timeout to <fexpr> ;
     */

    else if (found_id ("timeout"))
        {
        need (K_TO);

        el_set = tsc_get_el (float_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (WM_TIMEOUT, el_set);
        }

    /*
     *  SET WM: to [max <fexpr>] [max_dev <fexpr>] [lpf to <fexpr>/off] 
     *      [notch to <fexpr>/off] [pm clk [divide by <wexpr>]] ;
     */

    else if (found (K_TO))   
        {
        def_opt.found       = YES;
        max_opt.found       = NO;
        maxdev_opt.found    = NO;
        lpf_opt.found       = NO;
        notch_opt.found     = NO;
        pm_opt.found        = NO;

        sprintf (def_opt.err_txt, "%s", 
                    "'max', 'max_dev', 'lpf', 'notch', 'pm', or 'end of line'");

        sprintf (max_opt.err_txt, "%s", 
                    "'max_dev', 'lpf', 'notch', 'pm', or 'end of line'");

        sprintf (maxdev_opt.err_txt, "%s", 
                    "'lpf', 'notch', 'pm', or 'end of line'");

        sprintf (lpf_opt.err_txt, "%s", "'notch', 'pm', or 'end of line'");
        sprintf (notch_opt.err_txt, "%s", "'pm', or 'end of line'");
        sprintf (pm_opt.err_txt, "%s", "'end of line'");

        /*
         *  SET WM TO:  [max <fexpr>] ... ;
         */

        if (found_id ("max"))
            {
            max_opt.found   = YES;
            el_set          = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_set, WM_INPUT_MAX, el_set);
            }

        /*
         *  SET WM TO:  ... [max_dev <fexpr>] ... ;
         */

        if (found_id ("max_dev"))   
            {
            maxdev_opt.found    = YES;
            el_set              = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_set, WM_INPUT_MAX_DEV, el_set);
            }

        /*
         *  SET WM TO:  ... [lpf to <fexpr>/off] ... ;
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

            tsc_build_and_append_fp (&fp_set, WM_INPUT_LPF, el_set);   
            }   

        /*
         *  SET WM TO:  ... [notch to <fexpr>/off] ... ;
         */

        if (found_id ("notch"))
            {
            notch_opt.found = YES;

            if (found (K_TO))
                el_set = tsc_get_el (float_typ, DEFAULT_TC);

            else if (found_id ("off"))
                el_set = tsc_fill_flt_el (ST_FLOAT, 0.0);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'to', or 'off'");

            tsc_build_and_append_fp (&fp_set, WM_INPUT_NOTCH, el_set);   
            }   

        /*
         *  SET WM TO:  ... [pm clk [divide by <wexpr>]] ;
         */

        if (found_id ("pm"))   
            {
            pm_opt.found = YES;

            need_id ("clk"); 

            el_set = tsc_get_el (word_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_set, WM_INPUT_PM_CLK, el_set); 
 
            if (found_id ("divide"))
                {
                need (K_BY);

                el_set = tsc_get_el (word_typ, DEFAULT_TC);

                tsc_build_and_append_fp (&fp_set, WM_INPUT_PM_CLK_DIVIDE, 
                                            el_set);
                }

            else
                sprintf (pm_opt.err_txt, "%s", "'divide', or 'end of line'");
            }   

        if (fp_set == NULL)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'max', 'max_dev', 'lpf', 'notch', or 'pm'");

        tsc_check_opt_errs (&pm_opt, &notch_opt, &lpf_opt, &maxdev_opt,
                                &max_opt, &def_opt);
        }   

    /*
     *  SET WM:     ha mode to average <wexpr> pm clk <wexpr> 
     *                  [divide by <wexpr>] ;
     */

    else if (found_id ("ha"))   
        {
        def_opt.found   = YES;
        div_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'divide', or 'end of line'");
        sprintf (div_opt.err_txt, "%s", "'end of line'");

        need (K_MODE);
        need (K_TO);
        need_id ("average");

        el_set  = tsc_get_el (word_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (WM_HA_SAMPLES, el_set);

        need_id ("pm");
        need_id ("clk");

        el_set = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_build_and_append_fp (&fp_set, WM_HA_PM_CLK, el_set);

        if (found_id ("divide"))
            {
            need (K_BY); 

            div_opt.found   = YES;
            el_set          = tsc_get_el (word_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_set, WM_HA_PM_CLK_DIVIDE, el_set);
            }

        tsc_check_opt_errs (&div_opt, &def_opt);
        }

    /*
     *  SET WM:     pass2 gain to <wexpr> ;
     */

    else if (found_id ("pass2"))
        {
        need_id ("gain");
        need (K_TO);

        el_set  = tsc_get_el (word_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (WM_SET_P2_GAIN, el_set);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'timeout', 'to', 'ha', or 'pass2'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    return;
    }
 
