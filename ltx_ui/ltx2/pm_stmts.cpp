/*******************************************************************************
 * pm_stmts.c - Parser for LTX2 Pacemaker test statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  99-06-09    jlogan Added new statements: 
 *                         set pm ltx_internal_use_only sqa_mode <on | off> 
 *  98-08-14    cheil   Added new statements :
 *                         set pm ltx_internal_use_only register <word> to <word>
 *                         read pm ltx_internal_use_only register <word> into <word>
 *  98-03-25    cheil   Added new options to "connect pm line" to support the
 *                      PM Combo board.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-09-10    rtp     SPR 7273 Add a way to enable the pm internal clock while
 *                      using the external reference
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  03-02-94    alski   changed new_lcalloc to calloc.
 *  02-15-94    alski   fixed a cast problem. NULL was being used as a DOUBLE
 *                      in pm_set_stmts. I changed it to a 0.
 *  01-27-94    alski   cleaned up a "used before set" complaint in pm_set_stmts
 *                      about the at_opt local.
 *  02-12-93    alb     removed compiler warnings
 *  10-14-92    blk     fixed spr 3313 clear pm line does not acccept rf02.
 *  09/30/92    tga     Changed "connect pm clock <int> to dut" and "connect dut to pm 
 *                          clock <int>" to only accept integer_typ; it previously 
 *                          accepted int_typ (spr #744,821).
 *  05-06-92    blk     fixed spr 2366 set pm line does not acccept rf02.
 *  11-05-91	judd	ANSI Task Force
 *  02-13-91    FLB     Modified routine parse_dds_setup to more closely match the
 *                          structure of the action packet and return the possible
 *                          option which may need to be included in error messages.
 *  02-12-91    FLB     Added routine parse_dds_setup from code in pm_set_stmts
 *                          and altered pm_set_stmts to use this new routine so that
 *                          both halves of the statement would be parsed identically.
 *                          Modified pm_set_stmts to send the correct identifier for
 *                          the second dds being setup.
 *  01-21-91    AMM     Altered logic of 'pm start' code generator to clear a bug.
 *  10-01-90    FLB     Altered logic of routine pm_ss_stmt to prevent the multiple
 *                          use of keywords which result in constants.  The only
 *                          word which may appear multiple times is 'line' since it may
 *                          accept different arguments.
 *  09-21-90    FLB     Added include of head_util.h since pm_opcodes.h now needs it.
 *  09-17-90    FLB     Altered routines pm_conn_stmts and pm_dcon_stmts to handle
 *                          problems arising from the fact that the PM and DUT
 *                          drivers are being merged.
 *  09-13-90    FLB     Moved PM_DUT_MUX routines mux_con_stmts and mux_dcon_stmts
 *                          from misc_stmts.c to here because they are considered to be
 *                          the same TM by the users and they share the same special
 *                          include files.
 *                      Moved routine pm_lock_stmts and its private temporary defines
 *                          to the end of the pacemaker statement processors and
 *                          marked it as obsolete unsupported syntax.
 *                      Deleted IMPORTs which are duplicated in tsc.h
 *                      Added syntax for "set pm debug flag..."
 *                      Changed opcode for "set pm stored state size to <wexpr>"
 *                          to use the opcode TM_ALLOT_SS rather than the obsolete
 *                          opcode PM_ST_STATE_SZ which is to be deleted.
 *                          Also changed it to send the same action packet to the
 *                          PM_DUT_MUX.
 *                      Expanded the syntax for "load/store pm state..." so that
 *                          it matches the newly approved syntax and uses the
 *                          appropriate opcodes conditionally sending an action
 *                          packet to the PM_DUT_MUX also.
 *  08-Jun-90   ALEX    Removed stmt "disable pm dp master clock output" from
 *                          "pm_disabl_stmts()". The apk issued with that stmt
 *                          is incorporated in the dp master clock stmt:
 *                          "connect dp master clock to internal reference"
 *                      Removed stmt "enable pm dp master clock output" from
 *                          "pm_enb_stmts()". The apk issued with that stmt is 
 *                          incorporated in the dp master clock stmt:
 *                          "connect dp master clock to pm clock gen reference"
 *  16-May-90   ALEX    Altered code in routine "pm_set_stmts()" for stmts #1A
 *                      and #1B to call only one opcode, namely "PM_SET", thus 
 *                      rendering opcode "PM_SET_I" obsolete.
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Statement 1B above is one of them sending apk
 *  to devices: "TM_UTMs" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *
 *  01-Nov-91  Wendy    deleted IMPORT of streq_nc not used
 *  08-May-90   ALEX    Changed syntax in "pm_meas_stmts()" to reflect documents
 *                      and introduced "pm_read_stmts()".
 *  01-May-90   ALEX    Added code to routines mux_con_stmts and mux_dcon_stmts
 *                          to send an action packet to the PM in additon to 
 *                          the one already sent to the DUT.
 *  07-May-90   ALEX    Added "pm_clear_stmts()" and syntax in "pm_set_stmts()".
 *                      Added statement 1B (altered code on stmt 1A to make it)
 *                          in "pm_set_stmts()".
 *  12-Dec-89   ALEX    Added a new field in the action packet for "start pm
 *                      timeline ..." in routine 'pm_start_stmts()'.
 *  07-Nov-89   ALEX    Added parsing of: "disable pm timeline restart" in 'pm_
 *                      disabl_stmts(s)', "[with restart]" for 'id' &'timeline'
 *                      in 'pm_start_stmts(s)' and <integer_array> in "load pm
 *                       timeline <array> [return id (iexpr)/(integer_array)]"
 *                      in 'pm_load_stmts(s)'.
 *  18-Jul-89   ALEX    Changed the default value for "timeout" to 1.0 sec
 *                      (used to be 0.0 sec) in "pm_meas_stmts()".
 *  13-jul-89   ALEX    Added include/pm_defs.h
 *  10-Jul-89   ALEX    Replaced option "pm freq20mhz" with "pm pll ref" in
 *                      "pm_meas_stmts()".
 *  23-Jun-89   ALEX    Changed pm_set_stmts() to reflect the following syntax:
 *                      dds1/dds2 to (freq[uency] <dexpr> [times <wexpr>])/
 *                      (period <dexpr> [over <wexpr>]) [cos out]
 *                      [and dds2/dds1 to (freq[uency] <dexpr> [times <wexpr>])/
 *                      (period <dexpr> [over <wexpr>]) [cos out]]
 *                      [at event <wexpr>];
 *  23-Jun-89   ALEX    Added "dp" before "master clock" in dp_meas_stmts(),
 *                      pm_conn_stmts(), pm_disabl_stmts(), pm_enb_stmts().
 *  10-May-89   DAW     Added pm pll syntax.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  15-Aug-88   KPB     Moved wait procedure to GBL_STMTS.C [DEC integ]
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  22-Jul-88   DAW     Changed call of pm_start_stmts (dev, s) to 
 *                      pm_start_stmts (s).
 *  22-Jul-88   DAW     Changed call of pm_stop_stmts (dev, s) to 
 *                      pm_stop_stmts (s).
 *  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                      because the device number is no longer a 
 *                      parameter to be passed to these routines.
 *  28-Jun-88   DAW     Added Header.
 *                      Cleaned up code and routine headers.
#include <util/ltx_trans_path.h>
 *                      Changed #include <ltx_std.h> to "include/ltx_std.h".
 *******************************************************************************
 */ 

#include <stdlib.h>

#include "include/pm_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/dut_mux_ops.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/saps.h"
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
/*
#include "include/tm_bidir.h"
 */

#include "include/dp_subs.h"
#include "include/pm_stmts.h"
#include "include/statement.h"
#include "include/globals.h"
#include "include/heap.h"
#include "include/t_stmts_util.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/expr.h"

/*****************************************************************/

/*******************************************************************************
 *  The following routines are used to support parsing of like syntax for
 *  opposite functions.
 *******************************************************************************/

/*-h-   VOID pm_ss_stmt (s, op) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      WORD         op         - the opcode used in the action packet         :
 *                                                                             :
 *      Parses a "store/load PM state..." test statement and returns it        :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_ss_stmts (STMT    *s, WORD     op)
    { 
    E_LIST     *el_ss;
    FP_LIST    *fp; 
    FP_LIST    *fp_dut  = NULL; 
    LEX_VAL     tk;
    E_LIST     *el_lines;
    E_LIST     *el_tmp;
    WORD        keyword_used = 0;

/* The following definitions are used to mark the keywords used
 */
#define LINE_K      0x8000
#define REF_K       0x0001
#define PLL_K       0x0002
#define DDS1_K      0x0004
#define DDS2_K      0x0008
#define DDS_K       (DDS1_K | DDS2_K)
#define TO_DUT_K    0x0100
#define FM_DUT_K    0x0200
#define DUT_K       (TO_DUT_K | FM_DUT_K)

    
    /*
     *  STORE/LOAD PM state: <wexpr> ;
     */
    el_ss = tsc_get_el (word_typ, DEFAULT_TC);
    
    if (!found (K_FOR))
        {
        tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_ALL_HW_DEV);
        fp = tsc_build_fp (op, el_ss);
        }
    else    /* the token 'for' was found so parse the list of addressed sections */
        {
        do
            {
            if (found_id ("line"))
                {
                el_tmp = tsc_get_el (set_word_typ, DEFAULT_TC);
                
                keyword_used |= LINE_K;

                    /* Convert the expression to a SET of size 8 if not already */
                switch (el_tmp->expr->typ.base_typ) 
                    {
                    case ST_WORD:
                        el_lines = (E_LIST *) calloc(1, sizeof (E_LIST));
                        el_lines->expr = convert_int_to_set (el_tmp->expr);
                        el_lines->size = PM_MAX_LINES;
                        break;
        
                    case ST_SET:
                        el_lines = el_tmp;
                        el_lines->size = PM_MAX_LINES;
                        break;
                    }
                tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_LINE_DEV);
                tsc_append_el (&el_ss, el_lines);
                }
            else if (found_id ("ref"))
                {
                if ((keyword_used & REF_K) != 0)
                    {
                    p_error (MULT_OPTION, cur_lex_txt (L_IDENT));
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_REF_DEV);
                    keyword_used |= REF_K;
                    }
                }
            else if (found_id ("reference"))
                {
                if ((keyword_used & REF_K) != 0)
                    {
                    p_error (MULT_OPTION, cur_lex_txt (L_IDENT));
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_REF_DEV);
                    keyword_used |= REF_K;
                    }
                }
            else if (found_id ("pll"))
                {
                if ((keyword_used & PLL_K) != 0)
                    {
                    p_error (MULT_OPTION, "PLL");
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_PLL_DEV);
                    keyword_used |= PLL_K;
                    }
                }
            else if (found_id ("dds1"))
                {
                if ((keyword_used & DDS1_K) != 0)
                    {
                    p_error (MULT_OPTION, "dds' or 'dds1");
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_DDS1_DEV);
                    keyword_used |= DDS1_K;
                    }
                }
            else if (found_id ("dds2"))
                {
                if ((keyword_used & DDS2_K) != 0)
                    {
                    p_error (MULT_OPTION, "dds' or 'dds2");
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_DDS2_DEV);
                    keyword_used |= DDS2_K;
                    }
                }
            else if (found_id ("dds"))
                {
                if ((keyword_used & DDS_K) != 0)
                    {
                    p_error (MULT_OPTION, "dds', 'dds1' or 'dds2");
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_DDS_DEV);
                    keyword_used |= DDS_K;
                    }
                }
            else if (found_id ("pm"))
                {
                if (found (K_TO))
                    {
                    if ((keyword_used & TO_DUT_K) != 0)
                        {
                        p_error (MULT_OPTION, "dut' or 'pm to dut");
                        }
                    else
                        {
                        tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_TO_DUT_DEV);
                        keyword_used |= TO_DUT_K;
                        }
                    }
                else if (found_id ("from"))
                    {
                    if ((keyword_used & FM_DUT_K) != 0)
                        {
                        p_error (MULT_OPTION, "dut' or 'pm from dut");
                        }
                    else
                        {
                        tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_FROM_DUT_DEV);
                        keyword_used |= FM_DUT_K;
                        }
                    }
                else
                    {
                    p_error (MISSING_TOK, cur_lex_txt (L_IDENT),
                            "'to dut' or 'from dut'");
                    }
                need_id ("dut");
                }
            else if (found_id ("dut"))
                {
                if ((keyword_used & DUT_K) != 0)
                    {
                    p_error (MULT_OPTION, "dut', 'pm to dut' or 'pm from dut");
                    }
                else
                    {
                    tsc_fill_and_append_int_el (&el_ss, ST_WORD, PM_DUT_DEV);
                    keyword_used |= DUT_K;
                    }
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'line', 'ref[erence]', 'pll', 'dds1', 'dds2', 'dds', 'pm' or 'dut'"
                        );
                }
            } while ((tk = get_tok ()) == O_COMMA);
        back_tok (tk);
                /* The list of hardware must be terminated with a null word */
        tsc_fill_and_append_int_el (&el_ss, ST_WORD, 0);
        fp = tsc_build_fp (op, el_ss);
        }
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
    return;
    }

/*******************************************************************************
 *  The following routines are the actual syntax parsing routines.
 *******************************************************************************/

/*-h-   VOID intrp_stmts (s) ...................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "INTERRUPT"
 *      SYNTAX : 
 *      1.  "interrupt on pm event <wexpr>".
 *..............................................................................
 */
VOID intrp_stmts (STMT    *s)
    { 
    E_LIST  *el;
    FP_LIST *fp;

    fp_dev = fill_fp (TM_PACEMAKER, (E_LIST *)NULL);

    if (found_id ("on"))
        {
        s->typ.write_ap.device = TM_PACEMAKER;   
        need_id ("pm");
        need_id ("event");

        el  = get_elist (word_typ);
        fp  = fill_fp (PM_INTERRUPT, el);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else   
        p_error_2str (BAD_DEVICE, curval.vals.id, "interrupt"); 

    return;
    }

/*-h-   VOID pm_abrt_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "ABORT PM"
 *      SYNTAX : 
 *      1.  "abort pm".
 *..............................................................................
 */
VOID pm_abrt_stmts (STMT    *s)
    { 
    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_ABORT_ES, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID pm_clear_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "CLEAR PM"
 *      SYNTAX : 
 *      1.  "clear pm line wexpr/setexpr driven by utmj/rf01_j".
 *
 *------------------------------------------------------------------------------
 *---------------------------- IMPORTANT NOTE ----------------------------------
 *------------------------------------------------------------------------------
 *  Search "ltx2/?*.c" for "MULTI_USE_STMTS_PER_STMT" to find which statements
 *  require more than one USE stmt. Statement 1 above is one of them sending apk
 *  to devices: "TM_UTMs" and "TM_PACEMAKER". Delete this comment after
 *  implementation.
 *------------------------------------------------------------------------------
 *..............................................................................
 */
VOID pm_clear_stmts (STMT    *s)
    { 
    E_LIST  *el_clear, *el_tmp, *el_ws;
    FP_LIST *fp_clear;

    /*  Initialize the local variables to NULL.
     */
    el_clear = el_tmp = el_ws = (E_LIST *)NULL;
    fp_clear = (FP_LIST *)NULL;

    /*  CLEAR PM : line wexpr/setexpr driven by utmj/rf01_j";
     */
    if (found_id ("line"))
        {
        el_ws = tsc_get_el (set_word_typ, DEFAULT_TC);

        /* Convert the WORD to a SET of size 4 and ship the SET to the TM
         */
        switch (el_ws->expr->typ.base_typ) 
            {
            case ST_WORD:
                el_clear = (E_LIST *) calloc(1, sizeof (E_LIST));
                el_clear->expr = convert_int_to_set (el_ws->expr);
                el_clear->size = PM_MAX_BIDIR_LINES;
                break;

            case ST_SET:
                el_clear = el_ws;
                el_clear->size = PM_MAX_BIDIR_LINES;
                break;
            }

        tsc_fill_and_append_int_el (&el_clear, ST_WORD,
            BIDIR_RULE(BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN));

        need_id ("driven");
        need (K_BY);

        if (found_id("utm1"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_1);
        else if (found_id("utm2"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_2);
        else if (found_id("utm3"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_3);
        else if (found_id("utm4"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_4);
        else if (found_id("utm5"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_5);
        else if (found_id("utm6"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_6);
        else if (found_id("utm7"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_7);
        else if (found_id("utm8"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_USER_TM_8);
        else if (found_id("rf01_1"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_RF01_1);
        else if (found_id("rf01_2"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_RF01_2);
        else if (found_id("rf02_1"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_RF02_1);
        else if (found_id("rf02_2"))
            el_tmp = tsc_fill_int_el (ST_WORD, TM_RF02_2);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'utm1', ..., 'utm8', 'rf01_1' or 'rf01_2', rf02_1' or 'rf02_2'");
        tsc_append_el (&el_clear, el_tmp);
        tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);
        tsc_fill_and_append_int_el (&el_clear, ST_WORD, NO);

        fp_clear = tsc_build_fp (PM_BIDIR_RELEASE, el_clear);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_clear, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line'");

    return;
    }

/*-h-   VOID pm_conn_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             : 
 *      Parses:
 *              connect pm clock gen ref...
 *              connect dut to pm clock <iexpr>
 *              connect pm clock <iexpr> to dut
 *              connect pm dds ref[erence]...
 *              connect pm pll ref[erence]...
 *              connect pm line...
 *                                                                             :
 *  REVISION HISTORY (Most Recent First)                                       :
 *                                                                             :
 *  23-Jun-89   ALEX    Added "dp" before "master clock ...".                  :
 *  25-JUN-88   JTM     As a result of a change in LEX that all                :
 *                      constants with unit modifiers are floating             :
 *                      point, 20mhz is now a floating constant, need          : 
 *                      to change the error checking for 20mhz.                :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_conn_stmts (STMT    *s)
    { 

    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *el_conn;
    FP_LIST *fp_conn;
    WORD    opcode;
    LEX_VAL tk;
                 
    /* 
     *  CONNECT PM:     clock <int> to dut ;    -- PM_DUT_MUX inst
     */     

    if (found (K_CLOCK))
        {
        /* 
         *  CONNECT PM CLOCK: gen ref[erence] to | internal                                         | ;
         *                                       | external [enable internal clock for calibration] |
         *                                       | dp master clock                                  |
         */     

        if (found_id ("gen"))
            {
            if (!(found_id ("ref") || found_id ("reference")))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ref', or 'reference'");

            need (K_TO);

            if (found_id ("internal"))
                el_conn = tsc_fill_int_el (ST_WORD, PM_INTERNAL);
            else if (found_id ("external"))
                {
                if (found (L_EOL))
                    el_conn = tsc_fill_int_el (ST_WORD, PM_EXTERNAL);
                else if (found (K_ENABLE))
                    {
                    need_id ("internal");
                    need (K_CLOCK);
                    need (K_FOR);
                    need_id ("calibration");
                    el_conn = tsc_fill_int_el (ST_WORD, PM_EXTERNAL_EN_INTERNAL);
                    }
                else 
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'enable' or 'end of line'");
                }
            else if (found_id ("dp"))
                {
                need_id ("master");
                need (K_CLOCK);

                el_conn = tsc_fill_int_el (ST_WORD, PM_MASTER_CLOCK);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'internal', 'external', or 'dp'");

            fp_conn = tsc_build_fp (PM_CONN_CLOCK_REF, el_conn);
            }

        /* 
         *  CONNECT PM CLOCK:   <int> to dut ;    -- PM_DUT_MUX inst
         */     

        else
            {
            el                      = get_elist (integer_typ);
            opcode                  = PM_CLK_TO_DUT;
    
            need (K_TO);
            need_id ("dut");

            fp_conn = tsc_build_fp (opcode, el);
            }
        }

    /* 
     *  CONNECT PM:     dds ref[erence] to pm | clock gen ref[erence] | ;
     *                                        | pll                   |
     */     

    else if (found_id ("dds"))
        {
        if (!(found_id ("ref") || found_id ("reference")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'ref', or 'reference'");

        need (K_TO);
        need_id ("pm");

        if (found (K_CLOCK))
            {  
            need_id ("gen");
            
            if (!(found_id ("ref") || found_id ("reference")))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ref', or 'reference'");

            el_conn = tsc_fill_int_el (ST_WORD, PM_DDS_CL_G_REF);
            }

        else if (found_id ("pll"))
            el_conn = tsc_fill_int_el (ST_WORD, PM_DDS_PLL_REF);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'clock', or 'pll'");

        fp_conn = tsc_build_fp (PM_CONN_DDS_REF, el_conn);
        }

    /* 
     *  CONNECT PM:     pll ref[erence] to pm | clock gen ref[erence] | ;
     *                                        | pm line <wexpr>       |
     */     

    else if (found_id ("pll"))
        {
        if (!(found_id ("ref") || found_id ("reference")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'ref', or 'reference'");

        need (K_TO);
        need_id ("pm");

        if (found (K_CLOCK))
            {  
            need_id ("gen");
            
            if (!(found_id ("ref") || found_id ("reference")))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ref', or 'reference'");

            el_conn = tsc_fill_int_el (ST_WORD, PM_PLL_CL_G_REF);
            tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

        else if (found_id ("line"))
            {
            el_conn = tsc_fill_int_el (ST_WORD, PM_PLL_CLK_LINE);

            tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'clock', or 'pll'");

        fp_conn = tsc_build_fp (PM_CONN_PLL_REF, el_conn);
        }

    /*
     * CONNECT PM:      line <set_wd_expr> clock to [rising/falling] ... ;
     */
        
    else if (found_id ("line"))
        {
        el = get_elist (set_word_typ);

        if (el->expr->typ.base_typ == ST_SET)
            {
            el->size    = 8;
            opcode        = PM_CONNECT;
            }

        else   
            opcode = PM_CONNECT_I;
    
        need (K_CLOCK);
        need (K_TO);

        /*
         * Look for RISING or FALLING with FALLING as default               
         */               

        if (found_id ("rising"))
            ell = (el->next = fill_int_elist (ST_WORD, PM_RISING));

        else if (found_id ("falling"))   
            ell = (el->next = fill_int_elist (ST_WORD, PM_FALLING));

        else 
            ell = (el->next = fill_int_elist (ST_WORD, PM_RISING));

        /*
         * Look for CLK_20 MHZ, EXT CLK or LINE <wexpr>. CLK_20 MHZ is default.
         */               

        if (found_id ("line"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, 0x01)); 
                            /* OUCH  Should have entry in ^ pm_opopcodes  */
            ell = (ell->next = get_elist (word_typ));
            }

        else if (found_id ("ext"))
            {
            need_id ("clk");
            ell = (ell->next = fill_int_elist (ST_WORD, PM_EXT_CLK)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }
    
        else if (found_id ("pll"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, PLL_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }
    
        else if (found_id ("dds1"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, DDS1_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }
    
        else if (found_id ("dds2"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, DDS2_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }
        else if (found_id ("source1"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, SRC1_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }   
        else if (found_id ("source2"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, SRC2_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }   
        else if (found_id ("dut"))
            {
            ell = (ell->next = fill_int_elist (ST_WORD, DUT_CONN)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }
        else if (found_id ("int") || found_id ("internal"))
            {
            if (!(found_id ("ref") || found_id ("reference")))
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ref', or 'reference'");
                }
            else
                {
                ell = (ell->next = fill_int_elist (ST_WORD, INT_REF_CONN)); 
                ell = (ell->next = fill_int_elist (ST_WORD, 0));
                }            
            }               
        else if (found_id ("doubled"))
            {
            if (!(found_id ("ref") || found_id ("reference")))
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ref', or 'reference'");
                }
            else
                {
                ell = (ell->next = fill_int_elist (ST_WORD, DBL_REF_CONN)); 
                ell = (ell->next = fill_int_elist (ST_WORD, 0));
                }            
            }               
        else 
            {
            if (! ((tk = get_tok ()) == L_ICON || tk == L_FCON) )
                {
                back_tok (tk);
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'line', 'ext' or '20 mhz'");
                }

            else if (tk == L_ICON && curval.vals.val != 20000000)
                {
                back_tok (tk);
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'line', 'ext' or '20 mhz'");
                }                    

            else if (tk == L_FCON && curval.vals.dn !=  20000000.0)
                {
                back_tok (tk);
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'line', 'ext' or '20 mhz'");
                }                    
           
            ell = (ell->next = fill_int_elist (ST_WORD, PM_RTC_A)); 
            ell = (ell->next = fill_int_elist (ST_WORD, PM_RTC_A)); 
            }

        /*
         * Look for DIVIDED BY <wexpr>.  Default is 0;
         */               

        if (found_id ("divided"))
            {
            need (K_BY);
            ell = (ell->next = get_elist (word_typ));
            }

        else
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 

        /*
         * Look for DELAYED BY <wexpr>.  Default is 0;
         */               

        if (found_id ("delayed"))
            {
            need (K_BY);
            ell = (ell->next = get_elist (word_typ));
            }

        else
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 

        /*
         * Look for ENABLED BY GATE <wexpr>.  Default is 0;
         */               

        if (found_id ("enabled"))
            {
            need (K_BY);
            need (K_GATE);
            ell = (ell->next = get_elist (word_typ));
            }

        else
            ell = (ell->next = fill_int_elist (ST_WORD, 0));

        fp_conn = tsc_build_fp (opcode, el);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'clock', 'line', 'dds', or 'pll'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);

    return;
    }

/*-h-   VOID pm_dcon_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses:
 *          disconnect dut from pm clock
 *          disconnect pm clock from dut
 *                                                                             :
 *.............................................................................:
 */
VOID pm_dcon_stmts (STMT    *s)
    {
 
    need (K_CLOCK);
    need_id ("from");
    need_id ("dut");

    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DIS_CLK_TO_DUT, (E_LIST *)NULL), fp_end);

    return;
    }

/*-h-   VOID pm_disabl_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  ALREADY PARSED: "DISABLE PM"
 *
 *  SYNTAX :
 *  1.  "disable pm output on line (wexpr)/(setexpr)"
 *  2.  "disable pm external output"
 *  3.  "disable pm timeline restart"
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  08-Jun-90   ALEX    Removed stmt "disable pm dp master clock output". The
 *                          apk issued with that stmt is incorporated in the dp
 *                          master clock stmt:
 *                          "connect dp master clock to internal reference"
 *  07-Nov-89   ALEX    Added parsing of statement (4).
 *  23-Jun-89   ALEX    Added "dp" before "master clock".
 *..............................................................................
 */
EXPORT VOID pm_disabl_stmts (STMT    *s)
    { 
    E_LIST  *el_dis;
    FP_LIST *fp_dis;

    el_dis = (E_LIST *)NULL;
    fp_dis = (FP_LIST *)NULL;

    /*  STATEMENT #1
     *  DISABLE PM:  output on line (wexpr)/(setexpr) ;
     */
    if (found_id ("output"))
        {
        need_id ("on");
        need_id ("line");
        el_dis = get_elist (set_word_typ);
    
        if (el_dis->expr->typ.base_typ == ST_SET)
            {
            el_dis->size = 8;
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DISABLE, el_dis), fp_end);
            }
        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DISABLE_I, el_dis), fp_end);
        }

    /*  STATEMENT #2
     *  DISABLE PM:  external output ;
     */
    else if (found_id ("external"))
        {
        need_id ("output");

        fp_dis = tsc_build_fp_fast (PM_DISABLE_OUTPUT, ST_WORD, PM_EXTERNAL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dis, fp_end);
        }

    /*  STATEMENT #3
     *  DISABLE PM:  timeline restart ;
     */
    else if (found_id ("timeline"))
        {
        need_id ("restart");

        fp_dis = tsc_build_fp (PM_REST_DIS, (E_LIST *)NULL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dis, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'output', 'external' or 'timeline'");
    return;
    }

/*-h-   VOID pm_enb_stmts (s) ..................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  ALREADY PARSED: "ENABLE PM"
 *
 *  SYNTAX :
 *  1.  "enable pm output on line (wexpr)/(setexpr)"
 *  2.  "enable pm external output"
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  08-Jun-90   ALEX    Removed stmt "enable pm dp master clock output". The
 *                          apk issued with that stmt is incorporated in the dp
 *                          master clock stmt:
 *                          "connect dp master clock to pm clock gen reference"
 *  23-Jun-89   ALEX    Added "dp" before "master clock".
 *..............................................................................
 */
VOID pm_enb_stmts (STMT    *s)
    { 
    E_LIST  *el_enb;
    FP_LIST *fp_enb;

    el_enb = (E_LIST *)NULL;
    fp_enb = (FP_LIST *)NULL;


    /*  STATEMENT #1
     *  ENABLE PM:  output on line (wexpr)/(setexpr) ;
     */
    if (found_id ("output")) 
        {
        need_id ("on");
        need_id ("line");
        el_enb = get_elist (set_word_typ);
    
        if (el_enb->expr->typ.base_typ == ST_SET)
            {
            el_enb->size = 8;
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_ENABLE, el_enb), fp_end);
            }
        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_ENABLE_I, el_enb), fp_end);
        }

    /*  STATEMENT #2
     *  ENABLE PM:  external output ;
     */
    else if (found_id ("external"))
        {
        need_id ("output");

        fp_enb = tsc_build_fp_fast (PM_ENABLE_OUTPUT, ST_WORD, PM_EXTERNAL);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_enb, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'output', or 'external'");
    return;
    }

/*-h-   VOID pm_genr_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             : 
 *      Parses a "generate ..." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_genr_stmts (STMT    *s)
    { 
    E_LIST  *el;


    need_id ("event");
    el = get_elist (word_typ);

    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_EVENT_GEN, el), fp_end);
    return;
    }

/*-h-   VOID pm_load_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "load pm timeline <intarray> [return id (<iexpr>)/(<intarray>)]"
 *  2.  "load pm state <wexpr>"
 *
 *  REVISION HISTORY:
 *
 *  07-Nov-89   ALEX    Added parsing of: "<integer_array>" in "load pm timeline
 *                      <array> [return id (iexpr)/(integer_array)]" and rewrote
 *                      the whole routine using 'tsc_subs.c routines'.
 *..............................................................................
 */
VOID pm_load_stmts (STMT    *s)
    { 
    E_LIST  *el_load;
    FP_LIST *fp_load;
    LVAL     lval_load;

    el_load = (E_LIST *)NULL;
    fp_load = (FP_LIST *)NULL;

    if (found_id ("timeline"))
        {
        el_load = tsc_get_el (int_array_typ, DEFAULT_TC);
        el_load->flags = VD_DATA;
    
        if (found (K_RETURN))
            {
            tsc_fill_and_append_int_el (&el_load, ST_LWORD, YES);

            need_id ("id");
            get_lval (&integer_array_typ, &lval_load, SCALAR);
            
            /* Check to see if we're reading into an array or a scalar.
             */
            if (lval_load.typ.dim)
                {
                tsc_fill_and_append_int_el (&el_load, ST_LWORD, YES);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_load);
                }
            else
                {
                tsc_fill_and_append_int_el (&el_load, ST_LWORD, NO);
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_load);
                }
            }         /* End of "if (found (K_RETURN))" */

        else if (found (L_EOL))
            {
            tsc_fill_and_append_int_el (&el_load, ST_LWORD, NO);
            tsc_fill_and_append_int_el (&el_load, ST_LWORD, NO);
            }         /* End of "if (found (L_EOL))" */

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'return' or 'end of line'");

        fp_load = tsc_build_fp (PM_LOAD_SEQ, el_load);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);
        }             /* End of "if (found_id ("timeline"))" */
    /*
     *  LOAD PM:    state <wexpr> ;
     */
    else if (found_id ("state"))
        {
        pm_ss_stmts (s, TM_RESTORE_STATE);
        }
    else 
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'timeline', or 'state'");
        }
    return;
    }

/*-h-   VOID pm_meas_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "MEASURE PM"
 *      SYNTAX : 
 *      1.  "measure pm counter on (internal)/(external)/(dp master clock)/
 *           (pm pll)/(pm dds1)/(pm dds2)/(pm pll ref)/(pm line <wexpr>) for
 *           <lexpr> cycle[s] [ (count into <lword>)/(freq[uency] into <double>)
 *           [timeout <float>] ]".
 *
 *  REVISION HISTORY:
 *  08-May-90   ALEX    Changed the syntax in statement 1 to make the read into
 *                      and timeout parts as optional,which was also the case in
 *                      the mannuals (but not in our code).
 *  18-Jul-89   ALEX    Changed the default value for "timeout" to 1.0 sec
 *                      (used to be 0.0 sec)
 *  10-Jul-89   ALEX    Replaced option "pm freq20mhz" with "pm pll ref".
 *  23-Jun-89   ALEX    Added "dp" before "master clock ...".
 *..............................................................................
 */
VOID pm_meas_stmts (STMT    *s)
    {
    WORD     read_back_opt = NO;   /*For 'timeout' option (within read option)*/
    E_LIST  *el_meas;
    FP_LIST *fp_meas;
    LVAL     lval_meas;

    el_meas = (E_LIST *)NULL;
    fp_meas = (FP_LIST *)NULL;

    /*
     *  MEASURE PM:     counter on internal/external/master/pm ... ;
     */
    need_id ("counter");
    need_id ("on");

    /*
     *  MEASURE PM COUNTER ON:  internal ... ;
     */
    if (found_id ("internal"))
        {
        el_meas = tsc_fill_int_el (ST_WORD, PM_INTERNAL);
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
        }

    /*
     *  MEASURE PM COUNTER ON:  external ... ;
     */
    else if (found_id ("external"))
        {
        el_meas = tsc_fill_int_el (ST_WORD, PM_EXTERNAL);
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
        }

    /*
     *  MEASURE PM COUNTER ON:  dp master clock ... ;
     */
    else if (found_id ("dp"))
        {
        need_id ("master");
        need (K_CLOCK);
        el_meas = tsc_fill_int_el (ST_WORD, PM_MASTER_CLOCK);
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
        }

    /*
     *  MEASURE PM COUNTER ON:  pm pll/dds/dds1/dds2/freq20mhz/'line <wexpr>' ... ;
     */
    else if (found_id ("pm"))
        {
        if (found_id ("pll"))
            {
            if (found_id ("ref"))
                {
                el_meas = tsc_fill_int_el (ST_WORD, PM_PLL_REF_DEV);
                tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
                }
            else
                {
                el_meas = tsc_fill_int_el (ST_WORD, PM_PLL_DEV);
                tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
                }
            }

        else if (found_id ("dds"))
            {
            el_meas = tsc_fill_int_el (ST_WORD, PM_DDS_DEV);
            tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
            }

        else if (found_id ("dds1"))
            {
            el_meas = tsc_fill_int_el (ST_WORD, PM_DDS1_DEV);
            tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
            }

        else if (found_id ("dds2"))
            {
            el_meas = tsc_fill_int_el (ST_WORD, PM_DDS2_DEV);
            tsc_fill_and_append_int_el (&el_meas, ST_WORD, 0);
            }

        else if (found_id ("line"))
            {
            el_meas = tsc_fill_int_el (ST_WORD, PM_LINE_DEV);
            tsc_get_and_append_el (&el_meas, word_typ, DEFAULT_TC);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'pll', 'dds', 'dds1', 'dds2', 'freq20mhz', or 'line'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'internal', 'external', 'master', or 'pm'");

    /*
     *  MEASURE PM COUNTER ON <>:   for <lexpr> cycle[s] ... ;
     */
    need (K_FOR);
    tsc_get_and_append_el (&el_meas, long_typ, DEFAULT_TC);

    if (!(found_id ("cycle") || found_id ("cycles")))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cycle', or 'cycles'");
    
    /*
     *  MEASURE PM ... CYCLE[S]:    count into <lexpr> [timeout <fexpr>] ;
     */
    if (found_id ("count"))
        {
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, PM_COUNT_INTO);
        need_id ("into");
        get_lval (&long_typ, &lval_meas, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_meas);
        read_back_opt = YES;
        }

    /*
     *  MEASURE PM ... CYCLE[S]:    freq[uency] into <double> [timeout <fexpr>] ;
     */
    else if (found_id ("freq") || found_id ("frequency"))
        {
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, PM_FREQ_INTO);
        need_id ("into");
        get_lval (&double_typ, &lval_meas, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_meas);
        read_back_opt = YES;
        }

    else if (found (L_EOL))
        tsc_fill_and_append_int_el (&el_meas, ST_WORD, PM_MEAS_NOWAIT);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'count', 'freq' or 'frequency' or 'end of line'");

    /* Now, if we already found a read-back check for "timeout".
     */
    if (read_back_opt)
        {
        if (found_id ("timeout"))
            tsc_get_and_append_el (&el_meas, float_typ, DEFAULT_TC);
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'timeout', or 'end of line'");
        else
            tsc_fill_and_append_flt_el (&el_meas, ST_FLOAT, 1.0);
        }
    else
        tsc_fill_and_append_flt_el (&el_meas, ST_FLOAT, 0.0);

    fp_meas = tsc_build_fp (PM_MEAS_COUNT_ON, el_meas);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_meas, fp_end);
    return;
    }


/*-h-   VOID pm_read_stmts (s) .................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      NOTE:   In statement 2 <wexpr> is paired with <word> and <setexpr> with
 *              <word_array>.
 *
 *      SYNTAX ALREADY PARSED:  "READ PM"
 *      SYNTAX : 
 *      1.  "read pm counter (count into <lword>)/(freq[uency] into <double>)".
 *      2.  "read pm clock <wexpr>/<setexpr> count into <word>/<word_array>)".
 *      3.  "read pm ltx_internal_use_only register <word> into <word>"
 *..............................................................................
 */
VOID pm_read_stmts (STMT    *s)
    {
    E_LIST  *el_read;
    E_LIST  *register_number;
    FP_LIST *fp_read;
    LVAL     lval_read;
    LVAL     lval_reg;

    el_read = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    /*              STATEMENT 1
     * READ PM: counter (count into <lword>)/(freq[uency] into <double>) ;
     */
    if (found_id ("counter"))
        {
        if (found_id ("count"))
            {
            tsc_fill_and_append_int_el (&el_read, ST_WORD, PM_COUNT_INTO);
            need_id ("into");
            get_lval (&long_typ, &lval_read, DEFAULT_TC);
            }
        else if (found_id ("freq") || found_id ("frequency"))
            {
            tsc_fill_and_append_int_el (&el_read, ST_WORD, PM_FREQ_INTO);
            need_id ("into");
            get_lval (&double_typ, &lval_read, DEFAULT_TC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'count', 'freq' or 'frequency'");

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        fp_read = tsc_build_fp (PM_READ_COUNT, el_read);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }

    /*              STATEMENT 2
     * READ PM: clock <wexpr>/<setexpr> count into <word>/<word_array>) ;
     *
     * NOTE:   <wexpr> paired with <word> and <setexpr> with <word_array>.
     */
    else if (found (K_CLOCK))
        {
        el_read = tsc_get_el (set_word_typ, DEFAULT_TC);

        switch (el_read->expr->typ.base_typ) 
            {
            case ST_WORD:
                fp_read = tsc_build_fp (PM_READ_CLK_I, el_read);

                need_id ("count");
                need_id ("into");
                get_lval (&word_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
                break;

            case ST_SET:
                /* Force the set to have at most 8 elements.
                 */
                if (el_read->expr->e_type == X_SETCON)
                    {
                    if (el_read->expr->value.vals.set.setlen > PM_MAX_LINES)
                        p_error (GENERIC,
                          "Set too large. Called from pm_read_stmts()");

                    el_read->size = (LCOUNT) el_read->expr->value.vals.set.setlen;
                    }
                else
                    el_read->size =  PM_MAX_LINES;

                fp_read = tsc_build_fp (PM_READ_CLKS, el_read);

                need_id ("count");
                need_id ("into");
                get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                break;

            default:
                p_error (GENERIC,
                "Wrong Data Type, SET expected; 'Called from pm_read_stmts()'");
                break;
            }

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        }
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("register"))
            {
            register_number = fill_int_elist(ST_WORD, 0);
            register_number->expr = get_expr(word_typ, DEFAULT_TC);
            need_id("into");
            get_lval(&word_typ, &lval_reg, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd(s->cont, RD_SINGLE_VAL, 4, &lval_reg);
            fp_read = fill_fp(PM_READ_REGISTER, register_number);
            fill_ap_wrt(s, 3, fp_dev, fp_read, fp_end);
            }
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'counter' or 'clock'");

    return;
    }


 /*-h-   VOID pm_rst_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "reset..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_rst_stmts (STMT    *s)
    {

 
    if (found_id ("event"))
        {
        need_id ("sequencer");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_RESET_ES, (E_LIST *)NULL), fp_end);
        }

    else   
        {
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_RESET, (E_LIST *)NULL), fp_end);
        }

    return;
    }

/*-h- PRIVATE TEXT *parse_dds_setup (el_ptr, cos_opt_ptr)
 *
 *  E_LIST  **el_ptr;
 *  TSC_OPT *cos_opt;
 *
 *  This routine parses the two halves of the set pm dds1/dds2 statement.
 *  It assumes that the dds has already been found and placed in the E_LIST.
 *  This routine is a subroutine of pm_set_stmts.
 *
 *  Syntax handled:
 *                  ... DDSi: to |freq[uency] <dexpr> [times <wexpr>]| [cos out] ...
 *                               |period      <dexpr> [over <wexpr>] |
 *  Returns pointer to string which indicates if "times", "over" or neither is
 *  legal as the next token.
 */
PRIVATE const char *parse_dds_setup (E_LIST **el_ptr, TSC_OPT *cos_opt_ptr)
    {
    WORD    stype;
    const char   *opt_tok_str;

    need (K_TO);

    if (found_id ("freq") || found_id ("frequency"))
        {
        stype       = DDS_FREQ;
        opt_tok_str = "times";
        }
    else if (found_id ("period"))
        {
        stype       = DDS_PERIOD;
        opt_tok_str = "over";
        }
    else
        {
        stype       = DDS_ILLEGAL;
        opt_tok_str = NULL;
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'freq', or 'frequency', or 'period'");
        }

    if (stype != DDS_ILLEGAL)
        {
        tsc_get_and_append_el (el_ptr, double_typ, DEFAULT_TC);

        if (found_id (opt_tok_str))
            {
            opt_tok_str = NULL;
            if (stype == DDS_FREQ)
                {
                stype = DDS_FREQ_TIMES;
                }
            else if (stype == DDS_PERIOD)
                {
                stype = DDS_PERIOD_OVER;
                }
            tsc_fill_and_append_int_el (el_ptr, ST_WORD, stype);
            tsc_get_and_append_el (el_ptr, word_typ, DEFAULT_TC);
            }
        else
            {
            tsc_fill_and_append_int_el (el_ptr, ST_WORD, stype);
            tsc_fill_and_append_int_el (el_ptr, ST_WORD, 0);
            }
        }

    if (found_id ("cos"))
        {
        cos_opt_ptr->found = YES;
        opt_tok_str        = NULL; /* option no longer allowed */
        need (K_OUT);
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, PM_COS_OUT);
        }
    else 
        {
        cos_opt_ptr->found = NO;
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, 0);
        }
    return (opt_tok_str);
    }

/*-h-   VOID pm_set_stmts (s) ..................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      SYNTAX ALREADY PARSED:  "SET PM"
 *      SYNTAX : 
 *      1A. set pm line <wd_set_expr> high/low
 *       B. set pm line <word_set_expr> driven by utmj/rf01_j
 *      2.  set pm   dds1/dds2 to |freq[uency] <dexpr> [times <wexpr>]| [cos out] ...
 *                                |period      <dexpr> [over <wexpr>] |
 *          ... with dds2/dds1 to |freq[uency] <dexpr> [times <wexpr>]|
 *                                |period      <dexpr> [over <wexpr>] | [cos out]] ...
 *          ... [at event <wexpr>]
 *      3.  set pm pll ratio to <wexpr> over <wexpr> [at event <wexpr>]
 *      4.  set pm stored state size to <wexpr>
 *      5.  set pm debug flag |on        |
 *                            |off       |
 *                            |to <wexpr>|
 *      6.  set pm ltx_internal_use_only register <wexpr> to <wexpr>
 *      7.  set pm ltx_internal_use_only sqa_mode | on |
 *                          | off|
 *..............................................................................
 */
VOID pm_set_stmts (STMT    *s)
    {

    TSC_OPT  at_opt;
    TSC_OPT  cos_opt;
    TSC_OPT  cos_opt2;
    WORD     dds_num;
    BOOL     dds1_bool;
    BOOL     dds2_bool;
    TSC_OPT  def_opt;
    TSC_OPT  def_opt2;
    E_LIST  *el_set, *el_set2, *el_tmp;
    FP_LIST *fp_set;
    const char *opt_str;
    E_LIST  *register_number, *register_value;

    el_set = el_set2 = el_tmp = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;

    register_number = fill_int_elist(ST_WORD, 0);
    register_value  = fill_int_elist(ST_WORD, 0);
    register_number->next = register_value;
    
    /*                   STATEMENTS 1
     *  SET PM:     line <wd_set_expr> high/low/(driven by utmj/rf01_j) ;
     */
    if (found_id ("line"))
        {
        el_tmp = tsc_get_el (set_word_typ, DEFAULT_TC);

        /* Convert the WORD to a SET of size 8 and ship the SET to the TM
         */
        switch (el_tmp->expr->typ.base_typ) 
            {
            case ST_WORD:
                el_set = (E_LIST *) calloc(1, sizeof (E_LIST));
                el_set->expr = convert_int_to_set (el_tmp->expr);
                el_set->size = PM_MAX_LINES;
                break;

            case ST_SET:
                el_set = el_tmp;
                el_set->size = PM_MAX_LINES;
                break;
            }

        /*                   STATEMENT 1A
         *  SET PM LINE <WD_SET_EXPR> :  high/low ;
         */
        if (found_id ("high"))
            {
/* EYM took &el_set */ tsc_fill_and_append_int_el (&el_set, ST_WORD, PM_HIGH);
            fp_set = tsc_build_fp (PM_SET, el_set);
            }
        else if (found_id ("low"))    
            {
/* EYM took &el_set */ tsc_fill_and_append_int_el (&el_set, ST_WORD, PM_LOW);
            fp_set = tsc_build_fp (PM_SET, el_set);
            }

        /*                   STATEMENT 1B
         *  SET PM LINE <WD_SET_EXPR> :  driven by utmj/rf01_j ;
         */
        else if (found_id ("driven"))    
            {
            /* Set the set_size back to 4 as it should for stmt #5.
             */
            el_set->size = PM_MAX_BIDIR_LINES;

            tsc_fill_and_append_int_el (&el_set, ST_WORD,
              BIDIR_RULE(BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN));

            need (K_BY);

            if (found_id("utm1"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_1);
            else if (found_id("utm2"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_2);
            else if (found_id("utm3"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_3);
            else if (found_id("utm4"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_4);
            else if (found_id("utm5"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_5);
            else if (found_id("utm6"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_6);
            else if (found_id("utm7"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_7);
            else if (found_id("utm8"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_USER_TM_8);
            else if (found_id("rf01_1"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_RF01_1);
            else if (found_id("rf01_2"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_RF01_2);
            else if (found_id("rf02_1"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_RF02_1);
            else if (found_id("rf02_2"))
                el_set2 = tsc_fill_int_el (ST_WORD, TM_RF02_2);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'utm1', ..., 'utm8', 'rf01_1' or 'rf01_2', rf02_1' or 'rf02_2'");

            /* Append the E_LIST with the TMID and two zeroes.
             */
            tsc_append_el (&el_set, el_set2);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO);

            fp_set = tsc_build_fp (PM_BIDIR_DRIVE, el_set);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'high', 'low' or 'driven'");
        }

    /*                    STATEMENT 2
     *  SET PM:   dds1/dds2 to |freq[uency] <dexpr> [times <wexpr>]| [cos out] ...
     *                         |period      <dexpr> [over <wexpr>] |
     *  ... [with dds2/dds1 to |freq[uency] <dexpr> [times <wexpr>]| [cos out]] ...
     *                         |period      <dexpr> [over <wexpr>] | 
     *  ... [at event <wexpr>]
     *
     *  23-Jun-89   ALEX    Changed code to reflect the above syntax.
     *
     *  old syntax :
     *  SET PM: dds1/dds2/dds to freq[uency] <dexpr> [cos out] [at event <wexpr>];
     */
    else if ((dds1_bool = found_id ("dds1")) || (dds2_bool = found_id ("dds2")))
        {
        def_opt.found   = YES;
        cos_opt.found   = NO;

        sprintf (cos_opt.err_txt, "%s", "'with', 'at', or 'end of line'");
        at_opt.err_txt [0] = (TEXT)0;
        sprintf (at_opt.err_txt, "%s", "'end of line'");

        if (dds1_bool)
            {
            dds_num = PM_DDS1_DEV;
            }
        else if (dds2_bool)
            {
            dds_num = PM_DDS2_DEV;
            }
	/* Alignemnt proj: filling in the dds_num
	   since the PM_SET_DDS_CMD struct is now naturally aligned, 
	   we need to pad 6 more bytes after this word value to make 
	   the next member data to align properly. */
        /* el_set = tsc_fill_int_el (ST_WORD, dds_num); */
	//DOUBLE double_dds;
	//memcpy(&double_dds, &dds_num, sizeof(WORD));
	//el_set = tsc_fill_flt_el (ST_DOUBLE, double_dds); 
        el_set = tsc_fill_int_el (ST_WORD, dds_num); //we realigned the structure - WORD aligned

        opt_str = parse_dds_setup (&el_set, &cos_opt);
        if (opt_str != NULL)
            {
            sprintf (def_opt.err_txt, "'%s', %s", opt_str,
                                    "'cos', 'with', 'at', or 'end of line'");
            }
        else
            {
            sprintf (def_opt.err_txt, "%s", "'cos', 'with', 'at', or 'end of line'");
            }

        if (found_id ("with"))
            {
            if (dds1_bool)
                {
                need_id ("dds2");
                dds_num = PM_DDS2_DEV;
                }
            else if (dds2_bool)
                {
                need_id ("dds1");
                dds_num = PM_DDS1_DEV;
                }

            def_opt2.found  = YES;
            cos_opt2.found  = NO;

            sprintf (cos_opt2.err_txt, "%s", "'at', or 'end of line'");

            tsc_fill_and_append_int_el (&el_set, ST_WORD, dds_num);

            opt_str = parse_dds_setup (&el_set, &cos_opt2);
            if (opt_str != NULL)
                {
                sprintf (def_opt2.err_txt, "'%s', %s", opt_str,
                                        "'cos', 'at', or 'end of line'");
                }
            else
                {
                sprintf (def_opt2.err_txt, "%s", "'cos', 'at', or 'end of line'");
                }
            }
        else
            {
            def_opt2.found  = NO;
            cos_opt2.found  = NO;

            tsc_fill_and_append_int_el (&el_set, ST_WORD,   0);     /* no second dds */
            tsc_fill_and_append_flt_el (&el_set, ST_DOUBLE, 0);     /* 0.0    */
            tsc_fill_and_append_int_el (&el_set, ST_WORD,   0);  /* type   */
            tsc_fill_and_append_int_el (&el_set, ST_WORD,   0);  /* period */
            tsc_fill_and_append_int_el (&el_set, ST_WORD,   0);  /* phase  */
            }

        /*
         * SET PM DDSi ... :  [at event <wexpr>] ;
         */

        if (found (K_AT))
            {
            at_opt.found = YES;
            need_id ("event");
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            }
        else 
            {
            at_opt.found = NO;
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);
            }

        tsc_check_opt_errs (&at_opt, &cos_opt2, &def_opt2, &cos_opt, &def_opt);
        fp_set = tsc_build_fp (PM_SET_DDS_FREQ, el_set);
        }

    /*                      STATEMENT 3
     *  SET PM:     pll ratio to <wexpr> over <wexpr> [at event <wexpr>] ;
     */
    else if (found_id ("pll"))
        {
        def_opt.found   = YES;
        at_opt.found    = NO;

        sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");
        sprintf (at_opt.err_txt, "%s", "'end of line'");

        need_id ("ratio");
        need (K_TO);

        el_set = tsc_get_el (word_typ, DEFAULT_TC);

        need_id ("over");
    
        tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);

        /*
         * SET PM PLL ... <WEXPR>:  [at event <wexpr>] ;
         */

        if (found (K_AT))
            {
            at_opt.found = YES;

            need_id ("event");
            
            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            }

        else 
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

        tsc_check_opt_errs (&at_opt, &def_opt);

        fp_set = tsc_build_fp (PM_PLL_RATIO, el_set);
        }
    /*                     STATEMENT 4
     *  SET PM:     stored state size to <wexpr> ;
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
    /*                     STATEMENT 5
     *  SET PM:     debug flag ...
     */
    else if (found_id ("debug"))
        {
	  need_id("flag");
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
        }
    /*                     STATEMENT 6
     *  SET PM: ltx_internal_use_only ...
     */
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("register"))
            {
            register_number->expr = get_expr(word_typ, DEFAULT_TC);
            need(K_TO);
            register_value->expr  = get_expr(word_typ, DEFAULT_TC);

            fp_set = fill_fp(PM_SET_REGISTER, register_number);

            fill_ap_wrt(s, 3, fp_dev, fp_set, fp_end);
            }        

	/* this is to start recording pm register data to a file */
	 if (found_id("sqa_mode"))
	  {
	    if (found_id("on"))
	      {
		el_set = fill_int_elist (ST_WORD, 1);
		fp_set = fill_fp (PM_SQA_MODE, el_set);
 	      }
	    else if (found_id("off"))
	      {
		el_set = fill_int_elist (ST_WORD, 0);
		fp_set = fill_fp (PM_SQA_MODE, el_set);
	      }
	    else
	      {
		p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
			 "'on', 'off'");
	      }
	  }
	else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "register","sqa_mode");
            }
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'line', dds', 'dds1', 'dds2', 'pll', 'stored' or 'debug'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    return;
    }

/*-h-   VOID pm_start_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "start..." test statement and returns it
 *
 *  REVISION HISTORY (Most Recent First):
 *
 *  12-Dec-89   ALEX    Added a new field in the action packet for "start pm
 *                      timeline ..." to be consistent with "load pm timeline ."
 *                      since "start" generates a "load" and then a "start"
 *  07-Nov-89   ALEX    Added parsing of "[with restart]" for 'id' & 'timeline'.
 *..............................................................................
 */
VOID pm_start_stmts (STMT    *s)
    { 
    STMT    *clr_ev_stmt;
    STMT    *dis_ev_stmt;
    STMT    *enb_ev_stmt;
    STMT    *pm_stmt;
    FP_LIST *cookie_fp;
    FP_LIST *cookie2_fp;
    FP_LIST *cookie3_fp;
    FP_LIST *fp_start;
    FP_LIST *gbl_device;
    FP_LIST *gbl_fpend;
    FP_LIST *gbl2_device;
    FP_LIST *gbl2_fpend;
    FP_LIST *gbl3_device;
    FP_LIST *gbl3_fpend;
    FP_LIST *tl_fp;
    FP_LIST *tmid_fp;
    FP_LIST *tmid2_fp;
    FP_LIST *tmid3_fp;
    E_LIST  *el_start;
    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *el_tmp;               /* Used for option [with restart] */
    E_LIST  *tl_el;
    E_LIST  *tmid_el;
    LVAL     lval;
    WORD     mode;
    BOOL     pm_wait_flag;
    BOOL     tl_id_opt = NO;       /* Used for option [with restart] */


    tmid_el = el_tmp = (E_LIST *)NULL;
    tl_fp   = (FP_LIST *)NULL;
    mode    = 0;

    /*
     *  START PM:   pll [at event <wexpr>] ;
     */

    if (found_id ("pll"))     
        {
        el_start = tsc_fill_int_el (ST_WORD, PM_PLL_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_start, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
        
        fp_start = tsc_build_fp (PM_START_PLL_DDS, el_start);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
        return;
        }

    /*
     *  START PM:   dds [at event <wexpr>] ;
     */

    else if (found_id ("dds"))
        {
        el_start = tsc_fill_int_el (ST_WORD, PM_DDS_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_start, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
        
        fp_start = tsc_build_fp (PM_START_PLL_DDS, el_start);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
        return;
        }

    /*
     *  START PM:   dds1 [at event <wexpr>] ;
     */

    else if (found_id ("dds1"))
        {
        el_start = tsc_fill_int_el (ST_WORD, PM_DDS1_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_start, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
        
        fp_start = tsc_build_fp (PM_START_PLL_DDS, el_start);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
        return;
        }

    /*
     *  START PM:   dds2 [at event <wexpr>] ;
     */

    else if (found_id ("dds2"))
        {
        el_start = tsc_fill_int_el (ST_WORD, PM_DDS2_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_start, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_start, ST_WORD, 0);
        
        fp_start = tsc_build_fp (PM_START_PLL_DDS, el_start);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_start, fp_end);
        return;
        }

    /*
     * Look for either "line" or "gate"               
     */

    if (found_id ("line"))
        {
        el = get_elist (set_word_typ);
        if (el->expr->typ.base_typ == ST_SET)
            {
            el->size    = 8;
            mode        = PM_START_LINE;
            }

        else   
            mode = PM_START_LINE_I;
        }

    else if (found (K_GATE))
        {
        el = get_elist (set_word_typ);
        if (el->expr->typ.base_typ == ST_SET)
            {
            el->size    = 8;
            mode        = PM_START_GATE;
            }

        else   
            mode = PM_START_GATE_I;
        }

    /*
     * See if either "line" or "gate" was found & proceed to get set
     */

    if (mode)   
        {
        /*
         * Now see if no pipeline clause is there
         */

        if (found_id ("no"))
            {
            need_id ("pipeline");
            ell = (el->next = fill_int_elist (ST_WORD, PM_NON_PIPELINE));
            }

        else   
            ell = (el->next = fill_int_elist (ST_WORD, PM_PIPELINE));

        /*
         * Now look for "on line <wexpr>" or "on event <wexpr>"
         */

        if (found_id ("on"))   
            {
            if (found_id ("line"))
                {
                ell = (ell->next = fill_int_elist (ST_WORD, PM_CLK)); 
                ell = (ell->next = get_elist (word_typ));
                }

            else if (found_id ("event"))
                {
                ell = (ell->next = fill_int_elist (ST_WORD, PM_EVENT)); 
                ell = (ell->next = get_elist (word_typ));
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'line'");
            }

        else   
            {
            ell = (ell->next = fill_int_elist (ST_WORD, PM_COMPUTER)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }

        /*
         * Now look for "stop on line <wexpr>" or "stop on event <wexpr>"
         */

        if (found (K_STOP))   
            {
            need_id ("on");
            if (found_id ("line"))
                {
                ell = (ell->next = fill_int_elist (ST_WORD, PM_CLK)); 
                ell = (ell->next = get_elist (word_typ));
                }

            else if (found_id ("event"))
                {
                ell = (ell->next = fill_int_elist (ST_WORD, PM_EVENT)); 
                ell = (ell->next = get_elist (word_typ));
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'event' or 'line'");
            }

        else   
            {
            ell = (ell->next = fill_int_elist (ST_WORD, PM_NO_STOP)); 
            ell = (ell->next = fill_int_elist (ST_WORD, 0)); 
            }

        fill_ap_wrt (s, 3, fp_dev, fill_fp (mode, el), fp_end);
        }

    else if (found_id ("diagnostics"))
        {
        need (K_RETURN);
        need_id ("status");
        need_id ("into");

        get_lval (&long_typ, &lval, DEFAULT_TC);
        s->cont = new_stmt();

        fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DIAGNOSTICS, (E_LIST *)NULL), fp_end);
        }

    else    /* ASSUME It's a start pm Instr */
        {
        enb_ev_stmt = s;    /* first statment is to TC glb */
        pm_stmt     = (enb_ev_stmt->cont = new_stmt());
        clr_ev_stmt = (pm_stmt->cont = new_stmt());
        dis_ev_stmt = (clr_ev_stmt->cont = new_stmt());

        pm_wait_flag    = YES;
        gbl_device      = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
        gbl2_device     = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
        gbl3_device     = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
        gbl_fpend       = fill_fp (TC_GLB_EOAP, (E_LIST *)NULL);
        gbl2_fpend      = fill_fp (TC_GLB_EOAP, (E_LIST *)NULL);
        gbl3_fpend      = fill_fp (TC_GLB_EOAP, (E_LIST *)NULL);
        tl_fp           = 0;

        if (found_id ("id"))
            {
            ell = el = get_elist (integer_typ);
            tl_id_opt = YES;
            }

        else if (found_id ("timeline"))                                
            {
            ell          = el = fill_int_elist (ST_INTEGER, 0);
            tl_el        = get_elist (int_array_typ);
            tl_el->flags = VD_DATA;
            fill_int_elist (ST_INTEGER, NO);
            tsc_fill_and_append_int_el (&tl_el, ST_INTEGER, NO);

            /*  ALEX added a new 0 Integer to be consistent with the 'load ...'
             *  action packet.
             */
            tsc_fill_and_append_int_el (&tl_el, ST_INTEGER, NO);
            tl_fp        = fill_fp (PM_LOAD_SEQ, tl_el);
            tl_id_opt    = YES;
            }

        else   
            ell = el = fill_int_elist (ST_INTEGER, 0);

        if (found_id ("on"))
            {
            tmid_el = get_elist (list_typ);
            if (tmid_el->expr->e_type != X_LISTCON)
                {
                tmid_el->flags |= VD_DATA; /* global driver always wants saps */
                tmid_fp         = fill_fp (TC_GLB_TM_ID_SET, tmid_el);
                tmid2_fp        = fill_fp (TC_GLB_TM_ID_SET, tmid_el);
                tmid3_fp        = fill_fp (TC_GLB_TM_ID_SET, tmid_el);
                }

            else   
                {
                tmid_fp     = fill_fp (TC_GLB_TMID_SET_VAL, tmid_el);
                tmid2_fp    = fill_fp (TC_GLB_TMID_SET_VAL, tmid_el);
                tmid3_fp    = fill_fp (TC_GLB_TMID_SET_VAL, tmid_el);
                }
            }

        else   
            {
            tmid_fp     = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);
            tmid2_fp    = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);
            tmid3_fp    = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);
            }

        /*
         * Now that the TM list is determined, send out the 
         *  enable events cookie to those TM's
         */

        cookie_fp = fill_wd_fp (TC_GLB_SEND_CK_WAIT, CK_EV_ENABLE);
        fill_ap_wrt (enb_ev_stmt, 4, gbl_device, tmid_fp, cookie_fp, gbl_fpend);

        if (found_id ("no"))
            {
            if (found (K_CLEAR))
                {
                pm_stmt->cont   = dis_ev_stmt;
                clr_ev_stmt     = 0;

                if (found_id ("no"))
                    {
                    need (K_WAIT);
                    pm_stmt->cont   = 0;
                    dis_ev_stmt     = 0;
                    pm_wait_flag    = NO;
                    }
                }

            else if (found (K_WAIT))   
                {
                pm_wait_flag    = NO;
                pm_stmt->cont   = 0;
                clr_ev_stmt     = 0;
                dis_ev_stmt     = 0;

                if (found_id ("no"))
                    need (K_CLEAR);

                else
                    p_error (MISSING_OPTION, "no clear", 
                                "Start pm with no wait");
                }

            else    
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'clear' or 'wait'");
            }

        if (found_id ("timeout"))
            ell = (ell->next = get_elist (float_typ));

        else   
            ell = (ell->next = fill_flt_elist (ST_FLOAT, 0.0));

        ell       = (ell->next = (E_LIST *) calloc (1, sizeof (E_LIST))); 
        ell->expr = fill_int_expr (ST_INTEGER, pm_wait_flag);

        /*  ALEX added parsing of option "[with restart]" for 'id' & 'timeline'.
         *  If the option is present send an LWORD 1 else an LWORD 0. Place that
         *  in 'el_tmp' which is appended to 'ell' as last piece of data in the ap.
         */
        if (tl_id_opt)
            {
            if (found_id ("with"))
                {
                need_id ("restart");
                el_tmp = tsc_fill_int_el (ST_LWORD, YES);
                }
            else   
                el_tmp = tsc_fill_int_el (ST_LWORD, NO);
            }
            else   
                el_tmp = tsc_fill_int_el (ST_LWORD, NO);
            tsc_append_el (&ell, el_tmp);

        /*
         *  Have all the info needed for the start pm part
         *  of the statement, so build it.
         */

        if (tl_fp)
            fill_ap_wrt (pm_stmt, 4, fp_dev, tl_fp, fill_fp (PM_START_ES, el), 
                            fp_end);

        else
            fill_ap_wrt (pm_stmt, 3, fp_dev, fill_fp (PM_START_ES, el), fp_end);

        /*
         *  Now let's see if we have to fill in the other two
         *  possible statement sections.
         */
        
        if (dis_ev_stmt)
            {
            cookie3_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_EV_DISABLE);
            fill_ap_wrt (dis_ev_stmt, 4, gbl3_device, tmid3_fp, cookie3_fp, 
                            gbl3_fpend);
            }

        if (clr_ev_stmt)
            {
            cookie2_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_EV_RAM_CLEAR);
            fill_ap_wrt (clr_ev_stmt, 4, gbl2_device, tmid2_fp, cookie2_fp, 
                            gbl2_fpend);
            }
        }

    return;
    }

/*-h-   VOID pm_stop_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "stop..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_stop_stmts (STMT    *s)
    { 
    E_LIST  *el_stop;
    FP_LIST *fp_stop;


    /*
     *  STOP PM:    pll [at event <wexpr>] ;
     */

    if (found_id ("pll"))
        {
        el_stop = tsc_fill_int_el (ST_WORD, PM_PLL_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_stop, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_stop, ST_WORD, 0);
        
        fp_stop = tsc_build_fp (PM_STOP_PLL_DDS, el_stop);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_stop, fp_end);
        }

    /*
     *  STOP PM:    dds [at event <wexpr>] ;
     */

    else if (found_id ("dds"))
        {
        el_stop = tsc_fill_int_el (ST_WORD, PM_DDS_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_stop, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_stop, ST_WORD, 0);
        
        fp_stop = tsc_build_fp (PM_STOP_PLL_DDS, el_stop);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_stop, fp_end);
        }

    /*
     *  STOP PM:    dds1 [at event <wexpr>] ;
     */

    else if (found_id ("dds1"))
        {
        el_stop = tsc_fill_int_el (ST_WORD, PM_DDS1_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_stop, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_stop, ST_WORD, 0);
        
        fp_stop = tsc_build_fp (PM_STOP_PLL_DDS, el_stop);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_stop, fp_end);
        }

    /*
     *  STOP PM:    dds2 [at event <wexpr>] ;
     */

    else if (found_id ("dds2"))
        {
        el_stop = tsc_fill_int_el (ST_WORD, PM_DDS2_DEV);

        if (found (K_AT))
            {
            need_id ("event");

            tsc_get_and_append_el (&el_stop, word_typ, DEFAULT_TC);
            }

        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'at', or 'end of line'"); 

        else
            tsc_fill_and_append_int_el (&el_stop, ST_WORD, 0);
        
        fp_stop = tsc_build_fp (PM_STOP_PLL_DDS, el_stop);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_stop, fp_end);
        }

     else if (found_id ("line"))
        {
        el_stop = get_elist (set_word_typ);
        if (el_stop->expr->typ.base_typ == ST_SET)
            {
            el_stop->size = 8;
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_STOP, el_stop), fp_end);
            }

        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_STOP_I, el_stop), fp_end);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'pll', 'dds', 'dds1', 'dds2', or 'line'");
       
    return;
    }

/*-h-   VOID pm_store_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "store..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_store_stmts (STMT    *s)
    { 
    /*
     *  STORE PM:   state <wexpr> ;
     */
    need_id ("state");
    pm_ss_stmts (s, TM_STORE_STATE);
    }

/*-p-*/
/*******************************************************************************
* OBSOLETE SYNTAX not supported by the driver or the hardware
*
*******************************************************************************/
/* TEMPORARY  */
#define PM_RTC   50
#define PM_PLL   51
#define PM_LINE  52

/*-f-   VOID pm_lock_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "lock..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID pm_lock_stmts (STMT    *s)
    { 
    WORD    code;
    E_LIST  *el;
    E_LIST  *ell;
    FP_LIST *fp;
    FP_LIST *fp1;
    LEX_VAL t;


    need_id ("pll");
    fp = fill_fp (PM_PLL_LOCK, get_elist (word_typ));
    need (K_TO);

    if (found_id ("clk_20mhz"))
        {
        el      = fill_int_elist (ST_WORD, 0x1); 
        code    = PM_RTC; 
        }

    else if (found_id ("pll"))
        {
        el      = get_elist (word_typ);
        code    = PM_PLL;
        }

    else if (found_id ("pm"))
        {
        need_id ("line");
        el      = get_elist (word_typ);
        code    = PM_LINE;
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'clk_20mhz', 'pll' or 'pm line'");
    
    need (K_AT);
    need_id ("ratio");
    ell = (el->next = get_elist (word_typ));

    if ((t = get_tok ()) != O_COLON)
        {
        back_tok (t);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "':'");
        }

    ell = (ell->next = get_elist (word_typ));
    if ((t = get_tok ()) != O_COLON)
        {
        back_tok (t);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "':'");
        }

    need_id ("ten");
    fp1 = fill_fp (code, el);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
    }

/*-p-***************************************************************************
 *                          PM DUT MUX Instructions                            *
 *******************************************************************************
 */

/*-f-   VOID mux_conn_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED:  "CONNECT DUT"
 *  SYNTAX:
 *  1.  "connect dut to pm clock <iexpr>"
 *
 *..............................................................................
 */
VOID mux_conn_stmts (STMT    *s)
    { 

    E_LIST  *el_dut;

    need (K_TO);
    need_id ("pm");
    need (K_CLOCK);

    el_dut = get_elist (integer_typ);
    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DUT_TO_CLK, el_dut), fp_end);
    }

/*-f-   VOID mux_dcon_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED:  "DISCONNECT DUT"
 *  SYNTAX:
 *  1.  "disconnect dut from pm clock"
 *
 *..............................................................................
 */
VOID mux_dcon_stmts (STMT    *s)
    { 
    need_id ("from");
    need_id ("pm");
    need (K_CLOCK);

    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DIS_DUT_TO_CLK, (E_LIST *)NULL), fp_end);
    }

/*-p-***************************************************************************
 *                          VXTRIG     Instructions                            *
 *******************************************************************************
 */

/*-f-   VOID vxtrig_conn_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED:  "CONNECT VXTRIG"
 *  SYNTAX:
 *  1.  "connect vxtrig to pm line <iexpr>"
 *
 *..............................................................................
 */
VOID vxtrig_conn_stmts (STMT    *s)
    { 

    E_LIST  *el_vxtrig;

    need (K_TO);
    need_id ("pm");
    need_id ("line");

    el_vxtrig = get_elist (integer_typ);
    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_CON_VXTRIG_TO_CLK, el_vxtrig), fp_end);
    }

/*-f-   VOID vxtrig_dcon_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED:  "DISCONNECT VXTRIG"
 *  SYNTAX:
 *  1.  "disconnect vxtrig from pm line"
 *
 *..............................................................................
 */
VOID vxtrig_dcon_stmts (STMT    *s)
    { 
    need_id ("from");
    need_id ("pm");
    need_id ("line");

    fill_ap_wrt (s, 3, fp_dev, fill_fp (PM_DIS_VXTRIG_FM_CLK, (E_LIST *)NULL), fp_end);
    }

