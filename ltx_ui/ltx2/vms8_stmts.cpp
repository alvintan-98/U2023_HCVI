/*******************************************************************************
 *      vms8_stmts.c - Parser for LTX2 VMS8 test statements. 
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *      VMS8_STMTS.C 
 *      
 *      EXPORT  VOID    vms8_clear_stmts (s)
 *      EXPORT  VOID    vms8_conn_stmts (s)
 *      EXPORT  VOID    vms8_dcon_stmts (s)
 *      EXPORT  VOID    vms8_gate_stmts (s)
 *      EXPORT  VOID    vms8_load_stmts (s)
 *      EXPORT  VOID    vms8_meas_stmts (s)
 *      EXPORT  VOID    vms8_read_stmts (s, fp_chan)
 *      EXPORT  VOID    vms8_set_stmts  (s, fp_chan)
 *------------------------------------------------------------------------------
 *
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:        
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  17-May-94	bsa	Made some minor changes to make te gnu compiler happy.
 *  95-Jan-19   RTP     Added vms_set_formatter_reg_to ( s, fp_chan, DP_VMS8_BD );
 *  93-Dec-16   RTP     SPR 4837 changed reset dp vms8 function indices to work with sets
 *  93-Nov-08   RTP     SPR 4658 added missing options in error messages for read vms8
 *                      statements, changed the options to be in alphabetical order
 *  93-Jun-24   RTP     removed unused argument vms_type from read_vms_gain_ofst_rng_dly call
                        moved EXPORT E_LIST *vmsi_read_results (s) to dsp_subs.c
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  93-May-27   RTP     COS added loading processor blocks for vms20 and vms8
#include <util/ltx_trans_path.h>
 *  93-Mar-24   RTP     remove #include "include/dp_dsp_ldm_offsets.blt.h"
 *  93-Mar-03   RTP     SPR # 3736 'connect to fail lines' doesn't work with lists or variables
 *  93-Feb-09   RTP     Added vmshr statements
 *                      Moved vms8 vms20 common syntax into dsp_subs.c
 *  92-Nov-19   RTP     SPR 3440 Added vms8_ca_s_max, vm8_ca_set_src_max, vm8_rca_set_src_max
 *  92-Nov-18   RTP     Added DP_VMS8_SRC_MAX_CA
 *  92-Nov-03   RTP     SPR 3440 Added v8c_set_chroma and v8c_set_luma
 *  92-Nov-3    RTP     SPR 3389 Added 'for <lword> points' to read attenuation spectrum
 *  92-Oct-13   RTP     Added DP_VMS_SRC_ST_CMODE_CA & DP_VMS_MEA_ST_CMODE_CA if nocal spr 3316 v35
 *  92-Sep-17   RTP     Changed gain to attenuation spectrum
 *  92-Jul-09   RTP     Changed 'read dp vms8 cal adc into' and
 *                      'measure dp vms8 rms converter into' int_typ to integer_typ to
 *                      allow only integers and not words
 *  92-Jul-09   RTP     Changed 'set dp vms8 to uncal common mode' int_typ to long_typ
 *                      to allow only integers or lwords and not words
 *  92-Jul-07   RTP     Changed 'read dp vms8 meas/src delay <filter>' to 'meas/src [for state]'
 *  92-Jul-06   RTP     Changed 'expected' message for connect dp vms8 to fail ...
 *  92-Jun-18   RTP     Changed 'expected' message for read dp vms8 ... for state
 *  92-Jun-18   RTP     Changed 'expected' message for load dp vms8 n ... , read dp vms8 measure gain for state 1
 *  92-May-12   JEC     Added "read dp vms8 <> processor error status into...."
 *                      Removed "read dp vms8 <> error status into...."  (not used on VSM8)
 *  92-Apr-27   RTP     Add 'for' to expected syntax for read s/m spectrum
 *  92-Apr-22   RTP     Allow 'frequency' or 'freq', 'clock' or 'clk'
 *  92-Apr-08   RTP     Allow lwords for reading and writing dynamic memory
 *  92-Apr-02   RTP     Fixed bugs in set source to, set measure to, disconnect sync[7,8,9]
 *  92-Mar-17   RTP     Removed references to the obsolete load/store state syntax
 *  92-Feb-27   RTP     Changed load dp vms8 <chan_word> cal factors from filename>
 *                      to allow chan_word to be a variable
 *  92-Feb-10   RTP     Changed nocal operation
 *  92-Jan-06   RTP     Added rev 4.4 spectrum statements
 *                      Modified set source to & measure to to call internal cals
 *                      Elimincate cadence calling cadence calls for set statements
 *  91-Nov-04  Wendy    Fixed vms8_read_stmts() to match rev4.4
 *  91-Nov-01  Wendy    added include/streq.h
 *  91-May-16   RTP     Changed cadence calling cadence to convert vd_lists to sets
 *  91-May-04   RTP     Added p_error to set dp head register
 *  91-Apr-26   RTP     Added 'reset dp vms8 function indices
 *  91-Apr-09   RTP     Added the word source in these statements:
 *                          set dp vms8 <ch_expr> source to [luma <float>] ...
 *                                    [,chroma <float>] ...
 *                                          [,alignment freq <float>]
 *                      Removed these:  [,max <float>] ...
 *                                          [,offset <float>] ...
 *  91-Apr-08   RTP     Fixed error message in luma statement
 *  91-Apr-05   lynn    Fixed connect dp vms8 measure to source/dut problem
 *  91-Apr-02   RTP     Added TM_TEMP_DP_VMS8_CAL and TM_SET_DP_VMS8_MODE
 *                      separate but equal dispatch routines for vms8 and vms20
 *  91-Mar-27   EYM     Added include/tm_types.h
 *  91-Mar-27   RTP     Added cadence calling cadence for calibration.
 *  91-Mar-13   RTP     Added cadence calling cadence for calibration.
 *                      Added set dp vms8 <> mode to <mode>
 *  91-Mar-11   lynn    Added syntax for read vms8 fail flags & fail lines
 *  91-Mar-08   RTP     Added set dp vms8 <ch_expr> to [luma <float>] ...
 *                                    [,chroma <float>] ...
 *                                        [,max <float>] ...
 *                                            [,offset <float>] ...
 *                                                [,alignment freq <float>]
 *  91-Feb-22   Lynn    Added connect dp vms8 sync line commands
 *  91-Feb-20   RTP     Added vms8_gate_stmts
 *  91-Feb-13   RTP     Eliminated max, default is 16
 *  91-Feb-13   RTP     Added clear dp vms20 <chan_id> fail flag[s]
 *  91-Feb-12   RTP     Made max 1/16/512 from reads and loads optional, default is 16
 *  91-Feb-11   RTP     Added "reset dp vms8 <ch_expr> array indices"
 *  91-Feb-08   RTP     Changed connect/disconnect/measure rms to be converter
 *  91-Feb-07   RTP     Added "load dp vms8 <ch_expr> with nominal cal factors"
 *                      Added "load dp vms8 <ch_expr> pattern cal factors with <warray>"
 *  91-Jan-08   RTP     Changed load dp vms8 processor <array> to be the same size as 
 *                      with 'for <n points'
 *  07-JAN-91   lynn    Corrected vms8 common mode routine to call DP_VMS8_SOURCE_CMODE
 *                      instead of DP_DSP_SOURCE_CMODE.
 *  14-Sep-90   yur     Added statements:
 *
 *                      "set dp vms8 <ch_expr> head register <word1> to <word2>
 *                                                       [ with mask <word3> ]"
 *                      "set dp vms8 <ch_expr> source to uncal common mode <integer>"
 *                      "set dp vms8 <ch_expr> measure to uncal common mode <integer>" 
 *                      "read dp vms8 <ch_expr> cal adc into <integer>"
 *
 *  12-Dec-89   ALEX    Changed value passed to driver in case of "max 1" in
 *                      routines "vms8_load_stmts()" & "vmsi_read_results()".
 *  06-Dec-89   ALEX    Added routine 'vms8_load_stmts (s)', included
 *                      "include/tm_data_types.h", added code to parse statement
 *                      (4) in "vms8_read_stmts()" and in this process added
 *                      routine "vmsi_read_results()" used also by vms20.
 *  11-Oct-89   ALEX    Added syntax for CAL in "vms8_conn_stmts()", added
 *                      "vms8_meas_stmts(s)", "vms8_read_stmts(s)" and included
 *                      "include/dp_ap_dsp_const.h".
 *  14-Sep-89   ALEX    Created original containing the following routines:
 *                      "vms8_conn_stmts()", "vms8_dcon_stmts()",
 *                      "vms8_set_stmts()".
 *
 *******************************************************************************
 */ 
 
#include "include/vms8_stmts.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/dsp_subs.h"
#include "include/dp_form_subs.h"
#include "include/heap.h"
#include "include/t_stmts_util.h"
#include "include/environment.h"

#include "include/expr.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_dsp_const.h"
#include "include/dp_subs.h"
#include "include/dp_dsp_registers.h"
#include "include/tm_data_types.h"
#include "include/tsc_subs.h"
#include "include/tm_types.h"
#include "include/streq.h"
#include "include/cmds.h"
#include "include/tc_cmds.h"
#include "include/dp_ckytab.h"
#include "include/dp.h"
#include "include/vms_pwrup_structs.h"


/*-h- VOID vms8_clr_stmts (s) ...................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "CLEAR DP VMS8"
 *
 *  SYNTAX:
 *  1.  "clear dp vms8 <ch_expr> fail flag[s]
 *
 *  REVISION HISTORY:
 *
 *  91-Feb-13   RTP     Added clear dp vms8 <ch_expr> fail flags
 *..............................................................................
 */
VOID vms8_clr_stmts (STMT *s)
    {
    /* E_LIST  *el_clr; */
    /* E_LIST  *el_tmp; */
    FP_LIST *fp_chan;
    FP_LIST *fp_clr;
    /* WORD     opcode; */
    
    fp_chan = dp_parse_chan (DP_VMS8_BD);
    
    /*
     *  CLEAR DP:   vms8 <ch_expr> fail flag[s]
     */

    if (found_id ("fail"))
        {
        if ((found_id ("flag")) || (found_id ("flags")))
            {
            fp_clr = tsc_build_fp (DP_VMS8_CLEAR_FAILS, (E_LIST *)NULL);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'flag' or 'flags'");
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'fail'");
    return;
    }

/*-h-   VOID vms8_conn_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    Already parsed "CONNECT DP VMS8"
 *
 *  SYNTAX:
 *  1.  "connect dp vms8 <ch_expr> to ipg <wexpr>"
 *  2.  "connect dp vms8 <ch_expr> source"
 *  3.  "connect dp vms8 <ch_expr> measure [to dut/source]"
 *  4.  "connect dp vms8 <ch_expr> rms converter to source +/-"
 *  5.  "connect dp vms8 <ch_expr> offset ref[erence] to (head_ret)/(dz)"
 *  6.  "connect dp vms8 <ch_expr> (measure clock)/(measure delay) to sync7"
 *  7.  "connect dp vms8 <ch_expr> measure delay to sync8"                  
 *  8.  "connect dp vms8 <ch_expr> pattern rate to sync9"
 *  9.  "connect dp vms8 <ch_expr> to fail line(s) <wexpr>/<set>"
 * 
 * 
 *  REVISION HISTORY:
 *
 *  93-Mar-03   RTP     Fixed syntax (9) above
 *  91-Feb-22   Lynn    Added syntax (6) through (9) above
 *  11-Oct-89   ALEX    Added syntax (4) and (5) above
 *
 *..............................................................................
 */
EXPORT VOID vms8_conn_stmts (STMT    *s)
    { 

    E_LIST  *el_conn; 
    E_LIST  *el_fail;
    FP_LIST *fp_chan;
    FP_LIST *fp_conn;

    WORD    no_cal_flg;
            
    el_conn = (E_LIST *)NULL;
    el_fail = (E_LIST *)NULL;
    fp_conn = (FP_LIST *)NULL;
    fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS8_BD);

    /*
     *  CONNECT DP VMS8 <CH_EXPR>:  to ipg <wexpr> ;
     */

    if (found (K_TO))
        {
        if (found_id ("ipg"))
            {
            el_conn = tsc_get_el (word_typ, DEFAULT_TC);

                fp_conn = tsc_build_fp (DP_VMS8_CONN_IPG, el_conn);
            }

    /*
     *  CONNECT DP VMS8 <CH_EXPR>:  to fail line(s) <wexpr>/<set>/<list> ;
     */

        else if (found_id ("fail") || found_id ("failure")) 
            {
            vms_conn_fail_lines ( s, fp_chan, (VMS8_FMTR_BIT) | VMS_CONN_BIT );
            return;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'fail' or 'ipg'");
        }
    /*
     *  CONNECT DP VMS8 <CH_EXPR>: source ;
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
                                "'dz', 'head_ret', or 'measure-'");
                fp_conn = tsc_build_fp (DP_VMS_OFFSET_REF_CON, el_conn);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'ref' or 'reference'");
            }
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'offset' or 'end of line'");
        else
            fp_conn = tsc_build_fp (DP_VMS8_CONN_SRC, (E_LIST *)NULL);
        }
    /*
     *  CONNECT VMS8 <CH_EXPR>: measure [to dut/source] ;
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

            fp_conn = tsc_build_fp (DP_VMS8_CONN_MEAS, el_conn); 
            }


    /*
     *  CONNECT VMS8 <CH_EXPR>:    ... /(measure delay) to sync7;
     *  CONNECT VMS8 <CH_EXPR>:    measure delay to sync8;
     */ 

        else if (found_id ("delay"))
            {
            need (K_TO);

            if (found_id ("sync7")) 
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS8_SYNC7_MD | VMS8_SYNC7_MSK);
                fp_conn = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_conn);  
                }
            else if (found_id ("sync8")) 
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS8_SYNC8 | VMS8_SYNC8_MSK);
                fp_conn = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_conn); 
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync7' or 'sync8'");
            }
    /*
     *  CONNECT VMS8 <CH_EXPR>:    (measure clock)/ ... to sync7;
     */ 

       else if (found (K_CLOCK) || found_id("clk"))
            {
            need (K_TO);

            if (found_id ("sync7"))
                {
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS8_SYNC7_MC | VMS8_SYNC7_MSK);
                fp_conn = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_conn);
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync7'");
            }
       else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'clk', 'clock', 'delay', 'to', or 'end of line'");

        else 
            {
            el_conn = tsc_fill_int_el (ST_WORD, DSP_CONNECT_TO_DUT);
            fp_conn = tsc_build_fp (DP_VMS8_CONN_MEAS, el_conn);
            }
        }

    /*
     *  CONNECT VMS8 <CH_EXPR>:    rms converter to source +/- ;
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
     *  CONNECT VMS8 <CH_EXPR>:    offset ref[erence] to (head_ret)/(dz);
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
                         "'dz' or 'head_ret'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'ref' or 'reference'");

        fp_conn = tsc_build_fp (DP_DSP_OFFSET_REF_CON, el_conn);
        }

    /*
     *  CONNECT VMS8 <CH_EXPR>:    pattern rate to sync9;
     */

    else if (found (K_PATTERN))
        {
        if (found_id ("rate"))
            {
            need (K_TO);

            if (found_id ("sync9"))
                el_conn = tsc_fill_int_el (ST_WORD, DP_VMS8_SYNC9 | VMS8_SYNC9_MSK);
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'sync9'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'rate'");

        fp_conn = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_conn);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'measure', 'offset', 'pattern', 'rms', 'source', or 'to'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_conn, fp_end);
    return;
    }

/*-h-   VOID vms8_dcon_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "disconnect dp vms8 <ch_expr> source"
 *  2.  "disconnect dp vms8 <ch_expr> measure"
 *  3.  "disconnect dp vms8 <ch_expr> rms converter"
 *  4.  "disconnect dp vms8 <ch_expr> sync"
 *  5.  "disconnect dp vms8 <ch_expr> from fail lines(s) <word>/<set>"
 *
 *  REVISION HISTORY:
 *  93-Mar-03   RTP     Fixed syntax (5) above
 *  91-Feb-22   Lynn    Added syntax (4) above
 *  12-Oct-89   ALEX    Added syntax (3) above
 *
 *..............................................................................
 */
EXPORT VOID vms8_dcon_stmts (STMT    *s)
    { 
    WORD    count;
    TEXT   *err_msg;
    WORD    sync_dconn;
    TEXT    txt_buf[MAX_ERR_SIZE];

    E_LIST  *el_dcon;
    FP_LIST *fp_dcon;
    FP_LIST *fp_chan;

    fp_dcon = (FP_LIST *)NULL;
    fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS8_BD);

    /*
     *  DISCONNECT VMS8 <CH_EXPR>:  source ;
     */

    if (found_id ("source"))
        fp_dcon = tsc_build_fp (DP_VMS8_DCONN_SRC, (E_LIST *)NULL);

    /*
     *  DISCONNECT VMS8 <CH_EXPR>:  measure ;
     */

    else if (found (K_MEASURE))
        fp_dcon = tsc_build_fp (DP_VMS8_DCONN_MEAS, (E_LIST *)NULL);

    /*
     *  DISCONNECT DP VMS8 <CH_EXPR>:     rms converter ;
     */

    else if (found_id ("rms"))
        {
        need_id ("converter");
        fp_dcon = tsc_build_fp (DP_DSP_RMS_DISCONNECT, (E_LIST *)NULL);
        }

    else if (found_id ("from"))
        {
    /*
     *  DISCONNECT DP VMS8 <CH_EXPR>:  from fail line(s) <wexpr>/<set> ;
     */

        if (found_id ("fail") || found_id ("failure")) 
            {
            vms_conn_fail_lines ( s, fp_chan, VMS8_FMTR_BIT );
            return;
            }
    /*
     *  DISCONNECT DP VMS8 <CH_EXPR>:     from sync[7..9] ;
     */

        else if (found_id ("sync"))
            {
            sync_dconn = VMS8_SYNC_MSK;
            el_dcon = tsc_fill_int_el (ST_WORD, sync_dconn);
            fp_dcon = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_dcon);
            }
        else
            {
            sync_dconn = 0xff00;

            do
                {
                if (found_id ("sync7"))       
                    {
                    if ((sync_dconn & VMS8_SYNC7_MSK) == sync_dconn )
                        p_error (MULT_OPTION, "sync7");

                    sync_dconn &= VMS8_SYNC7_MSK;
                    }
                else if (found_id ("sync8"))
                     {
                     if ((sync_dconn & VMS8_SYNC8_MSK) == sync_dconn)
                        p_error (MULT_OPTION, "sync8");
   
                     sync_dconn &= VMS8_SYNC8_MSK;
                     }
                else if (found_id ("sync9"))
                    {
                    if ((sync_dconn & VMS8_SYNC9_MSK) == sync_dconn)
                        p_error (MULT_OPTION, "sync9");

                    sync_dconn &= VMS8_SYNC9_MSK;
                    }
                else
                    {
                    if ( sync_dconn == 0xff00 )
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'sync', 'sync7', 'sync8', 'sync9', or 'fail'");
                    else if ( sync_dconn == ( 0xff00 & VMS8_SYNC7_MSK & VMS8_SYNC8_MSK & VMS8_SYNC9_MSK ))
                        p_error (ALL_OPTIONS, "disconnect sync");
                    else
                        {
                        txt_buf[0]  = (TEXT)0;
                        err_msg     = txt_buf;

                        count = ((sync_dconn & VMS8_SYNC8_MSK) != sync_dconn) ? 1 : 0;

                        if ((sync_dconn & VMS8_SYNC9_MSK) != sync_dconn)
                            count++;

                        if ((sync_dconn & VMS8_SYNC7_MSK) != sync_dconn )
                            {
                            strcat (err_msg, "'sync7'"); 
                            if ( count == 1 )
                                strcat (err_msg, " or "); 
                            }
                        if ((sync_dconn & VMS8_SYNC8_MSK) != sync_dconn)
                            {
                            strcat (err_msg, "'sync8'"); 
                            count--;
                            if ( count == 1 )
                                strcat (err_msg, " or "); 
                            }
                        if ((sync_dconn & VMS8_SYNC9_MSK) != sync_dconn)
                            {
                            strcat (err_msg, "'sync9'"); 
                            }

                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                        }
                    }
                }  while (found (O_COMMA));

            if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',' or 'end of line'");

            el_dcon = tsc_fill_int_el (ST_WORD, sync_dconn);
            fp_dcon = tsc_build_fp (DP_VMS8_SYNC_CTRL, el_dcon);
            }
        }


    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'from', 'measure', 'rms', or 'source'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_dcon, fp_end);
    return;
    }

/*-h-   VOID vms8_gate_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "GATE DP VMS8"
 *
 *  SYNTAX:
 *  1.  "gate dp vms8 <ch_expr> on/off"
 *
 *  REVISION HISTORY:
 *
 *..............................................................................
 */
EXPORT VOID vms8_gate_stmts (STMT   *s)
    {
    FP_LIST *fp_gate;
    FP_LIST *fp_chan;
    E_LIST  *el_gate;

    fp_gate = (FP_LIST *)NULL;
    fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS8_BD);

    /*
     *  GATE VMS8 <CH_EXPR>:  on/off
     */

    if (found_id ("on"))
        el_gate = tsc_fill_int_el (ST_WORD, 1);

    else if (found_id ("off"))
        el_gate = tsc_fill_int_el (ST_WORD, 0);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'off' or 'on'");

    fp_gate = tsc_build_fp (DP_VMS8_GATE_ON_OFF, el_gate);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_gate, fp_end);
    return;
    }

/*-h-   VOID vms8_load_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "LOAD DP VMS8"
 *
 *  SYNTAX:
 *  1.  "load dp vms8 <ch_expr> processor (data)/(pmem) adr <wexpr> with
 *         (<iexpr>)/(<wexpr>)/(<lwexpr>)/( (<fexpr>)/(<dexpr>) [max 1/16/512] ) /
 *         ( (<iarr>)/(<warr>)/(<lwarr>)/( (<farr>)/(<darr>) [max 1/16/512] )
 *           [from adr <wexpr>] [(for <lwexpr> points)/(through adr <wexpr>)] )
 *
 *  2.  "load dp vms8 <ch_expr> with nominal cal factors
 *
 *  3.  "load dp vms8 <ch_expr> pattern cal factors with <warray>
 *
 *  4.  "load dp vms8 <ch_expr> cal factors | with <warray> ^ from <filename> |
 *
 *  5.  removed
 *
 *  6.  "load dp vms8 <ch_expr> source with waveform <word_array> at page <word> ...
 *          address <word> [(for <word> points)/(through adr <word>)]
 *
 *  7.  "load dp vms8 <ch_expr> pattern cal factors for filter off/lp1m/lp2m/lp6p5m/lp8m
 *          t0 rate <float>
 *
 *  8.  "load dp vms8 <ch_expr> dynamic memory |lsb/msb| adr <lexpr> with <warray>
 *
 *  REVISION HISTORY:
 *
 *  12-Dec-89   ALEX    Changed value passed to driver in case of "max 1" from
 *                      0 to 0xffff.
 *..............................................................................
 */
EXPORT VOID vms8_load_stmts (STMT *s)
    {

    E_LIST  *el_adr;
    E_LIST  *el_array;
    E_LIST  *el_data;
    E_LIST  *el_filter;
    E_LIST  *el_filter_freq;
    E_LIST  *el_flags;
    E_LIST  *el_from_adr;
    E_LIST  *el_load;
    E_LIST  *el_max;
    E_LIST  *el_tmp;
    FP_LIST *fp_chan;
    FP_LIST *fp_load;


    WORD     flags   = NO;
    LEX_VAL  tk      = NO;
 
    el_adr      = (E_LIST *)NULL;
    el_data     = (E_LIST *)NULL;
    el_flags    = (E_LIST *)NULL;
    el_from_adr = (E_LIST *)NULL;
    el_load     = (E_LIST *)NULL;
    el_max      = (E_LIST *)NULL;
    el_tmp      = (E_LIST *)NULL;
    fp_chan     = (FP_LIST *)NULL;
    fp_load     = (FP_LIST *)NULL;

    /*
     *  LOAD DP VMS8:  <ch_expr> ... ;
     */

    fp_chan = dp_parse_chan (DP_VMS8_BD);

    /*
     *  LOAD DP VMS8 <CH_EXPR> pattern cal factors with <warray>
     */

    if (found (K_PATTERN))
        {
        need_id ("cal");
        need_id ("factors");

        if (found_id ("with"))
            {
            el_array          = tsc_get_el (wd_array_typ, DEFAULT_TC);
            el_array->flags   = BLK_DATA;

            el_max          = tsc_fill_int_el ( ST_INTEGER,
                    ( el_array->expr->typ.dim->hi * el_array->expr->typ.dim->size ) );
            fp_load         = tsc_build_fp (DP_VMS8_LOAD_PAT_CAL, el_max);
            tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_load, fp_end);
            return;
            }
        else if (found (K_FOR))
            {
            need_id ("filter");
            if (found_id ("lp"))
                {
                el_filter = tsc_fill_int_el ( ST_WORD, V_HR_S_LP );
                el_filter_freq = tsc_get_el ( float_typ, DEFAULT_TC );
                tsc_append_el (&el_filter, el_filter_freq);

                need_id ("t0");
                need_id ("rate");
                el_max = tsc_get_el (float_typ, DEFAULT_TC);

                tsc_append_el (&el_filter_freq, el_max);
                tsc_build_and_append_fp (&fp_load, DP_VMS8_LD_PAT_CALS_AU, el_filter);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_load, fp_end);
                }
            else
                {
                if (found_id ("off"))
                    el_filter = tsc_fill_int_el (ST_WORD, SRC_LPF_OFF);

                else if (found_id ("lp8m"))
                    el_filter = tsc_fill_int_el (ST_WORD, SRC_LPF_8M);

                else if (found_id ("lp6p5m"))
                    el_filter = tsc_fill_int_el (ST_WORD, SRC_LPF_6R5M);

                else if (found_id ("lp2m"))
                    el_filter = tsc_fill_int_el (ST_WORD, SRC_LPF_2M);

                else if (found_id ("lp1m"))
                    el_filter = tsc_fill_int_el (ST_WORD, SRC_LPF_1M);

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'off', 'lp', 'lp8m', 'lp6p5m', 'lp2m', or 'lp1m'");

                need_id ("t0");
                need_id ("rate");
                el_max = tsc_get_el (float_typ, DEFAULT_TC);

                tsc_append_el (&el_filter, el_max);
                tsc_build_and_append_fp (&fp_load, DP_VMS8_LD_PAT_CALS_AU, el_filter);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_load, fp_end);
                }
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'for' or 'with'");
        }

    else
        vms_load_common( s, fp_chan, DP_VMS8_BD, "'cal', 'pattern', 'processor', 'source', or 'with'" );

    }

/*-h-   VOID vms8_meas_stmts (s) ...............................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "measure dp vms8 <ch_expr> rms converter into <integer>
 *
 *..............................................................................
 */
EXPORT VOID vms8_meas_stmts (STMT    *s)
    { 

    E_LIST  *el_meas;
    FP_LIST *fp_meas;
    FP_LIST *fp_chan;
    LVAL     lval_meas;

    el_meas = (E_LIST *)NULL;
    fp_meas = (FP_LIST *)NULL;
    fp_chan = (FP_LIST *)NULL;

    fp_chan = dp_parse_chan (DP_VMS8_BD);

    need_id ("rms");
    need_id ("converter");
    need_id ("into");
    get_lval (&integer_typ, &lval_meas, DEFAULT_TC);
    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_meas);

    fp_meas = tsc_build_fp (DP_DSP_RMS_MEASURE, el_meas);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_meas, fp_end);
    }


/*-h-   VOID vms8_read_stmts (s, fp_chan) .......................................
 *
 *      STMT    *s          - the statement that is parsed
 *      FP_LIST *fp_chan;
 *
 *  NOTE:  1. ALREADY PARSED:   "READ DP VMS8 <CH_EXPR>"
 *         2. In statement (4) even though we pick up a <wexpr> in parsing the
 *            "... through adr <wexpr> ..." we pass in the action packet an
 *            <lexpr>.
 *
 *  SYNTAX:
 *  1.  "read dp vms8 <ch_expr> (reg)/(smem)/(dmem) [(r818)/(l818)] (msb)/(lsb)
 *       [(incr)/(decr)/(hold)] adr <lexpr> [packed <wexpr>] mem width <wexpr>
 *       data width <wexpr> (into <wexpr>)/([for <wexpr> times] into <warray>)/
 *       ([for <wexpr> times] seq into <warray>)"
 *  2.  "read dp vms8 <ch_expr> processor run status into <boolexpr>"
 *  3.  "read dp vms8 <ch_expr> processor error status into <boolexpr>"
 *  4.  "read dp vms8 <ch_expr> (results)/(pmem) from adr <wexpr> into (<bexpr>)/
 *       ( (<iexpr>)/(<wexpr>)/(<lwexpr>)/( (<fexpr>)/(<dexpr>) [max 1/16/512] )
 *         [fail into <bexpr>] ) /
 *       ( (<barray>)/(<iarr>)/(<warr>)/(<lwarr>)/( (<farr>)/(<darr>)
 *       [max 1/16/512] ) [fail into <barray>] ) [from adr <wexpr> [by <wexpr>]]
 *       [(for <lexpr> [by <wexpr>] points)/(through adr <wexpr>)])"
 *  5.  "read dp vms8 <ch_expr> cal adc into <integer>"
 *  6.  "read dp vms8 <ch_expr> source waveform page <word> from address <word>
 *          [(for <word> points)/(through adr <word>)] into <word_array>
 *  7.  "read dp vms8 <ch_expr> fail flag(s) (<boolexpr>)/(<wexpr>)
 *  8.  "read dp vms8 <ch_expr> source gain [for state <wexpr>] sampled at <float>
 *          (spectrum/mag spectrum) into <farray>
 *  9.  "read dp vms8 <ch_expr> source gain [for state <wexpr>] sampled at <float>
 *          for frequency <float> into <float>
 * 10.  "read dp vms8 <ch_expr> source offset [for state <wexpr>] into <float>
 * 11.  "read dp vms8 <ch_expr> source range [for state <wexpr>] into <float>
 * 12.  "read dp vms8 <ch_expr> source delay [for state <wexpr>] for
 *          |gaussian/lp1m/lp2m/lp6p5m/lp8m| into <float>
 * 13.  "read dp vms8 <ch_expr> measure gain [for state <wexpr>] sampled at <float>
 *          (spectrum/mag spectrum) into <farray>
 * 14.  "read dp vms8 <ch_expr> measure gain [for state <wexpr>] sampled at <float>
 *          for frequency <float> into <float>
 * 15.  "read dp vms8 <ch_expr> measure offset [for state <wexpr>] into <float>
 * 16.  "read dp vms8 <ch_expr> measure range [for state <wexpr>] into <float>
 * 17.  "read dp vms8 <ch_expr> measure delay [for state <wexpr>] for
 *          |gaussian/lp1m/lp2m/lp6p5m/lp8m| into <float>
 * 18.  "read dp vms8 <ch_expr> dynamic memory |lsb/msb| adr <lexpr> into <warray>
 *
 *  REVISION HISTORY: (Most Recent First)
 *  11-Mar-91   lynn    Added syntax for statement 7.
 *  14-Sep-90   yur     Added parsing of statement 5.
 *
 *  06-Dec-89   ALEX    Added parsing of statement 4.
 *..............................................................................
 */
EXPORT VOID vms8_read_stmts (STMT *s, FP_LIST *fp_chan)
    { 

    E_LIST  *el_read;
    E_LIST  *el_tmp;
    E_LIST  *el_data_type;
    E_LIST  *el_state;
    FP_LIST *fp_read;

    WORD     mem_type = 0;

    el_data_type = (E_LIST *)NULL;
    el_read = (E_LIST *)NULL;
    el_state = (E_LIST *)NULL;
    el_tmp = (E_LIST *)NULL;
    fp_read = (FP_LIST *)NULL;

    /*
     *  READ DP VMS8 <CH_EXPR>:    source spectrum [ for state <> ] into < array >
     */

    if (found_id ("source"))
        {
        if ( read_vms_gain_ofst_rng_dly ( s, fp_chan, DSP_SOURCE_CLK ) )
            return;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'attenuation', 'attenuations', 'delay', 'offset', 'range', or 'waveform'");
        }
    else
        vms_read_common( s, fp_chan, DP_VMS8_BD,
            "'cal', 'dmem', 'measure', 'pmem' 'processor', 'reg', 'results', 'smem', 'source', 'vmshr', or 'vmshs'");

    return;
    }


/*-h- VOID vms8_reset_stmts (s) ...................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  NOTE:    ALREADY PARSED:    "RESET DP VMS8"
 *
 *  SYNTAX:
 *  1.  "reset dp vms8 <ch_expr> function indices
 *
 *  REVISION HISTORY:
 *
 *  91-Feb-11   RTP     Added syntax 'reset dp vms8 <ch_expr> function indices
 *
 *..............................................................................
 */
VOID vms8_reset_stmts (STMT    *s)
    {
    /* E_LIST  *el_clr; */
    FP_LIST *fp_chan;
    FP_LIST *fp_clr;
    
    fp_chan = dp_parse_chan (DP_VMS8_BD);
    
    /*
     *  RESET DP:   vms8 <ch_expr> function indices
     */

    need (K_FUNCTION);
    need_id ("indices");

    fp_clr = tsc_build_fp (DP_VMS8_RESET_FCT_IDX, (E_LIST *)NULL);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_clr, fp_end);

    return;
    }


/*-h-   VOID vms8_set_stmts (s, fp_chan) .......................................
 *
 *      STMT        *s          - the statement that is parsed
 *      FP_LIST     *fp_chan    - function packet for the chan expr
 * 
 *  SYNTAX:
 *  1.  "set dp vms8 <ch_expr> reg/smem/dmem [r818/l818] msb/lsb [incr/decr/
 *       hold] adr <lexpr> [packed <wexpr>] mem width <wexpr> data width <wexpr>
 *       (to <wexpr>)/([for <wexpr> times] to <w_array>)/([for <wexpr> times]
 *       seq to <w_array>)"
 *  2.  "set dp vms8 <ch_expr> source to [max <fexpr>]/
 *                                       [common mode <fexpr>]/
 *                                       [mix bus on/off]]  {[],...,[]}"
 *  3.  "set dp vms8 <ch_expr> source to ([balanced]/[single ended+/-)/
 *                                       ([impedance z50/z75])/
 *                                       ([gaussian on/off]])/
 *                                       ([filter lp1m/lp2m/lp6p5m/lp8m
 *                                                /off])  {[],...,[]}"
 *  4.  "set dp vms8 <ch_expr> measure to ([balanced]/[single ended+/-)/
 *                                        ([impedance z50/z75/hiz])/
 *                                        ([filter lp1m/lp2m/lp6p5m/lp8m
 *                                                 /off])
 *                                        ([termination to balanced/ground/
 *                                          /offset source])  {[],...,[]}"
 *  5.  "set dp vms8 <ch_expr> measure to [max <fexpr>]/
 *                                        [offset <fexpr>]  {[],...,[]}"
 *  6.  "set dp vms8 <ch_expr> head register <word1> to <word2>
 *                                                       [ with mask <word3> ]"
 *  7.  "set dp vms8 <ch_expr> source to uncal common mode <integer>"
 *  8.  "set dp vms8 <ch_expr> measure to uncal common mode <integer>" 
 *  9.  "set dp vms8 <ch_expr> source to [luma <float>] ...
 *                                          [,chroma <float>] ...
 *                                              [,alignment freq <float>]
 * 10.  "set dp vms8 <ch_expr> mode to <mode>"
 * 11.  still need "set dp vms8 <ch_expr> source waveform page to <word>" !!!
 *
 *  REVISION HISTORY:
 *  91-Mar-08   RTP     Added statement 9.
 *  14-Sep-90   yur     Added statements 6, 7, 8.
 *
 *  10-Oct-89   ALEX    Added Function Packet "fp_cal" for statements:
 *                      "set dp vms8 <chan_id> source/measure to ...".
 *
 *..............................................................................
 */
EXPORT VOID vms8_set_stmts (STMT *s, FP_LIST *fp_chan)
    {

    E_LIST  *el_mode;
    FP_LIST *fp_cal;
    FP_LIST *fp_ccc;
    FP_LIST *fp_mode_class;
    FP_LIST *fp_mode;
    WORD     mem_type;

    fp_mode = (FP_LIST *)NULL;
    fp_cal = (FP_LIST *)NULL;
    fp_ccc = (FP_LIST *)NULL;
    fp_mode_class = (FP_LIST *)NULL;
    el_mode = (E_LIST *)NULL;

    /*
     *  SET DP VMS8 <CH_EXPR>:     reg/smem/dmem/ ... ;
     */

    if (dp_found_memory_options (&mem_type))
        dp_form_set_memory (s, fp_chan, mem_type);

    /*
     *  SET DP VMS8 <CH_EXPR>: source ... ;
     */

    else if (found_id ("source"))
        {
        if ( vms_set_source ( s, fp_chan, DP_VMS8_BD ) )
            return;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'clk', 'clock', 'to', or 'waveform'");
        }

    /*
     *  SET DP VMS8 <CH_EXPR>:     measure ... ;
     */

    else if (found (K_MEASURE))
        {
        if ( vms_set_measure ( s, fp_chan, DP_VMS8_BD ) )
            return;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'clock', 'clk', 'dac', or 'to'");
        }

    /*
     *  SET ... head | hr register <word> to <integer/lword> [ with mask <integer/lword> ] |
     *               | [ hs ] register <word> to <word> [ with mask <word> ]               |
     */

    else if (found_id ("head"))
        vms_set_head ( s, fp_chan, DP_VMS8_BD );

    /*
     *  SET ... formatter register <word> to <word2> [ with mask <word3> ]
     */

    else if (found_id ("formatter"))
        vms_set_formatter_reg_to ( s, fp_chan, DP_VMS8_BD );

    /*
     *  SET ... TO type <vmshr/vmshs>;
     */

    else if ( found (K_TO))
        vms_set_to ( s, fp_chan, VMS8_FMTR_BIT );

    /*
     *  SET ... MODE TO <mode>;
     */

    else if ( found (K_MODE))
        {
        need (K_TO);

        el_mode = tsc_get_el (int_str_typ, DEFAULT_TC);
        if (el_mode->expr->typ.base_typ == ST_STRING)
            if (el_mode->expr->e_type != L_SCON)
                p_error (GENERIC,
                        "String variable found where string constant expected.");

        fp_mode_class = fill_fp ( 2, (E_LIST *)NULL );

        /* typ.base_typ is currently defined as an LWORD.  fill_fp() takes an
         * LCOUNT as its first parameter.  Since they are the same size, I'm
         * leaving it alone
         */
        fp_mode = fill_fp (el_mode->expr->typ.base_typ, el_mode);

        fp_ccc = tsc_build_fp (TM_SET_DP_VMS8_MODE, (E_LIST *)NULL);
        s->typ.write_ap.device     =  TM_SET_DP_VMS8_MODE;
        check_cadence_dev( s, TM_SET_DP_VMS8_MODE );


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
                 "'dmem', 'head', 'measure', 'mode', 'reg', 'smem', or 'source'");

    return;
    }
