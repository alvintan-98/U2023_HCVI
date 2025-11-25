/*******************************************************************************
 * misc_stmts.c - Parser for LTX2 miscellaneous test statements. 
 *
 *      Copyright 1988-1997, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  MISC_STMTS.C - Parser for LTX2 miscellaneous test statements. 
 *      
 *      EXPORT  VOID    rs_set_stmts (s)
 *      EXPORT  VOID    rs_open_stmts (s)
 *      EXPORT  VOID    rs_close_stmts (s)
 *      EXPORT  VOID    rs_read_stmts (s, t)
 *      EXPORT  VOID    rs_write_stmts (s)
 *      
 *      EXPORT  VOID    sync_conn_stmts (s)
 *      EXPORT  VOID    sync_clr_stmts (s)
 *      EXPORT  VOID    sync_pulse_stmts (s)
 *      EXPORT  VOID    sync_set_stmts (s)
 *      EXPORT  VOID    sync_rst_stmts (s)
 *      
 *      EXPORT  VOID    sgpib_init_stmts (s)
 *      EXPORT  VOID    sgpib_set_stmts (s)
 *      EXPORT  VOID    sgpib_send_stmts (s)
 *      EXPORT  VOID    sgpib_poll_stmts (s)
 *      EXPORT  VOID    sgpib_get_stmts (s)
 *      EXPORT  VOID    sgpib_talk_stmts (s)
 *      EXPORT  VOID    sgpib_lstn_stmts (s)
 *      
 *      EXPORT  VOID    gpib_stmts (s)
 *      EXPORT  VOID    talk_stmts (s)
 *      EXPORT  VOID    lstn_stmts (s)
 *      EXPORT  VOID    gpib_init_stmts (s)
 *      EXPORT  VOID    gpib_set_stmts (s)
 *      EXPORT  VOID    gpib_send_stmts (s)
 *      EXPORT  VOID    gpib_poll_stmts (s)
 *      EXPORT  VOID    gpib_get_stmts (s)
 *      EXPORT  VOID    gpib_talk_stmts (s)
 *      EXPORT  VOID    gpib_lstn_stmts (s)
 *
 *      EXPORT  VOID    ocs_set_stmts (s)
 *      EXPORT  VOID    wait_stmts (s)
 *
 *      EXPORT  VOID    set_next_stmts (s)
 *
 *******************************************************************************
 */
/*******************************************************************************
 *  REVISION HISTORY:  
 *
 *  00-01-11    yam     Add new command poll gpib adr 
 *  98-02-20	pk	change status into boolean to status into lword in wait for rf3g...
 *  98-02-18	pk	add 'status into boolean' clause to 'wait for rf3g to settle' so that the
 *				TC must wait
 *  97-07-31    rice    Added RF3G wait statement parsing.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-22    Ken     Made use of a literal character an error [SPR 8326]
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  02-Mar-94   alski   Changed new_lcalloc to calloc.
 *  94-Nov-03   RTP     SPR 6019 added:  wait for dp vms20 <ch_expr> source timeout <float> into <boolean>
 *  15-Jun-92   JEC     Removed "measurement" option from "Wait for dp vms8..."
 *  24-Apr-92   JEC     Added "Wait for dp vms8...." and "Wait for dp vms20..."
 *                      Removed "Wait for dsp...." (trash)
 *  04-nov-91  wendy    ANSI task force
 *  12-Sep-91   HCM     Added statement 5 to wait_stmts (s) for the WBS syntax.
 *  09-21-90    FLB     Added include of head_util.h since pm_opcodes.h now needs it.
 *  09-13-90    FLB     Deleted definition of MAX_SYNC_PORTS since it is now defined
 *                          in sync_ops.h.
 *                      Deleted definitions:
 *                              PM_RTC   50
 *                              PM_PLL   51
 *                              PM_LINE  52
 *                          because they are not used.
 *                      Moved PM_DUT_MUX routines mux_con_stmts and mux_dcon_stmts
 *                          from here to pm_stmts.c because they are considered to be
 *                          the same TM by the users and they share the same special
 *                          include files.
 *  09-05-90    FLB     Moved routines cbits_set_stmts, cbits_open_stmts,
 *                          cbits_close_stmts, cbits_read_stmts, and cbits_clr_stmts
 *                          to new file cbits_stmts.c to help isolate them and to
 *                          help reduce the size of this file.
 *                      Moved routines th_set_stmts, th_open_stmts and
 *                          th_close_stmts to new file th_stmts.c to help isolate 
 *                          them and to help reduce the size of this file.
 *                      Deleted IMPORT of object cbits_set_size and function get_thm_id
 *                          since they are no longer needed.
 *                      Deleted includes of files cbits_ops.h and thm_ops.h
 *                          since they are no longer needed.
 *                      Removed IMPORTed GLOBALS automatically imported by
 *                          include/tsc.h.
 *                      Added routines sync_load_stmts, sync_store_stmts and
 *                          sync_ss_stmts so that the sync_ports can support 
 *                          stored states.
 *                      Altered routine sync_set_stmts to allow the driver to support
 *                          TM_ALLOT_SS and TM_SET_DEBUG_FLAG.
 *  15-Jun-90   ALEX    Altered code in routine "cbits_read_stmts()" to use new
 *                          routines (i.e. tsc_?*).  Added stmts #2, #3 and #4.
 *  08-May-90   ALEX    Added code in routine "wait_stmts()" for PM and included
 *                          "include/pm_defs.h"
 *  01-May-90   ALEX    Added code in routines "mux_conn_stmts()" and "mux_conn_
 *                          stmts()" to send an action packet to the PM in add-
 *                          iton to the one already sent to the DUT.
 *                      Also included a new header file "tm_bidir.h".
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *                      Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to
 *                          find which statements require more than one USE stmt
 *                          when we will implement it. Delete this comment after
 *                          implementation.
 *------------------------------------------------------------------------------
 *------------------------------------------------------------------------------
 *  20-Oct-89   ALEX    In routines "sgpib_lstn_stmts()" and "gpib_lstn_stmts"
 *                          removed "fp1 = fill_fp (FOR_DEFAULT, NULL);" and
 *                          added BOOL "default_opt" which if set we append a
 *                          word NULL in "fp->elist->next" to avoid problems
 *                          with the "fill_ap_wrt()" calculating the ap length.
 *  19-Jan-89   DAW     Cleaned up include list.
 *  22-Nov-88   DAW     Changed include of dsp_options.h to dp_ap_const.h. 
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *                          Added wait procedure moved from GBL_STMTS.C.
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                          because the device number is no longer a 
 *                          parameter to be passed to these routines.
 *  12-Jul-88   DAW     Changed cbits_read_stmts (dev, s) to 
 *                          cbits_read_stmts (s).
 *                      Changed rs_read_stmts (dev, s, t) to 
 *                          rs_read_stmts (s, t).
 *  14-Jun-88   DAW     Changed xxxx_set_stmts (dev, s) to
 *                          xxxx_set_stmts (s).
 *  14-Jun-88   DAW     Fixed bug in sync_conn_stmts.  
 *  08-Jun-88   DAW     Cleaned up code and routine headers.
 *                      Changed xxxx_init_stmts (dev, s) to 
 *                          xxxx_init_stmts (s).
 *  12-May-88   DAW     Added Header.
 *                      Added cbits_clr_stmts routine.
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/pps_opcodes.h"
#include "include/misc_stmts.h"

#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/ipcm.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/saps.h"
#include "include/sync_ops.h"
#include "include/sysgpib.h"
#include "include/ph_ops.h"
#include "include/tsc_subs.h" 
#include "include/environment.h"
#include "include/wbs_fcttab.h"

#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/dsp_subs.h"
#include "include/dp_subs.h"
#include "include/wbs_stmts.h"
#include "include/rf3g_fcttab.h"
#include "include/bif.h"
#include "include/decs.h"
#include "include/iostmt.h"
#include "include/sbif.h"
#include "include/pps_stmts.h"
#include "include/streq.h"

#include "include/expr.h"

 
/*------------------------------------------------------------------------------
 *         OUCH! 
 *  DAW found this definition in rs_write_stmts (). 
 *      It is used in lstn_stmts (). 
 *------------------------------------------------------------------------------
 */
#define PHG_DEF_END  0

/*------------------------------------------------------------------------------
 *  Temporary until ph_ops.h includes rs232 stuff
 *------------------------------------------------------------------------------
 */
#define RS_OPEN               17

/*------------------------------------------------------------------------------
 *  GPIB definitions for GLBIF shared and head GPIBs
 *------------------------------------------------------------------------------
 */
#define SHARED 0
#define HEAD   1

/*-p-***************************************************************************
 *                             RS232 Instructions                              *
 *******************************************************************************
 */

/*-f-   VOID rs_set_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set rs232 ..." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID rs_set_stmts (STMT    *s)
    { 
    FP_LIST     *fp1;
    FP_LIST     *fp2;
    E_LIST      *el;

    if (found_id ("default"))
        {
        need_id ("line");
        need (K_TO);               
        el = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SET_CHN, el), fp_end);
        }

    else if (found_id ("delete"))
        {
        need_id ("char");
        need (K_TO);               
        el = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SET_ERASE, el), fp_end);
        }

    else if (found_id ("record"))   
        {
        need_id ("terminator");
        need (K_TO);               
        el = get_elist (long_typ);    
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SET_TERM, el), fp_end);
        }

    else    
        {
        fp2 = fill_fp (CNFG, (E_LIST *)NULL);
        if (found_id ("speed"))
            {
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 4, fp_dev, fp2, fill_fp (BAUD, el), fp_end);
            }

        else if (found_id ("bpc"))   
            {
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 4, fp_dev, fp2, fill_fp (BPC, el), fp_end);
            }

        else if (found (K_STOP))   
            {
            need_id ("bits");
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 4, fp_dev, fp2, fill_fp (STOP, el), fp_end);
            }

        else if (found_id ("parity"))
            {
            need (K_TO);               
            fp1 = fill_fp (PARITY, (E_LIST *)NULL);

            if (found_id ("even"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (1, (E_LIST *)NULL), fp_end);

            else if (found_id ("odd"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (2, (E_LIST *)NULL), fp_end);

            else if (found_id ("none"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (3, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'even', 'odd', or 'none'");
            }

        else if (found_id ("modem"))
            {
            need (K_TO);               
            fp1 = fill_fp (MOD, (E_LIST *)NULL);

            if (found_id ("half"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (1, (E_LIST *)NULL), fp_end);

            else if (found_id ("full"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (2, (E_LIST *)NULL), fp_end);

            else if (found_id ("rts_cts"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (3, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'half', 'full', or 'rts_cts'");
            }

        else if (found_id ("line"))
            {
            need_id ("control");
            need (K_TO);               
            fp1 = fill_fp (LINE, (E_LIST *)NULL);

            if (found_id ("none"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (1, (E_LIST *)NULL), fp_end);

            else if (found_id ("xon_xoff"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (2, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'none' or 'xon_xoff'");
            }

        else if (found_id ("echo"))
            {
            fp1 = fill_fp (ECHO, (E_LIST *)NULL);
            if (found_id ("off"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (1, (E_LIST *)NULL), fp_end);

            else if (found_id ("on"))
                fill_ap_wrt (s, 5, fp_dev, fp2, fp1, fill_fp (2, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off' or 'on'");
            }

        else 
            p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set rs232...");
        }

    return;
    }

/*-h-   VOID rs_open_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "open..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID rs_open_stmts (STMT    *s)
    { 


    fill_ap_wrt (s, 3, fp_dev, fill_fp (OPN_CHN, (E_LIST *)NULL), fp_end);
    return;
    }

/*-f-   VOID rs_close_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "close..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID rs_close_stmts (STMT    *s)
    { 


    fill_ap_wrt (s, 3, fp_dev, fill_fp (CLS_CHN, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID rs_read_stmts (s, t) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "read..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID rs_read_stmts (STMT *s, LEX_VAL )
    { 
    LVAL        lval;
    FP_LIST     *fp;

    if (found_id ("record"))
        {
        need_id ("into"); 
        get_lval (&string_typ, &lval, DEFAULT_TC);
        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_STRING, 4, &lval);
        fp = fill_fp (RD_LN, (E_LIST *)NULL);
        }

    else if (found_id ("char"))   
        {
        need_id ("into"); 
        get_lval (&word_typ, &lval, DEFAULT_TC);
        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
        fp = fill_fp (RD_CHR, (E_LIST *)NULL);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'record' or 'char'");

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-h-   VOID rs_write_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "write..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID rs_write_stmts (STMT    *s)
    { 
    FP_LIST     *fp;
    E_LIST      *el;
    E_LIST      *elstr;

    if (found_id ("record"))
        {
        need_id ("with"); 
        elstr = get_elist (string_typ);    
        if (elstr->expr->e_type != L_SCON)
            {
            elstr->flags = VD_DATA;
            fp = fill_fp (WR_LN_VAR, elstr);
            }

        else   
            fp = fill_fp (WR_LN_FIX, elstr);
        }

    else if (found_id ("char"))   
        {
        need_id ("with"); 
        el = get_elist (word_typ);
        fp = fill_fp (WR_CHR, el);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'record' or 'char'");

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                SYNC PANEL Instructions                                      *
 *******************************************************************************
 */

/*-f- PRIVATE  VOID sync_ss_stmts (s, op) ......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *      WORD         op         - the function opcode to use                   :
 *                                                                             :
 *      Parses a "|load | sync port ..." test statement and returns it         :
 *                |store|                                                      :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE VOID sync_ss_stmts (STMT *s, WORD op)
    { 
    E_LIST      *tmp_el;
    E_LIST      *p_el;
    E_LIST      *ss_el;
    FP_LIST     *fp;

    need_id ("port");

    if (found_id ("state"))
        {
        p_el = fill_set_elist (MAX_SYNC_PORTS, (LWORD)(~((~0) << (MAX_SYNC_PORTS))));
        }
    else
        {
        tmp_el = get_elist (set_int_typ);
        
        if (tmp_el->expr->typ.base_typ != ST_SET)
            {
                /* NOTE:
                 *      The following code is a copy of that from pm_stmts.c;
                 *      I do not see how/where the tmp_el gets deallocated!!!
                 */
            p_el = (E_LIST *) calloc(1, sizeof (E_LIST));
            p_el->expr = convert_int_to_set (tmp_el->expr);
            p_el->size = MAX_SYNC_PORTS;
            }
        else
            {
            p_el = tmp_el;
            p_el->size = MAX_SYNC_PORTS;
            }
        need_id ("state");
        }
    ss_el = get_elist (word_typ);
    tsc_append_el (&ss_el, p_el);
    fp = tsc_build_fp (op, ss_el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
    }

/*-f-   VOID sync_conn_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "connect dut to pm..." test statement and returns it          :
 *                                                                             :
 *.............................................................................:
 */
VOID sync_conn_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    WORD        code;


    need_id ("port");
    el = get_elist (int_typ);
    need (K_TO);

    if (found_id ("pm"))
        {
        if (found (K_CLOCK))
            code = SYNC_CLK_CONNECT;

        else
            {
            need_id ("event");
            code = SYNC_EVT_CONNECT;
            }
        }   

    else    
        {
        need_id ("trigger");
        code = SYNC_TRIG_CONNECT;
        }

    ell         = get_elist (int_typ);
    ell->next   = el;

    fill_ap_wrt (s, 3, fp_dev, fill_fp (code, ell), fp_end);
    return;
    }

/*-f-   VOID sync_clr_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "disconnect dut from pm..." test statement and returns it     :
 *                                                                             :
 *.............................................................................:
 */
VOID sync_clr_stmts (STMT    *s)
    { 
    E_LIST      *el;

    need_id ("port");
    el = get_elist (int_typ);

    fill_ap_wrt (s, 3, fp_dev, fill_fp (SYNC_CLEAR, el), fp_end);
    return;
    }

/*-f-   VOID sync_load_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "load sync port ..." test statement and returns it            :
 *                                                                             :
 *.............................................................................:
 */
VOID sync_load_stmts (STMT    *s)
    { 
    sync_ss_stmts (s, TM_RESTORE_STATE);
    }

/*-f-   VOID sync_pulse_stmts (s) ..............................................
 *                                                                             : 
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *                                                                             :
 *      Parses a "pulse sync port..." test statement and returns it            :
 *.............................................................................:
 */
VOID sync_pulse_stmts (STMT    *s)
    { 
    E_LIST      *el;


    need_id ("port");
    need_id ("trigger");
    el = get_elist (int_typ);

    fill_ap_wrt (s, 4, fp_dev, fill_fp (SYNC_TRIGGER, el), fill_fp (TRIG_PULSE, (E_LIST *)NULL), fp_end);
    return;
    }

/*-f-   VOID sync_set_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set sync port..." test statement and returns it              :
 *                                                                             :
 *.............................................................................:
 */
VOID sync_set_stmts (STMT    *s)
    { 
    E_LIST      *el;


    need_id ("port");
    if (found_id ("trigger"))
        {
        el = get_elist (int_typ);
        fill_ap_wrt (s, 4, fp_dev, fill_fp (SYNC_TRIGGER, el), 
                                        fill_fp (TRIG_ON, (E_LIST *)NULL), fp_end);
        }
    else if (found_id ("stored"))
        {
        need_id ("state");
        need_id ("size");
        need (K_TO);
        el = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TM_ALLOT_SS, el), fp_end);
        }
    else if (found_id ("debug"))
        {
        need_id ("flag");
        if (found_id ("on"))
            {
            el = fill_int_elist (ST_WORD, 1);
            }
        else if (found_id ("off"))
            {
            el = fill_int_elist (ST_WORD, 0);
            }
        else if (found (K_TO))
            {
            el = get_elist (word_typ);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'on', 'off' or 'to'");
            }
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TM_SET_DEBUG_FLAG, el), fp_end);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'trigger', 'stored' or 'debug'");
        }
    return;
    }

/*-f-   VOID sync_rst_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "reset sync port..." test statement and returns it            :
 *                                                                             :
 *.............................................................................:
 */

VOID sync_rst_stmts (STMT    *s)
    { 
    E_LIST      *el;


    need_id ("port");
    need_id ("trigger");
    el = get_elist (int_typ);

    fill_ap_wrt (s, 4, fp_dev, fill_fp (SYNC_TRIGGER, el), 
                    fill_fp (TRIG_OFF, (E_LIST *)NULL), fp_end);
    return;
    }

/*-f-   VOID sync_store_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "store sync port ..." test statement and returns it           :
 *                                                                             :
 *.............................................................................:
 */
VOID sync_store_stmts (STMT    *s)
    { 
    sync_ss_stmts (s, TM_STORE_STATE);
    }

/*-p-***************************************************************************
 *                          SYSTEM GPIB Instructions                           *
 *******************************************************************************
 */

/*-h-   VOID sgpib_init_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "initialize system gpib" test statement and returns it        :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_init_stmts (STMT    *s)
    { 
    fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_INIT, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID sgpib_set_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set system gpib...." test statement and returns it           :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_set_stmts (STMT    *s)
    { 
    E_LIST      *el;
    WORD        code;

    if (found_id ("remote"))
        {
        need (K_ENABLE);
        if (found_id ("on"))
            code = SGP_EN_REMOTE;

        else   
            {
            need_id ("off");
            code = SGP_DIS_REMOTE;
            }

        fill_ap_wrt (s, 3, fp_dev, fill_fp (code, (E_LIST *)NULL), fp_end);
        }
       
    else       
        {
        need_id ("timeout");
        need (K_TO);
        el = get_elist (float_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_TIMEOUT, el), fp_end);
        }

    return;
    }

/*-h-   VOID sgpib_send_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "send system gpib...." test statement and returns it          :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_send_stmts (STMT    *s)
    { 
    E_LIST      *el;


    if (found_id ("untalk"))
        {
        need_id ("unlisten");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_UNT_UNL, (E_LIST *)NULL), fp_end);
        }
       
    else if (found_id ("trigger"))      
        {
        need (K_TO);
        need_id ("adr");
        el = get_sgpib_dev ();
        fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_TRIGGER, el), fp_end);
        }

    else if (found_id ("device"))      
        {
        need (K_CLEAR);
        if (found (K_TO))
            {
            need_id ("adr");
            el = get_sgpib_dev ();
            fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_SEL_DEV_CLR, el), fp_end);
            }

        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_DEV_CLR, (E_LIST *)NULL),  fp_end);
        }

    return;
    }

/*-h-   VOID sgpib_poll_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "poll system gpib...." test statement and returns it          :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_poll_stmts (STMT    *s)
    { 
    E_LIST      *el;
    LVAL        lval;


    need_id ("adr");
    el = get_sgpib_dev ();

    need_id ("into");
    get_lval (&wd_array_typ, &lval, SCALAR);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
    fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_POLL, el), fp_end);

    return;
    }

/*-h-   VOID sgpib_get_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "get system gpib...." test statement and returns it           :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_get_stmts (STMT    *s)
    { 
    E_LIST      *el;
    LVAL        lval;


    need_id ("service");
    need_id ("request");

    if (found_id ("from"))
        {
        need_id ("adr");
        el = get_sgpib_dev ();
        }

    else   
        el = fill_int_elist (ST_WORD, DEV_ALL);

    need_id ("into");
    get_lval (&bool_array_typ, &lval, SCALAR);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
    fill_ap_wrt (s, 3, fp_dev, fill_fp (SGP_SRQ, el), fp_end);

    return;
    }

/*-h-   VOID sgpib_talk_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             : 
 *      Parses a "talk system gpib...." test statement and returns it          :
 *                                                                             :
 *.............................................................................:
 */
VOID sgpib_talk_stmts (STMT    *s)
    { 
    E_LIST      *elstr;
    E_LIST      *el;
    E_LIST      *ell;
    WORD        code;


    need_id ("adr");
    el = get_sgpib_dev ();

    need_id ("with");
    elstr = get_elist (string_typ);    

    if (elstr->expr->e_type != L_SCON)
        {
        code = SGP_TALK_SAP;
        elstr->flags = VD_DATA;
        }

    else
        code = SGP_TALK;

    elstr->next = el;

    if (found (K_END))
        ell = fill_int_elist (ST_WORD, SEND_END);

    else   
        ell = fill_int_elist (ST_WORD, SEND_NO_END);

    ell->next = elstr;
        
    fill_ap_wrt (s, 3, fp_dev, fill_fp (code, ell), fp_end);
       
    return;
    }

/*-h-   VOID sgpib_lstn_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "lstn system gpib...." test statement and returns it          :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  20-Oct-89   ALEX    Removed "fp1 = fill_fp (FOR_DEFAULT, NULL);" and added :
 *                      BOOL "default_opt" which if set we append a word NULL  :
 *                      in "fp->elist->next" to avoid problems with the        :
 *                      "fill_ap_wrt()" calculating the action packet length.  :
 *.............................................................................:
 */
VOID sgpib_lstn_stmts (STMT    *s)
    { 
    LVAL         lval;
    BOOL         default_opt = YES; /* Introduced by ALEX to fix opcode problem */
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;

    el = (E_LIST *)NULL;
    fp = fp1 = (FP_LIST *)NULL;

    need_id ("adr");
    fp  = fill_fp (SGP_LISTEN, get_elist (word_typ));

/*  NOTE: ALEX removed this for FOR_DEFAULT = 0 and the "fill_ap_wrt()" routine
 *        calculates ap_len as long as the opcode is non-zero!
 *
 *    fp1 = fill_fp (FOR_DEFAULT, NULL);
 */

    if (found_id ("until"))
        {
        default_opt = NO;

        if (found (K_END))
            {
            fp1 = fill_fp (FOR_END, (E_LIST *)NULL);
            }

        else    
            {
            need_id ("char");
            el          = get_elist (string_typ);
            el->flags   = VD_DATA;
            fp1         = fill_fp (FOR_STRING, el);
            }
        }   

    else if (found (K_FOR))   
        {
        default_opt = NO;

        el = get_elist (int_typ);

        if ((found_id ("bytes")) || (found_id ("byte")))
            fp1 = fill_fp (FOR_COUNT, el);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }

    if (default_opt)
        fp->elist->next = fill_int_elist (ST_WORD, 0);

    need_id ("into");
    need_lval (&string_typ, &lval);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_STRING, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }


/*-p-***************************************************************************
 *                             GPIB Instructions                               *
 *******************************************************************************
 */

/*-f-   VOID gpib_stmts (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "gpib..." test statement and returns it                       :
 *                                                                             :
 *SYN:USR: gpib talk to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... |<farray>| [upto <lexpr> bytes] |[end]|
 *SYN:USR:         |<larray>|         
 *SYN:USR:         |<warray>|  
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: gpib listen to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... for <lexpr> bytes into |<farray>| unlisten |on |
 *SYN:USR:                                |<larray>|          |off|
 *SYN:USR:                                |<warray>|  
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: gpib listen to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... until |char <strvar>| into |<farray>| unlisten |on |
 *SYN:USR:               |end          |      |<larray>|          |off|
 *SYN:USR:                                    |<warray>|  
 *SYN:USR: 
 *SYN:USR: 
 *.............................................................................:
 */
VOID gpib_stmts (STMT    *s)
    { 
    LEX_VAL     t;
    LVAL        lval;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;
    E_LIST      *elll;
    E_LIST      *eldata = (E_LIST *)NULL;
    E_LIST      *el_len = (E_LIST *)NULL;
    E_LIST      *el_ref = (E_LIST *)NULL;
    LWORD       data_len;
    LCOUNT      fp1_type;
    int         bin_for_val_flag = FALSE;


    fp_dev = fill_fp (TM_USER_GPIB, (E_LIST *)NULL);
    s->typ.write_ap.device = TM_USER_GPIB;   

    if (found_id ("init"))
        {
        fp = fill_fp (GP_INIT, (E_LIST *)NULL);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else if (found (K_TALK))
        {
        need (K_TO);
        need_id ("adr");
        ell = el = get_elist (word_typ);

        while ((t = get_tok ()) == O_COMMA)
            ell = (ell->next = get_elist (word_typ));

        ell->next = 0;
        back_tok (t);   
        need_id ("with");
        
        if ( found_id ("binary") )
          {
            need_id ("data");
            
            ell          = fill_int_elist (ST_WORD, GP_BIN_TALK);

            eldata       = (E_LIST *) calloc (1, sizeof (E_LIST));
            eldata->expr = get_expr (int_flt_array_typ, ANY_ARRAY);

            if (eldata->expr->e_type != L_SCON)
              {
                el_ref        = fill_int_elist (ST_WORD, YES); 
                eldata->flags = VD_DATA;
              }
            else   
              {
                el_ref = fill_int_elist (ST_WORD, NO); 
              }

            /* Size of the array in bytes...
             */
            data_len = (eldata->expr->typ.dim->hi) * (eldata->expr->typ.dim->size);

            if ( found_id ("upto") )
              {
                el_len = get_elist ( lword_typ );
                need_id ("bytes");

                switch (el_len->expr->e_type) 
                    { 
                    /* Only test 'upto' value for literals and constants as we
                     * know these values at run time. Variables are only known
                     * at run time, so we cannot test them here...
                     */
                    case L_ICON: 
                    case L_WCON: 
                    case L_UCON: 
                        if ( 0 >= el_len->expr->value.vals.val )
                          {
                            p_error (GENERIC, "Specified 'upto' value must be greater than zero");
                          }

                        if ( data_len < el_len->expr->value.vals.val )
                          {
                            p_error (GENERIC, "Specified 'upto' value may not be greater than the 'data' array size");
                          }
                        break;

                    default:
                        break;
                    }
              }
            else
              {
                el_len = fill_int_elist ( ST_LWORD, data_len );
              }

            ell->next    = el_ref;
            el_ref->next = el_len;
            el_len->next = eldata;
          }
        else
          {
            /* STRING talk, backwards compatible with old VTI programs...
             */
            eldata = get_elist (string_typ);    

            if (eldata->expr->e_type != L_SCON)
              {
                ell           = fill_int_elist (ST_WORD, YES); 
                eldata->flags = VD_DATA;
              }
            else   
              ell = fill_int_elist (ST_WORD, NO); 
            
            ell->next = eldata;
          }

        fp = fill_fp (GP_TALK, el);
        
        if (found (K_END))
            elll = fill_int_elist (ST_WORD, GP_END);

        else
            elll = fill_int_elist (ST_WORD, GP_NO_END);

        eldata->next = elll;
        fp1          = fill_fp (GP_EOL, ell);
               
        fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
        }

    else if (found_id ("device"))
        {
        need (K_CLEAR);
        if (found_id ("adr"))
            {
            ell = el = get_elist (word_typ);

            while ((t = get_tok ()) == O_COMMA)
                ell = (ell->next = get_elist (word_typ));

            ell->next = 0;
            back_tok (t);   

            fp  = fill_fp (GP_SDCL, el);
            fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);

            fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
            }

        else    
            {
            fp = fill_fp (GP_DCL, (E_LIST *)NULL);
            fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
            }
        }

    else if (found (K_LISTEN))
        {
        need (K_TO);
        need_id ("adr");
        fp  = fill_fp (GP_LISTEN, get_elist (word_typ));
        fp1 = fill_fp (DEFAULT, (E_LIST *)NULL);

        if (found_id ("with"))
            {
            el   = (E_LIST *)NULL;
            ell  = (E_LIST *)NULL;
            elll = (E_LIST *)NULL;

            need_id ("binary");
            need_id ("data");

            if (found_id ("until"))
                {
                if (found (K_END))
                    {
                    fp1_type = BIN_EOI_FLAG;
                    }

                else    
                    {
                    need_id ("char");
                    el = get_elist (string_typ);

                    if (el->expr->e_type != L_SCON)
                        el->flags = VD_DATA;

                    fp1_type = BIN_EOS_CHARACTER;
                    }
                }   

            else if (found (K_FOR))   
                {
                bin_for_val_flag = TRUE;
                el = get_elist (lword_typ);
                if ( 0 >= el->expr->value.vals.val )
                  {
                  p_error (GENERIC, "Specified 'for' value must be greater than zero");
                  }

                else if (found_id ("bytes"))
                    fp1_type = BIN_COUNT_BYTES;

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'bytes'");
                }

            need_id ("into");

            need_lval (&int_flt_array_typ, &lval, ANY_ARRAY);
            
            /* Size of the array in bytes... 
             */
            data_len = (lval.typ.dim->hi) * (lval.typ.dim->size);

            if ( NULL == el )
                {
                el = fill_int_elist (ST_LWORD, data_len);
                }
            else
                {
                if ((  TRUE   == bin_for_val_flag ) &&
                    (( L_ICON == el->expr->e_type ) ||
                     ( L_WCON == el->expr->e_type ) ||
                     ( L_UCON == el->expr->e_type )))
                    {
                    if ( data_len < el->expr->value.vals.val )
                      {
                      p_error (GENERIC, "Specified 'for' value may not be greater than 'into' array size");
                      }
                    }

                if (BIN_COUNT_BYTES != fp1_type)
                    {
                    ell      = fill_int_elist (ST_LWORD, data_len);
                    el->next = ell;
                    }
                }

            need_id ("unlisten");
            if (found_id ("on"))
                {
                elll = fill_int_elist (ST_WORD, TRUE);

                if (NULL == ell)
                    {
                    el->next  = elll;
                    }
                else
                    {
                    ell->next = elll;
                    }
                }
            else if (found_id ("off"))
                {
                elll = fill_int_elist (ST_WORD, FALSE);

                if (NULL == ell)
                    {
                    el->next  = elll;
                    }
                else
                    {
                    ell->next = elll;
                    }
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'on' or 'off'");
                }

            fp1 = fill_fp (fp1_type, el);

            s->cont = new_stmt();

            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
            fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
            }
        else
            {
            /* STRING listen, backwards compatible with old VTI programs...
             */
            if (found_id ("until"))
                {
                if (found (K_END))
                    fp1 = fill_fp (EOI_FLAG, (E_LIST *)NULL);
    
                else    
                    {
                    need_id ("char");
                    el = get_elist (string_typ);
    
                    if (el->expr->e_type != L_SCON)
                        el->flags = VD_DATA;
    
                    fp1 = fill_fp (EOS_CHARACTER, el);
                    }
                }   
    
            else if (found (K_FOR))   
                {
                el = get_elist (word_typ);
                if ((found_id ("bytes")) || (found_id ("byte")))
                    fp1 = fill_fp (COUNT_BYTES, el);
    
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'byte' or 'bytes'");
                }
    
            need_id ("into");
            need_lval (&string_typ, &lval);
            s->cont = new_stmt();
    
            fill_ap_rd (s->cont, RD_STRING, 4, &lval);
            fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
            }
        }

    else if (found_id ("remote"))
        {
        need (K_ENABLE);
        if (found_id ("on"))
            fp = fill_fp (GP_REN, (E_LIST *)NULL);

        else if (found_id ("off"))   
            fp = fill_fp (GP_RDIS, (E_LIST *)NULL);

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'off'");

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else if (found_id ("timeout"))
        {
        need (K_TO);
        el  = get_elist (float_typ);
        fp  = fill_fp (GP_TIMEOUT, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else if (found_id ("trigger"))
        {
        need_id ("adr");
        ell = el = get_elist (word_typ);

        while ((t = get_tok ()) == O_COMMA)
            ell = (ell->next = get_elist (word_typ));

        ell->next = 0;
        back_tok (t);   

        fp  = fill_fp (GP_TRIGGER, el);
        fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
        fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
        }

    else if (found_id ("untalk"))
        {
        need_id ("unlisten");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (GP_UNT_UNL, (E_LIST *)NULL), fp_end);
        }

    else
        p_error (UNKNOWN_STMT, curval.vals.id); 

    return;
    }

/*-h-   VOID talk_stmts (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "talk to ph gpib..." test statement and returns it            :
 *                                                                             :
 *.............................................................................:
 */
VOID talk_stmts (STMT    *s)
    { 
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *elstr;
    WORD        con_list, code;


    need (K_GPIB);
    need_id ("adr");
    el = get_list ();

/*    if (el->expr->e_type != X_LISTCON)
        {
        con_list = NO;
        el->flags = VD_DATA;
        }

    else    ******TEMPORARY ********/
        con_list = YES;

    need_id ("with");
    elstr = get_elist (string_typ);    

    if (elstr->expr->e_type != L_SCON)
        {
        code            = (con_list ? PHG_CV_TALK : PHG_TALK);
        elstr->flags    = VD_DATA;
        }

    else
        code = (con_list ? PHG_CC_TALK : PHG_VC_TALK);

    el->next    = elstr;
    fp          = fill_fp (code, (E_LIST *)NULL);

    if (found (K_END))
        fp1 = fill_fp (PHG_EOI, el);

    else
        fp1 = fill_fp (PHG_NO_EOI, el);

    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }

/*-h-   VOID lstn_stmts (s) ....................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "lstn..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID lstn_stmts (STMT    *s)
    { 
    LVAL        lval;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;

    need (K_GPIB);
    need_id ("adr");

    el  = get_elist (word_typ);
    fp  = fill_fp (PHG_LISTEN, el);
    fp1 = fill_fp (DEFAULT, (E_LIST *)NULL);

    if (found_id ("until"))
        {
        if (found (K_END))
            fp1 = fill_fp (PHG_END, (E_LIST *)NULL);

        else    
            {
            need_id ("char");
            fp1 = fill_fp (PHG_EOS, get_elist (word_typ));
            }
        }   

    else if (found (K_FOR))   
        {
        ell = get_elist (word_typ);
        if ((found_id ("bytes")) || (found_id ("byte")))
            fp1 = fill_fp (PHG_COUNT, ell);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }

    else
        fp1 = fill_fp (PHG_DEF_END, (E_LIST *)NULL);

    need_id ("into");
    get_lval (&string_typ, &lval, DEFAULT_TC);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_STRING, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }



/*-p-***************************************************************************
 *                        GPIB Instructions II                                 *
 *******************************************************************************
 */

/*-h-   VOID gpib_init_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "initialize gpib" test statement and returns it               : 
 *                                                                             :
 *.............................................................................:
 */                  
VOID gpib_init_stmts (STMT    *s)
    {
    WORD        code = GP_INIT;
    
    if (found_id ("shared"))
        code = GP_INIT;
    else if (found_id ("head"))
        code = GP_INIT_HEAD;
    
    fill_ap_wrt (s, 3, fp_dev, fill_fp (code, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID gpib_set_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set gpib...." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_set_stmts (STMT    *s)
    { 
    E_LIST      *el;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;
    
    if (found_id ("remote"))
        {
        need (K_ENABLE);
        if (found_id ("on"))
	    {
	    if (which_gpib == SHARED)
	        code = GP_REN;
	    else
	        code = GP_REN_HEAD;
	    }
        else if (found_id ("off"))
	    {
	    if (which_gpib == SHARED)
	        code = GP_RDIS;
	    else
	        code = GP_RDIS_HEAD;
	    }

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'off'");

        fill_ap_wrt (s, 3, fp_dev, fill_fp (code, (E_LIST *)NULL), fp_end);
        }
    
    else if (found_id ("address"))
        {
	need (K_TO);
	el = get_elist (word_typ);
	if (which_gpib == SHARED)
	        code = GP_ADDR;
	    else
	        code = GP_ADDR_HEAD;
        fill_ap_wrt (s, 3, fp_dev, fill_fp (code, el), fp_end);
	}
    
    else if (found_id ("timeout"))
        {
        need (K_TO);
        el = get_elist (float_typ);
	if (which_gpib == SHARED)
	        code = GP_TIMEOUT;
	    else
	        code = GP_TIMEOUT_HEAD;
        fill_ap_wrt (s, 3, fp_dev, fill_fp (code, el), fp_end);
        }

    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'remote' or 'timeout'");
        }

    return;
    }

/*-h-   VOID gpib_send_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "send gpib...." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_send_stmts (STMT    *s)
    { 
    LEX_VAL     t;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;
    
    if (found_id ("untalk"))
        {
        need_id ("unlisten");
	if (which_gpib == SHARED)
	    code = GP_UNT_UNL;
	else
	    code = GP_UNT_UNL_HEAD;
	
        fill_ap_wrt (s, 3, fp_dev, fill_fp (code, (E_LIST *)NULL), fp_end);
        }
       
    else if (found_id ("trigger"))      
        {
        need (K_TO);
        need_id ("adr");
        ell = el = get_elist (word_typ);

        while ((t = get_tok ()) == O_COMMA)
            ell = (ell->next = get_elist (word_typ));

        ell->next = 0;
        back_tok (t);   

	if (which_gpib == SHARED)
	    code = GP_TRIGGER;
	else
	    code = GP_TRIGGER_HEAD;
	
        fp  = fill_fp (code, el);
        fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
        fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
        }

    else if (found_id ("device"))      
        {
        need (K_CLEAR);
        if (found (K_TO))
            {
            need_id ("adr");
            ell = el = get_elist (word_typ);

            while ((t = get_tok ()) == O_COMMA)
                ell = (ell->next = get_elist (word_typ));

            ell->next = 0;
            back_tok (t);   

	    if (which_gpib == SHARED)
	        code = GP_SDCL;
	    else
	        code = GP_SDCL_HEAD;
	    
            fp  = fill_fp (code, el);
            fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
            fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
            }

        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (GP_DCL, (E_LIST *)NULL),  fp_end);
        }

    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'device', 'trigger', or 'untalk'");
        }

    return;
    }


/*-h-   VOID gpib_poll_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "poll gpib...." test statement and returns it                 :
 *                                                                             :
 *      poll gpib [head] adr <wexpr> into <wexpr>                              :
 *.............................................................................:
 */
VOID gpib_poll_stmts (STMT    *s)
    { 
    LVAL         lval;
    FP_LIST     *fp;
    WORD        code;
    WORD        which_gpib = SHARED;


    /* Initialize */
    fp = (FP_LIST *)NULL;

    /* [head]  First Argument */
    if (found_id ("head"))
        which_gpib = HEAD;

    /* Compose an action packe */
    need_id ("adr");

    if (which_gpib == SHARED)
        code = GP_POLL;
    else
        code = GP_POLL_HEAD;
    
    fp  = fill_fp (code, get_elist (word_typ));

    /* Write action packet */
    fill_ap_wrt (s, 3, fp_dev, fp,  fp_end);

    /* Read Value into variable */
    need_id ("into");
    need_lval (&word_typ, &lval);
    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(WORD), &lval);

    return;
    }


/*-h-   VOID gpib_get_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "get gpib...." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_get_stmts (STMT    *s)
    { 
    E_LIST      *el;
    LVAL        lval;


    need_id ("service");
    need_id ("request");

    if (found_id ("from"))
        {
        need_id ("adr");
        el = get_sgpib_dev ();
        }

    else   
        el = fill_int_elist (ST_WORD, DEV_ALL);

    need_id ("into");
    get_lval (&bool_array_typ, &lval, SCALAR);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fill_fp (SGP_SRQ, el), fp_end);

    return;
    }

/*-h-   VOID gpib_talk_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "talk gpib...." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_talk_stmts (STMT    *s)
    { 
    LEX_VAL     t;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;
    E_LIST      *elll;
    E_LIST      *elstr;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;

    need_id ("adr");
    ell = el = get_elist (word_typ);

    while ((t = get_tok ()) == O_COMMA)
        ell = (ell->next = get_elist (word_typ));

    ell->next = 0;
    back_tok (t);   
    need_id ("with");
    elstr = get_elist (string_typ);    

    if (elstr->expr->e_type != L_SCON)
        {
        ell             = fill_int_elist (ST_WORD, YES); 
        elstr->flags    = VD_DATA;
        }

    else   
        ell = fill_int_elist (ST_WORD, NO); 

    ell->next   = elstr;
    
    if (which_gpib == SHARED)
        code = GP_TALK;
    else
        code = GP_TALK_HEAD;
    
    fp          = fill_fp (code, el);

    if (found (K_END))
        elll = fill_int_elist (ST_WORD, GP_END);

    else
        elll = fill_int_elist (ST_WORD, GP_NO_END);

    elstr->next = elll;

    fp1         = fill_fp (GP_EOL, ell);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }


/*-h-   VOID gpib_lstn_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "lstn gpib...." test statement and returns it                 :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  20-Oct-89   ALEX    Removed "fp1 = fill_fp (DEFAULT, NULL);" and added     :
 *                      BOOL "default_opt" which if set we append a word NULL  :
 *                      in "fp->elist->next" to avoid problems with the        :
 *                      "fill_ap_wrt()" calculating the action packet length.  :
 *.............................................................................:
 */
VOID gpib_lstn_stmts (STMT    *s)
    { 
    LVAL         lval;
    BOOL         default_opt = YES; /* Introduced by ALEX to fix opcode problem */
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;
    
    el = (E_LIST *)NULL;
    fp = fp1 = (FP_LIST *)NULL;

    need_id ("adr");

    if (which_gpib == SHARED)
        code = GP_LISTEN;
    else
        code = GP_LISTEN_HEAD;
    
    fp  = fill_fp (code, get_elist (word_typ));

/*  NOTE: ALEX removed this for FOR_DEFAULT = 0 and the "fill_ap_wrt()" routine
 *        calculates ap_len as long as the opcode is non-zero!
 *
 *    fp1 = fill_fp (DEFAULT, NULL);
 */

    if (found_id ("until"))
        {
        default_opt = NO;

        if (found (K_END))
            fp1 = fill_fp (EOI_FLAG, (E_LIST *)NULL);

        else    
            {
            need_id ("char");
            el          = get_elist (string_typ);
            if (el->expr->e_type == L_SCON)
                p_error (MISSING_TOK, "literal string", "string expression");
            el->flags   = VD_DATA;
            fp1         = fill_fp (EOS_CHARACTER, el);
            }
        }   

    else if (found (K_FOR))   
        {
        default_opt = NO;

        el = get_elist (word_typ);

        if ((found_id ("bytes")) || (found_id ("byte")))
            fp1 = fill_fp (COUNT_BYTES, el);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }

    if (default_opt)
        fp->elist->next = fill_int_elist (ST_WORD, 0);

    need_id ("into");
    need_lval (&string_typ, &lval);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_STRING, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }

/*-h-   VOID gpib_pass_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "pass gpib...." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_pass_stmts (STMT    *s)
    { 
    LEX_VAL     t;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;
          
    need_id ("control");             	          
    need (K_TO);
    need_id ("adr");
    ell = el = get_elist (word_typ);

    while ((t = get_tok ()) == O_COMMA)
        ell = (ell->next = get_elist (word_typ));

    ell->next = 0;
    back_tok (t);   

    if (which_gpib == SHARED)
        code = GP_GIVE;
    else
        code = GP_GIVE_HEAD;
	
    fp  = fill_fp (code, el);
    fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }

/*-h-   VOID gpib_read_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read gpib...." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID gpib_read_stmts (STMT    *s)
    {
    LVAL        lval;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    WORD        code;
    WORD        which_gpib = SHARED;

    if (found_id ("shared"))
        which_gpib = SHARED;
    else if (found_id ("head"))
        which_gpib = HEAD;

    el = (E_LIST *)NULL;
    fp = fp1 = (FP_LIST *)NULL;

    if (which_gpib == SHARED)
        code = GP_READ;
    else
        code = GP_READ_HEAD;
    
    fp  = fill_fp (code, el);
    
    need_id ("control");
    need_id ("status");
    need_id ("into");
    
    need_lval (&string_typ, &lval);    
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_STRING, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }

/*-h-   VOID ocs_set_stmts (s) .................................................                                                
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set ocs ..." test statement and returns it                   :
 *                                                                             :
 *.............................................................................:
 */
VOID ocs_set_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    DIM_LIST    *dl;

    if (found_id ("tone"))
        {
        el = get_elist (word_typ);
        need (K_TO);

        ell         = get_elist (int_array_typ);
        el->next    = ell;

        if ( (dl = ell->expr->typ.dim) )
            {
            if ((dl->hi != 3) || dl->next || (dl->size != 4))
                p_error (MISSING_TOK, "something else", "integer array [3]");
            }
 
        else   
            p_error (MISSING_TOK, "something else", "integer array [3]");
 
        fill_ap_wrt (s, 3, fp_dev, fill_fp (OCS_SET_TONE, el), fp_end);
        }

    else if (found_id ("led"))   
        {
        if (found_id ("on"))
            fill_ap_wrt (s, 3, fp_dev, fill_fp (OCS_ON_LED, (E_LIST *)NULL), fp_end);

        else if (found_id ("off"))
            fill_ap_wrt (s, 3, fp_dev, fill_fp (OCS_OFF_LED, (E_LIST *)NULL), fp_end);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'off'");
        }

    /*
     *  NOTE:  There is no else option here because the ocs is actually a
     *      subset of the ph control and ph_set_stmts () is called directly
     *      after this routine as a part of the same case statement in
     *      test_statements ().  There is no way of determining whether the 
     *      device syntax was 'ocs' or 'ph' since the tokenizer returns the 
     *      same device number for both cases.
     */
 
    return;
    }

/*-h-   VOID wait_stmts (s) ....................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "WAIT FOR"
 *      SYNTAX : 
 *      1.  "wait for pm".
 *      6.  "wait for wbs <wbs_id> timeout <float>".
 *     10.  "wait for background"
 *
 *  REVISION HISTORY
 *  12-Sep-91   HCM     Added statement 5 (wbs syntax).
 *  08-May-90   ALEX    Added statement 2 (altered code on stmt 1 to make it).
 *..............................................................................
 */
VOID wait_stmts (STMT    *s)
    { 
           
    BOOL     secs_bool = NO;
    BOOL     timeout_bool = NO;
    E_LIST  *el;
    E_LIST  *el_wait;
    FP_LIST *fp;
    FP_LIST *fp_chan;
    FP_LIST *fp_wait;

    el = el_wait = (E_LIST *)NULL;
    fp = fp_chan = fp_wait = (FP_LIST *)NULL;

    /* The top level parsing is using streq instead of found_id because the
     *  search for dev already parsed the token
     */
    
    /*              STATEMENT 1
     *  WAIT FOR:   pm ;
     */
    if (streq ( curval.vals.id, "pm"))
        {
        /* Build the FP_LIST with the device to talk to, and set the device in
         * the statement (the rest was done in "test_statements()").
         */
        fp_dev = tsc_build_fp (TM_PACEMAKER, (E_LIST *)NULL);
        s->typ.write_ap.device = TM_PACEMAKER;   

        /*          STATEMENT 1
         */
        if (found(L_EOL))
            {
            fp = tsc_build_fp (PM_WAIT_SEQ, (E_LIST *)NULL);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
            }

        /*          STATEMENT 2
         *  WAIT FOR:   pm counter [timeout <float>] ;
         */
        else if (found_id("counter")) 
            {
            if (found_id("timeout"))
                el = tsc_get_el (float_typ, DEFAULT_TC);
            else if (found(L_EOL))
                el = tsc_fill_flt_el (ST_FLOAT, 1.0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'timeout' or 'end of line'");

            fp = tsc_build_fp (PM_WAIT_COUNT, el);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'counter' or 'end of line'");
        }

    /*              STATEMENT 6
     *  WAIT FOR:   wbs <wbs_id> timeout <float> ;
     */
    else if (streq ( curval.vals.id, "wbs"))
        {        
        s->typ.write_ap.device = TM_WBS;
        fp_dev = fill_fp (TM_WBS, (E_LIST *)NULL);
        check_cadence_dev (s,TM_WBS); 
     
        wbs_wait_stmts (s);
        }
    /* N.B.: moved rf3g to rf3g_stmts.c
       moved pps and cps to pps_stmts.c */

    /*              STATEMENT 10
     *  WAIT FOR:   background
     */
    else if (found_id("background"))
        {
        if (inside_queue_safe_scope)
            p_error(GEN_ERR_IN_Q_SAFE, "background waits");
            
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_WAIT_FOR_BACKGROUND, no_typ, (ARG_LIST *)NULL);
        }

     else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'pm', 'wbs' or 'background'");
       
     return;
    }

/*-h-   VOID set_next_stmts (s) .................................................                                                
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set next ..." test statement and returns it                   :
 *                                                                             :
 *.............................................................................:
 */
VOID set_next_stmts (STMT    *s)
    { 
    need (K_STOP);
    need (K_TO);
    found_id ("queue");
    
    if (found_id("retest"))
        {
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_SET_STOP_RETEST, no_typ, (ARG_LIST *)NULL);
        }
    else if (found (K_START))
        {
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_SET_STOP_RESTART, no_typ, (ARG_LIST *)NULL);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'retest' or 'start'");
    }

