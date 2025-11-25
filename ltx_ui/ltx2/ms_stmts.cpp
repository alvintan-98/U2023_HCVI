/*******************************************************************************
 *  ms_stmts.c - Parser for LTX2 MS test statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 * MS_STMTS.C - Parser for LTX2 MS test statements. 
 *      
 *      EXPORT  VOID    ms_clock_stmts (s)
 *      EXPORT  VOID    ms_conn_stmts (s)
 *      EXPORT  VOID    ms_dcon_stmts (s)
 *      EXPORT  VOID    ms_gate_stmts (s, g_state)
 *      EXPORT  VOID    ms_init_stmts (s)
 *      EXPORT  VOID    ms_load_stmts (s)
 *      EXPORT  VOID    ms_meas_stmts (s)
 *      EXPORT  VOID    ms_null_stmts (s)
 *      EXPORT  VOID    ms_prep_stmts (s)
 *      EXPORT  VOID    ms_prescale_stmts (s)
 *      EXPORT  VOID    ms_read_stmts (s)
 *      EXPORT  VOID    ms_reset_stmts (s)
 *      EXPORT  VOID    ms_set_stmts (s)
 *      EXPORT  VOID    ms_start_stmts (s)
 *      EXPORT  VOID    ms_stop_stmts (s)
 *      EXPORT  VOID    ms_store_stmts (s)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  05-Nov-91   Wendy	ANSI task force 
 *  16-Jan-90   ALEX    Introduced ms_prep_stmts (s).
 *  01-Mar-89   DAW     Changed TSC_OPT_ERR to TSC_OPT .
 *  01-Mar-89   DAW     Cleaned up all routines to use tsc subroutines.
 *  13-Feb-89   DAW     Fixed all ms routines to check for proper ms type
 *                          (ie. ws, wm, or ms).
 *                      Deleted ms_disabl_stmts() --> no such functionality.
 *                      Deleted ms_enb_stmts ()   --> no such functionality.
 *                      Deleted ms_map_stmts ()   --> no such functionality.
 *                      Deleted ms_open_stmts ()  --> no such syntax.
 *                      Deleted ms_step_stmts ()  --> no such functionality.
 *  19-Jan-89   DAW     Changed include of ms_ap.h to ms_ap_const.h .
 *  05-Jan-89   DAW     Fixed calls of tsc_get_and_append_el to include 
 *                          type checking flags.
 *  04-Jan-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                          flags.
 *  28-Nov-88   DAW     Added ms_init_stmts (), ms_reset_stmts ().
 *  23-Nov-88   DAW     Added 'connect wm dc chan <wexpr> to dvm' syntax.
 *  18-Oct-88   DAW     Added 'set ms stored state size to <wexpr>' .
 *  14-Oct-88   DAW     Changed wmfp to fp_arr.  Added "at event" clause
 *                          to ms_start_stmts, ms_stop_stmts, ms_null_stmts.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  28-Jul-88   DAW     Changed test in ms_conn_stmts () for '64' to '64.0'
 *                          because of change to expression parser.
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  22-Jul-88   DAW     Changed call of ms_start_stmts (dev, s) to 
 *                          ms_start_stmts (s).
 *  22-Jul-88   DAW     Changed call of ms_stop_stmts (dev, s) to 
 *                          ms_stop_stmts (s, t) since only ws is valid.
 *  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                          because the device number is no longer a 
 *                          parameter to be passed to these routines.
 *  12-Jul-88   DAW     Changed ms_read_stmts (dev, s, t) to 
 *                          ms_read_stmts (s, t).
 *                      Fixed ms_read_stmts to check for bad options.
 *  27-Jun-88   DAW     Added Header.
 *                      Cleaned up code and routine headers.
#include <util/ltx_trans_path.h>
 *                      Changed #include <ltx_std.h> to "include/ltx_std.h".
 *******************************************************************************
 */ 
 
#include <stdio.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ms_stmts.h"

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
#include "include/subs.h"
#include "include/globals.h"
#include "include/statement.h"

#include "include/ms_form_subs.h"
#include "include/ws_form_subs.h"
#include "include/wm_form_subs.h"



/*-h- VOID ms_clock_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "clock..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_clock_stmts (STMT    *s)
    { 
    E_LIST  *el_clock;
    FP_LIST *fp_clock;


    /*
     *  CLOCK:  ws main mem with pm clk <wexpr> [divide by <wexpr>] ;
     */

    need_id ("ws"); 
    need_id ("main");
    need_id ("mem");
    need_id ("with");
    need_id ("pm");
    need_id ("clk");

    el_clock = tsc_fill_int_el (ST_WORD, WS_MAIN_MEM);

    tsc_get_and_append_el (&el_clock, word_typ, DEFAULT_TC);

    fp_clock = tsc_build_fp (WS_SET_PM_CLK, el_clock);

    if (found_id ("divide"))
        {
        need (K_BY);
        el_clock = tsc_fill_int_el (ST_WORD, WS_MAIN_MEM);

        tsc_get_and_append_el (&el_clock, word_typ, DEFAULT_TC);
        tsc_build_and_append_fp (&fp_clock, WS_SET_PM_CLK_DIVIDE, el_clock);
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_clock, fp_end);

    return;
    }

/*-h- VOID ms_conn_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "connect..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_conn_stmts (STMT    *s)
    {


    /*
     *  CONNECT:    wm/ws/ms ... ;
     */

    if (found_id ("wm"))
        wm_form_conn (s);

    else if (found_id ("ws")) 
        ws_form_conn (s);

    else 
        {
        need_id ("ms");
        ms_form_conn (s);
        }

    return;
    }

/*-h- VOID ms_dcon_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "disconnect..." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_dcon_stmts (STMT    *s)
    { 
    FP_LIST *fp_dcon;


    /*
     *  DISCONNECT:     wm ;
     */

    if (found_id ("wm"))
        fp_dcon = tsc_build_fp (WM_OPEN, (E_LIST *)NULL);

    /*
     *  DISCONNECT:     ws ;
     */

    else if (found_id ("ws"))
        fp_dcon = tsc_build_fp (WS_DISCONNECT, (E_LIST *)NULL);

    /*
     *  DISCONNECT:     ms [ref[erence]] ;
     */

    else 
        {
        need_id ("ms");

        if ((found_id ("reference") || found_id ("ref")))
            fp_dcon = tsc_build_fp (MS_DISCONNECT_REF, (E_LIST *)NULL);

        else if (found (L_EOL))
            {
            fp_dcon = tsc_build_fp (WM_OPEN, (E_LIST *)NULL);

            tsc_build_and_append_fp (&fp_dcon, WS_DISCONNECT, (E_LIST *)NULL);
            }

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'ref', 'reference', or 'end of line'");
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);

    return;
    }

/*-h- VOID ms_gate_stmts (s, g_state) ..........................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "gate..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_gate_stmts (STMT    *s, WORD    g_state)
    {
    FP_LIST *fp_gate;


    /*
     *  GATE ON/OFF WS ;    or      GATE WS ON/OFF ;
     */

    if (g_state == 1)
        fp_gate = tsc_build_fp (WS_GATE_ON, (E_LIST *)NULL);

    else
        fp_gate = tsc_build_fp (WS_GATE_OFF, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_gate, fp_end);
    return;
    }

/*-h- VOID ms_init_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "initialize ms" test statement and returns it.                :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_init_stmts (STMT    *s)
    {
    FP_LIST *fp_init;

    
    /*
     *  INITIALIZE:     ms ;
     */

    need_id ("ms");

    fp_init = tsc_build_fp (MS_INITIALIZE, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_init, fp_end);

    return;
    }

/*-h- VOID ms_load_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "load..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_load_stmts (STMT    *s)
    { 


    /*
     *  LOAD:   wm/ws/ms ... ;
     */


    if (found_id ("wm"))
        wm_form_load (s);

    else if (found_id ("ws"))
        ws_form_load (s);

    else
        {
        need_id ("ms");
        ms_form_load (s);
        }

    return;
    }

/*-h- VOID ms_meas_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "measure..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_meas_stmts (STMT    *s)
    { 
    E_LIST  *el_meas;
    FP_LIST *fp_meas;
    LVAL    lval_meas;
    WORD    mode;


    /*
     *  MEASURE:    wm [ha/hr/hs/hsnc/hslw/'diff [save null]] into/for ... ;
     */

    need_id ("wm");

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
        {
        if (found_id ("save"))
            {
            need (K_NULL);
            mode = WM_DFSN;
            }

        else   
            mode = WM_DF;
        }   

    else   
        mode = WM_HS;

    el_meas = tsc_fill_int_el (ST_WORD, mode);

    /*
     *  MEASURE WM [<MODE>]:    into <fexpr> ;
     */

    if (found_id ("into"))   
        {
        get_lval (&float_typ, &lval_meas, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_meas);

        tsc_fill_and_append_int_el (&el_meas, ST_WORD, WM_SINGLE_POINT);

        fp_meas = tsc_build_fp (WM_MEASURE_MODE, el_meas);
        }

    /*
     *  MEASURE WM [<MODE>]:    for <wexpr> points avg/into ... ;
     */

    else if (found (K_FOR))
        {
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, WM_N_POINTS);
        tsc_get_and_append_el (&el_meas, word_typ, DEFAULT_TC);

        need_id ("points");    

        fp_meas = tsc_build_fp (WM_MEASURE_MODE, el_meas);

        /*
         *  MEAURE WM ... FOR ...:  into array/mem ... ;
         */

        if (found_id ("into"))
            {
            /*
             *  MEAURE WM ... FOR ... INTO:     array <int_flt_array?> ;
             */

            if (found (K_ARRAY))
                {
                get_lval (&int_flt_array_typ, &lval_meas, DEFAULT_TC);

 
                if (lval_meas.typ.base_typ == ST_FLOAT)
                    {
                    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY,
                                                    &lval_meas);
                    tsc_build_and_append_fp_fast (&fp_meas, WM_INTO_ARRAY, 
                                                    ST_WORD, WM_FLOAT_DATA);
                    }

                else   
                    {
                    if (lval_meas.typ.base_typ == ST_WORD)
                        {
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
                        }   

                    else
                        {
                        switch (mode)
                            {
                            case WM_HS:
                                p_error (BAD_OPTION, "'array of INTEGER'", 
                                            "'measure wm hs...'"); 
                                break;

                            case WM_DF:
                            case WM_DFSN:
                                p_error (BAD_OPTION, "'array of INTEGER'", 
                                            "'measure wm diff...'");
                                break;

                            case WM_HSNC:
                                p_error (BAD_OPTION, "'array of INTEGER'", 
                                            "'measure wm hsnc...'"); 
                                break;
                            }
                        }   

                    tsc_build_and_append_read_ap (s, RD_RCV_BLOCK, &lval_meas);
                    tsc_build_and_append_fp_fast (&fp_meas, WM_INTO_ARRAY, 
                                                    ST_WORD, WM_RAW_DATA);
                    }
                }

            /*
             *  MEAURE WM ... FOR ... INTO:     mem a/b adr <wexpr> ;
             */

             else if (found_id ("mem"))
                {
                if (found_id ("a"))
                    el_meas = tsc_fill_int_el (ST_WORD, MS_PAGE_A);

                else if (found_id ("b"))
                    el_meas = tsc_fill_int_el (ST_WORD, MS_PAGE_B);

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'a' or 'b'");

                need_id ("adr");

                tsc_get_and_append_el (&el_meas, word_typ, DEFAULT_TC);
                tsc_build_and_append_fp (&fp_meas, WM_INTO_MEM, el_meas);
                }

            else       
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'array' or 'mem'");
            }

        /*
         *  MEAURE WM ... FOR ...:  avg into <f_array> ;
         */

        else if (found_id ("avg"))
            {
            if (mode == WM_HSNC)
                p_error (BAD_OPTION, "'avg'", "'measure wm hsnc...'");

            el_meas = tsc_fill_int_el (ST_WORD, WM_AVG);

            tsc_build_and_append_fp_fast (&fp_meas, WM_AVERAGE, ST_WORD, 
                                            WM_AVG);
            need_id ("into"); 

            get_lval (&flt_array_typ, &lval_meas, SCALAR);
 
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_meas);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'avg' or 'into'");
        }

    /*
     *  MEASURE WM <MODE>:  ;
     */
       
    else
        {
        if (mode == WM_DF)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'save', 'into', or 'for'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'into', or 'for'");
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_meas, fp_end);
    return;
    }

/*-h- VOID ms_null_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "null..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_null_stmts (STMT    *s)
    {

    TSC_OPT         at_opt;
    TSC_OPT         avg_opt;
    TSC_OPT         def_opt;
    E_LIST          *el_null; 
    FP_LIST         *fp_event;
    FP_LIST         *fp_null;
                             

    def_opt.found   = YES;
    at_opt.found    = NO;
    avg_opt.found   = NO;

    sprintf (def_opt.err_txt, "%s", "'avg', 'at', or 'end of line'");
    sprintf (avg_opt.err_txt, "%s", "'at', or 'end of line'");
    sprintf (at_opt.err_txt, "%s", "'end of line'"); 

    /*
     *  NULL:   wm [avg <wexpr>] [at event <wexpr>] ;
     */

    need_id ("wm");

    if (found_id ("avg"))
        {
        avg_opt.found   = YES;
        el_null         = tsc_get_el (word_typ, DEFAULT_TC);
        }

    else   
        el_null = tsc_fill_int_el (ST_WORD, 0); 

    fp_null     = tsc_build_fp (WM_NULL_MODE, el_null);
    fp_event    = tsc_parse_at_event (MS_SETUP_EVT, &at_opt);

    tsc_check_opt_errs (&at_opt, &avg_opt, &def_opt);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_event, fp_null, fp_end);
    return;
    }


/*-h-   VOID ms_prep_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "prepare ms for fast [floating point] measure [at event <wexpr>]"
 *..............................................................................
 */
VOID ms_prep_stmts (STMT    *s)
    { 
    E_LIST  *el_prep;
    E_LIST  *el_temp;
    FP_LIST *fp_prep;

    el_prep = el_temp = (E_LIST *)NULL;
    fp_prep = (FP_LIST *)NULL;

    need (K_FOR);
    need_id ("fast");

    if (found_id ("floating"))
        {
        need_id ("point");
        el_temp = tsc_fill_int_el (ST_LWORD, YES);
        }
    else if (next_tok () == K_MEASURE)
        el_temp = tsc_fill_int_el (ST_LWORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'floating', or 'measure'");

    need (K_MEASURE);

    if (found (K_AT))
        {
        need_id ("event");
        el_prep = tsc_get_el (word_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'at', or 'end of line'");

    tsc_append_el (&el_prep, el_temp);
    tsc_build_and_append_fp (&fp_prep, MS_PREP_FAST_MEAS, el_prep);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_prep, fp_end);
    }


/*-h- VOID ms_prescale_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "prescale..." test statement and returns it                   :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_prescale_stmts (STMT    *s)
    { 
    TSC_OPT     def_opt;
    E_LIST      *el_pre;
    E_LIST      *el_ptn;
    FP_LIST     *fp_pre;
    LVAL        lval_pre;
    TSC_OPT     max_opt;


    el_ptn  = (E_LIST *)NULL;
    fp_pre  = (FP_LIST *)NULL;

    /*
     *  PRESCALE:   ws ha/x/b <f_array> into <w_array> ... ;
     */

    need_id ("ws");

    /*
     *  PRESCALE WS:    ha <f_array> into <w_array> lpf off/'to <wexpr>' ... ;
     */

    if (found_id ("ha"))
        { 
        def_opt.found   = YES;
        max_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'max', or 'end of line'");
        sprintf (max_opt.err_txt, "%s", "'end of line'");

        el_pre          = tsc_fill_int_el (ST_WORD, WS_HA); 
        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;

        need_id ("into");

        get_lval (&wd_array_typ, &lval_pre, DEFAULT_TC); 
        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_pre);

        /*
         *  PRESCALE WS HA ... <W_ARRAY>:  lpf off/'to <wexpr>' [max <fexpr>] ;
         */

         need_id ("lpf");   

        if (found (K_TO))
            tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);

        else
            {
            need_id ("off");
            tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);
            }

        fp_pre = tsc_build_fp (WS_PRESCALE_TYPE, el_pre);

        /*
         *  PRESCALE WS HA ... LPF ...:     [max <fexpr>] ;
         */

        if (found_id ("max"))
            {
            max_opt.found   = YES;
            el_pre          = tsc_get_el (float_typ, DEFAULT_TC);

            tsc_build_and_append_fp (&fp_pre, WS_Y_MAX, el_pre);
            }

        el_pre = tsc_fill_flt_el (ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_pre, WS_PRESCALE_PATTERN, el_pre);
        tsc_check_opt_errs (&max_opt, &def_opt);
        }   

    /*
     *  PRESCALE WS:    x <f_array> into <w_array> lpf off/'to <wexpr>' ... ;
     */

    else if (found_id ("x"))
        {
        el_pre          = tsc_fill_int_el (ST_WORD, WS_X); 
        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;

        need_id ("into");

        get_lval (&wd_array_typ, &lval_pre, DEFAULT_TC); 
        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_pre);

        /*
         *  PRESCALE WS X ... <W_ARRAY>:  lpf off/'to <wexpr>' r to <fexpr> ;
         */

        need_id ("lpf");   

        if (found (K_TO))
            tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);

        else
            {
            need_id ("off");
            tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);
            }

        need_id ("r");
        need (K_TO);  

        tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);

        tsc_fill_and_append_flt_el (&el_pre, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_pre, WS_PRESCALE_MXB, el_pre);
        }

    /*
     *  PRESCALE WS:    b <f_array> into <w_array> lpf off/'to <wexpr>' ... ;
     */

    else if (found_id ("b"))
        {
        el_pre          = tsc_fill_int_el (ST_WORD, WS_B); 
        el_ptn          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_ptn->flags   = BLK_DATA;

        need_id ("into");

        get_lval (&wd_array_typ, &lval_pre, DEFAULT_TC); 
        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_pre);

        need_id ("lpf");   

        if (found (K_TO))
            tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);

        else
            {
            need_id ("off");
            tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);
            }

        need_id ("r");
        need (K_TO);  

        tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);

        tsc_fill_and_append_flt_el (&el_pre, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_DOUBLE, 0.0);
        tsc_fill_and_append_flt_el (&el_pre, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_pre, WS_PRESCALE_MXB, el_pre);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'ha', 'x', or 'b'");

    tsc_build_write_ap (s, el_ptn, fp_dev, fp_pre, fp_end);
    return;
    }

/*-h- VOID ms_read_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_read_stmts (STMT    *s)
    { 


    /*
     *  READ:   wm/ws/ms ... ;
     */

    if (found_id ("wm"))
        wm_form_read (s);

    else if (found_id ("ws"))
        ws_form_read (s);

    else 
        {
        need_id ("ms");
        ms_form_read (s);
        }

    return;
    }

/*-h- VOID ms_reset_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "reset ms" test statement and returns it.                     :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_reset_stmts (STMT    *s)
    {
    FP_LIST *fp_reset;


    /*
     *  RESET:  ms ;
     */
       
    need_id ("ms");

    fp_reset = tsc_build_fp (MS_RESET, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_reset, fp_end);

    return;
    }

/*-h- VOID ms_set_stmts (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set ms ..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_set_stmts (STMT    *s)
    { 


    /*
     *  SET :   wm/ws/ms ... ;
     */

    if (found_id ("wm"))
        wm_form_set (s);

    else if (found_id ("ws"))
        ws_form_set (s);

    else 
        {
        need_id ("ms");
        ms_form_set (s);
        }

    return;
    }

/*-h- VOID ms_start_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "start..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_start_stmts (STMT    *s)
    { 
    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    E_LIST      *el_start;
    E_LIST      *el_tmp;
    FP_LIST     *fp_event;
    FP_LIST     *fp_start;
    TSC_OPT     loop_opt;
    WORD        mode;


    def_opt.found   = YES;
    loop_opt.found  = NO;
    at_opt.found    = NO;
                          
    sprintf (def_opt.err_txt, "%s", "'loop', 'at', or 'end of line'");
    sprintf (loop_opt.err_txt, "%s", "'at', or 'end of line'");
    sprintf (at_opt.err_txt, "%s", "'end of line'");

    /*
     *  START:  ws [ha/x/b mem a/b from <int_expr> to/for ... ] ;
     */

    need_id ("ws");

    if (found_id ("ha"))   
        mode = WS_HA;

    else if (found_id ("x"))   
        mode = WS_X;

    else if (found_id ("b"))   
        mode = WS_B;

    /*
     *  START WS:   ;
     */

    else
        {
        sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");
        
        fp_start = tsc_build_fp (WS_START_WS, (E_LIST *)NULL);
        fp_event = tsc_parse_at_event (MS_SETUP_EVT, &at_opt);
        
        tsc_check_opt_errs (&at_opt, &def_opt);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_event, fp_start, fp_end);
        return;
        }

    el_start = tsc_fill_int_el (ST_WORD, mode);
 
    need_id ("mem");

    if (found_id ("a"))
        tsc_fill_and_append_int_el (&el_start, ST_WORD, MS_PAGE_A); 

    else if (found_id ("b"))
        tsc_fill_and_append_int_el (&el_start, ST_WORD, MS_PAGE_B);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', or 'b'");


    need_id ("from");

    el_tmp = tsc_get_int_cast_to_lword ();
   
    tsc_append_el (&el_start, el_tmp);

    fp_start = tsc_build_fp (WS_START, el_start);
                                                 
    /*
     *  START WS [HA/X/B MEM A/B FROM <INT_EXPR>:    to <int_expr> ... ] ;
     */

    if (found (K_TO))
        {
        el_start = tsc_get_int_cast_to_lword ();

        tsc_build_and_append_fp (&fp_start, WS_STOP_ADR, el_start);
        }

    /*
     *  START WS [HA/X/B MEM A/B FROM <INT_EXPR>:    for <wexpr> points ... ] ;
     */

    else if (found (K_FOR))   
        {
        el_start = tsc_get_el (word_typ, DEFAULT_TC);

        tsc_build_and_append_fp (&fp_start, WS_FOR_N_POINTS, el_start);

        need_id ("points");
        }

    /*
     *  START WS [...:   [loop <wexpr>]] ;
     */

    if (found_id ("loop"))
        {
        loop_opt.found  = YES;
        el_start        = tsc_get_el (word_typ, DEFAULT_TC);

        tsc_build_and_append_fp (&fp_start, WS_LOOP_VALUE, el_start);
        }

    /*
     *  START WS ...:   [at event <wexpr>] ;
     */

    fp_event = tsc_parse_at_event (MS_SETUP_EVT, &at_opt);

    tsc_check_opt_errs (&at_opt, &loop_opt, &def_opt);

    tsc_build_and_append_fp (&fp_start, WS_END_OF_START, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_event, fp_start, fp_end);
    return;
    }

/*-h- VOID ms_stop_stmts (s) ...................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "stop..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_stop_stmts (STMT    *s)
    { 

    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    FP_LIST     *fp_event;
    FP_LIST     *fp_stop;


    def_opt.found   = YES;
    at_opt.found    = NO;

    sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");
    sprintf (at_opt.err_txt, "%s", "'end of line'");

    /*
     *  STOP:   ws [at event <wexpr>] ;
     */

    need_id ("ws");

    fp_stop     = tsc_build_fp (WS_STOP_WS, (E_LIST *)NULL);
    fp_event    = tsc_parse_at_event (MS_SETUP_EVT, &at_opt);
    
    tsc_check_opt_errs (&at_opt, &def_opt);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_event, fp_stop, fp_end);
    return;
    }

/*-h- VOID ms_store_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "store ms state ..." test statement and returns it.           :
 *                                                                             :
 *.............................................................................:
 */
VOID ms_store_stmts (STMT    *s)
    { 
    E_LIST  *el_store;
    FP_LIST *fp_store;


    /*
     *  STORE:  ms state <wexpr> ;
     */ 

    need_id ("ms");
    need_id ("state");
    
    el_store    = tsc_get_el (word_typ, DEFAULT_TC);
    fp_store    = tsc_build_fp (MS_ST_STATE, el_store);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_store, fp_end);
    return;
    }

