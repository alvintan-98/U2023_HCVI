/*******************************************************************************
 * dp_form_subs.c - Parser subroutines for LTX2 DP test statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:
 *
 *  96-11-22    rtp     SPR 9577 HSDP Added clk_wr_cif_reg and clk_rd_cif_reg 
 *                      to read the registers on the MC_CIF
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  94-Apr-17	bsa	Used my time machine to get this file and change
 *			some minor stuff to make the gnu compiler happy.
 *  95-Jan-10   rtp     Fix error messages on set dp chan <wsl> ... and
 *                      set dp chan <wsl> mode to ...
 *  94-Apr-18   rtp     Allow chan, chans, or channels in read failing ...
 *  94-Apr-15   rtp     Change fault for not in correct mode to optional
 *                      ', logging error into <bool>' in instruction for digital dlog.
 *  94-Apr-14   rtp     Change counter to count in read failing syntax
 *  04-08-94    Ken     Added the instruction dp_read_failing_chans 
 *  93-Dec-21   RTP     Pass a flag to dp_hsc_read_stmts if ssd not hsc
 *  18-Aug-93   JEC     Modified dp_form_set_chan() and dp_form_set_rails() to
 *                      support signal guards.
 *  06-Jan-93   Dan     Added 'hsx_type' to call of dp_hsc_set_stmts().  This
 *                      will indicate whether the hsc or the ssd was specified.
 *   8-Dec-92   JEC     Added syntax "set dp chan <> test head reg extended to ...
 *                      for Hiper Pin Card.
 *  13-oct-92   SKIP    Fixed dp_form_set_marker(). I inadvertantly changed the
 *                      NULL terminating word on the varible length marker
 *                      function packet to 1. Changed  it back to 0, and changed
 *                      the number of chans field to 1 as I originally intended.
 *                      For SPR# 3260. 
 *  08-oct-92   SKIP    Modfied dp_form_set_marker() to use new opcode DP_CHAN_MARKER_ARR
 *                      instead of the old opcode DP_CHAN_MARKERS. Modfied 
 *                      dp_chan_set_rails() to use new opcode DP_CHAN_RAIL_ARR instead
 *                      of the old opcode DP_CHAN_RAILS. For SPR# 3260.
 *  01-Sep-92   SKIP    Modfied dp_form_set_calfactor(), and dp_form_read_calfactor()
 *                      to extract the DPC board type from the passed FP_LIST fp_chan 
 *                      and put it into the upper byte of list_flag field in the function
 *                      packet. For DP High Accuracy.
 *  09-Apr-92   Dan     Removed the SPG case from dp_form_set_device() and dp_form_read_device().
 *                      This was causing the debugger to crash if only 'set dp spg 1' was
 *                      compiled (spr2272).  Let the last 'else' case take care of it.
 *  92-Apr-09   RTP     Fixed bug in calling tsc_get_el with wd_lwd_array_typ
 *  92-Apr-06   RTP     Allow lword arrays in dp_form_read_memory and dp_form_set_memory
 *  17-Mar-91   SKIP    Fixed dp_form_set_marker() to or 0x100 with marker flags for
 *                      when data is an array. This was accedentily ommited in merging
 *                      with SR4.4.
 *  13-Mar-92   SKIP    Modified dp_form_set_marker(), and dp_form_set_rails() to
 *                      accept array data when channel membership is a list. Added
 *                      dp_form_read_trim() to support trim vernier residue readback.
 *                      Modfied dp_form_read_marker to pass the marker value as a value
 *                      from 1 to 8 to allow primary vernier and trim vernier residue
 *                      readback to use the same driver code. These enhancements are
 *                      for the digital accuary project in SR4.4. 
 *  05-Nov-91  judd	ANSI Task Force
 *  01-Nov-91  Wendy    Added include/streq.h
 *  24-Oct-91  Dan      Added support for HSC set/read statements
 *  11-Sep-91  Wendy    Added dp_read_head_count()
 *  15-May-91  Skip     Added increment of chan_id opcode for lists in dp_form_set_data_reg(),
 *                      dp_form_set_calfactor(),dp_form_read_calfactor(),and 
 *                      dp_form_read_marker().
 *  13-May-91  Dan      Fixed SPR #1081 in dp_form_conn_chan().
 *  06-May-91  Wendy    Fixed SPR #1004, & SPR#977 in dp_form_set_config().
 *  04-May-91  Wendy    Fixed SPR #1005 in dp_form_set_config() removed need (L_EOL).
 *  04-May-91  Dan      Added connections for TEACH & SPG SEND/RECV in dp_form_conn_chan ().
 *                      Added disconnection for SPG RECV_H/RECV_L in dp_form_dcon_chan ().
 *  28-Apr-91  Izzy     Commented out RD_LIST stuff from "dp_form_read_fail_flags()"
 *                          because the "rd_single_tm()" routine does not yet support it.
 *  25-Apr-91  Izzy     Added read dp chan failures ... syntax
 *  21-Apr-91  SKIP     Added dp_form_set_calfactor() adn dp_form_read_calfactor to
 *                      support new DP QUICK calibration syntax.
 *  20-Apr-91  SKIP     Modified dp_form_set_data_reg() to accept only a word array if 
 *                      <chan_id> is a list.  Set and word <chan_id> functions unchanged.
 *  20-Apr-91  SKIP     Added dp_form_read_marker() to support new dp quick syntax:
 *                      read dp chan <chan_id> marker <marker_literal> error into <float_lval>
 *  03-Apr-91  Dan      Removed dp_form_read_spg, dp_form_load_spg, & dp_form_set_spg.
 *                      Also removed special "SPG" cases in dp_form_read_device
 *                      and dp_form_set_device.  These are now in spg_stmts.c
 *  02-Apr-91  Ken      Fixed some ANSI problems.
 *  18-Mar-91  Wendy    Added dp_form_set_dut().
 *  06-Mar-91  Wendy    Added dp_form_set_static_def().
 *  06-Mar-91  Wendy    Added include/dp_chan_registers.h for dp_form_set_driver().
 *  05-Mar-91  Wendy    Added dp_form_set_driver().
 *  20-Feb-91  Wendy    Added dp_form_set_config().
 *  10-Jan-91  Wendy    Changed code in dp_form_set_chan and dp_form_set_marker 
 *                      to recognize an optional period number implemented with 
 *                      DP_QUICK
 *                     -Also changed dp_form_set rails to DP_QUICK format
 *  08-Mar-91   Dan     Modified SPG syntax statements.
 *  06-Dec-90   EYM     Converted into ANSI.
 *  09-May-90   ALEX    Added code in routine "dp_form_read_device()" for DPG.
 *  30-Mar-90   ALEX    Added call to dpg_read_stmts() in dp_form_read_device()
 *                      and to dpg_set_stmts() in dp_form_set_device()
 *  12-Jan-90   ALEX    Introduced "fail" as an option in dp_form_read_pat_log()
 *                      and included "include/dp_ap_ipg_const.h".
 *  11-Jan-90   ALEX    Altered code to reflect new syntax in dp_form_set_modes.
 *  14-Dec-89   ALEX    Changed opcodes for ISNK & ISRC from DP_RAILS_?* to
 *                      DP_?*_RAILS in routine "dp_form_set_rails()".
 *  06-Oct-89   ALEX    Moved the code from routine 'dp_form_set_ipg (s, fp_chan)'
 *                      into routine 'ipg_set_stmts(s, fp_chan)' in ipg_stmts.c,
 *                      and the code from routine 'dp_form_read_ipg (s, fp_chan)'
 *                      into routine 'ipg_read_stmts(s, fp_chan)' in ipg_stmts.c.
 *  04-Oct-89   ALEX    Fixed code to send "fp_chan" in "dp_form_set_ipg()".
 *  22-Sep-89   ALEX    Added the following syntax in "dp_form_set_ipg()":
 *                      "set dp ipg <ch_expr> crystal rate scaler to <wexpr>".
 *  19-Sep-89   ALEX    Added call to "vms8_set_stmts()" in "dp_form_set_device()"
 *                      where also included the memory options.
 *  18-Sep-89   ALEX    Added the following syntax in "dp_form_read_ipg()":
 *                      "Read dp ipg <ch_expr> running flag into <bool>".
 *  14-Sep-89   ALEX    Added "vms8" as a device with memory options in "dp_form_
 *                      read_device()" and "dp_form_set_device()".
 *  11-Sep-89   ALEX    Added routine "dp_form_read_spg()" as well as a call to
 *                      "dp_form_read_spg()" if device is DP_SPG_BD in routine
 *                      "dp_form_read_device()".
 *                      ALSO included "include/tm_data_types.h"
 *  06-Sep-89   ALEX    Added routine "dp_form_set_spg()" as well as a call to
 *                      "dp_form_set_spg()" if device is DP_SPG_BD in routine
 *                      "dp_form_set_device()".
 *                      ALSO added routine "dp_form_load_spg()".
 *  27-Jul-89   ALEX    Added "spg" as a device with memory options in "dp_form_
 *                      read_device()" and "dp_form_set_device()".
 *  20-Jul-89   ALEX    Included the parsing of 'set dp ipg <wexpr> pattern
 *                      rate <word> scaler to <wexpr>' in the routine "dp_form_set_ipg()".
 *  07-Jul-89   ALEX    Included the parsing of 'set dp ipg <wexpr> jsri to
 *                      cpm adr <wexpr>' in the routine "dp_form_set_ipg()".
 *  15-May-89   DAW     Fixed bug in read pulse counter code.
 *  20-Apr-89   DAW     Fixed bug in static format code.
 *  01-Mar-89   DAW     Changed TSC_OPT_ERR to TSC_OPT .
 *  22-Feb-89   DAW     Changed name of dp_form_fail_log () to 
 *                      dp_form_pat_log () and fixed associated syntax.
 *  21-Feb-89   DAW     Added syntax for cal & checker routines.
 *  17-Feb-89   DAW     Fixed syntax change for pattern fail log -> moved
 *                      to dp_form_read_ipg from dp_form_read_chan .
 *  06-Feb-89   DAW     Fixed bug in read_fail_log to read fail count into
 *                      a word instead of a bool.
 *                      Fixed error message in static format statement.
 *  27-Jan-89   DAW     Fixed bug with ap relay open/close logic.
 *  18-Jan-89   DAW     Added dp_form_read_fail_flags ().
 *                      Added dp_form_read_fail_log ().
 *  13-Jan-89   DAW     Added dp_form_dcon_chan ().
 *  12-Jan-89   DAW     Added dp_form_conn_chan ().
 *  04-Jan-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                      flags.
 *  03-Jan-89   DAW     Added dp_form_read_ipg ().
 *  27-Dec-88   DAW     Added dp_form_set_ipg ().
 *  20-Dec-88   DAW     Added dp_form_static_format ().
 *  23-Nov-88   DAW     Created file from dp_subs.c.
 *                      Added dp_form_move_device (), dp_form_set_device (),
 *                      dp_form_read_device (), dp_form_read_chan (), 
 *                      dp_form_set_chan (), and dp_form_set_clk ().
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
 
#include "include/dp_form_subs.h"
#include "include/dp_eval_subs.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/tsc_subs.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/t_stmts_util.h"
#include "include/dpg_stmts.h"
#include "include/ipg_stmts.h"
#include "include/dsp_subs.h"
#include "include/vms8_stmts.h"
#include "include/dsp_stmts.h"
#include "include/hsc_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_chan_registers.h"
#include "include/dp_ap_ipg_const.h"
#include "include/dp_subs.h"
#include "include/tm_data_types.h"
#include "include/dp_form_subs.h"
#include "include/streq.h"
#include "include/expr.h"

PRIVATE VOID dp_form_read_trim (STMT *s, FP_LIST *fp_chan );
PRIVATE VOID dp_form_read_clk (STMT *s, FP_LIST *fp_chan );

/*-h- VOID dp_form_conn_chan (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses and forms action packet for 'connect dp chan <ch_expr> ...'     :
 *      test statement.                                                        :
 *                                                                             :
 *      Wendy   Changed to call DP_QUICK opcodes                               :
 *.............................................................................:
 */
VOID dp_form_conn_chan (STMT  *s)
    {

    E_LIST  *el_conn;
    FP_LIST *fp_chan;
    FP_LIST *fp_conn;
    BOOL    cvh_bool;
    WORD    connect_info = 0;
    WORD    drva = 0, drvb = 0, cmpa = 0, cmpb = 0; 
    WORD    opcode = 0;


    /*
     *  CONNECT DP CHAN:    <ch_expr> to/cvh/chl/output/ap ... ;
     */

    fp_chan = dp_parse_chan (DP_CHAN_BD);

    if (found (K_TO))
        {
        /*
         *  CONNECT DP CHAN <CH_EXPR> TO:   ipg <wexpr> ;
         */
        
        if (found_id ("ipg"))
            {
            el_conn = tsc_get_el (word_typ, DEFAULT_TC);
            fp_conn = tsc_build_fp (DP_CON_CH_IPG, el_conn);
            }

        /*
         *  CONNECT DP CHAN <CH_EXPR> TO:   fail line[s] <ch_expr> ;
         */
        
        else if (found_id ("fail"))
            {
            if (found_id ("line") || found_id ("lines"))
                {
                fp_conn = tsc_parse_ch_expr (chid_typ, dp_set_size, 
                            DP_CON_CH_FWORD, DP_CON_CH_FSET, DP_CON_CH_FLIST,
                            DP_CON_CH_FLIST_VD);
                }

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'line', or 'lines'");
            }

        /*
         *  CONNECT DP CHAN <CH_EXPR> TO:   teach ;
         */
        
        else if (found_id ("teach"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_SOURCE_TEACH); /* set source to teach memory */
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);    /* no spg send channel */
            fp_conn = tsc_build_fp (DP_CHAN_CON_SEND, el_conn);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'ipg', 'fail', or 'teach'");
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  | drv_a/cmp_a [drv_b/cmp/b] |  to spg send <w_expr> ;
     *                              | drv_b/cmp_b [drv_a/cmp_a] |
     * or
     *
     *  CONNECT DP CHAN <CH_EXPR>:  cmp_a/cmp_b to spg recv_h/recv_l <w_expr> ;
     */

    else if (   (drva = found_id ("drv_a")) || (cmpa = found_id ("cmp_a"))
             || (drvb = found_id ("drv_b")) || (cmpb = found_id ("cmp_b")) )
        {
        if ( drva || cmpa )
            {
            if ( (drvb = found_id ("drv_b")) || (cmpb = found_id ("cmp_b")) )
                need (K_TO);
            else if ( !found (K_TO))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to', 'drv_b', or 'cmp_b'");
            }
        else if ( drvb || cmpb )
            {
            if ( (drva = found_id ("drv_a")) || (cmpa = found_id ("cmp_a")) )
                need (K_TO);
            else if ( !found (K_TO))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to', 'drv_a', or 'cmp_a'");
            }
 
        need_id ("spg");

        if (found (K_SEND))
            {
            connect_info = DP_SOURCE_SPG;

            if ( drva || cmpa )
                connect_info |= DP_SEND_MUXA;
            if ( drvb || cmpb )
                connect_info |= DP_SEND_MUXB;

            opcode = DP_CHAN_CON_SEND;
            }
        else if (found_id ("recv_h"))
            {
            if ( (cmpa && cmpb) || (drva || drvb) )
                p_error (GENERIC, "Valid options for the SPG RECV connection are cmp_a OR cmp_b only!");
            else if (cmpa)
                connect_info = DP_CONNECT_RECV | DP_TARGET_RECV_H | DP_RECV_MUXA;
            else
                connect_info = DP_CONNECT_RECV | DP_TARGET_RECV_H | DP_RECV_MUXB;

            opcode = DP_CHAN_CON_RECV;
            }
        else if (found_id ("recv_l"))
            {
            if ( (cmpa && cmpb) || (drva || drvb) )
                p_error (GENERIC, "Valid options for the SPG RECV connection are cmp_a OR cmp_b only!");
            else if (cmpa)
                connect_info = DP_CONNECT_RECV | DP_TARGET_RECV_L | DP_RECV_MUXA;
            else
                connect_info = DP_CONNECT_RECV | DP_TARGET_RECV_L | DP_RECV_MUXB;

            opcode = DP_CHAN_CON_RECV;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'send', 'recv_h', or 'recv_l'");

        el_conn = tsc_fill_int_el (ST_WORD, connect_info);
        tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
        fp_conn = tsc_build_fp (opcode, el_conn);
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  cvh/cvl to timeline a/b/c ;
     */

    else if ((cvh_bool = found_id ("cvh")) || (found_id ("cvl")))
        {
        if (cvh_bool)
            el_conn = tsc_fill_int_el (ST_WORD, DP_CVH);

        else
            el_conn = tsc_fill_int_el (ST_WORD, DP_CVL);

        need (K_TO);
        need_id ("timeline");

        if (found_id ("a"))
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_TIMELINE_A);

        else if (found_id ("b"))
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_TIMELINE_B);

        else if (found_id ("c")) 
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_TIMELINE_C);

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', 'b', or 'c'");

        fp_conn = tsc_build_fp (DP_CON_CH_TLINE, el_conn);
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  output [, ap relay open/closed]  ;
     */

    else if (found_id ("output"))
        {
        fp_conn = tsc_build_fp (DP_CHAN_CONNECT_OUT, (E_LIST *)NULL);

        if (found (O_COMMA))
            {
            need_id ("ap");
            need_id ("relay");
            
            if (found (K_OPEN))
                tsc_build_and_append_fp (&fp_conn, DP_CHAN_DCONN_AP_RELAY, (E_LIST *)NULL);

            else if (found_id ("closed"))
                tsc_build_and_append_fp (&fp_conn, DP_CHAN_CON_AP_RELAY, (E_LIST *)NULL);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'open', or 'closed'");

            }

        if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'end of line', or ','");
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  ap relay ;
     */
      
    else if (found_id ("ap"))
        {
        need_id ("relay");
    
        fp_conn = tsc_build_fp (DP_CHAN_CON_AP_RELAY, (E_LIST *)NULL);
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  tcal relay ;
     */
      
    else if (found_id ("tcal"))
        {
        need_id ("relay");
    
        fp_conn = tsc_build_fp (DP_CHAN_CON_TCAL_RLY, (E_LIST *)NULL);
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  cal relay ;
     */
      
    else if (found_id ("cal"))
        {
        need_id ("relay");
    
        fp_conn = tsc_build_fp (DP_CHAN_CON_CAL_RLY, (E_LIST *)NULL);
        }

    /*
     *  CONNECT DP CHAN <CH_EXPR>:  dc cal relay ;
     */
      
    else if (found_id ("dc"))
        {
        need_id ("cal");
        need_id ("relay");
    
        fp_conn = tsc_build_fp (DP_CHAN_CON_DCCAL_RLY, (E_LIST *)NULL);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'to','output','cvh','cvl','ap','tcal','dc','cal','drv_a','drv_b','cmp_a',or 'cmp_b'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_conn, fp_end);
    return;
    }

/*-h- VOID dp_form_dcon_chan (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses and forms action packet for 'disconnect dp chan <ch_expr> ...'  :
 *      test statement.                                                        :
 *                                                                             :
 *      Wendy   Changed to call DP_QUICK opcodes                               :
 *.............................................................................:
 */
VOID dp_form_dcon_chan (STMT *s)
    {

    E_LIST  *el_dcon;
    FP_LIST *fp_chan;
    FP_LIST *fp_dcon;
    BOOL    cvh_bool;
    WORD    disconnect_info = 0;


    /*
     *  DISCONNECT DP CHAN:  from spg recv_h/recv_l <w_expr> ;
     *
     *  The SPG is a special case that does not require a channel specifier.
     *  All channels will be disconnected.
     */
    if (found_id ("from"))
        {
        need_id ("spg");

        if (found_id ("recv_h"))
            disconnect_info = DP_DISCONNECT_RECV | DP_TARGET_RECV_H;
        else if (found_id ("recv_l"))
            disconnect_info = DP_DISCONNECT_RECV | DP_TARGET_RECV_L;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'recv_h', or 'recv_l'");
            
        el_dcon = tsc_fill_int_el (ST_WORD, disconnect_info);
        tsc_get_and_append_el (&el_dcon, word_typ, DEFAULT_TC);
        fp_dcon = tsc_build_fp (DP_CHAN_CON_RECV, el_dcon);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
        return;
        }

    /*
     *  DISCONNECT DP CHAN:    <ch_expr> to/cvh/chl... ;
     */

    fp_chan = dp_parse_chan (DP_CHAN_BD);

    if (found_id ("from"))
        {
        need_id ("fail");

        if (found_id ("line") || found_id ("lines"))
            {
            fp_dcon = tsc_parse_ch_expr (chid_typ, dp_set_size, 
                        DP_DCON_CH_FWORD, DP_DCON_CH_FSET, DP_DCON_CH_FLIST,
                        DP_DCON_CH_FLIST_VD);
            }

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'line', or 'lines'");
        }

    /*
     *  DISDCONNECT DP CHAN <CH_EXPR>:  cvh/cvl to timeline a/b/c ;
     */

    else if ((cvh_bool = found_id ("cvh")) || (found_id ("cvl")))
        {
        if (cvh_bool)
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CVH);

        else
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CVL);

        need_id ("from");
        need_id ("timeline");

        if (found_id ("a"))
            tsc_fill_and_append_int_el (&el_dcon, ST_WORD, DP_TIMELINE_A);

        else if (found_id ("b"))
            tsc_fill_and_append_int_el (&el_dcon, ST_WORD, DP_TIMELINE_B);

        else if (found_id ("c")) 
            tsc_fill_and_append_int_el (&el_dcon, ST_WORD, DP_TIMELINE_C);

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', 'b', or 'c'");

        fp_dcon = tsc_build_fp (DP_DCON_CH_TLINE, el_dcon);
        }

    /*
     *  DISCONNECT DP CHAN <CH_EXPR>:   output [, ap relay open/closed]  ;
     */

    else if (found_id ("output"))
        {
        fp_dcon = tsc_build_fp (DP_CHAN_OUTPUT_DCON, (E_LIST *)NULL);

        if (found (O_COMMA))
            {
            need_id ("ap");
            need_id ("relay");
            
            if (found (K_OPEN))
                tsc_build_and_append_fp (&fp_dcon, DP_CHAN_DCONN_AP_RELAY, (E_LIST *)NULL);

            else if (found_id ("closed"))
                tsc_build_and_append_fp (&fp_dcon, DP_CHAN_CON_AP_RELAY, (E_LIST *)NULL);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'open', or 'closed'");

            }

        if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'end of line', or ','");
        }

    /*
     *  DISCONNECT DP CHAN <CH_EXPR>:   ap relay ;
     */

    else if (found_id ("ap"))
        {
        need_id ("relay");
    
        fp_dcon = tsc_build_fp (DP_CHAN_DCONN_AP_RELAY, (E_LIST *)NULL);
        }

    /*
     *  DISCONNECT DP CHAN <CH_EXPR>:   tcal relay ;
     */

    else if (found_id ("tcal"))
        {
        need_id ("relay");
    
        fp_dcon = tsc_build_fp (DP_CHAN_DCONN_TCAL_RLY, (E_LIST *)NULL);
        }

    /*
     *  DISCONNECT DP CHAN <CH_EXPR>:   cal relay ;
     */

    else if (found_id ("cal"))
        {
        need_id ("relay");
    
        fp_dcon = tsc_build_fp (DP_CHAN_DCONN_CAL_RLY, (E_LIST *)NULL);
        }

    /*
     *  DISCONNECT DP CHAN <CH_EXPR>:   dc cal relay ;
     */

    else if (found_id ("dc"))
        {
        need_id ("cal");
        need_id ("relay");
    
        fp_dcon = tsc_build_fp (DP_CHAN_DCONN_DCCAL_RLY, (E_LIST *)NULL);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'from', 'output', 'cvh', 'cvl', 'ap', 'tcal', 'dc', or 'tcal'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_dcon, fp_end);
    return;
    }


/*-h- VOID dp_form_move_device (s, device_id) ..................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      WORD        device_id   - device identifier                            :
 *                                                                             :
 *      Parses and forms write action packet for 'move dp ... <ch_expr> ...'   :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_move_device (STMT  *s, WORD device_id)
    {

    FP_LIST *fp_chan;
    WORD    mem_type;


    /*
     *  MOVE DP <DEVICE>:   <ch_expr> ... ;
     */

    fp_chan = dp_parse_chan (device_id);

    /*
     *  MOVE DP <DEVICE> <CH_EXPR>:     reg/smem/dmem ... ;
     */

    if (dp_found_memory_options (&mem_type))
        dp_form_move_memory (s, fp_chan, mem_type);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'reg', 'smem', or 'dmem'");

    return;
    }

/*-h- VOID dp_form_move_memory (s, fp_rd_chan, rd_mem_type) ....................
 *                                                                             :
 *      STMT        *s              - the statement that is parsed             :
 *      FP_LIST     *fp_rd_chan     - function packet for the read chan expr   :
 *      WORD        rd_mem_type     - type of source memory to be moved        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_move_memory (STMT *s, FP_LIST *fp_rd_chan, WORD rd_mem_type)
    {
                         
    WORD        device_id;
    E_LIST      *el_adr; 
    E_LIST      *el_for;
    E_LIST      *el_read; 
    E_LIST      *el_tmp;
    E_LIST      *el_write;
    FP_LIST     *fp_move;
    FP_LIST     *fp_read;
    FP_LIST     *fp_wr_chan;
    FP_LIST     *fp_write;
    TSC_OPT     for_opt;
    WORD        wr_mem_type;

     
    fp_move = tsc_build_fp (DP_MOVE, (E_LIST *)NULL);

    /*
     *  MOVE DP ... REG/SMEM/DMEM:  [r818/l818] msb/lsb ... ;
     */

    el_read = dp_eval_primative_xfer ();

    /*
     *  MOVE DP ... MSB/LSB:  [hold/incr/decr] adr <lexpr> ... ;
     *
     *      NOTE:   DP_?_ADR opcodes must be consecutively ordered 
     *              (reg, static, dynamic)!
     */

    el_adr  = dp_eval_primative_adr ();
    fp_read = tsc_build_fp (DP_ADR_REG + rd_mem_type, el_adr);  /** ross **/
   
    /*
     *  MOVE DP ... ADR <LEXPR>:    [packed <wexpr>]  mem width <wexpr>
     *                                  data width <wexpr> ... ;
     */

    el_tmp  = dp_eval_packed_and_width ();
    tsc_append_el (&el_read, el_tmp);

    /*
     *  MOVE DP ... DATA_WIDTH <WEXPR>:     [for <wexpr> times] ... ;
     */

    el_for = dp_eval_for_n_times (&for_opt);

    tsc_append_el (&el_read, el_for); 
    tsc_fill_and_append_int_el (&el_read, ST_WORD, 0);

    /*
     *  NOTE:   DP_READ_? opcodes must be consecutively ordered 
     *              (reg, static, dynamic)!
     */

    tsc_build_and_append_fp (&fp_read, DP_READ_REG + rd_mem_type, el_read);

    /*
     *  MOVE DP ... [FOR <WEXPR> TIMES]:    to <device> <ch_expr> ... ;
     */

    if (!found (K_TO))
        {
        if (for_opt.found)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'for', or 'to'");
        }

    if (!dp_found_device (&device_id))
        p_error (BAD_DEVICE, cur_lex_txt (get_tok ()), "move dp..."); 

    fp_wr_chan = dp_parse_chan (device_id);

    /*
     *  MOVE DP ... TO <DEVICE> <CH_EXPR>:  reg/smem/dmem ... ;
     */

    if (!dp_found_memory_options (&wr_mem_type))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'reg', 'smem', or 'dmem'");

    /*
     *  MOVE DP ... TO ... REG/SMEM/DMEM:   [r818/l818] msb/lsb ... ;
     */

    el_write = dp_eval_primative_xfer ();

    /*
     *  MOVE DP ... TO ... MSB/LSB:     [hold/incr/decr] adr <lexpr> ... ;
     *
     *      NOTE:   DP_?_ADR opcodes must be consecutively ordered 
     *                  (reg, static, dynamic)!
     */

    el_adr      = dp_eval_primative_adr ();
    fp_write    = tsc_build_fp (DP_ADR_REG + wr_mem_type, el_adr);
   
    /*
     *  MOVE DP ... TO ... ADR <LEXPR>: [packed <wexpr>] [of size <wexpr>] ... ;
     */

    el_tmp  = dp_eval_packed_and_width ();

    tsc_append_el (&el_write, el_tmp);

    /*
     *  MOVE DP ... TO ... DATA WIDTH <WEXPR>:  [for <wexpr> times] ... ;
     */
 
    el_for = dp_eval_for_n_times (&for_opt);

    tsc_append_el (&el_write, el_for);

    /*
     *  NOTE:   DP_SET_? opcodes must be consecutively ordered 
     *              (reg, static, dynamic)!
     */

    tsc_build_and_append_fp (&fp_write, DP_SET_REG + wr_mem_type, el_write);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_move, fp_rd_chan, fp_read,
                            fp_wr_chan, fp_write, fp_end);

    if (!found (L_EOL))
        {
        if (for_opt.found)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'for', or 'end of line'");
        }

    return;
    }   

/*-h- VOID dp_form_read_marker(s, fp_chan) ......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 
 *      'read dp chan <ch_expr> marker...'  :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_read_marker (STMT *s, FP_LIST *fp_chan)
    { 

    FP_LIST *fp_read;
    LVAL    lval_read; 
    TDEF    *lval_type;
    WORD    marker,get_value,get_error,read_opcode;
    WORD    status;
    E_LIST  *el_write;

    const char * mark_id[] = {
    "t1",
    "t2",
    "t3",
    "t4",
    "t5",
    "t6",
    "t7",
    "t8"
	};
   
    get_error = 0;
    get_value = 0;

    /*
     *  READ DP CHAN <CH_EXPR>: marker ... ;
     */
    for(marker=0,status=0;(marker<8) && (!status);status = found_id(mark_id[marker++]));

    if (status)
        {
        if ( (status = ( !( (get_error = found_id("error")) ) ? ( (get_value = found_id("value")) ) : get_error) ) )
            {
            if (get_value)
                {
                marker |= 0x400;
                p_error (GENERIC,
                    "'value' option not implemented");
                status = 0;
                }
            else
                if ((status = need_id("into")))
                    {
                    if ((fp_chan->opcode == DP_LIST_VD) || (fp_chan->opcode ==DP_LIST))
                        {
                        fp_chan->opcode++;
                        lval_type = &flt_array_typ;
                        /****set list indicator bit in marker flags******/
                        marker |=0x100;
                        read_opcode = RD_PACKED_ARRAY;
                        }
                    else
                        {
                        lval_type = &float_typ;
                        read_opcode = RD_SINGLE_VAL;
                        }
                    get_lval(lval_type,&lval_read,DEFAULT_TC);
                    }
            }
        else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'error', or 'value'");
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'t1', 't2', 't3', 't4', 't5','t6', 't7', or 't8'");


    if (status)
        {
        el_write =tsc_fill_int_el(ST_WORD,marker);
        tsc_fill_and_append_int_el(&el_write,ST_WORD,1);
        tsc_fill_and_append_int_el(&el_write,ST_WORD,0);
        fp_read = tsc_build_fp (DP_CHAN_PV_RESIDUE,el_write);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
        tsc_build_and_append_read_ap (s, read_opcode, &lval_read);
        }


    return;
    }

/*-h- VOID dp_form_read_trim(s, fp_chan) ......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 
 *      'read dp chan <ch_expr> trim...'  :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE VOID dp_form_read_trim (STMT *s, FP_LIST *fp_chan )
    { 

    FP_LIST *fp_read;
    LVAL    lval_read; 
    TDEF    *lval_type;
    WORD    marker,get_value,get_error,read_opcode;
    WORD    status;


    E_LIST  *el_write;

    typedef struct {
    const char    *name;
    WORD    trim_no;
    }TRIM_MAP;

 PRIVATE    TRIM_MAP    trim_map_table[] = {
    {"t1_pos",1},
    {"t1_neg",2},
    {"t1_chi",1},
    {"t1_clo",2},
    {"t2_pos",3},
    {"t2_neg",4},
    {"t2_chi",3},
    {"t2_clo",4},
    {"t3_pos",5},
    {"t3_neg",6},
    {"t3_chi",5},
    {"t3_clo",6},
    {"t3_on",7},
    {"t3_off",8},
    {"t4_pos",9},
    {"t4_neg",10},
    {"t4_chi",9},
    {"t4_clo",10},
    {"t4_on",11},
    {"t4_off",12},
    {"t5_pos",13},
    {"t5_neg",14},
    {"t5_chi",13},
    {"t5_clo",14},
    {"t6_pos",15},
    {"t6_neg",16},
    {"t6_chi",15},
    {"t6_clo",16},
    {"t7_pos",17},
    {"t7_neg",18},
    {"t7_chi",17},
    {"t7_clo",18},
    {"t7_on",19},
    {"t7_off",20},
    {"t8_pos",21},
    {"t8_neg",22},
    {"t8_chi",21},
    {"t8_clo",22},
    {"t8_on",23},
    {"t8_off",24}
                };

    get_error = 0;
    get_value = 0;

    /*
     *  READ DP CHAN <CH_EXPR>: trim ... ;
     */
    for(marker=0,status=0;(marker<40) && (!status);status = found_id(trim_map_table[marker++].name));

    if (status)
        {
        status = (need_id("error")) && (need_id("into"));
                if (status)
                    {
                    marker = trim_map_table[marker -1].trim_no | 0x200;
                    if ((fp_chan->opcode == DP_LIST_VD) || (fp_chan->opcode ==DP_LIST))
                        {
                        fp_chan->opcode++;
                        lval_type = &flt_array_typ;
                        /****set list indicator bit in marker flags******/
                        marker |=0x100;
                        read_opcode = RD_PACKED_ARRAY;
                        }
                    else
                        {
                        lval_type = &float_typ;
                        read_opcode = RD_SINGLE_VAL;
                        }
                    get_lval(lval_type,&lval_read,DEFAULT_TC);
                    }
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'t(1-4)_pos', 't(1-4)_chi', 't(1-4)_neg', 't(1-4)_clo', 't(3,4,7,8)_on','t(3,4,7,8)_off");


    if (status)
        {
        el_write =tsc_fill_int_el(ST_WORD,marker);
        tsc_fill_and_append_int_el(&el_write,ST_WORD,1);
        tsc_fill_and_append_int_el(&el_write,ST_WORD,0);
        fp_read = tsc_build_fp (DP_CHAN_PV_RESIDUE,el_write);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
        tsc_build_and_append_read_ap (s, read_opcode, &lval_read);
        }


    return;
    }

/*-h- VOID dp_form_read_chan (s, fp_chan) ......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 'read dp chan <ch_expr> ...'  :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_read_chan (STMT *s, FP_LIST *fp_chan)
    { 
    FP_LIST *fp_read;
    LVAL    lval_read;
    WORD    mem_type;

   /*
     *  READ DP CHAN <CH_EXPR>: marker <marker_id> | value | into <wexpr>
    *                                              | error |      
     */
    if (found_id("marker"))
        dp_form_read_marker(s, fp_chan);

   /*
    *  READ DP CHAN <CH_EXPR>: trim <trim_id> error into <wexpr>
    */
    else if (found_id("trim"))
            dp_form_read_trim(s, fp_chan);
 
   /*
     *  READ DP CHAN <CH_EXPR>: calfactor <wexpr> into <wexpr>
    *                               
     */
    else if (found_id("calfactor"))
        dp_form_read_calfactor(s, fp_chan);
   /*
     *  READ DP CHAN <CH_EXPR>:     learn memory a/b adr <wexpr> ... ;
     */

    else if (found_id ("learn"))     /* OUCH - not implemented   */
        p_error (GENERIC,
            "'read dp chan <ch_expr> learn memory...'  not implemented");

    /*
     *  READ DP CHAN <CH_EXPR>:     reg/smem/dmem/.../dmem_818l ... ;
     */

    else if (dp_found_memory_options (&mem_type))
        dp_form_read_memory (s, fp_chan, mem_type);

    /*
     *  READ DP CHAN <CH_EXPR>:    failures ... into ...;
     */

    else if (found_id("failures"))

        dp_form_read_fail_flags (s, fp_chan);

    /*
     *  READ DP CHAN <CH_EXPR>:  hsc/ssd ...;
     */

    else if ( found_id ("hsc"))
        dp_hsc_read_stmts (s, fp_chan, NO);
    
    /*
     *  READ DP CHAN <CH_EXPR>:  hsc/ssd ...;
     */

    else if ( found_id ("ssd") )
        dp_hsc_read_stmts (s, fp_chan, YES);
    
    /*
     *  READ DP CHAN <CH_EXPR>:     test head reg into <wexpr> ;
     */

    else if (found (K_TEST))
        {
        need_id ("head");
        need_id ("reg");
        need_id ("into");

        get_lval (&word_typ, &lval_read, DEFAULT_TC);

        fp_read = tsc_build_fp (DP_READ_TH_REG, (E_LIST *)NULL);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }

    /*
     *  READ DP CHAN <CH_EXPR>:     pulse counter raw into <warray> ;
     */

    else if (found (K_PULSE))
        {
        if ((fp_chan->opcode == DP_LIST_VD) || (fp_chan->opcode == DP_LIST))
            fp_chan->opcode++;

        need_id ("counter");
        need_id ("raw");
        need_id ("into");

        get_lval (&long_array_typ, &lval_read, DEFAULT_TC);

        fp_read = tsc_build_fp (DP_READ_PULSE_CTR_RAW, (E_LIST *)NULL);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'failures', 'learn', 'reg', 'smem','dmem', 'marker', 'trim' or 'calfactor'");

    return;
    }


/*-h- VOID dp_form_read_calfactor(s, fp_chan) ..................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 
 *      'read dp chan <ch_expr> calfactor <wexpr> into ...'  :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_read_calfactor(STMT *s, FP_LIST *fp_chan)
    { 
    FP_LIST *fp_read_lcm;
    E_LIST   *el_addr;
    WORD    list_flag,read_opcode;
    LVAL    lval_read; 
    TDEF    *lval_type;

    el_addr = (E_LIST *)NULL;

    /*upper byte of list flag holds the DP board type id */
    list_flag = WORD ((fp_chan->elist->expr->value.vals.val & 0xFF) << 8);

    el_addr=tsc_get_el(word_typ,DEFAULT_TC);

    if (need_id("into"))
        {
        if ((fp_chan->opcode == DP_LIST) || (fp_chan->opcode == DP_LIST_VD))
            /* If the channel id is a list accept an array of words */
            {
            fp_chan->opcode++;
            /* bit 0 of list flag indicates an array is being read */
            list_flag |= 1;
            read_opcode = RD_PACKED_ARRAY;
            lval_type = &wd_array_typ;
            }
        else
            /* else accept a single word */
            {
            read_opcode = RD_SINGLE_VAL;
            lval_type = &word_typ;
            }

        get_lval(lval_type,&lval_read,DEFAULT_TC);

/*********** data_cnt will always be 1 *************************/
        tsc_fill_and_append_int_el(&el_addr,ST_WORD,1);

        tsc_fill_and_append_int_el(&el_addr,ST_WORD,list_flag);
        tsc_fill_and_append_int_el(&el_addr,ST_WORD,0);
        fp_read_lcm = tsc_build_fp(DP_CHAN_LCM_READ,el_addr);
        tsc_build_write_ap(s,(E_LIST *)NULL,fp_dev,fp_chan,fp_read_lcm,fp_end);
        tsc_build_and_append_read_ap(s,read_opcode,&lval_read);
        }

    return;
    }

/*-h- VOID dp_form_set_calfactor(s, fp_chan) ..................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 
 *      'set dp chan <ch_expr> calfactor <wexpr> to ...'  :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_set_calfactor(STMT    *s, FP_LIST *fp_chan)
    { 
    FP_LIST *fp_set_lcm;
    E_LIST   *el_addr,*el_data,*el_array;
    WORD    list_flag;

    el_array = el_data = el_addr = (E_LIST *)NULL;
    /*upper byte of list flag holds the DP board type id */
    list_flag = WORD ((fp_chan->elist->expr->value.vals.val & 0xFF) << 8);

    el_addr=tsc_get_el(word_typ,DEFAULT_TC);

    if (need(K_TO))
        {
        if ((fp_chan->opcode == DP_LIST) || (fp_chan->opcode == DP_LIST_VD))
            {
            /* If the channel id is a list accept an array of words */
            fp_chan->opcode++;
            list_flag |= 1;
            el_array = tsc_get_el(wd_array_typ,DEFAULT_TC);
            el_data = tsc_fill_int_el(ST_WORD,0);
            }
        else
            /* else accept a single word */
            el_data = tsc_get_el(word_typ,DEFAULT_TC);

/*********** data_cnt will always be 1 *************************/
        tsc_fill_and_append_int_el(&el_addr,ST_WORD,1);

        tsc_fill_and_append_int_el(&el_addr,ST_WORD,list_flag);
        tsc_append_el(&el_addr,el_data);
        fp_set_lcm = tsc_build_fp(DP_CHAN_LCM_WRITE,el_addr);
        tsc_build_write_ap(s,el_array,fp_dev,fp_chan,fp_set_lcm,fp_end);
        }
    return;
    }


/*-h- VOID dp_form_read_device (s, device_id) ..................................
 *
 *      STMT        *s          - the statement that is parsed
 *      WORD        device_id   - device identifier
 *
 *      Parses and forms write action packet for 'read dp ... <ch_expr> ...'
 *      test statement.
 *
 *  REVISION HISTORY:
 *  09-Apr-92   Dan     Removed the SPG case (spr2272)
 *  03-Apr-91   Dan     Removed call to "dp_form_read_spg()". Now direct from dp_stmts.
 *  09-May-90   ALEX    Added call to "dpg_read_stmts()" at the start of the
 *                      routine, in addition to the call for primitives which
 *                      requires <chan_id>.
 *  30-Mar-90   ALEX    Added call to "dpg_read_stmts()"
 *  12-Oct-89   ALEX    Removed Memory options for VMS8 replacing it with a
 *                      to "vms8_read_stmts()" that contain the Memory options
 *  14-Sep-89   ALEX    Added "vms8" as a device with memory options.
 *  11-Sep-89   ALEX    Added call to "dp_form_read_spg()" at the start of the
 *                      routine before it parses the channel id.
 *  27-Jul-89   ALEX    Added "spg" as a device with memory options.
 *..............................................................................
 */
VOID dp_form_read_device (STMT *s, WORD device_id)
    {

    FP_LIST *fp_chan;
    WORD     mem_type;

    fp_chan = (FP_LIST *)NULL;

    /*
     *  READ DP DPG :    pattern ... ;
     *  NOTE: This was introduced to avoid problems with DPG Primitives that use
     *        "chan_id = WORD/SET/LIST". Token is returned back.
     */
    if (device_id == DP_DPG_BD)
        {
        if ((next_tok() == K_PATTERN))
            {
            dpg_read_stmts (s);
            return;
            }
        }

    /*
     *  READ DP <DEVICE>:   <ch_expr> ... ;
     */
    fp_chan = dp_parse_chan (device_id);

    /*
     *  READ DP CHAN <CH_EXPR>:     ... ;
     */
    if (device_id == DP_CHAN_BD)
        dp_form_read_chan (s, fp_chan);

    /*
     *  READ DP IPG <CH_EXPR>:  ... ;
     */
    else if (device_id == DP_IPG_BD)
        ipg_read_stmts (s, fp_chan);

    /*
     *  READ DP DPG <CH_EXPR>:  ... ;
     */
    else if (device_id == DP_DPG_BD)
        {
        if (dp_found_memory_options (&mem_type))
            dp_form_read_memory (s, fp_chan, mem_type);
        }

    /*
     *  READ DP DSP <CH_EXPR>:  ... ;
     */
    else if (device_id == DP_DSP_BD)
        dsp_read_stmts (s, fp_chan);

    /*
     *  READ DP VMS8 <CH_EXPR>:  ... ;
     */
    else if (device_id == DP_VMS8_BD)
        vms8_read_stmts (s, fp_chan);

   /*
    *  READ DP CLK <CH_EXPR>:  ... ;
    */
    else if (device_id == DP_CLOCK_BD)
         dp_form_read_clk (s, fp_chan);

   /*
    *  READ DP ? <CH_EXPR>:    reg/smem/dmem/ [r818/l818] ... ;
    */
    else if (dp_found_memory_options (&mem_type))
        dp_form_read_memory (s, fp_chan, mem_type);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'reg', 'smem', or 'dmem'");

    return;
    }

/*-h- VOID dp_form_read_fail_flags (s, fp_chan) ................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 'read dp chan <ch_expr>       :
 *          [side a/b] pattern fail flag[s] ...' test statement.               :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_read_fail_flags (STMT    *s, FP_LIST *fp_chan)
    {
    E_LIST  *el_read; 
    FP_LIST *fp_read;
    LVAL    lval_read;
    WORD    read_type;
    WORD    options;

    /*
     *  READ DP ... PATTERN FAIL FLAG[S]:   into set/list/bool ... ;
     */

    options = 0x300;
    
    if (found_id("on")) 
        {
        if ( found_id("cmp_a"))
            options = 0x200;
        else if ( found_id("cmp_b"))
            options = 0x100;

        if (found_id("hi") || found_id("high"))
            options |= 2;

        else if (found_id("lo") || found_id("low"))
            options |= 1;

        if (options & 3 && !(found_id("comp") || found_id("comparator") || found_id("comparators")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'comp', or 'comparator[s]'");
        else if (options == 0x300)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cmp_a', 'cmp_b', 'hi[gh]', 'lo[w]'");
        }

    if ( found_id("into") )

        {

        get_lval (&bool_set_typ, &lval_read, DEFAULT_TC);

        s->cont    = new_stmt();

        if (lval_read.typ.base_typ == ST_BOOLEAN)
            {
            read_type = 0; /* BOOL */
            fill_ap_rd (s->cont, RD_BOOLEAN, 4, &lval_read);
            }

        else if (lval_read.typ.base_typ == ST_SET)
            {
            read_type = 1; /* SET */
            fill_ap_rd (s->cont, RD_SET, 4, &lval_read);
            }

/*  Removed until "rd_single_tm()" supports "RD_LIST"      */ 
/*                                  Izzy 04-28-91          */ 
/*                                                         */ 
/*        else if (lval_read.typ.base_typ == ST_LIST)      */
/*           {                                             */
/*           read_type = 2;                                */
/*           fill_ap_rd (s->cont, RD_LIST, 4, &lval_read); */
/*          }                                              */

        }

    else
        {
        if (options == 0x300) 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'into'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'into'");
        }


    el_read =tsc_fill_int_el(ST_WORD,options);
    tsc_fill_and_append_int_el(&el_read,ST_WORD,read_type);
    tsc_fill_and_append_int_el(&el_read,ST_WORD,0);
    tsc_fill_and_append_int_el(&el_read,ST_WORD,0);

    fp_read = tsc_build_fp (DP_CHAN_RD_QFAILS, el_read);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

    return;
    }



/*-h- VOID dp_form_read_memory (s, fp_chan, mem_type) ..........................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *      WORD        mem_type    - type of memory to be read
 *
 *      Parses and forms action packets for a "read dp' primative statement.
 *
 *  SYNTAX:
 *  1.  "read dp (clk)/(ipg)/(spg)/(chan)/(chana)/(chanb)/(chanab)/(vms20)/
 *       (vms8) <ch_expr> (reg)/(smem)/(dmem) [(r818)/(l818)] (msb)/(lsb)
 *       [(incr)/(decr)/(hold)] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *       data width <wexpr> (into <wexpr>)/([for <wexpr> times] into <warray>)/
 *       ([for <wexpr> times] seq into <warray>)"
 *..............................................................................
 */
VOID dp_form_read_memory (STMT *s, FP_LIST *fp_chan, WORD mem_type)
    {

    E_LIST      *el_adr;
    E_LIST      *el_for;
    E_LIST      *el_read;
    E_LIST      *el_tmp;
    TSC_OPT     for_opt;
    FP_LIST     *fp_adr;
    FP_LIST     *fp_read;
    LVAL        lval_read;

 
    /*
     *  READ DP ... REG/SMEM/DMEM:  [r818/l818] msb/lsb ... ;
     */

    el_read = dp_eval_primative_xfer ();

    /*
     *  READ DP ... MSB/LSB:  [hold/incr/decr] adr <lexpr> ... ;
     *
     *      NOTE:   DP_?_ADR opcodes must be consecutively ordered 
     *                  (reg, static, dynamic)!
     */

    el_adr  = dp_eval_primative_adr ();
    fp_adr  = tsc_build_fp (DP_ADR_REG + mem_type, el_adr);
   
    /*
     *  READ DP ... ADR <LEXPR>:    [packed <wexpr>]  mem width <wexpr>
     *                                  data width <wexpr> ... ;
     */

    el_tmp  = dp_eval_packed_and_width ();
    tsc_append_el (&el_read, el_tmp);

    /*
     *  READ DP ... DATA_WIDTH <WEXPR>:     [for <wexpr> times] ... ;
     */

    el_for = dp_eval_for_n_times (&for_opt);

    tsc_append_el (&el_read, el_for); 
    tsc_fill_and_append_int_el (&el_read, ST_WORD, 0);

    /*
     *  NOTE:   DP_READ_? opcodes must be consecutively ordered 
     *              (reg, static, dynamic)!
     */

    fp_read = tsc_build_fp (DP_READ_REG + mem_type, el_read);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_adr, fp_read, fp_end);

    /*
     *  READ DP ... [FOR <WEXPR> TIMES]:    into <wexpr> ... ;
     */

    if (found_id ("into"))
        {
        /*
         *  If [FOR <WEXPR> TIMES] was specified then we want to read the 
         *      results into an array.
         */

        if (for_opt.found)
            {
            get_lval (&wd_lwd_array_typ, &lval_read, DEFAULT_TC);

            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
            }
        
        else
            {
            get_lval (&wd_array_typ, &lval_read, SCALAR);
            
            /*
             *  Check to see if we're reading into an array or a word.
             */

            if (lval_read.typ.dim)
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

            else
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            }
        }

    /*
     *  READ DP ... [FOR <WEXPR> TIMES]:    seq into <warray> ... ;
     */

    else if (found_id ("seq"))
        {
        need_id ("into");

        /*
         *  All "sequentially" <ch_expr> opcodes HAVE TO BE one more than their
         *      normal counterparts, OR ELSE THE SHIT WILL HIT THE FAN!
         */

        fp_chan->opcode++; 

        get_lval (&wd_lwd_array_typ, &lval_read, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
        }

    else
        {
        if (for_opt.found)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'seq', or 'into'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'for', 'seq', or 'into'");
            }

    return;
    }

/*-h- VOID dp_form_read_pat_log (s, fp_chan, fail_cpa_wca) .....................
 *
 *      STMT        *s            - the statement that is parsed
 *      FP_LIST     *fp_chan      - function packet for the chan expr
 *      WORD         fail_cpa_wca - cpa/wca found boolean
 *
 *  ALREADY PARSED:
 *  "read dp chan <ch_expr> pattern fail/cpa/wca"
 *
 *  PART OF SYNTAX IT HANDLES:
 *  "log into <warray> count into <boolexpr>"
 *
 *  REVISION HISTORY:
 *  13-Mar-90   ALEX    Added "dp_crate" as option and made "count into <wexpr>"
 *                      optional, thus changing the whole logic of the routine.
 *  12-Jan-90   ALEX    Introduced "fail" as an option.
 *..............................................................................
 */
VOID dp_form_read_pat_log (STMT *s, FP_LIST *fp_chan, WORD fail_cpa_wca)
    {
    E_LIST  *el_read;
    FP_LIST *fp_read;
    LVAL     lval_log;
    LVAL     lval_count;
    WORD     into_word_opt;

    /*
     *  READ DP IPG <IPG_ID> PATTERN CPA/WCA/FAIL/DP_CRATE:
     *                             log into <w_array> [count into <wexpr>] ;
     */
    need_id ("log");

    switch (fail_cpa_wca)
        {
        case DP_CPA_LOG:
        case DP_WCA_LOG:
        case DP_FAIL_LOG:
        case DP_CRATE_LOG:
            el_read = tsc_fill_int_el (ST_WORD, fail_cpa_wca);
            break;

        default:
            p_error (GENERIC, "dp_form_read_pat() called with wrong option /ltx2");
        }

    /*  Get the lval coming without sending a READ_AP before you check if the
     *  optional part is present, as we have to still build a WRITE_AP.
     */
    need_id ("into");
    get_lval (&wd_array_typ, &lval_log, DEFAULT_TC);

    if (found_id("count"))
        into_word_opt = YES;
    else if (found(L_EOL))
        into_word_opt = NO;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'count' or 'end_of_line'");

    /*   Fill an E_LIST with the "into_word_opt" and send the WRITE_AP.
     */
    tsc_fill_and_append_int_el (&el_read, ST_WORD, into_word_opt);
    fp_read = tsc_build_fp (DP_IPG_READ_PAT_LOG, el_read);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

    /*   Send the required READ_AP with the LVAL that was picked-up above.
     */
    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_log);

    /*  Finish with the optional READ_AP: [COUNT: into <bool_expr>]
     */
    if (into_word_opt)
        {
        need_id ("into");
        get_lval (&word_typ, &lval_count, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_count);
        }

    return;
    }


/*-h- VOID dp_form_set_chan (s, fp_chan) .......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 'set dp chan <ch_expr> ...'   :
 *      test statement.                                                        :
 *                                                                             :
 *  01/10/91    Wendy   Added calls for DP_QUICK new syntax                    :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_set_chan (STMT    *s, FP_LIST *fp_chan)
    {

    E_LIST  *el_period;
    E_LIST  *el_set;
    WORD    format;
    FP_LIST *fp_set;
    WORD    mem_type;
    WORD    hsx_type;  /* 1 for ssd and 0 for hsc */

    E_TERM  *adr_node;
    E_TERM  *data_node;
    E_TERM  *arg_node;
  
    format = 0;

    /*
     *  SET DP CHAN <CH_EXPR>:  calfactor <wexpr> to | <wexpr> | 
     *                                               | w_array | 
     */
    if (found_id("calfactor"))
        dp_form_set_calfactor(s, fp_chan);

    /*
     *  SET DP CHAN <CH_EXPR>:  [period <wexpr>] marker <t_list> to <fexpr> ... ;
     */

    else if (found_id ("period"))
        {
        el_period = tsc_get_el (word_typ, DEFAULT_TC);
        if (!found_id ("marker"))
           p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'marker'");
        else
           dp_form_set_marker (s, fp_chan, el_period);
        }
    else if (found_id ("marker"))
        {
        el_period  = tsc_fill_int_el (ST_WORD, DP_PERIOD_DEFAULT);
        dp_form_set_marker (s, fp_chan, el_period);
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  config[uration] to ... ;
     */

    else if ((found_id ("config")) || (found_id ("configuration")))

        dp_form_set_config (s, fp_chan);

    /*
     *  SET DP CHAN <CH_EXPR>:  driver to ... ;
     */

    else if (found_id ("driver")) 

        dp_form_set_driver (s, fp_chan);

    /*
     *  SET DP CHAN <CH_EXPR>:  dut path [drv/cmp] calfactors to ... ;
     */

    else if (found_id ("dut")) 

        dp_form_set_dut (s, fp_chan);
    
    /*
     *  SET DP CHAN <CH_EXPR>:  mode to [muxed] [xtal] [dual] 
     *                              drv_a/drv_b/cmp_a/cmp_b ... ;
     */

    else if (found (K_MODE))
        dp_form_set_modes (s, fp_chan);

    /*
     *  SET DP CHAN <CH_EXPR>:  dvh/vhi data/to ... ;
     */

    else if ((found_id ("dvh")) || (found_id ("vhi")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_DVH_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_DVH);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  dvl/vlo data/to ... ;
     */

    else if ((found_id ("dvl")) || (found_id ("vlo")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_DVL_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_DVL);
         
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  cvh/chi data/to ... ;
     */

    else if ((found_id ("cvh")) || (found_id ("chi")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_CVH_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_CVH);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  cvl/clo data/to ... ;
     */

    else if ((found_id ("cvl")) || (found_id ("clo")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_CVL_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_CVL);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  vref data/to ... ;
     */

    else if (found_id ("vref"))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_VREF_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_VREF);
   
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  isnk/ineg data/to ... ;
     */

    else if ((found_id ("isnk")) || (found_id ("ineg")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_ISNK_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_ISNK);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  isrc/ipos data/to ... ;
     */

    else if ((found_id ("isrc")) || (found_id ("ipos")))
        {
        if (found_id ("data"))
            dp_form_set_data_reg (s, fp_chan, DP_ISRC_REG);

        else if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_ISRC);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'data' or 'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  sgh to ... ;
     */

    else if (found_id ("sgh")) 
        {
        if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_SGH_TMP);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  sgl to ... ;
     */

    else if (found_id ("sgl")) 
        {
        if (found (K_TO))
            dp_form_set_rails (s, fp_chan, DP_RAILS_SGL_TMP);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  reg/dmem/smem ... ;
     */

    else if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    /*
     *  SET DP CHAN <CH_EXPR>:  drv_a/drv_b/cmp_a/cmp_b  ... ;
     */

    else if (dp_found_static_format (&format))
        dp_form_static_format (s, fp_chan, format); 

    /*
     *  SET DP CHAN <CH_EXPR>:  static definition to ... ;
     */

    else if (found (K_STATIC))

        dp_form_static_def (s, fp_chan);

    /*
     *  SET DP CHAN <CH_EXPR>:  | hsc | ...;
     *                          | ssd |
     */

    else if ( (hsx_type=found_id ("ssd")) || found_id ("hsc") )
        dp_hsc_set_stmts (s, fp_chan, hsx_type);
    
    /*
     *  SET DP CHAN <CH_EXPR>:  test head reg | to <wexpr>                           |
     *                                        | extended to adr <wexpr> data <wexpr> |
     */

    else if (found (K_TEST))
        {
        need_id ("head");
        need_id ("reg"); 
        if (found (K_TO))
            {
            el_set  = tsc_get_el (word_typ, DEFAULT_TC);
            fp_set  = tsc_build_fp (DP_SET_TH_REG, el_set);
        
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
            }
        else if (found_id ("extended"))
            {
            need (K_TO);
            need_id ("adr"); 

            /*
             *  building a 1-word argument using an expression tree.
             *  arg = (adr_word & 0x00ff) | (data_word << 8)
            */

            adr_node = tree_typ (BIT_AND_OP, ST_WORD, 0, get_expr(word_typ, DEFAULT_TC),
                                        fill_int_expr(ST_WORD, 0x00ff));
            need_id ("data"); 

            data_node = tree_typ (BIT_LSHIFT_OP, ST_WORD, 0, get_expr(word_typ, DEFAULT_TC),
                                        fill_int_expr(ST_WORD, 0x0008));

            arg_node = tree_typ (BIT_OR_OP, ST_WORD, 0, adr_node, data_node);
                                         
            el_set = tsc_fill_expr_el(arg_node);

            fp_set  = tsc_build_fp (DP_SET_TH_REG_EXT, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'to' or 'extended'");
        }

    /*
     *  SET DP CHAN <CH_EXPR>:  pin mode reg to <wexpr> ;
     */

    else if (found_id ("pin"))
        {
        need (K_MODE);
        need_id ("reg"); 
        need (K_TO);

        el_set  = tsc_get_el (word_typ, DEFAULT_TC);
        fp_set  = tsc_build_fp (DP_SET_PIN_MODE_REG, el_set);
        
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "chi,clo,config,cvh,cvl,driver,dut,dvh,dvl,hsc,ineg,ipos,isnk,isrc,marker,mode,period,pin,sgh,sgl,ssd,static,test,vhi,vlo,vref, or calfactor,");

    return;
    }

/*-h- VOID dp_form_set_clk (s, fp_chan) ........................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for 'set dp clk <ch_expr> ...'    :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_set_clk (STMT *s, FP_LIST *fp_chan)
    {
    WORD    clk_flags;
    E_LIST  *el_clk;
    E_LIST  *el_set;
    E_LIST  *el_tmp;
    FP_LIST *fp_clk;
    WORD    mem_type;


    clk_flags = 0;

    if (fp_chan->elist->expr->typ.base_typ == ST_SET) 
        {
        clk_flags              |= DP_CLK_SET_FLAG;
        fp_chan->elist->size    = DP_CLK_SET_SIZE;
        }

    /*
     *  SET DP CLK <CH_EXPR>:   freq to source <double_expr> [times <wexpr>] ;
     */

    if (found_id ("freq"))
        {
        clk_flags |= DP_CLK_FREQ_FLAG;

        need (K_TO); 
        need_id ("source"); 

        el_set = tsc_get_el (double_typ, DEFAULT_TC);

        if (found_id ("times"))
            {
            clk_flags  |= DP_CLK_TIMES_FLAG;
            el_tmp      = tsc_get_el (long_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'times', or 'end of line'");

        else
            el_tmp = tsc_fill_int_el (ST_LWORD, 0);

        tsc_append_el (&el_set, el_tmp);

        el_clk = tsc_fill_int_el (ST_WORD, clk_flags);

        tsc_append_el (&el_clk, el_set);

        fp_clk = tsc_build_fp (DP_SET_CLK, el_clk);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clk, fp_end);
        }

    else if (found_id ("period"))
        {
        need (K_TO);
        need_id ("source");

        el_set = tsc_get_el (double_typ, DEFAULT_TC);

        if (found_id ("over"))
            {
            clk_flags  |= DP_CLK_OVER_FLAG;
            el_tmp      = tsc_get_el (word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'over', or 'end of line'");

        else
            el_tmp = tsc_fill_int_el (ST_WORD, 0);

        tsc_append_el (&el_set, el_tmp);

        el_clk = tsc_fill_int_el (ST_WORD, clk_flags);

        tsc_append_el (&el_clk, el_set);

        fp_clk = tsc_build_fp (DP_SET_CLK, el_clk);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clk, fp_end);
        }

    /*
     *  SET DP CLK <CH_EXPR>:   cif ctrl reg <wexpr> to <wexpr> ;
     */

    else if (found_id ("cif"))
        {
        need_id ("ctrl");
        need_id ("reg");
        el_set      = tsc_get_el (word_typ, DEFAULT_TC);
        need (K_TO); 
        el_tmp      = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_append_el (&el_set, el_tmp);

        fp_clk = tsc_build_fp (DP_CLK_CIF_CTRL_SET, el_set);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clk, fp_end);
        }

     /*
      *  SET DP CLK <CH_EXPR>:   reg / smem / dmem ... ;
      */

    else if ( dp_found_memory_options ( &mem_type ) )
        dp_form_set_memory ( s, fp_chan, mem_type );
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'cif', 'dmem', 'freq', 'period', 'reg', or 'smem'");
    return;
    }


/*-h- VOID dp_form_set_config (s, fp_chan) ........................................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *                                                                                :
 *      Parses and forms write action packet for 'set dp chan <ch_expr> config'   :
 *      test statement.                                                           :
 *                                                                                :
 *  02/20/91    Wendy   Added with DP_QUICK new syntax                            :
 *................................................................................:  
 */
VOID dp_form_set_config (STMT *s, FP_LIST *fp_chan) 
    {
    TEXT     id[MAX_FNAME];


    E_LIST  *el_tri;
    E_LIST  *el_cmp;
    E_LIST  *el_drv;
    E_LIST  *el_load;
    E_LIST  *el_mux;

    FP_LIST *fp_tri, *fp_mux, *fp_load;
    FP_LIST *fp_drv_a, *fp_drv_b, *fp_cmp_a, *fp_cmp_b;
    FP_LIST *fp_ppf_a, *fp_ppf_b;

    WORD    mux_type = NO;
    WORD    mux_flag = NO;
    WORD    load_flag = NO;
    WORD    tristate_a_flag = NO;
    WORD    tristate_b_flag = NO;
    WORD    drive_a_flag = NO;
    WORD    drive_b_flag = NO;
    WORD    cmp_a_flag = NO;
    WORD    cmp_b_flag = NO;
    BOOL    comma_bool = NO;
    WORD    ppf_b_flag = NO;
    WORD    ppf_a_flag = NO;
    WORD    tristate_flag = NO;
    WORD    which_ppf;

    el_load = el_mux = el_tri = el_drv = el_cmp = (E_LIST *)NULL;
    fp_tri = fp_mux = fp_load = (FP_LIST *)NULL;
    fp_drv_a = fp_drv_b =fp_cmp_a = fp_cmp_b = (FP_LIST *)NULL;
    fp_ppf_a = fp_ppf_b = (FP_LIST *)NULL;
                                  

    /*
     *  SET DP CHAN ... CONFIG[URATION]:  to ... ;
     */

    need (K_TO); 
    if (found(L_EOL))
         p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
              "'drv_a/b','cmp_a/b','tristate_a/b','a mux option' or 'load'");
               
    while (!found(L_EOL))
        {
            if (found_id ("drv_a") )
                {
                if ((drive_a_flag) || (cmp_a_flag))
                      p_error (MULT_OPTION, "drv_a or cmp_a");

                drive_a_flag = YES;
                which_ppf = DP_PPF_A;
                if ( (next_tok()==K_CLOCK) || ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "xtal")) ))
                    {
                    el_drv  = dp_eval_drv_mode (which_ppf);
                    tsc_build_and_append_fp (&fp_drv_a, DP_CHAN_CLK_CONFIG, el_drv);
                    }
                else
                    {
                    el_drv  = dp_eval_drv_mode (which_ppf);
                    tsc_build_and_append_fp (&fp_drv_a, DP_CHAN_CONFIG, el_drv);
                    }
                }
            else if (found_id ("drv_b"))
                {
                if ((drive_b_flag) || (cmp_b_flag))
                      p_error (MULT_OPTION, "drv_b or cmp_b");

                drive_b_flag = YES;
                which_ppf = DP_PPF_B;
                if ( (next_tok()==K_CLOCK) || ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "xtal")) ))
                    {
                    el_drv  = dp_eval_drv_mode (which_ppf);
                    tsc_build_and_append_fp (&fp_drv_b, DP_CHAN_CLK_CONFIG, el_drv);
                    }
                else
                    {
                    el_drv  = dp_eval_drv_mode (which_ppf);
                    tsc_build_and_append_fp (&fp_drv_b, DP_CHAN_CONFIG, el_drv);
                    }
                }
            else if (found_id ("cmp_a"))
                {
                if ((drive_a_flag) || (cmp_a_flag))
                      p_error (MULT_OPTION, "drv_a or cmp_a");

                cmp_a_flag = YES;
                which_ppf = DP_PPF_A;
                el_cmp   = dp_eval_cmp_mode (which_ppf);
                tsc_build_and_append_fp (&fp_cmp_a, DP_CHAN_CONFIG, el_cmp);
                }
            else if (found_id ("cmp_b"))
                {
                if ((drive_b_flag) || (cmp_b_flag))
                      p_error (MULT_OPTION, "drv_b or cmp_b");

                cmp_b_flag = YES;
                which_ppf = DP_PPF_B;
                el_cmp   = dp_eval_cmp_mode (which_ppf);
                tsc_build_and_append_fp (&fp_cmp_b, DP_CHAN_CONFIG, el_cmp);
                }
            else if (found_id ("tristate_a"))
                {
                if (tristate_a_flag)
                      p_error (MULT_OPTION, "tristate_a");

                tristate_a_flag = YES;
                tristate_flag = YES;
                which_ppf = DP_PPF_A;
                el_tri = dp_eval_tri_args (which_ppf);
                tsc_build_and_append_fp (&fp_tri, DP_CHAN_TRISTATE, el_tri);
                }
            else if (found_id ("tristate_b"))
                {
                if (tristate_b_flag)
                      p_error (MULT_OPTION, "tristate_b");

                tristate_b_flag = YES;
                tristate_flag = YES;
                which_ppf = DP_PPF_B;
                el_tri = dp_eval_tri_args (which_ppf);
                tsc_build_and_append_fp (&fp_tri, DP_CHAN_TRISTATE, el_tri);
                }

                /***** MUXING OPTIONS *****/

            else if (found_id ("unmuxed"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = UNMUXED;
                mux_flag = YES;
                }
            else if (found_id ("muxed_down"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = MUXED_DOWN;
                mux_flag = YES;
                }
             else if (found_id ("muxed_up"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = MUXED_UP;
                mux_flag = YES;
                }
             else if (found_id ("drv_a_muxed_down"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = DRV_A_DOWN_MUXED;
                mux_flag = YES;
                }
             else if (found_id ("cmp_a_muxed_down"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = CMP_A_DOWN_MUXED;
                mux_flag = YES;
                }
             else if (found_id ("drv_a_muxed_up"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = DRV_A_MUXED_UP;
                mux_flag = YES;
                }
             else if (found_id ("cmp_a_muxed_up"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = CMP_A_MUXED_UP;
                mux_flag = YES;
                }
             else if (found_id ("drv_b_muxed_down"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = DRV_B_DOWN_MUXED;
                mux_flag = YES;
                }
             else if (found_id ("cmp_b_muxed_down"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = CMP_B_DOWN_MUXED;
                mux_flag = YES;
                }
             else if (found_id ("drv_b_muxed_up"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = DRV_B_MUXED_UP;
                mux_flag = YES;
                }
             else if (found_id ("cmp_b_muxed_up"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = CMP_B_MUXED_UP;
                mux_flag = YES;
                }
             else if (found_id ("loopback_d_da") || found_id ("loopback_dd_da"))
                {
                if (mux_flag)
                      p_error (MULT_OPTION, " a mux option");
                mux_type = ECL_INTERFACE;
                mux_flag = YES;
                }


            else if (found (K_LOAD))
                {
                if (load_flag)
                      p_error (MULT_OPTION, " load");
                load_flag = YES;
                el_load = dp_eval_load_args ();
                tsc_build_and_append_fp (&fp_load, DP_CHAN_LOAD_CURRENT, el_load);
                }   

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'drv_a/b','cmp_a/b','tristate_a/b','a mux option' or 'load'");

            if (found (O_COMMA))
                {
                comma_bool = YES;
                if (next_tok () == L_EOL)
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                      "'drv_a/b','cmp_a/b','tristate_a/b','a mux option' or 'load'");
                }

            else
                comma_bool = NO;

        }


        
    if (mux_flag)
        {
         el_mux = tsc_fill_int_el (ST_WORD, mux_type);
         tsc_build_and_append_fp (&fp_mux, DP_CHAN_MUX, el_mux);
        }

    if ((drive_a_flag) || (cmp_a_flag))
        {
        ppf_a_flag = YES;
        if (drive_a_flag)
            fp_ppf_a = fp_drv_a;
        else
            fp_ppf_a = fp_cmp_a;
        }
    if ((drive_b_flag) || (cmp_b_flag))
        {
        ppf_b_flag = YES;
        if (drive_b_flag)
            fp_ppf_b = fp_drv_b;
        else
            fp_ppf_b = fp_cmp_b;
        }

    if (mux_flag & load_flag & ppf_a_flag & ppf_b_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_ppf_b, fp_tri, fp_load, fp_end);
/****5****/
    else if (mux_flag & load_flag & ppf_a_flag & ppf_b_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_ppf_b, fp_load, fp_end);

    else if (mux_flag & load_flag & ppf_a_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_tri, fp_load, fp_end);

    else if (mux_flag & load_flag & ppf_b_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_b, fp_tri, fp_load, fp_end);

    else if (mux_flag & ppf_a_flag & ppf_b_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_ppf_b, fp_tri, fp_end);

    else if (load_flag & ppf_a_flag & ppf_b_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_ppf_b, fp_tri, fp_load, fp_end);
/*****4*****/
    else if (ppf_a_flag & ppf_b_flag & load_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_ppf_b, fp_load, fp_end);

    else if (ppf_a_flag & ppf_b_flag & mux_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_ppf_b, fp_end);

    else if (ppf_a_flag & ppf_b_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_ppf_b, fp_tri, fp_end);

    else if (ppf_a_flag & mux_flag & load_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_load, fp_end);

    else if (ppf_a_flag & mux_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_tri, fp_end);

    else if (ppf_a_flag & load_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_tri, fp_load, fp_end);

    else if (ppf_b_flag & mux_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_b, fp_tri, fp_end);

    else if (ppf_b_flag & load_flag & tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_b, fp_tri, fp_load, fp_end);

    else if (ppf_b_flag & mux_flag & load_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_b, fp_load, fp_end);

    else if (tristate_flag & mux_flag & load_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_tri, fp_load, fp_end);

/*****3******/
    else if (ppf_a_flag & mux_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_a, fp_end);

    else if (ppf_a_flag & load_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_load, fp_end);

    else if (ppf_a_flag & tristate_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_tri, fp_end);

    else if (ppf_b_flag & mux_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_ppf_b, fp_end);

    else if (ppf_b_flag & load_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_b, fp_load, fp_end);

    else if (ppf_b_flag & tristate_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_b, fp_tri, fp_end);

    else if (load_flag & tristate_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_tri, fp_load, fp_end);

    else if (mux_flag & tristate_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_tri, fp_end);

    else if (mux_flag & load_flag )
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_load, fp_end);

    else if (ppf_a_flag & ppf_b_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_ppf_b, fp_end);
/*****2****/
    else if (ppf_a_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_end);

    else if (ppf_b_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_b, fp_end);

    else if (tristate_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_tri, fp_end);

    else if (mux_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mux, fp_end);

    else if (load_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_load, fp_end);
/****1***/
    return;
    }

/*-h- VOID dp_form_set_data_reg (s, fp_chan, reg) ..............................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *      WORD        reg         - data register to be written                  :
 *                                                                             :
 *      Parses and forms write action packet for 'set dp chan <ch_expr>        :
 *      <> data reg to <wexpr>' test statement.                                :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_set_data_reg (STMT *s, FP_LIST *fp_chan, WORD reg)
    {
    E_LIST  *el_set, *el_data, *el_array;
    FP_LIST *fp_set;

    
    /*
     *  SET DP CHAN ... DATA:   reg to <wexpr> ;
     */

    el_array = (E_LIST *)NULL;

    if (need_id ("reg") && need(K_TO))
        {
        if ((fp_chan->opcode == DP_LIST_VD) || (fp_chan->opcode == DP_LIST))
            {
            fp_chan->opcode++;
            el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
            el_array->flags = BLK_DATA;
            reg |=0x100;
            el_data = tsc_fill_int_el(ST_WORD,0);
            }
        else
            el_data = tsc_get_el(word_typ, DEFAULT_TC);
        el_set = tsc_fill_int_el(ST_WORD, reg);
        tsc_append_el(&el_set,el_data);
        fp_set = tsc_build_fp (DP_SET_DATA_REG, el_set);
        tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_set, fp_end);
        }
    return;
    }

/*-h- VOID dp_form_set_device (s, device_id) ...................................
 *
 *      STMT        *s          - the statement that is parsed
 *      WORD        device_id   - device identifier
 *
 *      Parses and forms write action packet for 'set dp ... <ch_expr> ...'
 *      test statement.
 *
 *  REVISION HISTORY:
 *  09-Apr-92   Dan     Removed the SPG case (spr2272)
 *  03-Apr-91   Dan     Removed call to "dp_form_set_spg()". Now direct from dp_stmts.
 *  30-Mar-90   ALEX    Added call to "dpg_set_stmts()"
 *  19-Sep-89   ALEX    Added call to "vms8_set_stmts()" where also included
 *                      the memory options.
 *  14-Sep-89   ALEX    Added "vms8" as a device with memory options.
 *  05-Sep-89   ALEX    Added "dp_form_set_spg()" if device is DP_SPG_BD.
 *  27-Jul-89   ALEX    Added "spg" as a device with memory options.
 *  07-Jul-89   ALEX    Included 'jsri' in the error message.
 *..............................................................................
 */
VOID dp_form_set_device (STMT *s, WORD device_id)
    {

    FP_LIST *fp_chan;
    WORD     mem_type;

    /*
     *  SET DP <DEVICE>:    <ch_expr> ... ;
     */
    fp_chan = dp_parse_chan (device_id);

    /*
     *  SET DP CHAN <CH_EXPR>:  ... ;
     */
    if (device_id == DP_CHAN_BD)
        dp_form_set_chan (s, fp_chan);

    /*
     *  SET DP CLK <CH_EXPR>:   ... ;
     */
    else if (device_id == DP_CLOCK_BD)
        dp_form_set_clk (s, fp_chan);

    /*
     *  SET DP IPG <CH_EXPR>:   ... ;
     */
    else if (device_id == DP_IPG_BD)
        ipg_set_stmts (s, fp_chan);

    /*
     *  SET DP DPG <CH_EXPR>:  ... ;
     */
    else if (device_id == DP_DPG_BD)
        dpg_set_stmts (s, fp_chan);

    /*
     *  SET DP DSP <CH_EXPR>:   ... ;
     */
    else if (device_id == DP_DSP_BD)
        dsp_set_stmts (s, fp_chan);

    /*
     *  SET DP VMS8 <CH_EXPR>:   ... ;
     */
    else if (device_id == DP_VMS8_BD)
        vms8_set_stmts (s, fp_chan);

    /*
     *  SET DP ? <CH_EXPR>:   reg/smem/dmem ... ;
     */
    else if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'reg', 'smem', or 'dmem'");
    return;
    }


/*-h- VOID dp_form_set_driver (s, fp_chan) ........................................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *                                                                                :
 *      Parses and forms write action packet for 'set dp chan <ch_expr> driver'   :
 *      test statement.                                                           :
 *                                                                                :
 *  03/5/91    Wendy   Added with DP_QUICK new syntax                             :
 *................................................................................:  
 */
VOID dp_form_set_driver (STMT *s, FP_LIST *fp_chan) 
    {


    E_LIST  *el_driver, *el_static, *el_ppf_cmd;

    FP_LIST *fp_driver;

    WORD    update_flag = NO;
    WORD    cmd_opt = NO;

    el_driver = el_static = el_ppf_cmd = (E_LIST *)NULL;
    fp_driver = (FP_LIST *)NULL;

    /*
     *  SET DP CHAN ... DRIVER:  ... ;
     */
                                      

    if (found (K_TO))
        {
        if (found_id("config") || found_id("configuration"))
            {
            update_flag = YES;
            el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
            el_ppf_cmd= tsc_fill_int_el (ST_WORD, 0);
            tsc_append_el (&el_static, el_ppf_cmd);
            }

        else if (found(K_STATIC))                
            {                               
            update_flag = YES;              
            el_static = dp_eval_static_mode() ;
            }                                                                   

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'static' or 'config[uration]'");
        }

    else if ((found_id ("high")) || (found_id ("hi")))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DHI_PULSE | PPFCMD_DAH_PULSE));
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else if ((found_id ("low")) || (found_id ("lo")))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DLO_PULSE | PPFCMD_DAH_PULSE));
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else if (found_id ("on"))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, PPFCMD_DAH_PULSE);
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else if (found_id ("off"))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, PPFCMD_DAL_PULSE);
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else if ((found_id ("off_high")) || (found_id ("off_hi")))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DHI_PULSE | PPFCMD_DAL_PULSE));
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else if ((found_id ("off_low")) || (found_id ("off_lo")))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_NO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DLO_PULSE | PPFCMD_DAL_PULSE));
        tsc_append_el (&el_static, el_ppf_cmd);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'to','hi[gh]','lo[w]','on','off','off_hi[gh]', or 'off_lo[w]'");
 

    el_driver = tsc_fill_int_el (ST_WORD, update_flag);
    tsc_append_el (&el_driver, el_static);

    tsc_build_and_append_fp (&fp_driver, DP_CHAN_DRIVER, el_driver);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_driver, fp_end);

    return ;       
    }
/*-h- VOID dp_form_set_dut (s, fp_chan) ........................................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *                                                                                :
 *      Parses and forms write action packet for 'set dp chan <ch_expr> dut path  :
 *      [drv/cmp] calfactors to ...' test statement.                              :
 *                                                                                :
 *  03/18/91    Wendy   Added with DP_QUICK new syntax                            :
 *................................................................................:  
 */
VOID dp_form_set_dut (STMT *s, FP_LIST *fp_chan) 
    {

    E_LIST  *el_dut, *el_tmp, *el_array, *el_max;
    FP_LIST *fp_dut;   
    WORD    flag;
    WORD    count;


    el_dut = el_tmp = el_array = el_max = (E_LIST *)NULL;
    fp_dut = (FP_LIST *)NULL;

    flag = DP_DUT_BOTH;
    count = ONE;

    /*
     *  SET DP CHAN <set> DUT : path drv/cmp calfactors to  ... ;
     *              <word>
     *              <list>
     */                                                   

    need_id("path");
    if (found_id("drv"))
        flag &= DP_DUT_DRV;
    if (found_id("cmp"))
        flag &= DP_DUT_CMP;
    if (found(L_EOL))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'drv', 'cmp',or 'calfactors'");

    need_id("calfactors");                                  
    need (K_TO);

    /*
     *  SET DP CHAN <list> DUT PATH [DRV/CMP] CALFACTORS TO:  <float_array> ;
     *              
     */  
/****    if (fp_chan->elist->next->expr->e_type == X_LISTCON)*****/

    if ((fp_chan->opcode == DP_LIST_VD) || (fp_chan->opcode == DP_LIST))
        {
        fp_chan->opcode++;  /**** Increment opcode to a sequencial list ****/
        flag |= DP_DUT_LIST;
        el_dut = tsc_fill_int_el (ST_WORD, flag);
        el_array          = tsc_get_el (flt_array_typ, DEFAULT_TC);
        el_array->flags   = BLK_DATA;
        el_max          = tsc_fill_int_el ( ST_WORD,
                ( el_array->expr->typ.dim->hi * el_array->expr->typ.dim->size )/4 );
        tsc_append_el (&el_dut, el_max);

        fp_dut         = tsc_build_fp (DP_DUT_PATH_ARRAY, el_dut);
        tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_dut, fp_end);
        return;
        }

    /*
     *  SET DP CHAN <set> DUT PATH [DRV/CMP] CALFACTORS TO: <flt_expr>   ;
     *              <word>
     */  
    else 
        {
        el_tmp = tsc_get_el (float_typ, DEFAULT_TC);
        el_dut = tsc_fill_int_el (ST_WORD, flag);
        tsc_append_el (&el_dut, el_tmp);
    
        tsc_build_and_append_fp (&fp_dut, DP_DUT_PATH_EXPR, el_dut);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_dut, fp_end);
        return ;       
        }                  
    }


/*-h- VOID dp_form_set_marker (s, fp_chan) .....................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *      E_LIST      *el_period  - expression list of the period clause         :
 *                                                                             :
 *      Parses and forms write action packet for 'Set dp ... marker ...' test  :
 *      statement.                                                             :
 *                                                                             :
 *  01/10/91    Wendy   Changed for DP_QUICK                                   :
 *                                -added period option                         :
 *                                -commented out absolute & relative ref       :
 *                                  this will not supported in this statement  :
 *.............................................................................:
 */
VOID dp_form_set_marker (STMT *s, FP_LIST *fp_chan, E_LIST *el_period)
    {

    BOOL        comma_bool;
    TSC_OPT     def_opt;
    TSC_OPT     dir_opt;
    E_LIST      *el_marker;
    E_LIST      *el_tmp_list;
    E_LIST      *el_tmp,*el_array_data;
    FP_LIST     *fp_marker;
    TSC_OPT     ref1_opt;
    TSC_OPT     ref2_opt;
    BOOL        pass1_bool;
    WORD        type_flags = DEFAULT_TC;
    TDEF        exp_type;


    fp_marker       = (FP_LIST *)NULL;
    def_opt.found   = YES;
    ref1_opt.found  = NO;
    dir_opt.found   = NO;
    ref2_opt.found  = NO;
    exp_type        = float_typ;

    sprintf (def_opt.err_txt, "%s",
                "'absolute', 'relative', 'end of line', or ','");

    sprintf (ref1_opt.err_txt, "%s",
                "'rising', 'falling', 'end of line', or ','");

    sprintf (dir_opt.err_txt, "%s",
                "'absolute', 'relative', 'end of line', or ','");

    sprintf (ref2_opt.err_txt, "%s", "'end of line', or ','");

    /*First word of AP is place holder for dp driver to insert length of channel list*/
    el_marker = tsc_fill_int_el(ST_WORD,1);
    tsc_append_el(&el_marker,el_period);        

    el_tmp = (E_LIST *)NULL;
    el_array_data = (E_LIST *)NULL;

    /* check to see if <chan_id> is a list*/
    if ((fp_chan->opcode == DP_LIST) || (fp_chan->opcode == DP_LIST_VD))
        {
            fp_chan->opcode++;              /*use a non sequential list */
            exp_type = flt_array_typ;       /*allow float array data */
            type_flags = type_flags | SCALAR;   /*also allow a single float value */
        }


    /*
     *  ... MARKER: {<t_list> to <fexpr> [absolute/relative ... }, ... ;
     */


    for (comma_bool = YES, pass1_bool = YES; comma_bool; pass1_bool = NO)
        {
        ref1_opt.found  = NO;
        dir_opt.found   = NO;
        ref2_opt.found  = NO;

        /*
         *  ... MARKER: { <t_list> to <fexpr> [absolute/relative ... ;
         */
         

        el_tmp_list =  dp_eval_t_list (pass1_bool); 
        tsc_append_el(&el_marker,el_tmp_list);


        /*
         *  ... MARKER <T_LIST>:    to <fexpr> ... ;
         */


        need (K_TO);
        el_tmp = tsc_get_el (exp_type, type_flags);
        if (el_tmp->expr->typ.dim)
        {
            el_tmp_list->expr->value.vals.val |= 0x100;
            tsc_append_el(&el_array_data,el_tmp);
            el_tmp = tsc_fill_flt_el(ST_FLOAT,0.0);
        }


        tsc_append_el(&el_marker,el_tmp);

        /*
         *  ... { <T_LIST> TO <FEXPR>:   [absolute ... ;
         */
         
         if (found_id ("absolute"))
            {
            /*
             *  OUCH!   THIS OPTION IS NOT IMPLEMENTED IN THE DRIVER YET.
             */

            p_error (GENERIC, "'absolute ref' option not implemented!");

            }


        /*
         *  ... { <T_LIST> TO <FEXPR>:   [relative ... ;
         */
         
        else if (found_id ("relative"))
            {
            /*
             *  OUCH!   THIS OPTION IS NOT IMPLEMENTED IN THE DRIVER YET.
             */

            p_error (GENERIC, "'relative ref' option not implemented!");

            }
            
        else if (!found (O_COMMA))
            {
            tsc_check_opt_errs (&ref2_opt, &dir_opt, &ref1_opt,
                                    &def_opt);
            comma_bool = NO;
            }

        }

    /* 
    This is the NULL terminator for the variable marker function packet
    do not touch!!!
    */
    tsc_fill_and_append_int_el(&el_marker,ST_WORD,0);

    tsc_build_and_append_fp (&fp_marker, DP_CHAN_MARKER_ARR, el_marker);
    tsc_build_write_ap (s, el_array_data, fp_dev, fp_chan, fp_marker, fp_end);

    return;
    }

/*-h- VOID dp_form_set_memory (s, fp_chan, mem_type) ...........................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *      WORD        mem_type    - type of memory to be set
 * 
 *  SYNTAX:
 *  1.  "set dp (clk)/(ipg)/(spg)/(chan)/(chana)/(chanb)/(chanab)/(vms20)/(vms8) 
 *       <ch_expr> (reg)/(smem)/(dmem) [(r818)/(l818)] (msb)/(lsb)
 *       [(incr)/(decr)/(hold)] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *       data width <wexpr> (to <wexpr>)/([for <wexpr> times] to <warray>)/
 *       ([for <wexpr> times] seq to <warray>)"
 *..............................................................................
 */
VOID dp_form_set_memory (STMT *s, FP_LIST *fp_chan, WORD mem_type)
    { 

    E_LIST      *el_adr;
    E_LIST      *el_array;
    E_LIST      *el_for;
    E_LIST      *el_set;
    E_LIST      *el_tmp;
    TSC_OPT     for_opt;
    FP_LIST     *fp_adr;
    FP_LIST     *fp_set;

   
    el_array = (E_LIST *)NULL;

    /*
     *  SET DP ... REG/SMEM/DMEM:  [r818/l818] msb/lsb ... ;
     */

    el_set = dp_eval_primative_xfer ();

    /*
     *  SET DP ... MSB/LSB:  [hold/incr/decr] adr <lexpr> ... ;
     *
     *      NOTE:   DP_?_ADR opcodes must be consecutively ordered 
     *                  (reg, static, dynamic)!
     */

    el_adr  = dp_eval_primative_adr ();
    fp_adr  = tsc_build_fp (DP_ADR_REG + mem_type, el_adr);
   
    /*
     *  SET DP ... ADR <LEXPR>:     [packed <wexpr>] [of size <wexpr>] ... ;
     */

    el_tmp  = dp_eval_packed_and_width ();

    tsc_append_el (&el_set, el_tmp);

    /*
     *  SET DP ... DATA WIDTH <WEXPR>:  [for <wexpr> times] ... ;
     */
 
    el_for = dp_eval_for_n_times (&for_opt);


    /*
     *  SET DP ... [FOR <WEXPR> TIMES]:     to <wexpr>/<w_array> ... ;
     */

    if (found (K_TO))
        {
        /*
         *  If [FOR <WEXPR> TIMES] was specified then we want to write the 
         *      an array of values.
         */

        if (for_opt.found)
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, BLK_DATA);
            tsc_append_el (&el_set, el_for);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

            el_array        = tsc_get_el (wd_lwd_array_typ, DEFAULT_TC);
            el_array->flags = BLK_DATA;
            }

        else
            {
            el_tmp = tsc_get_el (wd_array_typ, SCALAR);

            if (el_tmp->expr->typ.dim)
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, BLK_DATA);
                tsc_append_el (&el_set, el_for);
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

                el_array        = el_tmp;
                el_array->flags = BLK_DATA;
                }

            else
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
                tsc_append_el (&el_set, el_for);
                tsc_append_el (&el_set, el_tmp); 
                }
            }
        }

    /*
     *  SET DP ... [FOR <WEXPR> TIMES]:     seq to <warray> ... ;
     */

    else if (found_id ("seq"))
        {
        need (K_TO);

        /*
         *  All "sequentially" opcodes HAVE TO BE one more than their normal
         *      counterparts, OR ELSE THE SHIT WILL HIT THE FAN!
         */

        fp_chan->opcode++;

        tsc_fill_and_append_int_el (&el_set, ST_WORD, BLK_DATA);
        tsc_append_el (&el_set, el_for);
        tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

        el_array        = tsc_get_el (wd_lwd_array_typ, DEFAULT_TC);
        el_array->flags = BLK_DATA;
        }

    else
        {
        if (for_opt.found)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'seq' or 'to'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'for', 'seq', or 'to'");
        }

    /*
     *  NOTE:   DP_SET_? opcodes must be consecutively ordered 
     *              (reg, static, dynamic)!
     */

    fp_set = tsc_build_fp (DP_SET_REG + mem_type, el_set);

    tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_adr, fp_set, fp_end);

    return;
    }

/*-h- VOID dp_form_set_modes (s, fp_chan) ......................................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *
 *  NOTE:  In statement 1 the first three options can be in any order among them
 *         BUT they always preceed the part in curly brackets.
 *
 *  SYNTAX:
 *  1.  "set dp chan <chan_id> mode to ...
 *       ... [load on/off/norm/term_lo/term_hi and/,] [muxed/unmuxed] { [and/,
 *       (drv_a/drv_b (tristate arz/frz/nrz/nrz4/active_0/active_1) /
 *                    (driver (on [optional markers])/off) /
 *                    (static format [xtal] (high/hi)/(low/lo)/clkhi12/clklo12/
 *                                   clkhi34/clklo34/clkhi1234/clklo1234/) ) /
 *       (cmp_a/cmp_b [edge]/[window]/[doublet] [no fail]) ] } {}"
 *
 *  REVISION HISTORY:
 *  13-Mar-91   Wendy   CHANGED WITH DP_QUICK     -added error messages to force user
 *                      to use the "config" "static def" and/or "driver" statements
 *                      this "mode" statement is being obsoleted
 *  12-Jan-90   ALEX    Altered code to reflect above syntax.
 *..............................................................................
 */
VOID dp_form_set_modes (STMT *s, FP_LIST *fp_chan)
    {

    E_LIST  *el_atype, *el_btype, *el_load;
    FP_LIST *fp_mode;
    WORD     board_type = NO;
    BOOL     found_load_arg = NO;
    BOOL     found_mux_arg = NO;

    el_atype = el_btype = el_load = (E_LIST *)NULL;
    fp_mode  = (FP_LIST *)NULL;

/*** NECESSARY TO REQUIRE USE OF NEW SYNTAX AND OBSELETE THE MODE STMT   DP_QUICK ***/

    need (K_TO);

    if (found (K_LOAD))
        {
        found_load_arg = YES;
        el_load = dp_eval_load_args ();

        if (!found (L_EOL))
            {
            if ( (found (K_AND)) || (found (O_COMMA)) )
                ;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'and', ',', or 'end of line'");
            }

        tsc_build_and_append_fp (&fp_mode, DP_CHAN_CURRENT_LOADS, el_load);
        }

    if (found_id ("muxed"))
        {
        tsc_build_and_append_fp (&fp_mode, DP_CHAN_MUXED, (E_LIST *)NULL);
        found_mux_arg = YES;
        }
    else if (found_id ("unmuxed"))
        {
        tsc_build_and_append_fp (&fp_mode, DP_CHAN_UNMUXED, (E_LIST *)NULL);
        found_mux_arg = YES;
        }

    if (found_id ("drv_a"))
        {
        board_type = DP_CHAN_A_BD;
        el_atype   = dp_eval_drv_a_b (board_type);
        tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);

        if (!found (L_EOL))
            {
            if ( (found (K_AND)) || (found (O_COMMA)) )
                {
                if (found_id ("drv_b"))
                    {
                    board_type = DP_CHAN_B_BD;
                    el_btype   = dp_eval_drv_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);
                    }
                else if (found_id ("cmp_b"))
                    {
                    board_type = DP_CHAN_B_BD;
                    el_btype   = dp_eval_cmp_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                              "'drv_b' or 'cmp_b'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'and', ',', or 'end of line'");
            }
        }
    else if (found_id ("drv_b"))
        {
        board_type = DP_CHAN_B_BD;
        el_btype   = dp_eval_drv_a_b (board_type);
        tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);

        if (!found (L_EOL))
            {
            if ( (found (K_AND)) || (found (O_COMMA)) )
                {
                if (found_id ("drv_a"))
                    {
                    board_type = DP_CHAN_A_BD;
                    el_atype   = dp_eval_drv_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);
                    }
                else if (found_id ("cmp_a"))
                    {
                    board_type = DP_CHAN_A_BD;
                    el_atype   = dp_eval_cmp_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                              "'drv_a' or 'cmp_a'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'and', ',', or 'end of line'");
            }
        }
    else if (found_id ("cmp_a"))
        {
        board_type = DP_CHAN_A_BD;
        el_atype   = dp_eval_cmp_a_b (board_type);
        tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);

        if (!found (L_EOL))
            {
            if ( (found (K_AND)) || (found (O_COMMA)) )
                {
                if (found_id ("drv_b"))
                    {
                    board_type = DP_CHAN_B_BD;
                    el_btype   = dp_eval_drv_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);
                    }
                else if (found_id ("cmp_b"))
                    {
                    board_type = DP_CHAN_B_BD;
                    el_btype   = dp_eval_cmp_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                              "'drv_b' or 'cmp_b'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'and', ',', or 'end of line'");
            }
        }
    else if (found_id ("cmp_b"))
        {
        board_type = DP_CHAN_B_BD;
        el_btype   = dp_eval_cmp_a_b (board_type);
        tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_btype);

        if (!found (L_EOL))
            {
            if ( (found (K_AND)) || (found (O_COMMA)) )
                {
                if (found_id ("drv_a"))
                    {
                    board_type = DP_CHAN_A_BD;
                    el_atype   = dp_eval_drv_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);
                    }
                else if (found_id ("cmp_a"))
                    {
                    board_type = DP_CHAN_A_BD;
                    el_atype   = dp_eval_cmp_a_b (board_type);
                    tsc_build_and_append_fp (&fp_mode, DP_SET_MODE, el_atype);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                              "'drv_a' or 'cmp_a'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'and', ',', or 'end of line'");
            }
        }

    else if (found (L_EOL) && ( found_load_arg || found_mux_arg ))
        ;
    else if ( !found_mux_arg )
        {
        if ( !found_load_arg )
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'load', 'muxed', 'unmuxed', 'drv_a', 'drv_b', 'cmp_a', 'cmp_b' or 'end of line'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'muxed', 'unmuxed', 'drv_a', 'drv_b', 'cmp_a', 'cmp_b' or 'end of line'");
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'drv_a', 'drv_b', 'cmp_a', 'cmp_b', or 'end of line'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_mode, fp_end);
    return;
    }

/*-h- VOID dp_form_set_rails (s, fp_chan, option) ..............................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for the 'Set dp chan <ch_expr>    :
 *      to ...' test statement.                                                :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *         91    Wendy   Changed for DP_QUICK                                   :
 *  14-Dec-89    ALEX    Changed opcodes for ISNK & ISRC from DP_RAILS_?* to   :
 *                       DP_?*_RAILS                                           :
 *.............................................................................:
 */
VOID dp_form_set_rails (STMT    *s, FP_LIST *fp_chan, WORD    option)
    {
    WORD    count;
    E_LIST  *el_cvh;
    E_LIST  *el_cvl;
    E_LIST  *el_dvl;
    E_LIST  *el_dvh;
    E_LIST  *el_isnk;
    E_LIST  *el_isrc;
    E_LIST  *el_vref;
    E_LIST  *el_array_data;

    E_LIST  *el_tmp;
    E_LIST  *el_rails;
    E_LIST  *el_sig_guards;

    E_LIST  *el_sgh;
    E_LIST  *el_sgl;

    FP_LIST *fp_rails;
    FP_LIST *fp_sig_guards;

    TEXT    *err_msg;

    WORD    i;
    WORD    mask;
    WORD    opt_list;
    WORD    opt_list_sg;
    WORD    opt_num;
    TEXT    txt_buf[257];
    WORD        type_flags = DEFAULT_TC;
    TDEF        exp_type;

    exp_type = float_typ;

    el_dvh  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_dvl  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_cvh  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_cvl  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_vref = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_isrc = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_isnk = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_sgh  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);
    el_sgl  = tsc_fill_flt_el (ST_FLOAT, DP_RAILS_INVALID);

    opt_list        = option;
    opt_num         = 1;

    /*
     *  SET DP CHAN <CH_EXPR> <RAIL_ARG> TO:    <fexpr>, { <rail_arg> ... } ;
     */

    /* check to see if <chan_id> is a list*/
    if ((fp_chan->opcode == DP_LIST) || (fp_chan->opcode == DP_LIST_VD))
        {
            fp_chan->opcode++;              /*use a non sequential list */
            exp_type = flt_array_typ;       /*allow float array data */
            type_flags = type_flags | SCALAR;   /*also allow a single float value */
        }

    el_tmp = tsc_get_el (exp_type, type_flags);

    switch (opt_list)
        {
        case DP_RAILS_DVH:
            el_dvh = el_tmp;
            break;

        case DP_RAILS_DVL:
            el_dvl = el_tmp;
            break;

        case DP_RAILS_CVH:
            el_cvh = el_tmp;
            break;

        case DP_RAILS_CVL:
            el_cvl = el_tmp;
            break;

        case DP_RAILS_VREF:
            el_vref = el_tmp;
            break;

        case DP_RAILS_ISRC:
            el_isrc = el_tmp;
            break;

        case DP_RAILS_ISNK:
            el_isnk = el_tmp;
            break;

        case DP_RAILS_SGH_TMP:
            el_sgh = el_tmp;
            break;

        case DP_RAILS_SGL_TMP:
            el_sgl = el_tmp;
            break;
        }

    while (found (O_COMMA))
        {
        if (opt_list == (DP_RAILS_OPT_MASK | DP_RAILS_SGH_TMP | DP_RAILS_SGL_TMP))
            p_error (ALL_OPTIONS, "dp rail");

        /*
         *  ... <FEXPR>,:   dvh/vhi to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        if ((found_id ("dvh")) || (found_id ("vhi")))
            {
            if (opt_list & DP_RAILS_DVH)
                p_error (MULT_OPTION, "dvh', or 'vhi");

            need (K_TO);
    
            el_dvh      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_DVH;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   dvl/vlo to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if ((found_id ("dvl")) || (found_id ("vlo")))
            {
            if (opt_list & DP_RAILS_DVL)
                p_error (MULT_OPTION, "dvl', or 'vlo");

            need (K_TO);
    
            el_dvl      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_DVL;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   cvh/chi to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if ((found_id ("cvh")) || (found_id ("chi")))
            {
            if (opt_list & DP_RAILS_CVH)
                p_error (MULT_OPTION, "cvh', or 'chi");

            need (K_TO);
    
            el_cvh      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_CVH;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   cvh/chi to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if ((found_id ("cvl")) || (found_id ("clo")))
            {
            if (opt_list & DP_RAILS_CVL)
                p_error (MULT_OPTION, "cvl', or 'clo");

            need (K_TO);
    
            el_cvl      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_CVL;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   vref to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if (found_id ("vref"))
            {
            if (opt_list & DP_RAILS_VREF)
                p_error (MULT_OPTION, "vref");

            need (K_TO);
    
            el_vref     = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_VREF;
            opt_num++;
            }
       
        /*
         *  ... <FEXPR>,:   isrc/ipos to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if ((found_id ("isrc")) || (found_id ("ipos")))
            {
            if (opt_list & DP_RAILS_ISRC)
                p_error (MULT_OPTION, "isrc', or 'ipos");

            need (K_TO);

            el_isrc     = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_ISRC;
            opt_num++;
            }
    

        /*
         *  ... <FEXPR>,:   isnk/ineg to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if ((found_id ("isnk")) || (found_id ("ineg")))
            {
            if (opt_list & DP_RAILS_ISNK)
                p_error (MULT_OPTION, "isnk', or 'ineg");

            need (K_TO);
    
            el_isnk     = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_ISNK;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   sgh to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if (found_id ("sgh"))
            {
            if (opt_list & DP_RAILS_SGH_TMP)
                p_error (MULT_OPTION, "sgh");

            need (K_TO);
    
            el_sgh      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_SGH_TMP;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   sgl to <fexpr>, { <rail_arg> to <fexpr> } ;
         */

        else if (found_id ("sgl"))
            {
            if (opt_list & DP_RAILS_SGL_TMP)
                p_error (MULT_OPTION, "sgl");

            need (K_TO);
    
            el_sgl      = tsc_get_el (exp_type, type_flags);
            opt_list   |= DP_RAILS_SGL_TMP;
            opt_num++;
            }

        /*
         *  ... <FEXPR>,:   BAD RAIL OPTION !
         */

        else
            { 
            txt_buf[0]  = (TEXT)0;
            err_msg     = txt_buf;
            count       = 0;

            for (i = 0, mask = 1; i < DP_RAILS_NUM_OPT; i++, mask <<= 1)
                {
                if ((opt_list & mask) == 0)
                    {
                    switch (mask) 
                        {
                        case DP_RAILS_DVH:
                            strcat (err_msg, "'dvh'(vhi)");
                            count++;
                            break;
        
                        case DP_RAILS_DVL:
                            strcat (err_msg, "'dvl'(vlo)");
                            count++;
                            break;
        
                        case DP_RAILS_CVH:
                            strcat (err_msg, "'cvh'(chi)");
                            count++;
                            break;
        
                        case DP_RAILS_CVL:
                            strcat (err_msg, "'cvl'(clo)");
                            count++;
                            break;
        
                        case DP_RAILS_VREF:
                            strcat (err_msg, "'vref'");
                            count++;
                            break;
        
                        case DP_RAILS_ISRC:
                            strcat (err_msg, "'isrc'(ipos)");
                            count++;
                            break;

                        case DP_RAILS_ISNK:
                            strcat (err_msg, "'isnk'(ineg)");
                            count++;
                            break;

                        case DP_RAILS_SGH_TMP:
                            strcat (err_msg, "'sgh'");
                            count++;
                            break;

                        case DP_RAILS_SGL_TMP:
                            strcat (err_msg, "'sgl'");
                            count++;
                            break;

                        }

                    if (count == (DP_RAILS_NUM_OPT - opt_num))
                        i = DP_RAILS_NUM_OPT;

                    else if (count == (DP_RAILS_NUM_OPT - opt_num - 1))
                        strcat (err_msg, ", or ");

                    else
                        strcat (err_msg, ", ");
                    } 
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }
        } /* end of while loop that parses the line */

    /* at this point the option flags must be separated, using "opt_list" for
       the 7 standard rails and opt_list_sg to the 2 signal guards.
    */
    opt_list_sg = opt_list >> 7;
    opt_list &= DP_RAILS_OPT_MASK;

    /* now ready to build the fp's and ap */

    el_rails = (E_LIST *)NULL;
    fp_rails = (FP_LIST *)NULL;
    el_sig_guards = (E_LIST *)NULL;
    fp_sig_guards = (FP_LIST *)NULL;
    el_array_data = (E_LIST *)NULL;

    if (el_dvh->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_dvh);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_DVH << 8);
        }
    else
        tsc_append_el (&el_rails, el_dvh);

    if (el_dvl->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_dvl);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_DVL << 8);
        }
    else
        tsc_append_el (&el_rails, el_dvl);

    if (el_cvh->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_cvh);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_CVH << 8);
        }
    else
        tsc_append_el (&el_rails, el_cvh);

    if (el_cvl->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_cvl);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_CVL << 8);
        }
    else
        tsc_append_el (&el_rails, el_cvl);

    if (el_vref->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_vref);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_VREF << 8);
        }
    else
        tsc_append_el (&el_rails, el_vref);

    if (el_isrc->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_isrc);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_ISRC << 8);
        }
    else
        tsc_append_el (&el_rails, el_isrc);

    if (el_isnk->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_isnk);
        tsc_fill_and_append_flt_el(&el_rails,ST_FLOAT,0.0);
        opt_list |= (DP_RAILS_ISNK << 8);
        }
    else
    tsc_append_el (&el_rails, el_isnk);

    if (el_sgh->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_sgh);
        tsc_fill_and_append_flt_el(&el_sig_guards,ST_FLOAT,0.0);
        opt_list_sg |= (DP_RAILS_SGH << 8);
        }
    else
    tsc_append_el (&el_sig_guards, el_sgh);

    if (el_sgl->expr->typ.dim)
        {
        tsc_append_el(&el_array_data, el_sgl);
        tsc_fill_and_append_flt_el(&el_sig_guards,ST_FLOAT,0.0);
        opt_list_sg |= (DP_RAILS_SGL << 8);
        }
    else
    tsc_append_el (&el_sig_guards, el_sgl);

    /* if needed, build the fp for the 7 standard rails */
    if(opt_list)
        {
        /*Place holder for chan list size, will be filled in by DP driver*/
        el_tmp = tsc_fill_int_el(ST_WORD, 1);
        /*next word is rail participation flags. upper byte flags indicate array data */
        tsc_fill_and_append_int_el (&el_tmp, ST_WORD, opt_list);
        tsc_append_el(&el_tmp, el_rails);
    
        fp_rails = tsc_build_fp (DP_CHAN_RAIL_ARR, el_tmp);
        }

    /* if needed, build the fp for the 2 signal guards */
    if(opt_list_sg)
        {
        /*Place holder for chan list size, will be filled in by DP driver*/
        el_tmp = tsc_fill_int_el(ST_WORD, 1);
        /*next word is rail participation flags. upper byte flags indicate array data */
        tsc_fill_and_append_int_el (&el_tmp, ST_WORD, opt_list_sg);
        tsc_append_el(&el_tmp, el_sig_guards);
    
        fp_sig_guards = tsc_build_fp (DP_CHAN_SIG_GUARD, el_tmp);
        }
    /* build the ap */

    tsc_build_write_ap (s, el_array_data, fp_dev, fp_chan, fp_rails, fp_sig_guards, fp_end);

    return;
    }


/*-h- VOID dp_form_static_def (s, fp_chan) ........................................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *                                                                                :
 *      Parses and forms write action packet for                                  :
 *      'set dp chan <ch_expr> static definition' test statement                  :
 *                                                                                :
 *  03/6/91     Wendy   Added with DP_QUICK new syntax                            :
 *................................................................................:  
 */
VOID dp_form_static_def (STMT *s, FP_LIST *fp_chan) 
    {
    E_LIST  *el_cmp;
    E_LIST  *el_drv;

    FP_LIST *fp_drv_a, *fp_drv_b, *fp_cmp_a, *fp_cmp_b;
    FP_LIST *fp_ppf_a, *fp_ppf_b;

    WORD    drive_a_flag = NO;
    WORD    drive_b_flag = NO;
    WORD    cmp_a_flag = NO;
    WORD    cmp_b_flag = NO;
    WORD    ppf_b_flag = NO;
    WORD    ppf_a_flag = NO;
    WORD    which_ppf;

    el_drv = el_cmp = (E_LIST *)NULL;
    fp_drv_a = fp_drv_b =fp_cmp_a = fp_cmp_b = (FP_LIST *)NULL;
    fp_ppf_a = fp_ppf_b = (FP_LIST *)NULL;
                                  

    /*
     *  SET DP CHAN ... STATIC: definition to ... ;
     */

    if (!(found_id ("definition") || found_id("def")))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'definition' or 'def'");

    need (K_TO); 
    do
        {
        if (found_id ("drv_a") )
            {
            if ((drive_a_flag) || (cmp_a_flag))
                  p_error (MULT_OPTION, "drv_a or cmp_a");

            drive_a_flag = YES;
            which_ppf = DP_PPF_A;
            el_drv = dp_eval_drv_definition(which_ppf);

            tsc_build_and_append_fp (&fp_drv_a, DP_CHAN_STATIC_DEF, el_drv);
            }
        else if (found_id ("drv_b"))
            {
            if ((drive_b_flag) || (cmp_b_flag))
                  p_error (MULT_OPTION, "drv_b or cmp_b");

            drive_b_flag = YES;
            which_ppf = DP_PPF_B;
            el_drv = dp_eval_drv_definition(which_ppf);

            tsc_build_and_append_fp (&fp_drv_b, DP_CHAN_STATIC_DEF, el_drv);
            }
        else if (found_id ("cmp_a"))
            {
            if ((drive_a_flag) || (cmp_a_flag))
                  p_error (MULT_OPTION, "drv_a or cmp_a");

            cmp_a_flag = YES;
            which_ppf = DP_PPF_A;
            el_cmp = dp_eval_cmp_definition(which_ppf);

            tsc_build_and_append_fp (&fp_cmp_a, DP_CHAN_STATIC_DEF, el_cmp);
            }
        else if (found_id ("cmp_b"))
            {
            if ((drive_b_flag) || (cmp_b_flag))
                  p_error (MULT_OPTION, "drv_b or cmp_b");

            cmp_b_flag = YES;
            which_ppf = DP_PPF_B;
            el_cmp = dp_eval_cmp_definition(which_ppf);

            tsc_build_and_append_fp (&fp_cmp_b, DP_CHAN_STATIC_DEF, el_cmp);
            }

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'drv_a/b' or 'cmp_a/b'");

        }    while (found (O_COMMA));


        
    if ((drive_a_flag) || (cmp_a_flag))
        {
        ppf_a_flag = YES;
        if (drive_a_flag)
            fp_ppf_a = fp_drv_a;
        else
            fp_ppf_a = fp_cmp_a;
        }
    if ((drive_b_flag) || (cmp_b_flag))
        {
        ppf_b_flag = YES;
        if (drive_b_flag)
            fp_ppf_b = fp_drv_b;
        else
            fp_ppf_b = fp_cmp_b;
        }
    if ( ppf_a_flag && ppf_b_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_ppf_b, fp_end);

    else if ( ppf_a_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_a, fp_end);

    else if ( ppf_b_flag)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_ppf_b, fp_end);

    return;
    }

/*-h- VOID dp_form_static_format (s, fp_chan, format) ..........................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *      WORD        format      - type of format specified                     :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_static_format (STMT    *s, FP_LIST *fp_chan, WORD    format)
    { 
    
    TSC_OPT     def_opt;
    E_LIST      *el_fmt_a;
    E_LIST      *el_fmt_b;
    E_LIST      *el_format;
    WORD        fmt_a;
    WORD        fmt_b;
    FP_LIST     *fp_format;
    TSC_OPT     marker_opt;
    TSC_OPT     src_opt;


    el_fmt_a            = (E_LIST *)NULL;
    el_fmt_b            = (E_LIST *)NULL;
    def_opt.found       = YES;
    marker_opt.found    = NO;
    src_opt.found       = NO;

    sprintf (def_opt.err_txt, "%s", 
                "'with', 'marker', 'source', 'and', 'end of line', or ','");

    sprintf (marker_opt.err_txt, "%s", 
                "'source', 'and', 'end of line', or ','");

    sprintf (src_opt.err_txt, "%s", "'and', 'end of line', or ','");

    /*
     *  SET DP ... {DRV_A/DRV_B/CMP_A/CMP_B:  <format clause>} [,/and {} ... ;
     */

     if (format & DP_SIDE_A_MASK)
        {
        fmt_a       = format & DP_SIDE_A_MASK;
        el_fmt_a    = dp_eval_format (fmt_a, &marker_opt, &src_opt);

        if (found (O_COMMA) || found (K_AND))
            {
            marker_opt.found    = NO;
            src_opt.found    = NO;

            sprintf (def_opt.err_txt, "%s", 
                        "'with', 'marker', 'source', or 'end of line'");

            sprintf (marker_opt.err_txt, "%s", 
                        "'source', or 'end of line'");

            sprintf (src_opt.err_txt, "%s", "'end of line'");

            if (dp_found_static_format (&format))
                {
                fmt_b       = format & DP_SIDE_B_MASK;
                el_fmt_b    = dp_eval_format (fmt_b, &marker_opt, &src_opt);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'drv_b', or 'cmp_b'");
            }
        
        else
            {
            tsc_fill_and_append_int_el (&el_fmt_b, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_b, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_b, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_b, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_b, ST_WORD, 0);
            }
        }

     else
        {
        fmt_b       = format & DP_SIDE_B_MASK;
        el_fmt_b    = dp_eval_format (fmt_b, &marker_opt, &src_opt);

        if (found (O_COMMA) || found (K_AND))
            {
            marker_opt.found    = NO;
            src_opt.found       = NO;

            sprintf (def_opt.err_txt, "%s", 
                        "'with', 'marker', 'source', or 'end of line'");

            sprintf (marker_opt.err_txt, "%s", 
                        "'source', or 'end of line'");

            sprintf (src_opt.err_txt, "%s", "'end of line'");

            if (dp_found_static_format (&format))
                {
                fmt_a       = format & DP_SIDE_A_MASK;
                el_fmt_a    = dp_eval_format (fmt_a, &marker_opt, &src_opt);
                }
 
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'drv_a', or 'cmp_a'");
            }

        else
            {
            tsc_fill_and_append_int_el (&el_fmt_a, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_a, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_a, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_a, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_fmt_a, ST_WORD, 0);
            }
        } 

    tsc_check_opt_errs (&src_opt, &marker_opt, &def_opt);

    el_format = tsc_fill_int_el (ST_WORD, format);

    tsc_append_el (&el_format, el_fmt_a);
    tsc_append_el (&el_format, el_fmt_b);

    fp_format = tsc_build_fp (DP_STATIC_MODE, el_format);
    
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_format, fp_end);
    return;
    }
/*-h- VOID dp_read_head_count (s)   .........,..................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses and forms write and read action packet for                      :
 *      'read dp head count into <w_exptr>                                     :
 *      test statement.                                                        :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_read_head_count (STMT *s) 
    {

    FP_LIST *fp_read;
    LVAL     lval_read;

        need_id ("count");
        fp_read = fill_fp (DP_READ_HEAD_CNT, (E_LIST *)NULL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);

        need_id ("into");
        get_lval (&word_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);

    return;
    }
/*-h- VOID dp_read_failing_chans (s) ...........................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses and forms write and read action packet for                      :
 *                                                                             :
 *       read dp [ipg <expr>] failing chans into <bool/set>                    :
 *                                                                             :
 *       [, cpa into <int>] [, dpa into <int>] [, cycle count into <int>]      :                 :
 *                                                                             :
 *          [, fail counter into <word>] [, logging error into <bool>]         :
 *                                                                             :
 *  Next Version...                                                            :
 *         [,on chan <chan_id>]                                                :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_read_failing_chans (STMT *s, FP_LIST *ipg_chan) 
    {
    WORD     flags = 0;                       
    E_LIST  *el_flags;
    FP_LIST *fp_read;
    LVAL     lval_slb, lval_cpa, lval_dpa, lval_cycle, lval_fail_ctr, lval_logging_error;
    WORD     read_type;
    TEXT     txt_buf[257];
    WORD     count;
    WORD     opt_num = 0;
    WORD     mask;
    WORD     i;
    TEXT    *err_msg;

    if (ipg_chan)
        flags |= RD_FAIL_IPG;

    if ( (found_id ("chan"))
        || (found_id ("chans"))
            || (found_id ("channels")))
        ;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'chan', chans', or 'channels'");
    need_id ("into");
    get_lval (&bool_set_typ, &lval_slb, DEFAULT_TC);

    if (lval_slb.typ.base_typ == ST_BOOLEAN)
        {
        read_type = 0; /* BOOL */
        tsc_build_and_append_read_ap (s, RD_BOOLEAN, &lval_slb);
        }
     else if (lval_slb.typ.base_typ == ST_SET)
        {
        read_type = 1; /* SET */
        tsc_build_and_append_read_ap (s, RD_SET, &lval_slb);
        }

    while (found (O_COMMA))
        {
        if ((( flags & ( RD_FAIL_CPA | RD_FAIL_DPA | RD_FAIL_CYCLE | RD_FAIL_CTR_VALUE | RD_LOG_ERROR_BOOL ))
                    == ( RD_FAIL_CPA | RD_FAIL_DPA | RD_FAIL_CYCLE | RD_FAIL_CTR_VALUE | RD_LOG_ERROR_BOOL )))
            p_error (MISSING_TOK, ",", "'end of line'");
        else if ((!(flags & RD_FAIL_CPA)) && (found_id ("cpa")))
            {
            need_id ("into");
            get_lval (&word_typ, &lval_cpa, DEFAULT_TC);
            flags |= RD_FAIL_CPA;
            opt_num++;
            }
        else if ((!(flags & RD_FAIL_DPA)) && (found_id ("dpa")))
            {
            need_id ("into");
            get_lval (&lword_typ, &lval_dpa, DEFAULT_TC);
            flags |= RD_FAIL_DPA;
            opt_num++;
            }
        else if ((!(flags & RD_FAIL_CYCLE)) && (found_id ("cycle")))
            {
            need_id ("count");
            need_id ("into");
            get_lval (&lword_typ, &lval_cycle, DEFAULT_TC);
            flags |= RD_FAIL_CYCLE;
            opt_num++;
            }
        else if ((!(flags & RD_FAIL_CTR_VALUE)) && (found_id ("fail")))
            {
            need_id ("count");
            need_id ("into");
            get_lval (&word_typ, &lval_fail_ctr, DEFAULT_TC);
            flags |= RD_FAIL_CTR_VALUE;
            opt_num++;
            }

        else if ((!(flags & RD_LOG_ERROR_BOOL)) && (found_id ("logging")))
            {
            need_id ("error");
            need_id ("into");
            get_lval (&bool_typ, &lval_logging_error, DEFAULT_TC);
            flags |= RD_LOG_ERROR_BOOL;
            }
#ifdef ALLOW_CHANS
/*------------ This will be added later... For now use all channels ------------------*/
        else if ((!(flags & RD_FAIL_ON_CHAN)) && (found_id ("on")))
            {
            need_id ("chans");
            flags |= RD_FAIL_ON_CHAN;
            fp_chan = dp_parse_chan (DP_CHAN_BD);
            opt_num++;
            }     
#endif
        else
            {
            txt_buf[0]  = (TEXT)0;
            err_msg     = txt_buf;
            count       = 0;

            for (i = 0, mask = 1; i < NUMBER_FAILING_OPTIONS; i++, mask <<= 1)
                {
                if ((flags & mask) == 0)
                    {
                    switch (mask)
                        {
                        case RD_FAIL_CPA:
                            strcat (err_msg, "'cpa'");
                            count++;
                            break;

                        case RD_FAIL_DPA:
                            strcat (err_msg, "'dpa'");
                            count++;
                            break;

                        case RD_FAIL_CYCLE:
                            strcat (err_msg, "'cycle'");
                            count++;
                            break;

                        case RD_FAIL_CTR_VALUE:
                            strcat (err_msg, "'fail'");
                            count++;
                            break;

                        case RD_LOG_ERROR_BOOL:
                            strcat (err_msg, "'logging'");
                            count++;
                            break;
                        }

                    if (count == (NUMBER_FAILING_OPTIONS - opt_num))
                        i = NUMBER_FAILING_OPTIONS;
                    else if (count == (NUMBER_FAILING_OPTIONS - 1 - opt_num))
                        {
                        if ( count == 1 )
                            strcat (err_msg, " or ");
                        else
                            strcat (err_msg, ", or ");
                        }
                    else
                        strcat (err_msg, ", ");
                    }
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }

        } /* end of while loop that parses the line */

        el_flags = tsc_fill_int_el (ST_WORD, flags);
        tsc_fill_and_append_int_el (&el_flags, ST_WORD, read_type);
        fp_read = fill_fp (DP_RD_FAIL_CHAN_SGL, el_flags);

        if (flags & RD_FAIL_IPG)
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, ipg_chan, fp_read, fp_end);
        else
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);

        if (flags & RD_FAIL_CPA)
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_cpa);
        if (flags & RD_FAIL_DPA)
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_dpa);
        if (flags & RD_FAIL_CYCLE)
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_cycle);
        if (flags & RD_FAIL_CTR_VALUE)
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_fail_ctr);
        if (flags & RD_LOG_ERROR_BOOL)
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_logging_error);
    return;
    }

/*-h- VOID dp_form_read_clk (s, fp_chan) .......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp_chan    - function packet for the chan expr            :
 *                                                                             :
 *      Parses and forms write action packet for the test statements:          :
 *          read dp clk <ch_expr> cif ctrl reg <wexpr> into <word_var>         :
 *              or                                                             :
 *          read dp clk <ch_expr> [reg/smem/dmem] ...                          :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_form_read_clk (STMT *s, FP_LIST *fp_chan)
    {
    E_LIST  *el_read;
    FP_LIST *fp_read;
    LVAL     lval_read;
    WORD     mem_type;

    /*
     *  READ DP CLK <CH_EXPR>:  cif ctrl reg <wexpr> into <word> ;
     */

    if (found_id ("cif"))
        {
        need_id ("ctrl");
        need_id ("reg");
        el_read  = tsc_get_el (word_typ, DEFAULT_TC);

        need_id ("into");

        get_lval (&word_typ, &lval_read, DEFAULT_TC);

        fp_read = tsc_build_fp (DP_CLK_CIF_CTRL_READ, el_read);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        }

    /*
     *  SET DP CLK <CH_EXPR>:   reg/smem/dmem ... ;
     */
    else if (dp_found_memory_options (&mem_type))
        dp_form_read_memory (s, fp_chan, mem_type);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'cif', 'dmem', 'reg', or 'smem'");
    return;
    }
