/*******************************************************************************
 * dp_stmts.c - Parser for LTX2 Digital Pin test statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY: (Most Recent First)
 *
 *  02-10-22    son     Alignment project: Remove dp_unload_stmts and 
 *                      PMGR-related calls.
 *  97-01-15    rtp     HSDP add enable/disable dp chan <wsl> hiper ssd
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  95-Jan-23   RTP     Changed error message
 *  19-May-94   alb     fixed gnu warnings: search on gnu
 *  94-Apr-14   Ken/rtp Added code for dp_read_failing_chans
 *  04-13-94    JEC     Fixed bug in dp_enb_stmts() SPR 5038
 *  03-02-94    alski   Changed new_calloc to calloc.
 *  94-Jan-25   RTP     Added read dp chan ...
 *  01-10-93    JEC     Modified dp_enb_stmts() & dp_disable_stmts() to support
 *                      the following syntax:
 *                        "enable/disable dp chan <chan_id> high slew rate"
 *  01-07-93    Dan     Modified dp_enb_stmts() & dp_disable_stmts() to support
 *                      the following syntax:
 *                        "enable/disable dp chan <chan_id> ssd
 *                        "enable/disable dp chan <chan_id> ssd marker offset calfactors"
 *  08-31-92    Dan     In dp_store_stmts(), removed the range checking of states
 *                      1-100 for the SPG case. The driver does it. (spr 3095)
 *  92-Apr-02   RTP     Changed error messages
 *  03-19-92    Dan     Modified dp_enb_stmts() & dp_disable_stmts() to support
 *                      the following syntax:
 *                        "enable/disable dp chan <chan_id> hsc marker offset calfactors"
 *                      Also moved "enable/disable dp chan <> hsc" & "abort dp chan <> hsc"
 *                      from hsc_stmts.c to this file since little coding is needed.
 *  03-13-92    SKIP    Modified dp_enb_stmts() to support new syntax for high accuary
 *                      SR4.4. (original 08-18-91 pre SR4.4 development)
 *                      "enable dp chan <chan_id> trim adjust calfactors"
 *                      "enable dp chan <chan_id> frequency adjust calfactors"
 *  03-13-92    SKIP    Modified dp_disable_stmts() to support new syntax for high accuary
 *                      SR4.4. (original 08-18-91 pre SR4.4 development)
 *                      "disable dp chan <chan_id> trim adjust calfactors"
 *                      "disable dp chan <chan_id> frequency adjust calfactors"
 *  02-05-92    Dan     Merged enable dp chan <> hsc ...
 *                             disable dp chan <> hsc ...
 *                             abort dp chan <> hsc ...   from 4.3
 *  11-05-91    judd	ANSI Task Force
 *  91-Oct-13   BET     Added load dp state <num> on spg statement
 *  91-Oct-02   BET     Added store dp state <num> on spg statement
 *  02-11-91   Wendy    Added the following missing code
 *                      Modified dp_read_stmts to include "read dp head count ..."
 *                      Added "load/store dp state <> on vms8/20 <>" to dp_load/store_stmts
 *        				Added "load/store dp state <> on chan <>" to dp_load/store_stmts
 *						Fixed clear vms8 problem
 *  91-Aug-14   BET     Added calls for connect and disconnect spg statements
 *  91-Jul-12   BET     Added parsing of SPG disconnect statements.
 *  91-Apr-26   RTP     Added "reset dp vms8/vms20 <> pattern indices"
 *  04-03-91    Dan     Added calls to spg_stmts.c in read_, load_, set_, & conn_ stmts
 *  03-19-91    lynn    Check for vms8 in clear statements
 *  03-16-91    SKIP    Modified dp_disable_stmts() to support new syntax:
 *                      "disable dp chan <chan_expr> marker offset calfactors" and
 *                      "disable dp chan <chan_expr> trim offset calfactors".
 *  03-16-91    SKIP    Modified dp_enb_stmts() to support new syntax:
 *                      "enable dp chan <chan_expr> marker offset calfactors" and
 *                      "enable dp chan <chan_expr> trim offset calfactors".
 *  02-06-91    wendy   Added dp_enb_stmts() and dp_disable(), currently it only
 *                      applies to device type of channel and is used for control
 *                      of high voltage pin card mode
 *  09-21-90    FLB     Added include of head_util.h since pm_opcodes.h now needs it.
 *  09-May-90   ALEX    Altered code in routines "dp_conn_stmts()" and "dp_dcon_
 *                      stmts()" to send an action packet to the PM in addition
 *                      to the one sent to the DP.
 *                      Also included files "tm_bidir.h" and "pm_defs.h".
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *                      Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to
 *                      find which statements require more than one USE stmt
 *                      when we will implement it. Delete this comment after
 *                      implementation.
 *------------------------------------------------------------------------------
 *------------------------------------------------------------------------------
 *  12-Jan-90   ALEX    Fixed a call to tsc_get_el() so that it passes a TDEF as
 *                      expected and not a pointer to a TDEF, in dp_load_stmts()
 *  09-Jan-90   Ken     Added code in routine 'dp_load_stmts(s)' to generate
 *                      syntax for load dp with <file> .... for images
 *  05-Jan-90   ALEX    Added code in routine 'dp_unload_stmts(s)' to generate
 *                      not only a BIF call, but also a WRITE ACTION PACKET to
 *                      the DP DRIVER.
 *  12-Dec-89   ALEX    Added routine 'dp_unload_stmts(s)' to unload patterns.
 *  06-Dec-89   ALEX    Added parsing of "vms8" in 'dp_load_stmts()'.
 *  17-Oct-89   ALEX    Moved from "dp_start_stmts()" the code for "START DP IPG
 *                      ..." to "ipg_start_stmts(s)" in file 'ipg_stmts.c' and
 *                      placed call to "p_error()" if neither 'ipg' nor 'chan'.
 *  13-Oct-89   ALEX    Added "dp_clear_stmts(s)" for ipg and vms20.
 *  12-Oct-89   ALEX    Added "dp_meas_stmts(s)" for vms8 and vms20.
 *  06-Oct-89   ALEX    Added parsing of Ipg in "dp_dcon_stmts()", added parsing
 *                      of Ipg and removed old code 'connect dp ipg <wexpr> to
 *                      clk ...' in "dp_conn_stmts()".
 *  19-Sep-89   ALEX    Added call to "vms8_dcon_stmts(s)" in "dp_dcon_stmts()"
 *  14-Sep-89   ALEX    Added call to "vms8_conn_stmts(s)" in "dp_conn_stmts()"
 *  06-Aug-89   ALEX    Added in "dp_load_stmts()" call to "dp_form_load_spg()"
 *                      for the syntax: 'load dp spg (send/recv) <wexpr> ...'.
 *  20-Jul-89   ALEX    Changed syntax in "dp_load_stmts()"
 *                      from : load dp pattern[s] [(on ipg ...)/(with ...)]
 *                      to   : load dp pattern[s] on ipg ...
 *  14-Jul-89   ALEX    Added call to "dp_mclk_dcon_stmts(s)" in "dp_dcon_stmts()"
 *                      for Master Clock syntax.
 *  13-Jul-89   ALEX    Added call to "dp_mclk_conn_stmts(s)" in "dp_conn_stmts()"
 *                      for Master Clock syntax.
 *  12-Jul-89   ALEX    Added call to "dp_mclk_set_stmts(s)" in "dp_set_stmts()"
 *                      for Master Clock syntax.
 *  16-May-89   DAW     Added new load fast sequencer statement.
 *  24-Apr-89   JTM     Added load dp pattern on ipg <word> with <pat_list>
 *  15-Mar-89   DAW     Changed dsp to vms20.
 *  06-Feb-89   DAW     Added dp_abort_stmts ().
 *  27-Jan-89   DAW     Added dp_gate_stmts ().
 *  05-Dec-89   DAW     Fixed calls of tsc_get_and_append_el to include 
 *                      type checking flags.
 *  04-Dec-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                      flags.
 *  08-Sep-88   DAW     Fix bug with connect dp ipg:  last option is a word.
 *                      Fix bug with set clk freq:  scale opt is an lword.
 *  02-Sep-88   DAW     Added 'set dp clk', 'connect clk & ipg' syntax.
 *  02-Sep-88   DAW     Added calls to dsp_load_stmts and dsp_conn_stmts.
 *  31-Aug-88   DAW     Rewrote dp_start_stmts ().
 *  30-Aug-88   DAW     Rewrote dp_load_stmts ().
 *  29-Aug-88   DAW     Added calls to dp_form_set_rails ().
 *  25-Aug-88   DAW     Added call to dp_form_set_modes ().
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter. 
 *                      Moved subroutines to DP_SUBS.C.
 *  22-Aug-88   DAW     Clean up merged code.
 *  17-Aug-88   KPB     Merge with Digital Pattern Compiler Project.
 *  11-Aug-88   DAW     Created file.
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h> 
#include "include/dp_stmts.h"
#include "include/ltx2.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/tsc_form_subs.h"
#include "include/statement.h"
#include "include/dp_mclk_stmts.h"
#include "include/ipg_stmts.h"
#include "include/dp_form_subs.h"
#include "include/heap.h"
#include "include/dsp_subs.h"
#include "include/dp_subs.h"
#include "include/dsp_stmts.h"
#include "include/spg_stmts.h"
#include "include/hsc_stmts.h"
#include "include/expr.h"

#include "include/lex.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/cmds.h"
#include "include/tc_cmds.h"
#include "include/dp_fcttab.h"
#include "include/dp_ckytab.h"
#include "include/dp_ap_const.h" 
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"
#include "include/tm_bidir.h"
#include "include/tsc_subs.h" 
#include "include/vms8_stmts.h"
#include "include/dp_stmts.h"
#include "include/dp_chan_registers.h" 

/*-h-   VOID dp_abort_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses an "abort dp ..." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_abort_stmts (STMT    *s)
    {

    FP_LIST *fp_abort;
    FP_LIST *fp_chan;


    /*
     *  ABORT DP:   ipg <ch_expr> pattern ;
     */

    if (found_id ("ipg"))
        {
        fp_chan = dp_parse_chan (DP_IPG_BD);
        need (K_PATTERN);
        fp_abort = tsc_build_fp (DP_ABORT_IPG, (E_LIST *)NULL);
        }    

    /*
     *  ABORT DP:  chan <hsc_id> hsc ...
     */
    else if (found_id ("chan"))
        {                               
        fp_chan = dp_parse_chan (DP_CHAN_BD);
        need_id ("hsc");
        fp_abort = tsc_build_fp (DP_CHAN_HSC_ABORT, (E_LIST *)NULL);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'ipg' or 'chan'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_abort, fp_end);
    }

/*-h-   VOID dp_clear_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "clear dp ..." test statement and returns it
 *
 *  NOTE:    ALREADY PARSED:    "CLEAR DP"
 *..............................................................................
 */
EXPORT VOID dp_clear_stmts (STMT    *s)
    {

    /*
     *  CLEAR DP:   vms20 ...;
     */
    if (found_id ("vms20"))
        dsp_clr_stmts (s);

    /*
     *  CLEAR DP:   vms8 ...;
     */
    else if (found_id ("vms8"))
        vms8_clr_stmts (s);

    /*
     *  CLEAR DP:   ipg ...;
     */
    else if (found_id ("ipg"))
        ipg_clear_stmts (s);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'vms20', 'vms8' or 'ipg'");
    }

/*-h-   VOID dp_conn_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "CONNECT DP"
 *      SYNTAX : 
 *      1.  "connect dp vms20 ..."
 *      2.  "connect dp vms8  ..."
 *      3.  "connect dp master ..."
 *      4.  "connect dp ipg  ..."
 *      5.  "connect dp chan ..."
 *      6.  "connect dp clk reference to (internal source)/(pm line <wexpr>)"
 *      7.  "connect dp timeline [invert] a/b/c to pmclock line <wexpr>"
 *      8.  "connect dp spg ..."
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Statement 7 above is one of them sending aps
 *  to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *
 *  REVISION HISTORY:
 *  03-Apr-91   Dan     Added direct call for "SPG" to spg_conn_stmts
 *  09-May-90   ALEX    Altered code of statement 7 to send an action packet to
 *                      the PM in addition to the one sent to the DP.
 *  06-Oct-89   ALEX    Added parsing of Ipg (ipg_conn_stmts(s)), and removed
 *                      old code 'connect dp ipg <wexpr> to clk ...'.
 *  14-Sep-89   ALEX    Added parsing of VMS8 (vms8_conn_stmts(s))
 *  13-Jul-89   ALEX    Added parsing of MASTER CLOCK (dp_mclk_conn_stmts(s))
 *..............................................................................
 */
VOID dp_conn_stmts (STMT    *s)
    {

    E_LIST  *el_conn, *el_pm, *el_data;
    FP_LIST *fp_conn, *fp_pm, *fp_sec_dev;
    WORD     tline = NO;        /* Used for the DP ap in stmt 7 */
    WORD     tl_pm_opt = NO;    /* Used for the PM ap in stmt 7 */


    /*  Initialize the local variables to NULL.
     */
    el_conn = el_pm = el_data = (E_LIST *)NULL;
    fp_conn = fp_pm = fp_sec_dev = (FP_LIST *)NULL;

    /*
     *  CONNECT DP:     vms20 ... ;
     */
    if (found_id ("vms20"))
        dsp_conn_stmts (s);

    /*
     *  CONNECT DP:     vms8 ... ;
     */
    else if (found_id ("vms8"))
        vms8_conn_stmts (s);

    /*
     *  CONNECT DP:     master clock ... ;
     */
    else if (found_id ("master"))
        dp_mclk_conn_stmts (s);

    /*
     *  CONNECT DP:     clk reference to | internal source |
     *                                   | pm line <wexpr> |
     */
    else if (found_id ("clk"))
        {
        need_id ("reference");
        need (K_TO);
        
        if (found_id ("internal"))
            {
            need_id ("source");
        
            el_conn = tsc_fill_int_el (ST_WORD, DP_CONN_CLK_INT);
            // gnu wants 0 instead of NULL
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0); 
            }

        else if (found_id ("pm"))
            {
            need_id ("line");

            el_conn = tsc_fill_int_el (ST_WORD, DP_CONN_CLK_PM);

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            }

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'internal', or 'pm'");

        fp_conn = tsc_build_fp (DP_CONNECT_CLK, el_conn);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
        }

    /*
     *  CONNECT DP:     ipg <ch_expr> serial match to fail line <wexpr>;
     *
     *  NOTE:  ALEX  Removed code for old syntax 'connect dp ipg <wexpr> to
     *                     clk <wexpr> (freq over)/(period times) <wexpr>'.
     */
    else if (found_id ("ipg"))   
        ipg_conn_stmts (s);

    /*
     *  CONNECT DP:     chan <ch_expr> ... ;
     */
    else if (found_id ("chan"))
        dp_form_conn_chan (s); 

    /*
     *  CONNECT DP:     spg ... ;
     */
    else if (found_id ("spg"))
        spg_conn_stmts (s);

/*
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. The Statement below is one of them, sending
 *  aps to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 */
    /*
     *  CONNECT DP:     timeline [invert] a/b/c to pmclock line <wexpr> ;
     */
    else if (found_id ("timeline"))
        {
        if (found_id ("invert"))
            tline = DP_TIMELINE_INV;
        else // gnu wants 0 instead of NULL
            tline = 0;

        /* CONNECT DP TIMELINE [INVERT]:   a/b/c to pmclock line <wexpr> ;
         */
        if (found_id ("a"))
            {
            tline |= DP_TIMELINE_A;
            tl_pm_opt = DP_TL_A;
            }
        else if (found_id ("b"))
            {
            tline |= DP_TIMELINE_B;
            tl_pm_opt = DP_TL_B;
            }
        else if (found_id ("c"))
            {
            tline |= DP_TIMELINE_C;
            tl_pm_opt = DP_TL_C;
            }
        else if (tline)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'a', 'b', or 'c'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'invert', 'a', 'b', or 'c'");

        /* Build the first action packet and send it to the DP
         */
        el_conn = tsc_fill_int_el (ST_WORD, tline);
        need (K_TO);
        need_id ("pmclock");
        need_id ("line");

        /* Get data in separate E_LIST since DP and PM needs it.
         */
        el_data = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_append_el (&el_conn, el_data);
        fp_conn = tsc_build_fp (DP_CON_TLINE_PM, el_conn);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);

        /* Set up a STMT, prepare E_LISTs with data, FP_LIST with device,
         * FP_LIST with the opcode and write second ap to TM_PACEMAKER.
         */
        s->cont                          = new_stmt();
        s->cont->s_type                  = AP_WRITE;
        // gnu wants 0 instead of NULL
        s->cont->typ.write_ap.w_ap_flags = 0;
        s->cont->typ.write_ap.device     = TM_PACEMAKER;

        fp_sec_dev = tsc_build_fp (TM_PACEMAKER, (E_LIST *)NULL);

        /* Create an E_LIST and pass to it as E_TERM the datum from "el_dut"
         * converted into a SET. Set the size field equal to the max allowed
         * set so "tsc_build_write_ap()" can calculate the length of ap at
         * compile time.
         */
        el_pm = (E_LIST *) calloc(1, sizeof (E_LIST));
        el_pm->expr = convert_int_to_set (el_data->expr);
        el_pm->size = PM_MAX_BIDIR_LINES;

/*******************************************************************************
 *  REMEMBER TO REPLACE THE "RULE" WITH THE CORRECT ONE !!!!!!!!!!!!!!!!!!!!!!
 ******************************************************************************/
        tsc_fill_and_append_int_el (&el_pm, ST_WORD,
            BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_NO_DISCONN, BIDIR_DISCONN_ALL));
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, TM_DPC);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, DP_TL_SYS);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, tl_pm_opt);

        fp_pm = tsc_build_fp (PM_BIDIR_DRIVE, el_pm);
        tsc_build_write_ap (s->cont, (E_LIST *)NULL, fp_sec_dev, fp_pm, fp_end);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
        "'vms20', 'vms8', 'master', 'clk', 'ipg', 'chan', 'spg', or 'timeline'");
    }

/*-h-   VOID dp_dcon_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "DISCONNECT DP"
 *      SYNTAX : 
 *      1.  "disconnect dp vms20 ..."
 *      2.  "disconnect dp vms8  ..."
 *      3.  "disconnect dp master ..."
 *      4.  "disconnect dp ipg  ..."
 *      5.  "disconnect dp spg ..."
 *      6.  "disconnect dp chan ..."
 *      7.  "disconnect dp timeline [invert] a/b/c to pmclock line <wexpr>"
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Statement 6 above is one of them sending aps
 *  to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *
 *  REVISION HISTORY:
 *  14-Aub-91   BET     Added parsing of SPG
 *  09-May-90   ALEX    Altered code of statement 6 to send an action packet to
 *                      the PM in addition to the one sent to the DP.
 *  06-Oct-89   ALEX    Added parsing of Ipg (ipg_dcon_stmts(s)).
 *  19-Sep-89   ALEX    Added parsing of VMS8 (vms8_dcon_stmts(s))
 *  14-Jul-89   ALEX    Added parsing for MASTER CLOCK (dp_mclk_dcon_stmts(s)
 *..............................................................................
 */
VOID dp_dcon_stmts (STMT    *s)
    {

    E_LIST  *el_dcon, *el_pm, *el_data;
    FP_LIST *fp_dcon, *fp_pm, *fp_sec_dev;
    WORD     tline = NO;        /* Used for the DP ap in stmt 6 */
    WORD     tl_pm_opt = NO;    /* Used for the PM ap in stmt 6 */

    /*  Initialize the local variables to NULL.
     */
    el_dcon = el_pm = el_data = (E_LIST *)NULL;
    fp_dcon = fp_pm = fp_sec_dev = (FP_LIST *)NULL;

    /*
     *  DISCONNECT DP:  chan <ch_expr> ... ;
     */
    if (found_id ("chan"))
        dp_form_dcon_chan (s);

    /*
     *  DISCONNECT DP:  vms20 <ch_expr> ... ;
     */
    else if (found_id ("vms20"))
        dsp_dcon_stmts (s);

    /*
     *  DISCONNECT DP:  vms8 <ch_expr> ... ;
     */
    else if (found_id ("vms8"))
        vms8_dcon_stmts (s);

    /*
     *  DISCONNECT DP:  master clock ... ;
     */
    else if (found_id ("master"))
        dp_mclk_dcon_stmts (s);

    /*
     *  DISCONNECT DP:  ipg <ch_expr> ... ;
     */
    else if (found_id ("ipg"))
        ipg_dcon_stmts (s);

    /*
     *  DISCONNECT DP:  spg ... ;
     */
    else if (found_id ("spg"))
        spg_dcon_stmts (s);

/*
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. The Statement below is one of them, sending
 *  aps to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 */
    /*
     *  DISCONNECT DP:  timeline [invert] a/b/c from pmclock line <wexpr> ;
     */
    else if (found_id ("timeline"))
        {
        if (found_id ("invert"))
            tline = DP_TIMELINE_INV;
        else // gnu wants 0 instead of NULL
            tline = 0;

        /* DISCONNECT DP TIMELINE [INVERT]:   a/b/c from pmclock line <wexpr> ;
         */
        if (found_id ("a"))
            {
            tline |= DP_TIMELINE_A;
            tl_pm_opt = DP_TL_A;
            }
        else if (found_id ("b"))
            {
            tline |= DP_TIMELINE_B;
            tl_pm_opt = DP_TL_B;
            }
        else if (found_id ("c"))
            {
            tline |= DP_TIMELINE_C;
            tl_pm_opt = DP_TL_C;
            }
        else if (tline)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'a', 'b', or 'c'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'invert', 'a', 'b', or 'c'");

        /* Build the first action packet and send it to the DP
         */
        el_dcon = tsc_fill_int_el (ST_WORD, tline);
        need_id ("from");
        need_id ("pmclock");
        need_id ("line");

        /* Get data in separate E_LIST since DP and PM needs it.
         */
        el_data = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_append_el (&el_dcon, el_data);
        fp_dcon = tsc_build_fp (DP_DCON_TLINE_PM, el_dcon);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);

        /* Set up a STMT, prepare E_LISTs with data, FP_LIST with device,
         * FP_LIST with the opcode and write second ap to TM_PACEMAKER.
         */
        s->cont                          = new_stmt();
        s->cont->s_type                  = AP_WRITE;
        // gnu wants 0 instead of NULL
        s->cont->typ.write_ap.w_ap_flags = 0;
        s->cont->typ.write_ap.device     = TM_PACEMAKER;

        fp_sec_dev = tsc_build_fp (TM_PACEMAKER, (E_LIST *)NULL);

        /* Create an E_LIST and pass to it as E_TERM the datum from "el_dut"
         * converted into a SET. Set the size field equal to the max allowed
         * set so "tsc_build_write_ap()" can calculate the length of ap at
         * compile time.
         */
        el_pm = (E_LIST *) calloc(1, sizeof (E_LIST));
        el_pm->expr = convert_int_to_set (el_data->expr);
        el_pm->size = PM_MAX_BIDIR_LINES;

/*******************************************************************************
 *  REMEMBER TO REPLACE THE "RULE" WITH THE CORRECT ONE !!!!!!!!!!!!!!!!!!!!!!
 ******************************************************************************/
        tsc_fill_and_append_int_el (&el_pm, ST_WORD,
            BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_NO_DISCONN, BIDIR_REPL_CUR));
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, TM_DPC);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, DP_TL_SYS);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, tl_pm_opt);

        fp_pm = tsc_build_fp (PM_BIDIR_RELEASE, el_pm);
        tsc_build_write_ap (s->cont, (E_LIST *)NULL, fp_sec_dev, fp_pm, fp_end);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan', 'vms20', 'vms8', 'master', 'ipg', or 'timeline'");

    return;
    }

/*-h-   VOID dp_disable_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "disable dp  ..." test statement and returns it               :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_disable_stmts (STMT *s)
    {
    FP_LIST *fp_chan;
    FP_LIST *fp_disable;
    LCOUNT  op_code;
    WORD    data_mask;
    BOOL    status,marker,trim,freq,adjust,hsc_or_ssd;
    WORD    hsx_type = 0;

    status = marker = trim = freq = adjust = hsc_or_ssd = 0;

    /*
     *  DISABLE DP:    chan <ch_expr> high voltage ;
     */

    need_id ("chan");

    fp_chan = dp_parse_chan (DP_CHAN_BD);

    if ( (status = found_id ("high")) )
        {
        if ( (status = found_id ("voltage")) )
            fp_disable = tsc_build_fp (DP_HIVOLT_PIN_DIS, (E_LIST *)NULL);

        else if ( (status = found_id ("slew")) )
            {
            if ( (status = need_id ("rate")) )
                fp_disable = tsc_build_fp (DP_CHAN_SLEW_RATE,
                                       tsc_fill_int_el (ST_WORD, HIPER_DISAB_HIGH_SLEW));
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'voltage' or 'slew'");
        }
    else
    /*
     *  DISABLE DP:    chan <ch_expr> | [| hsc |] marker    |
     *                                |  | ssd |  trim      |
     *                                |           frequency |
     *                                | hiper ssd           |
     */
        {
        hsc_or_ssd = (hsx_type=found_id ("ssd")) || found_id ("hsc");

        if ( (status = ( (marker = found_id("marker")) 
            || ( !hsc_or_ssd && ( (trim = found_id("trim")) || (freq = found_id("frequency")) ) ) )))
            {
            if (trim)
                {
                if (found_id("adjust"))
                    adjust = 1;
                else
                    if (found_id("offset"))
                        adjust = 0;
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "'offset' or 'adjust'");
                }
            else
                if (freq)
                    need_id("adjust");
                else
                    need_id("offset");

            need_id("calfactors");

            op_code = DP_TOFS_CTRL;
            if (marker)
                if (hsc_or_ssd)
                    data_mask=0xDF20;
                else
                    data_mask=0xFD02;
            else
                if (trim)
                    if (adjust)
                        data_mask = 0xF708;
                    else
                        data_mask=0xFB04;
                else
                    if (freq)
                        data_mask = 0xEF10;

            fp_disable = tsc_build_fp(op_code,tsc_fill_int_el(ST_WORD,data_mask));
            }    

        /*
         *  DISABLE DP CHAN <HSC_ID> | HSC |
         *                           | SSD |
         */                                                   
        else if ( (status = hsc_or_ssd) )       /* status will be 0 if 'hsc' was not found */
            {
            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'marker', or 'end of line'");

            data_mask = HSX_AP_DISABLE;
            if (hsx_type)
                data_mask |= SSD_AP_FLAG;    /* Do for SSD */

            fp_disable = tsc_build_fp (DP_CHAN_HSC_ENABLE, tsc_fill_int_el (ST_WORD, data_mask));
            }

        /*
         *  DISABLE DP CHAN <HSC_ID> HIPER SSD
         */                                                   
        else if ( found_id ("hiper") )
            {
            need_id ("ssd");
            status = YES;
            data_mask = HSX_AP_DISABLE | HSD_AP_FLAG;

            fp_disable = tsc_build_fp (DP_CHAN_HSC_ENABLE, tsc_fill_int_el (ST_WORD, data_mask));
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'high', 'hsc', 'ssd', 'marker', 'trim', 'hiper', or 'frequency' ");
        }

    if (status)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_disable, fp_end);

    return;
    }

/*-h-   VOID dp_enb_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "enable dp  ..." test statement and returns it                :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_enb_stmts (STMT *s)
    {
    FP_LIST *fp_chan;
    FP_LIST *fp_enable;
    LCOUNT  op_code;
    WORD    data_mask;
    BOOL    status,marker,trim,freq,adjust,hsc_or_ssd;
    WORD    hsx_type = 0;

    /*
     *  ENABLE DP:    chan <ch_expr> high voltage ;
     */
    status = marker = trim = freq = adjust = hsc_or_ssd = 0;

    need_id ("chan");

    fp_chan = dp_parse_chan (DP_CHAN_BD);

    if ( (status = found_id ("high")) )
        {
        if ( (status = found_id ("voltage")) )
            fp_enable = tsc_build_fp (DP_HIVOLT_PIN_ENB, (E_LIST *)NULL);

        else if ( (status = found_id ("slew")) )
            {
            if ( (status = need_id ("rate")) )
                fp_enable = tsc_build_fp (DP_CHAN_SLEW_RATE,
                                       tsc_fill_int_el (ST_WORD, HIPER_ENB_HIGH_SLEW));
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'voltage' or 'slew'");
        }
    else
    /*
     *  ENABLE DP:    chan <ch_expr> | [| hsc |] marker    |
     *                               |  | ssd |  trim      |
     *                               |           frequency |
     *                               | hiper ssd           |
     */
        {
        hsc_or_ssd = (hsx_type=found_id ("ssd")) || found_id ("hsc");

        if ((status = ((marker = found_id("marker")) 
            || ( !hsc_or_ssd && ((trim = found_id("trim")) || (freq = found_id("frequency"))) ))))
            {
            if (trim)
                {
                if (found_id("adjust"))
                    adjust = 1;
                else
                    if (found_id("offset"))
                        adjust = 0;
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "'offset' or 'adjust'");
                }
            else
                if (freq)
                    need_id("adjust");
                else
                    need_id("offset");

            need_id("calfactors");
            op_code = DP_TOFS_CTRL;
            if (marker)
                if (hsc_or_ssd)
                    data_mask=0xDF00;
                else
                    data_mask=0xFD00;
            else
                if (trim)
                    if (adjust)
                        data_mask = 0xF700;
                    else
                        data_mask = 0xFB00;
                else
                    if (freq)
                        data_mask = 0xEF00;
        
            fp_enable = tsc_build_fp(op_code,tsc_fill_int_el(ST_WORD,data_mask));
            }

        /*
         *  ENABLE DP CHAN <HSC_ID> | HSC |
         *                          | SSD |
         */                                                   
        else if ( (status = hsc_or_ssd) )       /* status will be 0 if 'hsc' was not found */
            {
            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'marker', or 'end of line'");

            data_mask = HSX_AP_ENABLE;
            if (hsx_type)
                data_mask |= SSD_AP_FLAG;    /* Do for SSD */

            fp_enable = tsc_build_fp (DP_CHAN_HSC_ENABLE, tsc_fill_int_el (ST_WORD, data_mask));
            }

        /*
         *  ENABLE DP CHAN <HSC_ID> HIPER SSD
         */                                                   
        else if ( found_id ("hiper") )
            {
            need_id ("ssd");
            status = YES;
            data_mask = HSX_AP_ENABLE | HSD_AP_FLAG;

            fp_enable = tsc_build_fp (DP_CHAN_HSC_ENABLE, tsc_fill_int_el (ST_WORD, data_mask));
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'high', 'hsc', 'ssd', 'marker', 'trim', 'hiper', or 'frequency'");
        }

    if (status)
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_enable, fp_end);

    return;
    }

/*-h-   VOID dp_gate_stmts (s, g_state) ........................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      WORD        g_state     - the state of the gate (ie. on or off)        :
 *                                                                             :
 *      Parses a "gate on/off dp" test statement and returns it.               :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_gate_stmts (STMT    *s, WORD    g_state)
    {
    FP_LIST *fp_gate;


    /*
     *  GATE ON/OFF DP ;
     */
                        
    fp_gate = tsc_build_fp_fast (DP_GATE, ST_WORD, g_state);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_gate, fp_end);
    return;
    }

/*-h-   VOID dp_meas_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "measure dp ..." test statement and returns it                :
 *      ALREADY PARSED : "MEASURE DP"                                          :
 *.............................................................................:
 */
VOID dp_meas_stmts (STMT    *s)
    {


    /*
     *  MEASURE DP:     vms20 ... ;
     */

    if (found_id ("vms20"))
        dsp_meas_stmts (s);

    /*
     *  MEASURE DP:     vms8 ... ;
     */

    else if (found_id ("vms8"))
        vms8_meas_stmts (s);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'vms20', or 'vms8'");
    return;
    }

/*-h-   VOID dp_move_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "move dp ..." test statement and returns it                   :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_move_stmts (STMT    *s)
    {

    WORD    device_id;


    /*
     *  MOVE DP:    <device>  ... ;
     */

    if (dp_found_device (&device_id))
        dp_form_move_device (s, device_id);

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "move dp...");

    return;
    }

/*-h-   VOID dp_read_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "read dp ..." test statement and returns it                   :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  11-Sep-91   Wendy   Added dp_read_head_count                               :
 *  03-Apr-91   Dan     Added direct call for "SPG" to spg_read_stmts
 *.............................................................................:
 */
VOID dp_read_stmts (STMT    *s)
    {

    WORD        device_id;
    FP_LIST    *fp_read;
    LVAL        lval_rd_freq;


    /*
     *  READ DP:   w_adr/l_adr/f_adr into ... ;
     */

    if (tsc_form_read_adr (s))
        return;

    /*
     *  READ DP:    processor memory for <lexpr> points [hold] at
     *                  w_adr/l_adr/f_adr <lexpr> into <warray> ;
     */

    else if (tsc_form_read_proc_mem (s))
        return;

    /*
     *  READ DP: spg ... ;
     */
    else if (found_id ("spg"))
        spg_read_stmts (s);

    /*
     *  READ DP: head count ... ;
     */
    else if (found_id ("head"))
        dp_read_head_count (s);

    /*
     *  READ DP: failing chans ... ;
     */
    else if (found_id ("failing"))
        dp_read_failing_chans (s, (FP_LIST *)NULL);

    /*
     *  READ DP: master clock ... ;
     */
    else if (found_id ("master"))
        {
        need (K_CLOCK);
        need_id ("aws");
        need_id ("freq");
        need_id ("into");
        get_lval(&double_typ, &lval_rd_freq, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lval_rd_freq);
        fp_read = tsc_build_fp (DP_MCLK_READ_AWS_FREQ, (E_LIST *)NULL);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }
    /*
     *  READ DP:    <device>  ... ;
     */

    else if (dp_found_device (&device_id))
        dp_form_read_device (s, device_id);

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read dp...");

    return;
    }

/*-h-   VOID dp_reset_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "reset dp ..." test statement and returns it                  :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  91-May-01   RTP     Added "reset dp vms8 <> pattern indices"
 *  91-Apr-26   RTP     Added "reset dp vms20 <> pattern indices"
 *.............................................................................:
 */
VOID dp_reset_stmts (STMT    *s)
    {


    /*
     *  RESET DP:   vms20 <> 
     */

    if (found_id ("vms20"))
        dsp_reset_stmts (s);

    /*
     *  RESET DP:   vms8 <>
     */

    else if (found_id("vms8"))
        vms8_reset_stmts (s);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'vms8' or 'vms20'");

    return;
    }

/*-h-   VOID dp_set_stmts (s) ..................................................
 *                                                                             : 
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set dp ..." test statement and returns it                    :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  03-Apr-91   Dan     Added direct call for "SPG" to spg_set_stmts
 *  12-Jul-89   ALEX    Added parsing for MASTER CLOCK (dp_mclk_set_stmts(s))  :
 *.............................................................................:
 */
VOID dp_set_stmts (STMT    *s)
    {

    WORD    device_id;


    /*
     *  SET DP:     w_adr/l_adr/f_adr <lexpr> to <wexpr> ;
     */

    if (tsc_form_set_adr (s))   
        ; 

    /*
     *  SET DP:     debug flag to <wexpr> ;
     */

    else if (tsc_form_set_debug_flag (s))
        ; 

    /*
     *  SET DP:     master clock (source1 [, source2])/(source2 [, source1])
     *                           (freq to <dexpr> [times <lexpr>])/
     *                           (period to <dexpr> [over <lexpr>]);
     */

    else if (dp_mclk_set_stmts (s))
        ; 

    /*
     *  SET DP: spg ... ;
     */
    else if (found_id ("spg"))
        spg_set_stmts (s);

    /*
     *  SET DP:     <device>  ... ;
     */

    else if (dp_found_device (&device_id))
        dp_form_set_device (s, device_id);

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set dp...");

    return;
    }

/*-h-   VOID dp_start_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "start dp ..." test statement and returns it
 *
 *  REVISION HISTORY:
 * 
 *  17-Oct-89   ALEX    Moved the code for "START DP IPG ..." to
 *                      "ipg_start_stmts(s)" in file 'ipg_stmts.c' and placed
 *                      call to "p_error()" if neither 'ipg' nor 'chan'.
 *..............................................................................
 */
VOID dp_start_stmts (STMT    *s)
    {

    E_LIST  *el_start;
    E_LIST  *el_tmp;
    FP_LIST *fp_chan;
    FP_LIST *fp_start;


    fp_chan = (FP_LIST *)NULL;

    /*
     *  START DP:   ipg <ch_expr> pattern/cpm ... ;
     */

    if (found_id ("ipg"))
        {
        ipg_start_stmts (s);
        return;
        }

    /*
     *  START DP:  chan <ch_expr> pulse counter [for <fexpr>/'<lexpr> cycles'] ;
     */

    else if (found_id ("chan"))
        {
        fp_chan = dp_parse_chan (DP_CHAN_BD);

        need (K_PULSE);
        need_id ("counter");

        if (found (K_FOR))
            {
            el_tmp = tsc_get_el (flt_lword_typ, DEFAULT_TC);

            if (el_tmp->expr->typ.base_typ == ST_LWORD)
                {
                need_id ("cycles");

                el_start = tsc_fill_int_el (ST_WORD, DP_FOR_LWORD_CYCLES);

                tsc_append_el (&el_start, el_tmp);
                }

            else
                {
                el_start = tsc_fill_int_el (ST_WORD, DP_FOR_FLOAT_SECS);

                tsc_append_el (&el_start, el_tmp);
                }
            }

        else
            {
            el_start = tsc_fill_int_el (ST_WORD, DP_NO_FOR_OPTION);
            // gnu wants 0 instead of NULL
            tsc_fill_and_append_int_el (&el_start, ST_LWORD, 0);
            }

        fp_start = tsc_build_fp (DP_START_PULSE_CTR, el_start);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'ipg', or 'chan'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_start, fp_end);
    return;
    }

/*-h-   VOID dp_stop_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "stop dp  ..." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_stop_stmts (STMT    *s)
    {
    FP_LIST *fp_chan;
    FP_LIST *fp_stop;


    /*
     *  STOP DP:    chan <ch_expr> pulse counter ;
     */

    need_id ("chan");

    fp_chan = dp_parse_chan (DP_CHAN_BD);

    need (K_PULSE);
    need_id ("counter");

    fp_stop = tsc_build_fp (DP_STOP_PULSE_CTR, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_stop, fp_end);
    return;
    }

/*-h-   VOID dp_store_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "store dp  ..." test statement and returns it                 :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  13-Oct-91   BET     Added parsing of "store dp state n on spg"
 *  26-Jul-91   JEC     Added parsing of "store dp state n on vms20/vms8"      :
 *                                                                             :
 *.............................................................................:
 */
VOID dp_store_stmts (STMT    *s)
    {
    E_LIST      *el_state;
    FP_LIST     *fp_store;                
    FP_LIST     *fp_chan;                

    if (found_id ("state"))
        {

        el_state = tsc_get_el (word_typ, DEFAULT_TC);
        // gnu wants 0 instead of NULL
        tsc_fill_and_append_int_el (&el_state, ST_WORD, 0);

        need_id ("on");

        if (found_id("chan"))
            {

            fp_chan = dp_parse_chan (DP_CHAN_BD);

            fp_store = tsc_build_fp(DP_CHAN_ST_STATE,el_state);

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_store, fp_end);

            }

        else if (found_id("vms20"))
            {

            fp_chan = dp_parse_chan (DP_VMS20_BD);

            fp_store = tsc_build_fp(DP_DSP_STORE_STATE, el_state);

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_store, fp_end);

            }

        else if (found_id("vms8"))
            {

            fp_chan = dp_parse_chan (DP_VMS8_BD);

            fp_store = tsc_build_fp(DP_VMS8_STORE_STATE, el_state);

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_store, fp_end);

            }
        else if (found_id("spg"))
            {
            fp_store = tsc_build_fp(DP_SPG_STORE_STATE, el_state);

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_store, fp_end);
            }

        else

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan', 'vms20', 'vms8', or 'spg'");

        }

    else

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'state'");

    }

