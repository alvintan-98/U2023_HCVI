/*******************************************************************************
 * dp_mclk_stmts.c - Parser for LTX2 Digital Pin Master Clock test statements. 
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  DP_MCLK_STMTS.C - Parser for LTX2 Digital Pin Master Clock test statements. 
 *      
 *      EXPORT  VOID    dp_mclk_conn_stmts (s)
 *      EXPORT  VOID    dp_mclk_dcon_stmts (s)
 *      EXPORT  BOOL    dp_mclk_set_stmts (s)
 *
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY (Most Recent First):
 *
 *  99-02-03    cheil   Added support for nolimittest option for the mclk tm.
 *  98-05-28    cheil   Sending set dp master clock ap to mclk tm.
 *  97-01-15    rtp     HSDP added set master clock source1/2 vms divider to <w>
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  94-May-17	bsa	Made some minor changes to make the gnu compiler happy.
 *  94-Mar-01   alski   Changed new_lcalloc to calloc.
 *  93-Sep-09   RTP     Changed init of found_vms320_divider
 *  93-Apr-27   RTP     Add for in house use only unpublished option 'nolimittests'
 *                      to the set source freq instruction
 *  93-Apr-23   RTP     VMS320
 *  11-05-91	judd	ANSI Task Force
 *  11-01-91    Wendy   added include/streq.h
 *  09-21-90    FLB     Added include of head_util.h since pm_opcodes.h now needs it.
 *  25-Jun-90   ALEX    Simplified syntax of stmt #2 in "dp_mclk_dcon_stmts()".
 *  08-Jun-90   ALEX    Added stmt #5 in "dp_mclk_conn_stmts()" and stmt #3 in
 *                          "dp_mclk_dcon_stmts()".
 *                      Also altered stmt #3 in "dp_mclk_conn_stmts()" to send
 *                          apks to the PM that are the same with the apks
 *                          send to the PM by the following statements
 *                          "(enable)/(disable) pm dp master clock output"
 *                          which were removed from the "pm_stmts.c".
 *  06-Jun-90   ALEX    Altered values passed to the DP and PM for stmt #4 in
 *                          "dp_mclk_conn_stmts()" and stmt #2 for "?*_dcon_?*()".
 *  29-May-90   ALEX    Altered syntax of stmt (4) in "dp_mclk_conn_stmts()" and
 *                          stmt (2) in "dp_mclk_dcon_stmts()"  
 *  03-May-90   ALEX    Added new syntax in routines "dp_mclk_conn_stmts()" and
 *                          "dp_mclk_dcon_stmts()" to send an action packet to
 *                          the PM in addition to the one sent to the DP.
 *                      Also included files "tm_bidir.h" and "pm_defs.h".
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *                      Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to
 *                          find which statements require more than one USE stmt
 *                          when we will implement it. Delete this comment after
 *                          implementation.
 *------------------------------------------------------------------------------
 *------------------------------------------------------------------------------
 *  24-Jul-89   ALEX    Changed "dp_mclk_conn_stmts()" to accept WORD, SET or
 *                          LIST (chid_typ) without passing the "device_id".
 *  20-Jul-89   ALEX    Changed "dp_mclk_conn_stmts()" to accept WORD or SET 
 *                          (set_word_typ) rather than WORD or SET or LIST
 *                          (chid_typ)
 *  12-Jul-89   ALEX    Original code (i.e. routines : "dp_mclk_set_stmts()",
 *                          "dp_mclk_conn_stmts()" and "dp_mclk_dcon_stmts()").
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h> 
#include <string.h>
#include "include/dp_mclk_stmts.h"
#include "include/ltx2.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/heap.h"
#include "include/statement.h"
#include "include/dp_subs.h"

#include "include/lex.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/cmds.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h" 
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"
#include "include/tm_bidir.h"
#include "include/tsc_subs.h" 
#include "include/streq.h" 
#include "include/mclk_defs.h"
#include "include/mclk_opcodes.h"
#include "include/t_stmts_util.h"
#include "include/expr.h"


/*-h-   VOID dp_mclk_conn_stmts (s) ............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "connect dp master clock ..." test statement and returns it
 *
 *      SYNTAX ALREADY PARSED:  "CONNECT DP MASTER"
 *      SYNTAX : 
 *
 *      1.  "connect dp master clock (source1)/(source2) (freq[quency] over)/
 *          (period times) <wexpr> to ipg (<wexpr>)/(<set>)/(<list>) (normal)/
 *          (crystal) mode".
 *      2.  "connect dp master clock (source1 [, source2])/(source2 [, source1])
 *          to vms bus".
 *      3.  "connect dp master clock to (internal reference)/
 *          (pm clock gen reference)".
 *      4.  "connect dp master clock (internal reference)/(doubled reference)/
 *          (source1)/(source2) to pm line <wexpr>".
 *      5.  "connect dp master clock internal reference to pm clock gen"
 *      6.  "connect dp master clock          hs source to head"
 *      7.  "connect dp master clock external hs source to head"
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Stmts #3 and #4 above are among them sending
 *  apks to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  08-Jun-90   ALEX    Added stmt #5.
 *                      Also altered stmt #3 to send an apk to the PM that are
 *                          the same with the apks send to the PM by the stmts
 *                          "(enable)/(disable) pm dp master clock output"
 *                          which were removed from the "pm_stmts.c".
 *  06-Jun-90   ALEX    Altered values passed to the DP and PM for stmt #4.
 *  29-May-90   ALEX    Altered syntax of stmt (4) from "(external reference)/
 *                          (pts1)/(pts2)" to "(doubled reference)/(source1)/
 *                          (source2)"
 *  03-May-90   ALEX    Added stmt (4) that sends an action packet to the PM in
 *                          additon to the one sent to the DP.
 *  24-Jul-89   ALEX    Changed "dp_mclk_conn_stmts()" to accept WORD, SET or
 *                          LIST (chid_typ) without passing the "device_id".
 *  20-Jul-89   ALEX    Changed routine to accept WORD or SET (i.e. set_word_typ)
 *                          rather than WORD or SET or LIST (i.e. chid_typ).
 *..............................................................................
 */

VOID dp_mclk_conn_stmts (STMT *s)
    {

    TEXT     id[MAX_FNAME];
    WORD     pm_mc_opt = NO;
    WORD     dp_mc_opt = NO;
    WORD     pm_opcode = NO;
    WORD     no_limits;
    E_LIST  *el_conn, *el_pm, *el_data;
    FP_LIST *fp_conn, *fp_chan, *fp_sec_dev, *fp_pm;

    /*  Initialize the local variables to NULL.
     */
    el_conn = el_pm = el_data = (E_LIST *)NULL;
    fp_conn = fp_chan = fp_sec_dev = fp_pm = (FP_LIST *)NULL;

    /*
     *  CONNECT DP MASTER:  clock ... ;
     */
    need (K_CLOCK);

    if (found_id ("nolimittests"))   /*  unpublished, just for inhouse use    */
        no_limits = DP_CLK_NO_LIMIT_TESTS;
    else
        no_limits = 0;

    /*
     *  CONNECT DP MASTER CLOCK :   source1/source2/to ... ;
     */
    if (found_id ("source1"))
        {
        /* STATEMENT #2
         */
        if (found (O_COMMA))
            {
            need_id ("source2");

            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_BOTH_SOURCES);

            need (K_TO);
            need_id ("vms");
            need_id ("bus");

            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_VMS, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
            return;
            }

        /* STATEMENT #2
         */
        else if (found (K_TO))
            {
            if (found_id ("vms"))
                {
                need_id ("bus");
                el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE1);
                fp_conn = tsc_build_fp (DP_CONN_CLK_TO_VMS, el_conn);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
                return;
                }
            /* STATEMENT #4
             */
            else if ( (next_tok_id(id) == L_IDENT) && (streq_nc(id, "pm")) )
                {
                pm_mc_opt = DP_MC_SRC1;
                dp_mc_opt = DP_CLK_SOURCE1;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'vms' or 'pm'");
            }

        /* STATEMENT #1
         */
        else if ((found_id ("freq")) || (found_id ("frequency")))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE1);
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_FREQ_OPTION | no_limits);
            need_id ("over");
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            need (K_TO);
            /*
             ********* IPG wexpr/set/list ***********
             */
            need_id ("ipg");
            fp_chan = dp_parse_chan_no_id ();

            if (found_id ("normal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_NORMAL_MODE);
            else if (found_id ("crystal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_CRYSTAL_MODE);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'normal', or 'crystal'");

            need (K_MODE);
            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_IPG, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_chan, fp_end);
            return;
            }

        /* STATEMENT #1
         */
        else if (found_id ("period"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE1);
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_PERIOD_OPTION | no_limits);
            need_id ("times");
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            need (K_TO);
            /*
             ********* IPG wexpr/set/list ***********
             */
            need_id ("ipg");
            fp_chan = dp_parse_chan_no_id ();

            if (found_id ("normal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_NORMAL_MODE);
            else if (found_id ("crystal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_CRYSTAL_MODE);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'normal', or 'crystal'");

            need (K_MODE);
            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_IPG, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_chan, fp_end);
            return;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "',', 'to', 'freq or frequency', or 'period'");
        }

        /* STATEMENT #7
         */
    else if (found_id ("hs"))
        {
        need_id ("source");
        need (K_TO);
        need_id ("head");
        el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_HS_SOURCE2 | DP_CLK_CONNECT_HD_SRC2);
        fp_conn = tsc_build_fp (DP_MCLK_CON_DISCON_PTS2, el_conn);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
        return;
        }

        /* STATEMENT #7
         */
    else if (found_id ("external"))
        {
        need_id ("hs");
        need_id ("source");
        need (K_TO);
        need_id ("head");
        el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_EXTERNAL_SRC2 | DP_CLK_CONNECT_HD_SRC2);
        fp_conn = tsc_build_fp (DP_MCLK_CON_DISCON_PTS2, el_conn);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
        return;
        }
    else if (found_id ("source2"))
        {
        /* STATEMENT #2
         */
        if (found (O_COMMA))
            {
            need_id ("source1");

            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_BOTH_SOURCES);

            need (K_TO);
            need_id ("vms");
            need_id ("bus");

            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_VMS, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
            return;
            }

        else if (found (K_TO))
            {
        /* STATEMENT #2
         */
            if (found_id ("vms"))
                {
                need_id ("bus");
                el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE2);
                fp_conn = tsc_build_fp (DP_CONN_CLK_TO_VMS, el_conn);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
                return;
                }
            /* STATEMENT #4
             */
            else if ( (next_tok_id(id) == L_IDENT) && (streq_nc(id, "pm")) )
                {
                pm_mc_opt = DP_MC_SRC2;
                dp_mc_opt = DP_CLK_SOURCE2;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'vms' or 'pm'");
            }

        /* STATEMENT #1
         */
        else if ((found_id ("freq")) || (found_id ("frequency")))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE2);
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_FREQ_OPTION | no_limits);
            need_id ("over");
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            need (K_TO);
            /*
             ********* IPG wexpr/set/list ***********
             */
            need_id ("ipg");
            fp_chan = dp_parse_chan_no_id ();

            if (found_id ("normal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_NORMAL_MODE);
            else if (found_id ("crystal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_CRYSTAL_MODE);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'normal', or 'crystal'");

            need (K_MODE);
            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_IPG, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_chan, fp_end);
            return;
            }

        /* STATEMENT #1
         */
        else if (found_id ("period"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE2);
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_PERIOD_OPTION | no_limits);
            need_id ("times");
            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            need (K_TO);
            /*
             ********* IPG wexpr/set/list ***********
             */
            need_id ("ipg");
            fp_chan = dp_parse_chan_no_id ();

            if (found_id ("normal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_NORMAL_MODE);
            else if (found_id ("crystal"))
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DP_CLK_CRYSTAL_MODE);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'normal', or 'crystal'");

            need (K_MODE);
            fp_conn = tsc_build_fp (DP_CONN_CLK_TO_IPG, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_chan, fp_end);
            return;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "',', 'to', 'freq or frequency', or 'period'");
        }

    /*  STATEMENT #3
     *  CONNECT DP MASTER CLOCK :   to (internal reference) /
     *                                 (pm clock gen reference);
     */
    else if (found (K_TO))
        {
        /* If one of the cases in stmt #3 build two apk's (for DP and PM).
         * Set up a STMT, prepare E_LISTs with data, FP_LIST with device,
         * FP_LIST with the opcode and write second ap to TM_PACEMAKER.
         */
        s->cont                          = new_stmt();
        s->cont->s_type                  = AP_WRITE;
        s->cont->typ.write_ap.w_ap_flags = 0;
        s->cont->typ.write_ap.device     = TM_PACEMAKER;

        fp_sec_dev = tsc_build_fp (TM_PACEMAKER, (E_LIST *)NULL);

        /* Continue parsing, and set up the appropriate pm_opcode for PM apk.
         */
        if (found_id ("internal"))
            {
            need_id ("reference");
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_CONN_INTERNAL_REF);
            pm_opcode = PM_DISABLE_OUTPUT;
            }
        else if (found_id ("pm"))
            {
            need (K_CLOCK);
            need_id ("gen");
            need_id ("reference");
            el_conn = tsc_fill_int_el (ST_WORD, DP_CLK_CONN_PM_CLK_GEN_REF);
            pm_opcode = PM_ENABLE_OUTPUT;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'internal' or 'pm'");

        /* Send the apk to the DP first.
         */
        fp_conn = tsc_build_fp (DP_CONN_CLK_TO_REF, el_conn);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);

        /* Send the apk to the PM now.
         */
        fp_pm = tsc_build_fp_fast (pm_opcode, ST_WORD, PM_MASTER_CLOCK);
        tsc_build_write_ap (s->cont, (E_LIST *)NULL, fp_sec_dev, fp_pm, fp_end);
        return;
        }

    /*  STATEMENT #4 OR #5
     *  CONNECT DP MASTER CLOCK :   (internal reference)/(doubled reference)
     *                           OR internal reference to pm clock gen
     */
    else if (found_id ("internal"))
        {
        need_id ("reference");
        need (K_TO);
        pm_mc_opt = DP_MC_REF;
        dp_mc_opt = DP_CLK_INTERNAL_REF;
        }
    else if (found_id ("doubled"))
        {
        need_id ("reference");
        need (K_TO);
        pm_mc_opt = DP_MC_REF;
        dp_mc_opt = DP_CLK_DOUBLED_REF;
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'doubled', 'external', 'hs', 'internal' 'source1', 'source2', or 'to'");


    /* If one of the cases in stmt #4 build two apk's, or if stmt #5 get apk.
     */
    if (pm_mc_opt)
        {
        need_id ("pm");

        /*  STATEMENT #4
         */
        if (found_id ("line"))
            {
            /* Pick up the data and place it in a separate E_LIST
             */
            el_data = tsc_get_el (word_typ, DEFAULT_TC);

            /* Set up the first ap going to the DP
             */
            el_conn = tsc_fill_int_el (ST_WORD, dp_mc_opt);
            tsc_append_el (&el_conn, el_data);

            fp_conn = tsc_build_fp (DP_MCLK_CONN_PM_LINE, el_conn);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);

            /* Set up a STMT, prepare E_LISTs with data, FP_LIST with device,
             * FP_LIST with the opcode and write second ap to TM_PACEMAKER.
             */
            s->cont                          = new_stmt();
            s->cont->s_type                  = AP_WRITE;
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

            tsc_fill_and_append_int_el (&el_pm, ST_WORD,
                BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_REPL_CUR, BIDIR_NO_DISCONN));
            tsc_fill_and_append_int_el (&el_pm, ST_WORD, TM_DPC);
            tsc_fill_and_append_int_el (&el_pm, ST_WORD, DP_MC_SYS);
            tsc_fill_and_append_int_el (&el_pm, ST_WORD, pm_mc_opt);

            fp_pm = tsc_build_fp (PM_BIDIR_DRIVE, el_pm);
            tsc_build_write_ap (s->cont, (E_LIST *)NULL, fp_sec_dev, fp_pm, fp_end);
            return;
            }

        /*  STATEMENT #5
         */
        else if (found (K_CLOCK))
            {
            need_id ("gen");

            fp_conn = tsc_build_fp (DP_CONN_CLK_PM_CLK, (E_LIST *)NULL);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
            return;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'line' or 'clock'");
        }

    return;
    }

/*-h-   VOID dp_mclk_dcon_stmts (s) ............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "disconnect dp master clock ..." test statement and returns it
 *
 *      SYNTAX ALREADY PARSED:  "DISCONNECT DP MASTER"
 *      SYNTAX : 
 *      1.  "disconnect dp master clock (source1 [, source2])/(source2
 *           [, source1]) from vms bus".
 *      2.  "disconnect dp master clock from pm line <wexpr>".
 *      3.  "disconnect dp master clock internal reference from pm clock gen"
 *      4.  "disconnect dp master clock hs source from head"
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Stmt #2 above is one of them sending aps
 *  to devices: "TM_DP" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  25-Jun-90   ALEX    Simplified syntax of stmt #2, reducing the options
 *                          refered to in the changes of 29-May-90.
 *  08-Jun-90   ALEX    Added stmt #3.
 *  06-Jun-90   ALEX    Altered values passed to the DP and PM for stmt #2.
 *  29-May-90   ALEX    Altered syntax of stmt (2) from "(external reference)/
 *                          (pts1)/(pts2)" to "(doubled reference)/(source1)/
 *                          (source2)"
 *  03-May-90   ALEX    Added stmt (2) that sends an action packet to the PM in
 *                          additon to the one sent to the DP.
 *..............................................................................
 */

VOID dp_mclk_dcon_stmts (STMT *s)
    {

    E_LIST  *el_dcon, *el_pm;
    FP_LIST *fp_dcon, *fp_pm, *fp_sec_dev;

    /*  Initialize the local variables to NULL.
     */
    el_dcon = el_pm = (E_LIST *)NULL;
    fp_dcon = fp_pm = fp_sec_dev = (FP_LIST *)NULL;

    /*
     *  DISCONNECT DP MASTER:   clock ... ;
     */
    need (K_CLOCK);

    /*  STATEMENT #4
     *  DISCONNECT DP MASTER CLOCK: hs source from ... ;
     */
    if (found_id ("hs"))
        {
        need_id ("source");
        need_id ("from");
        need_id ("head");
        el_dcon = tsc_fill_int_el (ST_WORD, DP_CLK_HS_SOURCE2);
        fp_dcon = tsc_build_fp (DP_MCLK_CON_DISCON_PTS2, el_dcon);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
        return;
        }

    /*  STATEMENT #1
     *  DISCONNECT DP MASTER CLOCK: source1 [, source2] from ... ;
     */
    else if (found_id ("source1"))
        {
        if (found (O_COMMA))
            {
            need_id ("source2");
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CLK_BOTH_SOURCES);
            need_id ("from");
            need_id ("vms");
            need_id ("bus");
            fp_dcon = tsc_build_fp (DP_DCON_CLK_FROM_VMS, el_dcon);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
            return;
            }
        else if (found_id ("from"))
            {
            need_id ("vms");
            need_id ("bus");
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE1);
            fp_dcon = tsc_build_fp (DP_DCON_CLK_FROM_VMS, el_dcon);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
            return;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',' or 'from'");
        }

    /*  STATEMENT #1
     *  DISCONNECT DP MASTER CLOCK: source2 [, source1] from ...;
     */
    else if (found_id ("source2"))
        {
        if (found (O_COMMA))
            {
            need_id ("source1");
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CLK_BOTH_SOURCES);
            need_id ("from");
            need_id ("vms");
            need_id ("bus");
            fp_dcon = tsc_build_fp (DP_DCON_CLK_FROM_VMS, el_dcon);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
            return;
            }
        else if (found_id ("from"))
            {
            need_id ("vms");
            need_id ("bus");
            el_dcon = tsc_fill_int_el (ST_WORD, DP_CLK_SOURCE2);
            fp_dcon = tsc_build_fp (DP_DCON_CLK_FROM_VMS, el_dcon);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
            return;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',' or 'from'");
        }

    /*  STATEMENT #2    build two apk's, one for the DP and one for the PM
     *  DISCONNECT DP MASTER CLOCK : from pm line <wexpr>
     */
    else if (found_id ("from"))
        {
        need_id ("pm");
        need_id ("line");

        /* Pick up the data and place it in a separate E_LIST
         */
        el_dcon = tsc_get_el (word_typ, DEFAULT_TC);

        /* Set up the first ap going to the DP
         */
        fp_dcon = tsc_build_fp (DP_MCLK_DCON_PM_LINE, el_dcon);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);

        /* Set up a STMT, prepare E_LISTs with data, FP_LIST with device,
         * FP_LIST with the opcode and write second ap to TM_PACEMAKER.
         */
        s->cont                          = new_stmt();
        s->cont->s_type                  = AP_WRITE;
        s->cont->typ.write_ap.w_ap_flags = 0;
        s->cont->typ.write_ap.device     = TM_PACEMAKER;

        fp_sec_dev = tsc_build_fp (TM_PACEMAKER, (E_LIST *)NULL);

        /* Create an E_LIST and pass to it as E_TERM the datum from "el_dcon"
         * converted into a SET. Set the size field equal to the max allowed
         * set so "tsc_build_write_ap()" can calculate the length of ap at
         * compile time.
         */
        el_pm = (E_LIST *) calloc(1, sizeof (E_LIST));
        el_pm->expr = convert_int_to_set (el_dcon->expr);
        el_pm->size = PM_MAX_BIDIR_LINES;

        tsc_fill_and_append_int_el (&el_pm, ST_WORD,
            BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_REPL_CUR, BIDIR_NO_DISCONN));
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, TM_DPC);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, DP_MC_SYS);
        tsc_fill_and_append_int_el (&el_pm, ST_WORD, NO);

        fp_pm = tsc_build_fp (PM_BIDIR_RELEASE, el_pm);
        tsc_build_write_ap (s->cont, (E_LIST *)NULL, fp_sec_dev, fp_pm, fp_end);
        return;
        }

    /*  STATEMENT #3
     *  DISCONNECT DP MASTER CLOCK : internal reference from pm clock gen
     */
    else if (found_id ("internal"))
        {
        need_id ("reference");
        need_id ("from");
        need_id ("pm");
        need (K_CLOCK);
        need_id ("gen");
        fp_dcon = tsc_build_fp (DP_DCON_CLK_PM_CLK, (E_LIST *)NULL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
        return;
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
        "'hs', 'source1', 'source2', 'from' or 'internal'");

    return;
    }

/*-h-   BOOL dp_mclk_set_stmts (s) .............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "set dp master clock ..." test statement and returns it
 *
 *      SYNTAX :
 *
 *      "set dp master clock (source1 [, source2])/(source2 [, source1])
 *      (freq[uency] to <dexpr> [times <lexpr>])/
 *      (period to <dexpr> [over <lexpr>])"
 *..............................................................................
 */

BOOL dp_mclk_set_stmts (STMT *s)
    {
    enum  { FREQ, TIMES, PERIOD, OVER } over_or_times_found;
    WORD     source_selection;

    E_LIST *option_src;
    E_LIST *freq_period;
    E_LIST *times_over;
    E_LIST *pm_divider;
    E_LIST *aws_divider;
    E_LIST *source2_divider;
    E_LIST *dp_options;

    FP_LIST *fp;

    WORD options;

    /* Build MCLK_SET_SRC action packet, zeroing all fields */
    option_src      = fill_int_elist(ST_WORD, 0);
    freq_period     = fill_flt_elist(ST_DOUBLE, 0);
    times_over      = fill_int_elist(ST_LWORD, MCLK_DEFAULT_TIMES_OVER);
    pm_divider      = fill_int_elist(ST_WORD, 0);
    aws_divider     = fill_int_elist(ST_WORD, 0);
    source2_divider = fill_int_elist(ST_WORD, 0);
    dp_options      = fill_int_elist(ST_WORD, 0);

    options = 0;

    /* Link the all the fields in the appropriate order */
    option_src->next      = freq_period;
    freq_period->next     = times_over;
    times_over->next      = pm_divider;
    pm_divider->next      = aws_divider;
    aws_divider->next     = source2_divider;
    source2_divider->next = dp_options;


    /*
     *  SET DP:     master clock ... ;
     */

    if (found_id ("master"))
        {
        need (K_CLOCK);

        if (found_id ("aws"))
            {
            need_id ("divider");
            need (K_TO);

            /* set aws divider to <word> */
                    
            /* fill in option & source number */
            option_src->expr->value.vals.val =  (MCLK_AWS_DIV<<8) | MCLK_SRC2;

            /* We now read the value of the aws divider */
            /* and put it into the action packet        */
            aws_divider->expr = get_expr(word_typ, DEFAULT_TC);

            fp_dev = fill_fp (TM_MCLK, (E_LIST *)NULL);
            s->typ.write_ap.device  = TM_MCLK;

            fp = fill_fp(MCLK_SET_SRC, option_src);
            fill_ap_wrt(s, 3, fp_dev, fp, fp_end);

            return( YES );
            }
        if (found_id ("external"))
            {
            
            need_id ("hs");
            need_id ("source");
            source_selection = MCLK_SRC2;
            options |= DP_CLK_EXTERNAL_SRC2;
            }
        else if (found_id ("hs"))
            {
            need_id ("source");
            source_selection = MCLK_SRC2;
            options |= DP_CLK_HS_SOURCE2;
            }
        else if (found_id ("source1"))
            {
            if (found (O_COMMA))
                {
                need_id ("source2");
                source_selection = MCLK_SRC1 | MCLK_SRC2;
                }
            else
                source_selection = MCLK_SRC1;
            }
        else if (found_id ("source2"))
            {
            if (found (O_COMMA))
                {
                need_id ("source1");
                source_selection = MCLK_SRC1 | MCLK_SRC2;
                }
            else
                source_selection = MCLK_SRC2;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'hs', 'external', 'source1', or 'source2'");

        if (found_id ("nolimittests"))   /*  unpublished, just for inhouse use    */
            {
            options |= DP_CLK_NO_LIMIT_TESTS;
            option_src->expr->value.vals.val |= MCLK_NO_LIMIT_TEST<<8;
            }

        if ((found_id ("freq")) || (found_id ("frequency")))
            {
            need (K_TO);
            option_src->expr->value.vals.val |= MCLK_FREQ<<8;
            freq_period->expr = get_expr(double_typ, DEFAULT_TC);

            if (found_id ("times"))
                {
                over_or_times_found = TIMES;
                times_over->expr = get_expr(lword_typ, DEFAULT_TC);
                }
            }
        else if (found_id ("period"))
            {
            over_or_times_found = PERIOD;
            need (K_TO);
            option_src->expr->value.vals.val |= MCLK_PERIOD<<8;
            freq_period->expr = get_expr(double_typ, DEFAULT_TC);

            if (found_id ("over"))
                {
                over_or_times_found = OVER;
                times_over->expr = get_expr(lword_typ, DEFAULT_TC);
                }
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'freq or frequency', 'period', or 'vms'");

        if ( options & (DP_CLK_EXTERNAL_SRC2 | DP_CLK_HS_SOURCE2) )
            {
            need_id ("source2");
            need_id ("divider");
            need (K_TO);
            option_src->expr->value.vals.val |= MCLK_SRC2_DIV<<8; 
            source2_divider->expr = get_expr(word_typ, DEFAULT_TC);
            }
        else if (source_selection != MCLK_SRC2)
            {
            if (!found (L_EOL))
                {
                if (found_id ("scaler"))
                    p_error (GENERIC,
                        "'scaler' not allowed with 'source1'");
                else if ( over_or_times_found == FREQ )
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'times' or 'end of line'");
                else if ( over_or_times_found == PERIOD )
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'over' or 'end of line'");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'end of line'");
                }
            }
        else if (found_id ("scaler"))
            {
            options |= DP_CLK_VMS320_SCALER;
            option_src->expr->value.vals.val |= MCLK_SRC2_DIV<<8; 
            source2_divider->expr = get_expr(word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            {
            if ((over_or_times_found == TIMES) || (over_or_times_found == OVER))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'end of line'");
            else if (over_or_times_found == PERIOD)
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'over' or 'end of line'");
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'times' or 'end of line'");
            }

        fp_dev = fill_fp (TM_MCLK, (E_LIST *)NULL);
        s->typ.write_ap.device  = TM_MCLK;
        
        option_src->expr->value.vals.val |= source_selection;
        dp_options->expr->value.vals.val = options;
        fp = fill_fp(MCLK_SET_SRC, option_src);
        fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
                     
        return(YES);
        }

    return (NO);
    }
