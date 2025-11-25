/*******************************************************************************
 *  rfp_stmts.c - Parser for LTX2 RFP test statements
 *
 *      Copyright 1997, LTX Corporation, Westwood, MA
 *******************************************************************************
 *
 *
 *******************************************************************************
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  03-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  00-11-06    dlr    Added RFP_ADD_CAL_EMBEDDED
 *  00-06-15    dlr    Added local variable option to measure rfp stmts
 *  00-01-05    dlr    Added ltx_internal_use_only modulation syntax
 *  99-06-21    gjr    Many additions and continued maintenance
 *  98-11-30    rjn    Created
 *                     Temporarily remove GP_TALK and LISTEN.
 *
 *******************************************************************************
 *******************************************************************************
 *
 *SYN:USR: -- RFP USER SYNTAX SUMMARY
 *SYN:USR: -- =======================
 *SYN:USR:
 *SYN:LTX: -- RFP LTX-ONLY SYNTAX SUMMARY
 *SYN:LTX: -- ===========================
 *SYN:LTX:
 *
 * IMPORTANT NOTE:  Please maintain the 'SYN:' prefix.  This lets us generate
 *                  a syntax sheet from the makefile.
 *
 *******************************************************************************
 *******************************************************************************
 *  rfp_stmts.c - Parser for LTX2 RFP TM
 *
 *  EXPORT VOID rfp_add_stmts (STMT *s);
 *  EXPORT VOID rfp_clr_stmts (STMT *s);
 *  EXPORT VOID rfp_connect_stmts (STMT *s);
 *  EXPORT VOID rfp_disable_stmts (STMT *s );
 *  EXPORT VOID rfp_disconnect_stmts (STMT *s);
 *  EXPORT VOID rfp_enable_stmts (STMT *s);
 *  EXPORT VOID rfp_gate_stmts (STMT *s);
 *  EXPORT VOID rfp_load_stmts (STMT *s);
 *  EXPORT VOID rfp_lstn_stmts (STMT *s);
 *  EXPORT VOID rfp_measure_stmts (STMT *s);
 *  EXPORT VOID rfp_read_stmts (STMT *s);
 *  EXPORT VOID rfp_reset_stmts (STMT *s);
 *  EXPORT VOID rfp_send_stmts (STMT *s);
 *  EXPORT VOID rfp_set_stmts (STMT *s);
 *  EXPORT VOID rfp_store_stmts (STMT *s);
 *  EXPORT VOID rfp_talk_stmts (STMT *s);
 *  EXPORT VOID rfp_wait_stmts (STMT *s) ;
 *  EXPORT VOID rfp_write_stmts (STMT *s);
 *
 *******************************************************************************
 */
#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/rfp_stmts.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h"
#include "include/global_opcodes.h"
#include "include/rfp.h"
#include "include/rfp_fcttab.h"
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"
#include "include/tm_bidir.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/tsc_form_subs.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"
#include "include/dp_subs.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/expr.h"
#include "include/func_tab.h"
#include "include/streq.h"

// Global definitions for parsing calfactor comments
DIM_LIST dim_cal_comment = {RFP_CAL_HDR_COMMENT_BUF_SZ, 0, NULL};
TDEF cal_comment_lwd_array_typ = {ST_LWORD, &dim_cal_comment, NULL};

/* 8x2 dim list for measuring from twoport vector measurement */
DIM_LIST dim2_12_2  = {12, 0, &dim1_2};
DIM_LIST dim2_3_2   = { 3, 0, &dim1_2};
DIM_LIST dim2_8_2   = { 8, 0, &dim1_2};
DIM_LIST dim2_2_2   = { 2, 0, &dim1_2};
DIM_LIST dim3_2_2_2 = { 2, 0, &dim2_2_2};

TDEF     cal_twoport_arr_typ  = {ST_FLOAT, &dim2_12_2, NULL};
TDEF     cal_oneport_arr_typ  = {ST_FLOAT, &dim2_3_2, NULL};
TDEF     meas_twoport_arr_typ = {ST_FLOAT, &dim2_8_2, NULL};
TDEF     meas_oneport_arr_typ = {ST_FLOAT, &dim2_2_2, NULL};

TDEF flt_arr_2x2x2  = {ST_FLOAT, &dim3_2_2_2, NULL};



/*-h- PRIVATE VOID get_tone_and_short_gen_type ( RFP_TONE_TYPE *tone_type, SHORT_GEN_TYPE *gen_type )
 *
 *      ... [|on twotone source rf |] ...
 *           |on twotone source aux|
 *           |on twotone source    |
 *           |on onetone source    |
 *
 *       *tone_type - The type of tone
 *       *gen_type  - The type of gen
 */
PRIVATE VOID get_tone_and_short_gen_type ( RFP_TONE_TYPE *tone_type,
                                           SHORT_GEN_TYPE *gen_type )
    {
    /* defaults */
    *tone_type = (RFP_TONE_TYPE)NO_ENTRY;
    *gen_type  = (SHORT_GEN_TYPE)NO_ENTRY;
    if ( found_id ("on"))
        {
        if (found_id("onetone"))
            {
            need_id("source");
            *tone_type = RFP_ONETONE;
            }
        else if (found_id("twotone"))
            {
            need_id("source");
            *tone_type = RFP_TWOTONE;
            if      ( found_id ("rf")  ) *gen_type = TYPE_RF_GEN;
            else if ( found_id ("aux") ) *gen_type = TYPE_AUX_GEN;
            }
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"onetone or twotone");
        }
    }

/*-h- PRIVATE RF_GEN_TYPE get_rf_gen_type ( RF_GEN_TYPE def )
 *
 *       def - The default gen type
 *
 *    ... [|rf1|] ...
 *         |rf2|
 *         |aux|
 *         |lo |
 */
PRIVATE RF_GEN_TYPE get_rf_gen_type ( RF_GEN_TYPE def )
    {
    if     (found_id("rf1"))  return  (RF_GEN_1 );
    else if(found_id("rf2"))  return (RF_GEN_2 );
    else if(found_id("aux"))  return (AUX_GEN  );
    else if(found_id("lo" ))  return (LOCAL_OSC);
    else return def;
    }

/*-h- PRIVATE RFP_RANGE_MODE get_range_mode ( RFP_RANGE_MODE def )
 *
 *       def    - The default range mode if none found
 *
 *  This function returns the range mode.
 *
 *      ... [|standard       |] ...
 *           |cw   alc on    |
 *           |cw   alc off   |
 *           |cw   iq att    |
 *           |iqmod          |
 *           |wbam           |
 *
 */
PRIVATE RFP_RANGE_MODE get_range_mode ( RFP_RANGE_MODE def )
    {
    RFP_RANGE_MODE mode = def;

    if(found_id("cw"))
        {
        if(found_id("alc"))
            {
            if(found_id("on")) mode = RFP_FAST_CW_ALC_ON;
            else
                {
                need_id("off");
                mode = RFP_FAST_CW_ALC_OFF;
                }
            }
        else if(found_id("iq"))
            {
            need_id("att");
            mode = RFP_FAST_CW_IQ_ATT;
            }
        else mode = RFP_FAST_CW_IQ_ATT;  /* Use cw default */
        }
    else if(found_id("iqmod"))    mode = RFP_FAST_IQ_MOD;
    else if(found_id("wbam"))     mode = RFP_FAST_WB_AM;
    else if(found_id("standard")) mode = RFP_STANDARD_MODE;
    return mode;
    }


/*-h-   PRIVATE VOID send_pm_clk_packet(pm_stmt, pm_el, opcode, op_sys, tm_r, sys_r, src_r)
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

    /* 2nd, set up a STMT for the PM action packet */
    pm_stmt->cont = new_stmt();
    pm_stmt->cont->s_type = AP_WRITE;
    pm_stmt->cont->typ.write_ap.w_ap_flags = 0;
    pm_stmt->cont->typ.write_ap.device = TM_PACEMAKER;

    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD,
                               BIDIR_RULE(tm_r, sys_r, src_r));
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, TM_PVI);
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, op_sys);
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL),
                       pm_fp, fp_end);
    }


/*-h- PRIVATE RFP_CALFACTOR_TAB get_mag_phase ( RFP_CALFACTOR_TAB mag_tab, RFP_CALFACTOR_TAB phase_tab )
 *
 *       mag_tab - The caltab if mag   is found
 *       phase_tab - The caltab if phase is found
 *
 */
PRIVATE RFP_CALFACTOR_TAB get_mag_phase ( RFP_CALFACTOR_TAB mag_tab,
                                               RFP_CALFACTOR_TAB phase_tab )
    {
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;
    if      ( found_id ( "mag" ) ) caltab = mag_tab;
    else if ( found_id ( "phase" ) ) caltab = phase_tab;
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "mag   or phase");
    return caltab;
    }

/*-h- PRIVATE RFP_CALFACTOR_TAB get_rfp_caltab(VOID)
 *
 *  Parses: ... [| source onetone         |] ...
 *               | source twotone         |
 *               | measure rfpath         |
 *               | measure ifpath         |
 *               | scalar source to dut   |
 *               | scalar dut to measure  |
 *               | noise figure           |
 *               | gain bandwidth         |
 *               | gen mode level         |
 *               | oneport                |
 *               | twoport8               |
 *               | twoport12              |
 *               | twoport16              |
 *               | user oneport           |
 *               | user twoport to dut    |
 *               | user twoport from dut  |
 *               | user twoport thru      |
 */
PRIVATE RFP_CALFACTOR_TAB get_rfp_caltab(VOID)
    {
    RFP_CALFACTOR_TAB caltab;

    if ( found_id ( "source" ) )
        {
        if      ( found_id ( "onetone" ) ) caltab = RFP_SRC_ONETONE;
        else if ( found_id ( "twotone" ) ) caltab = RFP_SRC_TWOTONE;
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "onetone, or twotone");
        }
    else if (  found ( K_MEASURE ) )
        {
        if      ( found_id ( "rfpath" ) )     caltab = RFP_MEAS_SUB;
        else if ( found_id ( "ifpath" ) )     caltab = RFP_IF_SUB;
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "rfpath or ifpath");
        }
    else if ( found_id ( "scalar" ) )
        {
        if ( found_id ( "dut" ) )
            {
            need ( K_TO );
            need ( K_MEASURE );
            caltab = RFP_DUT_TO_MEAS;
            }
        else if ( found_id ( "source" ) )
            {
            need ( K_TO );
            need_id ( "dut" );
            caltab = RFP_SRC_TO_DUT;
            }
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'dut' or 'source'");
        }
    else if ( found_id ( "user" ) )
        {
        if ( found_id ( "oneport"   ) ) caltab = RFP_USER_ONEPORT;
        else if ( found_id ( "twoport" ) )
            {
            if ( found_id ( "thru") ) caltab = RFP_USER_TWOPORT_THRU;
            else if ( found (K_TO) )
                {
                need_id ( "dut" );
                caltab = RFP_USER_TWOPORT_TO_DUT;
                }
            else if ( found_id ("from") )
                {
                need_id ( "dut" );
                caltab = RFP_USER_TWOPORT_FR_DUT;
                }
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to' or 'from'");
            }
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'oneport' or 'twoport'");
        }
    else if ( found_id ( "noise" ) )
        {
        need_id ( "figure" );
        caltab = RFP_NOISE_FIGURE_CAL;
        }
    else if ( found_id ( "gain" ) )
        {
        need_id ( "bandwidth" );
        caltab = RFP_GAIN_BANDWIDTH;
        }
    else if ( found_id ( "gen" ) )
        {
        need( K_MODE );
        need_id ( "level" );
        caltab = RFP_GEN_LEVEL_CAL;
        }
    else if ( found_id ( "oneport"   ) ) caltab = RFP_ONEPORT_CAL   ;
    else if ( found_id ( "twoport8"  ) ) caltab = RFP_TWOPORT_08_CAL;
    else if ( found_id ( "twoport12" ) ) caltab = RFP_TWOPORT_12_CAL;
    else if ( found_id ( "twoport16" ) ) caltab = RFP_TWOPORT_16_CAL;
    else  caltab = RFP_ALL_CALFACTORS;
    return caltab;
    }

/*-h- PRIVATE RFP_CALFACTOR_TAB get_user_caltab(VOID)
 *
 * USER CALFACTOR LIST
 * ===================
 * ... [| scalar source to dut   |] ...
 *      | scalar dut to measure  |
 *      | user oneport           |
 *      | user twoport to dut    |
 *      | user twoport from dut  |
 *      | user twoport thru      |
 */
PRIVATE RFP_CALFACTOR_TAB get_user_caltab(VOID)
    {
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;
    caltab = get_rfp_caltab();
    if ( ! ( IS_USER_CALTAB(caltab) ) )
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'source to dut', or 'dut to measure'" );
        }
    return caltab;
    }

/*-h- PRIVATE RFP_CALFACTOR_TAB get_ltx_only_caltab(VOID)
 *
 * LTX CALFACTOR LIST
 * ===================
 * ... [| source onetone   |] ...
 *      | source twotone   |
 *      | measure rfpath   |
 *      | measure ifpath   |
 *      | noise figure     |
 *      | gain bandwidth   |
 *      | gen mode level   |
 *      | oneport          |
 *      | twoport8         |
 *      | twoport12        |
 *      | twoport16        |
 */
PRIVATE RFP_CALFACTOR_TAB get_ltx_only_caltab(VOID)
    {
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;
    caltab = get_rfp_caltab();
    if ( IS_USER_CALTAB(caltab) )
        {
        p_error (GENERIC, "Bad calfactor table specified" );
        }
    return caltab;
    }

/*-h- PRIVATE VOID get_vector_calfactor_stuff ( E_LIST **el_caltab, RFP_CALFACTOR_TAB caltab )
 *
 *       *el_caltab - elist for caltab
 *       caltab      - The cal table to get info for
 *
 *  Parses the syntax (identical for oneport and twoport):
 *
 *       ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *
 *       ... source | onetone | path <wexpr> error term <wexpr> calfactor
 *                  | twotone |
 */
PRIVATE VOID get_vector_calfactor_stuff ( E_LIST **el_caltab, RFP_CALFACTOR_TAB caltab )
    {
    tsc_fill_and_append_int_el( el_caltab, ST_WORD, caltab );

    if ( found_id ( "freq" )  || found_id ( "frequency" ) )
        {
        tsc_get_and_append_el(el_caltab, double_typ, DEFAULT_TC);
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

    need ( K_MEASURE );
    need_id ( "rfpath" );
    tsc_get_and_append_el(el_caltab, word_typ, DEFAULT_TC);

    need_id ("source");
    if      ( found_id("onetone") ) tsc_fill_and_append_int_el (el_caltab, ST_LWORD, RFP_ONETONE) ;
    else if ( found_id("twotone") ) tsc_fill_and_append_int_el (el_caltab, ST_LWORD, RFP_TWOTONE) ;
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "source onetone or source twotone");

    need_id ("path");
    tsc_get_and_append_el(el_caltab, word_typ, DEFAULT_TC);

    need_id ("error");
    need_id ("term");
    tsc_get_and_append_el(el_caltab, word_typ, DEFAULT_TC);
    need_id ( "calfactor" );
    }

/*-h- PRIVATE VOID get_vector_calfactor_stuff_2_2 ( E_LIST **el_caltab, RFP_CALFACTOR_TAB caltab )
 *
 *       *el_caltab - elist for caltab
 *       caltab      - The cal table to get info for
 *
 *  Parses the syntax (identical for oneport and twoport):
 *
 *       ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *
 *       ... source | onetone | path <wexpr> error term <wexpr> calfactor
 *                  | twotone |
 */
PRIVATE VOID get_vector_calfactor_stuff_2_2 ( E_LIST **el_caltab, RFP_CALFACTOR_TAB caltab )
    {
    tsc_fill_and_append_int_el( el_caltab, ST_WORD, caltab );

    if ( found_id ( "freq" )  || found_id ( "frequency" ) )
        {
        tsc_get_and_append_el(el_caltab, double_typ, DEFAULT_TC);
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

    need_id ( "calfactor" );
    }

/*-h- PRIVATE VOID get_scalar_calfactor_stuff ( E_LIST *el_caltab, RFP_CALFACTOR_TAB caltab )
 *
 *       *el_caltab - elist for caltab
 *       caltab      - The cal table to get info for
 *
 *  Parses the syntax:
 *
 *  ...  freq[uency] <dexpr> [path <wexpr>] calfactor ...
 */
PRIVATE VOID get_scalar_calfactor_stuff ( E_LIST **el_caltab, RFP_CALFACTOR_TAB caltab )
    {
    WORD     path = 0;

    tsc_fill_and_append_int_el( el_caltab, ST_WORD, caltab );

    if ( RFP_ALL_CALFACTORS == caltab )
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "source, measure, or scalar");
        }

    if ( found_id ( "freq" )  || found_id ( "frequency" ) )
        {
        tsc_get_and_append_el(el_caltab, double_typ, DEFAULT_TC);
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

    if ( (RFP_SRC_TO_DUT == caltab) || (RFP_DUT_TO_MEAS == caltab) )
        {
        tsc_fill_and_append_int_el (el_caltab, ST_WORD, path );
        }
    else
        {
        need_id ( "path" );
        tsc_get_and_append_el(el_caltab, word_typ, DEFAULT_TC);
        }

    need_id ( "calfactor" );
    }

/*-h- PRIVATE FP_LIST *get_wbif_output_level (STMT *s)
 *
 *       *s - The statement
 * Parses:
 *     output level [volts] into <fvar>
 */
PRIVATE FP_LIST *get_wbif_output_level (STMT *s)
    {
    FP_LIST *fp      = (FP_LIST *)NULL;
    E_LIST  *el      = (E_LIST *)NULL;
    WORD    opcode   = RFP_GET_WBIF_OUTPUT_LEVEL;
    LVAL    output_level;

    need_id ("output");
    need_id ("level");
    if (found_id ("volts")) tsc_append_el(&el, fill_int_elist(ST_LWORD, RFP_VOLTS) );
    else                    tsc_append_el(&el, fill_int_elist(ST_LWORD, RFP_DBM  ) );
    need_id ( "into" );
    get_lval (&float_typ, &output_level, DEFAULT_TC);
    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &output_level);

    fp = tsc_build_fp(opcode,el);
    return fp;
    }

PRIVATE VOID get_optional_phase ( STMT *s,  WORD *flags)
    {
    LVAL    phase;
    WORD flags_phase = *flags;
    E_LIST  *el_phase     = (E_LIST *)NULL;
    E_LIST  *el_local_phase       = (E_LIST *)NULL;
    FP_LIST *fp_phase     = (FP_LIST *)NULL;
    FP_LIST *fp_device    = (FP_LIST *)NULL;
    STMT    *next = (STMT *)NULL;
    WORD    opcode = RFP_GET_SCALAR_PHASE;

    if ( found_id ("phase") )
        {
        // If there is a phase return specified, then we have
        // to get the lval for the measured level.
        if ( found_id ("radians") )  flags_phase |= FL_RADIANS;
        else                         flags_phase |= FL_DEGREES;


        need_id ( "into" );

        if (found (K_LOCAL))
                {
                flags_phase |= FL_LOCAL_MEASURE_1;
                need_id ("variable");
                tsc_get_and_append_el (&el_local_phase, lword_typ, DEFAULT_TC);
                }
        else /*skip read_ap if local */
            {
            // get 'into <lval>'
            get_lval (&float_typ, &phase, DEFAULT_TC);
            }

        // Now that we captured everything, make a new statement
        next = tsc_build_and_append_new_stmt ( s, TM_RFP );

        // Now pack in a new action packet. We need a new function packet
        // for the device because the linked list gets confused with fp_device.
        fp_device  = fill_fp (TM_RFP, (E_LIST *)NULL);

        tsc_append_el(&el_phase, fill_int_elist(ST_WORD,flags_phase) );
        if ( flags_phase & FL_LOCAL_MEASURE_1)    tsc_append_el ( &el_phase, el_local_phase );/*add local variable */
        fp_phase = tsc_build_fp( opcode, el_phase);
        fill_ap_vd_wrt(next, 3, fp_device,fp_phase, fp_end);
        if ( !(flags_phase & FL_LOCAL_MEASURE_1)) /*If not local, build read AP*/
            {
            // Build the read action packet for this
            tsc_build_and_append_read_ap (next, RD_SINGLE_VAL, &phase);
            }
        }
    return;
    }


/*-h- PRIVATE VOID get_last_time_domain ( STMT *s ) 
 * 
 *       *s - statement
 * 
 *  Serves the syntax:
 *
 *    ... domain level [|volts|] <lexpr> points into <farray>
 *                      |watts|  
 */
PRIVATE VOID get_last_time_domain ( STMT *s )
    {
    LVAL    td;
    WORD    td_flags = 0;
    E_LIST  *el_td     = (E_LIST *)NULL;
    FP_LIST *fp_time_dom  = (FP_LIST *)NULL;
    FP_LIST *fp_device    = (FP_LIST *)NULL;
    STMT    *next = (STMT *)NULL;

    // If we have found time domain data, we place a new statement at the
    // end of the current one, which will consist of a new opcode and a new
    // read action packet.
    need_id ( "domain" );
    need_id ( "level" );
    if      ( found_id ( "volts" ) )  td_flags |= FL_TD_LEVEL;
    else if ( found_id ( "watts" ) )  td_flags |= FL_TD_WATTLEVEL;
    else                              td_flags |= FL_TD_DBMLEVEL;

    // get <N> points into <lval>
    tsc_get_and_append_el(&el_td, lword_typ, DEFAULT_TC);
    need_id ( "points" );
    need_id ( "into" );
    get_lval (&flt_array_typ, &td, DEFAULT_TC);

    // Now that we captured everything, find the last link in the statement
    next = tsc_build_and_append_new_stmt ( s, TM_RFP );
        
    // Now pack in a new action packet. We need a new function packet
    // for the device because the linked list gets confused with fp_device.
    fp_device  = fill_fp (TM_RFP, (E_LIST *)NULL);
    tsc_append_el(&el_td, fill_int_elist(ST_WORD,td_flags) );
    fp_time_dom = tsc_build_fp( RFP_GET_TIME_DOM, el_td);
    fill_ap_vd_wrt(next, 3, fp_device,fp_time_dom, fp_end);

    // Build the read action packet for this
    tsc_build_and_append_read_ap(next, RD_PACKED_ARRAY, &td);
    }


/*-h- PRIVATE VOID get_average_or_time_domain ( STMT *s, WORD *flags, E_LIST **el ) 
 * 
 *       *s     - Statement to add read action packet to
 *       *flags - Sets up flags for the options chosen
 *       **el   - The elist to return for average
 *
 *  Serves the syntax:
 *
 *  [ | average <lexpr> measurements                             | ] 
 *    | time domain level [|volts|] <lexpr> points into <farray> | 
 *                         |watts|  
 */
PRIVATE VOID get_average_or_time_domain ( STMT *s, WORD *flags, E_LIST  **el )
    {
    if ( found_id( "average" ) )
        {
        tsc_get_and_append_el(el, lword_typ, CAST_WIDER_NUM);
        
        need_id ( "measurements" );
        *flags |= FL_AVERAGE;
        }
    // If we have found time domain data, we place a new statement at the
    // end of the current one, which will consist of a new opcode and a new
    // read action packet.
    else if ( found_id ( "time"    ) )   get_last_time_domain ( s );
    return;
    }

/*-h- PRIVATE VOID get_level_el (E_LIST **el_head, WORD *flags, BOOL *l1_omitted)
 *
 *       **el_head   - The head of the current expression list
 *       *flags      - The flags to set
 *       *l1_omitted - If the 'l1' parameter is omitted
 *
 *      SYNTAX:
 *               ... level [volts] [l1] <fexpr> ...
 */
PRIVATE VOID get_level_el (E_LIST  **el_head, WORD *flags, BOOL *l1_omitted)
    {
    WORD     level_type = 0;

    need_id("level");

    if (found_id ("volts"))    *flags |= RFP_VOLTS;
    else                       *flags |= RFP_DBM;

    if ( found_id("l1") ) *l1_omitted = FALSE;
    else                  *l1_omitted = TRUE;

    tsc_get_and_append_el ( el_head, float_typ, DEFAULT_TC);
    }


/*-h- PRIVATE VOID get_freq_el (E_LIST **el_head, BOOL *f1_omitted)
 *
 *       **el_head   - The head of the linked expression list
 *
 *      SYNTAX:
 *           ... freq <dexpr> ...
 *  Adds a [DOUBLE] to the action packet.
 */
PRIVATE VOID get_simple_freq_el (E_LIST  **el_head)
    {
    if (! (found_id ("freq") || found_id ("frequency")) )
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]" );
        }

    tsc_get_and_append_el ( el_head
                            , double_typ, DEFAULT_TC);
    }

/*-h- PRIVATE VOID get_freq_el (E_LIST **el_head, BOOL *f1_omitted)
 *
 *       **el_head   - The head of the linked expression list
 *       *f1_omitted - If the f1 parameter is omitted
 *
 *      SYNTAX:
 *           ... freq [f1] <dexpr> ...
 */
PRIVATE VOID get_freq_el (E_LIST  **el_head, BOOL *f1_omitted)
    {
    if (! (found_id ("freq") || found_id ("frequency")) )
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]" );
        }

    if (found_id("f1"))  *f1_omitted = FALSE;
    else                 *f1_omitted = TRUE;

    tsc_get_and_append_el ( el_head
                            , double_typ, DEFAULT_TC);
    }


/*-h-   PRIVATE VOID get_resbw_and_append_el (el_ptr, list)
 *
 *      get_resbw_and_append_el gets the resbw expression value and appends it to the
 *      end of the linked expression list.
 *
 *      SYNTAX:  | resbw_28        |
 *               | resbw_112       |
 *               | resbw_200       |
 *               | resbw_450       |
 *               | resbw_1k        |
 *               | resbw_3125      |
 *               | rms_1000        |
 *               | rms_4000        |
 *               | rms_1000_64k    |
 *               | rms_4000_64k    |
 *               | rms_noise       |
 *               | resbw_quad_30   |
 *               | resbw_quad_122  |
 *               | resbw_quad_488  |
 *               | resbw_quad_3906 |
 *               | resbw_user      |
 */
PRIVATE VOID get_resbw_and_append_el (E_LIST **el_ptr, RFP_RESBW_LIMITS lim)
    {
    BOOL do_fft = FALSE;  /* power of 2        */
    BOOL do_fvm = FALSE;  /* dsp ratios ok     */
    BOOL do_arb = FALSE;  /* any number of pts */

    if ( RFP_NO_RESBW_LIMITS == lim )
        {
        do_fft = TRUE;
        do_fvm = TRUE;
        do_arb = TRUE;
        }
    else if ( RFP_ONLY_FFT_OR_FVM == lim )
        {
        do_fft = TRUE;
        do_fvm = TRUE;
        }
    else if ( RFP_ONLY_FFT == lim )
        {
        do_fft = TRUE;
        }

    /* Now figure out which cases we can allow */
    if      ( do_fft && (found_id ("resbw_28")   || found_id ("resbw28")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_28);
    else if ( do_fft && (found_id ("resbw_112")  || found_id ("resbw112")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_112);
    else if ( do_fft && (found_id ("resbw_450")  || found_id ("resbw450")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_450);
    else if ( do_fft && (found_id ("resbw_3125") || found_id ("resbw3125")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_3125);
    else if ( do_fvm && (found_id ("resbw_200")  || found_id ("resbw200")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_200);
    else if ( do_fvm && (found_id ("resbw_1k")   || found_id ("resbw1k") ||
                         found_id ("resbw_1000") || found_id ("resbw1000")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_1000);
    else if ( do_arb && (found_id ("rms_1000") || found_id("rms1000")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RMS_1000);
    else if ( do_arb && (found_id ("rms_4000") || found_id("rms4000")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RMS_4000);
    else if ( do_arb && (found_id ("rms_1000_64k") || found_id("rms1000_64k")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RMS_1000_64K);
    else if ( do_arb && (found_id ("rms_4000_64k") || found_id("rms4000_64k")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RMS_4000_64K);
    else if ( do_arb && (found_id ("rms_noise")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RMS_NOISE);
    else if ( do_arb && (found_id ("resbw_quad_30")  || found_id ("resbwquad_30")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_QUAD_30  );
    else if ( do_arb && (found_id ("resbw_quad_122")  || found_id ("resbwquad_122")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_QUAD_122 );
    else if ( do_arb && (found_id ("resbw_quad_488")  || found_id ("resbwquad_488")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_QUAD_488 );
    else if ( do_arb && (found_id ("resbw_quad_3906")  || found_id ("resbwquad_3906")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_QUAD_3906);
    else if ( do_fft && (found_id ("resbw_user")  || found_id ("resbwuser")) )
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, RFP_RESBW_USER);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'rms or resbw'");

    return;
    }


/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */



/*-h- EXPORT VOID rfp_add_stmts (STMT *s)
 *
 *SYN:USR: add rfp |<wexpr>      | embedded | scalar source to dut [twotone] | freq[uency] <dexpr> calfactor <fexpr>
 *SYN:USR:         |<setexpr>    |          | scalar dut to measure          |
 *SYN:USR:         |<listexpr>   |
 *SYN:USR:   
 *SYN:LTX: add rfp |<wexpr>      | embedded ltx_internal_use_only ...
 *SYN:LTX:         |<setexpr>    |                                
 *SYN:LTX:         |<listexpr>   |
 *SYN:LTX:   
 *SYN:LTX:   ... | scalar source to dut [twotone] freq[uency] <dexpr> source path <wexpr> calfactor <fexpr> |
 *SYN:LTX:       | scalar dut to measure freq[uency] <dexpr> measure rfpath <wexpr> calfactor <fexpr>       |
 *SYN:LTX:   
 *SYN:USR: add rfp | iq          | modulation to rfp |<wexpr>      | [|on twotone source rf |]
 *SYN:USR:         | pulse       |                   |<setexpr>    |  |on twotone source aux|
 *SYN:USR:         | am external |                   |<listexpr>   |  |on twotone source    | 
 *SYN:USR:         | am internal |                   |<pinexpr>    |  |on onetone source    | 
 *SYN:USR:                                           |<pinlistexpr>| 
 *SYN:USR:   
 *SYN:LTX: add rfp |<wexpr   >| ltx_internal_use_only  | source onetone   | ...
 *SYN:LTX:         |<setexpr >|                        | source twotone   |
 *SYN:LTX:         |<listexpr>|                        | measure rfpath   |
 *SYN:LTX:                                             | measure ifpath   |
 *SYN:LTX:                                             | noise figure     |
 *SYN:LTX:                                             | gain bandwidth   |
 *SYN:LTX:                                             | gen mode level   |
 *SYN:LTX:
 *SYN:LTX:     ...  freq[uency] <dexpr> path <wexpr> calfactor <fexpr>
 *SYN:LTX:
 *SYN:LTX: add rfp |<wexpr   >| ltx_internal_use_only oneport ...
 *SYN:LTX:         |<setexpr >|
 *SYN:LTX:         |<listexpr>|
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:LTX:
 *SYN:LTX:     ... source | onetone | path <wexpr> error term <wexpr> calfactor <farray[2]>d
 *SYN:LTX:                | twotone |
 *SYN:LTX:
 *SYN:LTX: add rfp |<wexpr   >, <wexpr   >| ltx_internal_use_only | twoport8  | ...
 *SYN:LTX:         |<setexpr >, <setexpr >|                       | twoport12 |
 *SYN:LTX:         |<listexpr>, <listexpr>|                       | twoport16 |
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:LTX:
 *SYN:LTX:     ... source | onetone | path <wexpr> error term <wexpr> calfactor <farray[2]>
 *SYN:LTX:                | twotone |
 *SYN:LTX:
 *SYN:USR: add rfp |<wexpr   >| embedded user oneport ...
 *SYN:USR:         |<setexpr >|        
 *SYN:USR:         |<listexpr>|        
 *SYN:USR:
 *SYN:USR:     ... freq[uency] <dexpr> calfactor <fexpr[2,2,2]>
 *SYN:USR:
 *SYN:LTX: add rfp |<wexpr   >| embedded ltx_internal_use_only user oneport ...
 *SYN:LTX:         |<setexpr >|                       
 *SYN:LTX:         |<listexpr>|                       
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr>  measure rfpath <wexpr> calfactor <fexpr[2,2,2]>
 *SYN:LTX
 *SYN:USR: add rfp |<wexpr   >, <wexpr   >| embedded | user twoport thru      | ...
 *SYN:USR:         |<setexpr >, <setexpr >|          | user twoport to dut    |
 *SYN:USR:         |<listexpr>, <listexpr>|          | user twoport from dut  |
 *SYN:USR:                                         
 *SYN:USR:     ... freq[uency] <dexpr> calfactor <fexpr[2,2,2]>
 *SYN:USR:
 *SYN:LTX: add rfp |<wexpr   >, <wexpr   >| embedded ltx_internal_use_only | user twoport thru      | ...
 *SYN:LTX:         |<setexpr >, <setexpr >|                                | user twoport to dut    |
 *SYN:LTX:         |<listexpr>, <listexpr>|                                | user twoport from dut  |
 *SYN:LTX:                                         
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr>  measure rfpath <wexpr> calfactor <fexpr[2,2,2]>
 *SYN:LTX
 *SYN:LTX: add rfp generator |rf1| ltx_internal_use_only mode cw iq att ...
 *SYN:LTX:                   |rf2|
 *SYN:LTX:                   |aux|
 *SYN:LTX:                   |lo |
 *SYN:LTX:
 *SYN:LTX:     ...   level <fexpr> calfactor <fexpr>
 *SYN:LTX: 
 *SYN:OBSOLETE: add rfp generator |rf1| ltx_internal_use_only mode |cw   alc on    | ...
 *SYN:OBSOLETE:                   |rf2|                            |cw   alc off   |
 *SYN:OBSOLETE:                   |aux|                            |cw   iq att    |
 *SYN:OBSOLETE:                   |lo |                            |iqmod          |
 *SYN:OBSOLETE:                                                    |wbam           |
 *SYN:OBSOLETE:     ...   level <fexpr> calfactor <fexpr>
 *SYN:OBSOLETE:
 *SYN:LTX: add rfp ltx_internal_use_only calfactor comment < larray[1024] >
 *SYN:LTX: 
 */
EXPORT VOID rfp_add_stmts (STMT *s)
    {
    RFP_CALFACTOR_TAB caltab;
    E_LIST   *el            = (E_LIST *)NULL;
    E_LIST   *el_caltab     = (E_LIST *)NULL;
    E_LIST   *el_port       = (E_LIST *)NULL;
    E_LIST   *el_gen        = (E_LIST *)NULL;
    FP_LIST  *fp_ports   = (FP_LIST *)NULL;
    FP_LIST  *fp_ports2     = (FP_LIST *)NULL;
    FP_LIST  *fp_save_ports = (FP_LIST *)NULL;
    FP_LIST  *fp_op_code = (FP_LIST *)NULL;
    WORD     opcode;
    WORD embedded_flag = 0;
    
    if ( found_id ("iq") || found (K_PULSE) || found_id ("am") )
        {
        opcode = RFP_ADD_MODULATON_MODE;
        if      ( streq_nc (curval.vals.id,"iq"   ) ) el = fill_int_elist(ST_WORD,(WORD)IQ_MOD);
        else if ( streq_nc (curval.vals.id,"pulse") ) el = fill_int_elist(ST_WORD,(WORD)PULSE_MOD);
        else if ( streq_nc (curval.vals.id,"am"   ) )
            {
            if      ( found_id ("internal") ) el = fill_int_elist(ST_WORD,(WORD)AM_INTERNAL);
            else if ( found_id ("external") ) el = fill_int_elist(ST_WORD,(WORD)AM_EXTERNAL);
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"internal or external");
            }
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"iq, am, or pulse" );
        need_id ( "modulation" );
        need ( K_TO );
        need_id ( "rfp" );
        fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                           RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                           RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);

        /* Get tone type and gen type.  If omitted, then assume onetone rf */
        RFP_TONE_TYPE  tone_type;
        SHORT_GEN_TYPE gen_type;
        get_tone_and_short_gen_type (&tone_type, &gen_type);

        tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)tone_type);
        tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)gen_type);

        fp_op_code = tsc_build_fp(opcode, el);
        fill_ap_vd_wrt(s,4,fp_dev, fp_ports, fp_op_code, fp_end);
        return;
        }
    else if ( found_id ("generator") )
        {
        RF_GEN_TYPE gen;
        RFP_RANGE_MODE range_mode;
        opcode = RFP_ADD_GEN_CAL;
        gen = get_rf_gen_type ( (RF_GEN_TYPE) NO_ENTRY );
        if ( NO_ENTRY != gen )  el_gen = fill_int_elist(ST_WORD,(WORD)gen);
        else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"rf1 or rf2 or aux or lo");

        need_id ( "ltx_internal_use_only");
        need    ( K_MODE );
        range_mode = get_range_mode ( (RFP_RANGE_MODE) NO_ENTRY );
        if ( RFP_STANDARD_MODE == range_mode )
            {
            p_error ( GENERIC, "Standard mode not allowed in this statement" );
            }
        else if ( NO_ENTRY == range_mode )
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"cw, iqmod, or wbam" );
            }
        else tsc_fill_and_append_int_el ( &el_gen, ST_WORD, (WORD)range_mode);

        need_id ( "level" );
        tsc_get_and_append_el(&el_gen, double_typ, CAST_WIDER_NUM);

        need_id ( "calfactor" );
        tsc_get_and_append_el(&el_gen, float_typ, DEFAULT_TC);

        fp_op_code = tsc_build_fp(opcode, el_gen);
        fill_ap_vd_wrt(s,3,fp_dev, fp_op_code, fp_end);
        }
    else if ( found_id ("ltx_internal_use_only") )
        {
        opcode = RFP_ADD_CAL_COMMENT;
        need_id ( "calfactor" );
        need_id ( "comment");
        tsc_get_and_append_el(&el, cal_comment_lwd_array_typ, DEFAULT_TC);
        el->flags  = VD_DATA; /* ell is an LWORD array */

        fp_op_code = tsc_build_fp(opcode, el);
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
        }
    else
        {
        opcode = RFP_ADD_CAL;
        fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                           RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                           RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);
        if(found(O_COMMA)) /* twoport vector expression */
            {
            fp_save_ports = tsc_build_fp(RFP_SAVE_CHAN_LIST, NULL);
            fp_ports2 = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                           RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                           RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);

            if ( found_id ("ltx_internal_use_only") ) 
                {
                caltab = get_ltx_only_caltab();  
                get_vector_calfactor_stuff ( &el_caltab, caltab );
                tsc_get_and_append_el(&el, flt_arr2_typ, DEFAULT_TC);
               }
            else if ( found_id ("embedded") )  
                { 
                opcode = RFP_ADD_CAL_EMBEDDED;
                if ( found_id ("ltx_internal_use_only") ) /*Need measure rfpath*/
                    {
                    embedded_flag = 0;
                    caltab = get_user_caltab();  
                    tsc_fill_and_append_int_el( &el_caltab, ST_WORD, caltab );
                    tsc_fill_and_append_int_el(&el_caltab, (WORD) ST_WORD, (WORD)embedded_flag);
                        if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                            {
                            tsc_get_and_append_el(&el_caltab, double_typ, DEFAULT_TC);
                            }
                        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

                        need ( K_MEASURE );
                        need_id ( "rfpath" );
                        tsc_get_and_append_el(&el_caltab, word_typ, DEFAULT_TC);

                        need_id ( "calfactor" );
                        tsc_get_and_append_el(&el, flt_arr_2x2x2, DEFAULT_TC);
                    }
                else /*Embedded for all measure rfpaths */
                    {
                    embedded_flag =1;
                    caltab = get_user_caltab();
                    tsc_fill_and_append_int_el( &el_caltab, ST_WORD, caltab );
                    tsc_fill_and_append_int_el(&el_caltab, (WORD) ST_WORD, (WORD)embedded_flag);

                    if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                        {
                        tsc_get_and_append_el(&el_caltab, double_typ, DEFAULT_TC);
                        }
                    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

                    need_id ( "calfactor" );
                    tsc_get_and_append_el(&el, flt_arr_2x2x2, DEFAULT_TC);

                    }
                }
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"'embedded' or 'ltx_internal_use_only'");
                      
            el->flags  = VD_DATA; /* ell is a FLOAT array */
            tsc_append_el (&el_caltab, el );
            fp_op_code = tsc_build_fp(opcode, el_caltab);
            fill_ap_vd_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code,fp_end);
            return;
            }
        else if ( found_id( "ltx_internal_use_only") )
            {
            caltab =  get_ltx_only_caltab();
            
            if ( IS_SCALAR_PATH(caltab) )
                {
                get_scalar_calfactor_stuff ( &el_caltab, caltab );
                tsc_get_and_append_el(&el_caltab, float_typ, DEFAULT_TC);
                }
            else /* oneport vector */
                {
                get_vector_calfactor_stuff ( &el_caltab, caltab );
                tsc_get_and_append_el(&el, flt_arr2_typ, DEFAULT_TC);
                el->flags  = VD_DATA; /* ell is a FLOAT array */
                tsc_append_el (&el_caltab, el );
                }
            fp_op_code = tsc_build_fp(opcode, el_caltab);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
            return;
            }
        else if (  found_id( "embedded" ) )
            {
            /* Oneport Vector, Scalar */
            opcode = RFP_ADD_CAL_EMBEDDED;
            if ( found_id ("ltx_internal_use_only") ) /*Need measure rfpath*/
                {
                embedded_flag = 0;
                caltab = get_user_caltab();
                tsc_fill_and_append_int_el( &el_caltab, ST_WORD, caltab );
                if (RFP_SRC_TO_DUT  == caltab)
                    {   // If it is twotone, then send a '1', else send a '0'
                    if (found_id("twotone")) tsc_fill_and_append_int_el( &el_caltab, ST_WORD, 1 );
                    else                     tsc_fill_and_append_int_el( &el_caltab, ST_WORD, 0 );
                    }
                tsc_fill_and_append_int_el(&el_caltab, (WORD) ST_WORD, (WORD)embedded_flag);
                if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                    {
                    tsc_get_and_append_el(&el_caltab, double_typ, DEFAULT_TC);
                    }
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");

                if (RFP_SRC_TO_DUT == caltab)
                    {
                    need_id( "source" );
                    need_id ( "path" );
                    tsc_get_and_append_el(&el_caltab, word_typ, DEFAULT_TC);
                    need_id ( "calfactor" );
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                    }
                else if (RFP_DUT_TO_MEAS == caltab)
                    {
                    need ( K_MEASURE );
                    need_id ( "rfpath" );
                    tsc_get_and_append_el(&el_caltab, word_typ, DEFAULT_TC);
                    need_id ( "calfactor" );
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                    }
                else if (RFP_USER_ONEPORT == caltab)
                    {
                    need ( K_MEASURE );
                    need_id ( "rfpath" );
                    tsc_get_and_append_el(&el_caltab, word_typ, DEFAULT_TC);
                    need_id ( "calfactor" );
                    tsc_get_and_append_el(&el, flt_arr_2x2x2, DEFAULT_TC);
                    }
                else  p_error ( GENERIC, "Bad Caltype Entered" );
                }
            else /*Embedded for all measure rfpaths */
                {
                embedded_flag =1;
                caltab = get_user_caltab();
                tsc_fill_and_append_int_el( &el_caltab, ST_WORD, caltab );
                if (RFP_SRC_TO_DUT  == caltab)
                    {   // If it is twotone, then send a '1', else send a '0'
                    if (found_id("twotone")) tsc_fill_and_append_int_el( &el_caltab, ST_WORD, 1 );
                    else                     tsc_fill_and_append_int_el( &el_caltab, ST_WORD, 0 );
                    }
                tsc_fill_and_append_int_el(&el_caltab, (WORD) ST_WORD, (WORD)embedded_flag);
            
                if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                    {
                    tsc_get_and_append_el(&el_caltab, double_typ, DEFAULT_TC);
                    }
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");
            
                need_id ( "calfactor" );
                if      (RFP_SRC_TO_DUT   == caltab) tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                else if (RFP_DUT_TO_MEAS  == caltab) tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                else if (RFP_USER_ONEPORT == caltab) tsc_get_and_append_el(&el, flt_arr_2x2x2, DEFAULT_TC);
                else p_error ( GENERIC, "Bad Caltype Entered" );
                }

            if (RFP_USER_ONEPORT == caltab)  el->flags  = VD_DATA; /* ell is a FLOAT array */
            tsc_append_el (&el_caltab, el );
            fp_op_code = tsc_build_fp(opcode, el_caltab);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
            return;
            }
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"Comma(,), embedded, or ltx_internal_use_only" );
        }
    }


/*-h- EXPORT VOID rfp_clr_stmts (STMT *s)
 *
 *SYN:LTX: clear rfp ltx_internal_use_only [ | source onetone   | ] calfactors
 *SYN:LTX:                                   | source twotone   |
 *SYN:LTX:                                   | measure rfpath   |
 *SYN:LTX:                                   | measure ifpath   |
 *SYN:LTX:                                   | noise figure     |
 *SYN:LTX:                                   | gain bandwidth   |
 *SYN:LTX:                                   | gen mode level   |
 *SYN:LTX:                                   | oneport          |
 *SYN:LTX:                                   | twoport8         |
 *SYN:LTX:                                   | twoport12        |
 *SYN:LTX:                                   | twoport16        |
 *SYN:LTX:
 *SYN:USR: clear rfp embedded calfactors
 *SYN:USR:
 */
EXPORT VOID rfp_clr_stmts (STMT *s)
    {
    E_LIST      *el  = NULL;
    E_LIST      *el2 = NULL;
    E_LIST      *el3 = NULL;
    E_LIST      *el4 = NULL;
    E_LIST      *el5 = NULL;
    E_LIST      *el6 = NULL;
    FP_LIST  *fp_op_code = (FP_LIST *)NULL;
    RFP_CALFACTOR_TAB caltab;

    if ( found_id ( "ltx_internal_use_only" ) )
        {
        caltab = get_ltx_only_caltab();
        need_id ( "calfactors" );
        fp_op_code = tsc_build_fp(RFP_CLEAR_CAL,fill_int_elist(ST_WORD,caltab));
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
        return;
        }
#ifdef TOO_MANY_USER_CHOICES
    else if ( found_id ( "embedded" ) )
        {
        caltab = get_user_caltab();
        need_id ( "calfactors" );
        fp_op_code = tsc_build_fp(RFP_CLEAR_CAL,fill_int_elist(ST_WORD,caltab));
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
        return;
        }
#endif
    else if ( found_id ( "embedded" ) )
        {
        need_id ( "calfactors" );
        tsc_fill_and_append_int_el(&el , (WORD) ST_WORD, RFP_SRC_TO_DUT );
        tsc_fill_and_append_int_el(&el2, (WORD) ST_WORD, RFP_DUT_TO_MEAS);
        tsc_fill_and_append_int_el(&el3, (WORD) ST_WORD, RFP_USER_ONEPORT       );
        tsc_fill_and_append_int_el(&el4, (WORD) ST_WORD, RFP_USER_TWOPORT_TO_DUT);
        tsc_fill_and_append_int_el(&el5, (WORD) ST_WORD, RFP_USER_TWOPORT_FR_DUT);
        tsc_fill_and_append_int_el(&el6, (WORD) ST_WORD, RFP_USER_TWOPORT_THRU  );

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
                           tsc_build_fp(RFP_CLEAR_CAL, el),
                           tsc_build_fp(RFP_CLEAR_CAL, el2),
                           tsc_build_fp(RFP_CLEAR_CAL, el3),
                           tsc_build_fp(RFP_CLEAR_CAL, el4),
                           tsc_build_fp(RFP_CLEAR_CAL, el5),
                           tsc_build_fp(RFP_CLEAR_CAL, el6),
                           fp_end);
        return;
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "ltx_internal_use_only or embedded" );
    }

/*-h- EXPORT VOID rfp_connect_stmts (STMT *s) .................................
 *
 *  SYNTAX :
 *
 *SYN:USR: connect rfp |<wexpr>       | to source | rf      |
 *SYN:USR:             |<setexpr>     |           | aux     |
 *SYN:USR:             |<listexpr>    |           | twotone |
 *SYN:USR:             |<pinexpr>     |
 *SYN:USR:             |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR: connect rfp |<wexpr>       | to measure | scalar    |
 *SYN:USR:             |<setexpr>     |            | incident  |
 *SYN:USR:             |<listexpr>    |            | reflected |
 *SYN:USR:             |<pinexpr>     |
 *SYN:USR:             |<pinlistexpr> |
 *SYN:USR:
 *SYN:LTX: connect rfp generator rf1 ltx_internal_use_only modulation input from | no_mod       |
 *SYN:LTX:                                                                       | iq_chan_1    |
 *SYN:LTX:                                                                       | am_dac       |
 *SYN:LTX:                                                                       | am_chan_1    |
 *SYN:LTX:                                                                       | pulse_chan_1 |
 *SYN:LTX:
 *SYN:LTX: connect rfp generator rf2 ltx_internal_use_only modulation input from | no_mod       |
 *SYN:LTX:                                                                       | iq_chan_1    |
 *SYN:LTX:                                                                       | iq_chan_2    |
 *SYN:LTX:                                                                       | am_dac       |
 *SYN:LTX:                                                                       | am_chan_1    |
 *SYN:LTX:                                                                       | am_chan_2    |
 *SYN:LTX:                                                                       | pulse_chan_1 |
 *SYN:LTX:                                                                       | pulse_chan_2 |
 *SYN:LTX:
 *SYN:LTX: connect rfp generator aux ltx_internal_use_only modulation input from | no_mod       |
 *SYN:LTX:                                                                       | iq_chan_1    |
 *SYN:LTX:                                                                       | iq_chan_2    |
 *SYN:LTX:
 *........ .....................................................................
 */        
           
EXPORT VOID rfp_connect_stmts
(          
    STMT *s
    )
    {
    FP_LIST  *fp_ports = (FP_LIST *)NULL;
    E_LIST  *el_option = (E_LIST *)NULL;

    WORD    fp_opcode;


    if(found_id("generator"))
        {
        fp_opcode = RFP_LTX_MOD_INPUT;
        RFP_MODULATION_INPUTS mod_input;
        RF_GEN_TYPE gen_type;
        gen_type = get_rf_gen_type ( (RF_GEN_TYPE)NO_ENTRY );
        if ( (NO_ENTRY != gen_type) && (gen_type != LOCAL_OSC)) el_option = fill_int_elist(ST_WORD,(WORD)gen_type);
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"rf1, rf2 or aux ");
        need_id("ltx_internal_use_only");
        need_id("modulation");
        need_id("input");
        need_id ("from");
        if (found_id("no_mod"))
            mod_input =  NO_MOD_INPUT;
        else if (found_id("iq_chan_1"))
            mod_input =  IQ_CHAN_1;
        else if (found_id("iq_chan_2"))
            {
            mod_input = IQ_CHAN_2;
            if (gen_type == RF_GEN_1)
                p_error ( GENERIC, "The RF_GEN_1 can't be connected to IQ_CHAN_2" );
            }
        else if (found_id("am_dac"))
            {
            mod_input = AM_DAC;
            if (gen_type == AUX_GEN)
                p_error ( GENERIC, "The AUX_GEN can't be connected to AM_DAC" );
            }
        else if (found_id("am_chan_1"))
            {
            mod_input = AM_CHAN_1;
            if (gen_type == AUX_GEN)
                p_error ( GENERIC, "The AUX_GEN can't be connected to AM_CHAN_1" );
            }
        else if (found_id("am_chan_2"))
            {
            mod_input = AM_CHAN_2;
            if (gen_type == RF_GEN_1)
                p_error ( GENERIC, "The RF_GEN_1 can't be connected to AM_CHAN_2" );
            if (gen_type == AUX_GEN)
                p_error ( GENERIC, "The AUX_GEN can't be connected to AM_CHAN_2" );
            }
        else if (found_id("pulse_chan_1"))
            {
            mod_input = PULSE_CHAN_1;
            if (gen_type == AUX_GEN)
                p_error ( GENERIC, "The AUX_GEN can't be connected to PULSE_CHAN_1" );
            }
        else if (found_id("pulse_chan_2"))
            {
            mod_input = PULSE_CHAN_2;
            if (gen_type == RF_GEN_1)
                p_error ( GENERIC, "The RF_GEN_1 can't be connected to PULSE_CHAN_2" );
            if (gen_type == AUX_GEN)
                p_error ( GENERIC, "The AUX_GEN can't be connected to PULSE_CHAN_2" );
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "no_mod, iq_chan_1, iq_chan_2, am_dac, am_chan_1,"
                    "am_chan_2, pulse_chan_1 or pulse_chan_2");

        tsc_append_el(&el_option, fill_int_elist(ST_WORD,mod_input));
        // fp_opcode = tsc_build_fp(opcode, el_option);

        }
   else
       {
    /*All other connects need to Get ports (set, list, or word) and send fp_ports FP
       first, followed by RFP_CONN_XXX FP.
       For now, allow sets and lists, but limit to one port in driver.*/

    fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                                     RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                                     RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);
    need(K_TO);
    if (found_id("source"))
        {
        fp_opcode =RFP_CONN_SRC;
        if(found_id("rf"))
            el_option = fill_int_elist(ST_WORD,SRC_RF);
        else if(found_id("aux"))
            el_option = fill_int_elist(ST_WORD,SRC_AUX);
        else if(found_id("twotone"))
            el_option = fill_int_elist(ST_WORD,SRC_TWOTONE);
        else
            p_error(MISSING_TOK, cur_lex_txt (get_tok()),
                    "rf, aux or twotone");
        }
    else if(found(K_MEASURE))
        {
        fp_opcode =RFP_CONN_MEAS;
        if(found_id("scalar"))
            el_option = fill_int_elist(ST_WORD,MEAS_SCALAR);
        else if (found_id("incident"))
            el_option = fill_int_elist(ST_WORD,MEAS_INCIDENT);
        else if(found_id("reflected"))
            el_option = fill_int_elist(ST_WORD,MEAS_REFLECTED);
        else
            p_error(MISSING_TOK, cur_lex_txt (get_tok()),
                    "scalar, incident, or reflected");
        }
    else
        p_error(MISSING_TOK, cur_lex_txt (get_tok()),
                "source or measure");
       }
    fill_ap_vd_wrt(s,4, fp_dev, fp_ports, tsc_build_fp(fp_opcode, el_option), fp_end);
    }

/*-h- EXPORT VOID rfp_disable_stmts (STMT *s) .................................
 *
 *  SYNTAX:
 *
 *SYN:USR: disable rfp embedded calfactors
 *SYN:USR:
 *
 *..............................................................................
 */
EXPORT VOID rfp_disable_stmts(STMT *s)
    {
    E_LIST      *el  = NULL;
    E_LIST      *el2 = NULL;
    E_LIST      *el3 = NULL;
    E_LIST      *el4 = NULL;
    E_LIST      *el5 = NULL;
    E_LIST      *el6 = NULL;
    
    need_id ( "embedded" );
    need_id ( "calfactors" );
    tsc_fill_and_append_int_el(&el , (WORD) ST_WORD, RFP_NULL_CAL );
    tsc_fill_and_append_int_el(&el2, (WORD) ST_WORD, RFP_NULL_CAL );
    tsc_fill_and_append_int_el(&el3, (WORD) ST_WORD, RFP_NULL_CAL );
    tsc_fill_and_append_int_el(&el4, (WORD) ST_WORD, RFP_NULL_CAL );
    tsc_fill_and_append_int_el(&el5, (WORD) ST_WORD, RFP_NULL_CAL );
    tsc_fill_and_append_int_el(&el6, (WORD) ST_WORD, RFP_NULL_CAL );

    tsc_fill_and_append_int_el(&el , (WORD) ST_WORD, RFP_SRC_TO_DUT );
    tsc_fill_and_append_int_el(&el2, (WORD) ST_WORD, RFP_DUT_TO_MEAS);
    tsc_fill_and_append_int_el(&el3, (WORD) ST_WORD, RFP_USER_ONEPORT       );
    tsc_fill_and_append_int_el(&el4, (WORD) ST_WORD, RFP_USER_TWOPORT_TO_DUT);
    tsc_fill_and_append_int_el(&el5, (WORD) ST_WORD, RFP_USER_TWOPORT_FR_DUT);
    tsc_fill_and_append_int_el(&el6, (WORD) ST_WORD, RFP_USER_TWOPORT_THRU  );

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
                       tsc_build_fp(RFP_ENABLE_CAL, el),
                       tsc_build_fp(RFP_ENABLE_CAL, el2),
                       tsc_build_fp(RFP_ENABLE_CAL, el3),
                       tsc_build_fp(RFP_ENABLE_CAL, el4),
                       tsc_build_fp(RFP_ENABLE_CAL, el5),
                       tsc_build_fp(RFP_ENABLE_CAL, el6),
                       fp_end);
    }

/*-h- EXPORT VOID rfp_disconnect_stmts (STMT *s) ..............................
 *
 *  SYNTAX :
 *SYN:USR: disconnect rfp [|<wexpr>       |] [ |source | ]
 *SYN:USR:                 |<setexpr>     |    |measure|
 *SYN:USR:                 |<listexpr>    |
 *SYN:USR:                 |<pinexpr>     |
 *SYN:USR:                 |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR:
 *
 *..............................................................................
 */

EXPORT VOID rfp_disconnect_stmts (STMT *s)
    {
    FP_LIST  *fp_ports  = (FP_LIST *)NULL;
    E_LIST  *el_option = (E_LIST *)NULL;
    FP_LIST *fp_list   =(FP_LIST *)NULL;


    /* If no list of ports, then we disconnect all channels of either src,
       measure, or both depending upon if "source", "measure" or neither is
       specified. This is done by sending RFP_DISCONNECT_ALL AP with option field
       to specify SOURCE, MEASURE or both */

    if (found(L_EOL))
        {
        el_option = fill_int_elist(ST_WORD,RFP_SRC_AND_MEAS);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_DISCONNECT_ALL, el_option), fp_end);
        }
    else if (found_id("source"))
        {
        el_option = fill_int_elist(ST_WORD,RFP_SOURCE);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_DISCONNECT_ALL, el_option), fp_end);
        }
    else if(found(K_MEASURE))
        {
        el_option = fill_int_elist(ST_WORD,RFP_MEASURE);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_DISCONNECT_ALL, el_option), fp_end);
        }
    else
        {
        /*  Ports have been specified. Get ports (set, list, or word) and send fp_ports FP
            first, followed by RFP_DISCONNECT_PORTS FP */

        fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                                         RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                                         RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);
        /*  Get remainder of syntax and put in el_option */

        if(found(L_EOL))
            {
            el_option = fill_int_elist(ST_WORD,RFP_SRC_AND_MEAS);
            }
        else if(found_id("source"))
            {
            el_option = fill_int_elist(ST_WORD,RFP_SOURCE);
            }
        else if (found(K_MEASURE))
            {
            el_option = fill_int_elist(ST_WORD,RFP_MEASURE);
            }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt (get_tok()),
                    "source, measure, or end line");
            }
        /* create RFP_DISCONNECT_PORTS FP with option field */
        fp_list = tsc_build_fp(RFP_DISCONNECT_PORTS, el_option);
        /*Combine ports FP with Disconnect FP into AP*/
        fill_ap_vd_wrt(s,4, fp_dev, fp_ports, fp_list, fp_end);
        }
    return;
    }


/*-h- EXPORT VOID rfp_enable_stmts (STMT *s) .................................
 *
 *  SYNTAX:
 *
 *SYN:USR: enable rfp lo to | measure |
 *SYN:USR:                  | source  |
 *SYN:USR:
 *SYN:LTX: enable rfp ltx_internal_use_only [|nominal|][ | source onetone   | ] calfactors
 *SYN:LTX:                                   |null   |   | source twotone   |
 *SYN:LTX:                                   |actual |   | measure rfpath   |
 *SYN:LTX:                                               | measure ifpath   |
 *SYN:LTX:                                               | noise figure     |
 *SYN:LTX:                                               | gain bandwidth   |
 *SYN:LTX:                                               | gen mode level   |
 *SYN:LTX:                                               | oneport          |
 *SYN:LTX:                                               | twoport8         |
 *SYN:LTX:                                               | twoport12        |
 *SYN:LTX:                                               | twoport16        |
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX:                                             
 *SYN:LTX: enable rfp ltx_internal_use_only cal mode
 *SYN:LTX:   
 *SYN:LTX:
 *SYN:USR: enable rfp embedded calfactors
 *SYN:USR:
 *SYN:LTX: enable rfp ltx_internal_use_only correction  to | twoport8  |
 *SYN:LTX:                                                 | twoport12 |
 *SYN:LTX:                                                 | twoport16 |
 *SYN:LTX:
 *..............................................................................
 */        
EXPORT VOID rfp_enable_stmts(STMT *s)
    {
    FP_LIST     *fp_op_code = (FP_LIST *)NULL;
    WORD        opcode  = 0;
    E_LIST      *el  = NULL;
    E_LIST      *el2 = NULL;
    E_LIST      *el3 = NULL;
    E_LIST      *el4 = NULL;
    E_LIST      *el5 = NULL;
    E_LIST      *el6 = NULL;
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;

    if ( found_id ("lo") )
        {
        need(K_TO);
        if (found_id ("source"))
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_ENABLE_LO_SRC, (E_LIST *)NULL), fp_end);
        else
            {
            need(K_MEASURE);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
                               tsc_build_fp(RFP_ENABLE_LO_MEAS, (E_LIST *)NULL),fp_end);
            }
        return;
        }
    else if ( found_id ( "embedded" ) )
        {
        need_id ( "calfactors" );

        tsc_fill_and_append_int_el(&el , (WORD) ST_WORD, RFP_FLASH );
        tsc_fill_and_append_int_el(&el2, (WORD) ST_WORD, RFP_FLASH );
        tsc_fill_and_append_int_el(&el3, (WORD) ST_WORD, RFP_FLASH );
        tsc_fill_and_append_int_el(&el4, (WORD) ST_WORD, RFP_FLASH );
        tsc_fill_and_append_int_el(&el5, (WORD) ST_WORD, RFP_FLASH );
        tsc_fill_and_append_int_el(&el6, (WORD) ST_WORD, RFP_FLASH );

        tsc_fill_and_append_int_el(&el , (WORD) ST_WORD, RFP_SRC_TO_DUT );
        tsc_fill_and_append_int_el(&el2, (WORD) ST_WORD, RFP_DUT_TO_MEAS);
        tsc_fill_and_append_int_el(&el3, (WORD) ST_WORD, RFP_USER_ONEPORT       );
        tsc_fill_and_append_int_el(&el4, (WORD) ST_WORD, RFP_USER_TWOPORT_TO_DUT);
        tsc_fill_and_append_int_el(&el5, (WORD) ST_WORD, RFP_USER_TWOPORT_FR_DUT);
        tsc_fill_and_append_int_el(&el6, (WORD) ST_WORD, RFP_USER_TWOPORT_THRU  );

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
                           tsc_build_fp(RFP_ENABLE_CAL, el),
                           tsc_build_fp(RFP_ENABLE_CAL, el2),
                           tsc_build_fp(RFP_ENABLE_CAL, el3),
                           tsc_build_fp(RFP_ENABLE_CAL, el4),
                           tsc_build_fp(RFP_ENABLE_CAL, el5),
                           tsc_build_fp(RFP_ENABLE_CAL, el6),
                           fp_end);
        }
    else if ( found_id ( "ltx_internal_use_only" ) )
        {
        if ( found_id ( "cal" ) )
            {
            need    ( K_MODE );
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_ENABLE_CAL_MODE, (E_LIST *)NULL), fp_end);
            }
        else if ( found_id("correction") )
            {
            need (K_TO);
            if      (found_id ("twoport8" )) caltab = RFP_TWOPORT_08_CAL;
            else if (found_id ("twoport12")) caltab = RFP_TWOPORT_12_CAL;
            else if (found_id ("twoport16")) caltab = RFP_TWOPORT_16_CAL;
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "twoport8, 12, or 16");

            opcode = RFP_ENABLE_TWOPORT_CAL_TYPE;
            tsc_fill_and_append_int_el ( &el, ST_LWORD, (LWORD)caltab );
            fp_op_code = tsc_build_fp(opcode, el);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }
        else
            {
            if      ( found_id ("nominal"))    el = fill_int_elist(ST_WORD,RFP_NOMINAL);
            else if ( found    ( K_NULL  ))    el = fill_int_elist(ST_WORD,RFP_NULL_CAL);
            else if ( found_id ("actual" ))    el = fill_int_elist(ST_WORD,RFP_FLASH);
            else                               el = fill_int_elist(ST_WORD,RFP_FLASH);

            caltab = get_ltx_only_caltab();
            tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, caltab);

            if (!found_id ("calfactors"))
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "calfactors");
                }

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (RFP_ENABLE_CAL, el), fp_end);
            }
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "lo, port to dut, or ltx_internal_use_only");
    }


/*-h- EXPORT VOID rfp_gate_stmts (STMT *s)
 *
 *SYN:LTX: gate | on  | rfp ltx_internal_use_only [on source |<wexpr>    |]
 *SYN:LTX:      | off |                                      |<setexpr>  |
 *SYN:LTX:                                                   |<listexpr> |
 *SYN:LTX: 
 *SYN:USR: gate | on  | rfp [on source |<wexpr>    |]
 *SYN:USR:      | off |                |<setexpr>  |
 *SYN:USR:                             |<listexpr> |
 *SYN:USR:
 */
EXPORT VOID rfp_gate_stmts (STMT *s, WORD g_state)
    {
    FP_LIST  *fp_ports   = (FP_LIST *)NULL;
    E_LIST   *el         = (E_LIST *)NULL;
    FP_LIST  *fp_op_code = (FP_LIST *)NULL;
    RFP_GATE_MODES gate_mode;
    WORD     opcode;

    if(g_state ==1)        gate_mode = RFP_GATE_ON;
    else                   gate_mode = RFP_GATE_OFF;

    if ( found_id("ltx_internal_use_only") ) opcode = RFP_LTX_ONLY_GATE;
    else                                     opcode = RFP_GATE;

    if(found_id("on"))
        {
        need_id("source");
        fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                                         RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                                         RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);
        gate_mode =(RFP_GATE_MODES)(gate_mode | RFP_GATE_LIST);
        }
    fp_op_code = tsc_build_fp(opcode,fill_int_elist(ST_WORD,gate_mode));
    if(gate_mode & RFP_GATE_LIST)
        fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
    else
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
    }





/*-h- EXPORT VOID rfp_load_stmts (STMT *s) ....................................
 *
 *  SYNTAX:
 *
 *SYN:USR: load rfp window <farray[4096]> into window | user_1 |
 *SYN:USR:                                            | user_2 |
 *SYN:USR:                                            | user_3 |
 *SYN:USR:                                            | user_4 |
 *SYN:USR:
 *SYN:USR: load rfp state <wexpr> [ on |connected| generators ]
 *SYN:USR:                             |all      |
 *SYN:USR:  
 *SYN:USR: 
 *SYN:LTX: load rfp ltx_internal_use_only [ | source onetone   | ] calfactors
 *SYN:LTX:                                  | source twotone   |
 *SYN:LTX:                                  | measure rfpath   |
 *SYN:LTX:                                  | measure ifpath   |
 *SYN:LTX:                                  | noise figure     |
 *SYN:LTX:                                  | gain bandwidth   |
 *SYN:LTX:                                  | gen mode level   |
 *SYN:LTX:                                  | oneport          |
 *SYN:LTX:                                  | twoport8         |
 *SYN:LTX:                                  | twoport12        |
 *SYN:LTX:                                  | twoport16        |
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: -- load rfp processor memory for <lexpr> points [hold] at <lexpr> with <array>
 *SYN:LTX:
 *         
 *..............................................................................
 */

EXPORT VOID rfp_load_stmts    (    STMT *s    )
    {
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *el_prep = (E_LIST *)NULL;
    WORD     opcode = 0;
    LWORD     flags = 0;
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;
    DIM_LIST    window_array     = {RFP_MAX_SAMPLES, sizeof(FLOAT), NULL};
    EXPORT TDEF window_array_typ = {ST_FLOAT, &window_array, NULL};

    if (found_id ("state"))
        {
        el = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, 0);    /* system stored state compatibility */
        if (found_id ("on"))
            {
            if      (found_id("all")      )  opcode = RFP_LOAD_STATE;
            else if (found_id("connected"))  opcode = RFP_LOAD_CONN_GEN_STATE;
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "all or connected");
            need_id ("generators");
            }
        else opcode = RFP_LOAD_STATE;  // default to all gens
        
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
        return;
        }
    else if (found_id ("window") )
        {
        WORD user_win;
        opcode = RFP_LOAD_USER_WIN;
        el = tsc_get_el (window_array_typ, DEFAULT_TC);
        el->flags  = VD_DATA; /* ell is a float array */

        need_id ( "into" );
        need_id ( "window" );
        if      ( found_id ( "user_1" ) )  user_win = RFP_USER_1;
        else if ( found_id ( "user_2" ) )  user_win = RFP_USER_2;
        else if ( found_id ( "user_3" ) )  user_win = RFP_USER_3;
        else if ( found_id ( "user_4" ) )  user_win = RFP_USER_4;
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "user_1, user_2, user_3, or user_4");

        tsc_fill_and_append_int_el(&el, ST_LWORD, user_win);
        fill_ap_vd_wrt(s, 3, fp_dev, tsc_build_fp(opcode, el), fp_end);
        return;
        }
    else if (found_id ("ltx_internal_use_only"))
        {
        caltab = get_ltx_only_caltab();
        tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, caltab);

        if (!found_id ("calfactors"))
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "calfactors");
            }

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_LOAD_CAL, el), fp_end);
        return;
        }

    else if (tsc_form_load_proc_mem(s))
        {
        return;
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "state or ltx_internal_use_only");
        }
    return;
    }

/*-h-   VOID rfp_lstn_stmts (s) ......................................................
 *                                                                                   :
 *      STMT        *s          - the statement that is parsed                       :
 *                                                                                   :
 *SYN:LTX: listen to rfp gpib <wexpr> adr <wexpr> into <strvar> for <wexpr> bytes
 *SYN:LTX:                                                                           :
 *                                                                                   :
 *...................................................................................:
*/
/*#define DEFAULT 0*/
VOID rfp_lstn_stmts ( STMT    *s)
    {
    LVAL        lval;
    FP_LIST     *fp;
    E_LIST      *el;
    E_LIST      *ell;
    E_LIST      *el_gpib;

    need (K_GPIB);
    el_gpib        = get_elist (word_typ); /* Get which GPIB channel */

    need_id ("adr");

    el  = get_elist (word_typ);
    el_gpib->next = el;

    need_id ("into");
    get_lval (&string_typ, &lval, DEFAULT_TC);

    if (found (K_FOR))
        {
        ell = get_elist (word_typ);
        if ((found_id ("bytes")) || (found_id ("byte")))
            el->next = ell;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }
    else  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'for <word> bytes'");

    fp  = tsc_build_fp (RFP_GP_LISTEN, el_gpib);

    tsc_build_and_append_read_ap (s, RD_STRING, &lval);
    fill_ap_vd_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }



/*-h- EXPORT VOID rfp_measure_stmts (STMT *s) .................................
 *
 *  SYNTAX:
 *SYN:USR: measure rfp |<wexpr>   | |scalar             | level [|volts|] into |<fvar >               | ...
 *SYN:USR:             |<pinexpr> | |noise              |        |watts|       |local variable <lexpr>|
 *SYN:USR:                          |phase noise carrier|
 *SYN:USR:
 *SYN:USR:     ... [phase [radians] into |<fvar>                |] ...
 *SYN:USR:                               |local variable <lexpr>|]
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>    | |scalar             | total rms [|volts|] into |<fvar >               | ...
 *SYN:USR:             |<pinexpr>  | |noise              |            |watts|       |local variable <lexpr>|
 *SYN:USR:                           |phase noise carrier|
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>  | |scalar   | |spectrum          | into <farray> ...
 *SYN:USR:             |<pinexpr>| |noise    | |mag spectrum      |
 *SYN:USR:                                     |mag spectrum volts|
 *SYN:USR:                                     |mag spectrum watts|
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>   | freq[uency] into <dvar> [level [volts] into |<fvar>                |] ...
 *SYN:USR:             |<pinexpr> |                                             |local variable <lexpr>|]
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>   | noise |figure| into |<fvar>                | ...
 *SYN:USR:             |<pinexpr> |       |factor|      |local variable <lexpr>|
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>    | phase noise at offset freq[uency] <dexpr> into |<fvar>                |  ...
 *SYN:USR:             |<pinexpr>  |                                                |local variable <lexpr>|
 *SYN:USR:
 *SYN:USR:     ... [ carrier level [|volts|] into |<fvar>                |] ...
 *SYN:USR:                          |watts|       |local variable <lexpr>|]
 *SYN:USR:
 *SYN:USR:     ... [ using | hanning   | window ] 
 *SYN:USR:                 | hamming   |
 *SYN:USR:                 | blackman  |
 *SYN:USR:                 | rosenfeld |
 *SYN:USR:                 | no        |
 *SYN:USR:                 | user_1    |
 *SYN:USR:                 | user_2    |
 *SYN:USR:                 | user_3    |
 *SYN:USR:                 | user_4    |
 *SYN:USR:
 *SYN:USR -- THIS CAUSES SEG FAULT!!
 *SYN:USR --     ...  [|average <wexpr> measurements                         |]   
 *SYN:USR --           |time domain level <lexpr> points into <farray>       |
 *SYN:USR --           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR --           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>  | vector | return loss                     | into |<farray[2]>           | ...
 *SYN:USR:             |<pinexpr>|        | logpolar reflection coefficient |      |local variable <lexpr>|
 *SYN:USR:                                | polar    reflection coefficient |
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>       | vector standing wave ratio into |<fvar>                | ...
 *SYN:USR:             |<pinexpr>     |                                 |local variable <lexpr>|
 *SYN:USR: 
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 *SYN:USR: measure rfp |<wexpr>       , <wexpr>       | vector [|logpolar|] ...
 *SYN:USR:             |<pinexpr>     , <pinexpr>     |         |polar   |                            
 *SYN:USR:             |<pinexpr>     , <pinexpr>     |         |polar   |
 *SYN:USR:
 *SYN:USR:     ... scattering parameters into |<farray[2,2,2]>       | ...
 *SYN:USR:                                    |local variable <lexpr>|
 *SYN:USR:
 *SYN:USR:     ...  [|average <wexpr> measurements                         |]
 *SYN:USR:           |time domain level <lexpr> points into <farray>       |
 *SYN:USR:           |time domain level volts <lexpr> points into <farray> |
 *SYN:USR:           |time domain level watts <lexpr> points into <farray> |
 *SYN:USR:
 * --           window options =  [using | Hanning   | window]
 * --                                    | Hamming   |
 * --                                    | Blackman  |
 * --                                    | Rosenfeld |
 * --                                    | user 1    |
 * --                                    | user 2    |
 * --                                    | user 3    |
 * --                                    | user 4    |
 *
 * --           options = [|average <wexpr> measurements                             |]
 * --                      |time domain level   volts   <lexpr> points into <farray> |
 * --                      |time domain level   watts   <lexpr> points into <farray> |
 *

 *SYN:LTX -- UNIMPLEMENTED measure rfp ltx_internal_use_only port | <wexpr> | temperature
 *SYN:LTX -- UNIMPLEMENTED                                        | <fvar>  |
 *SYN:LTX -- UNIMPLEMENTED   
 *SYN:LTX: -- UNIMPLEMENTED
 *SYN:LTX:
 *SYN:LTX: measure rfp ltx_internal_use_only raw into <larray> [points into <lvar>]
 *SYN:LTX:
 *SYN:LTX: measure rfp |<wexpr>    | |scalar  | |spectrum          | into |<farray>                                    | ...
 *SYN:LTX:             |<pinexpr>  | |noise   | |mag spectrum      |      |local variable ltx_internal_use_only <wexpr>| *(only one local variable available)
 *SYN:LTX: measure rfp |<wexpr>    | |scalar  | |spectrum          | into |<farray>                                    |  -- ... 
 *SYN:LTX:             |<pinexpr>  | |noise   | |mag spectrum      |      |local variable ltx_internal_use_only <lexpr>|  -- *(only one local variable available)             
 *SYN:LTX:                                      |mag spectrum volts|
 *SYN:LTX:                                      |mag spectrum watts|
 *SYN:LTX:
 *..............................................................................
 */
EXPORT VOID rfp_measure_stmts(STMT *s)
    {
    FP_LIST  *fp_op_code    = (FP_LIST *)NULL;
    FP_LIST  *fp_ports      = (FP_LIST *)NULL;
    FP_LIST  *fp_ports2     = (FP_LIST *)NULL;
    FP_LIST  *fp_save_ports = (FP_LIST *)NULL;
    FP_LIST  *fp_device     = (FP_LIST *)NULL;

    E_LIST  *el_first      = (E_LIST *)NULL;
    E_LIST  *el_average    = (E_LIST *)NULL;
    E_LIST  *el_into       = (E_LIST *)NULL;
    E_LIST  *el_local      = (E_LIST *)NULL;
    E_LIST  *el_local_1       = (E_LIST *)NULL;
    BOOL    get_phase = FALSE;
    BOOL    two_port_groups = FALSE;
    BOOL    spectrum_measure = FALSE;
    LWORD   units;
    STMT    *next;

    WORD opcode = 0;
    WORD flags  = 0;
    TDEF *return_type  = &float_typ; /* Scalar float return type */
    WORD return_opcode = RD_SINGLE_VAL;

    E_LIST  *el_opt    = (E_LIST *)NULL;
    E_LIST  *elll      = (E_LIST *)NULL;
    E_LIST  *el_prep   = (E_LIST *)NULL;
    LVAL     lv, lv2, rawlv;

    RFP_FILTER_WINDOW window = RFP_NO_WINDOWING;  /* default */

    if(found_id("ltx_internal_use_only"))
        {
        opcode = RFP_MEAS_RAW;
        need_id("raw");
        need_id("into");
        /* Get the Cadence variable to store the data in */
        get_lval(&wd_lwd_array_typ, &rawlv, SCALAR);

        if      ( ST_WORD  == rawlv.typ.base_typ )  flags |= FL_RAW_WORD;
        else if ( ST_LWORD == rawlv.typ.base_typ )  flags |= FL_RAW_LWORD;
        else  p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'word array' or 'lword array'");

        /* Look for [points into <lexpr>] option */
        if (found_id ("points"))
            {
            need_id ("into");
            flags |= FL_RAW_POINTS;
            get_lval (&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &rawlv);
        tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags) );

        // If we are sending the average option, add this to the elist
        if ( flags & FL_AVERAGE    )     tsc_append_el ( &el_first, el_opt );

        fp_op_code     = tsc_build_fp(opcode,el_first   );
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
        return;
        }
    else
        {

        // get port numbers
        fp_ports = tsc_parse_ch_pin_expr(word_pin_typ, RFP_MAX_PORTS,
                                         RFP_PORT_WORD,TM_BAD_OPCODE, TM_BAD_OPCODE,
                                         TM_BAD_OPCODE, RFP_PIN, TM_BAD_OPCODE, TM_BAD_OPCODE);
        if(found_id("scalar"))
            {
            RFP_MEASURE_MODE meas_mode = MM_SCALAR;

            if(found_id("level"))
                {
                opcode = RFP_MEAS_SCALAR;
                get_phase = TRUE;
                if      ( found_id ( "volts" ) )  flags  = FL_SCALAR_LEVEL;
                else if ( found_id ( "watts" ) )  flags  = FL_SCALAR_WATTS;
                else                              flags  = FL_SCALAR_DBMLEVEL;
                need_id("into");
                }
            else if(found_id("total"))
                {
                need_id("rms");
                opcode = RFP_MEAS_SCALAR;

                if       ( found_id ( "volts" ) )  flags  = FL_SCALAR_RMS;
                else if  ( found_id ( "watts" ) )  flags  = FL_SCALAR_RMS_WATTS;
                else                               flags  = FL_SCALAR_RMS_DBM ;
                need_id("into");
                }

            else if(found_id("spectrum"))
                {
                opcode = RFP_MEAS_SCAL_SPEC;
                spectrum_measure = TRUE;
                return_type   = &flt_array_typ;
                return_opcode = RD_PACKED_ARRAY;
                flags  = FL_SPECTRUM;
                need_id("into");
                }
            else if(found_id("mag"))
                {
                opcode = RFP_MEAS_SCAL_SPEC;
                spectrum_measure = TRUE;
                return_type   = &flt_array_typ;
                return_opcode = RD_PACKED_ARRAY;
                need_id("spectrum");
                if       ( found_id ( "volts" ) )  flags  = FL_MAG_SPEC;
                else if  ( found_id ( "watts" ) )  flags  = FL_WATTS_MAG_SPEC;
                else                               flags  = FL_DBM_MAG_SPEC;
                need_id("into");
                }
            else
                {
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "level, total rms, spectrum, or mag");
                }
            }
        else if(found_id("noise"))
            {
            if(found_id("level"))
                {
                get_phase = TRUE;
                opcode = RFP_MEAS_NOISE_SCAL;
                if      ( found_id ( "volts" ) )  flags  = FL_SCALAR_LEVEL;
                else if ( found_id ( "watts" ) )  flags  = FL_SCALAR_WATTS;
                else                              flags  = FL_SCALAR_DBMLEVEL;
                need_id("into");
                }
            else if(found_id("total"))
                {
                need_id("rms");
                opcode = RFP_MEAS_NOISE_SCAL;
                if       ( found_id ( "volts" ) )  flags  = FL_SCALAR_RMS;
                else if  ( found_id ( "watts" ) )  flags  = FL_SCALAR_RMS_WATTS;
                else                               flags  = FL_SCALAR_RMS_DBM ;
                need_id("into");
                }
            else if(found_id("spectrum"))
                {
                opcode = RFP_MEAS_NOISE_SPEC;
                spectrum_measure = TRUE;
                return_type   = &flt_array_typ;
                return_opcode = RD_PACKED_ARRAY;
                flags  = FL_SPECTRUM;
                need_id("into");
                }
            else if(found_id("mag"))
                {
                opcode = RFP_MEAS_NOISE_SPEC;
                spectrum_measure = TRUE;
                return_type   = &flt_array_typ;
                return_opcode = RD_PACKED_ARRAY;
                need_id("spectrum");
                if       ( found_id ( "volts" ) )  flags  = FL_MAG_SPEC;
                else if  ( found_id ( "watts" ) )  flags  = FL_WATTS_MAG_SPEC;
                else                               flags  = FL_DBM_MAG_SPEC;
                need_id("into");
                }
            else if(found_id("figure"))
                {
                opcode = RFP_MEAS_NOISE;
                flags  = FL_NOISE_FIGURE;
                need_id("into");
                }
            else if(found_id("factor"))
                {
                opcode = RFP_MEAS_NOISE;
                flags  = FL_NOISE_FACTOR;
                need_id("into");
                }
            else
                {
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "level, total rms, spectrum, mag, figure or factor");
                }
            }
        else if(found_id("phase"))
            {
            need_id("noise");
            if (found_id("carrier"))
                {
                if(found_id("level"))
                    {
                    get_phase = TRUE;
                    opcode = RFP_MEAS_PHASE_NOISE_SCAL;
                    if      ( found_id ( "volts" ) )  flags  = FL_SCALAR_LEVEL;
                    else if ( found_id ( "watts" ) )  flags  = FL_SCALAR_WATTS;
                    else                              flags  = FL_SCALAR_DBMLEVEL;
                    need_id("into");
                    }
                else if(found_id("total"))
                    {
                    need_id("rms");
                    opcode = RFP_MEAS_PHASE_NOISE_SCAL;
                    if       ( found_id ( "volts" ) )  flags  = FL_SCALAR_RMS;
                    else if  ( found_id ( "watts" ) )  flags  = FL_SCALAR_RMS_WATTS;
                    else                               flags  = FL_SCALAR_RMS_DBM ;
                    need_id("into");
                    }
                else if(found_id("spectrum"))
                    {
                    opcode = RFP_MEAS_PHASE_NOISE_SPEC;
                    spectrum_measure = TRUE;
                    return_type   = &flt_array_typ;
                    return_opcode = RD_PACKED_ARRAY;
                    flags  = FL_SPECTRUM;
                    need_id("into");
                    }
                else if(found_id("mag"))
                    {
                    opcode = RFP_MEAS_PHASE_NOISE_SPEC;
                    spectrum_measure = TRUE;
                    return_type   = &flt_array_typ;
                    return_opcode = RD_PACKED_ARRAY;
                    need_id("spectrum");
                    if       ( found_id ( "volts" ) )  flags  = FL_MAG_SPEC;
                    else if  ( found_id ( "watts" ) )  flags  = FL_WATTS_MAG_SPEC;
                    else                               flags  = FL_DBM_MAG_SPEC;
                    need_id("into");
                    }
                else
                    {
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "level, total rms, spectrum, or mag");
                    }
                }
            else if ( found (K_AT) )
                {
                opcode = RFP_MEAS_PHASE_NOISE;
                need_id ("offset");
                get_simple_freq_el (&el_first);
                need_id ( "into" );
                }
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'carrier' or 'at'");
            }
        else if( found_id ("freq") || found_id ("frequency") )
            {
            opcode = RFP_MEAS_FREQ;
            return_type   = &double_typ;
            need_id("into");
            }
        else if(found_id("vector"))
            {
            opcode = RFP_MEAS_ONEPORT_VECT;
            if (found_id("standing"))
                {
                need_id("wave");
                need_id("ratio");
                need_id("into");
                tsc_append_el(&el_first, fill_int_elist(ST_WORD, RFP_STANDING_WAVE_RATIO) );
                }
            else if ( found (K_RETURN) )
                {
                need_id("loss");
                need_id("into");
                tsc_append_el(&el_first, fill_int_elist(ST_WORD, RFP_RETURN_LOSS) );
                return_type   = &flt_arr2_typ;
                return_opcode = RD_PACKED_ARRAY;
                }
            else if ( found_id("polar") )
                {
                need_id("reflection");
                need_id("coefficient");
                need_id("into");
                tsc_append_el(&el_first, fill_int_elist(ST_WORD, RFP_REFL_COEFF) );
                flags |= FL_POLAR;
                return_type   = &flt_arr2_typ;
                return_opcode = RD_PACKED_ARRAY;
                }
            else if ( found_id("logpolar") )
                {
                need_id("reflection");
                need_id("coefficient");
                need_id("into");
                tsc_append_el(&el_first, fill_int_elist(ST_WORD, RFP_REFL_COEFF) );
                flags |= FL_LOGPOLAR;
                return_type   = &flt_arr2_typ;
                return_opcode = RD_PACKED_ARRAY;
                }
            else if ( found_id("reflection") )
                {
                need_id("coefficient");
                need_id("into");
                tsc_append_el(&el_first, fill_int_elist(ST_WORD, RFP_REFL_COEFF) );
                flags |= FL_CARTESIAN;
                return_type   = &flt_arr2_typ;
                return_opcode = RD_PACKED_ARRAY;
                }
            else
                {
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                         "standing, return, reflection, polar, or logpolar");
                }
            }
        else if(found(O_COMMA))
            {
            opcode = RFP_MEAS_TWOPORT_VECT;
            two_port_groups = TRUE;
            fp_save_ports = tsc_build_fp(RFP_SAVE_CHAN_LIST, NULL);
            fp_ports2 = tsc_parse_ch_pin_expr(word_pin_typ, RFP_MAX_PORTS,
                                              RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                                              RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);

            need_id("vector");
            if ( found_id("polar") )          flags |= FL_POLAR;
            else if ( found_id("logpolar") )  flags |= FL_LOGPOLAR;
            else                              flags |= FL_CARTESIAN;

            RFP_LEVEL_CALCS twoport_calc;
            if ( found_id("scattering") )         twoport_calc = RFP_SCATTER_PARAM;
            else if ( found_id("transmission") )  twoport_calc = RFP_TRANSMISSION_PARAM;
            else  p_error(MISSING_TOK, cur_lex_txt(get_tok()), "scattering or transmission");
            tsc_append_el(&el_first, fill_int_elist(ST_LWORD, twoport_calc) );

            need_id("parameters");
            need_id("into");
            return_type = &flt_arr_2x2x2;
            return_opcode = RD_PACKED_ARRAY;
            }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt(get_tok()), "vector, scalar, frequency, noise, or 'and'");
            }
        }

    if (found (K_LOCAL))
        {
        need_id ("variable");
        if ( spectrum_measure && (!(found_id("ltx_internal_use_only"))))
            {
            p_error ( GENERIC, "local variables not available with spectrum measurements" );
            }
        else
            {
            flags |= FL_LOCAL_MEASURE;
            tsc_get_and_append_el(&el_local, lword_typ, DEFAULT_TC);
            }
        }
    else  // "local" not found
        {
        // Get the return variable
        get_lval ( return_type, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, return_opcode, &lv);
        }

    if ( TRUE == get_phase ) get_optional_phase ( s, &flags);

    if ( opcode == RFP_MEAS_PHASE_NOISE )
        {
        if ( found_id ( "carrier" ) )
            {
            FP_LIST  *fp_carrier_lvl   = (FP_LIST *)NULL;
            E_LIST  *el_carrier_lvl   = (E_LIST *)NULL;
            need_id ( "level" );
            if      ( found_id ( "volts" ) )  units  = (LWORD)RFP_VOLTS;
            else if ( found_id ( "watts" ) )  units  = (LWORD)RFP_WATTS;
            else                              units  = (LWORD)RFP_DBM;
            need_id ( "into" );

            if (found (K_LOCAL))
                {
                need_id ("variable");
                flags |= FL_LOCAL_MEASURE_1;
                tsc_get_and_append_el(&el_local_1, lword_typ, DEFAULT_TC);
                }
            else    /* get cadence variable */
                {
                get_lval ( &float_typ, &lv2, DEFAULT_TC);
                }

            // Now that we captured everything, find the last link in the statement
            next = tsc_build_and_append_new_stmt ( s, TM_RFP );

            // Now pack in a new action packet. We need a new function packet
            // for the device because the linked list gets confused with fp_device.
            fp_device   = fill_fp (TM_RFP, (E_LIST *)NULL);
            tsc_append_el(&el_carrier_lvl, fill_int_elist(ST_LWORD,units) );
            fp_carrier_lvl = tsc_build_fp( RFP_GET_CARRIER_LEVEL, el_carrier_lvl );
            fill_ap_vd_wrt(next, 3, fp_device,fp_carrier_lvl, fp_end);

             if (!(flags & FL_LOCAL_MEASURE_1)) /*skip read_ap if local */
                {
                // Build the read action packet for this
                tsc_build_and_append_read_ap(next, RD_SINGLE_VAL, &lv2);
                }
            }
        if ( found_id ( "using" ) )
            {
            if     ( found_id ("hanning"  ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_HANNING));
            else if( found_id ("hamming"  ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_HAMMING));
            else if( found_id ("blackman" ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_BLACKMAN));
            else if( found_id ("rosenfeld") ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_ROSENFELD));
            else if( found_id ("no"       ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_NO_WINDOWING));
            else if( found_id ("user_1"   ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_USER_1));
            else if( found_id ("user_2"   ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_USER_2));
            else if( found_id ("user_3"   ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_USER_3));
            else if( found_id ("user_4"   ) ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_USER_4));
            else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                  "hanning, hamming, blackman, rosenfeld, no, or user_1 thru user_4");
            need_id ( "window" );
            }
        else    /* default */ tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_HANNING));
        }
    else if ( opcode == RFP_MEAS_FREQ )
        {
        if(found_id("level"))
            {
            FP_LIST  *fp_freq_lvl   = (FP_LIST *)NULL;
            E_LIST  *el_freq_lvl   = (E_LIST *)NULL;
            if      ( found_id ( "volts" ) )  units  = (LWORD)RFP_VOLTS;
            else if ( found_id ( "watts" ) )  units  = (LWORD)RFP_WATTS;
            else                              units  = (LWORD)RFP_DBM;
            need_id ( "into" );

            if (found (K_LOCAL))
                {
                need_id ("variable");
                flags |= FL_LOCAL_MEASURE_1;
                tsc_get_and_append_el(&el_local_1, lword_typ, DEFAULT_TC);
                }
            else /* Get cadence variable */
                {
                get_lval ( &float_typ, &lv2, DEFAULT_TC);
                }
            // Now that we captured everything, find the last link in the statement
            next = tsc_build_and_append_new_stmt ( s, TM_RFP );

            // Now pack in a new action packet. We need a new function packet
            // for the device because the linked list gets confused with fp_device.
            fp_device   = fill_fp (TM_RFP, (E_LIST *)NULL);
            tsc_append_el(&el_freq_lvl, fill_int_elist(ST_LWORD,units) );
            fp_freq_lvl = tsc_build_fp( RFP_MEAS_FREQ_LEVEL, el_freq_lvl );
            fill_ap_vd_wrt(next, 3, fp_device,fp_freq_lvl, fp_end);

            if (!(flags & FL_LOCAL_MEASURE_1)) /*skip read_ap if local */
                {
                // Build the read action packet for this
                tsc_build_and_append_read_ap(next, RD_SINGLE_VAL, &lv2);
                }
            }
        }

    // If the average or time domain options are specified ...
    get_average_or_time_domain ( s, &flags, &el_opt );
    tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags) );

    // If we are using local variables, add them to the elist
    if (flags & FL_LOCAL_MEASURE)       tsc_append_el ( &el_first, el_local );
    if (flags & FL_LOCAL_MEASURE_1)     tsc_append_el ( &el_first, el_local_1 );

    // If we are sending the average option, add this to the elist
    if ( flags & FL_AVERAGE    )     tsc_append_el ( &el_first, el_opt );

    fp_op_code     = tsc_build_fp(opcode,el_first   );

    /* If there are two groups of ports specified, branch accordingly */
    if ( TRUE == two_port_groups )
        {
        fill_ap_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code, fp_end);
        }
    else fill_ap_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
    }



/*-h- EXPORT VOID rfp_read_stmts (STMT *s) .................................
 *
 *  SYNTAX:
 *
 *SYN:USR: read rfp last time domain level [|volts|] <lexpr> points into <farray>
 *SYN:USR:                                  |watts|  
 *SYN:USR: 
 *SYN:USR: read rfp measure overflow flag into <boolvar>
 *SYN:USR:
 *SYN:USR: read rfp local oscillator freq[uency] into <dvar>
 *SYN:USR:
 *SYN:USR: read rfp <wexpr> wbif path gain into <fvar>
 *SYN:USR:
 *SYN:USR: read rfp settle flag into <boolvar>
 *SYN:USR:
 *SYN:LTX -- read rfp ?*_adr <lexpr> into <?*expr>
 *SYN:LTX: 
 *SYN:LTX:
 *SYN:LTX: -- read rfp processor memory for <lexpr> points [hold] ...
 *SYN:LTX: --                     ... at <adr_expr> with <array>         
 *SYN:LTX: 
 *SYN:LTX: --                      ... at <adr_expr> with <array>
 *SYN:LTX: read rfp ltx_internal_use_only register | mux  | <lexpr> into <lvar>
 *SYN:LTX:                                         | fifo |
 *SYN:LTX:                                         | meas |
 *SYN:LTX:                                         | clk  |
 *SYN:LTX:                                         | mod0 |
 *SYN:LTX:                                         | mod1 |
 *SYN:LTX:                                         | mod2 |
 *SYN:LTX:                                         | mod3 |
 *SYN:LTX: 
 *SYN:LTX: read rfp ltx_internal_use_only error buffer into <strvar>
 *SYN:LTX: 
 *SYN:LTX: read rfp ltx_internal_use_only calfactor comment into < larray[1024] >
 *SYN:LTX: 
 *SYN:LTX: read rfp ltx_internal_use_only status page into <warray[872]>
 *SYN:LTX: 
 *SYN:LTX: read rfp <wexpr> ltx_internal_use_only path |source rf     | into <wvar>
 *SYN:LTX:                                             |source aux    |
 *SYN:LTX:                                             |measure rfpath|
 *SYN:LTX:                                             |measure ifpath|
 *SYN:LTX:                                             |measure full  |
 *SYN:LTX: 
 *SYN:LTX: read rfp <wexpr> ltx_internal_use_only  [|nominal|] |source onetone   |  ...
 *SYN:LTX:                                          |null   |  |source twotone   |
 *SYN:LTX:                                          |actual |  |measure rfpath   |
 *SYN:LTX:                                                     |measure ifpath   |
 *SYN:LTX:                                                     |noise figure     |
 *SYN:LTX:                                                     |gain bandwidth   |
 *SYN:LTX:                                                     |gen mode level   |
 *SYN:LTX:
 *SYN:LTX:   ... freq[uency] <dexpr> path <wexpr> calfactor into <fvar>
 *SYN:LTX:
 *SYN:LTX: read rfp  <wexpr   >  ltx_internal_use_only  [|nominal|] oneport ...
 *SYN:LTX:                                               |null   |
 *SYN:LTX:                                               |actual |
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:LTX:
 *SYN:LTX:     ... source | onetone | path <wexpr> error term <wexpr> calfactor into <farray[2]>
 *SYN:LTX:                | twotone |
 *SYN:LTX:
 *SYN:LTX: read rfp  <wexpr   > , <wexpr   >  ltx_internal_use_only  [|nominal|] | twoport8  | ...
 *SYN:LTX:                                                            |null   |  | twoport12 |
 *SYN:LTX:                                                            |actual |  | twoport16 |
 *SYN:LTX:
 *SYN:LTX:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:LTX:
 *SYN:LTX:     ... source | onetone | path <wexpr> error term <wexpr> calfactor into <farray[2]>
 *SYN:LTX:                | twotone |
 *SYN:LTX:
 *SYN:USR: read rfp  <wexpr> embedded user oneport ...
 *SYN:USR:
 *SYN:USR:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:USR:
 *SYN:USR:     ... source | onetone | path <wexpr> error term <wexpr> calfactor into <farray[2]>
 *SYN:USR:                | twotone |
 *SYN:USR:
 *SYN:USR: read rfp  <wexpr> , <wexpr>  embedded | user twoport to dut    | ...
 *SYN:USR:                                       | user twoport from dut  |
 *SYN:USR:                                       | user twoport thru      |
 *SYN:USR:
 *SYN:USR:     ... freq[uency] <dexpr> measure rfpath <wexpr> ...
 *SYN:USR:
 *SYN:USR:     ... source | onetone | path <wexpr> error term <wexpr> calfactor into <farray[2]>
 *SYN:USR:                | twotone |
 *SYN:USR:
 *SYN:USR: read rfp <wexpr> embedded | source to dut   | freq[uency] <dexpr> calfactor into <fvar>
 *SYN:USR:                           | dut to measure  |
 *SYN:USR:
 *SYN:LTX: read rfp generator |rf1| ltx_internal_use_only  [|nominal|] mode cw iq att ...
 *SYN:LTX:                    |rf2|                         |null   |
 *SYN:LTX:                    |aux|                         |actual |
 *SYN:LTX:                    |lo |
 *SYN:LTX:
 *SYN:LTX:     ...   level <fexpr> calfactor into <fvar>
 *SYN:LTX:
 *SYN:OBSOLETE: read rfp generator |rf1| ltx_internal_use_only  [|nominal|] mode |cw   alc on    | ...
 *SYN:OBSOLETE:                    |rf2|                         |null   |       |cw   alc off   |
 *SYN:OBSOLETE:                    |aux|                         |actual |       |cw   iq att    |
 *SYN:OBSOLETE:                    |lo |                                         |iqmod          |
 *SYN:OBSOLETE:                                                                  |wbam           |
 *SYN:OBSOLETE:
 *SYN:OBSOLETE:     ...   level <fexpr> calfactor into <fvar>
 *SYN:LTX:
 *SYN:LTX: read rfp ltx_internal_use_only last oneport measure values [|volts|] into <farray[2,2]>
 *SYN:LTX:                                                             |watts|
 *SYN:LTX:
 *SYN:LTX: read rfp ltx_internal_use_only last twoport measure values [|volts|] into <farray[8,2]>
 *SYN:LTX:                                                             |watts|
 *SYN:LTX:
 *SYN:LTX: read rfp  <wexpr>, <wexpr>  ltx_internal_use_only  ...
 *SYN:LTX:
 *SYN:LTX:     ... last twoport total calfactors into <farray[12,2]>
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: read rfp  <wexpr> ltx_internal_use_only  ...
 *SYN:LTX:
 *SYN:LTX:     ... last oneport total calfactors into <farray[3,2]>
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: read rfp ltx_internal_use_only last oneport measured waves into <farray[2,2]>
 *SYN:LTX:
 *SYN:LTX: read rfp ltx_internal_use_only last twoport measured waves into <farray[8,2]>
 *SYN:LTX:
 *SYN:LTX--UNIMPLEMENTED read rfp ltx_internal_use_only | twoport8  | term correction into <boolvar>
 *SYN:LTX--UNIMPLEMENTED                                | twoport12 |
 *SYN:LTX--UNIMPLEMENTED                                | twoport16 |
 *SYN:LTX--UNIMPLEMENTED
 *SYN:LTX:
 *SYN:LTX: read rfp local variable <lexpr> ltx_internal_use_only spectrum into <farray> --*(only one local variable available)
 *SYN:USR:
 *SYN:LTX -- UNIMPLEMENTED read rfp ltx_internal_use_only | twoport8  | term correction into <boolvar>          
 *SYN:LTX -- UNIMPLEMENTED                                | twoport12 |                                         
 *SYN:LTX -- UNIMPLEMENTED                                | twoport16 |                                         
 *SYN:LTX -- UNIMPLEMENTED          
 *SYN:LTX: read rfp local variable <lexpr> ltx_internal_use_only spectrum into <farray>  -- *(only one local variable available) 
 *SYN:USR: read rfp local variable <lexpr>  |scalar cw into <fvar>                             |
 *SYN:USR:                                  |noise cw into <fvar>                              |
 *SYN:USR:                                  |phase noise carrier cw into <fvar>                |
 *SYN:USR:                                  |noise figure into <fvar>                          |
 *SYN:USR:                                  |noise factor into <fvar>                          |
 *SYN:USR:                                  |phase noise into <fvar>                           |
 *SYN:USR:                                  |freq[uency] into <dvar>                           |
 *SYN:USR:                                  |vector standing wave ratio into <fvar>            |
 *SYN:USR:                                  |vector return loss into <farray[2]>               |
 *SYN:USR:                                  |vector reflection coefficient into <farray[2]>    |
 *SYN:USR:                                  |vector scattering parameters into <farray[2,2,2]> |
 *SYN:USR:
 *SYN:USR: 
 */
EXPORT VOID rfp_read_stmts    (    STMT *s    )
    {
    E_LIST   *el_caltab       = (E_LIST *)NULL;
    E_LIST   *el_port       = (E_LIST *)NULL;
    FP_LIST  *fp_ports   = (FP_LIST *)NULL;
    FP_LIST  *fp_ports2     = (FP_LIST *)NULL;
    FP_LIST  *fp_save_ports = (FP_LIST *)NULL;
    FP_LIST  *fp_op_code = (FP_LIST *)NULL;
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *elll    = (E_LIST *)NULL;
    E_LIST  *el_prep = (E_LIST *)NULL;
    E_LIST  *el_gen        = (E_LIST *)NULL;
    E_LIST  *el_first      = (E_LIST *)NULL;
    E_LIST  *el_local      = (E_LIST *)NULL;
    LVAL     calfactor;
    WORD     opcode  = 0;
    /*LWORD    flags = 0;*/
    LVAL     lv;
    WORD reg_flag;
    DIM_LIST    sts_array = {sizeof(RFP_STATUS)/sizeof(WORD), sizeof(WORD), NULL};
    EXPORT TDEF sts_wd_array_typ        = {ST_WORD, &sts_array, NULL};
    RFP_CALFACTOR_TAB caltab;
    TDEF    *meas_arr_typ = NULL;
    TDEF *return_type  = &float_typ; /* Scalar float return type */
    WORD return_opcode = RD_SINGLE_VAL;
    WORD local_data_type = RFP_LOCAL_FLOAT_TYPE;

    /* .See if:
     *.... read rfp ?*_adr <lexpr> into <?*expr>...
     *                   or
     * ... READ RFP PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
     *          W_ADR/L_ADR/F_ADR/D_ADR WITH <ARRAY>
     */
    if (tsc_form_read_adr(s))
        return;
    else if (tsc_form_read_proc_mem(s))
        return;
    else if ( found_id ( "last" ) )
        {
        need_id ( "time" );
        get_last_time_domain ( s );
        
        /* Send a no op just to not leave an empty statement (s) */
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (RFP_NO_OP, NULL), fp_end);
        return;
        }
    else if ( found ( K_MEASURE ) )
        {
        need_id ( "overflow" );
        need_id ("flag");
        need_id ("into");
        opcode = RFP_MEAS_OVERFLOW;
        get_lval(&bool_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode,NULL), fp_end);
        return;
        }
    else if(found_id ("ltx_internal_use_only"))
        {
        if (found_id("register"))
            {
            opcode = RFP_LTX_RD_REG;
            if     (found_id("mux" ))  reg_flag = RFP_MUX_REGS;
            else if(found_id("fifo"))  reg_flag = RFP_FIFO_REGS;
            else if(found_id("meas"))  reg_flag = RFP_MEAS_IN_REGS;
            else if(found_id("clk" ))  reg_flag = RFP_PM_CLK_REGS;
            else if(found_id("mod0"))  reg_flag = RFP_RF_MOD0_REGS;
            else if(found_id("mod1"))  reg_flag = RFP_RF_MOD1_REGS;
            else if(found_id("mod2"))  reg_flag = RFP_RF_MOD2_REGS;
            else if(found_id("mod3"))  reg_flag = RFP_RF_MOD3_REGS;
            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "mux or fifo or meas or clk or mod0 or mod1 or mod2 or mod3");

            el = tsc_fill_int_el(ST_WORD, reg_flag);
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register # */
            need_id("into");
            get_lval(&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
            return;
            }
        else if (found_id ("error"))
            {
            need_id ( "buffer" );
            need_id("into");
            opcode = RFP_READ_ERR_BUF;
            fp_op_code = tsc_build_fp(opcode, NULL);
            get_lval (&string_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_STRING, &lv);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }
        else if (found_id ("status"))
            {
            need_id ( "page" );
            need_id("into");
            opcode = RFP_RD_STATUS;
            fp_op_code = tsc_build_fp(opcode, NULL);
            get_lval (&sts_wd_array_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }
        else if (found_id ("calfactor"))
            {
            need_id ( "comment" );
            need_id ( "into" );
            opcode = RFP_GET_CAL_COMMENT;
            fp_op_code = tsc_build_fp(opcode, NULL);
            get_lval (&cal_comment_lwd_array_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }
        else if (found_id ("last"))
            {
            if      ( found_id ("twoport") )   opcode = RFP_LTX_READ_LAST_TWOPORT;
            else if ( found_id ("oneport") )   opcode = RFP_LTX_READ_LAST_ONEPORT;
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"twoport or oneport");

            if ( found(K_MEASURE) )
                {
                need_id ("values");
                if      ( found_id ( "volts" ) ) el = tsc_fill_int_el(ST_LWORD, RFP_VOLTS);
                else if ( found_id ( "watts" ) ) el = tsc_fill_int_el(ST_LWORD, RFP_WATTS);
                else                             el = tsc_fill_int_el(ST_LWORD, RFP_DBM);
                }
            else if ( found_id ("measured") )
                {
                need_id ("waves");
                el = tsc_fill_int_el(ST_LWORD, RFP_VOLTS);
                }
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"measure or measured");

            fp_op_code = tsc_build_fp(opcode, el);

            need_id ("into");

            if ( RFP_LTX_READ_LAST_TWOPORT == opcode ) meas_arr_typ = &meas_twoport_arr_typ;
            else /* oneport */                         meas_arr_typ = &meas_oneport_arr_typ;

            get_lval (meas_arr_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "status, last, error, register or calfactor");
        }


    else if ( found_id ("settle") )
        {
        need_id ("flag");
        need_id ("into");
        opcode = RFP_SETTLED;
        get_lval(&bool_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode,NULL), fp_end);
        return;
        }
    else if ( found_id ("generator") )
        {
        RF_GEN_TYPE gen;
        RFP_RANGE_MODE range_mode;
        gen = get_rf_gen_type ( (RF_GEN_TYPE)NO_ENTRY );
        if ( NO_ENTRY != gen )  el_gen = fill_int_elist(ST_WORD,(WORD)gen);
        else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"rf1 or rf2 or aux or lo");

        need_id ( "ltx_internal_use_only");

        /* Setup the calfactor source.  If not specified, use the current setting */
        if      ( found_id ("nominal"))  tsc_fill_and_append_int_el ( &el_gen, ST_WORD,RFP_NOMINAL);
        else if ( found    ( K_NULL  ))  tsc_fill_and_append_int_el ( &el_gen, ST_WORD,RFP_NULL_CAL);
        else if ( found_id ("actual" ))  tsc_fill_and_append_int_el ( &el_gen, ST_WORD,RFP_FLASH);
        else                             tsc_fill_and_append_int_el ( &el_gen, ST_WORD,(WORD)NO_ENTRY);

        need    ( K_MODE );
        range_mode = get_range_mode ( (RFP_RANGE_MODE)NO_ENTRY );
        if ( RFP_STANDARD_MODE == range_mode )
            {
            p_error ( GENERIC, "Standard mode not allowed in this statement" );
            }
        else if ( NO_ENTRY == range_mode )
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"cw, iqmod, or wbam" );
            }
        else tsc_fill_and_append_int_el ( &el_gen, ST_WORD, (WORD)range_mode);

        need_id ( "level" );
        tsc_get_and_append_el(&el_gen, double_typ, CAST_WIDER_NUM);

        need_id ( "calfactor" );
        need_id ( "into" );
        get_lval (&float_typ, &calfactor, DEFAULT_TC);

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &calfactor);
        fp_op_code = tsc_build_fp(RFP_READ_GEN_CAL, el_gen);
        fill_ap_vd_wrt(s,3,fp_dev, fp_op_code, fp_end);
        return;
        }
    else if ( found (K_LOCAL) )
        {
        if (found_id ("variable"))
            {
            opcode = RFP_READ_LOCAL_VAR;

            tsc_get_and_append_el(&el_local, lword_typ, DEFAULT_TC);

            if (found_id ("vector") )
                {
                if (found_id ("standing"))
                    {
                    need_id ("wave");
                    need_id ("ratio");
                    return_type   = &float_typ;
                    return_opcode = RD_SINGLE_VAL;
                    local_data_type =  RFP_LOCAL_FLOAT_TYPE;
                    }
                else if ( found (K_RETURN))
                    {
                    need_id ("loss");
                    return_type  = &flt_arr2_typ;
                    return_opcode = RD_PACKED_ARRAY;
                    local_data_type = RFP_LOCAL_ARRAY_2;
                    }
                else if (found_id ("reflection"))
                    {
                    need_id ("coefficient");
                    return_type  = &flt_arr2_typ;
                    return_opcode = RD_PACKED_ARRAY;
                    local_data_type = RFP_LOCAL_ARRAY_2;
                    }
                else if (found_id ("scattering"))
                    {
                    need_id ("parameters");
                    return_type = &flt_arr_2x2x2;
                    return_opcode = RD_PACKED_ARRAY;
                    local_data_type = RFP_LOCAL_ARRAY_2x2x2;
                    }
                else
                    {
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "standing, return, reflection or scattering");
                    }
                }
            else if ( found_id ("phase"))
                {
                need_id ("noise");
                return_type = &float_typ;
                return_opcode = RD_SINGLE_VAL;
                local_data_type = RFP_LOCAL_FLOAT_TYPE;
                if ( found_id ("carrier"))
                    need_id ("cw");
                }
            else if ( found_id ("scalar") )
                {
                need_id ("cw");
                return_type   = &float_typ;
                return_opcode = RD_SINGLE_VAL;
                local_data_type =  RFP_LOCAL_FLOAT_TYPE;
                }
            else if ( found_id ("noise"))
                {
                if (found_id ("figure") || found_id ("factor") || found_id ("cw"))
                    {
                    return_type   = &float_typ;
                    return_opcode = RD_SINGLE_VAL;
                    local_data_type =  RFP_LOCAL_FLOAT_TYPE;
                    }
                else
                    {
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "figure, factor or cw");
                    }
                }
            else if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                {
                return_type  = &double_typ;
                return_opcode = RD_SINGLE_VAL;
                local_data_type = RFP_LOCAL_DOUBLE_TYPE;
                }
            else if (found_id ("ltx_internal_use_only"))
                {
                need_id ("spectrum");
                return_type   = &flt_array_typ;
                return_opcode = RD_PACKED_ARRAY;
                local_data_type =  RFP_LOCAL_ARRAY;
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "scalar, noise, phase, freq[uency] or vector");
                }

            need_id("into");
            get_lval ( return_type, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, return_opcode, &lv);
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,local_data_type) );
            tsc_append_el ( &el_first, el_local );/*add local variable */
            fp_op_code     = tsc_build_fp(opcode,el_first   );
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }

        else if (found_id ( "oscillator" ))
            {
            if ( ! ( found_id ( "freq" )  || found_id ( "frequency" ) ) )
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");
                }
            need_id ( "into" );
            opcode = RFP_GET_LO_FREQ;
            fp_op_code = tsc_build_fp(opcode, el);
            get_lval (&double_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
            fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
            return;
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "variable or oscillator");
            }
        }
    else if ( (found_id("twoport8")) || (found_id("twoport12")) || (found_id("twoport16")) )
        {
        opcode = RFP_READ_TWOPORT_CAL_TYPE;
        if      (streq_nc (curval.vals.id, "twoport8" )) caltab = RFP_TWOPORT_08_CAL;
        else if (streq_nc (curval.vals.id, "twoport12")) caltab = RFP_TWOPORT_12_CAL;
        else if (streq_nc (curval.vals.id, "twoport16")) caltab = RFP_TWOPORT_16_CAL;
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "twoport8, 12, or 16");

        tsc_fill_and_append_int_el ( &el, ST_LWORD, (LWORD)caltab );
        need_id ("term");
        need_id ("correction");
        need_id ("into");
        fp_op_code = tsc_build_fp(opcode, el);
        get_lval (&bool_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        fill_ap_wrt(s,3,fp_dev,fp_op_code, fp_end);
        return;
        }
    else
        {
        /* read rfp <wexpr> ltx_internal_use_only ... */
        tsc_get_and_append_el(&el_port, word_typ, DEFAULT_TC);
        fp_ports = tsc_build_fp(RFP_PORT_WORD, el_port);

        if ( found_id ( "wbif" ) )
            {
            LVAL path_gain;
            need_id ( "path" );
            need_id ( "gain" );
            need_id ( "into" );
            opcode = RFP_READ_WBIF_GAIN;
            fp_op_code = tsc_build_fp(opcode, NULL);
            get_lval (&float_typ, &path_gain, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &path_gain);
            fill_ap_wrt(s,4,fp_dev,fp_ports, fp_op_code, fp_end);
            return;
            }
        else if (found_id("embedded") )
            {
            el_caltab = fill_int_elist(ST_WORD,(WORD)NO_ENTRY);

            caltab =  get_user_caltab();
            if ( IS_SCALAR_PATH(caltab) )
                {
                get_scalar_calfactor_stuff ( &el_caltab, caltab );
                need_id ( "into" );
                get_lval (&float_typ, &calfactor, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &calfactor);
                fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                return;
                }
            else  /* vector oneport calfactor */
                {
                get_vector_calfactor_stuff ( &el_caltab, caltab );
                need_id ( "into" );
                get_lval (&flt_arr2_typ, &calfactor, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                return;
                }
            }
        else if (found_id("ltx_internal_use_only") )
            {
            if ( found_id ("last") )
                {
                need_id ("oneport");
                need_id ("total");
                need_id ("calfactors");
                need_id ("into");
                get_lval (&cal_oneport_arr_typ, &calfactor, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                fp_op_code = tsc_build_fp(RFP_EMBEDDED_ONEPORT, NULL);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
                return;
                }
            else if ( found_id ("path") )
                {
                /* ... path [opts] into <wvar> */
                 LVAL calpath;
                 if ( found_id ("source") )
                     {
                     if ( found_id ("rf") )
                         {
                         tsc_fill_and_append_int_el(&el_caltab, (WORD)ST_WORD, RFP_SRC_RF_CALPATH);
                         }
                     else if ( found_id ("aux") )
                         {
                         tsc_fill_and_append_int_el(&el_caltab, (WORD)ST_WORD, RFP_SRC_AUX_CALPATH);
                         }
                     else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "rf or aux");
                     }
                 else if ( found (K_MEASURE) )
                     {
                     if ( found_id ( "rfpath" ) )
                          {
                          tsc_fill_and_append_int_el(&el_caltab, (WORD)ST_WORD, RFP_MEAS_RF_CALPATH);
                          }
                     else if ( found_id ( "ifpath" ) )
                          {
                          tsc_fill_and_append_int_el(&el_caltab, (WORD)ST_WORD, RFP_MEAS_IF_CALPATH);
                          }
                     else if ( found_id ( "full" ) )
                          {
                          tsc_fill_and_append_int_el(&el_caltab, (WORD)ST_WORD, RFP_MEAS_FULL_CALPATH);
                          }
                     else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "rfpath, ifpath or full");
                     }
                 else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "source or measure");

                 need_id ( "into" );
                 get_lval (&word_typ, &calpath, DEFAULT_TC);

                 fp_op_code = tsc_build_fp(RFP_READ_CALPATH, el_caltab);

                 tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &calpath );
                 fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                 return;
                 }
            else
                {
                /* ... [opts] calfactor into <fvar> */

                /* Setup the calfactor source.  If not specified, use the current setting */
                if      ( found_id ("nominal"))  el_caltab = fill_int_elist(ST_WORD,RFP_NOMINAL);
                else if ( found    ( K_NULL  ))  el_caltab = fill_int_elist(ST_WORD,RFP_NULL_CAL);
                else if ( found_id ("actual" ))  el_caltab = fill_int_elist(ST_WORD,RFP_FLASH);
                else                             el_caltab = fill_int_elist(ST_WORD,(WORD)NO_ENTRY);

                caltab =  get_ltx_only_caltab();
                if ( IS_SCALAR_PATH(caltab) )
                    {
                    get_scalar_calfactor_stuff ( &el_caltab, caltab );
                    need_id ( "into" );
                    get_lval (&float_typ, &calfactor, DEFAULT_TC);
                    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &calfactor);
                    fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                    fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                    return;
                    }
                else  /* vector oneport calfactor */
                    {
                    get_vector_calfactor_stuff ( &el_caltab, caltab );
                    need_id ( "into" );
                    get_lval (&flt_arr2_typ, &calfactor, DEFAULT_TC);
                    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                    fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                    fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                    return;
                    }
                }
            }
        else if(found(O_COMMA)) /* twoport read */
            {
            fp_save_ports = tsc_build_fp(RFP_SAVE_CHAN_LIST, NULL);
            fp_ports2 = tsc_parse_ch_pin_expr(word_pin_typ, RFP_MAX_PORTS,
                           RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                           RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);

            /* The two port groups must be of the same type */
            if ( fp_ports2->opcode != fp_ports->opcode )
                {
                p_error ( GENERIC, "In syntax: 'set rfp <a> and <b> ...', 'a' and 'b' are different data types" );
                }

            if (found_id ("ltx_internal_use_only"))
                {
                if ( found_id ("last") )
                    {
                    need_id ("twoport");
                    need_id ("total");
                    need_id ("calfactors");
                    need_id ( "into" );
                    get_lval (&cal_twoport_arr_typ, &calfactor, DEFAULT_TC);
                    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                    fp_op_code = tsc_build_fp(RFP_EMBEDDED_TWOPORT, NULL);
                    fill_ap_vd_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code,fp_end);
                    return;
                    }
                else
                    {
                    /* Setup the calfactor source.  If not specified, use the current setting */
                    if      ( found_id ("nominal"))  el_caltab = fill_int_elist(ST_WORD,RFP_NOMINAL);
                    else if ( found    ( K_NULL  ))  el_caltab = fill_int_elist(ST_WORD,RFP_NULL_CAL);
                    else if ( found_id ("actual" ))  el_caltab = fill_int_elist(ST_WORD,RFP_FLASH);
                    else                             el_caltab = fill_int_elist(ST_WORD,(WORD)NO_ENTRY);
                
                    caltab =  get_ltx_only_caltab();
                    get_vector_calfactor_stuff ( &el_caltab, caltab );
                    need_id ( "into" );
                    get_lval (&flt_arr2_typ, &calfactor, DEFAULT_TC);
                    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                    fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                    fill_ap_vd_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code,fp_end);
                    return;
                    }
                }
            else if ( found_id ( "embedded" ) )
                {
                el_caltab = fill_int_elist(ST_WORD,(WORD)NO_ENTRY);
                
                caltab =  get_user_caltab();
                get_vector_calfactor_stuff ( &el_caltab, caltab );
                need_id ( "into" );
                get_lval (&flt_arr2_typ, &calfactor, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &calfactor);
                fp_op_code = tsc_build_fp(RFP_READ_CAL, el_caltab);
                fill_ap_vd_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code,fp_end);
                return;
                }
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"embedded, or ltx_internal_use_only" );
            }
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"Comma(,), embedded, or ltx_internal_use_only" );

        return;
        }
    }

/*-h- EXPORT VOID rfp_reset_stmts (STMT *s) ....................................
 *
 *SYN:USR: reset rfp [ | and generators | ]
 *SYN:USR:             | all            |
 *SYN:USR:
 *..............................................................................
 */

EXPORT VOID rfp_reset_stmts(STMT *s)
    {
    RFP_RESET_TYPE type;
    E_LIST  *el_first    = (E_LIST *)NULL;
    FP_LIST  *fp_op_code   = (FP_LIST *)NULL;

    /* reset rfp */
    if (found(L_EOL))
        type = RFP_ONLY;
    else if(found(K_AND))
        {
        need_id("generators");
        type = RFP_GEN;
        }
    else
        {
        need_id("all");
        type = RFP_ALL;
        }

    el_first = fill_int_elist(ST_WORD,type);
    fp_op_code     = tsc_build_fp(RFP_RESET,el_first);

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_op_code, fp_end);

    /* RJN: In the RF3G, there was some code to send an action packet to the PM telling
       it to disconnect all RFP connections. I don't think we are using it at this time
       and so I'm removing it. If we start using the PM connections, this may
       need to go back in. Look at the rf3g_reset_stmts to see what was done.
    */

    }


/*-h- EXPORT VOID rfp_send_stmts (STMT *s)
 *
 *SYN:USR: send rfp nop
 *SYN:USR:
 *SYN:LTX: send rfp gpib <wexpr> device clear [to adr <wexpr>]
 *SYN:LTX: 
 *SYN:LTX: send rfp gpib <wexpr> untalk unlisten
 *SYN:LTX: 
 *SYN:LTX: send rfp gpib <wexpr> timeout of <fexpr>
 *SYN:LTX: 
 *SYN:LTX: send rfp gpib <wexpr> remote enable | on  |
 *SYN:LTX:                                     | off |
 *SYN:LTX: 
 */        
EXPORT VOID rfp_send_stmts (STMT *s)
    {      
    E_LIST      *el_gpib;
    WORD        opcode  = 0;
    LWORD       flags = 0;
    const char        *gpib_str = "'device, untalk, timeout, or remote'";

    if ( found_id ("nop") )
        {
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (RFP_NO_OP, NULL), fp_end);
        }
    else if ( found ( K_GPIB ) )
        {
        el_gpib        = get_elist (word_typ); /* Get which GPIB channel */
        if ( found_id ( "untalk" ) )
            {
            need_id ("unlisten");
            opcode = RFP_GP_UNTALK_UNL;
            }
        else if ( found_id ("remote") )
            {
            need ( K_ENABLE );
            opcode = RFP_GP_REMOTE_ENABLE;
            if      (found_id ("on") ) el_gpib->next = fill_int_elist (ST_WORD,(WORD)YES);
            else if (found_id ("off")) el_gpib->next = fill_int_elist (ST_WORD,(WORD)NO);
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on or off'");
            }
        else if ( found_id ("timeout") )
            {
            opcode = RFP_GP_TIMEOUT;
            need ( K_OF );
            el_gpib->next = get_elist (float_typ);
            }
        else if ( found_id ("device") )
            {
            opcode = RFP_GP_DEV_CLR ;
            need ( K_CLEAR );

            /* optional [to adr <wexpr>] */
            if ( found ( K_TO ) )
                {
                need_id ( "adr" );
                el_gpib->next = fill_int_elist (ST_WORD,(WORD)YES);
                el_gpib->next->next = get_elist (word_typ);
                }
            else el_gpib->next = fill_int_elist (ST_WORD,(WORD)NO);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), gpib_str );
            }
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_gpib), fp_end);
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nop or gpib'");
    return;
    }

/*-h- EXPORT VOID rfp_set_stmts (STMT *s) .....................................
 *
 *  SYNTAX :
 *
 *SYN:LTX:
 *SYN:USR: set rfp |<wexpr>       | source phase | deg[rees] | to <fexpr> [on | aux | gen[erator]]
 *SYN:USR:         |<setexpr>     |              | rad[ians] |                | rf  |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR: 
 *SYN:LTX -- set rfp ?*_adr <lexpr> to <?*expr>
 *SYN:LTX: 
 *SYN:LTX: set rfp debug flag to <wexpr>
 *SYN:LTX: 
 *SYN:USR -- ERROR  SYNTAX UNIMPLEMENTED set rfp max stored states to <wexpr>
 *SYN:USR
 *SYN:LTX: set rfp ltx_internal_use_only fifo | samples <lexpr>  [divider <lexpr>]|       -- [start]
 *SYN:LTX:                                    | divider <lexpr>                   |
 *SYN:LTX:
 *SYN:LTX: set rfp ltx_internal_use_only generator | rf1 | ...
 *SYN:LTX:                                         | rf2 |
 *SYN:LTX:                                         | aux |
 *SYN:LTX:                                         | lo  |
 *SYN:LTX:
 *SYN:LTX:     ... level [volts] [l1] <fexpr> freq [f1] <dexpr>
 *SYN:LTX:
 *SYN:LTX: set rfp ltx_internal_use_only register | mux  | <lexpr> ...
 *SYN:LTX:                                        | fifo |
 *SYN:LTX:                                        | meas |
 *SYN:LTX:                                        | clk  |
 *SYN:LTX:                                        | mod0 |
 *SYN:LTX:                                        | mod1 |
 *SYN:LTX:                                        | mod2 |
 *SYN:LTX:                                        | mod3 |
 *SYN:LTX:
 *SYN:LTX:     ... to <lexpr> [with mask of <lexpr>]
 *SYN:LTX:
 *SYN:LTX: set rfp ltx_internal_use_only measure resbw to | resbw_28        |
 *SYN:LTX:                                                | resbw_112       |
 *SYN:LTX:                                                | resbw_200       |
 *SYN:LTX:                                                | resbw_450       |
 *SYN:LTX:                                                | resbw_1k        |
 *SYN:LTX:                                                | resbw_3125      |
 *SYN:LTX:                                                | rms_1000        |
 *SYN:LTX:                                                | rms_4000        |
 *SYN:LTX:                                                | rms_1000_64k    |
 *SYN:LTX:                                                | rms_4000_64k    |
 *SYN:LTX:                                                | rms_noise       |
 *SYN:LTX:                                                | resbw_quad_30   |
 *SYN:LTX:                                                | resbw_quad_122  |
 *SYN:LTX:                                                | resbw_quad_488  |
 *SYN:LTX:                                                | resbw_quad_3906 |
 *SYN:LTX:                                                | resbw_user      |
 *SYN:LTX: 
 *SYN:LTX -- OBSOLETE: set rfp |<wexpr>       | ltx_internal_use_only |rf | path components to |atten| |atten       |
 *SYN:LTX -- OBSOLETE:         |<setexpr>     |                       |aux|                    |thru | |gain        |
 *SYN:LTX -- OBSOLETE:         |<listexpr>    |                                                        |pa (rf only)|
 *SYN:LTX -- OBSOLETE:         |<pinexpr>     |
 *SYN:LTX -- OBSOLETE:         |<pinlistexpr> |
 *SYN:LTX:
 *SYN:LTX -- OBSOLETE set rfp |<wexpr>       | ltx_internal_use_only measure path | scalar    | components to ...
 *SYN:LTX -- OBSOLETE         |<setexpr>     |                                    | incident  |
 *SYN:LTX -- OBSOLETE         |<listexpr>    |                                    | reflected |
 *SYN:LTX -- OBSOLETE         |<pinexpr>     |
 *SYN:LTX -- OBSOLETE         |<pinlistexpr> |
 *SYN:LTX -- OBSOLETE
 *SYN:LTX -- OBSOLETE      ... |atten (scalar only)| |atten| |if  | to |lo| |x1 ('if' only)|
 *SYN:LTX -- OBSOLETE          |thru               | |thru | |wbif|    |hi| |x2 ('if' only)|
 *SYN:LTX -- OBSOLETE          |gain               | |gain |                |x4 ('if' only)|
 *SYN:LTX -- OBSOLETE                                                       |x8 ('if' only)|
 *SYN:LTX
 *SYN:LTX: set rfp |<wexpr>       | ltx_internal_use_only wbif path output to | digitizer |
 *SYN:LTX:         |<setexpr>     |                                           | wbif_port |
 *SYN:LTX:         |<listexpr>    |
 *SYN:LTX:         |<pinexpr>     |
 *SYN:LTX:         |<pinlistexpr> |
 *SYN:LTX: 
 *SYN:LTX: set rfp |<wexpr>       | ltx_internal_use_only | rf  | path to <wexpr>
 *SYN:LTX:         |<setexpr>     |                       | aux |
 *SYN:LTX:         |<listexpr>    |
 *SYN:LTX:         |<pinexpr>     |
 *SYN:LTX:         |<pinlistexpr> |
 *SYN:LTX: 
 *SYN:LTX: set rfp |<wexpr>       | ltx_internal_use_only measure path | scalar    | to <wexpr>
 *SYN:LTX:         |<setexpr>     |                                    | incident  |
 *SYN:LTX:         |<listexpr>    |                                    | reflected |
 *SYN:LTX:         |<pinexpr>     |
 *SYN:LTX:         |<pinlistexpr> |
 *SYN:LTX: 
 *SYN:USR: set rfp |<wexpr>      | am | external modulation ac             | ...
 *SYN:USR:         |<setexpr>    |    | external modulation dc             |
 *SYN:USR:         |<listexpr>   |    | internal audio freq[uency] <dexpr> |
 *SYN:USR:         |<pinexpr>    |
 *SYN:USR:         |<pinlistexpr>|
 *SYN:USR:
 *SYN:USR:     ... depth [|percent|] <fexpr> [|on twotone source rf |]
 *SYN:USR:                |ratio  |           |on twotone source aux|
 *SYN:USR:                |db     |           |on twotone source    |
 *SYN:USR:                                    |on onetone source    |
 *SYN:USR:
 *SYN:USR: set rfp [|<wexpr>       |] modulation to off
 *SYN:USR:          |<setexpr>     |
 *SYN:USR:          |<listexpr>    |
 *SYN:USR:          |<pinexpr>     |
 *SYN:USR:          |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | source to fast range [cw iq att] ...
 *SYN:USR:         |<setexpr>     |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR:     ... [ max level [volts] | l1 <fexpr> min level [volts] l1 | <fexpr> ]
 *SYN:USR:                             |    <fexpr> min level [volts]    |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | source to fast range [cw iq att] ...
 *SYN:USR:         |<setexpr>     |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR:     ... [ max level [volts] l1 <fexpr> l2 <fexpr> ...
 *SYN:USR:
 *SYN:USR:     ...   min level [volts] l1 <fexpr> l2 <fexpr> ]
 *SYN:USR:
 *SYN:OBSOLETE: set rfp |<wexpr>       | source to fast range [|cw   alc on    |] ...
 *SYN:OBSOLETE:         |<setexpr>     |                       |cw   alc off   |
 *SYN:OBSOLETE:         |<listexpr>    |                       |cw   iq att    |
 *SYN:OBSOLETE:         |<pinexpr>     |                       |iqmod          |
 *SYN:OBSOLETE:         |<pinlistexpr> |                       |wbam           |
 *SYN:OBSOLETE:
 *SYN:OBSOLETE:     ... [ max level [volts] | l1 <fexpr> min level [volts] l1 | <fexpr> ]
 *SYN:OBSOLETE:                             |    <fexpr> min level [volts]    |
 *SYN:OBSOLETE:
 *SYN:OBSOLETE: set rfp |<wexpr>       | source to fast range [|cw   alc on    |] ...
 *SYN:OBSOLETE:         |<setexpr>     |                       |cw   alc off   |
 *SYN:OBSOLETE:         |<listexpr>    |                       |cw   iq att    |
 *SYN:OBSOLETE:         |<pinexpr>     |                       |iqmod          |
 *SYN:OBSOLETE:         |<pinlistexpr> |                       |wbam           |
 *SYN:OBSOLETE:
 *SYN:OBSOLETE:     ... [ max level [volts] l1 <fexpr> l2 <fexpr> ...
 *SYN:OBSOLETE:
 *SYN:OBSOLETE:     ...   min level [volts] l1 <fexpr> l2 <fexpr> ]
 *SYN:OBSOLETE:
 *SYN:USR: set rfp |<wexpr>       | source to standard range [ max level [volts] | [l1] <fexpr>              | ]
 *SYN:USR:         |<setexpr>     |                                              |  l1  <fexpr> [l2 <fexpr>] |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | source to level | l1 <fexpr> freq f1 | <dexpr>
 *SYN:USR:         |<setexpr>     |                 |  <fexpr> freq      |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | source to level l1 <fexpr> l2 <fexpr> freq f1 <dexpr> f2 <dexpr>
 *SYN:USR:         |<setexpr>     |
 *SYN:USR:         |<listexpr>    |
 *SYN:USR:         |<pinexpr>     |
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR: set rfp user resbw mode if freq[uency] <dexpr> ...
 *SYN:USR:
 *SYN:USR:     ...  | FILTER_16K  | divider <lexpr> samples <lexpr>
 *SYN:USR:          | FILTER_32K  |
 *SYN:USR:          | FILTER_64K  |
 *SYN:USR:          | FILTER_128K |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | measure to scalar with | resbw_28        | ...
 *SYN:USR:         |<pinexpr>     |                        | resbw_112       |
 *SYN:USR:         |<pinlistexpr> |                        | resbw_200       |
 *SYN:USR:                                                 | resbw_450       |
 *SYN:USR:                                                 | resbw_1k        |
 *SYN:USR:                                                 | resbw_3125      |
 *SYN:USR:                                                 | rms_1000        |
 *SYN:USR:                                                 | rms_4000        |
 *SYN:USR:                                                 | rms_1000_64k    |
 *SYN:USR:                                                 | rms_4000_64k    |
 *SYN:USR:                                                 | rms_noise       |
 *SYN:USR:                                                 | resbw_quad_30   |
 *SYN:USR:                                                 | resbw_quad_122  |
 *SYN:USR:                                                 | resbw_quad_488  |
 *SYN:USR:                                                 | resbw_quad_3906 |
 *SYN:USR:                                                 | resbw_user      |
 *SYN:USR:
 *SYN:USR:     ... max level [volts] <fexpr> freq[uency] <dexpr> [mode low dist[ortion]]
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | measure to frequency with | resbw_28     | ...
 *SYN:USR:         |<pinexpr>     |                           | resbw_112    |
 *SYN:USR:         |<pinlistexpr> |                           | resbw_200    |
 *SYN:USR:                                                    | resbw_450    |
 *SYN:USR:                                                    | resbw_1k     |
 *SYN:USR:                                                    | resbw_3125   |
 *SYN:USR:                                                    | resbw_user   |
 *SYN:USR:
 *SYN:USR:     ... max level [volts] <fexpr> freq[uency] <dexpr> [mode low dist[ortion]]
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | measure to phase noise with | resbw_28     | ...
 *SYN:USR:         |<pinexpr>     |                             | resbw_112    |
 *SYN:USR:         |<pinlistexpr> |                             | resbw_450    |
 *SYN:USR:                                                      | resbw_3125   |
 *SYN:USR:                                                      | resbw_user   |
 *SYN:USR:
 *SYN:USR:     ... max level [volts] <fexpr> freq[uency] <dexpr> [mode low dist[ortion]]
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | measure to noise |figure| ...
 *SYN:USR:         |<pinexpr>     |                  |factor|
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR:     ... dut gain [ratio] <fexpr> freq[uency] <dexpr>
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>       | measure to wbif with |lo <dexpr>| ...
 *SYN:USR:         |<pinexpr>     |                      |if <dexpr>|
 *SYN:USR:         |<pinlistexpr> |
 *SYN:USR:
 *SYN:USR:      ... max level [volts] <fexpr> freq[uency] <dexpr> [mode low dist[ortion]]    -- EOL expected ...
 *SYN:USR:
 *SYN:USR: 
 *SYN:USR: set rfp |<wexpr>       | to oneport vector with | resbw_28     | level [volts] <fexpr> freq[uency] <dexpr>
 *SYN:USR:         |<pinexpr>     |                        | resbw_112    |
 *SYN:USR:         |<pinlistexpr> |                        | resbw_200    |
 *SYN:USR:                                                 | resbw_450    |
 *SYN:USR:                                                 | resbw_1k     |
 *SYN:USR:                                                 | resbw_3125   |
 *SYN:USR:                                                 | resbw_user   |
 *SYN:USR:
 *SYN:USR: set rfp |<wexpr>        ,  <wexpr>       | to twoport vector with | resbw_28     | ...
 *SYN:USR:         |<pinexpr>      ,  <pinexpr>     |                        | resbw_112    |
 *SYN:USR:         |<pinlistexpr>  ,  <pinlistexpr> |                        | resbw_200    |
 *SYN:USR:                                                                   | resbw_450    |
 *SYN:USR:                                                                   | resbw_1k     |
 *SYN:USR:                                                                   | resbw_3125   |
 *SYN:USR:                                                                   | resbw_user   |
 *SYN:USR:
 *SYN:USR:     ... level [volts] <fexpr> dut gain [ratio] <fexpr> freq <dexpr>
 *SYN:USR:
 *SYN:LTX: set rfp generator | rf1 | ltx_internal_use_only modulation type to | off                                       |
 *SYN:LTX:                   | rf2 |                                          | am_external depth <fexpr>                 |
 *SYN:LTX:                   | aux |                                          | am_internal depth <fexpr> af_freq <dexpr> |
 *SYN:LTX:                                                                    | iq_mod                                    |
 *SYN:LTX:                                                                    | pulse_mod                                 |
 *SYN:LTX:
 *SYN:LTX: set rfp generator rf1 ltx_internal_use_only modulation control power ramp |  off   |
 *SYN:LTX:                                                                           |  dac   |
 *SYN:LTX:                                                                           | chan_1 |
 *SYN:LTX:
 *SYN:LTX: set rfp generator rf2 ltx_internal_use_only modulation control power ramp |  off   |
 *SYN:LTX:                                                                           |  dac   |
 *SYN:LTX:                                                                           | chan_1 |
 *SYN:LTX:                                                                           | chan_2 |
 *SYN:LTX:
 *SYN:USR: set rfp low jitter | clock  | source to level <fexpr> freq <dexpr>
 *SYN:USR:                    | clock2 | 
 *SYN:USR:
 *SYN:USR: set rfp low jitter | clock  | modulation to | off |
 *SYN:USR:                    | clock2 |               | iq  |
 *SYN:USR:
 *SYN:USR: set rfp low jitter | clock  | pa to | on      |
 *SYN:USR:                    | clock2 |       | standby |
 *SYN:USR:
 */
EXPORT VOID rfp_set_stmts (STMT *s)
    {
    RFP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type ;
    RFP_ANGLE_UNITS phase_units;

    FP_LIST  *fp_ports      = (FP_LIST *)NULL;
    FP_LIST  *fp_ports2     = (FP_LIST *)NULL;
    FP_LIST  *fp_save_ports = (FP_LIST *)NULL;
    FP_LIST  *fp_op_code    = (FP_LIST *)NULL;

    E_LIST  *el_first    = (E_LIST *)NULL;
    E_LIST *el           = (E_LIST *)NULL;
    BOOL   f1_omitted = FALSE;
    BOOL   l1_omitted = FALSE;

    LCOUNT opcode        = 0;
    WORD    flags        = 0;
    WORD reg_flag        = 0;

    /*  First see if it is a TM set adr or set debug
     * ... set rfp ?*_adr <lexpr> to <?*expr>..., or
     * ... set rfp debug flag to on | off | <wexpr>
     */
    if (tsc_form_set_adr(s) || tsc_form_set_debug_flag(s))
        return;

    /* ------------------------------------------------------
       Figure out what general type "set" it is and assign a best guess
       op_code. Late, process each op_code-which may cause the final op_code
       to change once we have more info.
       ---------------------------------------------------------*/
    if(found_id("low"))
        {
        need_id ("jitter");
        if      (found   (K_CLOCK ))  el_first = fill_int_elist(ST_WORD,(WORD)CLK_GEN_1);
        else if (found_id("clock2"))  el_first = fill_int_elist(ST_WORD,(WORD)CLK_GEN_2);
        else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'clock' or 'clock2'");

        if (found_id("source"))
            {
            need (K_TO);
            get_level_el ( &el_first, &flags, &l1_omitted );
            if ( ! l1_omitted ) p_error(GENERIC, "l1 parameter is not permitted here");
            get_freq_el (&el_first, &f1_omitted);
            if ( ! f1_omitted ) p_error(GENERIC, "f1 parameter is not permitted here");
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            fp_op_code = tsc_build_fp(RFP_SET_CLK_LVL_FREQ,el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code,fp_end);
            return;
            }
        else if (found_id("modulation"))
            {
            need (K_TO);
            if      (found_id("off")) tsc_append_el(&el_first, fill_int_elist(ST_WORD, MOD_OFF) );
            else if (found_id("iq" )) tsc_append_el(&el_first, fill_int_elist(ST_WORD, IQ_MOD ) );
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off' or 'iq'");
            fp_op_code = tsc_build_fp(RFP_SET_CLK_MODULATION,el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code,fp_end);
            return;
            }
        else if (found_id("pa"))
            {
            need (K_TO);
            if      (found_id("on"     )) tsc_append_el(&el_first, fill_int_elist(ST_WORD, PA_ON));
            else if (found_id("standby")) tsc_append_el(&el_first, fill_int_elist(ST_WORD, PA_STANDBY));
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'standby'");
            fp_op_code = tsc_build_fp(RFP_SET_CLK_PA,el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code,fp_end);
            return;
            }
        }
    else if(found_id("modulation"))
        {
        /* If you change this block, also change the one below */
        opcode = RFP_SET_MODULATON_MODE;
        need ( K_TO );\
        need_id ( "off" );
        el = fill_int_elist(ST_WORD,MOD_OFF);
        tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_ALL_CHANS);

        /* Set tone type and gen type to NO_ENTRY to disconnect entire chan. */
        tone_type = (RFP_TONE_TYPE )NO_ENTRY;
        gen_type  = (SHORT_GEN_TYPE)NO_ENTRY;

        tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)tone_type);
        tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)gen_type);

        fp_op_code = tsc_build_fp(opcode,el);
        fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
        return;
        }
    else if(found_id("generator"))
        {
        RF_GEN_TYPE gen_type_tmp;
        gen_type_tmp = get_rf_gen_type ( (RF_GEN_TYPE)NO_ENTRY );
        if ( (NO_ENTRY != gen_type_tmp) && (gen_type_tmp != LOCAL_OSC)) el_first = fill_int_elist(ST_WORD,(WORD)gen_type_tmp);
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"rf1, rf2 or aux ");
        need_id("ltx_internal_use_only");
        need_id("modulation");
        opcode = RFP_LTX_MOD_TYPE;
        }
    else if(found_id("user"))
        {
        POST_PGA_FILTER filter;
        need_id ( "resbw" );
        need    ( K_MODE );
        need    ( K_IF );
        get_freq_el (&el_first, &f1_omitted);
        if      ( found_id ("FILTER_16K" ) ) filter = FILTER_16KHZ ;
        else if ( found_id ("FILTER_32K" ) ) filter = FILTER_32KHZ ;
        else if ( found_id ("FILTER_64K" ) ) filter = FILTER_64KHZ ;
        else if ( found_id ("FILTER_128K") ) filter = FILTER_128KHZ;
        else p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                     "FILTER_16K, FILTER_32K, FILTER_64K, or FILTER_128K");
        tsc_fill_and_append_int_el(&el_first, ST_LWORD, (LWORD)filter);
        need_id ( "divider" );
        tsc_get_and_append_el(&el_first, lword_typ, DEFAULT_TC);
        need_id ( "samples" );
        tsc_get_and_append_el(&el_first, lword_typ, DEFAULT_TC);
        opcode = RFP_SET_USER_RESBW;
        fp_op_code = tsc_build_fp(opcode, el_first);
        fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
        return;
        }
    else if(found_id("ltx_internal_use_only"))
        {
        if(found_id("generator"))
            opcode = RFP_LTX_SET_GEN;
        else if (found_id("register"))
            {
            opcode = RFP_LTX_SET_REG;
            if     (found_id("mux" ))  reg_flag = RFP_MUX_REGS;
            else if(found_id("fifo"))  reg_flag = RFP_FIFO_REGS;
            else if(found_id("meas"))  reg_flag = RFP_MEAS_IN_REGS;
            else if(found_id("clk" ))  reg_flag = RFP_PM_CLK_REGS;
            else if(found_id("mod0"))  reg_flag = RFP_RF_MOD0_REGS;
            else if(found_id("mod1"))  reg_flag = RFP_RF_MOD1_REGS;
            else if(found_id("mod2"))  reg_flag = RFP_RF_MOD2_REGS;
            else if(found_id("mod3"))  reg_flag = RFP_RF_MOD3_REGS;
            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "mux or fifo or meas or clk or mod0 or mod1 or mod2 or mod3");
            }
        else if (found_id("fifo"))
            opcode = RFP_LTX_SET_FIFO;
        else if (found ( K_MEASURE ))
            opcode = RFP_LTX_ONLY_SET_RESBW;
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "measure, generator, register or fifo");
        }
    else
        {
        /* All other types require port list.  Get ports (set, list, or
         * word) and send fp_ports FP first, followed by appropriate
         * FP.  For now, allow sets and lists, but limit to one port in
         * driver.  -- rjn
         */
        fp_ports = tsc_parse_ch_pin_expr(set_list_word_pin_typ, RFP_MAX_PORTS,
                                         RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                                         RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);
        if(found_id("modulation"))
            {
            opcode = RFP_SET_MODULATON_MODE;
            need ( K_TO );
            need_id ( "off" );
            el = fill_int_elist(ST_WORD,MOD_OFF);
            tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_CHANS_SENT);

            /* Set tone type and gen type to NO_ENTRY to disconnect entire chan. */
            tone_type = (RFP_TONE_TYPE )NO_ENTRY;
            gen_type  = (SHORT_GEN_TYPE)NO_ENTRY;

            tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)tone_type);
            tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)gen_type);

            fp_op_code = tsc_build_fp(opcode,el);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
            return;
            }
        else if(found_id("am"))
            {
            opcode = RFP_SET_AM_MODULATION;
            if ( found_id ( "internal" ) )
                {
                el = fill_int_elist(ST_WORD,AM_INTERNAL);
                need_id ( "audio" );
                if ( found_id ( "freq" )  || found_id ( "frequency" ) )
                    {
                    tsc_get_and_append_el(&el, double_typ, DEFAULT_TC);
                    }
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "freq[uency]");
                }
            else if ( found_id ("external") )
                {
                el = fill_int_elist(ST_WORD,AM_EXTERNAL);
                need_id ( "modulation" );
                if      ( found_id ("ac") ) tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_AM_EXT_AC);
                else if ( found_id ("dc") ) tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_AM_EXT_DC);
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "ac or dc");
                }
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"internal or external");
            need_id ( "depth" );
            if      ( found_id ("ratio"  ) ) tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_RATIO_LINEAR);
            else if ( found_id ("percent") ) tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_RATIO_PCT   );
            else if ( found_id ("db"     ) ) tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_RATIO_DB    );
            else                             tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)RFP_RATIO_LINEAR);
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

            /* Get tone type and gen type.  If omitted, then assume onetone rf */
            RFP_TONE_TYPE  tone_type_tmp;
            SHORT_GEN_TYPE gen_type_tmp;
            get_tone_and_short_gen_type (&tone_type_tmp, &gen_type_tmp);
            tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)tone_type_tmp);
            tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)gen_type_tmp);

            fp_op_code = tsc_build_fp(opcode,el);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
            return;
            }
        else if(found_id("source"))
            {
            if (found_id("phase"))
                {
                if      (found_id("deg") || found_id("degrees"))  phase_units  = RFP_DEGREE;
                else if (found_id("rad") || found_id("radians"))  phase_units  = RFP_RAD;
                else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"'deg[rees]' or 'rad[ians]'");
                need(K_TO);
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

                gen_type = (SHORT_GEN_TYPE)TYPE_ANY_RF_GEN;
                if (found_id("on"))
                    {
                    if       (found_id("aux"))     gen_type = TYPE_AUX_GEN;
                    else if  (found_id("rf") )     gen_type = TYPE_RF_GEN;
                    else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"'aux' or 'rf'");

                    if (found_id("gen") || found_id("generator"))  ; /* OK */
                    else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"'gen[erator]'");
                    }
                tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)phase_units);
                tsc_fill_and_append_int_el ( &el, ST_WORD, (WORD)gen_type);
                
                fp_op_code = tsc_build_fp(RFP_SET_SRC_PHASE,el);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
                return;
                }
            else if (found(K_TO))
                {
                if(found_id("fast"))
                    {
                    opcode = RFP_SET_SRC_FAST;
                    need_id("range");
                    }
                else if(found_id("standard"))
                    {
                    opcode =RFP_SET_SRC_STD;
                    need_id("range");
                    }
                else if (found_id_bak ("level"))  opcode = RFP_SET_SRC_GEN;
                else
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "fast or standard or level");
                }
            else  p_error(MISSING_TOK, cur_lex_txt(get_tok()),"'phase' or 'to'");
            }

        else if(found (K_MEASURE))
            {
            need (K_TO);
            if     (found_id("scalar"   ))  opcode = RFP_SET_MEAS_SCAL;
            else if(found_id("frequency"))  opcode = RFP_SET_MEAS_FREQ;
            else if(found_id("wbif"     ))
                {
                if      ( found_id("scalar"   ) ) opcode = RFP_SET_MEAS_WBIF;
                else  opcode = RFP_SET_MEAS_WBIF;  /* default */
                }
            else if(found_id("phase"    ))
                {
                need_id ( "noise" );
                opcode = RFP_SET_MEAS_PHASE_NOISE;
                }
            else if(found_id("noise"    ))
                {
                opcode = RFP_SET_MEAS_NOISE;
                if(found_id("figure"))  el_first = fill_int_elist(ST_WORD,RFP_NOISE_FIGURE);
                else
                    {
                    need_id("factor");
                    el_first = fill_int_elist(ST_WORD,RFP_NOISE_FACTOR);
                    }
                /* append dut gain to the list*/
                need_id ("dut");
                need_id ("gain");
                if ( found_id ("ratio") )  flags = RFP_VOLTS;
                else                           flags = RFP_DBM;
                tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);

                /*Put flags (dbm or volts) int E_LIST and append that to the list*/
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));

                /* get frequency and add to list */
                get_freq_el (&el_first, &f1_omitted);
                fp_op_code = tsc_build_fp(opcode,el_first);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
                return;
                }
            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "scalar, or frequency, or noise, or wbif");
            }
        else if(found (K_TO))
            {
            need_id ( "oneport");
            need_id ("vector");
            need_id ("with");
            get_resbw_and_append_el (&el_first, RFP_ONLY_FFT_OR_FVM );
            get_level_el ( &el_first, &flags, &l1_omitted );
            if ( ! l1_omitted ) p_error(GENERIC, "l1 parameter is not permitted here");
            get_freq_el (&el_first, &f1_omitted);
            if ( ! f1_omitted ) p_error(GENERIC, "f1 parameter is not permitted here");
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            fp_op_code = tsc_build_fp(RFP_SET_ONEPORT_VECT,el_first);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code,fp_end);
            return;
            }
        else if(found(O_COMMA))
            {
            fp_save_ports = tsc_build_fp(RFP_SAVE_CHAN_LIST, NULL);
            fp_ports2 = tsc_parse_ch_pin_expr(word_pin_typ, RFP_MAX_PORTS,
                           RFP_PORT_WORD, RFP_PORT_SET, RFP_PORT_LIST_C,
                           RFP_PORT_LIST_V, RFP_PIN, RFP_PIN_LIST_C, RFP_PIN_LIST_V);

            /* The two port groups must be of the same type */
            if ( fp_ports2->opcode != fp_ports->opcode )
                {
                p_error ( GENERIC, "In syntax: 'set rfp <a> and <b> ...', 'a' and 'b' are different data types" );
                }

            need (K_TO);
            need_id ("twoport");
            need_id ("vector");
            need_id ("with");
            get_resbw_and_append_el (&el_first, RFP_ONLY_FFT_OR_FVM);
            get_level_el ( &el_first, &flags, &l1_omitted );
            if ( ! l1_omitted ) p_error(GENERIC, "l1 parameter is not permitted here");
            need_id ("dut");
            need_id ("gain");
            if ( found_id ("ratio") ) tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_VOLTS));
            else                      tsc_append_el(&el_first, fill_int_elist(ST_WORD,RFP_DBM));

            tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);

            get_freq_el (&el_first, &f1_omitted);
            if ( ! f1_omitted ) p_error(GENERIC, "f1 parameter is not permitted here");
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            fp_op_code = tsc_build_fp(RFP_SET_TWOPORT_VECT,el_first);
            fill_ap_vd_wrt(s,6,fp_dev,fp_ports2,fp_save_ports,fp_ports,fp_op_code,fp_end);
            return;
            }
        else if(found_id("ltx_internal_use_only"))
            opcode =RFP_LTX_SET_PATH;
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "'source', 'measure', 'and', or 'to'");
        }

    /* ---------------------------------------------------
       Now figure out what to do with each op_code
       ------------------------------------------------------*/

    switch(opcode)
        {
        /* ------------------------------------------------------------
           op codes for "set rfp <port> source to standard range....
           *
           *  FP order
           *            ------------------opcode----------------
           *             STD            STD_MAX          STD_TT
           *            ----------------------------------------
           *    #1                     max level        max level
           *    #2                     level flag       level flag
           *    #3                                      l2 level
           ---------------------------------------------------------------*/
        case RFP_SET_SRC_STD:
            if(!found(L_EOL))
                {
                if(found_id("max"))
                    {
                    flags        = 0;
                    /*get max level and put in list*/
                    get_level_el (&el_first , &flags, &l1_omitted);

                    /*Add volts/dbm flag to list*/
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
                    /*Since we found max, we change opcode*/
                    opcode     = RFP_SET_SRC_STD_MAX;
                    if(found_id("l2"))
                        {
                        /*Get l2 and add to list*/
                        tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);

                        /*Since we found l2, need to change opcode again*/
                        opcode = RFP_SET_SRC_STD_TT;
                        }
                    /*Add opcode to FP*/
                    fp_op_code     = tsc_build_fp(opcode,el_first   );
                    /* Combine fp's into AP*/
                    fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                    }
                else
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "max");
                }
            else
                {
                /*Standard range selected without Max. Send off opcode only*/
                fp_op_code = tsc_build_fp(opcode,(E_LIST *)NULL);
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                }
            break;

            /*--------------------------------------------------------------
              op codes for "set rfp <port> source to fast range.......
              *
              *  FP order
              *            --------opcode----------------
              *                STD_MAX          STD_TT
              *            ------------------------------
              *    #1          mode             mode
              *    #2          max level        max level
              *    #3          Max lvl flg      max lvl flg
              *    #4          min level        l2  max level
              *    #5          min lvl flg      min level
              *    #6                           min lvl flg
              *    #7                           l2 min level
              *
              ---------------------------------------------------------------*/
        case RFP_SET_SRC_FAST:
            WORD range_mode;
            range_mode = get_range_mode ( RFP_FAST_CW_IQ_ATT );
            if ( RFP_STANDARD_MODE == range_mode )
                {
                p_error ( GENERIC, "Standard mode not allowed in this statement" );
                }
            else el_first = fill_int_elist(ST_WORD,range_mode);

            if ( found_id("max") )
                {
                flags        = 0;
                /* get max level */
                get_level_el (&el_first, &flags, &l1_omitted);

                /*Add flags (dbm or volts) to  list   */
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags) );
                if(found_id("l2"))
                    {
                    if ( l1_omitted ) p_error(GENERIC, "'l1' required with 'l2'");
                    /*add l2 level to list*/
                    tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);

                    /*Since we found l2, need to change opcode*/
                    opcode = RFP_SET_SRC_FAST_TT;
                    }
                need_id("min");
                flags        = 0;
                /* Get min level and add to list*/
                get_level_el (&el_first, &flags, &l1_omitted);
                /*Add min flags to the list*/
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
                if(opcode == RFP_SET_SRC_FAST_TT)
                    {
                    /*Since we found max l2, min l2 is required*/
                    need_id("l2");
                    if ( l1_omitted ) p_error(GENERIC, "'l1' required with 'l2'");
                    /*Get it and attach to back of FP*/
                    tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);
                    }
                }
            else
                {
                /* Tell the driver that there is no max/min specified */
                tsc_append_el(&el_first, fill_flt_elist ( ST_FLOAT, 0.0 ) );
                tsc_append_el(&el_first, fill_int_elist ( ST_WORD, NO_ENTRY ));
                }

            /*Add opcode to FP*/
            fp_op_code = tsc_build_fp(opcode,el_first);
            /* Combine fp's into AP*/
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
            break;

            /*--------------------------------------------------------------
             * op codes for "set rfp <port> source level/dbmlevel to ..........
             *
             *  FP order
             *            --------opcode----------------
             *                  GEN             GEN_TT
             *            ------------------------------
             *    #1          max level        max level
             *    #2          Max lvl flg      max lvl flg
             *    #3          freq             l2 max level
             *    #4                           freq
             *    #5                           f2 flag
             *    #6                           f2 freq
             *
             --------------------------------------------------------------*/
        case RFP_SET_SRC_GEN:
            flags        = 0;
            /* get max level */
            get_level_el (&el_first ,&flags, &l1_omitted);

            /*Add flags (dbm or volts) to list*/
            tsc_append_el(&el_first,fill_int_elist(ST_WORD,flags));
            if(found_id("l2"))
                {
                if ( TRUE == l1_omitted )
                    {
                    p_error( GENERIC, "Can not omit l1 and specify l2" );
                    }
                else  /* We are cool */
                    {
                    /*attach l2 level to FP after Max level*/
                    tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);

                    /*Since we found l2, need to change opcode*/
                    opcode = RFP_SET_SRC_GEN_TT;
                    }
                }
            /*Get freq and add to the list*/
            get_freq_el (&el_first, &f1_omitted);
            if(opcode == RFP_SET_SRC_GEN_TT)
                {
                /*Since we found max l2, freq f2 is required*/
                need_id("f2");
                if ( TRUE == f1_omitted )
                    {
                    p_error( GENERIC, "Can not omit f1 and specify f2" );
                    }
                else  /* We are cool */
                    {
                    if(found_id("offset"))
                        {
                        /*Add F2 flag to list*/
                        tsc_append_el(&el_first,fill_int_elist(ST_WORD,RFP_F2_IS_OFFSET));
                        }
                    else tsc_append_el(&el_first,fill_int_elist(ST_WORD,RFP_F2_IS_FREQ));

                    /*Get F2 freq and attach to list*/
                    tsc_get_and_append_el ( &el_first, double_typ, DEFAULT_TC);
                    }
                }
            /*Add opcode to FP*/
            fp_op_code = tsc_build_fp(opcode,el_first);
            /* Combine FP's into AP */
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
            break;

            /*--------------------------------------------------------------
             *op codes for "set rfp <port> measure to  ..........
             *
             *    order in
             *    func pak    -----------------opcode-------------------------
             *                 WBIF      |    SCAL   |   FREQ   | PHASE NOISE |
             *                -----------|-----------|----------|-------------|
             *      #1        lo/if flg  |  resbw    |  resbw   |  resbw      |
             *      #2        lo/if Freq |  max_lev  |  max_lev |  max_lev    |
             *      #3        max_lev    |  lev_flg  |  lev_flg |  lev_flg    |
             *      #4        lev_flg    |  freq     |  freq    |  freq       |
             *      #5         freq      | mode flg  | mode flg | mode flg    |
             *      #6        mode flg   |           |          |
             *      #7        dBm/volts  |
             --------------------------------------------------------------*/
        case RFP_SET_MEAS_WBIF:
        case RFP_SET_MEAS_SCAL:
        case RFP_SET_MEAS_FREQ:
        case RFP_SET_MEAS_PHASE_NOISE:
            need_id("with");
            if (opcode == RFP_SET_MEAS_SCAL)
                get_resbw_and_append_el (&el_first, RFP_NO_RESBW_LIMITS);
            else if(opcode == RFP_SET_MEAS_FREQ)
                get_resbw_and_append_el (&el_first, RFP_ONLY_FFT_OR_FVM);
            else if(opcode == RFP_SET_MEAS_PHASE_NOISE)
                get_resbw_and_append_el (&el_first, RFP_ONLY_FFT);
            else if(opcode==RFP_SET_MEAS_WBIF     )
                {
                if(found_id("lo"))  el_first = fill_int_elist(ST_WORD,LO_SPEC);
                else
                    {
                    found(K_IF);
                    el_first = fill_int_elist(ST_WORD,IF_SPEC);
                    }
                /*get lo/if freq and append that to the list*/
               tsc_append_el(&el_first, get_elist ( double_typ ));
                }

            need_id("max");
            flags        = 0;
            /* append max level to the list*/
            get_level_el (&el_first, &flags, &l1_omitted);
            /*Put flags (dbm or volts) int E_LIST and append that to the list*/
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            /* get frequency and add to list */
            get_freq_el (&el_first, &f1_omitted);
            if(found(K_MODE))
                {
                need_id("low");
                if ( found_id("dist") || found_id("distortion") )
                    {
                    /* create mode and add to list */
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,MODE_LOW_INTERMOD));
                    }
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'dist' or 'distortion'");
                }
            else
                {
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,MODE_CW));
                }
            /*Add opcode to FP*/
            fp_op_code = tsc_build_fp(opcode,el_first);

            // For wbif, see if they want the max output level back
            if(opcode==RFP_SET_MEAS_WBIF     )
                {
                if (found_id("max"))
                    {
                    FP_LIST *fp_wbif_output      = (FP_LIST *)NULL;
                    fp_wbif_output = get_wbif_output_level (s);
                    fill_ap_vd_wrt(s,5,fp_dev,fp_ports,fp_op_code, fp_wbif_output, fp_end);
                    return;
                    }
                }

            /* Combine FP's into AP */
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
            break;

            /*--------------------------------------------------------------
             *op codes for "set rfp ltx_internal_use_only register  ..........
             *
             *   order in FP
             *
             *     <WORD>  Flag (says if mask present or not)
             *     <LWORD> reg #
             *     <LWORD> addr
             *     <LWORD> mask  (Optional)
             *--------------------------------------------------------------*/

        case RFP_LTX_SET_REG:
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register # */
            need(K_TO);
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register data */
            flags =RFP_MASK_NO;    /* assume no mask*/
            if (found_id("with"))
                {
                need(K_MASK);
                need(K_OF);
                flags =RFP_MASK_YES;
                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC); /* register mask */
                }
            else if (!found(L_EOL))
                {
                p_error(GENERIC, "End of line expected");
                }

            el_first = tsc_fill_int_el(ST_WORD, reg_flag);
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            tsc_append_el(&el_first, el);
            fp_op_code = tsc_build_fp(RFP_LTX_SET_REG, el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            break;


            /*--------------------------------------------------------------
             *op code for "set rfp ltx_internal_use_only generator  ..........
             *
             *   order in FP
             *
             *    <WORD>  Generator number
             *    <FWORD> level
             *    <WORD>  Flag for level (volts or dbm)
             *    <DOUBLE> Freq
             *--------------------------------------------------------------*/

        case RFP_LTX_SET_GEN:
            RF_GEN_TYPE gen_type_tmp;
            gen_type_tmp = get_rf_gen_type ( (RF_GEN_TYPE)NO_ENTRY );
            if ( NO_ENTRY != gen_type ) el_first = fill_int_elist(ST_WORD,(WORD)gen_type_tmp);
            else p_error(MISSING_TOK, cur_lex_txt(get_tok()),"rf1 or rf2 or aux or lo");
            flags =0;
            /* append max level to the list*/
            get_level_el (&el_first ,&flags, &l1_omitted);
            /*Put flags (dbm or volts) int E_LIST and append that to the list*/
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
            /* get frequency and add to list */
            get_freq_el (&el_first, &f1_omitted);

            fp_op_code = tsc_build_fp(RFP_LTX_SET_GEN, el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            break;


            /*--------------------------------------------------------------
             *op code for "set rfp ltx_internal_use_only .....path
             *
             *   order in FP
             *
             *    <WORD>   "0=rf, 1=aux, 2= measure"
             *    <WORD>  Flag: components or path; 0=components 1=path
             *
             *If components option and rf or aux
             *    <WORD> pre path
             *    <WORD> post path
             *
             *If components option and measure
             *    <WORD> port measure path
             *    <WORD> measure module path
             *    <WORD> IF/WBIF path gains
             *    <WORD> Gain inside Control board (only present if IF)
             *
             *If not component option
             *    <LWORD> Path number
             *--------------------------------------------------------------*/

        case RFP_LTX_SET_PATH:
            if     (found_id("rf"))    flags    = RFP_LTX_RF_PATH;
            else if(found_id("aux"))   flags    = RFP_LTX_AUX_PATH;
            else if(found(K_MEASURE))  flags    = RFP_LTX_MEAS_SCAL_PATH;
            else if(found_id("wbif"))
                {
                /* Stop this branching insanity!!! */
                need_id("path");
                need_id("output");
                need(K_TO);
                if      (found_id("digitizer"))  flags = RFP_LTX_WBIF_DIGITIZER_PATH;
                else if (found_id("wbif_port"))  flags = RFP_LTX_WBIF_OUTPUT_PORT_PATH;
                else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "digitizer or wbif_port");
                
                fp_op_code = tsc_build_fp(RFP_LTX_SET_PATH, fill_int_elist(ST_WORD,flags));
                fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
                return;
                }
            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "rf, aux, wbif, or measure");

            need_id("path");
            if(flags==RFP_LTX_MEAS_SCAL_PATH)
                {
                if     (found_id("scalar"))    ;//Leave flag as is
                else if(found_id("incident"))  flags=RFP_LTX_MEAS_INCI_PATH;
                else if(found_id("reflected")) flags=RFP_LTX_MEAS_REFL_PATH;
                else
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                            "scalar or incident or reflected");
                }
            el_first = fill_int_elist(ST_WORD,flags);
            if(found_id("components"))
                {
                need(K_TO);
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,0));/* components*/
                if(flags==RFP_LTX_RF_PATH)/*Get path info for RF path*/
                    {
                    if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PRE_RF_0_DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PRE_RF_NEG_20_DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "thru or atten");

                    if(found_id("gain"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,POST_RF_POS_17_DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,POST_RF_NEG_20_DB));
                    else if(found_id("pa"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,POST_RF_POS_30_DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or atten or pa");
                    }
                else if(flags == RFP_LTX_AUX_PATH)/*Get path info for AUX path*/
                    {
                    if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PRE_AUX_0_DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PRE_AUX_NEG_20_DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "thru or atten");

                    if(found_id("gain"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,POST_AUX_POS_17_DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,POST_AUX_NEG_20_DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or atten ");
                    }
                else if(flags == RFP_LTX_MEAS_SCAL_PATH)/*Get path info for Scalar*/
                    {
                    if(found_id("gain"))/* For port module path*/
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_DIRECT_AMP_POS_26DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_DIRECT_ATT_NEG_26DB));
                    else if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_DIRECT_THRU_NEG_6DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or atten or thru");
                    }
                else if(flags == RFP_LTX_MEAS_INCI_PATH )/*Get path info for Incident*/
                    {
                    if(found_id("gain"))/* For port module path*/
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_INC_ATT_AMP_POS_8DB));
                    else if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_INC_ATT_THRU_NEG_10DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or thru");
                    }

                else if(flags == RFP_LTX_MEAS_REFL_PATH )/*Get path info for Reflected*/
                    {
                    if(found_id("gain"))/* For port module path*/
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_REFL_ATT_AMP_POS_8DB));
                    else if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,PORT_REFL_ATT_THRU_NEG_10DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or thru");
                    }

                if( (flags == RFP_LTX_MEAS_SCAL_PATH) ||
                    (flags == RFP_LTX_MEAS_INCI_PATH) ||
                    (flags == RFP_LTX_MEAS_REFL_PATH) )/*get rest of measure stuff: module path and if amp's*/
                    {
                    if(found_id("gain"))/*For measure module path*/
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,MEAS_AMP_POS_15DB));
                    else if(found_id("atten"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,MEAS_ATT_NEG_23DB));
                    else if(found_id("thru"))
                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,MEAS_THRU_NEG_3DB));
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "gain or atten or thru");

                    if(found(K_IF))
                        {
                        need(K_TO);
                        flags =0x40; /* tell rfp were are doing IF Gain*/
                        if(found_id("lo"));/*do nothing--leave flags as is*/
                        else if(found_id("hi"))
                            flags |= 1;
                        else
                            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                    "hi or lo");
                        if(found_id("lo"));/*same thing-- leave flags alone*/
                        else if(found_id("hi"))
                            flags |= 2;
                        else
                            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                    "hi or lo");

                        tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));
                        if(found_id("x1"))
                            tsc_append_el(&el_first, fill_int_elist(ST_WORD,IF_PGA_MULTIPLY_1));
                        else if(found_id("x2"))
                            tsc_append_el(&el_first, fill_int_elist(ST_WORD,IF_PGA_MULTIPLY_2));
                        else if(found_id("x4"))
                            tsc_append_el(&el_first, fill_int_elist(ST_WORD,IF_PGA_MULTIPLY_4));
                        else if(found_id("x8"))
                            tsc_append_el(&el_first, fill_int_elist(ST_WORD,IF_PGA_MULTIPLY_8));
                        else
                            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                    "x1 or x2 or x4 or x8");
                        }
                    else if(found_id("wbif"))
                        {
                        need(K_TO);
                        flags =0x80; /* tell rfp we are doing WBIF Gain*/
                        if(found_id("lo"));/*do nothing--leave flags as is*/
                        else if(found_id("hi"))
                            flags |= 1;
                        else
                            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                    "hi or lo");
                        }
                    else
                        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                                "if or wbif");
                    }/*if IF or wbif*/
                }/*if components*/
            else if(found(K_TO))
                {
                /* Get the flag for sending a path (1), then get
                 * the full path which is encoded in the word
                 */
                tsc_append_el(&el_first, fill_int_elist(ST_WORD,1));
                tsc_get_and_append_el(&el_first, word_typ, DEFAULT_TC);
                }
            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "components or to");
            fp_op_code = tsc_build_fp(RFP_LTX_SET_PATH, el_first);
            fill_ap_vd_wrt(s,4,fp_dev,fp_ports,fp_op_code, fp_end);
            break;

        case RFP_LTX_SET_FIFO:
            if(found_id("samples"))
                {
                flags|=SAMPLES_FLAG;
                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                }
            if(found_id("divider"))
                {
                flags |= DIVIDER_FLAG;
                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                }
            if(found(K_START))   flags |= START_MEAS_FLAG;

            if(!flags)
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "samples or divider or start");
            tsc_append_el(&el_first, fill_int_elist(ST_WORD,flags));

            if((flags & SAMPLES_FLAG)||(flags&DIVIDER_FLAG))
                {
                tsc_append_el(&el_first, el);
                }
            fp_op_code = tsc_build_fp(RFP_LTX_SET_FIFO, el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            break;

        case RFP_LTX_ONLY_SET_RESBW:
            need_id ( "resbw" );
            need    ( K_TO );
            get_resbw_and_append_el ( &el_first, RFP_NO_RESBW_LIMITS);
            fp_op_code = tsc_build_fp(opcode, el_first);
            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            break;

        case RFP_LTX_MOD_TYPE:
            if(found_id("type"))
                {
                RFP_MODULATION_TYPES mod_type;
                need (K_TO);
                // opcode = RFP_LTX_MOD_TYPE;
                if (found_id("off"))
                    {
                    mod_type = MOD_OFF;
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,mod_type));
                    }
                else if(found_id("am_internal"))
                    {
                    mod_type = AM_INTERNAL;
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,mod_type));
                    //tsc_fill_and_append_int_el(&el_first, ST_WORD, (WORD)mod_type);
                    need_id("depth");
                    tsc_get_and_append_el(&el_first, float_typ, DEFAULT_TC);
                    need_id("af_freq");
                    tsc_get_and_append_el(&el_first, double_typ, DEFAULT_TC);
                    }
                else if (found_id("am_external"))
                    {
                    mod_type = AM_EXTERNAL;
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,mod_type));
                    need_id("depth");
                    tsc_get_and_append_el ( &el_first, float_typ, DEFAULT_TC);
                    }
                else if (found_id("pulse_mod"))
                    {
                    mod_type = PULSE_MOD;
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,mod_type));
                    }
                else if(found_id("iq_mod"))
                    {
                    mod_type = IQ_MOD;
                    tsc_append_el(&el_first, fill_int_elist(ST_WORD,mod_type));
                    }
                else
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()), "off, am_internal, am_external, iq_mod or pulse_mod");

                fp_op_code = tsc_build_fp(opcode, el_first);
                }
            else if (found_id("control"))
                {
                need_id ("power");
                need_id ("ramp");

                if ((RF_GEN_TYPE)gen_type == AUX_GEN)
                    p_error ( GENERIC, "The aux gen is not supported in power mode" );

                opcode = RFP_LTX_MOD_POWER_INPUT;
                RFP_MODULATION_POWER_INPUTS power_input;

                if (found_id("off"))
                    power_input = POWER_OFF;
                else if (found_id("dac"))
                    power_input = POWER_DAC;
                else if (found_id("chan_1"))
                    power_input = POWER_CHAN_1;
                else if (found_id("chan_2"))
                    {
                    power_input = POWER_CHAN_2;
                    if ((RF_GEN_TYPE)gen_type == RF_GEN_1)
                        p_error ( GENERIC, "The RF_GEN_1 can't be connected to POWER_CHAN_2" );
                    }
                else
                    p_error(MISSING_TOK, cur_lex_txt(get_tok()), "off, dac, chan_1 or chan_2");

                tsc_append_el(&el_first, fill_int_elist(ST_WORD,power_input));
                fp_op_code = tsc_build_fp(opcode, el_first);
                }


            else
                p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                        "type or control");


            fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
            break;

        default:
            p_error(GENERIC, "set rfp not done");
            ;
            break;
        }/*switch*/
    }


/*-h- EXPORT VOID rfp_store_stmts (STMT *s) ....................................
 *
 *  SYNTAX:
 *
 *SYN:USR: store rfp state <wexpr>
 *SYN:USR:
 *
 *..............................................................................
 */

EXPORT VOID rfp_store_stmts(STMT *s)
    {
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *el_prep    = (E_LIST *) NULL;
    WORD     opcode = 0;
    LWORD    flags = 0;

    if (found_id ("state"))
        {
        opcode = RFP_STORE_STATE;
        el = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, 0);    /* system stored state compatibility */
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
        }
    else  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "state");
    }


/*-h-   VOID rfp_talk_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "talk..." test statement and returns it                       :
 *                                                                             :
 *SYN:LTX: talk to rfp gpib <wexpr> adr <wexpr> with <strexpr> [end]
 *SYN:LTX: 
 *.............................................................................:
*/
VOID rfp_talk_stmts (STMT    *s)
    {
    FP_LIST     *fp;
    E_LIST      *el_gpib;
    E_LIST      *el_adr;
    E_LIST      *el_flag;
    E_LIST      *el_str;
    E_LIST      *el_end;

    need (K_GPIB);
    el_gpib        = get_elist (word_typ); /* Get which GPIB channel */

    need_id ("adr");
    el_adr = get_elist (word_typ);

    el_gpib->next = el_adr;

    need_id ("with");
    el_str = get_elist (string_typ);

    if (el_str->expr->e_type != L_SCON)
        {
        el_flag             = fill_int_elist (ST_WORD, YES);
        el_str->flags    = VD_DATA;
        }
    else el_flag = fill_int_elist (ST_WORD, NO);

    el_adr->next  = el_flag;
    el_flag->next = el_str;

    if (found (K_END)) el_end = fill_int_elist (ST_WORD, YES);
    else               el_end = fill_int_elist (ST_WORD, NO);

    el_str->next = el_end;

    fp       = fill_fp (RFP_GP_TALK, el_gpib);
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }


/*-h- EXPORT VOID rfp_wait_stmts (STMT *s)
 *
 *SYN:USR: wait for rfp to settle [timeout of <fexpr> [status into <boolvar>] ]
 *SYN:USR:
 */
EXPORT VOID rfp_wait_stmts (STMT *s)
    {
    E_LIST   *el      = (E_LIST *)NULL;
    E_LIST   *el_time = (E_LIST *)NULL;
    LVAL     lv;
    WORD     flags = 0;
    FP_LIST  *fp_op_code = (FP_LIST *)NULL;
    STMT    *next = (STMT *)NULL;
    FP_LIST *fp_nop       = (FP_LIST *)NULL;
    FP_LIST *fp_device    = (FP_LIST *)NULL;

    need (K_TO);
    need_id ( "settle" );
    if ( found_id ( "timeout" ) )
        {
        flags |= FL_TIMEOUT_SPECIFIED;
        need ( K_OF );
        tsc_get_and_append_el(&el_time, float_typ, DEFAULT_TC);
        if ( found_id ( "status" ) )
            {
            flags |= FL_RETURN_STATUS;
            need_id ( "into" );
            get_lval (&bool_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }
        }

    if ( ! ( flags & FL_RETURN_STATUS ) )
        {
        /* Send a no op after the wait so the statement will not
         * advance until the wait is expired.  We do not have to worry
         * about this if we are returning status.
         */
        // Find the last link in the statement
        next = tsc_build_and_append_new_stmt ( s, TM_RFP );

        // Now pack in a new action packet. We need a new function packet
        // for the device because the linked list gets confused with fp_device.
        fp_device  = fill_fp (TM_RFP, (E_LIST *)NULL);
        fp_nop     = tsc_build_fp( RFP_NO_OP, (E_LIST *)NULL);
        fill_ap_vd_wrt(next, 3, fp_device,fp_nop, fp_end);
        }

    tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, (WORD)flags);
    if ( NULL != el_time) tsc_append_el(&el, el_time );
    fp_op_code = tsc_build_fp(RFP_WAIT, el);
    fill_ap_vd_wrt(s,3,fp_dev,fp_op_code, fp_end);
    }

/*-h- EXPORT VOID rfp_write_stmts (STMT *s) .................................
 *
 *  SYNTAX:
 *
 *SYN:LTX: write rfp ltx_internal_use_only [ | source onetone   | ] calfactors
 *SYN:LTX:                                   | source twotone   |
 *SYN:LTX:                                   | measure rfpath   |
 *SYN:LTX:                                   | measure ifpath   |
 *SYN:LTX:                                   | noise figure     |
 *SYN:LTX:                                   | gain bandwidth   |
 *SYN:LTX:                                   | gen mode level   |
 *SYN:LTX:                                   | oneport          |
 *SYN:LTX:                                   | twoport8         |
 *SYN:LTX:                                   | twoport12        |
 *SYN:LTX:                                   | twoport16        |
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX:
 *..............................................................................
 */

EXPORT VOID rfp_write_stmts    (    STMT *s    )
    {
    E_LIST      *el = NULL;
    RFP_CALFACTOR_TAB caltab = RFP_ALL_CALFACTORS;
    need_id ("ltx_internal_use_only");

    caltab = get_ltx_only_caltab();
    tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, caltab);

    if (!found_id ("calfactors"))
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "calfactors");
        }

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RFP_WRITE_CAL, el), fp_end);
    }



