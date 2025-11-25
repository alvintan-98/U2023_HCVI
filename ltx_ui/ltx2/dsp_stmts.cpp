/*******************************************************************************
 *  dsp_stmts.c - Parser for LTX2 DSP Pin test statements. 
 *
 *      Copyright 1988, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.  
 *  94-Jan-28   RTP     Added set dp vms20 formatter register ...
 *  08-16-94    Ken     Fixed problem with uninitialized local variable
 *  16-May-94	bsa	Changed some NULLs to be zero since we were referencing
 *			zero value (integers) and not pointer values.  Also,
 *			I put in some casts for (TEXT) to make the gnu compiler
 *			stop complaining.
 *  94-Feb-10   Leo     Removed include of patrn.h
 *  94-Jan-28   RTP     Changed error message in clear fail flags from fail to flags
 *  93-Dec-16   RTP     SPR 4837 changed reset dp vms20 function indices to work with sets
 *                      added error message for connect dp vms20 source offset EOL
 *  93-Nov-17   RTP     SPR 4722 'fail' option missing from clear options
 *  93-Aug-28   RTP     SPR 4369 SPR 4370 fixed bugs in clear dp vms20 jitter control through adr
 *  93-Jun-24   RTP     removed unused argument vms_type from read_vms_gain_ofst_rng_dly call
 *  93-Jun-07   RTP     COS added loading processor blocks for vms20 and vms8
 *  93-Jun-07   RTP     Added vmshr support from 4.4.1
 *  93-Jun-04   RTP     Change bif call which gets input block address to pass the vms type
 *  93-Apr-02   JHP     Changed the 'read dp vms20 processor results' to support
 *                      the new pattern versions of dsp functions and blocks.
 *                      Also increased the amount of error checking in the stmt
#include <util/ltx_trans_path.h>
 *  93-Mar-24   RTP     remove #include "include/dp_dsp_ldm_offsets.blt.h"
 *  93-Mar-03   RTP     SPR # 3736 'connect to fail lines' doesn't work with lists or variables
 *  93-Feb-09   RTP     Added vmshr statements
 *                      Moved vms8 vms20 common syntax into dsp_subs.c
 *  92-Nov-6    RTP     COS Added 'set dp vms20 head hr register <word> to <lword>'
 *  92-Nov-3    RTP     SPR 3389 Added 'for <lword> points' to read attenuation spectrum
 *  92-Oct-13   RTP     Added DP_VMS_SRC_ST_CMODE_CA & DP_VMS_MEA_ST_CMODE_CA if nocal spr 3316 v35
 *  92-Oct-05   RTP     Changed p_ufactor() to get the address of the DSP input not output block SPR # 3102 v35
 *  92-Sep-17   RTP     Changed gain to attenuation spectrum
 *  92-Aug-10   RTP     Change default vms20 cal back to on
 *  92-Aug-06   RTP     Temporarally default vms20 cal to off
 *  92-Aug-04   RTP     Change 'load dp vms20 data <float_array> using max <float>'
 *                      to be the only instruction which requires recompile
 *  92-Aug-04   RTP     Fix bug in 'load dp vms20 data <float_array> using max <float>'
 *  92-Aug-04   RTP     Change 'load dp vms20 data <float_array>' to require using max <float>
 *  92-Jul-09   RTP     Changed 'read dp vms20 cal adc into' and
 *                      'measure dp vms20 rms converter into' int_typ to integer_typ to
 *                      allow only integers and not words
 *  92-Jul-09   RTP     Changed 'set dp vms20 to uncal common mode' int_typ to long_typ
 *                      to allow only integers or lwords and not words
 *  92-Jul-07   RTP     Changed 'read dp vms20 meas/src delay <filter>' to 'meas/src [for state]'
 *  92-Jul-06   RTP     Changed 'expected' message for connect dp vms20 to fail ...
 *  92-Jun-18   RTP     Changed 'expected' message for read dp vms20 ... for state
 *  92-Jun-18   RTP     Changed 'expected' message for load dp vms20 n ... , read dp vms20 measure gain for state 1
 *  92-Jun-17   RTP     Changed 'expected' message for read dp vms20 n measure ...
 *  92-May-06   JEC     Added syntax, read dp vms20 <> processor error status...
 *  92-Apr-27   RTP     Add 'for' to expected syntax for read s/m spectrum
 *  92-Apr-22   RTP     Allow 'frequency' or 'freq', 'clock' or 'clk'
 *  92-Apr-08   RTP     Allow lwords for reading and writing dynamic memory
 *  92-Apr-02   RTP     Fixed bugs in ste source to, set measure to, disconnect sync[7,8,9]
 *  92-Mar-17   RTP     Removed references to the obsolete load/store state syntax
 *  92-Jan-10   JHP     Changed dsp_read_stmts() to make sure it really has
 *                      an L_IDENT in the else clause (after if (found_id()))
 *  92-Feb-27   RTP     Changed load dp vms20 <chan_word> cal factors from filename>
 *                      to allow chan_word to be a variable
 *  92-Feb-10   RTP     Changed nocal operation
 *  92-Jan-16   JEC     In dsp_conn_stmts, fixed bugs in VMS20 fail/sync, improved
 *                      documentation.
 *  92-Jan-15   RTP     Added rev 4.4 spectrum statements
 *                      Modified set source to & measure to to call internal cals
 *                      Elimincate cadence calling cadence calls for set statements
 *  92-Jan-06	wendy	ANSI Task Force, changed DSP_DATA to DP_DSP_DATA since it
 *                      had been changed in the header dp_ap_const.h
 *  91-Nov-05	judd	ANSI Task Force
 *  91-May-16   RTP     Changed cadence calling cadence to convert vd_lists to sets
 *  91-May-16   RTP     Unchanged syntax read vms20 <> measure memory to allow all
 *                      types of ch_expr, must be a runtime error
 *  91-May-10   RTP     Canged list_vd to set via bifs
 *  91-May-04   RTP     Added p_error to set dp head register
 *  01-May-91   lynn    Changed syntax read vms20 <> measure memory to only permit 
 *                      word type ch_expr 
 *  91-Apr-24   RTP     Added cadence calling cadence for reading vms20 as volts
 *  24-Apr-91   Ken     Fixed minor bugs
 *  91-Apr-19   RTP     Added reset dp vms20 <> function indices
 *  91-Apr-18   RTP     Added read dp vms20 <> processor results from ...
 *                      [block<blk_name>[as<fct_name>]/<fct_name>] into ...
 *  91-Apr-11   lynn    Added syntax for read vms20 fail flags & fail lines
 *  91-Apr-05   lynn    Fixed connect dp vms20 measure to source/dut problem
 *  91-Apr-02   RTP     Added TM_TEMP_DP_VMS20_CAL and TM_SET_DP_VMS20_MODE
 *                      separate but equal dispatch routines for vms8 and vms20
 *  91-Mar-14   RTP     Added cadence calling cadence for calibration.
 *                      Added set dp vms20 <> mode to <mode>
 *  91-Feb-22   Lynn    Added connect dp vms20 sync line commands
 *  91-Feb-20   RTP     Added dsp_gate_stmts
 *  91-Feb-13   RTP     Eliminated max, default is 16
 *  91-Feb-13   RTP     Added clear dp vms20 <chan_id> fail flag[s]
 *  91-Feb-12   RTP     Made max 1/16/512 from reads and loads optional, default is 16
 *  91-Feb-11   RTP     Added "reset dp vms20 <ch_expr> array indices"
 *  91-Feb-07   RTP     Added "connect dp vms20 <ch_expr> to spg <word>"
 *  91-Feb-07   RTP     Added "load dp vms20 <ch_expr> with nominal cal factors"
 *  91-Feb-04   RTP     Changed connect/disconnect/measure rms to be converter
 *  11-Feb-91   EYM     Modified for ansi c and c++
 *  24-Jan-91   Ken     Changed call in 'execute dp vms20...' to reflact compiler changes
 *  23-Jan-91   Ken     Changed references to dsp_val because its now a pointer
 *  91-Jan-04   RTP     Changed load dp vms20 processor <array> to be the same size as
 *                      with 'for <n points>'
 *  24-Oct-90   Ken     Added read fails to "Read dp vms20 processor results from..."
 *  22-Oct-90   Ken     Added statement: Read dp vms20 processor results from...
 *  14-Sep-90   yur     Added statements:
 *
 *                      "set dp vms20 <ch_expr> head register <word1> to <word2>
 *                                                       [ with mask <word3> ]"
 *                      "set dp vms20 <ch_expr> source to uncal common mode <integer>"
 *                      "set dp vms20 <ch_expr> measure to uncal common mode <integer>" 
 *                      "read dp vms20 <ch_expr> cal adc into <integer>" 
 *  12-Dec-89   ALEX    Changed value passed to driver in case of "max 1" in
 *                      routine "dsp_load_stmts()".
 *  06-Dec-89   ALEX    Added a WORD data (= DP_VMS20_BD) in the beggining of
 *                      the second function packet for statement 3 in "dsp_load
 *                      _stmts()", replaced DP_DSP_BD with DP_VMS20_BD, and
 *                      added code in "dsp_read_stmts()" for statement 7.
 *  01-Nov-89   ALEX    Added "include/tm_data_types.h" and changed code in
 *                      "dsp_load_stmts()" for "load dp vms20 processor ..."
 *  27-Oct-89   Ken     Added syntax for "load dp vms20 processor data ..."
 *  11-Oct-89   ALEX    Added syntax for CAL in "dsp_conn_stmts()", added
 *                      "dsp_meas_stmts(s)" and included
 *                      "include/dp_ap_dsp_const.h".
 *  10-Oct-89   ALEX    Added Function Packet "fp_cal" for statements "set dp
 *                      vms20 <chan_id> source/measure to..." in dsp_set_stmts()
 *  05-Oct-89   ALEX    Added syntax 'clear dp ipg <ch_expr> serial match [line
 *                      <wexpr>/<set>/<list>] [page <wexpr>]' in dsp_clr_stmts().
 *  30-Aug-89   ALEX    Added "[not] load jitter address" in "set dp vms20 ..."
 *                      statement in "dsp_set_stmts()" routine.
 *  12-Jul-89   SMH     Changed the set dp vms20 ... jitter control function to pass
 *                      different constants.
 *  29-Jun-89   ALEX    Added the extra checks in routine dsp_set_stmts() :
 *                      "(src & DSP_SRC_MCMMB)" in the cases of "balanced", 
 *                      "single", "filter", gaussian" and "impedence" and 
 *                      "(src & DSP_SRC_BSEFGI)" in the cases of "max", "common" 
 *                      and "mix", since these form two distinct groups.
 *  03-May-89   JTM     Added dp_pattern.h to list of include files
 *  17-Apr-89   DAW     Added 'clock only' option to ipg connect stmt.
 *                      Added dsp_clr_stmts () and dsp_prescale_stmts ().
 *  13-Apr-89   DAW     Added dsp_dcon_stmts ().
 *  20-Mar-89   DAW     Deleted 'connect for analog loopback' syntax.
 *  17-Mar-89   DAW     Added 'execute vms20 microcode' syntax.
 *  17-Mar-89   DAW     Added 'set vms20 microcode' syntax.
 *  15-Mar-89   DAW     Changed dsp to vms20, sythesizer to source, and
 *                      digitizer to measure wherever appropriate.
 *  08-Mar-89   DAW     Added dsp_set_stmts ().
 *  02-Mar-89   DAW     Added waveform and jitter load and read syntax.
 *  04-Jan-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                      flags.
 *  07-Sep-88   DAW     Passed arrays in dsp_load_stmts as VD_DATA.
 *  01-Sep-88   DAW     Added dsp_load_stmts ().
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  23-Aug-88   DAW     Created file.
 *******************************************************************************
 */ 
 
#include <stdio.h>
#include <string.h>
#include <setjmp.h>

#include "include/dsp_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/dp_pattern.h"
#include "include/ltx2_error.h"
#include "include/util.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/dp_asm.h"
#include "include/cmds.h"
#include "include/tc_cmds.h"
#include "include/dp_fcttab.h"
#include "include/dp_ckytab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_dsp_const.h"
#include "include/dp_subs.h"
#include "include/dp_form_subs.h"
#include "include/dp_dsp_registers.h"
#include "include/tsc_subs.h"
#include "include/environment.h"
#include "include/ltx2_debug.h"

#include "include/subs.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/dsp_subs.h"
#include "include/t_stmts_util.h"
#include "include/vms8_stmts.h"
#include "include/dp.h"
#include "include/vms_pwrup_structs.h"

/*******************************************************************************/

/*-h- VOID dsp_clr_stmts (s) ...................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "CLEAR DP VMS20"
 *
 *  SYNTAX:
 *  1.  "clear dp vms20 <ch_expr> source [measure] 
 *  2.  "clear dp vms20 <ch_expr> measure [source]
 *  3.  "clear dp vms20 <ch_expr> (waveform)/(jitter) source control
 *       [from (adr)/(address) <wexpr> (through (adr)/(address) <wexpr>)/
 *                                     (for <lexpr> points)]"
 *  4.  "clear dp vms20 <ch_expr> fail flag[s]
 *
 *  REVISION HISTORY:
 *
 *  91-Feb-13   RTP     Added clear dp vms8 <ch_expr> fail flags
 *  13-Oct-89   ALEX    Moved call to "ipg_clear_stmts(s)" in new routine
 *                      "dp_clear_stmts(s)" in file 'dp_stmts.c. The latter
 *                      serves as branching place for all DP devices.
 *  05-Oct-89   ALEX    Added syntax 'clear dp ipg <ch_expr> serial match
 *                      [line <wexpr>/<set>/<list>] [page <wexpr>]'
 *..............................................................................
 */
VOID dsp_clr_stmts (STMT *s)
    {

    E_LIST  *el_adr;
    E_LIST  *el_clr;
    E_LIST  *el_tmp;
    FP_LIST *fp_chan;
    FP_LIST *fp_clr;

    
    
    fp_chan = dp_parse_chan (DP_VMS20_BD);
    
    /*
     *  CLEAR DP:   vms20 <ch_expr> fail flag[s]
     */

    if (found_id ("fail"))
        {
        if ((found_id ("flag")) || (found_id ("flags")))
            {
            fp_clr = tsc_build_fp (DP_DSP_CLEAR_FAILS, (E_LIST *)NULL);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'flag' or 'flags'");
        return;
        }

    /*
     *  CLEAR DP:   vms20 <ch_expr> source [measure]
     */
    
    else if (found_id ("source"))
        {
        if (found (K_AND))
            {
            need (K_MEASURE);
            el_clr = tsc_fill_int_el ( ST_WORD, 3);
            }
        else
            el_clr = tsc_fill_int_el ( ST_WORD, 1);
        fp_clr = tsc_build_fp (DP_VMS20_CLEAR_SM, el_clr);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);
        return;
        }

    /*
     *  CLEAR DP:   vms20 <ch_expr> measure [source]
     */

    else if (found (K_MEASURE))
        {
        if (found (K_AND))
            {
            need_id ("source");
            el_clr = tsc_fill_int_el ( ST_WORD, 3);
            }
        else
            el_clr = tsc_fill_int_el ( ST_WORD, 2);
        fp_clr = tsc_build_fp (DP_VMS20_CLEAR_SM, el_clr);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);
        return;
        }
                           
    /*
     *  CLEAR DP:   vms20 <ch_expr> waveform/jitter source control ... ;
     */

    else if (found_id ("waveform"))
        el_clr = tsc_fill_int_el (ST_WORD, DP_DSP_WAVEFORM);

    else if (found_id ("jitter"))
        el_clr = tsc_fill_int_el (ST_WORD, DP_DSP_JITTER);

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'fail', 'jitter', 'measure', 'source', or 'waveform'");
                           
    need_id ("source");
    need_id ("control");
    need_id ("from");

    /*
     *  CLEAR ... CONTROL:  from adr/address <wexpr> through/for ... ;
     */

    if ((found_id ("adr") || found_id ("address")))
        ;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'adr' or 'address'");

    el_adr = tsc_get_el (word_typ, DEFAULT_TC);

        /*
         *  CLEAR ... <WEXPR>:   | through adr/address <lexpr> |] ;
         *                       | for <lexpr> points          |
         */

    if (found_id ("through"))
        {
        tsc_fill_and_append_int_el (&el_clr, ST_WORD, DSP_TO_ADDRESS);
        tsc_append_el (&el_clr, el_adr);
        tsc_fill_and_append_int_el (&el_clr, ST_WORD, 0);

        el_tmp = dsp_eval_adr ();

        tsc_append_el (&el_clr, el_tmp);
        }
    
    else if (found (K_FOR))
        {
        tsc_fill_and_append_int_el (&el_clr, ST_WORD, DSP_FOR_N_POINTS);
        tsc_append_el (&el_clr, el_adr);

        tsc_get_and_append_el (&el_clr, long_typ, DEFAULT_TC);
    
        need_id ("points");
        }
    
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'for' or 'through'");

    fp_clr = tsc_build_fp (DP_DSP_CLR_CNTRL, el_clr);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);
    return;
    }

/*-h-   VOID dsp_conn_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "CONNECT DP VMS20"
 *
 *  SYNTAX:
 *  1.  "connect dp vms20 <ch_expr> to ipg <wexpr> [clock only]"
 *  1.5 "connect dp vms20 <ch_expr> to spg <word>"
 *  2.  "connect dp vms20 <ch_expr> source"
 *  3.  "connect dp vms20 <ch_expr> measure [to dut/source]"
 *  4.  "connect dp vms20 <ch_expr> rms converter to source +/-"
 *  5.  "connect dp vms20 <ch_expr> offset ref[erence] to (head_ret)/(dz)"
 *  6.  "connect dp vms20 <ch_expr> (measure clock)/(source clock) to sync7"
 *  7.  "connect dp vms20 <ch_expr> measure complete to sync8"                  
 *  8.  "connect dp vms20 <ch_expr> source end segment to sync9"
 *  9.  "connect dp vms20 <ch_expr> to fail line(s) <wexpr>/<set>"
 *
 *  REVISION HISTORY:
 *  93-Mar-03   RTP     fixed syntax (9) above
 *  11-Mar-91   lynn    added syntax (9) above
 *  22-Feb-91   lynn    added syntax (6), (7) and (8) above
 *  11-Oct-89   ALEX    Added syntax (4) and (5) above
 *..............................................................................
 */
VOID dsp_conn_stmts (STMT *s)
    { 

    E_LIST  *el_fail;
    E_LIST  *el_conn;
    FP_LIST *fp_chan;
    FP_LIST *fp_conn;

    WORD    no_cal_flg;

    el_conn = el_fail = (E_LIST *)NULL;
    fp_conn = fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS20_BD);

    /*
     *  CONNECT VMS20 <CH_EXPR>:   to ipg <wexpr> [clock only] ;
     */

    if (found (K_TO))
        {
        if (found_id ("ipg"))
            {
            el_conn = tsc_get_el (word_typ, DEFAULT_TC);

                fp_conn = tsc_build_fp (DP_DSP_CONN_IPG, el_conn);

            if (found (K_CLOCK) || found_id("clk"))
                {
                need_id ("only");
            
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, DSP_CON_CLOCK_ONLY);
                }

            else if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'clock' or 'end of line'");
            else
                tsc_fill_and_append_int_el (&el_conn, ST_WORD, 0);
            }

    /*
     *  CONNECT DP VMS20 <CH_EXPR>:  to fail line(s) <wexpr>/<set>/<list> ;
     */

        else if (found_id ("fail") || found_id ("failure")) 
            {
            vms_conn_fail_lines ( s, fp_chan, (VMS20_FMTR_BIT) | VMS_CONN_BIT );
            return;
            }

    /*
     *  CONNECT DP VMS20 <CH_EXPR> to spg <word> ; (Statement 1.5 )
     */

        else if (found_id ("spg"))
            {
            el_conn = tsc_get_el (word_typ, DEFAULT_TC);
            fp_conn = tsc_build_fp (DP_VMS20_CONN_SPG, el_conn);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'ipg' or 'spg'");

        }

    /*
     *  CONNECT VMS20 <CH_EXPR>:    source ;
     */

    else if (found_id ("source"))
        {

    /*
     *  CONNECT VMS20 <CH_EXPR> source offset reference to <head_ret/dz/measure->;
     */

        if (found_id ("offset"))
            {
            if (found_id ("ref") || found_id ("reference"))
                {
                need ( K_TO );

                if (found_id ("nocal"))
                    no_cal_flg = 0x8000;
                else  if (found_id ("forcecal"))
                    no_cal_flg = 0;
                else
                    no_cal_flg = 0;

                if ( found_id ( "head_ret" ) )
                    el_conn = tsc_fill_int_el (ST_WORD, (OFFSET_REF_HRET | no_cal_flg));
                else if ( found_id ( "dz" ) ) 
                    el_conn = tsc_fill_int_el (ST_WORD, (OFFSET_REF_DZ | no_cal_flg));
                else if ( found ( K_MEASURE ) )
                    {
                    need ( O_MINUS );
                    el_conn = tsc_fill_int_el (ST_WORD, (OFFSET_REF_MEA_M | no_cal_flg));
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'head_ret', 'dz', or 'measure-'");
                fp_conn = tsc_build_fp (DP_VMS_OFFSET_REF_CON, el_conn);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'ref' or 'reference'");
            }
    /*
     *  CONNECT VMS20 <CH_EXPR>:    ... /(source clock) to sync7;
     */ 

        else if (found (K_CLOCK) || found_id("clk"))
            {
            need (K_TO);

            if (found_id ("sync7")) 
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS20_SYNC7_MD | VMS20_SYNC7_MSK);
                fp_conn = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_conn);  
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync7'");
            }

    /*
     *  CONNECT VMS20 <CH_EXPR>:    source end segment to sync9;
     */

        else if (found (K_END))
            {             
            if (need_id ("segment"))
                {
                need (K_TO);

                if (found_id ("sync9"))
                    {
                    el_conn = tsc_fill_int_el (ST_WORD, DP_VMS20_SYNC9 | VMS20_SYNC9_MSK);
                    fp_conn = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_conn);
                    }
                else 
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'sync9'"); 
                }
             else 
                 p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'segment'");
           }
        else if (found (L_EOL))
            fp_conn = tsc_build_fp (DP_DSP_CONN_SRC, (E_LIST *)NULL);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                       "'offset', 'clock', 'clk', 'end', or 'end of line'");
        }

    /*
     *  CONNECT VMS20 <CH_EXPR>:    measure [to dut/source] ;
     */

    else if (found (K_MEASURE))
        {
        if (found (K_TO))
            {
            if (found_id ("dut"))
                el_conn = tsc_fill_int_el (ST_WORD, DSP_CONNECT_TO_DUT);
            else if (found_id ("source"))
                el_conn = tsc_fill_int_el (ST_WORD, DSP_CONNECT_TO_SRC);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'dut' or 'source'");

            fp_conn = tsc_build_fp (DP_DSP_CONN_MEAS, el_conn); 
            }


    /*
     *  CONNECT VMS20 <CH_EXPR>:    (measure clock)/ ... to sync7;
     */ 

       else if (found (K_CLOCK) || found_id("clk"))
            {
            need (K_TO);

            if (found_id ("sync7"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS20_SYNC7_MC | VMS20_SYNC7_MSK);
                fp_conn = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_conn);
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync7'");
            }
    /*
     *  CONNECT VMS20 <CH_EXPR>:    measure complete to sync8;
     */ 

       else if (found_id ("complete"))
            {
            need (K_TO);

            if (found_id ("sync8"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS20_SYNC8 | VMS20_SYNC8_MSK);
                fp_conn = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_conn);
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync8'");
            }
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'clock', 'clk', 'to', 'complete', or 'end of line'");

        else
            {
            el_conn = tsc_fill_int_el (ST_WORD, DSP_CONNECT_TO_DUT);
            fp_conn = tsc_build_fp (DP_DSP_CONN_MEAS, el_conn);
            }
        }
    /*
     *  CONNECT VMS20 <CH_EXPR>:    rms converter to source +/- ;
     */

    else if (found_id ("rms"))
        {
        need_id ("converter");
        need (K_TO);
        need_id ("source");

        if (found (O_PLUS))
            el_conn = tsc_fill_int_el (ST_WORD, DP_VMS_RMS_SRC_PL);
        else if (found (O_MINUS))
            el_conn = tsc_fill_int_el (ST_WORD, DP_VMS_RMS_SRC_MI);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'+' or '-'");

        fp_conn = tsc_build_fp (DP_DSP_RMS_CONNECT, el_conn);
        }

    /*
     *  CONNECT VMS20 <CH_EXPR>:    offset ref[erence] to (head_ret)/(dz);
     */

    else if (found_id ("offset"))
        {
        if (found_id ("ref") || found_id ("reference"))
            {
            need (K_TO);

            if (found_id ("head_ret"))
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS_REF_HEAD_RET);
            else if (found_id ("dz"))
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS_REF_DZ);
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'head_ret' or 'dz'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'ref' or 'reference'");

        fp_conn = tsc_build_fp (DP_DSP_OFFSET_REF_CON, el_conn);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'to', 'source', 'measure', 'rms', or 'offset'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_conn, fp_end);
    return;
    }

/*-h-   VOID dsp_dcon_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "DISCONNECT DP VMS20"
 *
 *  SYNTAX:
 *  1.  "disconnect dp vms20 <ch_expr> source"
 *  2.  "disconnect dp vms20 <ch_expr> measure"
 *  3.  "disconnect dp vms20 <ch_expr> rms converter"
 *  4.  "disconnect dp vms20 <ch_expr> from sync"
 *  5.  "disconnect dp vms20 <ch_expr> from fail lines(s) <word>/<set>"
 *
 *  REVISION HISTORY:
 *  93-Mar-03   RTP     fixed syntax (5) above
 *  22-Feb-91   lynn    added syntax (4) above
 *  12-Oct-89   ALEX    Added syntax (3) above
 *
 *..............................................................................
 */
VOID dsp_dcon_stmts (STMT    *s)
    { 

    E_LIST  *el_dcon;
    FP_LIST *fp_dcon;
    FP_LIST *fp_chan;

    WORD    count;
    TEXT   *err_msg;
    WORD    sync_dconn;
    TEXT    txt_buf[MAX_ERR_SIZE];

    fp_chan = dp_parse_chan (DP_VMS20_BD);

    /*
     *  DISCONNECT DP VMS20 <CH_EXPR>:     source ;
     */

    if (found_id ("source"))
        fp_dcon = tsc_build_fp (DP_DSP_DCONN_SRC, (E_LIST *)NULL);

    /*
     *  DISCONNECT DP VMS20 <CH_EXPR>:     measure ;
     */

    else if (found (K_MEASURE))
        fp_dcon = tsc_build_fp (DP_DSP_DCONN_MEAS, (E_LIST *)NULL);

    /*
     *  DISCONNECT DP VMS20 <CH_EXPR>:     rms converter ;
     */

    else if (found_id ("rms"))
        {
        need_id ("converter");
        fp_dcon = tsc_build_fp (DP_DSP_RMS_DISCONNECT, (E_LIST *)NULL);
        }

    else if (found_id ("from"))
        {
     /*
     *  DISCONNECT DP VMS20 <CH_EXPR>:  from fail line(s) <wexpr>/<set> ;
     */

        if (found_id ("fail") || found_id ("failure")) 
            {
            vms_conn_fail_lines ( s, fp_chan, VMS20_FMTR_BIT );
            return;
            }
    /*
     *  DISCONNECT DP VMS20 <CH_EXPR>:     from sync[7..9] ;
     */


        else if (found_id ("sync"))
            {
            sync_dconn = VMS20_SYNC_MSK;
            el_dcon = tsc_fill_int_el (ST_WORD, sync_dconn);
            fp_dcon = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_dcon);
            }

        else
            {
            sync_dconn = 0xff00;

            do
                {
                if (found_id ("sync7"))       
                    {
                    if ((sync_dconn & VMS20_SYNC7_MSK) == sync_dconn )
                        p_error (MULT_OPTION, "sync7");

                    sync_dconn &= VMS20_SYNC7_MSK;
                    }
                else if (found_id ("sync8"))
                     {
                     if ((sync_dconn & VMS20_SYNC8_MSK) == sync_dconn)
                        p_error (MULT_OPTION, "sync8");
   
                     sync_dconn &= VMS20_SYNC8_MSK;
                     }
                else if (found_id ("sync9"))
                    {
                    if ((sync_dconn & VMS20_SYNC9_MSK) == sync_dconn)
                        p_error (MULT_OPTION, "sync9");

                    sync_dconn &= VMS20_SYNC9_MSK;
                    }
                else 
                    {
                    if ( sync_dconn == 0xff00 )
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'sync', 'sync7', 'sync8', or 'sync9'");
                    else if ( sync_dconn == ( 0xff00 & VMS20_SYNC7_MSK & VMS20_SYNC8_MSK & VMS20_SYNC9_MSK ))
                        p_error (ALL_OPTIONS, "disconnect sync");
                    else
                        {
                        txt_buf[0]  = (TEXT)0;
                        err_msg     = txt_buf;

                        count = ((sync_dconn & VMS20_SYNC8_MSK) != sync_dconn) ? 1 : 0;

                        if ((sync_dconn & VMS20_SYNC9_MSK) != sync_dconn)
                            count++;

                        if ((sync_dconn & VMS20_SYNC7_MSK) != sync_dconn )
                            {
                            strcat (err_msg, "'sync7'"); 
                            if ( count == 1 )
                                strcat (err_msg, " or "); 
                            }
                        if ((sync_dconn & VMS20_SYNC8_MSK) != sync_dconn)
                            {
                            strcat (err_msg, "'sync8'"); 
                            count--;
                            if ( count == 1 )
                                strcat (err_msg, " or "); 
                            }
                        if ((sync_dconn & VMS20_SYNC9_MSK) != sync_dconn)
                            {
                            strcat (err_msg, "'sync9'"); 
                            }

                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                        }
                    }
                }  while (found (O_COMMA));
            
            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line' or ','");
        
            el_dcon = tsc_fill_int_el (ST_WORD, sync_dconn);
            fp_dcon = tsc_build_fp (DP_VMS20_SYNC_CTRL, el_dcon);
            }
        }


    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'source', 'measure', 'from' or 'rms'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_dcon, fp_end);
    return;
    }

/*-h-   VOID dsp_execute_stmts (s) .............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "EXECUTE DP"
 *
 *  SYNTAX:
 *  1.  "execute dp vms20 <ch_expr> instruction <ucode>"
 *..............................................................................
 */
VOID dsp_execute_stmts (STMT    *s)
    { 

    E_LIST          *el_exec;
    FP_LIST         *fp_chan;
    FP_LIST         *fp_exec;
    DSP_MICROCODE   microcode;
    DSP_MICROCODE   *ucode_ptr;
    WORD            conflict = 0;

    /*
     *  EXECUTE DP:     vms20 <ch_expr> instruction <ucode> ;
     */ 

    need_id ("vms20");

    fp_chan = dp_parse_chan (DP_VMS20_BD);

    need_id ("instruction");

    ucode_ptr = &microcode;

    get_dsp_microcode (ucode_ptr, &conflict, NO);

    if (*(LWORD *)ucode_ptr == 0)
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'vms20 microcode instruction'");

    el_exec = tsc_fill_int_el (ST_LWORD, *(LWORD *)ucode_ptr);
    fp_exec = tsc_build_fp (DP_DSP_EX_UCODE, el_exec);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_exec, fp_end);
    return;
    }

/*-h-   VOID dsp_gate_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "GATE DP VMS20"
 *
 *  SYNTAX:
 *  1.  "gate dp vms20 <ch_expr> on/off"
 *
 *  REVISION HISTORY:
 *
 *..............................................................................
 */
EXPORT VOID dsp_gate_stmts (STMT    *s)
    { 
    FP_LIST *fp_gate;
    FP_LIST *fp_chan;
    E_LIST  *el_gate;

    fp_gate = fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_DSP_BD);

    /*
     *  GATE VMS20 <CH_EXPR>:  on/off
     */

    if (found_id ("on"))
        el_gate = tsc_fill_int_el (ST_WORD, 1);

    else if (found_id ("off"))
        el_gate = tsc_fill_int_el (ST_WORD, 0);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'on' or 'off'");

    fp_gate = tsc_build_fp (DP_VMS20_GATE_ON_OFF, el_gate);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_gate, fp_end);
    return;
    }
/*-h-   VOID dsp_load_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "LOAD DP VMS20"
 *
 *  SYNTAX:
 *  1.  "load dp vms20 <ch_expr> source with waveform (prescaled data <warray>
 *         [control <warray>])/(data <farray> [control <warray>])/
 *         (control <warray>)/(data_control <larray>) at (adr)/(address) <wexpr>
 *         (through (adr)/(address) <wexpr>)/(for <lexpr> points)"
 *  2.  "load dp vms20 <ch_expr> source with jitter (data <warray>
 *         [control <warray>])/(control <warray>)/(data_control <warray>)
 *         at (adr)/(address) <wexpr> (through (adr)/(address) <wexpr>)/
 *         (for <lexpr> points)"
 *  3.  "load dp vms20 <ch_expr> processor (data)/(pmem) adr <wexpr> with
 *         (<iexpr>)/(<wexpr>)/(<lwexpr>)/( (<fexpr>)/(<dexpr>) [max 1/16/512] ) /
 *         ( (<iarr>)/(<warr>)/(<lwarr>)/( (<farr>)/(<darr>) [max 1/16/512] )
 *           [from adr <wexpr>] [(for <lwexpr> points)/(through adr <wexpr>)] )
 *
 *  4.  "load dp vms20 <ch_expr> with nominal cal factors
 *
 *  5.  "load dp vms20 <ch_expr> cal factors | with <warray> ^ from <filename> |
 *
 *  6.  "load dp vms20 <ch_expr> state <word>
 *
 *  7.  "load dp vms20 <ch_expr> dynamic memory | lsb ^ msb | adr <word> with <w_array>
 *
 *  REVISION HISTORY:
 *
 *  12-Dec-89   ALEX    Changed value passed to driver in case of "max 1" from
 *                      0 to 0xffff.
 *  06-Dec-89   ALEX    Added a WORD data (= DP_VMS20_BD) in the beggining of
 *                      the second function packet for statement 3 above.
 *..............................................................................
 */
VOID dsp_load_stmts (STMT *s)
    {
    WORD     adr_cnt = NO;
/*    WORD     flags   = NO;*/
    WORD     mode    = NO;
    LEX_VAL  tk      = NO;
    WORD     prescaled;
    TSC_OPT  ctrl_opt;
    TSC_OPT  def_opt;
    E_LIST  *el_adr;
    E_LIST  *el_array;
    E_LIST  *el_load;
    E_LIST  *el_max;
    E_LIST  *el_tmp;
    FP_LIST *fp_chan;
    FP_LIST *fp_load;

 
    el_adr = el_array =
    el_load = el_max = el_tmp = (E_LIST *)NULL;
    fp_chan = fp_load = (FP_LIST *)NULL;

    def_opt.found  = YES;
    ctrl_opt.found = NO;

    sprintf (def_opt.err_txt, "%s", "'control', or ");
    sprintf (ctrl_opt.err_txt, "%s", "");

    /*
     *  LOAD DP VMS20:  <ch_expr> ... ;
     */

    fp_chan = dp_parse_chan (DP_VMS20_BD);

    /*
     *  LOAD DP VMS20 <CH_EXPR> : source with waveform/jitter ... ;
     */
    if (found_id ("source"))
        {
        need_id ("with");
    
        /*
         *  LOAD ... WITH:   waveform prescaled/data/control/data_control ... ;
         */
    
        if (found_id ("waveform"))
            {
            /*
             *  LOAD ... WAVEFORM:  prescaled data <warray/iarray> [control <warray>] ... ;
             */
    
            if (found_id ("prescaled"))
                prescaled = YES;
            else
                prescaled = NO;

            if (found_id ("data"))
                {
                el_tmp          = tsc_get_el (all_num_array_typ, DEFAULT_TC);
                el_tmp->flags   = BLK_DATA;

                if ( ( prescaled == NO ) && ( el_tmp->expr->typ.base_typ == ST_FLOAT ) )
                    {
                    mode            = DP_RAW_DATA;
                    need_id ("using");
                    need_id ( "max");
                    el_max = tsc_get_el ( float_typ, DEFAULT_TC );
                    }
                else if ( el_tmp->expr->typ.base_typ == ST_WORD )
                    mode    = DP_PRE_DATA;
                else if ( el_tmp->expr->typ.base_typ == ST_INTEGER )
                    mode    = DP_PRE_I_DATA;
                else
                    p_error (WRONG_TYPE, d_find_type (el_tmp->expr->typ.base_typ),
                        "array [*] of integer or word");

                if (found_id ("control"))
                    {
                    ctrl_opt.found  = YES;

                    if ( el_tmp->expr->typ.base_typ == ST_FLOAT )
                        mode = DP_RAW_DATA_CONTROL;
                    else if ( el_tmp->expr->typ.base_typ == ST_WORD )
                        mode = DP_PRE_DATA_CONTROL;
                    else
                        mode = DP_PRE_I_DATA_CONTROL;

                    el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
                    el_array->flags = BLK_DATA;

                    tsc_append_el (&el_array, el_tmp);
                    }
                else
                    el_array = el_tmp;
                }
            else if (found_id ("data_clear_control"))
                {                     
                ctrl_opt.found  = YES;
                el_array        = tsc_get_el (all_num_array_typ, DEFAULT_TC);
                el_array->flags = BLK_DATA;

                if ( ( prescaled == NO ) && ( el_array->expr->typ.base_typ == ST_FLOAT ) )
                    {
                    mode    = DP_FLT_DATA_CLR_CONTROL;
                    need_id ("using");
                    need_id ( "max");
                    el_max = tsc_get_el ( float_typ, DEFAULT_TC );
                    }
                else if ( el_array->expr->typ.base_typ == ST_WORD )
                    mode    = DP_PRE_DATA_CLEAR_C;
                else if ( el_array->expr->typ.base_typ == ST_INTEGER )
                    mode    = DP_PRE_I_DATA_CLEAR_C;
                else
                    p_error (WRONG_TYPE, d_find_type (el_array->expr->typ.base_typ),
                        "array [*] of integer or word");
                }
    
            /*
             *  LOAD ... WAVEFORM:  data_control <larray/iarray> ... ;
             */
    
            else if (found_id ("data_control"))
                {                     
                ctrl_opt.found  = YES;
                el_array        = tsc_get_el (long_array_typ, DEFAULT_TC);
                el_array->flags = BLK_DATA;

                if (el_array->expr->typ.base_typ == ST_LWORD )
                    mode    = DP_DSP_PATTERN;
                else if (el_array->expr->typ.base_typ == ST_INTEGER )
                    mode    = DP_DSP_I_PATTERN;
                else
                    p_error (WRONG_TYPE, d_find_type (el_array->expr->typ.base_typ),
                        "array [*] of integer or lword");
                }
            else if (prescaled == YES )
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'data', 'data_control', or 'data_clear_control'");

            /*
             *  LOAD ... WAVEFORM:  control <warray> ... ;
             */

            else if (found_id ("control"))
                {                     
                ctrl_opt.found  = YES;
                mode            = DP_CONTROL;
                el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
                el_array->flags = BLK_DATA;
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'prescaled', 'data', 'control', or 'data_clear_control'");
    
            el_load = tsc_fill_int_el ( ST_WORD, mode );
    
            /*
             *  LOAD ... <?ARRAY>:  at adr/address <wexpr> through/for ... ;
             */
    
            tsc_need_ck_opt_errs (K_AT, "at", &ctrl_opt, &def_opt);
    
            el_adr = dsp_eval_adr ();
    
            /*
             *  LOAD ... ADR/ADDRESS <LEXPR>:   | through adr/address <lexpr> | ;
             *                                  | for <lexpr> points          |
             */
    
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                {
                tsc_fill_and_append_int_el (&el_load, ST_WORD, adr_cnt);
    
                tsc_append_el (&el_load, el_adr);
                }
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'"); 
    
            tsc_fill_and_append_int_el (&el_load, ST_WORD, 0);
    
            tsc_append_el ( &el_load, el_max );
            fp_load = tsc_build_fp (DP_DSP_WPM_LOAD, el_load);
            }
    
        /*
         *  LOAD ... WITH:   jitter data/control/data_control ... ;
         */
    
        else if (found_id ("jitter"))
            {
            /*
             *  LOAD ... JITTER:    data <warray> [control <warray>] ... ;
             */
    
            if (found_id ("data"))
                {
                mode            = DP_PRE_DATA;
                el_tmp          = tsc_get_el (wd_array_typ, DEFAULT_TC);
                el_tmp->flags   = BLK_DATA;
    
                if (found_id ("control"))
                    {
                    ctrl_opt.found  = YES;
                    mode            = DP_PRE_DATA_CONTROL;
                    el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
                    el_array->flags = BLK_DATA;
    
                    tsc_append_el (&el_array, el_tmp);
                    }
    
                else
                    el_array = el_tmp;
                }
    
            /*
             *  LOAD ... JITTER:    control <warray> ... ;
             */
    
            else if (found_id ("control"))
                {                     
                ctrl_opt.found  = YES;
                mode            = DP_CONTROL;
                el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
                el_array->flags = BLK_DATA;
                }
    
            /*
             *  LOAD ... JITTER:    data_control <warray> ... ;
             */
    
            else if (found_id ("data_control"))
                {                     
                ctrl_opt.found  = YES;
                mode            = DP_DSP_PATTERN;
                el_array        = tsc_get_el (wd_array_typ, DEFAULT_TC);
                el_array->flags = BLK_DATA;
                }
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'data', 'control', or 'data_control'");
    
            el_load = tsc_fill_int_el (ST_WORD, mode);
    
            /*
             *  LOAD ... <?ARRAY>:  at adr/address <wexpr> through/for ... ;
             */
    
            tsc_need_ck_opt_errs (K_AT, "at", &ctrl_opt, &def_opt);
    
            el_adr = dsp_eval_adr ();
    
            /*
             *  LOAD ... ADR/ADDRESS <LEXPR>:   | through adr/address <wexpr> | ;
             *                                  | for <lexpr> points          |
             */
    
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                {
                tsc_fill_and_append_int_el (&el_load, ST_WORD, adr_cnt);
    
                tsc_append_el (&el_load, el_adr);
                }
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'"); 
    
            tsc_fill_and_append_int_el (&el_load, ST_WORD, 0);
    
            fp_load = tsc_build_fp (DP_DSP_JITTER_LOAD, el_load);
            }
    
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'waveform', or 'jitter'");
    
        tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_load, fp_end);
        return;
        } /* End of "load dp vms20 <ch_expr> source with waveform/jitter ..." */

    else
        vms_load_common( s, fp_chan, DP_VMS20_BD, "'cal', 'processor', 'source', or 'with'");

    }


/*-h-   VOID dsp_meas_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "MEASURE DP VMS20"
 *
 *  SYNTAX:
 *  1.  "measure dp vms20 <ch_expr> rms converter into <iexpr>"
 *
 *..............................................................................
 */
EXPORT VOID dsp_meas_stmts (STMT *s)
    { 

    E_LIST  *el_meas;
    FP_LIST *fp_meas;
    FP_LIST *fp_chan;
    LVAL     lval_meas;

    el_meas = (E_LIST *)NULL;
    fp_meas = fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS20_BD);

    need_id ("rms");
    need_id ("converter");
    need_id ("into");
    get_lval (&integer_typ, &lval_meas, DEFAULT_TC);
    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_meas);

    fp_meas = tsc_build_fp (DP_DSP_RMS_MEASURE, el_meas);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_meas, fp_end);
    }


/*-h- VOID dsp_prescale_stmts (s) ..............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "PRESCALE DP"
 *
 *  SYNTAX:
 *  1.  "prescale dp vms20 source <farray> into <warray> using max <fexpr>"
 *  2.  "prescale dp vms20 chan <wsl> source <farray> into <warray>
 *..............................................................................
 */
VOID dsp_prescale_stmts (STMT    *s)
    { 
    BOOL     channel_flag;
    E_LIST  *el_chan;
    E_LIST  *el_array;
    E_LIST  *el_pre;
    FP_LIST *fp_chan;
    FP_LIST *fp_pre;
    LVAL     lval_pre;
    COUNT    source_pos;

    /*
     *  PRESCALE DP:    vms20 [ chan | <word> | ] source <farray> into <warray/iarray> using max <fexpr> ;
     *                               | <set>  |
     *                               | <list> |
     */

    el_chan = el_pre = (E_LIST *)NULL;

    need_id ("vms20");
    if (found_id ("source"))
        {
        fp_chan = (FP_LIST *)NULL;
        channel_flag = NO;
        source_pos = curval.pos;
        }
    else if ((found_id ("chan")) || (found_id ("channel")))
        {
        fp_chan = dp_parse_chan (DP_VMS20_BD);
        channel_flag = YES;
        need_id ("source");
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'source', 'chan' or 'channel'");

    el_array        = tsc_get_el (flt_array_typ, DEFAULT_TC);
    el_array->flags = BLK_DATA;

    need_id ("into");

    if ( channel_flag )
        get_lval (&integer_array_typ, &lval_pre, DEFAULT_TC);
    else
        {
        get_lval (&int_wrd_array_typ, &lval_pre, DEFAULT_TC);
        if ( lval_pre.typ.base_typ == ST_INTEGER )
            p_error_pos (GENERIC, source_pos, "'source' found where 'chan' expected");
        }

    tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_pre);
    need_id ("using");
    need_id ( "max");
    if ( channel_flag )
        {
        el_pre = tsc_fill_int_el ( ST_WORD, channel_flag );
        tsc_get_and_append_el (&el_pre, float_typ, DEFAULT_TC);
        }
    else
        el_pre = tsc_get_el ( float_typ, DEFAULT_TC );

    if ( lval_pre.typ.base_typ == ST_WORD )
        fp_pre  = tsc_build_fp ( DP_DSP_PRESCALE, el_pre);
    else if ( lval_pre.typ.base_typ == ST_INTEGER )
        {
        tsc_fill_and_append_int_el (&el_chan, ST_WORD, channel_flag);
        fp_pre  = tsc_build_fp ( DP_DSP_PRESCALE_I, el_pre);
        }
    else
        p_error (WRONG_TYPE, d_find_type (lval_pre.typ.base_typ),
            "array [*] of integer or word");

    tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_pre, fp_end);
    return;
    }

/*-h-   VOID dsp_read_stmts (s, fp_chan) .......................................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *
 *      Parses a "read dp vms20 ..." test statement and returns it.
 *
 *  NOTE:   ALREADY PARSED:   "READ DP VMS20 <CH_EXPR>"
 *
 *  SYNTAX:
 *  1.  "read dp vms20 <ch_expr> (reg)/(smem)/(dmem) [(r818)/(l818)] (msb)/(lsb)
 *       [(incr)/(decr)/(hold)] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *       data width <wexpr> (into <wexpr>)/([for <wexpr> times] into <warray>)/
 *       ([for <wexpr> times] seq into <warray>)"
 *  2.  "read dp vms20 <ch_expr> source waveform from (adr)/(address) <wexpr>
 *       (through (adr)/(address) <wexpr>)/(for <lexpr> points)
 *       ((data)/(control) into <warray>)/(data_control into <larray>)"
 *  3.  "read dp vms20 <ch_expr> source jitter from (adr)/(address) <wexpr>
 *       (through (adr)/(address) <wexpr>)/(for <lexpr> points)
 *       (data)/(control)/(data_control) into <warray>"
 *  4.  "read dp vms20 <ch_expr> measure memory from (adr)/(address) <wexpr>
 *       (through (adr)/(address) <wexpr>)/(for <lexpr> points)
 *       (data into <warray>)/(volts into <farray>)"
 *  5.  "read dp vms20 <ch_expr> processor run status into <boolexpr>"
 *  6.  "read dp vms20 <ch_expr> error status into (<wexpr>)/(<boolexpr>)"
 *  7.  "read dp vms20 <ch_expr> (results)/(pmem) from adr <wexpr> into (<bexpr>)/
 *       ( (<iexpr>)/(<wexpr>)/(<lwexpr>)/( (<fexpr>)/(<dexpr>) [max 1/16/512] )
 *         [fail into <bexpr>] ) /
 *       ( (<barray>)/(<iarr>)/(<warr>)/(<lwarr>)/( (<farr>)/(<darr>)
 *       [max 1/16/512] ) [fail into <barray>] ) [from adr <wexpr> [by <wexpr>]]
 *       [(for <lexpr> [by <wexpr>] points)/(through adr <wexpr>)])" 
 *  8.  "read dp vms20 <ch_expr> cal adc into <integer>"
 *  9.  "read dp vms20 <ch_expr> fail flag(s) (<boolexpr>)/(<wexpr>)
 * 10.  "read dp vms20 <ch_expr> processor results from (block <blk_name>[as <fct_name>])/
 *          (<fct_name>[[<index]] for <lword> results] into (<iexpr>)/(<wexpr>)/
 *              (<lwexpr>)/(<fexpr>) [fail into <bexpr>)/(<barray>)]
 * 11.  "read dp vms8 <ch_expr> source attenuation [for state <wexpr>] sampled at <float>
 *          (spectrum/mag spectrum) into <farray>
 * 12.  "read dp vms20 <ch_expr> source attenuation [for state <wexpr>] sampled at <float>
 *          for frequency <float> into <float>
 * 13.  "read dp vms20 <ch_expr> source offset [for state <wexpr>] into <float>
 * 14.  "read dp vms20 <ch_expr> source range [for state <wexpr>] into <float>
 * 15.  "read dp vms20 <ch_expr> source delay [for state <wexpr>] for
 *          |gaussian/lp1m/lp2m/lp6p5m/lp8m| into <float>
 * 16.  "read dp vms20 <ch_expr> measure attenuation [for state <wexpr>] sampled at <float>
 *          (spectrum/mag spectrum) into <farray>
 * 17.  "read dp vms20 <ch_expr> measure attenuation [for state <wexpr>] sampled at <float>
 *          for frequency <float> into <float>
 * 18.  "read dp vms20 <ch_expr> measure offset [for state <wexpr>] into <float>
 * 19.  "read dp vms20 <ch_expr> measure range [for state <wexpr>] into <float>
 * 20.  "read dp vms20 <ch_expr> measure delay [for state <wexpr>] for
 *          |gaussian/lp1m/lp2m/lp6p5m/lp8m| into <float>
 * 21.  "read dp vms20 <ch_expr> dynamic memory |lsb/msb| adr <lexpr> into <warray>
 *
 *  REVISION HISTORY: (Most Recent First)
 *  
 *  01-May-91   lynn    Changed syntax 4 to only permit word type ch_expr 
 *  11-Apr-91   lynn    Added syntax for statement 9.
 *  14-Sep-90   yur     Added parsing of statement 8.
 *  06-Dec-89   ALEX    Added parsing of statement 7.
 *..............................................................................
 */
VOID dsp_read_stmts (STMT *s, FP_LIST *fp_chan)
    {
    LEX_VAL  tk      = NO;
    E_LIST  *el_adr;
    E_LIST  *el_bool;
    E_LIST  *el_index;
    E_LIST  *el_into;
    E_LIST  *el_read;
    E_LIST  *el_state;
    E_LIST  *el_tmp;
    FP_LIST *fp_read;
    FP_LIST *fp_into;
    FP_LIST *fp_bool;
    LVAL     lval_read;
    WORD     adr_cnt   = 0;
    WORD     flags     = 0;
    WORD     mem_type  = 0;

    el_adr = el_bool = (E_LIST *)NULL;
    el_index = el_into = el_read = el_state = el_tmp = (E_LIST *)NULL;

    fp_bool = fp_into = fp_read = (FP_LIST *)NULL;

    /*
     *  READ DP VMS20 <CH_EXPR>:    source waveform/jitter ... ;
     */

    if (found_id ("source"))
        {
        /*
         *  READ ... SOURCE:   waveform ... ;
         */
    
        if (found_id ("waveform"))
            {
            /*
             *  READ ... WAVEFORM:  from adr/address <wexpr> for/through ... ;
             */
    
            need_id ("from");
            
            el_adr = dsp_eval_adr ();
    
            /*
             *  READ ... ADR/ADDRESS <LEXPR>:  | through adr/address <wexpr> | ;
             *                                 | for <lexpr> points          |
             */
    
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                ;
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'"); 
            /*
             *  READ ... FOR/THROUGH ...:   data into <warray> ; 
             */
    
            if (found_id ("data"))
                {
                need_id ("into");
    
                get_lval (&int_wrd_array_typ, &lval_read, DEFAULT_TC);

                if ( lval_read.typ.base_typ == ST_WORD )
                    el_read = tsc_fill_int_el (ST_WORD, DP_PRE_DATA);
                else if ( lval_read.typ.base_typ == ST_INTEGER )
                    el_read = tsc_fill_int_el (ST_WORD, DP_PRE_I_DATA);
                else
                    p_error (WRONG_TYPE, d_find_type (lval_read.typ.base_typ),
                        "array [*] of integer or word");

                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            /*
             *  READ ... FOR/THROUGH ...:   control into <warray> ; 
             */
    
            else if (found_id ("control"))
                {
                el_read = tsc_fill_int_el (ST_WORD, DP_CONTROL);
    
                need_id ("into");
    
                get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            /*
             *  READ ... FOR/THROUGH ...:   data_control into <larray> ; 
             */
    
            else if (found_id ("data_control"))
                {
                need_id ("into");
    
                get_lval (&long_array_typ, &lval_read, DEFAULT_TC);

                if ( lval_read.typ.base_typ == ST_LWORD )
                    el_read = tsc_fill_int_el (ST_WORD, DP_DSP_PATTERN);
                else if ( lval_read.typ.base_typ == ST_INTEGER )
                    el_read = tsc_fill_int_el (ST_WORD, DP_DSP_I_PATTERN);
                else
                    p_error (WRONG_TYPE, d_find_type (lval_read.typ.base_typ),
                        "array [*] of integer or lword");

                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'data', 'control', or 'data_control'");
    
    
            tsc_fill_and_append_int_el (&el_read, ST_WORD, adr_cnt);
            tsc_append_el (&el_read, el_adr);
            tsc_fill_and_append_int_el (&el_read, ST_WORD, 0);
            
            fp_read = tsc_build_fp (DP_DSP_WPM_READ, el_read);
            }
    
        /*
         *  READ ... SOURCE:   jitter ... ;
         */
    
        else if (found_id ("jitter"))
            {
            /*
             *  READ ... JITTER:    from adr/address <wexpr> for/through ... ;
             */
    
            need_id ("from");
            
            el_adr = dsp_eval_adr ();
    
            /*
             *  READ ... ADR/ADDRESS <LEXPR>:   | through adr/address <wexpr> | ;
             *                                  | for <lexpr> points          |
             */
    
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                ;
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'"); 
            /*
             *  READ ... FOR/THROUGH ...:   data/control/data_control into <warray> ; 
             */
    
            if (found_id ("data"))
                {
                el_read = tsc_fill_int_el (ST_WORD, DP_PRE_DATA);
    
                need_id ("into");
    
                get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            else if (found_id ("control"))
                {
                el_read = tsc_fill_int_el (ST_WORD, DP_CONTROL);
    
                need_id ("into");
    
                get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            else if (found_id ("data_control"))
                {
                el_read = tsc_fill_int_el (ST_WORD, DP_DSP_PATTERN);
    
                need_id ("into");
    
                get_lval (&wd_array_typ, &lval_read, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);
                }
    
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'data', 'control', or 'data_control'");
    
    
            tsc_fill_and_append_int_el (&el_read, ST_WORD, adr_cnt);
            tsc_append_el (&el_read, el_adr);
            tsc_fill_and_append_int_el (&el_read, ST_WORD, 0);
            
            fp_read = tsc_build_fp (DP_DSP_JITTER_READ, el_read);
            }

        else if ( read_vms_gain_ofst_rng_dly (s, fp_chan, DSP_SOURCE_CLK ) )
            return;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'waveform', 'jitter', 'attenuation', 'offset', 'range', or 'delay'");

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
        }

    else
        vms_read_common( s, fp_chan, DP_VMS20_BD,
         "'reg', 'smem', 'dmem', 'source', 'measure', 'processor', 'error', 'results', 'cal', 'vmshr, 'vmshs', or 'pmem'");

    return;
    }

/*-h- VOID dsp_reset_stmts (s) ...................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "RESET DP VMS20"
 *
 *  SYNTAX:
 *  1.  "reset dp vms20 <ch_expr> function indices
 *
 *  REVISION HISTORY:
 *
 *  91-Apr-18   RTP     Added syntax 'reset dp vms20 <ch_expr> function indices
 *
 *..............................................................................
 */
VOID dsp_reset_stmts (STMT *s)
    {
    FP_LIST *fp_chan;
    FP_LIST *fp_clr;
    
    
    fp_chan = dp_parse_chan (DP_VMS20_BD);
    
    /*
     *  RESET DP:   vms20 <ch_expr> function indices
     */

    need (K_FUNCTION);
    need_id ("indices");

    fp_clr = tsc_build_fp (DP_VMS20_RESET_FCT_IDX, (E_LIST *)NULL);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end); 

    return;
    }


/*-h-   VOID dsp_set_stmts (s, fp_chan) ........................................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 *
 *  NOTE:   ALREADY PARSED:   "SET DP VMS8 <CH_EXPR>"
 *
 *  SYNTAX:
 *  1.  "set dp vms20 <ch_expr> reg/smem/dmem [r818/l818] msb/lsb [incr/decr/
 *       hold] adr <lexpr> [packed <wexpr>] mem width <wexpr> data width <wexpr>
 *       (to <wexpr>)/([for <wexpr> times] to <w_array>)/([for <wexpr> times]
 *       seq to <w_array>)"
 *  2.  "set dp vms20 <ch_expr> instruction at (adr)/(address) <wexpr>
 *                                      [offset by <wexpr>] to <ucode>"
 *  3.  "set dp vms20 <ch_expr> source waveform control at (adr)/(address)
 *              <wexpr> (through (adr)/(address) <wexpr>)/(for <lexpr> points)
 *              [increment <wexpr>] to [not] ((end segment [, ...])/
 *              (new segment [, ...])/(increment jitter [, ...])/
 *              (stop timing generator [, ...])/(load jitter address [, ...]))"
 *  4.  "set dp vms20 <ch_expr> source jitter control at (adr)/(address)
 *              <wexpr> (through (adr)/(address) <wexpr>)/(for <lexpr> points)
 *                                    [increment <wexpr>] to [not] end segment"
 *  5.  "set dp vms20 <ch_expr> source to [max <fexpr>]/
 *                                        [common mode <fexpr>]/
 *                                        [mix bus on/off]]  {[],...,[]}"
 *  6.  "set dp vms20 <ch_expr> source to ([balanced]/[single ended+/-)/
 *                                        ([impedance z50/z75])/
 *                                        ([gaussian on/off]])/
 *                                        ([filter lp1m/lp2m/lp6p5m/lp8m
 *                                                /off])  {[],...,[]}"
 *  7.  "set dp vms20 <ch_expr> measure to ([balanced]/[single ended+/-)/
 *                                         ([impedance z50/z75/hiz])/
 *                                         ([filter lp1m/lp2m/lp6p5m/lp8m
 *                                                 /off])
 *                                         ([termination to balanced/ground/
 *                                          /offset source])  {[],...,[]}"
 *  8.  "set dp vms20 <ch_expr> measure to [max <fexpr>]/
 *                                         [offset <fexpr>]  {[],...,[]}"
 *  9.  "set dp vms20 <ch_expr> [source (adr)/(address) counter to <wexpr>]
 *                              [jitter (adr)/(address) counter to <wexpr>]
 *                              [source timing register to <wexpr>] {[],...,[]}"
 *  10.  "set dp vms20 <ch_expr> head register <word1> to <word2>
 *                                                       [ with mask <word3> ]"
 *  11.  "set dp vms20 <ch_expr> source to uncal common mode <integer>"
 *  12.  "set dp vms20 <ch_expr> measure to uncal common mode <integer>" 
 *  13.  "set dp vms20 <ch_expr> mode to <mode>" 
 *
 *
 *  REVISION HISTORY:
 *         
 *  14-Sep-90   yur     Added statements 10, 11, 12.
 *  10-Oct-89   ALEX    Added Function Packet "fp_cal" for statements:
 *                      "set dp vms20 <chan_id> source/measure to ...".
 *  30-Aug-89   ALEX    Added "[not] load jitter address" in "set dp vms20 ..."
 *                      statement in "dsp_set_stmts()" routine.
 *  12-Jul-89   SMH     Changed the constants passed to driver for the jitter
 *                      control setting.
 *  29-Jun-89   ALEX    Added extra check (src & DSP_SRC_MCMMB) in the cases
 *                      of "balanced", "single", "filter", gaussian" and
 *                      "impedence" and (src & DSP_SRC_BSEFGI) in the cases of
 *                      "max", "common" and "mix", since these are two groups.
 *..............................................................................
 */
VOID dsp_set_stmts (STMT  *s, FP_LIST *fp_chan)
    {
  
    WORD            adr_cnt;
    WORD            count;
    WORD            ctrl;
    TSC_OPT         def_opt;
    E_LIST          *el_adr;
    E_LIST          *el_set;
    E_LIST          *el_mode;
    TEXT            *err_msg;
    FP_LIST         *fp_cal;
    FP_LIST         *fp_ccc;
    FP_LIST         *fp_set;
    FP_LIST         *fp_mode;
    FP_LIST         *fp_mode_class;
    WORD            i;
    TSC_OPT         incr_opt;
    WORD            mask;
    WORD            mem_type;
    DSP_MICROCODE   microcode;
    BOOL            not_bool;
    TSC_OPT         off_opt;
    WORD            opt_cnt;
    TEXT            txt_buf[MAX_ERR_SIZE];
    DSP_MICROCODE   *ucode_ptr;
    WORD            wave_ctrl;
    WORD            conflict;

 
    fp_set  = fp_mode = fp_cal = fp_mode_class = fp_ccc = (FP_LIST *)NULL;
    el_set  = el_mode = (E_LIST *)NULL;

    /*
     *  SET DP VMS20 <CH_EXPR>:     reg/smem/dmem/ ... ;
     */

    if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    /*
     *  SET DP VMS20 <CH_EXPR>:     instruction at ... ;
     */

    else if (found_id ("instruction"))
        {
        def_opt.found   = YES;
        off_opt.found   = NO;

        sprintf (def_opt.err_txt, "%s", "'offset', or ");
        sprintf (off_opt.err_txt, "%s", "");

        need (K_AT);

        /*
         *  SET ... AT:     adr/address <wexpr> [offset by <wexpr>] to <ucode> ;
         */

        el_set = dsp_eval_adr ();

        if (found_id ("offset"))
            {
            off_opt.found = YES;

            need (K_BY);

            tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
            } 

        else
            tsc_fill_and_append_int_el (&el_set, ST_WORD, 0);

        tsc_need_ck_opt_errs (K_TO, "to", &off_opt, &def_opt);
                 
        ucode_ptr = &microcode;

        get_dsp_microcode (ucode_ptr, &conflict, NO);

        if (*(LWORD *)ucode_ptr == 0)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'vms20 microcode instruction'");

        tsc_fill_and_append_int_el (&el_set, ST_LWORD, *(LWORD *)ucode_ptr);

        fp_set = tsc_build_fp (DP_DSP_SET_UCODE, el_set);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
        }

    /*
     *  SET DP VMS20 <CH_EXPR>:     jitter adr/address counter to ... ;
     */
       
    else if (found_id ("jitter"))
        {
        if (found_id ("adr") || found_id ("address"))
            {
            need_id ("counter");

            dsp_form_set_regs (s, fp_chan, DSP_JIT_ADR_CTR);
            return;
            } 
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'adr' or 'address'");
        }

    /*
     *  SET DP VMS20 <CH_EXPR>:     source waveform/jitter/to ... ;
     */

    else if (found_id ("source"))
        {
        def_opt.found   = YES;
        incr_opt.found  = NO;

        sprintf (def_opt.err_txt, "%s", "'increment', or ");
        sprintf (incr_opt.err_txt, "%s", "");

        /*
         *  SET DP VMS20 <CH_EXPR> SOURCE:  waveform control at ... ;
         */

        if (found_id ("waveform"))
            {
            need_id ("control");
            need (K_AT);
        
            /*
             *  SET ... AT:     adr/address <wexpr> ... ; 
             */
        
            el_adr = dsp_eval_adr ();
        
            /*
             *  SET DP DSP ... <WEXPR>:   | through adr/address <wexpr> | ... ;
             *                            | for <wexpr> points          |
             */
        
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                ;
        
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'");
     
            el_set = tsc_fill_int_el (ST_WORD, adr_cnt);
        
            tsc_append_el (&el_set, el_adr);
    
            /*
             *  SET ... SOURCE WAVEFORM ... FOR/THROUGH:   [increment <wexpr>] to ... ;
             */
           
            if (found_id ("increment"))
                {
                incr_opt.found = YES;
    
                tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
                }
    
            else
                tsc_fill_and_append_int_el (&el_set, ST_WORD, DSP_INCR_DEFAULT);
    
            tsc_need_ck_opt_errs (K_TO, "to", &incr_opt, &def_opt);
     
            wave_ctrl   = 0;
            ctrl        = 0;
            opt_cnt     = 0;
    
            do 
                {
                if (ctrl == DSP_WAVE_CTRL_MASK)
                    p_error (ALL_OPTIONS, "waveform control");
    
                not_bool = found (K_NOT);
                                         
                /*
                 *  SET ... SOURCE WAVEFORM ... TO [NOT]:   end segment [, ...] ;
                 */

                if (found (K_END))
                    {
                    if (ctrl & DSP_END_SEGMENT)
                        p_error (MULT_OPTION, "end segment");

                    need_id ("segment");

                    ctrl |= DSP_END_SEGMENT;

                    if (not_bool)
                        wave_ctrl |= DSP_NOT_END_SEGMENT;

                    else
                        wave_ctrl |= DSP_END_SEGMENT;

                    opt_cnt++;
                    }

                /*
                 *  SET ... SOURCE WAVEFORM ... TO [NOT]:   new segment [, ...] ;
                 */

                else if (found_id ("new"))
                    {
                    if (ctrl & DSP_NEW_SEGMENT)
                        p_error (MULT_OPTION, "new segment");

                    need_id ("segment");

                    ctrl |= DSP_NEW_SEGMENT;

                    if (not_bool)
                        wave_ctrl |= DSP_NOT_NEW_SEGMENT;

                    else
                        wave_ctrl |= DSP_NEW_SEGMENT;

                    opt_cnt++;
                    }

                /*
                 *  SET ... SOURCE WAVEFORM ... TO [NOT]:   increment jitter [, ...] ;
                 */

                else if (found_id ("increment"))
                    {
                    if (ctrl & DSP_INCR_JITTER)
                        p_error (MULT_OPTION, "increment jitter");

                    need_id ("jitter");

                    ctrl |= DSP_INCR_JITTER;

                    if (not_bool)
                        wave_ctrl |= DSP_NOT_INCR_JITTER;

                    else
                        wave_ctrl |= DSP_INCR_JITTER;

                    opt_cnt++;
                    }

                /*
                 *  SET ... SOURCE WAVEFORM ... TO [NOT]: stop timing generator [, ...] ;
                 */

                else if (found (K_STOP))
                    {
                    if (ctrl & DSP_STOP_TIMING_GEN)
                        p_error (MULT_OPTION, "stop timing generator");

                    need_id ("timing");
                    need_id ("generator");

                    ctrl |= DSP_STOP_TIMING_GEN;

                    if (not_bool)
                        wave_ctrl |= DSP_NOT_STOP_TIMING_GEN;

                    else
                        wave_ctrl |= DSP_STOP_TIMING_GEN;

                    opt_cnt++;
                    }

                /*
                 *  SET ... SOURCE WAVEFORM ... TO [NOT]: load jitter address [, ...] ;
                 */

                else if (found (K_LOAD))
                    {
                    if (ctrl & DSP_LOAD_JITTER)
                        p_error (MULT_OPTION, "stop timing generator");

                    need_id ("jitter");
                    need_id ("address");

                    ctrl |= DSP_LOAD_JITTER;

                    if (not_bool)
                        wave_ctrl |= DSP_NOT_LOAD_JITTER;

                    else
                        wave_ctrl |= DSP_LOAD_JITTER;

                    opt_cnt++;
                    }

                else
                    {
                    txt_buf[0]  = (TEXT)0;
                    err_msg     = txt_buf;
                    count       = 0;

                    if (!not_bool)
                        strcat (err_msg, "'not', "); 
                    
                    for (i=0, mask=1; i < DSP_WAVE_CTRL_NUM; i++, mask <<= 1)
                        {
                        if ((ctrl & mask) == 0)
                            {
                            switch (mask)
                                {
                                case DSP_END_SEGMENT:
                                    strcat (err_msg, "'end'");
                                    count++;
                                    break;
        
                                case DSP_NEW_SEGMENT:
                                    strcat (err_msg, "'new'");
                                    count++;
                                    break;
        
                                case DSP_INCR_JITTER:
                                    strcat (err_msg, "'increment'");
                                    count++;
                                    break;
        
                                case DSP_STOP_TIMING_GEN:
                                    strcat (err_msg, "'stop'");
                                    count++;
                                    break;
        
                                case DSP_LOAD_JITTER:
                                    strcat (err_msg, "'load'");
                                    count++;
                                    break;
                                }

                            if (count == (DSP_WAVE_CTRL_NUM - opt_cnt))
                                i = DSP_WAVE_CTRL_NUM;

                            else if (count == (DSP_WAVE_CTRL_NUM - opt_cnt - 1))
                                strcat (err_msg, ", or ");

                            else
                                strcat (err_msg, ", ");
                            } 
                        }

                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                    }

                }   while (found (O_COMMA));

            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line' or ','");

            tsc_fill_and_append_int_el (&el_set, ST_WORD, wave_ctrl);

            fp_set = tsc_build_fp (DP_DSP_SET_WPM_CTRL, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
            return;
            }

        /*
         *  SET DP VMS20 <CH_EXPR> SOURCE:  jitter control at ... ;
         */

        else if (found_id ("jitter"))
            {
            need_id ("control");
            need (K_AT);
        
            /*
             *  SET DP ... SOURCE JITTER ... AT:   adr/address <wexpr> ... ; 
             */
        
            el_adr = dsp_eval_adr ();
        
            /*
             *  SET DP ... <WEXPR>:     | through adr/address <wexpr> | ... ;
             *                          | for <wexpr> points          |
             */
        
            if ((adr_cnt = dsp_found_eval_through_for (&el_adr)))
                ;
        
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'through', or 'for'");
     
            el_set = tsc_fill_int_el (ST_WORD, adr_cnt);
        
            tsc_append_el (&el_set, el_adr);
    
            /*
             *  SET ... SOURCE JITTER ... FOR/THROUGH ...: [increment <wexpr>] to ... ;
             */
           
            if (found_id ("increment"))
                {
                incr_opt.found = YES;
    
                tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
                }
    
            else
                tsc_fill_and_append_int_el (&el_set, ST_WORD, DSP_INCR_DEFAULT);
    
            tsc_need_ck_opt_errs (K_TO, "to", &incr_opt, &def_opt);

            /*
             *  SET ... SOURCE JITTER ... TO:     [not] end segment ;
             */
     
            if ((not_bool = found (K_NOT)))
                need (K_END);

            else if (found (K_END))
                ;

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'not', or 'end'");

            need_id ("segment");

            if (not_bool)
                wave_ctrl = 0;

            else
                wave_ctrl = DSP_JIT_END_SEGMENT;

            tsc_fill_and_append_int_el (&el_set, ST_WORD, wave_ctrl);

            fp_set = tsc_build_fp (DP_DSP_SET_JIT_CTRL, el_set);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_set, fp_end);
            return;
            }
                              
        /*
         *  SET DP VMS20 <CH_EXPR> SOURCE:  timing register to <wexpr> [, ... ;
         */

        else if (found_id ("timing"))
            {
            need_id ("register");

            dsp_form_set_regs (s, fp_chan, DSP_TIMING_REG);
            return;
            }

        /*
         *  SET DP VMS20 <CH_EXPR> SOURCE:  adr/address counter to ... ;
         */

        else if (found_id ("adr") || found_id ("address"))
            {
            need_id ("counter");

            dsp_form_set_regs (s, fp_chan, DSP_SRC_ADR_CTR);
            return;
            }

        else if ( vms_set_source ( s, fp_chan, DP_VMS20_BD ) )
            return;
        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'adr', 'address', 'clock', 'clk', 'dac', 'jitter', 'timing', 'to', or 'waveform'");
        }

    /*
     *  SET DP VMS20 <CH_EXPR>:     measure to ... ;
     */

    else if (found (K_MEASURE))
        {
        if ( vms_set_measure ( s, fp_chan, DP_VMS20_BD ) )
            return;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'clock', 'clk', or 'to'");

        }

    /*
     *  SET ... head | hr register <word> to <integer/lword> [ with mask <integer/lword> ] |
     *               | [ hs ] register <word> to <word> [ with mask <word> ]               |
     */

    else if (found_id ("head"))
        vms_set_head ( s, fp_chan, DP_VMS20_BD );

    /*
     *  SET ... formatter register <word> to <word2> [ with mask <word3> ]
     */

    else if (found_id ("formatter"))
        vms_set_formatter_reg_to ( s, fp_chan, DP_VMS20_BD );

    /*
     *  SET ... TO type <vmshr/vmshs>;
     */

    else if ( found (K_TO))
        vms_set_to ( s, fp_chan, VMS20_FMTR_BIT );

    /*
     *  SET ... MODE TO <mode>;
     */

    else if ( found (K_MODE))
        {
        need (K_TO);

        el_mode = tsc_get_el (int_str_typ, DEFAULT_TC);
        if (el_mode->expr->typ.base_typ == ST_STRING)
            {
            if (el_mode->expr->e_type != L_SCON)
                {
                p_error (GENERIC, 
                        "String variable found where string constant expected.");
                }
            }
        fp_mode_class = fill_fp (2, (E_LIST *)NULL);
        /* typ.base_typ is currently defined as an LWORD.  fill_fp() takes an
         * LCOUNT as its first parameter.  Since they are the same size, I'm
         * leaving it alone
         */
        fp_mode = fill_fp (el_mode->expr->typ.base_typ, el_mode);

        fp_ccc = tsc_build_fp (TM_SET_DP_VMS20_MODE, (E_LIST *)NULL);
        s->typ.write_ap.device     =  TM_SET_DP_VMS20_MODE;
        check_cadence_dev( s, TM_SET_DP_VMS20_MODE );


        if ( fp_chan->opcode == DP_LIST_VD )
            convert_list_to_set ( fp_chan, DP_SET, NO_DIG_PINS );


        tsc_build_write_ap (s, (E_LIST *)NULL, fp_ccc, fp_mode_class, fp_chan, fp_mode, fp_end);


/*********************************************************************************

                                          #
          ####     ##    #####             #      ####     ##    #####
         #    #   #  #   #    #             #    #    #   #  #   #    #
         #       #    #  #    #  #####       #   #       #    #  #    #
         #       ######  #    #             #    #       ######  #    #
         #    #  #    #  #    #            #     #    #  #    #  #    #
          ####   #    #  #####            #       ####   #    #  #####

*********************************************************************************/
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
        "'mode', 'reg', 'smem', 'dmem', 'instruction', 'measure', 'source', 'head', or 'jitter'");

    return;
    }

