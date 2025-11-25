/*******************************************************************************
**  tmu_stmts.c - Parser for LTX2 TMU test statements. 
**
**      Copyright 1988-1995, LTX Corporation, Westwood, MA  
**
** REVISION HISTORY:
**
**  96-09-24    tomb    Resolve compilation messages reported by insight of
**                      insure++ 3.0 (SPR 9306).
**  95-11-30    bkd     Modified load and store state (and set ss size)
**                          routines to send commands to TMUX instead of TMU
**                          (TMUX then passes them on to TMU). 
**  95-11-15    bkd     Added comp_code to fp sent to TMU for TMU_INP_CH_CONN
**                          for muxed path case.
**  95-07-21    bkd     Added TMUX stuff to "connect tmu comp ..." statement,
**                          "disconnect tmu", and "start tmu ..." statement.
**  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
**  05-17-94    bsa     Made some minor changes to make the gnu compiler happy.
**  03/02/94    alski   changed new_lcalloc to calloc.
**  08/30/92    pk      fix spr #2865 by improving error message when no filter
**                          value is specified on a matrix, or buffered connect
**  08/14/92    pk      fix spr #2949 by removing the changes made to fix
**                          spr #'s 2260,2261 due to backward compatibility
**                          issues
**  04/28/92    pk      fix spr #'s 2260,2261 in tmu_conn_stmts()
**  04/16/92    pk      add support for TMU averaging in tmu_start_stmts()
**  11/05/91	judd	ANSI Task Force
**  06/19/91    pk      fix disconnect tmu bug found by AMS (part of spr #877)
**  02/04/91    EYM     Replaced tmu_conn_stmts() with pk's one; the old one is
**                      copied into old.tmu_conn_smtms.
**  01/24/90    pk      fix bug in tmu_conn_stmts() - "connect tmu comp a to drive"
**  11/06/90    pk      add support for "start tmu period mode"
**  10/11/90    pk      simplify "disconnect tmu" syntax
**  10-05-90    FLB&PK  Added 'set tmu stored state size..." to tmu_set_stmts.
**  03-Oct-90   pk      tmu_dcon_stmts() handles disconnecting comparators
**                          from test head
**  27-Sep-90   pk      add tmu_dcon_stmts(), add support for driving PM
**                          lines in tmu_conn_stmts()
**  16-Jan-90   ALEX    Introduced tmu_prep_stmts (s), included tsc.h and
**                      removed doubly imported globals and routines.
**                      Also removed "IMPORT (subs) SYMBOL *get_lval ();"
**                      which is declared now as VOID and not (SYMBOL *)
**  21-Mar-89   DAW     Fixed 'set debug flag' syntax to use global stuff.
**  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
**  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
**  25-Jul-88   DAW     Deleted 'dev' argument from ap_mask_stmts (), 
**                          ap_unmask_stmts (), ap_upgrd_stmts () and
**                          ap_dngrd_stmts ().
**  22-Jul-88   DAW     Changed call of tmu_start_stmts (dev, s) to 
**                          tmu_start_stmts (s).
**  22-Jul-88   DAW     Changed call of tmu_stop_stmts (dev, s) to 
**                          tmu_stop_stmts (s).
**  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
**                          because the device number is no longer a 
**                          parameter to be passed to these routines.
**  12-Jul-88   DAW     Changed tmu_read_stmts (dev, s, t) to 
**                          tmu_read_stmts (s, t).
**  29-Jun-88   DAW     Added Header.
**                      Cleaned up code and routine headers.
#include <util/ltx_trans_path.h>
**                      Changed #include <ltx_std.h> to "include/ltx_std.h".
*/ 

#include <stdlib.h>
#include "include/tmu_stmts.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/tmu_fcttab.h"
#include "include/tmu_opcodes.h"
#include "include/tmux_ops.h"
#include "include/pm_opcodes.h" 
#include "include/pm_defs.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/heap.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/dp_subs.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"


/*-h-   PRIVATE VOID send_pm_clk_packet()
**
**      build, and send an action packet to the PACEMAKER to drive, or release
**      the pm clk lines specified in a connect / disconnect statement
**
*/
PRIVATE VOID send_pm_clk_packet(STMT *pm_stmt, E_LIST *pm_el, LCOUNT opcode)
    {
    FP_LIST *pm_fp;

    /* 1st, set up a STMT for the PM action packet */
    pm_stmt->cont = new_stmt();
    pm_stmt->cont->s_type = AP_WRITE;
    pm_stmt->cont->typ.write_ap.w_ap_flags =0;
    pm_stmt->cont->typ.write_ap.device = TM_PACEMAKER;
    tsc_fill_and_append_int_el(&pm_el, ST_WORD,
        BIDIR_RULE(BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN));
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, TM_TMU);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, 0);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL),
        pm_fp, fp_end);
    
    }


/*-h-   VOID tmu_prep_stmts (s) ................................................
**
**      STMT        *s          - the statement that is parsed
**
**  SYNTAX:
**  1.  "prepare tmu for fast [floating point] measure [at event <wexpr>]"
**..............................................................................
*/
VOID tmu_prep_stmts (STMT    *s)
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
    tsc_build_and_append_fp (&fp_prep, TMU_PREP_FAST_MEAS, el_prep);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_prep, fp_end);
    }


/*-h-   VOID tmu_set_stmts (s) .................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             : 
**      Parses a "set tmu ..." test statement and returns it                   :
**                                                                             :
**.............................................................................:
*/
VOID tmu_set_stmts (STMT    *s)
    {

    E_LIST  *el;
    FP_LIST *fp;
    FP_LIST *fp_tmux_dev;
    FP_LIST *fp_arr[10];
    WORD    fp_no;

    fp_no           = 0;
    fp_arr[fp_no++] = fill_fp (TM_TMU, (E_LIST *)NULL); 

    if (found_id ("l_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);

        el->next = get_elist (long_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_ST_LADR, el), fp_end);
        }

    else if (found_id ("w_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);

        el->next = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_ST_WADR, el), fp_end);
        }

    else if (found_id ("f_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);

        el->next = get_elist (float_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_ST_FADR, el), fp_end);
        }

    else if (found_id ("stored"))   
        {
        need_id ("state");
        need_id ("size");
        need (K_TO);

        s->typ.write_ap.device  = TM_TMUX;   
        fp_tmux_dev = fill_fp(TM_TMUX, (E_LIST *)NULL);

        el = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_tmux_dev, fill_fp (TMUX_ALLOT_SS, el), fp_end);
        }
    else if (found_id ("debug"))   
        {
        need_id ("flag");

        if (found_id ("on"))
            el  = fill_int_elist (ST_WORD, YES);

        else if (found_id ("off"))   
            el  = fill_int_elist (ST_WORD, NO);

        else if (found (K_TO))
            el  = get_elist (word_typ);

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'on', 'off', or 'to'");

        fp = fill_fp (TMU_SET_DEBUG, el);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else if (found_id ("hw"))   
        {
        need (K_TO);
        need_id ("htime");
        el = get_elist (float_typ);

        need_id ("wtime");
        el->next        = get_elist (float_typ);
        fp_arr[fp_no++] = fill_fp (TMU_HW_HTIME_CONN, el);

        if (found_id ("no"))
            {
            need_id ("repeat");
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_REPEAT_CONN, 
                                            TMU_CONN_HW_CLK_REPEAT_OP1_OFF);
            }

        else if (found_id ("repeat"))
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_REPEAT_CONN, 
                                            TMU_CONN_HW_CLK_REPEAT_OP1_ON);

        fp_arr[fp_no++] = fp_end;
        filla_ap_wrt (s, fp_no, fp_arr);
        }
   
    else 
        {
        need (K_TO);
        if (found_id ("digitize"))
            {
            fp_arr[fp_no++] = fill_fp (TMU_SET_DIGITIZE_MODE, 
                                        get_elist (word_typ));
            need_id ("intervals");
            }

        else if (found_id ("count"))   
            {
            need_id ("using");
            if (found (K_START))
                fp_arr[fp_no++] = fill_wd_fp (TMU_SET_COUNT_MODE, 
                                                TMU_MODE_COUNT_START);
            else if (found (K_STOP))
                fp_arr[fp_no++] = fill_wd_fp (TMU_SET_COUNT_MODE, 
                                                TMU_MODE_COUNT_STOP);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'start', or 'stop'");
            }   

        else if (found (K_MEASURE))   
            {
            need_id ("interval");
            fp_arr[fp_no++] = fill_fp (TMU_SET_INTERVAL_MODE, (E_LIST *)NULL);

            if (found (K_ENABLE))
                {
                need_id ("neg");
                need_id ("time");
                fp_arr[fp_no++] = fill_wd_fp (TMU_SET_NEG_TIME_MODE,
                                                 TMU_MODE_NEG_TIME_EN);
                }

            else if (found (K_DISABLE))
                {
                need_id ("neg");
                need_id ("time");
                fp_arr[fp_no++] = fill_wd_fp (TMU_SET_NEG_TIME_MODE, 
                                                TMU_MODE_NEG_TIME_DIS);
                }
            }   

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'count', 'measure' or 'digitize'");

        if (found_id ("timeout"))
            { 
            el              = get_elist (float_typ);
            fp_arr[fp_no++] = fill_fp (TMU_SET_TIMEOUT, el);
            }

        fp_arr[fp_no++] = fp_end;
        filla_ap_wrt (s, fp_no, fp_arr);
        }

    return;
    }


/*-h-   VOID tmu_mask_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "mask..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_mask_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    el  = get_tmu_alopt ();
    fp  = fill_fp (TMU_MSK_ALARMS, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_unmask_stmts (s) ..............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "unmask..." test statement and returns it                     :
**                                                                             :
**.............................................................................:
*/
VOID tmu_unmask_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    el  = get_tmu_alopt ();
    fp  = fill_fp (TMU_UNMSK_ALARMS, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_upgrd_stmts (s) ...............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             : 
**      Parses a "upgrade..." test statement and returns it                    :
**                                                                             :
**.............................................................................:
*/
VOID tmu_upgrd_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;


    el  = get_tmu_alopt ();
    fp  = fill_fp (TMU_UPGRD_ALARMS, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_dngrd_stmts (s) ...............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "downgrade..." test statement and returns it                  :
**                                                                             :
**.............................................................................:
*/
VOID tmu_dngrd_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    el  = get_tmu_alopt ();
    fp  = fill_fp (TMU_DNGRD_ALARMS, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_open_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "open..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_open_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    need_id ("testhead");
    need_id ("input");
    need_id ("relay");
    need_id ("on");

    el = fill_int_elist (ST_WORD, TMU_CONN_RLY_OPEN);

    if (found_id ("chan1"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_1);

    else if (found_id ("chan2"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_2);

    else if (found_id ("chan3"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_3);

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan #'");

    fp  = fill_fp (TMU_IN_RELAY_CONN, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_close_stmts (s) ...............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "close..." test statement and returns it                      :
**                                                                             :
**.............................................................................:
*/
VOID tmu_close_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    need_id ("testhead");
    need_id ("input");
    need_id ("relay");
    need_id ("on");

    el = fill_int_elist (ST_WORD, TMU_CONN_RLY_CLOSED);

    if (found_id ("chan1"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_1);

    else if (found_id ("chan2"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_2);

    else if (found_id ("chan3"))
        el->next = fill_int_elist (ST_WORD, TMU_CONN_RLY_CH_3);

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan #'");

    fp  = fill_fp (TMU_IN_RELAY_CONN, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_store_stmts (d) ...............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "store..." test statement and returns it                      :
**                                                                             :
**.............................................................................:
*/
VOID tmu_store_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp_tmux_dev;
    FP_LIST *fp;

    need_id ("state");

    s->typ.write_ap.device  = TM_TMUX;   
    fp_tmux_dev = fill_fp(TM_TMUX, (E_LIST *)NULL);

    el  = get_elist (word_typ);
    fp  = fill_fp (TMUX_STORE_STATE, el);

    fill_ap_wrt (s, 3, fp_tmux_dev, fp, fp_end);
    return;
    }


/*-h-   VOID tmu_stop_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "stop tmu" test statement and returns it                      :
**                                                                             :
**.............................................................................:
*/
VOID tmu_stop_stmts (STMT    *s)
    {
    FP_LIST *fp;

    fp  = fill_fp (TMU_STOP, (E_LIST *)NULL);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-f-   VOID tmu_clr_stmts (s) .................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 : 
**                                                                             :
**      Parses a "clear ..." test statement and returns it                     :
**                                                                             :
**.............................................................................:
*/
VOID tmu_clr_stmts (STMT    *s)
    {
    FP_LIST *fp;

    need_id ("digitizer");

    fp  = fill_fp (TMU_DIG_CLEAR, (E_LIST *)NULL);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }


/*-h-   VOID tmu_load_stmts (s, t) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**      LEX_VAL     t           - token for device id (ws or wm)               : 
**                                                                             :
**      Parses a "load..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_load_stmts(STMT *s, LEX_VAL )
    { 
    E_LIST  *el;
    FP_LIST *fp_tmux_dev;
    FP_LIST *fp;

    if (found_id ("state"))
        {
        s->typ.write_ap.device  = TM_TMUX;   
        fp_tmux_dev = fill_fp(TM_TMUX, (E_LIST *)NULL);

        el  = get_elist (word_typ);
        fp  = fill_fp (TMUX_LOAD_STATE, el);

        fill_ap_wrt (s, 3, fp_tmux_dev, fp, fp_end);
        }

    else if (found_id ("nominal"))   
        {
        need_id ("cal");
        need_id ("factors");

        fp  = fill_fp (TMU_NOM_CAL, (E_LIST *)NULL);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else if (found_id ("cal"))
        {
        need_id ("factors");

        fp  = fill_fp (TMU_LOAD_CAL, (E_LIST *)NULL);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'state', 'nominal', or 'cal'");
       
    return;
    }


/*-h-   VOID tmu_read_stmts (s, t) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 : 
**      LEX_VAL     t           - token for device id (ws or wm)               :
**                                                                             :
**      Parses a "read..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_read_stmts (STMT    *s, LEX_VAL )
    { 
    E_LIST  *el;
    E_LIST  *ell;
    WORD    flag;
    FP_LIST *fp;
    LVAL    lval;
    LVAL    lval1;
    LVAL    lval2;
    STMT    *s_list;

    el      = 0;
    flag    = 0;
    s_list  = s;

    /*
     *  READ TMU:   l_adr/w_adr/f_adr <lexpr> into <expr> ;
     */

    if (rd_addr (TMU_RD_LADR, TMU_RD_WADR, TMU_RD_FADR, s))
        return;
 
    /*
     *  READ TMU:   into  <wexpr>/<fexpr>/<warray>/<farray> ... ;
     */

    if (found_id ("into"))
        {
        get_lval (&wd_flt_array_typ, &lval, SCALAR);
        s_list = (s->cont = new_stmt());

        fill_ap_rd (s_list, RD_PACKED_ARRAY, 4, &lval);
        ell = (el = fill_int_elist (ST_WORD, TMU_MEAS_INTO));
        flag++;
        }

    else   
        ell = (el = fill_int_elist (ST_WORD, TMU_NO_INTO));

    /*
     *  READ TMU ... :  event count into <wexpr> ... ;
     */

     if (found_id ("event"))
        {
        need_id ("count");
        need_id ("into");
        get_lval (&word_typ, &lval1, DEFAULT_TC);
        s_list = (s_list->cont = new_stmt());

        fill_ap_rd (s_list, RD_SINGLE_VAL, 4, &lval1);
        el = (el->next = fill_int_elist (ST_WORD, TMU_EVENT_COUNT));
        flag++;
        }
    else   
        el = (el->next = fill_int_elist (ST_WORD, TMU_NO_COUNT));
   
    /*
     *  READ TMU ... :  status into <warray> ;
     */

    if (found_id ("status"))
        {
        need_id ("into");
        get_lval (&wd_array_typ, &lval2, DEFAULT_TC);       
        s_list = (s_list->cont = new_stmt());
        fill_ap_rd (s_list, RD_PACKED_ARRAY, 4, &lval2);
        el = (el->next = fill_int_elist (ST_WORD, TMU_READ_STATUS));
        flag++;
        }

    else   
        el = (el->next = fill_int_elist (ST_WORD, TMU_NO_STATUS));

    if (flag)
        {
        fp  = fill_fp (TMU_MEAS, ell);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read tmu...");

    return;
    }


/*-h- VOID tmu_conn_stmts (s, t)
**
**      STMT        *s          - the statement that is parsed
**      LEX_VAL     t           - token for device id (ws or wm)
**
**      Parses a "connect..." test statement and returns it
**
** NOTE:
** This routine has been simplified for Release 4.1...The
** simplification relies heavily on the fact that certain defines (in tmu.h)
** stay in sync with each other as follows:
**
** TMU_CONN_COMP_A = TMU_CONN_HYST_COMP_HYST_A = TMU_CONN_LEVEL_A
** TMU_CONN_COMP_B = TMU_CONN_HYST_COMP_HYST_B = TMU_CONN_LEVEL_B
** TMU_CONN_COMP_C = TMU_CONN_HYST_COMP_HYST_C = TMU_CONN_LEVEL_C
**
**                                  AND
**
** TMU_CONN_COMP_CH1 = TMU_CONN_INP_CH_1 = TMU_CONN_RLY_CH_1 =
**                                               TMU_CONN_MAX_CHAN_1 = TMU_CONN_FILT_CHAN1
** TMU_CONN_COMP_CH2 = TMU_CONN_INP_CH_2 = TMU_CONN_RLY_CH_2 =
**                                               TMU_CONN_MAX_CHAN_2 = TMU_CONN_FILT_CHAN2
** TMU_CONN_COMP_CH3 = TMU_CONN_INP_CH_3 = TMU_CONN_RLY_CH_3 =
**                                               TMU_CONN_MAX_CHAN_3 = TMU_CONN_FILT_CHAN3
**
*/
VOID tmu_conn_stmts (STMT *s, LEX_VAL )
    {
    WORD comp_code= TMU_CONN_COMP_A;
    WORD chcode   = TMU_CONN_COMP_CH1;
    WORD filt_code= TMU_CONN_FILT_LPF100K;
    WORD code;
    WORD code_flag;
    WORD tmux_chan  = TMUX_CHAN_1;
    WORD dbg_out_flag = TMUX_OUT;
    WORD tmux_cmp_val= TMUX_CMP_LO;
    WORD tmux_slope_val= TMUX_POS_SLOPE;
     /* track whether user used level or hysteresis on conn tmu comp ... */
    BOOL lev_hyst_flag=FALSE;
    
    E_LIST  *buf_el;
    E_LIST *el;
    E_LIST *ell;
    E_LIST *elll;
    E_LIST *el_pm;
           
    FP_LIST *fp_arr[10];
    FP_LIST *fp_tmux_conn;
    FP_LIST *fp_tmux_dev;
    WORD     fp_no;
           
    FP_LIST *hyst       = NULL;
    E_LIST  *hyst_el;
           
    FP_LIST *level      = NULL;
    E_LIST  *lvl_el;           
           
    FP_LIST *pmax        = NULL;
    E_LIST  *max_el, *ssg_el, *sst_el;

    code_flag       = 0;
    ssg_el          = 0;
    fp_no           = 0;
    fp_arr[fp_no++] = fp_dev;

    /*
    ** connect tmu muxed ...
    */
    if (found_id("muxed"))
        {
        /*
        **  ... |chan1|chan2|chan3| ...
        */
        if (found_id("chan1")
            || (found_id("chan2") && (tmux_chan = TMUX_CHAN_2))
            || (found_id("chan3") && (tmux_chan = TMUX_CHAN_3)))
            {
            el = fill_int_elist(ST_WORD, tmux_chan);
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'chan#'");
        
        /*
        ** ... [debug] output
        */
        if (found_id("debug"))
            {
            dbg_out_flag = TMUX_DBG_OUT;
            }

        if (found_id("output"))
            {
            el->next = fill_int_elist(ST_WORD, dbg_out_flag);
            
            fp_tmux_conn = fill_fp(TMU_TMUX_CONN_SA, el);

            fill_ap_wrt (s, 3, fp_dev, fp_tmux_conn, fp_end);
            return;
            }
        else if (dbg_out_flag)
            {
            // if we found "debug", we need "output"
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'output'");
            }
        
        /*
        ** ... to dp chan <wexpr> ...
        */
        need(K_TO);
        need_id("dp");
        need_id("chan");

        ell = el->next = get_elist(word_typ);

        /*
        ** ... cmp |lo|hi| ...
        */
        need_id("cmp");
        
        // look for lo or hi for tmux comparator value
        if (!(found_id("lo"))  &&
            !(found_id("hi") && (tmux_cmp_val = TMUX_CMP_HI)))
            {
            p_error (MISSING_TOK, cur_lex_txt(get_tok ()), "'hi' or 'lo'");
            return;
            }

        // add tmux cmp value to el. list
        ell = ell->next = fill_int_elist(ST_WORD, tmux_cmp_val);

        if (tmux_chan != TMUX_CHAN_3)
            {
            /*
            ** ... |pos|neg| slope ...
            */
            if (!(found_id("pos"))  &&
                !(found_id("neg") && (tmux_slope_val = TMUX_NEG_SLOPE)))
                {
                p_error (MISSING_TOK, cur_lex_txt(get_tok ()), "'pos' or 'neg'");
                return;
                }
        
            // add tmux slope value to el. list
            ell = ell->next = fill_int_elist(ST_WORD, tmux_slope_val);

            need_id("slope");
            
            /*
            ** ... [divided by <wexpr> ...
            */
            if (found_id("divided"))
                {
                need(K_BY);
                ell = ell->next = fill_int_elist(ST_WORD, TMUX_SETDIV);
                ell = ell->next = get_elist(word_typ);
        
                /*
                ** ... [delayed by <wexpr>]] ...
                */
                if (found_id("delayed"))
                    {
                    need(K_BY);
                    ell = ell->next = fill_int_elist(ST_WORD, TMUX_SETDELAY);
                    ell = ell->next = get_elist(word_typ);
                    }
                else
                    {
                    // No delay specified
                    ell = ell->next = fill_int_elist(ST_WORD, TMUX_NODELAY);
                    }
                }
            else   
                {
                /*
                ** if "divide by X ..." not used, make TMUX_NO_DIV and
                ** TMUX_NODELAY el's for divider and delay values
                */
                ell = ell->next = fill_int_elist(ST_WORD, TMUX_NO_DIV);
                ell = ell->next = fill_int_elist(ST_WORD, TMUX_NODELAY);
                }

            /*
            ** ... [enabled by chan3]
            */
            if (found_id("enabled"))
                {
                need(K_BY);
                need_id("chan3");
                ell = ell->next = fill_int_elist(ST_WORD, TMUX_CHAN3_GATE);
                }
            else
                {
                ell = ell->next = fill_int_elist(ST_WORD, TMUX_NO_GATE);
                }
            }

        fp_tmux_conn = fill_fp(TMUX_DP_CONN, el);

        /*
        ** OK, we've parsed the statement, and built the fp for it.
        ** Now let's build a new dev fp to send this to the TMUX driver.
        */
        s->typ.write_ap.device  = TM_TMUX;   
        fp_tmux_dev = fill_fp (TM_TMUX, (E_LIST *)NULL);

        fill_ap_wrt (s, 3, fp_tmux_dev, fp_tmux_conn, fp_end);
        return;
        }
    else if (found_id("comp"))
        {
        if ( found_id("a") 
            || (found_id("b") && (comp_code = TMU_CONN_COMP_B)) 
            || (found_id("c") && (comp_code = TMU_CONN_COMP_C)) )
            {
            if (found_id ("level"))
                {
                lev_hyst_flag=TRUE;
                lvl_el = fill_int_elist (ST_WORD, comp_code); /* TMU_CONN_LEVEL_[A | B | C] */

                lvl_el->next    = get_elist (float_typ);
                level           = fill_fp (TMU_LEVEL_CONN, lvl_el);
                }

            if (found_id ("hyst"))   
                {
                lev_hyst_flag=TRUE;
                hyst_el = fill_int_elist (ST_WORD, comp_code); /* TMU_CONN_HYST_COMP_[A | B | C] */

                hyst_el->next   = get_elist (float_typ);
                hyst            = fill_fp (TMU_HYST_CONN, hyst_el);
                }
           
            need (K_TO);   
            code_flag = YES;

            if (found_id("direct"))
                code = TMU_CONN_INP_DIRECT;

            else if (found_id("buffered"))   
                code = TMU_CONN_INP_BUF;

            else if (found_id("muxed"))
                if (lev_hyst_flag)
                    {
                    p_error(INVALID_CLAUSE, "'muxed' path", "'level' or 'hyst' options");
                    return;
                    }
                else
                    code = TMU_CONN_INP_MUXED;

            else if (found_id ("matrix"))   
                code = TMU_CONN_INP_MATRIX;

            else if (found_id("drive"))  /* ...drive pm clk <set_wd_expr> [divide by 8] */
                {
                code_flag = NO;
                need_id("pm");
                need_id("clk");
                el = get_elist(set_word_typ);
                el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
                if (el->expr->typ.base_typ == ST_SET)
                    { 
                    el_pm->expr = el->expr;
                    el_pm->size = el->size = PM_MAX_BIDIR_LINES; /* force set to correct size */
                    el_pm->flags = el->flags;
                    }
                else if (el->expr->typ.base_typ == ST_WORD)
                    {
                    el_pm->expr = convert_int_to_set(el->expr);
                    el_pm->size = el->size = PM_MAX_BIDIR_LINES;
                    el->expr = el_pm->expr;
                    el->flags = el_pm->flags;
                    }
                else
                    {
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "word or set expression required");
                    return;
                    }
                if (found_id("divide"))
                    {
                    need(K_BY);
                    ell = get_elist(word_typ);
                    if (ell->expr->value.vals.val == 8)
                        el->next = fill_int_elist(ST_WORD, DRV_CLK_TMU_DIVIDE_8);
                    else if (ell->expr->value.vals.val == 1)
                        el->next = fill_int_elist(ST_WORD, DRV_CLK_TMU_DIVIDE_1);
                    else
                        p_error(BAD_NUMBER, "divide by [1 | 8]");
                    }
                else
                    {
                    el->next = fill_int_elist(ST_WORD, DRV_CLK_TMU_DIVIDE_1);
                    }
                fp_arr[fp_no++] = fill_fp(TMU_DRV_CLK_CONN, el);
                fp_arr[fp_no++] = fp_end;
                filla_ap_wrt (s, fp_no, fp_arr);
                
                /* send the PM action packet */
                send_pm_clk_packet(s, el_pm, PM_BIDIR_DRIVE);
                return;
                }   /* end of 'if (found_id("drive"))' */
            else
                code_flag = NO;

            if ( found_id("chan1")
                || (found_id("chan2") && (chcode = TMU_CONN_COMP_CH2))
                || (found_id("chan3") && (chcode = TMU_CONN_COMP_CH3)))
                {
                el              = fill_int_elist (ST_WORD, comp_code);
                el->next        = fill_int_elist (ST_WORD, chcode);
                fp_arr[fp_no++] = fill_fp (TMU_COMP_CONN, el);   

                if (code_flag)
                    {
                    ell = fill_int_elist(ST_WORD, chcode); /* TMU_CONN_INP_CH_[1 | 2 | 3] */
                    ell->next = fill_int_elist (ST_WORD, code); /* path */
                    /* if muxed path, we must also send comparator value */
                    if (code == TMU_CONN_INP_MUXED)
                        ell->next->next = fill_int_elist(ST_WORD, comp_code); /* comp [a | b | c] */
                    fp_arr[fp_no++] = fill_fp (TMU_INP_CH_CONN, ell);

                    if (code == TMU_CONN_INP_BUF)
                        {
                        buf_el      =fill_int_elist (ST_WORD, TMU_CONN_RLY_TH_INIT);
                        buf_el->next=fill_int_elist(ST_WORD, chcode);/* TMU_CONN_RLY_CH_[1|2|3] */
                                                                
                        fp_arr[fp_no++] = fill_fp (TMU_IN_RELAY_CONN, buf_el);
                        }
                    }
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan#'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', 'b', or 'c'");

        if (found_id ("max"))
            {
            max_el = fill_int_elist(ST_WORD, chcode); /* really 1 of */
                                           /* TMU_CONN_MAX_CHAN_[1 | 2 | 3] */
            max_el->next = get_elist (float_typ);
            pmax = fill_fp (TMU_MAX_CH_CONN, max_el);
            }
        else if (code_flag && ((code == TMU_CONN_INP_BUF) || (code == TMU_CONN_INP_MATRIX)))
            p_error_2str (MISSING_OPTION, "max", "matrix or buffered tmu"); 

        if ( found_id ("lpf100k")
            || (found_id("lpf1m") && (filt_code = TMU_CONN_FILT_LPF1M))
            || (found_id("lpf10m") && (filt_code = TMU_CONN_FILT_LPF10M))
            || (found_id("lpf100m") && (filt_code = TMU_CONN_FILT_LPF100M)) )
            {
            elll = fill_int_elist(ST_WORD, chcode); /* really 1 of */
                                     /* TMU_CONN_FILT_[CHAN1 | CHAN2 | CHAN3] */
            elll->next      = fill_int_elist (ST_WORD, filt_code);
            fp_arr[fp_no++] = fill_fp (TMU_FILT_CONN, elll);
            }
        else if (code_flag && ((code == TMU_CONN_INP_BUF) || (code == TMU_CONN_INP_MATRIX)))
            p_error_2str (MISSING_OPTION, "lpf value", "matrix or buffered tmu"); 

        if (pmax)
            fp_arr[fp_no++] = pmax;

        if (hyst)
            fp_arr[fp_no++] = hyst;

        if (level)   
            fp_arr[fp_no++] = level;
        }

    else if (found (K_START))   
        {
        ssg_el = fill_int_elist (ST_WORD, TMU_CONN_ST);
        need (K_TO);

        if (found_id ("comp"))
            {
            if (found_id ("a"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_A);

            else if (found_id ("b"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_B);

            else if (found_id ("c"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_C);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'a', 'b', or 'c'");
            }   
        else if (found_id ("pm"))   
            {
            if (found_id ("event"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, 
                                                    TMU_CONN_SSG_PM_EVT);
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }
            else if (found_id ("clk"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, 
                                                    TMU_CONN_SSG_PM_CLK);
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'clk'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'comp' or 'pm'");

        fp_arr[fp_no++] = fill_fp (TMU_SSG_CONN, ssg_el);
        sst_el          = fill_int_elist (ST_WORD, TMU_CONN_ST_SLOPE);

        if (found_id ("pos"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_POS);
        else if (found_id ("neg"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_NEG);

        need_id ("slope");
        fp_arr[fp_no++] = fill_fp (TMU_SSG_SLOPE_CONN, sst_el);
        }

    else if (found (K_STOP))   
        {
        ssg_el = fill_int_elist (ST_WORD, TMU_CONN_SP);
        need (K_TO);

        if (found_id ("comp"))
            {
            if (found_id ("a"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_A);

            else if (found_id ("b"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_B);

            else if (found_id ("c"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_C);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'a', 'b', or 'c'");
            }   

        else if (found_id ("pm"))   
            {
            if (found_id ("event"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, TMU_CONN_SSG_PM_EVT);
                                                    
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }

            else if (found_id ("clk"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, TMU_CONN_SSG_PM_CLK);
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'clk'");
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'comp' or 'pm'");

        fp_arr[fp_no++] = fill_fp (TMU_SSG_CONN, ssg_el);
        sst_el          = fill_int_elist (ST_WORD, TMU_CONN_SP_SLOPE);

        if (found_id ("pos"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_POS);

        else if (found_id ("neg"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_NEG);

        need_id ("slope");
        fp_arr[fp_no++] = fill_fp (TMU_SSG_SLOPE_CONN, sst_el);
        }

    else if (found (K_GATE))   
        {
        ssg_el = fill_int_elist (ST_WORD, TMU_CONN_GA);
        need (K_TO);
        if (found_id ("comp"))
            {
            if (found_id ("a"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_A);

            else if (found_id ("b"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_B);

            else if (found_id ("c"))
                ssg_el->next = fill_int_elist (ST_WORD, TMU_CONN_SSG_COMP_C);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'a', 'b', or 'c'");
            }   

        else if (found_id ("pm"))   
            {
            if (found_id ("event"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, TMU_CONN_SSG_PM_EVT);
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }

            else if (found_id ("clk"))
                {
                ssg_el->next    = fill_int_elist (ST_WORD, TMU_CONN_SSG_PM_CLK);
                el              = ssg_el->next;
                el->next        = get_elist (word_typ);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'clk'");
            }
       
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'comp' or 'pm'");

        fp_arr[fp_no++] = fill_fp (TMU_SSG_CONN, ssg_el);
        sst_el          = fill_int_elist (ST_WORD, TMU_CONN_GA_SLOPE);

        if (found_id ("pos"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_POS);

        else if (found_id ("neg"))
            sst_el->next = fill_int_elist (ST_WORD, TMU_CONN_SLOPE_NEG);

        need_id ("slope");
        fp_arr[fp_no++] = fill_fp (TMU_SSG_SLOPE_CONN, sst_el);
        }

    else if (found_id ("hw"))   
        {
        need_id ("clk");
        need (K_TO);
        if (found_id ("comp"))
            {
            if (found_id ("a"))
                {
                el          = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP1_COMP_A);
                el->next    = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP2_COMP_A);
                }

            else if (found_id ("b"))
                {
                el          = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP1_COMP_B);
                el->next    = fill_int_elist (ST_WORD,
                                                TMU_CONN_HW_CLK_OP2_COMP_B);
                }

            else if (found_id ("c"))
                {
                el          = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP1_COMP_C);
                el->next    = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP2_COMP_C);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'a', 'b', or 'c'");

            fp_arr[fp_no++] = fill_fp (TMU_HW_CLK_CONN, el);
            }   

        else if (found_id ("pm"))   
            {
            if (found_id ("event"))
                {
                el          = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP1_PM_EVT);
                ell         = (el->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP2_PM_EVT));
                ell->next   = get_elist (word_typ);
                }

            else if (found_id ("clk"))
                {
                el          = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP1_PM_CLK);
                ell         = (el->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_HW_CLK_OP2_PM_CLK));
                ell->next   = get_elist (word_typ);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'clk'");
       
            fp_arr[fp_no++] = fill_fp (TMU_HW_CLK_CONN, el);
            }

        else if (found_id ("clk16ns"))
            {
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_CONN, 
                                            TMU_CONN_HW_CLK_OP1_CLK16NS);
            }
        else if (found_id ("clk32ns"))
            {
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_CONN, 
                                            TMU_CONN_HW_CLK_OP1_CLK32NS);
            }
        else if (found_id ("clk64ns"))   
            {
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_CONN, 
                                            TMU_CONN_HW_CLK_OP1_CLK64NS);
            }
        else if (found_id ("clk128ns"))   
            {
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_CONN, 
                                            TMU_CONN_HW_CLK_OP1_CLK128NS);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'comp', 'pm', or 'clk...'");

        if (found_id ("pos"))
            {
            need_id ("slope");
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_SLOPE_CONN, 
                                TMU_CONN_HW_CLK_SLOPE_OP1_POS);
            }

        else if (found_id ("neg"))
            {
            need_id ("slope");
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_SLOPE_CONN, TMU_CONN_HW_CLK_SLOPE_OP1_NEG);
            }

        if (found_id ("hcount"))
            fp_arr[fp_no++] = fill_fp (TMU_HW_CLK_HCOUNT_CONN, 
                                        get_elist (word_typ));
        if (found_id ("wcount"))
            fp_arr[fp_no++] = fill_fp (TMU_HW_CLK_WCOUNT_CONN, 
                                        get_elist (word_typ));
        if (found_id ("no"))
            {
            need_id ("repeat");
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_REPEAT_CONN, 
                                            TMU_CONN_HW_CLK_REPEAT_OP1_OFF);
            }
        else if (found_id ("repeat"))
            fp_arr[fp_no++] = fill_wd_fp (TMU_HW_CLK_REPEAT_CONN, 
                                            TMU_CONN_HW_CLK_REPEAT_OP1_ON);
        }

    else if (found_id ("digitizer"))   
        {
        need (K_CLOCK);
        need (K_TO);
        if (found_id ("clk16ns"))
            {
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_CONN_DIG_CLK_OP1_CLK16NS));
            }
        else if (found_id ("clk32ns"))
            {
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_CONN_DIG_CLK_OP1_CLK32NS));
            }
        else if (found_id ("clk64ns"))
            {
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_CONN_DIG_CLK_OP1_CLK64NS));
            }
        else if (found_id ("clk128ns"))
            {
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_CONN_DIG_CLK_OP1_CLK128NS));
            }
        else if (found_id ("comp"))
            {
            if (found_id ("a"))
                {
                ell = (el = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP1_COMP_A));
                ell = (ell->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP2_COMP_A));
                }

            else if (found_id ("b"))
                {
                ell = (el = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP1_COMP_B));
                ell = (ell->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP2_COMP_B));
                }

            else if (found_id ("c"))
                {
                ell = (el = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP1_COMP_C));
                ell = (ell->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP2_COMP_C));
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'a', 'b', or 'c'");

            }

        else if (found_id ("pm"))
            {
            if (found_id ("event"))
                {
                ell = (el = fill_int_elist (ST_WORD,
                                                TMU_CONN_DIG_CLK_OP1_PM_EVT));
                ell = (ell->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP2_PM_EVT));
                ell = (ell->next = get_elist (word_typ));
                }

            else if (found_id ("clk"))
                {
                ell = (el = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP1_PM_CLK));
                ell = (ell->next = fill_int_elist (ST_WORD, 
                                                TMU_CONN_DIG_CLK_OP2_PM_CLK));
                ell = (ell->next = get_elist (word_typ));
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'clk'");
            }   

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'comp', 'pm', or 'clk...'");


        fp_arr[fp_no++] = fill_fp (TMU_DIG_CLK_CONN, el);
        if (found_id ("pos"))
            {
            need_id ("slope");
            fp_arr[fp_no++] = fill_wd_fp (TMU_DIG_CLK_SLOPE_CONN, 
                                        TMU_CONN_DIG_CLK_SLOPE_OP1_POS);
            }

        else if (found_id ("neg"))
            {
            need_id ("slope");
            fp_arr[fp_no++] = fill_wd_fp (TMU_DIG_CLK_SLOPE_CONN, 
                                        TMU_CONN_DIG_CLK_SLOPE_OP1_NEG);
            }
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'muxed', 'comp', 'start', 'stop', 'gate', 'hw', or 'digitizer'");

    fp_arr[fp_no++] = fp_end;
    filla_ap_wrt (s, fp_no, fp_arr);
    return;
    }


/*-h-   VOID tmu_enb_stmts (s) .................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "enable ..." test statement and returns it                    :
**                                                                             :
**.............................................................................:
*/
VOID tmu_enb_stmts (STMT    *s)
    { 
    WORD    code;
    E_LIST  *el;
    E_LIST  *ell;
    FP_LIST *fp;

    code = NO;
    if (found (K_START))
        {
        code = YES;
        if (found_id ("pos"))
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP1_ST_POS_ENABLE));
        else   
            ell = (el = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP1_ST_POS_DISABLE));
        if (found_id ("neg"))
            ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP2_ST_NEG_ENABLE));
        else   
            ell = (ell->next = fill_int_elist (ST_WORD,
                                            TMU_DIG_TRIG_OP2_ST_NEG_DISABLE));
        }

    else   
        {
        ell = (el = fill_int_elist (ST_WORD, TMU_DIG_TRIG_OP1_ST_POS_DISABLE));
        ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP2_ST_NEG_DISABLE));
        }

    if (found (K_STOP))
        {
        code = YES;
        if (found_id ("pos"))
            ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP3_SP_POS_ENABLE));
        else   
            ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP3_SP_POS_DISABLE));
        if (found_id ("neg"))
            ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP4_SP_NEG_ENABLE));
        else   
            ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP4_SP_NEG_DISABLE));
        }

    else   
        {
        ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP3_SP_POS_DISABLE));
        ell = (ell->next = fill_int_elist (ST_WORD, 
                                            TMU_DIG_TRIG_OP4_SP_NEG_DISABLE));
        }

    if (code == NO) 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'start' or 'stop'");

    need_id ("as");
    need_id ("digitizer");
    need_id ("strobes");

    fp = fill_fp (TMU_DIG_TRIG_CONN, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }


/*-h- VOID tmu_start_stmts(s) ..................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "start tmu ..." test statement and returns it                 :
**                                                                             :
** Because the TMUX delay counts need to be reset before every start tmu       :
** command is executed, the start tmu statement now needs to be sent to the    :
** TMUX driver first to ensure that the delays are correctly set before the    :
** TMU takes any action.  The TMUX driver will receive the start tmu command,  :
** reset the delays on its chan1 & chan2, and then transmit the rest of the    :
** command to the TMU for execution.                                           :
**                                                                             :
** Basically, to minimize changes to the fp structure sent to the TMU, all     :
** the fp's built for the TMU command remain the same, but are packaged        :
** inside a "wrapper" which sends the whole bundle to the TMUX driver.  The    :
** TMUX does its thing and then sends off the TMU command as is, with no need  :
** to parse it, touch it, look at it, modify it, or whatever, so the actual    :
** fp's sent to the TMU can change without needing to modify any TMUX code.    :
**.............................................................................:
*/
VOID tmu_start_stmts(STMT    *s)
    { 
    FP_LIST *fp_tmux_dev;
    FP_LIST *fp_arr[15];
    E_LIST  *el = NULL;
    WORD fp_no;
    WORD start_mode = TMU_START;
    WORD gate_count = TMU_GATED_ALWAYS;
    WORD tmu_cmd_len = 0;
    BOOL average_found = NO;
    BOOL need_average = NO;

    s->typ.write_ap.device  = TM_TMUX;   
    fp_tmux_dev = fill_fp(TM_TMUX, (E_LIST *)NULL);

    fp_arr[0] = fp_tmux_dev; /* not fp_dev because apk must be sent to TMUX first */
    fp_no = 2;   /* leave space in array for fp to TMUX specifing start cmd and TMU apk len */

    if (found_id ("hw"))
        {
        if (found_id ("gated"))
            {
            start_mode = TMU_ST_HW_GATED;
            if (found_id("once"))
                {
#ifdef TMU_HW_AVG_MODE_SUPPORTED
                gate_count = TMU_GATED_ONCE;
                need_average = YES;
#else
                p_error (BAD_OPTION, "'once'", "'start tmu hw...' ");
#endif
                }
            }
        else 
            {
            start_mode = TMU_ST_HW;
            }
        }   

    else if (found_id ("gated"))
        {
        start_mode = TMU_ST_GATED;
        if (found_id("once"))
            {
            gate_count = TMU_GATED_ONCE;
            need_average = YES;
            }                    
        }

    else if (found_id("period"))
        {
        if (found(K_MODE))
            {
            start_mode = TMU_ST_PERIOD;
            }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                "mode required");
            }
        }

    if ((start_mode == TMU_START) || (start_mode == TMU_ST_GATED) || (need_average == YES))
        {
        if (found_id("average"))
            {
            el = get_elist(word_typ);
            tmu_cmd_len += sizeof(WORD);
            average_found = YES;
            }
        else if (need_average == YES)
            {
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                "'average <wexpr>'");
            }
        }
            
    if (average_found == YES)
        {
        el->next = fill_int_elist(ST_WORD, gate_count);
        tmu_cmd_len += sizeof(WORD);
        fp_arr[fp_no++] = fill_fp(TMU_START_AVERAGE, el);
        tmu_cmd_len += sizeof(WORD);
        }
    else
        {
        fp_arr[fp_no++] = fill_fp(TMU_START_NO_AVERAGE, (E_LIST *)NULL);
        tmu_cmd_len += sizeof(WORD);
        }

    if (!found(L_EOL))
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'end of line'");
        }
    else
        {
        fp_arr[fp_no++] = fill_fp(start_mode, (E_LIST *)NULL);
        tmu_cmd_len += sizeof(WORD);

        /*
        ** We need the EOAP to be at the end of the TMUX apk, and
        ** we need one as part of the TMU apk embedded in the TMUX
        ** apk.  So we will put 2 EOAPs here, and count one as part
        ** of tmu_cmd_len.  The TMUX driver will treat the first EOAP
        ** as part of the TMU command data and will increment past it
        ** when reading that data (& sending it to the TMU).  So the
        ** second EOAP is the one used by the TMUX, and the first one
        ** is seen by the TMU.
        **
        ** ALSO: note the fill_fp (TM_EOAP, (E_LIST *)NULL) below.  This is
        ** equivalent to using fp_end, but we can't use fp_end twice in
        ** the same apk, because the fp_end element ends up pointing to
        ** itself in a circular way, causing an endless loop/crash.
        */
        fp_arr[fp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);  /* This EOAP goes with the TMU apk */
        tmu_cmd_len += sizeof(WORD);
        fp_arr[fp_no++] = fp_end;    /* This EOAP goes with the TMUX EOAP */

        /*
        ** OK, rest of fp's are done, so the full byte length of
        ** the cmds to TMU are in tmu_cmd_len.  So we can now use
        ** send length in the fp to the TMUX we left space for
        ** earlier.  The TMUX will then use this length to know how
        ** many bytes to pass on to the TMU after the TMUX has
        ** reset its divider delays.
        */
        tmu_cmd_len += sizeof(WORD);   /* count itself as part of length */
        tmu_cmd_len /= sizeof(WORD);   /* convert to WORD length */
        el = fill_int_elist(ST_WORD, tmu_cmd_len);
        fp_arr[1] = fill_fp(TMUX_START_TMU, el);

        filla_ap_wrt(s, fp_no, fp_arr);
        }
    return;
    }


/*-h-   VOID tmu_dcon_stmts (s) ...............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "disconnect tmu..." test statement such as:                   :
**                                                                             :
**          disconnect tmu comp a output from pm clk line <set_or_word_expr>   :
**                                                                             :
**                              or                                             :
**                                                                             :
**          disconnect tmu chan | <set_or_word_expr> |                         :
**                                                                             :
**      and returns it                                                         :
**                                                                             :
**.............................................................................:
*/
EXPORT VOID tmu_dcon_stmts (STMT    *s)
    {        
    E_LIST      *el;
    E_LIST      *el_pm;
    E_LIST      *el_chan;
    FP_LIST     *fp_arr[10];
    WORD        fp_no;
    WORD        tmux_chan = TMUX_CHAN_1;
    
    fp_no           = 0;
    fp_arr[fp_no++] = fp_dev;

   if (found_id ("comp"))
        {
        need_id("a");
        need_id("output");    /* ...output from pm clk <set_wd_expr> */
        need_id("from");
        need_id("pm");
        need_id("clk");
        el = get_elist(set_word_typ);
        el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
        if (el->expr->typ.base_typ == ST_SET)
            { 
            el_pm->expr = el->expr;
            el_pm->size = el->size = PM_MAX_BIDIR_LINES;
            el_pm->flags = el->flags;
            }
        else if (el->expr->typ.base_typ == ST_WORD)
            {
            el_pm->expr = convert_int_to_set(el->expr);
            el_pm->size = el->size = PM_MAX_BIDIR_LINES;
            el->expr = el_pm->expr;
            el->flags = el_pm->flags;
            }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                "word or set expression required");
            return;
            }
        fp_arr[fp_no++] = fill_fp(TMU_PM_CLK_DISCONN, el);
        fp_arr[fp_no++] = fp_end;
        filla_ap_wrt (s, fp_no, fp_arr);
                                     
        /* send the PM action packet */
        send_pm_clk_packet(s, el_pm, PM_BIDIR_RELEASE);
        return;
        } /* end of if found_id("comp") */
    else if (found_id("chan")) /* disconnect tmu chan | <set_word_expr> | */
        {
        /* here again, use order of precedence to find which chan to disconnect */
        el = get_elist(set_word_typ);
        el_chan = (E_LIST *)calloc(1, sizeof(E_LIST));
        if (el->expr->typ.base_typ == ST_SET)
            { 
            el_chan->expr = el->expr;
            el_chan->size = el->size = PM_MAX_BIDIR_LINES;
            el_chan->flags = el->flags;
            }
        else if (el->expr->typ.base_typ == ST_WORD)
            {
            el_chan->expr = convert_int_to_set(el->expr);
            el_chan->size = el->size = PM_MAX_BIDIR_LINES;
            el->expr = el_chan->expr;
            el->flags = el_chan->flags;
            }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                "word or set expression required");
            return;
            }
        fp_arr[fp_no++] = fill_fp(TMU_COMP_DISCONN, el);
        fp_arr[fp_no++] = fp_end;
        filla_ap_wrt (s, fp_no, fp_arr);
        } /* end of if found_id("chan") */
   else if (found_id("muxed"))
        {
        /*
        ** disconnect tmu muxed chan# output
        */
        if (found_id("chan1")
            || (found_id("chan2") && (tmux_chan = TMUX_CHAN_2))
            || (found_id("chan3") && (tmux_chan = TMUX_CHAN_3)))
            {
            el = fill_int_elist(ST_WORD, tmux_chan);
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'chan#'");
        
        need_id("output");
        
        fp_arr[fp_no++] = fill_fp(TMU_TMUX_DCONN_OUT, el);
        fp_arr[fp_no++] = fp_end;
        filla_ap_wrt (s, fp_no, fp_arr);
        }
   else
        {
        p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'comp', 'chan', or 'muxed'");
        }

    }



