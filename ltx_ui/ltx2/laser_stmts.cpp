/*******************************************************************************
 *  laser_stmts.c - Parser for LTX2 LASER test statements
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  LASER_STMTS.C - Parser for LTX2 Laser test statements. 
 *      
 *      EXPORT  VOID     laser_clear_stmts (s)
 *      EXPORT  VOID     laser_disable_stmts (s)
 *      EXPORT  VOID     laser_enable_stmts (s)
 *      EXPORT  VOID     laser_fast_clear_stmts (s)
 *      EXPORT  VOID     laser_fast_meas_stmts (s)
 *      EXPORT  VOID     laser_fast_read_stmts (s)
 *      EXPORT  VOID     laser_gate_stmts (s, g_state)
 *      EXPORT  VOID     laser_load_stmts (s)
 *      EXPORT  VOID     laser_move_stmts (s)
 *      EXPORT  VOID     laser_prepare_stmts (s)
 *      EXPORT  VOID     laser_pulse_stmts (s)
 *      EXPORT  VOID     laser_read_stmts (s)
 *      EXPORT  VOID     laser_set_stmts (s)
 *      EXPORT  VOID     laser_start_stmts (s)
 *      EXPORT  VOID     laser_stop_stmts (s)
 *      EXPORT  VOID     laser_store_stmts (s)
 *------------------------------------------------------------------------------
 *
 *      EXPORT  E_LIST  *bite_clk_qrate_opt (s, el_lst)
 *      EXPORT  E_LIST  *fast_meas_read (s)
 *      EXPORT  E_LIST  *floats_at_opt (s, el_lst, option)
 *      EXPORT  E_LIST  *las_set_beam_from (s)
 *      EXPORT  VOID     las_set_beam_opt (s, beam_trim)
 *      EXPORT  E_LIST  *put_result_into (s)
 *      EXPORT  E_LIST  *suppr_event_opt (s, el_head, el_list)
 *      EXPORT  E_LIST  *trim_to_by_at_opt (s, option)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY: (Most Recent First)
 *  
 *******************************************
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  17-May-94	bsa	Made some minor changes to make the gnu compiler happy.
 *  01-Mar-94  alski    Changed new_lcalloc to calloc.
 *  17-Sep-92  blk      Fixed SPR 3160 and 3135 laser statement start laser prober not 
 *                      working correctly
 *  17-Apr-92   blk     Fixed SPR 2253
 *  25-Mar-92   blk     Merge 4.3 with 4.4
 *  16-Jan-92   blk     Fixed HCM 06-Jan-92 change
 *  07-Jan-92   blk     Changed syntax: stop laser to stop laser [ at event ]
 *  06-Jan-92   HCM     Changed Syntax: start laser wafer train with die <sharray (3,2)>
 *                      to            : start laser wafer train with die <sharray (5,2)>
 *  18-Nov-91   DRE     Fixed spr #1792
 *  15-Nov-91   DRE     Added 'set laser prober inker pulse width to <wexpr>' in
 *                      laser_set_stmts().
 *  11-Nov_91   DRE     Added set statements V1, V2, W1 and read statements 11, 12, 13.
 *****************************************
 *  04-Nov-91  Wendy    ANSI task force
 *  29-Oct-91   DRE     Added 'start laser wafer probe alignment...' to
 *                      laser_start_stmts().
 *  25-Oct-91   DRE     Added 'start laser beam function utility' and 'start laser
 *                      prober function utility' syntax to laser_start_stmts().
 *  22-Oct-91   DRE     Added pm line & output control to enable/disable and set.
 *  18-Oct-91   DRE     Added 'send_pm_clk_packet' modelled from tmu_stmts.c.
 *  17-Oct-91   DRE     Added 'with minor flat' to 'set laser prober flat orientation...'
 *                      statement in laser_set_stmts().
 *  11-Oct-91   DRE     Added 'start laser database file update' to laser_start_stmts().
 *  10-08-91    DRE     Integrated changes for LX100 laser.
 *  09-05-90    FLB     Added laser_load_stmts and laser_store_stmts so that
 *                          stored states can be implemented.
 *                      Modified routine laser_set_stmts so that the driver can
 *                          support opcodes TM_ALLOT_SS and TM_SET_DEBUG_FLAG.
 *  26-Jul-90   yur/dre Added capability to handle 12 AP controllers for 288 pins
 *                      and capability to handle 2 dps controllers in "measure fast ..."
 *                      "read fast ..." and "clear fast ..." statements.
 *  21-Dec-89   ALEX    Added statement 6 in routine "laser_read_stmts()".
 *  12-Dec-89   ALEX    Changed value passed to the driver in the action packet
 *                      when parsing the clause "[internal/external clock]", in
 *                      routines ' _gate_ ', ' _pulse_ ', ' _set_ '.
 *  06-Dec-89   ALEX    Added parsing of statement D3 in "laser_set_stmts()".
 *  01-Dec-89   ALEX    Added routines "laser_fast_clear_stmts()", "laser_fast_
 *                      meas_stmts()", "laser_fast_read_stmts()", "put_result_
 *                      into()", "fast_meas_read()" and included tm_data_types.h
 *  15-Nov-89   ALEX    Added a WORD (0 or 1) in the beggining of the action
 *                      packet depending on 'vel' in (1) in "las_set_beam_opt()"
 *  31-Oct-89   ALEX    Introduced "laser_disable_stmts()".
 *  24-Oct-89   ALEX    Introduced "laser_enable_stmts()", "laser_gate_stmts()"
 *                      and added code in "laser_clear_stmts()", "laser_read_
 *                      stmts()", "laser_set_stmts()" to parse new statements.
 *  16-Oct-89   ALEX    Altered code to parse x and y vel coordinates in
 *                      "las_set_beam_opt()" and added code in laser_read_stmts
 *                      to parse "read laser alarms into <wexpr>".
 *  27-Sep-89   ALEX    Created original containing the following routines:
 *     to               "laser_clear_stmts()", "laser_move_stmts()",
 *  04-Oct-89           "laser_pulse_stmts()", "laser_read_stmts()",
 *                      "laser_set_stmts()", "laser_stop_stmts()",
 *                      "bite_clk_qrate_opt ()", "floats_at_opt()",
 *                      "suppr_event_opt()", "trim_to_by_at_opt()",
 *                      "las_set_beam_from()" and "las_set_beam_opt()".
 *
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/laser_opcodes.h"
#include "include/tm_data_types.h"
#include "include/tsc_subs.h"
#include "include/pm_opcodes.h" 
#include "include/pm_defs.h"
#include "include/tm_bidir.h"
#include "include/dp_subs.h"
#include "include/statement.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/streq.h"
#include "include/t_stmts_util.h"
#include "include/heap.h"
#include "include/expr.h"
#include "include/globals.h"

#include "include/laser_stmts.h"


/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */
                                               

/*-h-   PRIVATE VOID send_pm_clk_packet()
 *
 *      build, and send an action packet to the PACEMAKER to drive, or release
 *      the pm clk lines specified in a connect / disconnect statement
 *
 */

PRIVATE VOID send_pm_clk_packet(STMT *pm_stmt, E_LIST *pm_el, LCOUNT opcode,
                                LCOUNT op_sys, WORD tm_r, WORD sys_r, WORD src_r)
    {
    FP_LIST *pm_fp;

    pm_el->size = PM_MAX_BIDIR_LINES;

    /* 1st, set up a STMT for the PM action packet */
    pm_stmt->cont = new_stmt();
    pm_stmt->cont->s_type = AP_WRITE;
    pm_stmt->cont->typ.write_ap.w_ap_flags = 0;
    pm_stmt->cont->typ.write_ap.device = TM_PACEMAKER;

    tsc_fill_and_append_int_el(&pm_el, ST_WORD, BIDIR_RULE(tm_r, sys_r, src_r));
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, TM_LASER);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, op_sys);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL),
        pm_fp, fp_end);
    
    }

/*-h-	EXPORT VOID	laser_clear_stmts (s) ......................................
 *	
 *	STMT	*s;
 *
 *  NOTE: For (2) LASER_CLOCKS_SET_SIZE is defined as 8 in "laser_opcodes.h".
 *
 *  SYNTAX :
 *  1.  "clear laser trim limits [ at event <wexpr> ]"
 *  2.  "clear laser clocks <setexpr (8)> at event <wexpr>"
 *  3.  "clear laser synch[ronous] trim [ at event <wexpr> ]"
 *..............................................................................
 */

EXPORT VOID laser_clear_stmts (STMT	*s)
	{   

    E_LIST  *el_clear;
    E_LIST  *el_tmp;
	FP_LIST	*fp_clear;

    el_clear = el_tmp = (E_LIST *)NULL;
    fp_clear = (FP_LIST *)NULL;

    if (found_id ("trim"))
        {
        need_id ("limits");

        if (found (K_AT))
            {
            need_id ("event");
            el_clear = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_clear = tsc_fill_int_el (ST_WORD, 0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

        tsc_build_and_append_fp (&fp_clear, LAS_CLEAR_LIMITS, el_clear);
        }
    else if (found_id ("clocks"))
        {
        el_tmp = dp_parse_set (LASER_CLOCKS_SET_SIZE);
        need (K_AT);
        need_id ("event");
        el_clear = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_append_el (&el_clear, el_tmp);
        tsc_build_and_append_fp (&fp_clear, LAS_CLR_CLOCKS, el_clear);
        }
    else if (found_id ("synch") || found_id ("synchronous"))
        {
        need_id ("trim");

        if (found (K_AT))
            {
            need_id ("event");
            el_clear = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_clear = tsc_fill_int_el (ST_WORD, 0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

        tsc_build_and_append_fp (&fp_clear, LAS_CLR_SYNC_TRIM, el_clear);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'trim', 'clocks' or 'synch[ronous]");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_clear, fp_end);
	}



/*-h-	EXPORT VOID	laser_disable_stmts (s) ....................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "disable laser limit crossing"
 *  2.  "disable laser [remote] output on pm line[s] [1..4]"
 *..............................................................................
 */

EXPORT VOID laser_disable_stmts (STMT *s)
	{   
    E_LIST  *el_disable;
	FP_LIST	*fp_disable;
    E_LIST  *el;
    E_LIST  *el_pm;
    TEXT     id[MAX_FNAME];
    WORD     pm_sys;

    el_disable = el_pm = el = (E_LIST *)NULL;
    fp_disable = (FP_LIST *)NULL;
    pm_sys = 0;

    el_disable = tsc_fill_int_el (ST_WORD, LASER_DISABLE);

    if (found_id ("limit"))
        {
        need_id ("crossing");
        tsc_fill_and_append_int_el (&el_disable, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_disable, ST_WORD, 0);

        tsc_build_and_append_fp (&fp_disable, LAS_LIMIT_XING, el_disable);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_disable, fp_end);
        }
    else if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "remote")) ) ||
              ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "output")) )    )
        {
        if (found_id ("remote"))
            {
            tsc_fill_and_append_int_el (&el_disable, ST_WORD, REMOTE_PM_OUTPUT);
            pm_sys = LASER_REMOTE_OUTPUT;
            }
        else
            {
            tsc_fill_and_append_int_el (&el_disable, ST_WORD, 0);
            pm_sys = LASER_NORMAL_OUTPUT;
            }

        if (found_id ("output"))
            {
            if (found_id ("on"))
                {
                if (found_id ("pm") || found_id ("PM"))
                    {
                    if (found_id ("line") || found_id ("lines"))
                        {
                        el = get_elist(set_word_typ);
                        el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
                        if ( el->expr->typ.base_typ == ST_SET )
                            {
                            el_pm->expr  = el->expr;
                            el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                            el_pm->flags = el->flags;
                            }
                        else if ( el->expr->typ.base_typ == ST_WORD )
                            {
                            el_pm->expr  = convert_int_to_set( el->expr );
                            el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                            el->expr     = el_pm->expr;
                            el->flags    = el_pm->flags;
                            }
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                     "word or set expression required");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line' or 'lines'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'pm' or 'PM'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'output'");

        /* send an action packet to the TC base Pacemaker Driver */
        send_pm_clk_packet (s, el_pm, PM_BIDIR_RELEASE, pm_sys,
                            BIDIR_NO_DISCONN, BIDIR_REPL_CUR, BIDIR_NO_DISCONN);

        /* send an action packet to the TC based Laser Driver */
        tsc_append_el (&el_disable, el);
        tsc_build_and_append_fp (&fp_disable, LAS_PM_OUTPUT, el_disable);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_disable, fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'limit' or '[remote] output'");
    }



/*-h-	EXPORT VOID	laser_enable_stmts (s) .....................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "enable laser limit crossing [1/2] [on neg/pos step]"
 *  2.  "enable laser [remote] output on pm line[s] [1..4]"
 *..............................................................................
 */

EXPORT VOID laser_enable_stmts (STMT *s)
	{   
    E_LIST  *el_enable;
    E_LIST  *el_tmp;
	FP_LIST	*fp_enable;
    E_LIST  *el;
    E_LIST  *el_pm;
    TEXT     id[MAX_FNAME];
    WORD     pm_sys;

    el_enable = el_tmp = el_pm = el = (E_LIST *)NULL;
    fp_enable = (FP_LIST *)NULL;
    pm_sys = 0;

    el_enable = tsc_fill_int_el (ST_WORD, LASER_ENABLE);

    if (found_id ("limit"))
        {
        need_id ("crossing");

        if (found_id ("on"))
            {
            /* Default is "0"
             */
            tsc_fill_and_append_int_el (&el_enable, ST_WORD, 0);

            if (found_id ("pos"))
                tsc_fill_and_append_int_el (&el_enable, ST_WORD, POS_STEP);
            else if (found_id ("neg"))
                tsc_fill_and_append_int_el (&el_enable, ST_WORD, NEG_STEP);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'pos' or 'neg'");

            need (K_STEP);
            }

        else if (!found (L_EOL))
            {
            el_tmp = tsc_get_el (int_typ, DEFAULT_TC);

            if (el_tmp->expr->value.vals.val == 1)
                tsc_fill_and_append_int_el (&el_enable, ST_WORD, 1);
            else if (el_tmp->expr->value.vals.val == 2)
                tsc_fill_and_append_int_el (&el_enable, ST_WORD, 2);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'1' or '2'");

            if (found_id ("on"))
                {
                if (found_id ("pos"))
                    tsc_fill_and_append_int_el (&el_enable, ST_WORD, POS_STEP);
                else if (found_id ("neg"))
                    tsc_fill_and_append_int_el (&el_enable, ST_WORD, NEG_STEP);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                             "'pos' or 'neg'");

                need (K_STEP);
                }

            else if (found (L_EOL))
                /* Default is "0"
                 */
                tsc_fill_and_append_int_el (&el_enable, ST_WORD, 0);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'on' or 'end of line'");
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'1', '2' or 'on'");

        tsc_build_and_append_fp (&fp_enable, LAS_LIMIT_XING, el_enable);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_enable, fp_end);
        }
    else if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "remote")) ) ||
              ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "output")) )    )
        {
        if (found_id ("remote"))
            {
            tsc_fill_and_append_int_el (&el_enable, ST_WORD, REMOTE_PM_OUTPUT);
            pm_sys = LASER_REMOTE_OUTPUT;
            }
        else
            {
            tsc_fill_and_append_int_el (&el_enable, ST_WORD, 0);
            pm_sys = LASER_NORMAL_OUTPUT;
            }

        if (found_id ("output"))
            {
            if (found_id ("on"))
                {
                if (found_id ("pm") || found_id ("PM"))
                    {
                    if (found_id ("line") || found_id ("lines"))
                        {
                        el = get_elist(set_word_typ);
                        el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
                        if ( el->expr->typ.base_typ == ST_SET )
                            {
                            el_pm->expr  = el->expr;
                            el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                            el_pm->flags = el->flags;
                            }
                        else if ( el->expr->typ.base_typ == ST_WORD )
                            {
                            el_pm->expr  = convert_int_to_set( el->expr );
                            el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                            el->expr     = el_pm->expr;
                            el->flags    = el_pm->flags;
                            }
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                     "word or set expression required");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line' or 'lines'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'pm' or 'PM'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'output'");

        /* send an action packet to the Pacemaker */
        send_pm_clk_packet (s, el_pm, PM_BIDIR_DRIVE, pm_sys,
                            BIDIR_NO_DISCONN, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);

        /* send an action packet to the TC based Laser Driver */
        tsc_append_el (&el_enable, el);
        tsc_build_and_append_fp (&fp_enable, LAS_PM_OUTPUT, el_enable);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_enable, fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'limit' or '[remote] output'");
    }



/*-h-	EXPORT VOID	laser_fast_clear_stmts (s) .................................
 *
 *	STMT	*s;
 *
 *  NOTE: ALREADY PARSED "CLEAR"
 *
 *  SYNTAX :
 *  1.  "clear fast ap[1/2/3/4/5/6/7/8/9/10/11/12/13/14/15/16]/dps[1/2]/ms/tmu measure"
 *..............................................................................
 */

EXPORT VOID laser_fast_clear_stmts (STMT *s)
	{   
    E_LIST  *el_clear;
    E_LIST  *el_tmp;
	FP_LIST	*fp_clear;
    WORD     count   = 0;
    WORD     i       = 0;
    WORD     mask    = 0;
    WORD     option  = 0;
    WORD     opt_cnt = 0;
    TEXT    *err_msg;
    TEXT     txt_buf[MAX_PNAME];

    el_clear = el_tmp = (E_LIST *)NULL;
    fp_clear = (FP_LIST *)NULL;

    need_id ("fast");

    do
        {
        if (option == DEV_OPT_MASK)
            p_error (ALL_OPTIONS, "clear fast <device_names> measure");

        if (found_id ("ap1"))
            {
            if (option & DEV_AP_1)
                p_error (MULT_OPTION, "ap1");

            option |= DEV_AP_1;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_1);
            }

        else if (found_id ("ap2"))
            {
            if (option & DEV_AP_2)
                p_error (MULT_OPTION, "ap2");

            option |= DEV_AP_2;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_2);
            }

        else if (found_id ("ap3"))
            {
            if (option & DEV_AP_3)
                p_error (MULT_OPTION, "ap3");

            option |= DEV_AP_3;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_3);
            }

        else if (found_id ("ap4"))
            {
            if (option & DEV_AP_4)
                p_error (MULT_OPTION, "ap4");

            option |= DEV_AP_4;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_4);
            }

        else if (found_id ("ap5"))
            {
            if (option & DEV_AP_5)
                p_error (MULT_OPTION, "ap5");

            option |= DEV_AP_5;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_5);
            } 

        else if (found_id ("ap6"))
            {
            if (option & DEV_AP_6)
                p_error (MULT_OPTION, "ap6");

            option |= DEV_AP_6;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_6);
            } 

        else if (found_id ("ap7"))
            {
            if (option & DEV_AP_7)
                p_error (MULT_OPTION, "ap7");

            option |= DEV_AP_7;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_7);
            }

        else if (found_id ("ap8"))
            {
            if (option & DEV_AP_8)
                p_error (MULT_OPTION, "ap8");

            option |= DEV_AP_8;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_8);
            } 

        else if (found_id ("ap9"))
            {
            if (option & DEV_AP_9)
                p_error (MULT_OPTION, "ap9");

            option |= DEV_AP_9;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_9);
            }
 
        else if (found_id ("ap10"))
            {
            if (option & DEV_AP_10)
                p_error (MULT_OPTION, "ap10");

            option |= DEV_AP_10;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_10);
            }

        else if (found_id ("ap11"))
            {
            if (option & DEV_AP_11)
                p_error (MULT_OPTION, "ap11");

            option |= DEV_AP_11;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_11);
            }
 
        else if (found_id ("ap12"))
            {
            if (option & DEV_AP_12)
                p_error (MULT_OPTION, "ap12");

            option |= DEV_AP_12;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_12);
            }


        else if (found_id ("dps1"))
            {
            if (option & DEV_DPS_1)
                p_error (MULT_OPTION, "dps1");

            option |= DEV_DPS_1;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_DPS_1);
            }
 
        else if (found_id ("dps2"))
            {
            if (option & DEV_DPS_2)
                p_error (MULT_OPTION, "dps2");

            option |= DEV_DPS_2;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_DPS_2);
            }

        else if (found_id ("ms"))
            {
            if (option & DEV_MS)
                p_error (MULT_OPTION, "ms");

            option |= DEV_MS;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_MS);
            }

        else if (found_id ("tmu"))
            {
            if (option & DEV_TMU)
                p_error (MULT_OPTION, "tmu");

            option |= DEV_TMU;
            opt_cnt++;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_TMU);
            }

        else
            {
            txt_buf[0] = (TEXT)0;
            err_msg    = txt_buf;

            for (i = 0, mask = 1; i < DEV_OPT_NUM; i++, mask <<= 1)
                {
                if ((option & mask) == 0)
                    {
                    switch (mask)
                        {
                        case DEV_AP_1:
                            strcat (err_msg, "'ap1'");
                            count++;
                            break;

                        case DEV_AP_2:
                            strcat (err_msg, "'ap2'");
                            count++;
                            break;

                        case DEV_AP_3:
                            strcat (err_msg, "'ap3'");
                            count++;
                            break;

                        case DEV_AP_4:
                            strcat (err_msg, "'ap4'");
                            count++;
                            break; 

                        case DEV_AP_5:
                            strcat (err_msg, "'ap5'");
                            count++;
                            break;
 
                        case DEV_AP_6:
                            strcat (err_msg, "'ap6'");
                            count++;
                            break; 

                        case DEV_AP_7:
                            strcat (err_msg, "'ap7'");
                            count++;
                            break;

                        case DEV_AP_8:
                            strcat (err_msg, "'ap8'");
                            count++;
                            break;

                        case DEV_AP_9:
                            strcat (err_msg, "'ap9'");
                            count++;
                            break;

                        case DEV_AP_10:
                            strcat (err_msg, "'ap10'");
                            count++;
                            break;

                        case DEV_AP_11:
                            strcat (err_msg, "'ap11'");
                            count++;
                            break;

                        case DEV_AP_12:
                            strcat (err_msg, "'ap12'");
                            count++;
                            break;

                        case DEV_DPS_1:
                            strcat (err_msg, "'dps1'");
                            count++;
                            break;
 
                       case DEV_DPS_2:
                            strcat (err_msg, "'dps2'");
                            count++;
                            break;

                        case DEV_MS:
                            strcat (err_msg, "'ms'");
                            count++;
                            break;

                        case DEV_TMU:
                            strcat (err_msg, "'tmu'");
                            count++;
                            break;
                        }               /* End of "switch" */

                    if (count == (DEV_OPT_NUM - opt_cnt))
                        i = DEV_OPT_NUM;
                    else if (count == (DEV_OPT_NUM - opt_cnt - 1))
                        strcat (err_msg, ", or ");
                    else
                        strcat (err_msg, ", ");
                    }   /* End "if ((option & mask) == 0)" */
                }       /* End "for" loop */

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }           /* End last "else" */

        } while (found (O_COMMA));

    need (K_MEASURE);
    el_clear = tsc_fill_int_el (ST_WORD, opt_cnt);
    tsc_append_el (&el_clear, el_tmp);
    tsc_build_and_append_fp (&fp_clear, LAS_CLR_FAST_MODE, el_clear);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_clear, fp_end);
	}



/*-h-	EXPORT VOID	laser_fast_meas_stmts (s) ..................................
 *	
 *	STMT	*s;
 *
 *  NOTE: ALREADY PARSED "MEASURE"
 *
 *  SYNTAX :
 *  1.  "measure fast { ap[1/2/3/4/5/6/7/8/9/10/11/12]/dps[1/2]/ms/tmu into <wexpr>/
 *                     <fexpr>/<warray>/<farray> } [, {}] [with timeout <fexpr>]"
 *..............................................................................
 */

EXPORT VOID laser_fast_meas_stmts (STMT *s)
	{   

    E_LIST  *el_meas;
	FP_LIST	*fp_meas;

    el_meas = (E_LIST *)NULL;
    fp_meas = (FP_LIST *)NULL;

    el_meas = fast_meas_read (s);
    tsc_build_and_append_fp (&fp_meas, LAS_FAST_MEASURE, el_meas);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_meas, fp_end);
	}



/*-h-	EXPORT VOID	laser_fast_read_stmts (s) ..................................
 *	
 *	STMT	*s;
 *
 *  NOTE: ALREADY PARSED "READ"
 *
 *  SYNTAX :
 *  1.  "read fast { ap[1/2/3/4/5/6/7/8/9/10/11/12]/dps[1/2]/ms/tmu into <wexpr>/
 *                    <fexpr>/<warray>/<farray> } [, {}] [with timeout <fexpr>]"
 *..............................................................................
 */

EXPORT VOID laser_fast_read_stmts (STMT *s)
	{   

    E_LIST  *el_read;
	FP_LIST	*fp_read;

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    el_read = fast_meas_read (s);
    tsc_build_and_append_fp (&fp_read, LAS_FAST_READ, el_read);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
	}



/*-h-	EXPORT VOID	laser_gate_stmts (s, g_state) ..............................
 *	
 *	STMT	*s;
 *  WORD     g_state;
 *
 *  NOTE: ALREADY PARSED "GATE LASER ON/OFF" and g_state is 1 if ON, 0 if OFF.
 *
 *  SYNTAX :
 *  1.  "gate laser on ([q rate <fexpr>] [external/internal clock])/(cw mode)
 *                             [with/without suppression] [at event <wexpr>]"
 *  2.  "gate laser off"
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  12-Dec-89   ALEX    Changed value from 0 to 2 in the action packet when
 *                      parsing "[external clock]".
 *..............................................................................
 */

EXPORT VOID laser_gate_stmts (STMT *s, WORD g_state)
	{   

    TEXT     id[MAX_FNAME];
    E_LIST  *el_gate;
    E_LIST  *el_tmp;
	FP_LIST	*fp_gate;

    el_gate = el_tmp = (E_LIST *)NULL;
    fp_gate = (FP_LIST *)NULL;

    if (g_state)    /* i.e. gate laser on */
        {
        el_tmp = tsc_fill_int_el (ST_WORD, g_state);

        if (found_id ("q"))
            {
            need_id ("rate");
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, AT_Q_RATE);
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);

            if (found_id ("external"))
                {
                need (K_CLOCK);
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, 2);
                }
            else if (found_id ("internal"))
                {
                need (K_CLOCK);
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, YES);
                }
            else if ( (next_tok () == K_AT) ||
                      ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "with")) ) ||
                      ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "without")) ) ||
                      (found (L_EOL)) )
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, NO);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'external', 'internal', 'at', 'with', 'without', or 'end of line'");
            }

        else if (found_id ("external"))
            {
            need (K_CLOCK);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, AT_Q_RATE);
            tsc_fill_and_append_flt_el (&el_tmp, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, 2);
            }

        else if (found_id ("internal"))
            {
            need (K_CLOCK);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, AT_Q_RATE);
            tsc_fill_and_append_flt_el (&el_tmp, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, YES);
            }

        else if (found_id ("cw"))
            {
            need (K_MODE);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, IN_CW);
            tsc_fill_and_append_flt_el (&el_tmp, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, NO);
            }

        else  /* Gate laser on the standard way or last programed way */
            {
            el_gate = tsc_fill_int_el (ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_gate, ST_WORD, g_state);
            tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
            tsc_fill_and_append_flt_el (&el_gate, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
            tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
            }
        }

    else            /* i.e. gate laser off */
        {
        el_gate = tsc_fill_int_el (ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_gate, ST_WORD, g_state);
        tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
        tsc_fill_and_append_flt_el (&el_gate, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
        tsc_fill_and_append_int_el (&el_gate, ST_WORD, NO);
        }

    tsc_build_and_append_fp (&fp_gate, LAS_GATE, el_gate);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_gate, fp_end);
    }

/*-h-	EXPORT VOID	laser_load_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "load laser state <wexpr>"
 *..............................................................................
 */

EXPORT VOID laser_load_stmts (STMT *s)
	{   
    E_LIST      *el;
    FP_LIST     *fp;

    if (found_id ("state"))
        {
        el = get_elist (word_typ);
        tsc_fill_and_append_int_el (&el, ST_WORD, 0);
        fp = fill_fp (TM_RESTORE_STATE, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'state'");
        }
    return;
    }

/*-h-	EXPORT VOID	laser_move_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "move laser beam to/by rect coords <fexpr> <fexpr> [ at event <wexpr> ]"
 *  2.  "move laser beam at angle <fexpr> of length [at event <wexpr> ]"
 *  3.  "move laser wafer to trim/ink | die coords <shexpr> <shexpr> | ...
 *                                    | die point <sharray (2)>      |
 *                                                  ... [ at event <wexpr> ]"
 *..............................................................................
 */

EXPORT VOID laser_move_stmts (STMT *s)
	{   
    E_LIST  *el_move;
    E_LIST  *el_tmp;
    E_LIST  *el_array;
	FP_LIST	*fp_move;
    BOOL galvo_stage_found;

    el_move = el_tmp = el_array = (E_LIST *)NULL;
    fp_move = (FP_LIST *)NULL;

    galvo_stage_found = FALSE;

    if (found_id ("beam"))
        {
        if (found (K_AT))
            {
            need_id ("angle");
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);

            if (found (K_OF))
                {
                need_id ("length");
                tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'of'");

            if (found (K_AT))
                {
                need_id ("event");
                el_move = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_move = tsc_fill_int_el (ST_WORD, 0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

            el_move->next = el_tmp;
            tsc_build_and_append_fp (&fp_move, LAS_ANGLE_MOVE, el_move);
            }
        else
            {
            if (found (K_TO))
                el_tmp = tsc_fill_int_el (ST_WORD, LAS_TO_OPT);
            else if (found (K_BY))
                el_tmp = tsc_fill_int_el (ST_WORD, LAS_BY_OPT);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to' or 'by'");

            need_id ("rect");
            need_id ("coords");
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);

            if (found (K_AT))
                {
                need_id ("event");
                el_move = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_move = tsc_fill_int_el (ST_WORD, 0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

            el_move->next = el_tmp;
            tsc_build_and_append_fp (&fp_move, LAS_MOVE_BEAM, el_move);
            }
        }
    else if (found_id ("wafer"))
        {
        if (found (K_TO))
            {
            if (found_id ("trim"))
                {
                el_tmp = tsc_fill_int_el (ST_WORD, MV_WAFER_TRIM_OPT);
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, 0);
                }
            else if (found_id ("ink"))
                {
                el_tmp = tsc_fill_int_el (ST_WORD, MV_WAFER_INK_OPT);
                tsc_get_and_append_el (&el_tmp, word_typ, DEFAULT_TC);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'trim' or 'ink'");

            
            if (found_id ("die"))
                {
                if (found_id ("coords"))
                    {
                    tsc_fill_and_append_int_el (&el_tmp, ST_WORD, VALID_OPT_FIELD);
                    tsc_get_and_append_el (&el_tmp, short_typ, DEFAULT_TC);
                    tsc_get_and_append_el (&el_tmp, short_typ, DEFAULT_TC);

                    /* el_array already initialized to NULL, no need to do it again */
                    }
                else if (found_id ("point"))
                    {
                    tsc_fill_and_append_int_el (&el_tmp, ST_WORD, VALID_ARRAY_FIELD);

                    /***************************************************************
                     *    Array pointer is passed to TC based driver in AP.        *
                     ***************************************************************/

                    el_array = tsc_get_el (short_array_typ, DEFAULT_TC);
                    el_array->flags = VD_DATA;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                             "'coords', or 'point'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'die'");

            if (found (K_AT))
                {
                need_id ("event");
                el_move = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_move = tsc_fill_int_el (ST_WORD, 0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

            tsc_append_el (&el_tmp, el_array);
            tsc_append_el (&el_move, el_tmp);
            tsc_build_and_append_fp (&fp_move, LAS_MOVE_WAFER, el_move);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to'");
        }
    else if (found_id ("galvos"))
        {
        galvo_stage_found = TRUE;
        el_tmp = tsc_fill_int_el (ST_WORD, GALVO_OPT);
        }
    else if (found_id ("stage"))
        {
        galvo_stage_found = TRUE;
        el_tmp = tsc_fill_int_el (ST_WORD, STAGE_OPT);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'beam', 'wafer', 'galvos' or 'stage'");

    if ( galvo_stage_found )
        {
        if (found (K_TO))
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, LAS_TO_OPT);
        else if (found (K_BY))
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, LAS_BY_OPT);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to' or 'by'");

        if (found_id ("rect"))
            {
            need_id ("coords");
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, VALID_OPT_FIELD);
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_tmp, float_typ, DEFAULT_TC);

            /* el_array already initialized to NULL, no need to do it again */
            }
        else if (found_id ("point"))
            {     
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, VALID_ARRAY_FIELD);

            /***************************************************************
             *    Array pointer is passed to TC based driver in AP.        *
             ***************************************************************/

            el_array = tsc_get_el (flt_array_typ, DEFAULT_TC);
            el_array->flags = VD_DATA;

            /* 2 dim array so reserve space in the action packet for a second float */
            tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'rect coords', or 'point'");

        if (found (K_AT))
            {
            need_id ("event");
            el_move = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_move = tsc_fill_int_el (ST_WORD, 0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

        tsc_append_el (&el_tmp, el_array);
        tsc_append_el (&el_move, el_tmp);
        tsc_build_and_append_fp (&fp_move, LAS_MOVE_BEAM_LX100, el_move);
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_move, fp_end);
	}


/*-h-	EXPORT VOID	laser_prepare_stmts (s) ....................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *
 *  1.  "prepare laser for [high speed] synch[ronous] trim [ at event <wexpr> ]"
 *..............................................................................
 */

EXPORT VOID laser_prepare_stmts (STMT   	*s)
	{   
    E_LIST  *el_prepare;
    E_LIST  *el_tmp;
	FP_LIST	*fp_prepare;
    BOOL     high_speed_opt;
    TEXT     id[MAX_FNAME];

    el_prepare = el_tmp = (E_LIST *)NULL;
    fp_prepare = (FP_LIST *)NULL;

    if (found (K_FOR))
        {
        if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "hi")) ) ||
             ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "high")) )  )
            {
            if (found_id ("hi") || found_id("high") )
                {
                if (found_id ("speed"))
                    high_speed_opt = TRUE;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'speed'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'hi[gh]'");
            }
        else
            high_speed_opt = FALSE;

        if (found_id ("synch") || found_id ("synchronous"))
            {
            need_id ("trim");

            if (found (K_AT))
                {
                need_id ("event");
                el_prepare = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_prepare = tsc_fill_int_el (ST_WORD, 0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");

            if (high_speed_opt)
                el_tmp = tsc_fill_int_el (ST_WORD, FAST_SYNC_TRIM);
            else
                el_tmp = tsc_fill_int_el (ST_WORD, NORMAL_SYNC_TRIM);

            tsc_append_el (&el_prepare, el_tmp);
            tsc_build_and_append_fp (&fp_prepare, LAS_SET_SYNC_TRIM, el_prepare);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'[high speed] synch[ronous]'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'for'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_prepare, fp_end);
	}


/*-h-	EXPORT VOID	laser_pulse_stmts (s) ......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "pulse laser [(internal)/(external) clock] [at event <wexpr>]"
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  12-Dec-89   ALEX    Changed value from 0 to 2 in the action packet when
 *                      parsing "[external clock]" and altered code to
 *                      accommodate new syntax.
 *..............................................................................
 */

EXPORT VOID laser_pulse_stmts (STMT	*s)
	{   
    E_LIST  *el_pulse;
    E_LIST  *el_tmp;
	FP_LIST	*fp_pulse;

    el_pulse = el_tmp = (E_LIST *)NULL;
    fp_pulse = (FP_LIST *)NULL;

    if (found_id ("external"))
        {
        need (K_CLOCK);
        el_tmp = tsc_fill_int_el (ST_WORD, 2);

        if (found (K_AT))
            {
            need_id ("event");
            tsc_get_and_append_el (&el_pulse, word_typ, DEFAULT_TC);
            tsc_append_el (&el_pulse, el_tmp);
            }
        else if (found (L_EOL))
            {
            el_pulse = tsc_fill_int_el (ST_WORD, NO);
            tsc_append_el (&el_pulse, el_tmp);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'at', or 'end of line'");
        } /* END (if "external") */

    else if (found_id ("internal"))
        {
        need (K_CLOCK);
        el_tmp = tsc_fill_int_el (ST_WORD, YES);

        if (found (K_AT))
            {
            need_id ("event");
            tsc_get_and_append_el (&el_pulse, word_typ, DEFAULT_TC);
            tsc_append_el (&el_pulse, el_tmp);
            }
        else if (found (L_EOL))
            {
            el_pulse = tsc_fill_int_el (ST_WORD, NO);
            tsc_append_el (&el_pulse, el_tmp);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'at', or 'end of line'");
        } /* END (if "internal") */

    else if (found (K_AT))
        {
        need_id ("event");
        tsc_get_and_append_el (&el_pulse, word_typ, DEFAULT_TC);
        tsc_fill_and_append_int_el (&el_pulse, ST_WORD, NO);
        }

    else if (found (L_EOL))
        {
        el_pulse = tsc_fill_int_el (ST_WORD, NO);
        tsc_fill_and_append_int_el (&el_pulse, ST_WORD, NO);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'external', 'internal', 'at', or 'end of line'");

    fp_pulse = tsc_build_fp (LAS_PULSE, el_pulse);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_pulse, fp_end);
	}



/*-h-	EXPORT VOID	laser_read_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "read laser (device)/(beam) position into <farray (2)>"
 *  2.  "read laser offset into <farray (3)>"
 *  3.  "read laser (beam)/(trim)/(handler)/(manual controls) status into
 *       <wexpr>"
 *  4.  "read laser alarms into <wexpr>"
 *  5.  "read laser adr <lwexpr> into <wexpr>"
 *  6.  "read laser trackball into <short_array (2)>"
 *  7.  "read laser energy into <fvar>"
 *  8a. "read laser galvo position into <farray (2)>"
 *  9a. "read laser stage position into <farray (2)>"
 * 10.  "read laser wafer position into <sharray (2)>"
 *  8b. "read laser galvo limits into <farray (4)>"
 *  9b. "read laser stage limits into <farray (4)>"
 * 10.  "read laser wafer position into <sharray (2)>"
 * 11.  "read laser probe parameters into <farray (8)>"
 * 12.  "read laser focus scan plot data into <farray (76)>"
 * 13.  "read laser align[ment] scan (x)/(y)/(theta) plot data into <farray (8005)>"
 *
 *  REVISION HISTORY:
 *  21-Dec-89   ALEX    Added statement 6.
 *  24-Jun-91   DRE     Added statement 7.
 *  25-Jun-91   DRE     Added statement 8.
 *  25-Jun-91   DRE     Added statement 9.
 *   2-Jul-91   DRE     Added statement 10.
 *   6-Aug-91   DRE     Added statement 11.
 *  16-Aug-91   DRE     Added statement 12.
 *..............................................................................
 */

EXPORT VOID laser_read_stmts (STMT *s)
	{   
    E_LIST  *el_read;
	FP_LIST	*fp_read;
    LVAL     lval_read;
    WORD     option = 0;

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    if (found_id ("device"))
        {
        need_id ("position");
        option = READ_POSITION_OPT;
        el_read = tsc_fill_int_el (ST_WORD, LAS_DEV_OPT);
        fp_read = tsc_build_fp (LAS_READ_POS, el_read);
        }
    else if (found_id ("trackball"))
        {
        option = READ_TRACKBALL_OPT;
        el_read = tsc_fill_int_el (ST_WORD, LAS_TRACK_OPT);
        fp_read = tsc_build_fp (LAS_READ_POS, el_read);
        }
    else if (found_id ("beam"))
        {
        if (found_id ("position"))
            {
            option = READ_POSITION_OPT;
            el_read = tsc_fill_int_el (ST_WORD, LAS_BEAM_OPT);
            fp_read = tsc_build_fp (LAS_READ_POS, el_read);
            }
        else if (found_id ("status"))
            {
            option = READ_STATUS_OPT;
            el_read = tsc_fill_int_el (ST_WORD, LAS_BEAM_ST);
            fp_read = tsc_build_fp (LAS_READ_STAT, el_read);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'position', or 'status'");
        }
    else if (found_id ("offset"))
        {
        option = READ_OFFSET_OPT;
        fp_read = tsc_build_fp (LAS_READ_OFFSET, el_read);
        }
    else if (found_id ("trim"))
        {
        need_id ("status");
        option = READ_STATUS_OPT;
        el_read = tsc_fill_int_el (ST_WORD, LAS_TRIM_ST);
        fp_read = tsc_build_fp (LAS_READ_STAT, el_read);
        }
    else if (found_id ("handler"))
        {
        need_id ("status");
        option = READ_STATUS_OPT;
        el_read = tsc_fill_int_el (ST_WORD, LAS_HAND_ST);
        fp_read = tsc_build_fp (LAS_READ_STAT, el_read);
        }
    else if (found_id ("manual"))
        {
        need_id ("controls");
        need_id ("status");
        option = READ_STATUS_OPT;
        el_read = tsc_fill_int_el (ST_WORD, LAS_MANL_ST);
        fp_read = tsc_build_fp (LAS_READ_STAT, el_read);
        }
    else if (found_id ("alarms"))
        {
        fp_read = tsc_build_fp (LAS_READ_ALARMS, (E_LIST *)NULL);
        option = READ_ALARMS_OPT;
        }
    else if (found_id ("adr"))
        {
        el_read = tsc_get_el (lword_typ, DEFAULT_TC);
        fp_read = tsc_build_fp (LAS_READ_ADR, el_read);
        option = READ_ADDRESS_OPT;
        }
    else if (found_id ("energy"))
        {
        option = READ_ENERGY_OPT;
        fp_read = tsc_build_fp (LAS_READ_ENERGY, el_read);
        }
    else if (found_id ("galvo"))
        {
        if (found_id ("position"))
            {
            option = READ_POSITION_OPT;
            el_read = tsc_fill_int_el (ST_WORD, GALVO_OPT);
            fp_read = tsc_build_fp (LAS_READ_POS_LX100, el_read);
            }
        else if (found_id ("limits"))
            {
            option = READ_LIMITS_OPT;
            fp_read = tsc_build_fp (LAS_READ_GALVO_LIMS, el_read);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'position' or 'limits'");
        }
    else if (found_id ("stage"))
        {
        if (found_id ("position"))
            {
            option = READ_POSITION_OPT;
            el_read = tsc_fill_int_el (ST_WORD, STAGE_OPT);
            fp_read = tsc_build_fp (LAS_READ_POS_LX100, el_read);
            }
        else if (found_id ("limits"))
            {
            option = READ_LIMITS_OPT;
            fp_read = tsc_build_fp (LAS_READ_STAGE_LIMS, el_read);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'position' or 'limits'");
        }
    else if (found_id ("wafer"))
        {
        need_id ("position");
        option = READ_WAFER_OPT;
        fp_read = tsc_build_fp (LAS_READ_WAFER, el_read);
        }
    else if (found_id ("probe"))
        {
        need_id ("parameters");
        option = READ_PROBE_PARAM_OPT;
        fp_read = tsc_build_fp (LAS_RD_PROBE_PARAM, el_read);
        }
    else if (found_id ("focus"))
        {
        need_id ("scan");
        need_id ("plot");
        need_id ("data");
        option = READ_FOCUS_DATA_OPT;
        fp_read = tsc_build_fp (LAS_RD_FOCUS_DATA, el_read);
        }
    else if (found_id ("align") || found_id ("alignment"))
        {
        need_id ("scan");
        if (found_id ("x_1") || found_id ("X_1"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_1_ALIGN_DATA);
        else if (found_id ("x_2") || found_id ("X_2"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_2_ALIGN_DATA);
        else if (found_id ("x_3") || found_id ("X_3"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_3_ALIGN_DATA);
        else if (found_id ("x_4") || found_id ("X_4"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_4_ALIGN_DATA);
        else if (found_id ("x_5") || found_id ("X_5"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_5_ALIGN_DATA);
        else if (found_id ("x_6") || found_id ("X_6"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_X_6_ALIGN_DATA);

        else if (found_id ("y_1") || found_id ("Y_1"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_1_ALIGN_DATA);
        else if (found_id ("y_2") || found_id ("Y_2"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_2_ALIGN_DATA);
        else if (found_id ("y_3") || found_id ("Y_3"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_3_ALIGN_DATA);
        else if (found_id ("y_4") || found_id ("Y_4"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_4_ALIGN_DATA);
        else if (found_id ("y_5") || found_id ("Y_5"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_5_ALIGN_DATA);
        else if (found_id ("y_6") || found_id ("Y_6"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_Y_6_ALIGN_DATA);

        else if (found_id ("theta_1"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_1_ALIGN_DATA);
        else if (found_id ("theta_2"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_2_ALIGN_DATA);
        else if (found_id ("theta_3"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_3_ALIGN_DATA);
        else if (found_id ("theta_4"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_4_ALIGN_DATA);
        else if (found_id ("theta_5"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_5_ALIGN_DATA);
        else if (found_id ("theta_6"))
            el_read = tsc_fill_int_el (ST_WORD, LAS_THETA_6_ALIGN_DATA);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'x_1..6', 'X_1..6', 'y_1..6', 'Y_1..6' or 'theta_1..6'");

        need_id ("plot");
        need_id ("data");
        option = READ_ALIGN_DATA_OPT;
        fp_read = tsc_build_fp (LAS_RD_ALIGN_DATA, el_read);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
        "'device', 'trackball', 'beam', 'offset', 'trim', 'handler', 'manual', 'alarms', 'adr', 'energy', 'galvo', 'stage', 'wafer', 'probe', 'focus' or 'align[ment]'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);

    /*
     * Finished building the action packet. Prepare for receiving the read-back.
     */
    need_id ("into");

    switch (option)
        {
        case READ_POSITION_OPT:
            get_lval (&flt_arr2_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            break;

        case READ_OFFSET_OPT:
            get_lval (&flt_arr3_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            break;

        case READ_STATUS_OPT:
            get_lval (&word_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            break;

        case READ_ALARMS_OPT:
            get_lval (&word_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            break;

        case READ_ADDRESS_OPT:
            get_lval (&word_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            break;

        case READ_TRACKBALL_OPT:
        case READ_WAFER_OPT:
            get_lval (&short_arr2_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            break;

        case READ_ENERGY_OPT:
            get_lval (&float_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            break;

        case READ_LIMITS_OPT:
            get_lval (&flt_arr4_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            break;

        case READ_PROBE_PARAM_OPT:
        case READ_FOCUS_DATA_OPT:
        case READ_ALIGN_DATA_OPT:
            get_lval (&flt_array_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            break;

        default:
            p_error (GENERIC,
             "Unkown 'read laser ... into ...' option; Called from 'laser_read_stmts()");
            break;
        }
	}



/*-h-	EXPORT VOID	laser_set_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  NOTE: For (2) LASER_CLOCKS_SET_SIZE is defined as 8 in "laser_opcodes.h".
 *
 *  SYNTAX :
 *  A1. "set laser beam (vel x to <fexpr> y to <fexpr>)/(to max vel)
 *                                           [settling time <fexpr>]"
 *  A2. "set laser beam offset by rect coords <fexpr> <fexpr> [rotated by <fexpr>]"
 *  A3. "set laser beam offset to rect coords <fexpr> <fexpr> [, <fexpr> <fexpr>]
 *                         [from rect coords <fexpr> <fexpr>] [, <fexpr> <fexpr>]"
 *  B1. "set laser tv illum to <fexpr>"
 *  B2. "set laser tv timeout to <fexpr>"
 *  B3. "set laser tv mag[nification] to hi/low"
 *  C1. "set laser output power to <fexpr>"
 *  C2. "set laser output [max] energy to <fexp>"
 *  D1. "set laser to trim (to rect coords <fexpr> <fexpr>)/
 *                         (by rect coords <fexpr> <fexpr>)/
 *                         (at angle <fexpr> of length <fexp>)
 *                    [ ([bite size <fexpr>] [external/internal clock]
 *                       [q rate <fexpr>]) / (cw mode) ]
 *                    [with/without suppression] [at event <wexpr>]"
 *  D2. "set laser trim limits (to rect coords <fexpr> <fexpr> [, <fexpr> <fexpr>])/
 *                             (by rect coords <fexpr> <fexpr> [, <fexpr> <fexpr>])/
 *                             (at angle theta <fexpr> [<fexpr>])
 *                                                           [at event <wexpr>]"
 *  D3. "set laser trim vel x to <fexpr> y to <fexpr> [settling time <fexpr>]"
 *  E1. "set laser start flag to (proceed button)/(foot switch)/
 *                               (soft key (one)/(two)/(three)/(four))/
 *                               (manual slide)"
 *  F1. "set laser on button to (toggle)/(time duration <fexpr>)/(single pulse)"
 *  G1. "set laser clocks <setexpr (8)> at event <wexpr>"
 *  H1. "set laser adr <lwexpr> to <wexpr>"
 *  I1. "set laser stored state size to <wexpr>"
 *  J1. "set laser debug flag on/off/(to <wexpr>)"
 *  K1. "set laser die X/Y/theta/focus target to <fexpr> <fexpr>"
 *  K2. "set laser die size to (values <fexpr> <fexpr>)/(array <farray>)"
 *  K3. "set laser die origin to lower/center/upper left/middle/right"
 *  L1. "set laser prober (die size to <fexpr> <fexrp>)/(preset die to <wexpr> <wexpr>)/
 *                        (wafer diameter to <fexpr>)/(z stage limits to <fexpr> <fexpr)/
 *                        (z overtravel <fexpr>)/(z clearance <fexpr>)/
 *                        (z stage align height to <fexpr>)
 *                        (dimension units to metric/english)/
 *                        (flat orient[ation] to 0/90/180/270) [with minor flat]"
 *  M1. "set laser align[ment] scan (length to <fexpr>)/(separation to <fexpr>)/
 *                                  (energy to <fexpr>)/(target width to <fexpr>)/
 *                                  (width delta to <fexpr>)/
 *                                  (number to <wexpr>)/(contrast to min <fexpr> max <fexpr>)/
 *                                  (gain to reflective 1/3/10 incident 1/3/10)"
 *  N1. "set laser focus scan (length to <fexpr>)/(separation to <fexpr>)/
 *                                  (energy to <fexpr>)/(target width to <fexpr>)/
 *                                  (width delta to <fexpr>)/(z range to <fexpr>)/
 *                                  (z step to <wexpr>)/
 *                                  (number to <wexpr>)/(samples to <wexpr>)/
 *                                  (contrast to min <fexpr> max <fexpr>)/
 *                                  (gain to reflective 1/3/10 incident 1/3/10)
 *                                  (dir[ection] to x/X/y/Y)"
 *  Skip over letter O (it resembles 0 to closely).
 *  P1. "set laser wafer chuck temp[erature] to <fexpr>"
 *  Q1. "set laser galvo limits to (rect coords <fexpr> <fexpr>)/(point <farray>)"
 *  R1. "set laser spot size to (values <fexpr> <fexpr>)/(array <farray>)"
 *  S1. "set laser theta nom[inal] to <fexpr>"
 *  T1. "set laser remote pm lines (hi[gh]/lo[w])"
 *  U1. "set laser pm line[s] [1..4] (hi[gh]/lo[w])"
 *  V1. "set laser probe parameters to <farray (8)>"
 *  V2. "set laser probe plate (up)/(down)"
 *  W1. "set laser z stage (up)/(down)"
 *
 *..............................................................................
 */

EXPORT VOID laser_set_stmts (STMT *s)
	{   

    E_LIST  *el_set;
    E_LIST  *el_tmp;
    E_LIST  *el_array;
    E_LIST  *ell;
    E_LIST  *el;
    E_LIST  *el_pm;
	FP_LIST	*fp_set;
    WORD     b_t_opt = 2;   /* BEAM_VEL = 0, TRIM_VEL = 1 */
    WORD     opt = 3;       /* TO_OPTION = 0, BY_OPTION = 1, AT_OPTION = 2 */
    TEXT     id[MAX_FNAME];
    WORD     i;             /* loop counter */

    el_set = el_tmp = el_array = ell = el = el_pm = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;
    i = 0;

    /*
     *  SET LASER : beam ... ;  (Statements A1, A2 and A3).
     */
    if (found_id ("beam"))
        {
        b_t_opt = BEAM_VEL;
        las_set_beam_opt (s, b_t_opt);
        return;
        }
    /*
     *  SET LASER : tv ... ;    (Statements B1, B2 and B3).
     */
    else if (found_id ("tv"))
        {
        if (found_id ("illum"))
            {
            need (K_TO);
            el_set = tsc_get_el (float_typ, DEFAULT_TC);
            fp_set = tsc_build_fp (LAS_TV_ILLUM, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else if (found_id ("timeout"))
            {
            need (K_TO);
            el_set = tsc_get_el (float_typ, DEFAULT_TC);
            fp_set = tsc_build_fp (LAS_TV_TIMEOUT, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else if ((found_id ("mag")) || (found_id ("magnification")))
            {
            need (K_TO);
            if (found_id ("hi"))
                {
                el_set = fill_int_elist (ST_WORD, 1);
                }
            else if (found_id ("low"))
                {
                el_set = fill_int_elist (ST_WORD, 0);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'hi' or 'low'");
                }
            fp_set = tsc_build_fp (LAS_TV_MAG, el_set);
            fill_ap_wrt (s, 3, fp_dev, fp_set, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'illum', 'timeout', or 'mag[nification]'");
        }
    /*
     *  SET LASER : output power  ... ;    (Statement C1).
     *  SET LASER : output energy ... ;    (Statement C2).
     */
    else if (found_id ("output"))
        {
        if (found_id ("power"))
            {
            need (K_TO);
            el_set = tsc_get_el (float_typ, DEFAULT_TC);
            fp_set = tsc_build_fp (LAS_SET_OUTPUT, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else if (found_id ("energy"))
            {
            if (found_id ("max"))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, MAX_ENERGY);
                }
            else if (found (K_TO))
                {
                el_set = tsc_fill_int_el (ST_WORD, VARY_ENERGY);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'[max] to'");

            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            fp_set = tsc_build_fp (LAS_SET_ENERGY, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'power' or 'energy'");
        }
    /*
     *  SET LASER : to trim ... ;    (Statement D1).
     */
    else if (found (K_TO))
        {
        need_id ("trim");
        el_tmp = trim_to_by_at_opt (s, &opt);
        el_set = bite_clk_qrate_opt (s, el_tmp);

        switch (opt)
            {
            case TO_OPTION:
            case BY_OPTION:
                fp_set = tsc_build_fp (LAS_SET_TRIM, el_set);
                break;

            case AT_OPTION:
                fp_set = tsc_build_fp (LAS_SET_TRIM_AT, el_set);
                break;

            default:
                p_error (GENERIC, "'Wrong option', laser_set_stmts()");
                break;
            }

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : trim (limits)/(vel) ... ;   (Statements D2 and D3).
     */
    else if (found_id ("trim"))
        {
        if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "vel")) )
            {
            b_t_opt = TRIM_VEL;
            las_set_beam_opt (s, b_t_opt);
            return;
            }

        else if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "limits")) )
            {
            need_id ("limits");
            el_tmp = trim_to_by_at_opt (s, &opt);
            el_set = floats_at_opt (s, el_tmp, opt);

            switch (opt)
                {
                case TO_OPTION:
                case BY_OPTION:
                    fp_set = tsc_build_fp (LAS_LIMIT_TRIM, el_set);
                    break;

                case AT_OPTION:
                    fp_set = tsc_build_fp (LAS_LIMIT_TRIM_AT, el_set);
                    break;

                default:
                    p_error (GENERIC, "'Wrong option', laser_set_stmts()");
                    break;
                }

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'vel', or 'limits'");
        }
    /*
     *  SET LASER : start ... ; (Statement E1).
     */
    else if (found (K_START))
        {
        need_id ("flag");
        need (K_TO);

        if (found_id ("proceed"))
            {
            need_id ("button");
            el_set = tsc_fill_int_el (ST_WORD, PROC_BUTTON);
            }
        else if (found_id ("foot"))
            {
            need_id ("switch");
            el_set = tsc_fill_int_el (ST_WORD, FOOT_SWITCH);
            }
        else if (found_id ("manual"))
            {
            need_id ("slide");
            el_set = tsc_fill_int_el (ST_WORD, MANUAL_SLIDE);
            }
        else if (found_id ("soft"))
            {
            need_id ("key");

            if (found_id ("one"))
                el_set = tsc_fill_int_el (ST_WORD, SOFT_KEY_1);
            else if (found_id ("two"))
                el_set = tsc_fill_int_el (ST_WORD, SOFT_KEY_2);
            else if (found_id ("three"))
                el_set = tsc_fill_int_el (ST_WORD, SOFT_KEY_3);
            else if (found_id ("four"))
                el_set = tsc_fill_int_el (ST_WORD, SOFT_KEY_4);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'one', 'two', 'three', or 'four'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'procced', 'foot', 'soft', or 'manual'");

        fp_set = tsc_build_fp (LAS_START_FLAG, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : on ... ;    (Statement F1).
     */
    else if (found_id ("on"))
        {
        need_id ("button");
        need (K_TO);

        if (found_id ("toggle"))
            {
            el_set = tsc_fill_int_el (ST_WORD, ON_TOGGLE);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            }
        else if (found_id ("time"))
            {
            need_id ("duration");
            el_set = tsc_fill_int_el (ST_WORD, ON_TIME_DUR);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            }
        else if (found_id ("single"))
            {
            need (K_PULSE);
            el_set = tsc_fill_int_el (ST_WORD, ON_SINGLE_PULSE);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'toggle', 'time', or 'single'");

        fp_set = tsc_build_fp (LAS_ON_BUTTON, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : clocks ... ;    (Statement G1).
     */
    else if (found_id ("clocks"))
        {
        el_tmp = dp_parse_set (LASER_CLOCKS_SET_SIZE);
        need (K_AT);
        need_id ("event");
        el_set = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_append_el (&el_set, el_tmp);
        tsc_build_and_append_fp (&fp_set, LAS_SET_CLOCKS, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : adr ... ;    (Statement H1).
     */
    else if (found_id ("adr"))
        {
        el_set = tsc_get_el (lword_typ, DEFAULT_TC);
        need (K_TO);
        tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
        tsc_build_and_append_fp (&fp_set, LAS_SET_ADR, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : stored ... ;    (Statement I1).
     */
    else if (found_id ("stored"))
        {
        need_id ("state");
        need_id ("size");
        need (K_TO);
        el_set = get_elist (word_typ);
        fp_set = fill_fp (TM_ALLOT_SS, el_set);
        fill_ap_wrt (s, 3, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : debug ... ;    (Statement J1).
     */
    else if (found_id ("debug"))
        {
        need_id ("flag");
        if (found_id ("on"))
            {
            el_set = fill_int_elist (ST_WORD, 1);
            }
        else if (found_id ("off"))
            {
            el_set = fill_int_elist (ST_WORD, 0);
            }
        else if (found (K_TO))
            {
            el_set = get_elist (word_typ);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'on', 'off' or 'to'");
            }
        fp_set = fill_fp (TM_SET_DEBUG_FLAG, el_set);
        fill_ap_wrt (s, 3, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : die ... ;    (Statements K1, K2, K3).
     */
    else if (found_id ("die"))
        {
        if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "size")) ) ||
             ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "origin")) ) )
            {  /* Statements K2 and K3 */
            if (found_id ("size"))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, PARAM_DIE_SIZE);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* galvo limits fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* spot size field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);

                if (found_id ("values"))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** die size field */
                    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                    }
                else if (found (K_ARRAY))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_ARRAY_FIELD);   /** die size field */

                    /***************************************************************
                     *    Array pointer is passed to TC based driver in AP.        *
                     ***************************************************************/

                    el_array = tsc_get_el (flt_array_typ, DEFAULT_TC);
                    el_array->flags = VD_DATA;

                    /* 2 dim array so reserve space in the action packet for a second float */
                    tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

                    tsc_append_el (&el_set, el_array);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'values' or 'array'");

                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die origin fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* theta nominal fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                }
            else if (found_id ("origin"))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, PARAM_ORIGIN);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* galvo limits fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* spot size field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die size field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);

                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** die origin fld */
                if (found_id ("lower"))
                    {
                    if (found_id ("left"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, LOWER_LEFT);
                    else if (found_id ("middle"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, LOWER_MIDDLE);
                    else if (found_id ("right"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, LOWER_RIGHT);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'left', 'middle' or 'right'");
                    }
                else if (found_id ("center"))
                    {
                    if (found_id ("left"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, CENTER_LEFT);
                    else if (found_id ("middle"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, CENTER_MIDDLE);
                    else if (found_id ("right"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, CENTER_RIGHT);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'left', 'middle' or 'right'");
                    }
                else if (found_id ("upper"))
                    {
                    if (found_id ("left"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, UPPER_LEFT);
                    else if (found_id ("middle"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, UPPER_MIDDLE);
                    else if (found_id ("right"))
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, UPPER_RIGHT);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'left', 'middle' or 'right'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'lower', center' or 'upper'");

                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* theta nominal fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                }

            tsc_build_and_append_fp (&fp_set, LAS_PARAM, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "x")) ) ||
                  ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "X")) ) ||
                  ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "y")) ) ||
                  ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "Y")) ) ||
                  ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "theta")) ) ||
                  ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "focus")) ) )
            {  /* Statement K1 */
            if (found_id ("x") || found_id ("X"))
                el_set = tsc_fill_int_el (ST_WORD, DIE_X_OPT);
            else if (found_id ("y") || found_id ("Y"))
                el_set = tsc_fill_int_el (ST_WORD, DIE_Y_OPT);
            else if (found_id ("theta"))
                el_set = tsc_fill_int_el (ST_WORD, DIE_THETA_OPT);
            else if (found_id ("focus"))
                el_set = tsc_fill_int_el (ST_WORD, DIE_FOCUS_OPT);

            need_id ("target");
            need (K_TO);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_build_and_append_fp (&fp_set, LAS_TARGET, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'size', 'origin', 'x', 'X', 'y', 'Y', 'theta' or 'focus'");
        }
    /*
     *  SET LASER : prober ... ;    (Statement L1).
     */
    else if (found_id ("prober"))
        {
        if (found_id ("die"))
            {
            need_id ("size");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, PROBER_DIE_SIZE);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** coords field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("preset"))
            {
            need_id ("die");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, PROBER_PRESET_DIE);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** preset die fld */
            tsc_get_and_append_el (&el_set, short_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_set, short_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("wafer"))
            {
            need_id ("diameter");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, PROBER_WAFER_DIAM);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** wafer diam fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("z") || found_id ("Z"))
            {
            if (found_id ("stage"))
                {
                if (found_id ("align"))
                    {
                    need_id ("height");
                    need (K_TO);
                    el_set = tsc_fill_int_el (ST_WORD, PROBER_Z_ALIGN_HT);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z align ht fld */
                    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    }
                else if (found_id ("limits"))
                    {
                    need (K_TO);
                    el_set = tsc_fill_int_el (ST_WORD, PROBER_Z_LIMITS);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z stage lim fld */
                    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z align ht fld */
                    tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'align' or 'limits'");
                }
            else if (found_id ("overtravel"))
                {
                el_set = tsc_fill_int_el (ST_WORD, PROBER_Z_OVERTRAVEL);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z overtravel fld */
                tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z align ht fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                }
            else if (found_id ("clearance"))
                {
                el_set = tsc_fill_int_el (ST_WORD, PROBER_Z_CLEARANCE);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z clearance fld */
                tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z align ht fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'stage', 'overtravel' or 'clearance'");
            }
        else if (found_id ("dim") || found_id ("dimension"))
            {
            need_id ("units");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, PROBER_DIM_UNITS);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** dimension fld */

            if (found_id ("metric"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, METRIC_OPT);
                }
            else if (found_id ("english"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ENGLISH_OPT);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'metric' or 'english'");

            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }

        else if (found_id ("flat"))
            {
            if (found_id ("orient") || found_id ("orientation"))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, PROBER_FLAT_ORIENT);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** orientation fld */

                ell = get_elist (word_typ);
                if ( ell->expr->value.vals.val == 0 )
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, DEGREES_0);
                    }
                else if ( ell->expr->value.vals.val == 90 )
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, DEGREES_90);
                    }
                else if ( ell->expr->value.vals.val == 180 )
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, DEGREES_180);
                    }
                else if ( ell->expr->value.vals.val == 270 )
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, DEGREES_270);
                    }
                else
                    p_error (MISSING_TOK, "illegal orientation value",
                     "'0', '90', '180' or '270'");

                if ( found_id ("with"))
                    {
                    if ( found_id ("minor"))
                        {
                        if ( found_id ("flat"))
                            tsc_fill_and_append_int_el (&el_set, ST_WORD, 1);
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'flat'");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'minor'");
                    }
                else if ( found (L_EOL))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'with'");

                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* inker fld */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'orient[ation]'");
            }
        else if (found_id("inker"))
            {
            need (K_PULSE);
            need_id ("width");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, PROBER_INKER_PULSE);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* coords field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* wafer diam fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z stage lim fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z overtravel fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z clearance fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* align ht fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* preset die fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* dimension fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* orientation fld */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** inker fld */
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
             "'die', 'preset', 'wafer', 'z', 'Z', 'dim[ension]', 'flat' or 'inker'");

        tsc_build_and_append_fp (&fp_set, LAS_PROBER, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : align[ment] ... ;    (Statement M1).
     */
    else if (found_id ("align") || found_id ("alignment"))
        {
        need_id ("scan");
        if (found_id ("length"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_LENGTH);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** length field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("separation"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_SEPAR);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** separation fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("energy"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_ENERGY);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** energy field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("target"))
            {
            need_id ("width");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_TARGET);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** target width fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("width"))
            {
            need_id ("delta");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_W_DELTA);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** width delta fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("number"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_NUMBER);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** number field */
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("contrast"))
            {
            need (K_TO);
            need_id ("min");
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_CONTRAST);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** contrast fields */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            need_id ("max");
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("gain"))
            {
            need (K_TO);
            need_id ("reflective");
            el_set = tsc_fill_int_el (ST_WORD, ALIGN_GAIN);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** gain fields */

            ell = get_elist (word_typ);
            if ( ell->expr->value.vals.val == 1)
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_1);
                }
            else if ( ell->expr->value.vals.val == 3 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_3);
                }
            else if ( ell->expr->value.vals.val == 10 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_10);
                }
            else
                p_error (MISSING_TOK, "illegal reflective value", "'1', '3' or '10'");

            need_id ("incident");

            ell = get_elist (word_typ);
            if ( ell->expr->value.vals.val == 1)
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_1);
                }
            else if ( ell->expr->value.vals.val == 3 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_3);
                }
            else if ( ell->expr->value.vals.val == 10 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_10);
                }
            else
                p_error (MISSING_TOK, "illegal incident value", "'1', '3' or '10'");

            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
             "'length', 'separation', 'energy', 'target', 'width', 'number', 'contrast' or 'gain'");

        tsc_build_and_append_fp (&fp_set, LAS_ALIGN, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : focus ... ;    (Statement N1).
     */
    else if (found_id ("focus"))
        {
        need_id ("scan");
        if (found_id ("length"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_LENGTH);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** length field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("separation"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_SEPAR);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** separation fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("energy"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_ENERGY);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** energy field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("target"))
            {
            need_id ("width");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_TARGET);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** target width fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("width"))
            {
            need_id ("delta");
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_W_DELTA);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** width delta fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("z") || found_id ("Z"))
            {
            if (found_id ("range"))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, FOCUS_RANGE);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z range field */
                tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                }
            else if (found (K_STEP))
                {
                need (K_TO);
                el_set = tsc_fill_int_el (ST_WORD, FOCUS_Z_STEP);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** z step field */
                tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'range' or 'step'");
            }
        else if (found_id ("number"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_NUMBER);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** number field */
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("samples"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_SAMPLES);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** samples field */
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("contrast"))
            {
            need (K_TO);
            need_id ("min");
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_CONTRAST);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** contrast fields */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            need_id ("max");
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("gain"))
            {
            need (K_TO);
            need_id ("reflective");
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_GAIN);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** gain fields */

            ell = get_elist (word_typ);
            if ( ell->expr->value.vals.val == 1)
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_1);
                }
            else if ( ell->expr->value.vals.val == 3 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_3);
                }
            else if ( ell->expr->value.vals.val == 10 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, REFL_10);
                }
            else
                p_error (MISSING_TOK, "illegal reflective value", "'1', '3' or '10'");

            need_id ("incident");

            ell = get_elist (word_typ);
            if ( ell->expr->value.vals.val == 1)
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_1);
                }
            else if ( ell->expr->value.vals.val == 3 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_3);
                }
            else if ( ell->expr->value.vals.val == 10 )
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, INCD_10);
                }
            else
                p_error (MISSING_TOK, "illegal incident value", "'1', '3' or '10'");

            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* direction field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }
        else if (found_id ("dir") || found_id ("direction"))
            {
            need (K_TO);
            el_set = tsc_fill_int_el (ST_WORD, FOCUS_DIRECTION);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* length field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* separation fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* energy field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* target width fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* width delta fld */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z range field */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* z step field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* number field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* samples field */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* contrast fields */
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* gain fields */
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** direction field */

            if (found_id ("x") || found_id ("X"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, FOCUS_DIR_X);
                }
            else if (found_id ("y") || found_id ("Y"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, FOCUS_DIR_Y);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'x', 'X', 'y' or 'Y'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
             "'length', 'separation', 'energy', 'target', 'width', 'z', 'Z', 'number', 'samples', 'contrast', 'gain' or 'dir[ection]'");

        tsc_build_and_append_fp (&fp_set, LAS_FOCUS, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : wafer ... ;    (Statement P1).
     */
    else if (found_id ("wafer"))
        {
        need_id ("chuck");

        /* Next, for anything but 'temp' and 'temperature' report an error */
        if (!(found_id ("temp") || found_id ("temperature")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'temp[erature]'");

        need (K_TO);
 
        el_set = tsc_get_el (float_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (LAS_SET_CHUCK_TEMP, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : galvo ... ;    (Statement Q1).
     */
    else if (found_id ("galvo"))
        {
        need_id ("limits");
        need (K_TO);

        el_set = tsc_fill_int_el (ST_WORD, PARAM_GALVO_LIMS);
        if (found_id ("rect"))
            {
            need_id ("coords");
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD); /** galvo limits fld */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            }
        else if (found_id ("point"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_ARRAY_FIELD); /** galvo limits fld */

            /***************************************************************
             *    Array pointer is passed to TC based driver in AP.        *
             ***************************************************************/

            el_array = tsc_get_el (flt_array_typ, DEFAULT_TC);
            el_array->flags = VD_DATA;

            /* 2 dim array so reserve space in the action packet for a second float */
            tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

            tsc_append_el (&el_set, el_array);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'rect coords' or 'point'");

        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* spot size field */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die size field */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die origin fld */
        tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* theta nominal fld */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_set, LAS_PARAM, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : spot ... ;    (Statement R1).
     */
    else if (found_id ("spot"))
        {
        need_id ("size");
        need (K_TO);

        el_set = tsc_fill_int_el (ST_WORD, PARAM_SPOT_SIZE);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* galvo limits fld */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);

        if (found_id ("values"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** spot size field */
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            }
        else if (found (K_ARRAY))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_ARRAY_FIELD);   /** spot size field */

            /***************************************************************
             *    Array pointer is passed to TC based driver in AP.        *
             ***************************************************************/

            el_array = tsc_get_el (flt_array_typ, DEFAULT_TC);
            el_array->flags = VD_DATA;

            /* 2 dim array so reserve space in the action packet for a second float */
            tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

            tsc_append_el (&el_set, el_array);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'values' or 'array'");

        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die size field */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die origin fld */
        tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* theta nominal fld */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);

        tsc_build_and_append_fp (&fp_set, LAS_PARAM, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : theta ... ;    (Statement S1).
     */
    else if (found_id ("theta"))
        {
        el_set = tsc_fill_int_el (ST_WORD, PARAM_THETA);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* galvo limits fld */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* spot size field */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die size field */
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_set, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, INVALID_OPT_FIELD);  /* die origin fld */
        tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

        tsc_fill_and_append_int_el (&el_set, ST_WORD, VALID_OPT_FIELD);   /** theta nominal fld */
        if (found_id ("nom") || found_id ("nominal"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nom[inal]'");

        tsc_build_and_append_fp (&fp_set, LAS_PARAM, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : remote ... ;    (Statement T1).
     */
    else if (found_id ("remote"))
        {
        if (found_id ("pm") || found_id ("PM"))
            {
            if (found_id ("lines"))
                {
                if (found_id ("hi") || found_id ("high"))
                    el_set = tsc_fill_int_el (ST_WORD, REMOTE_ENABLE_HI);
                else if (found_id ("lo") || found_id ("low"))
                    el_set = tsc_fill_int_el (ST_WORD, REMOTE_ENABLE_LO);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'hi[gh]' or 'lo[w]'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'lines'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'pm'");

        tsc_build_and_append_fp (&fp_set, LAS_SET_REMOTE_PM, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    /*
     *  SET LASER : pm ... ;    (Statement U1).
     */
    else if (found_id ("pm") || found_id ("PM"))
        {
        if (found_id ("line") || found_id ("lines"))
            {
            el = get_elist(set_word_typ);
            el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
            if ( el->expr->typ.base_typ == ST_SET )
                {
                el_pm->expr  = el->expr;
                el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                el_pm->flags = el->flags;
                }
            else if ( el->expr->typ.base_typ == ST_WORD )
                {
                el_pm->expr  = convert_int_to_set( el->expr );
                el_pm->size  = el->size   = PM_MAX_BIDIR_LINES;
                el->expr     = el_pm->expr;
                el->flags    = el_pm->flags;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "word or set expression required");

            tsc_append_el (&el_set, el_pm);

            if (found_id ("hi") || found_id ("high"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ENABLE_HI);
            else if (found_id ("lo") || found_id ("low"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ENABLE_LO);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'hi[gh]' or 'lo[w]'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line[s]'");

        tsc_build_and_append_fp (&fp_set, LAS_SET_PM, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }

    /*
     *  SET LASER : probe ... ;    (Statements V1, V2).
     */
    else if (found_id ("probe"))
        {
        if (found_id ("parameters"))
            {
            need (K_TO);

            /***************************************************************
             *    Array pointer is passed to TC based driver in AP.        *
             ***************************************************************/

            el_array = tsc_get_el (flt_array_typ, DEFAULT_TC);
            el_array->flags = VD_DATA;

            /* 8 dim array so reserve space in the action packet for 7 other floats */
            for ( i = 7; i > 0; i-- )
                tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

            tsc_append_el (&el_set, el_array);

            tsc_build_and_append_fp (&fp_set, LAS_SET_PROBE_PARAM, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else if (found_id ("plate"))
            {
            if (found_id ("up"))
                {
                el_set = tsc_fill_int_el (ST_WORD, SET_UP);
                }
            else if (found_id ("down"))
                {
                el_set = tsc_fill_int_el (ST_WORD, SET_DOWN);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'up' or 'down'");

            tsc_build_and_append_fp (&fp_set, LAS_SET_PROBE_PLATE, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'parameters' or 'plate'");
        }
    /*
     *  SET LASER : z ... ;    (Statement W1).
     */
    else if (found_id ("z") || found_id("Z"))
        {
        if (found_id ("stage"))
            {
            if (found_id ("up"))
                {
                el_set = tsc_fill_int_el (ST_WORD, SET_UP);
                }
            else if (found_id ("down"))
                {
                el_set = tsc_fill_int_el (ST_WORD, SET_DOWN);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'up' or 'down'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'stage'");

        tsc_build_and_append_fp (&fp_set, LAS_SET_Z_STAGE, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
         "'beam', 'tv', 'output', 'to', 'trim', 'start', 'on', 'clocks', 'adr', 'stored', 'debug', 'die', 'prober', 'align[ment]', 'focus', 'chuck', 'galvo', 'spot', 'theta', 'remote', 'pm', 'probe' or 'z'");
	}


/*-h-	EXPORT VOID	laser_start_stmts (s) ......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "start laser die focus/align [ with plot ]"
 *  2.  "start laser wafer (load)/(unload)/(vision align[ment] [with alternate])/
 *                         (profile [with die <sharray (5,2)>])/
 *                         (train [with die <sharray (5,2)]/[feature size <int>]/
 *                                [confirm <int>] [alternate])
 *                         (probe align[ment] [with <int> probes at <farray (16,2)>]"
 *  3.  "start laser database file update"
 *  4.  "start laser beam function utility"
 *  5.  "start laser prober function utility"
 *..............................................................................
 */

EXPORT VOID laser_start_stmts (STMT  *s)
	{   

    E_LIST  *el_start;
    E_LIST  *el_tmp;
    E_LIST  *el_array;
	FP_LIST	*fp_start;
    TEXT     id[MAX_FNAME];
    WORD    alternate_option;
    WORD    vision_stmt;
    WORD    i;                  /* loop counter */

    el_start = el_tmp = el_array = (E_LIST *)NULL;
    fp_start = (FP_LIST *)NULL;
    alternate_option = NO;
    vision_stmt = NO;

    /*
     *  START LASER : die ... ;    (Statement 1.)
     */
    if (found_id ("die"))
        {
        if (found_id ("focus"))
            {
            el_start = tsc_fill_int_el (ST_WORD, START_DIE_FOCUS_OPT);
            }
        else if (found_id ("align"))
            {
            el_start = tsc_fill_int_el (ST_WORD, START_DIE_ALIGN_OPT);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'focus' or 'align'");

        if (found_id ("with"))
            {
            need_id ("plot");
            tsc_fill_and_append_int_el (&el_start, ST_WORD, WITH_PLOT);
            }
        else if (found (L_EOL))
            tsc_fill_and_append_int_el (&el_start, ST_WORD, WITHOUT_PLOT);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'[with plot]'");

        tsc_build_and_append_fp (&fp_start, LAS_START_DIE, el_start);
        }

    /*
     *  START LASER : wafer ... ;    (Statement 2.)
     */
    else if (found_id ("wafer"))
        {
        if ( (next_tok () == K_LOAD) || (next_tok () == K_UNLOAD) ||
             ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "vision")) ) )
            {
            if (found (K_LOAD))
                {
                el_start = tsc_fill_int_el (ST_WORD, WAFER_LOAD);
                alternate_option = NO;
                }
            else if (found (K_UNLOAD))
                {
                el_start = tsc_fill_int_el (ST_WORD, WAFER_UNLOAD);
                alternate_option = NO;
                }
            else if (found_id ("vision"))
                {
                if (found_id ("align") || found_id ("alignment"))
                    {
                    el_start = tsc_fill_int_el (ST_WORD, WAFER_VISION_ALIGN);
                    vision_stmt = YES;
                    if (found_id ("with"))
                        {
                        need_id ("alternate");
                        alternate_option = YES;
                        }
                    else if (found (L_EOL))
                        alternate_option = NO;
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'[with alternate]'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'align[ment]'");
                }

            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* die field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* size field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* confirm field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* profile field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);

            if ( vision_stmt == YES )
                {
                tsc_fill_and_append_int_el (&el_start, ST_WORD, VALID_OPT_FIELD);  /* PRU field */
                if ( alternate_option == YES )
                    tsc_fill_and_append_int_el (&el_start, ST_WORD, 1);                /* alternate specified */
                else
                    tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);                /* primary implied */
                }
            else
                {
                tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* PRU field */
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);                  /* primary implied */
                }
            tsc_build_and_append_fp (&fp_start, LAS_WAFER, el_start);
            }
        else if (found_id ("profile"))
            {
            el_start = tsc_fill_int_el (ST_WORD, WAFER_PROFILE);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* die field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* size field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* confirm field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);

            if (found_id ("with"))
                {
                need_id ("die");
                tsc_fill_and_append_int_el (&el_start, ST_WORD, VALID_ARRAY_FIELD);  /** profile fld */

                /***************************************************************
                 *    Array pointer is passed to TC based driver in AP.        *
                 ***************************************************************/

                el_array = tsc_get_el (short_array_typ, ANY_ARRAY);
                el_array->flags = VD_DATA;

                /* 5,2 dim array so reserve space in the action packet, a long word has already... */
                /* ...been taken up with the array address so reserve 8 more words. */
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);

                tsc_append_el (&el_start, el_array);
                }
            else if (found (L_EOL))
                {
                tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* profile fld */
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'[with die <sharray>]' or 'end of line'");

            tsc_fill_and_append_int_el (&el_start, ST_WORD, INVALID_OPT_FIELD);  /* PRU field */
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);                  /* alternate word */
            tsc_build_and_append_fp (&fp_start, LAS_WAFER, el_start);
            }
        else if (found_id ("train"))
            {
            el_tmp = tsc_fill_int_el (ST_WORD, WAFER_TRAIN);
            el_start = train_options (s, el_tmp);
            tsc_build_and_append_fp (&fp_start, LAS_WAFER, el_start);
            }
        else if (found_id ("probe"))
            {
            if (found_id ("align") || found_id ("alignment"))
                {
                if (found_id ("with"))
                    {
                    el_start = tsc_get_el (word_typ, DEFAULT_TC);
                    if (found_id ("probe") || found_id ("probes"))
                        {
                        if (found (K_AT))
                            {
                            /********************************************************
                             *    Array pointer is passed to TC based driver in AP. *
                             ********************************************************/

                            el_array = tsc_get_el (flt_array_typ, ANY_ARRAY);
                            el_array->flags = VD_DATA;

                            /* 16,2 dimensional array so reserve space in the action
                             * packet, a long word has already been taken up with the
                             * array address so reserve 30 more long words.
                             */
                            for ( i = 31; i > 0; i--)
                                tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

                            tsc_append_el (&el_start, el_array);
                            }
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'at'");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'probe[s]'");
                    }
                else if (found (L_EOL))
                    {
                    el_start = tsc_fill_int_el (ST_WORD, 0);

                    /* 16,2 dimensional array. Since the optional syntax has
                     * not been specified, fill the array in the action packet
                     * with 32 floating point values of zero.
                     */
                    for ( i = 32; i > 0; i--)
                        tsc_fill_and_append_flt_el (&el_array, ST_FLOAT, 0.0);

                    tsc_append_el (&el_start, el_array);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'with'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'align[ment]'");

            tsc_build_and_append_fp (&fp_start, LAS_PROBE_ALIGN, el_start);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'load', 'unload', 'vision', 'profile', 'train' or 'probe'");
        }
    /*
     *  START LASER : database ... ;    (Statement 3.)
     */
    else if (found_id ("database"))
        {
        if (found_id ("file"))
            {
            if (found_id ("update"))
                {
                fp_start = tsc_build_fp (LAS_FILE_UPDATE, el_start);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'update'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'file'");
        }
    /*
     *  START LASER : beam... ;    (Statement 4.)
     */
    else if (found_id ("beam"))
        {
        if (found (K_FUNCTION))
            {
            if (found_id ("util") || found_id ("utility"))
                el_start = tsc_fill_int_el (ST_WORD, BEAM_UTILITY);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'util[ity]'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'function'");

        tsc_build_and_append_fp (&fp_start, LAS_UTILITY, el_start);
        }
    /*
     *  START LASER : prober ... ;    (Statement 5.)
     */
    else if (found_id ("prober"))
        {
        if (found (K_FUNCTION))
            {
            if (found_id ("util") || found_id ("utility"))
                el_start = tsc_fill_int_el (ST_WORD, PROBER_UTILITY);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'util[ity]'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'function'");

        tsc_build_and_append_fp (&fp_start, LAS_UTILITY, el_start);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'die', 'wafer', 'database', 'beam' or 'prober'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
	}


/*-h-	EXPORT VOID	laser_stop_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "stop laser"
 *..............................................................................
 */

EXPORT VOID laser_stop_stmts (STMT *s)
	{   
    E_LIST  *el_stop;
	FP_LIST	*fp_stop;

    el_stop = (E_LIST *)NULL;
    fp_stop = (FP_LIST *)NULL;

    if (found (K_AT))
        {
        need_id ("event");
        tsc_get_and_append_el (&el_stop, word_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        el_stop = tsc_fill_int_el (ST_WORD, NO);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'at', or 'end of line'");


    fp_stop = tsc_build_fp (LAS_STOP, el_stop);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_stop, fp_end);
	}

/*-h-	EXPORT VOID	laser_store_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *  1.  "store laser state <wexpr>"
 *..............................................................................
 */

EXPORT VOID laser_store_stmts (STMT	*s)
	{   
    E_LIST      *el;
    FP_LIST     *fp;

    if (found_id ("state"))
        {
        el = get_elist (word_typ);
        tsc_fill_and_append_int_el (&el, ST_WORD, 0);
        fp = fill_fp (TM_STORE_STATE, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'state'");
        }
    return;
    }



/*******************************************************************************
 *          SUBROUTINES THAT COMPLETE PARSING OF COMPLEX STATEMENTS
 ******************************************************************************/



/*-h-	EXPORT VOID	las_set_beam_opt (s, beam_trim) ............................
 *	
 *	STMT	*s;
 *  WORD     beam_trim;
 *
 *  NOTE:   Completed parsing of "SET LASER BEAM" when routine called.
 *
 *  SYNTAX :
 *  1.  "set laser beam (vel x to <fexpr> y to <fexpr>)/(to max vel)
 *                                           [settling time <fexpr>]"
 *  2.  "set laser beam offset by rect coords <fexpr> <fexpr> [rotated by <fexpr>]"
 *  3.  "set laser beam offset to rect coords <fexpr> <fexpr> [, <fexpr> <fexpr>]
 *                         [from rect coords <fexpr> <fexpr>] [, <fexpr> <fexpr>]"
 *  4.  "set laser trim vel x to <fexpr> y to <fexpr> [settling time <fexpr>]"
 *
 *  REVISION HISTORY:
 *
 *  06-Dec-89   ALEX    Added WORD beam_trim as parameter for parsing option 4.
 *  15-Nov-89   ALEX    Added a WORD (0 or 1) in the beggining of the action
 *                      packet depending on 'vel' in (1)
 *  16-Oct-89   ALEX    Altered code to parse x and y vel coordinates in (1)
 *..............................................................................
 */

EXPORT VOID las_set_beam_opt (STMT *s, WORD beam_trim)
	{   

    BOOL     off_by_opt = NO;
    BOOL     vel_to_opt = NO;
    E_LIST  *el_beam;
    E_LIST  *el_tmp;
	FP_LIST	*fp_beam;

    el_beam = el_tmp = (E_LIST *)NULL;
    fp_beam = (FP_LIST *)NULL;

    if (found_id ("vel"))
        {
        el_beam = tsc_fill_int_el (ST_WORD, beam_trim);
        need_id ("x");
        need (K_TO);
        tsc_fill_and_append_int_el (&el_beam, ST_WORD, NO);
        tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
        need_id ("y");
        need (K_TO);
        tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
        vel_to_opt = YES;
        }

    else if (found (K_TO))
        {
        el_beam = tsc_fill_int_el (ST_WORD, BEAM_VEL);
        need_id ("max");
        need_id ("vel");
        tsc_fill_and_append_int_el (&el_beam, ST_WORD, YES);
        tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
        vel_to_opt = YES;
        }

    else if (found_id ("offset"))
        {
        if (found (K_BY))
            {
            need_id ("rect");
            need_id ("coords");
            el_beam = tsc_get_el (float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
            off_by_opt = YES;
            }
        else if (found (K_TO))
            {
            need_id ("rect");
            need_id ("coords");
            el_beam = tsc_get_el (float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'by', or 'to'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'vel', 'to', or 'offset'");

    /*
     *  SET LASER BEAM (VEL)/(TO) ... : [settling time <fexpr>];
     */
    if (vel_to_opt)
        {
        if (found_id ("settling"))
            {
            need_id ("time");
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'settling', or 'end of line'");

        fp_beam = tsc_build_fp (LAS_SET_BEAM, el_beam);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_beam, fp_end);
        }

    /*
     *  SET LASER BEAM OFFSET BY ... : [rotated by <fexpr>];
     */
    else if (off_by_opt)
        {
        if (found_id ("rotated"))
            {
            need (K_BY);
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'rotated', or 'end of line'");

        fp_beam = tsc_build_fp (LAS_OFFSET_BEAM, el_beam);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_beam, fp_end);
        }

    /*
     *  SET LASER BEAM OFFSET TO ... :     [, <fexpr> <fexpr>]
     *  [from rect coords <fexpr> <fexpr>] [, <fexpr> <fexpr>]
     */
    else                           /* if (off_to_opt) */
        {
        if (found (O_COMMA))
            {
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);
            tsc_get_and_append_el (&el_beam, float_typ, DEFAULT_TC);

            if (found_id ("from"))
                {
                tsc_fill_and_append_int_el (&el_beam, ST_WORD, YES);
                el_tmp = las_set_beam_from (s);
                tsc_append_el (&el_beam, el_tmp);
                }
            else if (found (L_EOL))
                {
                tsc_fill_and_append_int_el (&el_beam, ST_WORD, NO);
                tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'from', or 'end of line'");
            }
        else if (found (L_EOL))
            {
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_beam, ST_WORD, NO);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            }
        else if (found_id ("from"))
            {
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_flt_el (&el_beam, ST_FLOAT, 0.0);
            tsc_fill_and_append_int_el (&el_beam, ST_WORD, YES);
            el_tmp = las_set_beam_from (s);
            tsc_append_el (&el_beam, el_tmp);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "',', 'from', or 'end of line'");

        fp_beam = tsc_build_fp (LAS_OFFSET_TO, el_beam);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_beam, fp_end);
        }
    }



/*-h-	EXPORT E_LIST *las_set_beam_from (s) ...................................
 *	
 *	STMT	*s;
 *
 *  NOTE:   1. Completed parsing of "SET LASER BEAM OFFSET TO RECT COORDS
 *             <fexpr> <fexpr> [, <fexpr> <fexpr>] [FROM" when routine called.
 *          2. In this case we pass two opcodes in the action packet, one with
 *             the "fp_lst" and the other with "fp_from" (in that order).
 *
 *  SYNTAX :
 *  1.  "set laser beam offset to rect coords <fexpr> <fexpr> [, <fexpr> <fexpr>]
 *                       [from rect coords <fexpr> <fexpr>] [, <fexpr> <fexpr>]"
 *..............................................................................
 */

EXPORT E_LIST *las_set_beam_from (STMT *)
	{   
    E_LIST  *el_from;

    el_from = (E_LIST *)NULL;

    need_id ("rect");
    need_id ("coords");
    el_from = tsc_get_el (float_typ, DEFAULT_TC);
    tsc_get_and_append_el (&el_from, float_typ, DEFAULT_TC);

    if (found (O_COMMA))
        {
        tsc_get_and_append_el (&el_from, float_typ, DEFAULT_TC);
        tsc_get_and_append_el (&el_from, float_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        {
        tsc_fill_and_append_flt_el (&el_from, ST_FLOAT, 0.0);
        tsc_fill_and_append_flt_el (&el_from, ST_FLOAT, 0.0);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',' or 'end of line'");

    return (el_from);
    }



/*-h-	EXPORT E_LIST *trim_to_by_at_opt (s, option) ...........................
 *	
 *	STMT	*s;
 *  WORD    *option;
 *
 *  NOTE:   1. Completed parsing of ("SET LASER TO TRIM")/
 *                               ("SET LASER TRIM LIMITS") when routine called.
 *          2. In the first two options (to, by) the expression list is filled
 *                with a WORD (TO or BY option) and two FLOAT's.
 *             In the third case (at) the expression list contains only a FLOAT.
 *
 *  PART OF SYNTAX IT HANDLES:
 *  ... "(to rect coords <fexpr> <fexpr>)/(by rect coords <fexpr> <fexpr>)/
 *                                        (at angle <fexpr> of length <fexp>)" ...
 *..............................................................................
 */

EXPORT E_LIST *trim_to_by_at_opt (STMT *, WORD  *option)
	{   
	E_LIST	*el_lst;

    el_lst = (E_LIST *)NULL;

    if (found (K_TO))
        {
        *option = TO_OPTION;
        el_lst = tsc_fill_int_el (ST_WORD, TO_OPTION);

        need_id ("rect");
        need_id ("coords");
        tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
        tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
        }
    else if (found (K_BY))
        {
        *option = BY_OPTION;
        el_lst = tsc_fill_int_el (ST_WORD, BY_OPTION);

        need_id ("rect");
        need_id ("coords");
        tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
        tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
        }
    else if (found (K_AT))
        {
        *option = AT_OPTION;

        need_id ("angle");
        tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);

        if (found (K_OF))
            {
            need_id ("length");
            tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'of'");
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to', 'by' or 'at'");

    return (el_lst);
    }



/*-h-	EXPORT E_LIST *bite_clk_qrate_opt (s, el_lst) ...........................
 *	
 *	STMT	*s;
 *  E_LIST  *el_lst;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             "set laser to trim (to rect coords <fexpr> <fexpr>)/
 *              (by rect coords <fexpr> <fexpr>)/(at angle theta <fexpr>)"
 *          2. "el_lst" contains the already processed information.
 *
 *  PART OF SYNTAX THIS ROUTINE HANDLES:
 *  ... "[ ([bite size <fexpr>] [external/internal clock]
 *                        [q rate <fexpr>]) / (cw mode) ]"
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  12-Dec-89   ALEX    Changed value from 0 to 2 in the action packet when
 *                      parsing "[external clock]".
 *..............................................................................
 */

EXPORT E_LIST *bite_clk_qrate_opt (STMT *s, E_LIST	*el_lst)              /* E_LIST for all cases */
	{   

	E_LIST	*el_clk;              /* E_LIST for clock cases */
	E_LIST	*el_hd;               /* E_LIST for event */
	E_LIST	*el_rate;             /* E_LIST for q rate case */
    WORD     count   = 0;
    WORD     i       = 0;
    WORD     mask    = 0;
    WORD     option  = 0;
    WORD     opt_cnt = 0;
    TEXT    *err_msg;
    TEXT     txt_buf[MAX_PNAME];
    TEXT     id[MAX_FNAME];


    /* ---------------------------- IMPORTANT NOTE -----------------------------
     * -------------------------------------------------------------------------
     * First check the next token to see if it is "at" or "with" or "without" in
     * which case fill the el_lst with appropriate zeroes and return (routines
     * "next_tok()" and "next_tok_id()" always do a "back_tok()" which is
     * necessary for the rest of this routine as well as the one that parses the
     * rest of the statement).
     * Then check for "end_of_line", fill el_lst appropriately and return.
     * Then check for "in", fill el_lst appropriately and return.
     * Finally check in a "do-while" loop the other cases since they may appear
     * in any order.
     * -------------------------------------------------------------------------
     * -------------------------------------------------------------------------
     */

    el_clk = el_hd = el_rate = (E_LIST *)NULL;

    if ( (next_tok () == K_AT) ||
         ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "with")) ) ||
         ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "without")) ) ||
         (found (L_EOL)) )
        {
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, PULSE_ONLY);
        tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, NO);
        tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
        el_hd = suppr_event_opt (s, el_hd, el_lst);
        return (el_hd);
        }

    else if (found_id ("cw"))
        {
        need (K_MODE);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, IN_CW);
        tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, NO);
        tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
        el_hd = suppr_event_opt (s, el_hd, el_lst);
        return (el_hd);
        }

    else
        {
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, PULSE_WITH_OPT);

        do
            {
            if (option == TRIM_OPT_MASK)
                p_error (ALL_OPTIONS, "set laser to trim");

            if (found_id ("bite"))
                {
                if (option & BITE_SIZE)
                    p_error (MULT_OPTION, "bite size");

                option |= BITE_SIZE;
                need_id ("size");
                tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
                opt_cnt++;
                }

            else if (found_id ("q"))
                {
                if (option & Q_RATE)
                    p_error (MULT_OPTION, "q rate");

                option |= Q_RATE;
                need_id ("rate");
                el_rate = tsc_get_el (float_typ, DEFAULT_TC);
                opt_cnt++;
                }

            else if (found_id ("internal"))
                {
                if (option & IN_EX_CLK)
                    p_error (MULT_OPTION,
                             "'internal clock' or 'external clock'");

                option |= IN_EX_CLK;
                need (K_CLOCK);
                el_clk = tsc_fill_int_el (ST_WORD, YES);
                opt_cnt++;
                }

            else if (found_id ("external"))
                {
                if (option & IN_EX_CLK)
                    p_error (MULT_OPTION,
                             "'internal clock' or 'external clock'");

                option |= IN_EX_CLK;
                need (K_CLOCK);
                el_clk = tsc_fill_int_el (ST_WORD, 2);
                opt_cnt++;
                }

            else
                {
                txt_buf[0] = (TEXT)0;
                err_msg    = txt_buf;
                strcat (err_msg, "'end of line', 'with', 'without', 'at', ");

                for (i = 0, mask = 1; i < TRIM_OPT_NUM; i++, mask <<= 1)
                    {
                    if ((option & mask) == 0)
                        {
                        switch (mask)
                            {
                            case BITE_SIZE:
                                strcat (err_msg, "'bite'");
                                count++;
                                break;

                            case Q_RATE:
                                strcat (err_msg, "'q'");
                                count++;
                                break;

                            case IN_EX_CLK:
                                strcat (err_msg, "'internal' or 'external'");
                                count++;
                                break;
                            }               /* End of "switch" */

                        if (count == (TRIM_OPT_NUM - opt_cnt))
                            i = TRIM_OPT_NUM;
                        else if (count == (TRIM_OPT_NUM - opt_cnt - 1))
                            strcat (err_msg, ", or ");
                        else
                            strcat (err_msg, ", ");
                        }   /* End "if ((option & mask) == 0)" */
                    }       /* End "for" loop */

                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                }           /* End last "else" */

            } while ( !( (next_tok () == K_AT) ||
                         ((next_tok_id (id) == L_IDENT) && (streq_nc (id, "with"))) ||
                         ((next_tok_id (id) == L_IDENT) && (streq_nc (id, "without"))) ||
                         (found (L_EOL))
                       )
                    );                              /* End of "do-while" loop */


        /* Thus far we took care of only "none of the options present".
         * We still need to fix the 'expr_list' for either "a single option
         * present" or "any two options present" or "all three options present". 
         */
        if ((opt_cnt == 1) || (opt_cnt == 2))
            {
            switch (option)
                {
                case BITE_SIZE:
                    tsc_fill_and_append_int_el (&el_lst, ST_WORD, NO);
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    break;

                case Q_RATE:
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    tsc_fill_and_append_int_el (&el_lst, ST_WORD, NO);
                    tsc_append_el (&el_lst, el_rate);
                    break;

                case IN_EX_CLK:
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    tsc_append_el (&el_lst, el_clk);
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    break;

                case BITE_AND_Q:
                    tsc_fill_and_append_int_el (&el_lst, ST_WORD, NO);
                    tsc_append_el (&el_lst, el_rate);
                    break;

                case BITE_AND_CLK:
                    tsc_append_el (&el_lst, el_clk);
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    break;

                case Q_AND_CLK:
                    tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                    tsc_append_el (&el_lst, el_clk);
                    tsc_append_el (&el_lst, el_rate);
                    break;
                }              /* End "switch (option)" */
            }                  /* End "if ((opt_cnt == 1) || (opt_cnt == 2))" */
        else if (opt_cnt == 3)
            {
            tsc_append_el (&el_lst, el_clk);
            tsc_append_el (&el_lst, el_rate);
            }

        el_hd = suppr_event_opt (s, el_hd, el_lst);
        return (el_hd);
        }                                       /* End first "if-else" */
    }



/*-h-	EXPORT E_LIST *suppr_event_opt (s, el_head, el_list) ....................
 *	
 *	STMT	*s;
 *  E_LIST	*el_head;
 *  E_LIST	*el_list;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             either
 *             "gate laser on (at q rate <fexpr>)/(in cw)"
 *             or
 *             "set laser to trim (to rect coords <fexpr> <fexpr>)/
 *              (by rect coords <fexpr> <fexpr>)/ (at angle theta <fexpr>)
 *              [ ([bite size <fexpr>] [external/internal clock]
 *                                             [q rate <fexpr>]) / (in cw) ]"
 *          2. "el_head" must start with the 'event', therefore we attach to it
 *             "el_list" which contains the already processed information.
 *
 *  PART OF SYNTAX THIS ROUTINE HANDLES:
 *          ... "[with/without suppression] [at event <wexpr>]"
 *..............................................................................
 */

EXPORT E_LIST *suppr_event_opt (STMT *, E_LIST	*el_head, /* Needed for "at event <wexpr>" */ E_LIST	*el_list    /* E_LIST for everything BUT 'at event' */)
	{   

    if (found_id ("with"))
        {
        need_id ("suppression");
        tsc_fill_and_append_int_el (&el_list, ST_WORD, WITH_SUPPR);

        if (found (K_AT))
            {
            need_id ("event");
            el_head = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_head = tsc_fill_int_el (ST_WORD, NO);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'at', or 'end of line'");
        }

    else if (found_id ("without"))
        {
        need_id ("suppression");
        tsc_fill_and_append_int_el (&el_list, ST_WORD, WITHOUT_SUPPR);

        if (found (K_AT))
            {
            need_id ("event");
            el_head = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_head = tsc_fill_int_el (ST_WORD, NO);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'at', or 'end of line'");
        }

    else if (found (K_AT))
        {
        /* Default is previously programmed value, initially it is "without suppression".
         */
        tsc_fill_and_append_int_el (&el_list, ST_WORD, DEFAULT_SUPPR);

        need_id ("event");
        el_head = tsc_get_el (word_typ, DEFAULT_TC);

        if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'end of line'");
        }

    else if (found (L_EOL))
        {
        tsc_fill_and_append_int_el (&el_list, ST_WORD, DEFAULT_SUPPR);
        el_head = tsc_fill_int_el (ST_WORD, NO);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'with', 'without', 'at', or 'end of line'");

    tsc_append_el (&el_head, el_list);
    return (el_head);
    }



/*-h-	EXPORT E_LIST *floats_at_opt (s, el_lst, option) .......................
 *	
 *	STMT	*s;
 *  E_LIST	*el_lst;
 *  WORD     option;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             "set laser trim limits (to rect coords <fexpr> <fexpr>)/
 *              (by rect coords <fexpr> <fexpr>)/(at angle theta <fexpr>)"
 *          2. "el_head" must start with the 'event', therefore we attach to it
 *             "el_lst" which contains the already processed information.
 *
 *  PART OF SYNTAX IT HANDLES:
 *  if (TO_OPT) or (BY_OPT):    "[, <fexpr> <fexpr>] [at event <wexpr>]"
 *  else if (AT_OPT):           "[<fexpr>] [at event <wexpr>]"
 *..............................................................................
 */

EXPORT E_LIST *floats_at_opt (STMT *, E_LIST *el_lst, /* E_LIST for all other cases */ WORD option)
	{   
	E_LIST	*el_head;   /* Needed for "at event <wexpr>" */

    el_head = (E_LIST *)NULL;

    switch (option)
        {
        case TO_OPTION:
        case BY_OPTION:
            if (found (O_COMMA))
                {
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, YES);
                tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);
                tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);

                if (found (K_AT))
                    {
                    need_id ("event");
                    el_head = tsc_get_el (word_typ, DEFAULT_TC);
                    tsc_append_el (&el_head, el_lst);
                    }
                else if (found (L_EOL))
                    {
                    el_head = tsc_fill_int_el (ST_WORD, 0);
                    tsc_append_el (&el_head, el_lst);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");
                }
            else if (found (K_AT))
                {
                need_id ("event");
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                el_head = tsc_get_el (word_typ, DEFAULT_TC);
                tsc_append_el (&el_head, el_lst);
                }
            else if (found (L_EOL))
                {
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                el_head = tsc_fill_int_el (ST_WORD, 0);
                tsc_append_el (&el_head, el_lst);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "',', 'at' or 'end of line'");
            break;

        case AT_OPTION:
            if (found (K_AT))
                {
                need_id ("event");
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                el_head = tsc_get_el (word_typ, DEFAULT_TC);
                tsc_append_el (&el_head, el_lst);
                }
            else if (!found (L_EOL))
                {
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, YES);
                tsc_get_and_append_el (&el_lst, float_typ, DEFAULT_TC);

                if (found (K_AT))
                    {
                    need_id ("event");
                    el_head = tsc_get_el (word_typ, DEFAULT_TC);
                    tsc_append_el (&el_head, el_lst);
                    }
                else if (found (L_EOL))
                    {
                    el_head = tsc_fill_int_el (ST_WORD, 0);
                    tsc_append_el (&el_head, el_lst);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'at'");
                }
            else if (found (L_EOL))
                {
                tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
                tsc_fill_and_append_flt_el (&el_lst, ST_FLOAT, 0.0);
                el_head = tsc_fill_int_el (ST_WORD, 0);
                tsc_append_el (&el_head, el_lst);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'float expr', 'at', or 'end of line'");
            break;

        default:
            p_error (GENERIC, "'Wrong option', laser_stmts.c/floats_at_opt()");
            break;
        }

    return (el_head);
    }


/*-h-	EXPORT E_LIST *train_options (s, el_lst) ..............................
 *	
 *	STMT	*s;
 *  E_LIST  *el_lst;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             "start laser wafer train"
 *
 *          2. "el_lst" contains the already processed information.
 *
 *  PART OF SYNTAX THIS ROUTINE HANDLES:
 *  ... "[with die <sharray>] [feature size <int>] [confirm <int>] [alternate]"
 *
 *..............................................................................
 */

EXPORT E_LIST *train_options (STMT *, E_LIST *el_lst)
	{   
    /* E_LIST *el_lst is for all cases, die array appended directly to it */

	E_LIST	*el_feature;    /* E_LIST for feature size case */
	E_LIST	*el_confirm;    /* E_LIST for confirm case */
    E_LIST  *el_array;      /* E_LIST for array handling with 'die' option */
    WORD     option;
    TEXT     id[MAX_FNAME];
    
    /* ---------------------------- IMPORTANT NOTE -----------------------------
     * -------------------------------------------------------------------------
     * First check for "end_of_line", fill el_lst appropriately and return.
     * Then check in a "do-while" loop the other cases since they may appear
     * in any order.
     * -------------------------------------------------------------------------
     * -------------------------------------------------------------------------
     */

    el_feature = el_confirm = el_array = (E_LIST *)NULL;
    option = 0;

    if (found (L_EOL))
        {
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* die field */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* feature field */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* confirm field */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* profile field */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);                  /* alternate word */

        return (el_lst);     /* exit this routine with expression list initialized */
        }
    else
        {
        do
            {
            if ( ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "with")) ) ||
                 ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "feature")) ) ||
                 ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "confirm")) ) ||
                 ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "alternate")) ) )
                {
                if (found_id ("with"))
                    {
                    need_id ("die");
                    option |= WITH_DIE_OPT;
                    tsc_fill_and_append_int_el (&el_lst, ST_WORD, VALID_ARRAY_FIELD); /** die field */

                    /***************************************************************
                     *    Array pointer is passed to TC based driver in AP.        *
                     ***************************************************************/

                    el_array = tsc_get_el (short_array_typ, ANY_ARRAY);
                    el_array->flags = VD_DATA;

                    /* 3,2 dim array so reserve space in the action packet, a long word has already... */
                    /* ...been taken up with the array address so reserve 4 more words. */
                    /* Jan-6-92 changed from 3,2 dim array (and only reserving 4 more words). */
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);
                    tsc_fill_and_append_flt_el (&el_array, ST_WORD, 0);

                    tsc_append_el (&el_lst, el_array);
                    }
                else if (found_id ("feature"))
                    {
                    need_id ("size");
                    option |= FEATURE_OPT;
                    el_feature = tsc_fill_int_el (ST_WORD, VALID_OPT_FIELD);        /** feature field */
                    tsc_get_and_append_el (&el_feature, word_typ, DEFAULT_TC);
                    }
                else if (found_id ("confirm"))
                    {
                    option |= CONFIRM_OPT;
                    el_confirm = tsc_fill_int_el (ST_WORD, VALID_OPT_FIELD);        /** confirm field */
                    tsc_get_and_append_el (&el_confirm, word_typ, DEFAULT_TC);
                    }
                else if (found_id ("alternate"))
                    {
                    option |= ALTERNATE_OPT;                                        /** alternate specified */
                    }
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'with', 'feature', 'confirm' or 'alternate'");

            } while ( !( (found (L_EOL) ) )); 

        if ( (option & WITH_DIE_OPT) != WITH_DIE_OPT)
            {
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* die field */
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0); /* Added for changed from 3,2 to 5,2 dim */
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            }

        if ((option & FEATURE_OPT) == FEATURE_OPT)
            {
            tsc_append_el (&el_lst, el_feature);
            }
        else
            {
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* feature field */
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            }

        if ((option & CONFIRM_OPT) == CONFIRM_OPT)
            {
            tsc_append_el (&el_lst, el_confirm);
            }
        else
            {
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* confirm field */
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
            }

        /*  Fill in the last field in the action packet, the profile array field.  */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, INVALID_OPT_FIELD);  /* profile field */
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);
        tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);

        tsc_fill_and_append_int_el (&el_lst, ST_WORD, VALID_OPT_FIELD);  /* PRU field */
        if ((option & ALTERNATE_OPT) == ALTERNATE_OPT)
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 1);   /** alternate specified */
        else
            tsc_fill_and_append_int_el (&el_lst, ST_WORD, 0);   /* primary implied */

        return (el_lst);
        }

    }

/*-h- EXPORT E_LIST *fast_meas_read (s) ........................................
 *	
 *	STMT	*s;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             either "MEASURE" or "READ".
 *          2. Called from routines: "laser_fast_meas_stmts (s)" and
 *                                   "laser_fast_read_stmts (s)"
 *
 *  PART OF SYNTAX IT HANDLES:
 *  "... fast { ap[1/2/3/4/5/6/7/8/9/10/11/12]/dps[1/2]/ms/tmu into 
 *              <wexpr>/<fexpr>/<warray>/<farray> } [, {}] [with timeout <fexpr>]"
 *..............................................................................
 */

EXPORT E_LIST *fast_meas_read (STMT	*s)
	{   

	E_LIST  *el_deva1, *el_deva2, *el_deva3, *el_deva4, *el_deva5, *el_deva6, 
	        *el_deva7, *el_deva8, *el_deva9, *el_deva10, *el_deva11, *el_deva12, 
	        *el_devd1, *el_devd2, *el_dev_ms, *el_dev_tmu
            ;
	E_LIST  *el_head;
	E_LIST  *el_tmp;
    WORD     count   = 0;
    WORD     i       = 0;
    WORD     mask    = 0;
    WORD     option  = 0;
    WORD     opt_cnt = 0;
    TEXT    *err_msg;
    TEXT     txt_buf[MAX_PNAME];

    el_head = el_tmp = (E_LIST *)NULL;
	el_deva1 = el_deva2 = el_deva3 = el_deva4 = el_deva5 = el_deva6
	         = el_deva7 = el_deva8 = el_deva9 = el_deva10 = el_deva11 = el_deva12
	         = el_devd1 = el_devd2 = el_dev_ms = el_dev_tmu
             = (E_LIST *)NULL;

    need_id ("fast");

    do
        {
        if (option == DEV_OPT_MASK)
            p_error (ALL_OPTIONS, "... fast <device_name(s)> into ...");

        if (found_id ("ap1"))
            {
            if (option & DEV_AP_1)
                p_error (MULT_OPTION, "ap1");

            option |= DEV_AP_1;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_1);
            el_deva1 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva1);
            opt_cnt++;
            }

        else if (found_id ("ap2"))
            {
            if (option & DEV_AP_2)
                p_error (MULT_OPTION, "ap2");

            option |= DEV_AP_2;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_2);
            el_deva2 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva2);
            opt_cnt++;
            }

        else if (found_id ("ap3"))
            {
            if (option & DEV_AP_3)
                p_error (MULT_OPTION, "ap3");

            option |= DEV_AP_3;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_3);
            el_deva3 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva3);
            opt_cnt++;
            }

        else if (found_id ("ap4"))
            {
            if (option & DEV_AP_4)
                p_error (MULT_OPTION, "ap4");

            option |= DEV_AP_4;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_4);
            el_deva4 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva4);
            opt_cnt++;
            }

        else if (found_id ("ap5"))
            {
            if (option & DEV_AP_5)
                p_error (MULT_OPTION, "ap5");

            option |= DEV_AP_5;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_5);
            el_deva5 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva5);
            opt_cnt++;
            } 

        else if (found_id ("ap6"))
            {
            if (option & DEV_AP_6)
                p_error (MULT_OPTION, "ap6");

            option |= DEV_AP_6;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_6);
            el_deva6 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva6);
            opt_cnt++;
            }

        else if (found_id ("ap7"))
            {
            if (option & DEV_AP_7)
                p_error (MULT_OPTION, "ap7");

            option |= DEV_AP_7;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_7);
            el_deva7 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva7);
            opt_cnt++;
            }

        else if (found_id ("ap8"))
            {
            if (option & DEV_AP_8)
                p_error (MULT_OPTION, "ap8");

            option |= DEV_AP_8;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_8);
            el_deva8 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva8);
            opt_cnt++;
            }

        else if (found_id ("ap9"))
            {
            if (option & DEV_AP_9)
                p_error (MULT_OPTION, "ap9");

            option |= DEV_AP_9;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_9);
            el_deva9 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva9);
            opt_cnt++;
            }

        else if (found_id ("ap10"))
            {
            if (option & DEV_AP_10)
                p_error (MULT_OPTION, "ap10");

            option |= DEV_AP_10;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_10);
            el_deva10 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva10);
            opt_cnt++;
            }

        else if (found_id ("ap11"))
            {
            if (option & DEV_AP_11)
                p_error (MULT_OPTION, "ap11");

            option |= DEV_AP_11;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_11);
            el_deva11 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva11);
            opt_cnt++;
            }

         else if (found_id ("ap12"))
            {
            if (option & DEV_AP_12)
                p_error (MULT_OPTION, "ap12");

            option |= DEV_AP_12;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_ANALOG_PIN_12);
            el_deva12 = put_result_into (s);
            tsc_append_el (&el_tmp, el_deva12);
            opt_cnt++;
            }

        else if (found_id ("dps1"))
            {
            if (option & DEV_DPS_1)
                p_error (MULT_OPTION, "dps1");

            option |= DEV_DPS_1;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_DPS_1);
            el_devd1 = put_result_into (s);
            tsc_append_el (&el_tmp, el_devd1);
            opt_cnt++;
            } 

        else if (found_id ("dps2"))
            {
            if (option & DEV_DPS_2)
                p_error (MULT_OPTION, "dps2");

            option |= DEV_DPS_2;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_DPS_2);
            el_devd2 = put_result_into (s);
            tsc_append_el (&el_tmp, el_devd2);
            opt_cnt++;
            }

        else if (found_id ("ms"))
            {
            if (option & DEV_MS)
                p_error (MULT_OPTION, "ms");

            option |= DEV_MS;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_MS);
            el_dev_ms = put_result_into (s);
            tsc_append_el (&el_tmp, el_dev_ms);
            opt_cnt++;
            }

        else if (found_id ("tmu"))
            {
            if (option & DEV_TMU)
                p_error (MULT_OPTION, "tmu");

            option |= DEV_TMU;
            tsc_fill_and_append_int_el (&el_tmp, ST_WORD, TM_TMU);
            el_dev_tmu = put_result_into (s);
            tsc_append_el (&el_tmp, el_dev_tmu);
            opt_cnt++;
            }

        else
            {
            txt_buf[0] = (TEXT)0;
            err_msg    = txt_buf;

            for (i = 0, mask = 1; i < DEV_OPT_NUM; i++, mask <<= 1)
                {
                if ((option & mask) == 0)
                    {
                    switch (mask)
                        {
                        case DEV_AP_1:
                            strcat (err_msg, "'ap1'");
                            count++;
                            break;

                        case DEV_AP_2:
                            strcat (err_msg, "'ap2'");
                            count++;
                            break;

                        case DEV_AP_3:
                            strcat (err_msg, "'ap3'");
                            count++;
                            break;

                        case DEV_AP_4:
                            strcat (err_msg, "'ap4'");
                            count++;
                            break;

                        case DEV_AP_5:
                            strcat (err_msg, "'ap5'");
                            count++;
                            break; 

                        case DEV_AP_6:
                            strcat (err_msg, "'ap6'");
                            count++;
                            break;

                        case DEV_AP_7:
                            strcat (err_msg, "'ap7'");
                            count++;
                            break;

                        case DEV_AP_8:
                            strcat (err_msg, "'ap8'");
                            count++;
                            break;

                        case DEV_AP_9:
                            strcat (err_msg, "'ap9'");
                            count++;
                            break;

                        case DEV_AP_10:
                            strcat (err_msg, "'ap10'");
                            count++;
                            break;

                        case DEV_AP_11:
                            strcat (err_msg, "'ap11'");
                            count++;
                            break;

                        case DEV_AP_12:
                            strcat (err_msg, "'ap12'");
                            count++;
                            break;

                        case DEV_DPS_1:
                            strcat (err_msg, "'dps1'");
                            count++;
                            break;

                        case DEV_DPS_2:
                            strcat (err_msg, "'dps2'");
                            count++;
                            break;

                        case DEV_MS:
                            strcat (err_msg, "'ms'");
                            count++;
                            break;

                        case DEV_TMU:
                            strcat (err_msg, "'tmu'");
                            count++;
                            break;
                        }               /* End of "switch" */

                    if (count == (DEV_OPT_NUM - opt_cnt))
                        i = DEV_OPT_NUM;
                    else if (count == (DEV_OPT_NUM - opt_cnt - 1))
                        strcat (err_msg, ", or ");
                    else
                        strcat (err_msg, ", ");
                    }   /* End "if ((option & mask) == 0)" */
                }       /* End "for" loop */

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }           /* End last "else" */

        } while (found (O_COMMA));

    el_head = tsc_fill_int_el (ST_WORD, opt_cnt);

    if (found_id ("with"))
        {
        need_id ("timeout");
        tsc_get_and_append_el (&el_head, float_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        tsc_fill_and_append_flt_el (&el_head, ST_FLOAT, 0.0);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'with' or 'end of line'");

    tsc_append_el (&el_head, el_tmp);
    return (el_head);
    }



/*-h- EXPORT E_LIST *put_result_into (s) .......................................
 *	
 *	STMT	*s;
 *
 *  NOTE:   1. When routine called, already completed parsing of:
 *             either "MEASURE FAST AP[1/2/3/4/5/6/7/8/9/10/11/12]/DPS[1/2]/MS/TMU"
 *             or     "READ" FAST AP[1/2/3/4/5/6/7/8/9/10/11/12]/DPS[1/2]/MS/TMU"
 *          2. Called from routine: "fast_meas_read (s)"
 *
 *  PART OF SYNTAX IT HANDLES:
 *  "... into <wexpr>/<fexpr>/<warray>/<farray>
 *..............................................................................
 */

EXPORT E_LIST *put_result_into (STMT *)
	{   

    COUNT    pos;
	E_LIST	*el_head;
	E_LIST	*el_tmp;

    el_head = el_tmp = (E_LIST *)NULL;

    need_id ("into");
    el_tmp  = (E_LIST *) calloc (1, sizeof (E_LIST)); 

    /*  Get an expression and make sure the token you picked up is an LVAL.
     */
    pos  = next_pos ();
    el_tmp->expr = get_expr (wd_flt_array_typ, SCALAR);

    if (!lval_expr (el_tmp->expr)) 
        p_error_pos (LVAL_ONLY, pos);

    el_tmp->flags = FAST_ADDR_RB;

    switch (el_tmp->expr->typ.base_typ)
        {
        case ST_WORD:
            tsc_fill_and_append_int_el (&el_head, ST_WORD, TM_WORD);
            break;

        case ST_FLOAT:
            tsc_fill_and_append_int_el (&el_head, ST_WORD, TM_FLOAT);
            break;

        default:
            p_error (GENERIC, "'Wrong data type'; From 'put_result_into()'");
            break;
        } 

    tsc_append_el (&el_head, el_tmp);
    return (el_head);
    }

