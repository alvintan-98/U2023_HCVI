/*******************************************************************************
 * dp_eval_subs.c - Parser, clause evaluator subroutines for LTX2 DP statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  DP_EVAL_SUBS.C  - Clause evaluator subroutines for LTX2 DP statements. 
 *
 *      EXPORT  E_LIST  *dp_eval_clk_args ()            
 *      EXPORT  E_LIST  *dp_eval_cmp_a_b ()
 *      EXPORT  E_LIST  *dp_eval_cmp_definition ()            
 *      EXPORT  E_LIST  *dp_eval_cmp_fmt ()
 *      EXPORT  E_LIST  *dp_eval_cmp_mode ()            
 *      EXPORT  E_LIST  *dp_eval_control_opt ()         
 *      EXPORT  E_LIST  *dp_eval_drv_a_b ()
 *      EXPORT  E_LIST  *dp_eval_drv_definition ()            
 *      EXPORT  E_LIST  *dp_eval_drv_fmt ()
 *      EXPORT  E_LIST  *dp_eval_drv_mode ()            
 *      EXPORT  E_LIST  *dp_eval_data_options ()        
 *      EXPORT  E_LIST  *dp_eval_for_n_times ()
 *      EXPORT  E_LIST  *dp_eval_format ()
 *      EXPORT  E_LIST  *dp_eval_load_args ()
 *      EXPORT  E_LIST  *dp_eval_marker_list ()         
 *      EXPORT  E_LIST  *dp_eval_packed_and_width ()
 *      EXPORT  E_LIST  *dp_eval_primative_adr ()
 *      EXPORT  E_LIST  *dp_eval_primative_xfer ()
 *      EXPORT  E_LIST  *dp_eval_ref ()
 *      EXPORT  E_LIST  *dp_eval_static_args ()
 *      EXPORT  E_LIST  *dp_eval_stat_drv ()            
 *      EXPORT  E_LIST  *dp_eval_stat_cmp ()            
 *      EXPORT  E_LIST  *dp_eval_static_mode ()         
 *      EXPORT  E_LIST  *dp_eval_t_list (pass1_bool)
 *      EXPORT  E_LIST  *dp_eval_tristate_args ()
 *      EXPORT  E_LIST  *dp_eval_tri_args ()            
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  16-May-94	bsa	Fixed some minor problems with types like the 
 *			difference between NULL and zero to make the gnu
 *			compiler happy.
 *  08-Jun-93	Dan	Modified dp_eval_marker_list() to optionally allow 
 *			either a comma (',') or a space (' ') as the 
 *			delimiter between markers.  This was done to aid the 
 *			Device Tool parsing. (spr #4159)
 *  05-Nov-91   judd	ANSI Task Force
 *  01-Nov-91   Wendy   added include/streq.h
 *  31-Oct-91   Wendy   fixed dp_eval_stat_cmp there were two K_FLOAT options
 *  23-Apr-91   Ken     fixed minor bug in dp_eval_stat_cmp
 *  11-Mar-91   Wendy   Added   *dp_eval_drv_definition (), *dp_eval_cmp_definition (),
 *                      DP_QUICK "set dp chan<> static definition ..."  statement
 *  06-Mar-91   Wendy   Added   *dp_eval_stat_drv (), *dp_eval_stat_cmp (),
 *                      *dp_eval_marker_list ()
 *                      DP_QUICK "set dp chan<> static definition ..."  statement
 *  05-Mar-91   Wendy   Added  *dp_eval_static_mode() for
 *                      DP_QUICK "set dp chan<> driver ..."  statement
 *  26-Feb-91   Wendy   Added  *dp_eval_data_options(), *dp_eval_tri_args (which_ppf)
 *                      *dp_eval_drv_mode (which_ppf), *dp_eval_control_opt(),
 *                      *dp_eval_cmp_mode (which_ppf) for
 *                      DP_QUICK "set dp chan<> config..."  statement
 *  25-Feb-91   Wendy   Added  *dp_eval_clk_args() for DP_QUICK "set dp chan<> config 
 *                      statement"
 *  01-Oct-90   JHP     changed size of txt_buf to MAX_ERR_SIZE (ltx2.h)
 *  11-Jan-90   ALEX    Wrote routines dp_eval_cmp_a_b() and dp_eval_drv_a_b()
 *                      to replace 4 routines dp_eval_?*_a(), dp_eval_?*_b(),
 *                      and altered dp_eval_load_args(), dp_eval_static_args()
 *                      and dp_eval_tristate_args() to reflect new syntax.
 *  10-Jan-90   ALEX    Removed the two WORDs from the action packet (one for a
 *                      and one for b) that refer to the "load <arg>" option as
 *                      this is no longer a valid option in the routines :
 *                      dp_eval_cmp_a(), dp_eval_cmp_b(), dp_eval_drv_a() and
 *                      dp_eval_drv_b().
 *                      tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_LOAD_NC);
 *  09-Jan-90   ALEX    Replaced DP_SET_MODE_DONT_CARE by DP_SET_MODE_LOAD_NC,
 *                      for the 'load <arg>' in the action packet in routines
 *                      "dp_eval_cmp_a()", "dp_eval_cmp_b()", "dp_eval_drv_a()"
 *                      and "dp_eval_drv_b()".
 *  03-Jan-90   ALEX    Included "include/dp_chan_registers.h".
 *  10-Nov-89   ALEX    Added "[optional markers]" as an option for
 *                      "... driver on ..." only, and fixed action packet to be
 *                      of constant size as was expected.
 *  01-Mar-89   DAW     Changed TSC_OPT_ERR to TSC_OPT .
 *  16-Jan-89   DAW     Added dp_eval_static_args ().
 *  05-Jan-89   DAW     Fixed calls of tsc_get_and_append_el to include 
 *                          type checking flags.
 *  04-Jan-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                          flags.
 *  22-Dec-88   DAW     Added dp_eval_cmp_fmt () and dp_eval_drv_fmt ().
 *  20-Dec-88   DAW     Added dp_eval_format ().
 *  07-Dec-88   DAW     Changed dp_eval_packed_of_size ()to
 *                          dp_eval_packed_and_width ().
 *  26-Nov-88   DAW     Added   dp_eval_for_n_times (),
 *                              dp_eval_packed_of_size (),  and
 *                              dp_eval_primative_adr ().
 *  26-Aug-88   DAW     Created file.
 *                      Moved 'eval' subroutines from DP_SUBS.C.
 *******************************************************************************
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/dp_eval_subs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/globals.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/dp_fcttab.h"
#include "include/dp_chan_registers.h"
#include "include/dp_ap_const.h"
#include "include/dp_subs.h"
#include "include/streq.h"


/*-h- E_LIST *dp_eval_clk_args () ..............................................
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> config to ...
 *       drv_a/drv_b [xtal] clock format"
 *
 *  PART OF SYNTAX IT PARSES:
 *  " (no_change/clkhi12/clklo12/clkhi34/clklo34/
 *                             clkhi1234/clklo1234/)"
 *  REVISION HISTORY:                                                            
 *  25-Feb-91   wendy    Altered code to reflect above syntax.   DP_QUICK       
 *.............................................................................
 */
E_LIST *dp_eval_clk_args (void)
    {
    E_LIST  *el_clock; 
    WORD     format_arg = NO;

    el_clock = (E_LIST *)NULL;

    if (found_id ("no_change"))
        format_arg = DP_CLK_NOCHANGE;

    else if (found_id ("clkhi12"))
        format_arg = DP_CLK_CLKHI12;
   
    else if (found_id ("clklo12"))
        format_arg = DP_CLK_CLKLO12;
   
    else if (found_id ("clkhi34"))
        format_arg = DP_CLK_CLKHI34;
   
    else if (found_id ("clklo34"))
        format_arg = DP_CLK_CLKLO34;
   
    else if (found_id ("clkhi1234"))
        format_arg = DP_CLK_CLKHI1234;
   
    else if (found_id ("clklo1234"))
        format_arg = DP_CLK_CLKLO1234;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'no_change', 'clkhi12' (34)(1234), or 'clklo12' (34)(1234)");
   
    el_clock = tsc_fill_int_el (ST_WORD, format_arg);

    return (el_clock);
    }


/*-h- E_LIST *dp_eval_cmp_a_b (btype) ..........................................
 *
 *    WORD btype;     The board type
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> mode to [load ...] [muxed/unmuxed] { [and/,
 *       (drv_a/drv_b ... and/,) cmp_a/cmp_b"
 *
 *  SYNTAX IT PARSES:
 *  "[edge]/[window]/[doublet] [no fail]"
 *..............................................................................
 */
E_LIST *dp_eval_cmp_a_b (WORD btype)
    {
    E_LIST  *el_cmp;
    WORD     fmt_a = NO;

    el_cmp = tsc_fill_int_el(ST_WORD, btype);

    if (found_id ("edge"))
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_EDGE);

    else if (found_id ("window"))
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_WINDOW);

    else if (found_id ("doublet"))
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_DOUBLET);

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'edge', 'window', or 'doublet'");

    if (found_id ("no"))
        {
        need_id ("fail");
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_NO_FAIL);
        }
    else
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_SET_MODE_DONT_CARE);

    return (el_cmp);
    }

/*-h- E_LIST *dp_eval_cmp_definition (which_ppf).................................
 *                                                                              :
 *    which_ppf: which side a or b                                              :
 *                                                                              :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> static definition to ...                             :
 *    cmp_a/b:                                                                  :
 *                                                                              :
 *                                                                              :
 *  PART OF SYNTAX IT PARSES:                                                   :
 *  [format cmp_fmt [with]] [marker[s] t1[,..t8] masked/enabled]                :
 *  [source cpm/dpm/shift/lssd/serial/share/share_d/share_d[d]_da/              :
 *        share_d[d]_mask]                                                      :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  11-Mar-91   wendy    Altered code to reflect above syntax.  DP_QUICK        :
 *                                                                              :
 *..............................................................................:
 */
E_LIST *dp_eval_cmp_definition (WORD which_ppf)
    {
    E_LIST  *el_cmp, *el_marker, *el_fmt, *el_source; 
    WORD    flag = NO;
    WORD    format_flag = NO;
    WORD    with_flag   = NO;
    WORD    marker_flag = NO;
    WORD    source_flag = NO;
    WORD    source_opt  = NO;

    el_cmp = el_fmt = el_marker = el_source = (E_LIST *)NULL;

    el_cmp = tsc_fill_int_el(ST_WORD, which_ppf);
    tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_CMP_MODE);

    if (found_id("format"))
        {
        format_flag= YES;
        flag |=STATIC_FORMAT;
        el_fmt  = dp_eval_stat_cmp (which_ppf);
        if (found_id ("with"))
            with_flag = YES;
        }

    if (found_id("marker") || found_id("markers"))
        {
        flag |=STATIC_MARKERS;
        marker_flag = YES;
        el_marker = dp_eval_marker_list (which_ppf);
        }
    if (found_id ("source"))
        {
        flag |=STATIC_SOURCE;
        source_flag= YES;
        if (found_id ("dpm"))
            source_opt = DP_STATIC_MODE_SRC_DPM;

        else if (found_id ("cpm"))
            source_opt = DP_STATIC_MODE_SRC_CPM;

        else if (found_id ("serial"))
            source_opt = DP_STATIC_MODE_SRC_SERIAL;

        else if (found_id ("share") || found_id ("share_d"))
            source_opt = DP_STATIC_MODE_SRC_SHARE;

        else if (found_id ("share_dd_da") || found_id ("share_d_da") ||
                found_id ("share_dd_mask") || found_id ("share_d_mask"))
            source_opt = DP_STATIC_MODE_SRC_SH_D_DA;

        else if (found_id ("shift") || found_id ("lssd"))
            source_opt = DP_STATIC_MODE_SRC_SHIFT;

/*****      NOT IMPLEMENTED YET !!!!!!!!!!!!
******        else if (found_id ("apg"))
******              source_opt = DP_STATIC_MODE_SRC_APG;
********/          

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'dpm','cpm','serial','share[_d]','shift','lssd','share_d[d]_da' or 'share_d[d]_mask'");
        }

    if (!format_flag && !source_flag && !marker_flag) 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'format', 'marker[s]' or 'source'");

    if (!format_flag)
        tsc_fill_and_append_int_el (&el_fmt, ST_WORD, 0);

    if (!marker_flag)
        tsc_fill_and_append_int_el (&el_marker, ST_WORD, 0);

    el_source = tsc_fill_int_el(ST_WORD, source_opt);
    tsc_fill_and_append_int_el (&el_cmp, ST_WORD, flag);
    tsc_append_el (&el_cmp, el_fmt);
    tsc_append_el (&el_cmp, el_marker);
    tsc_append_el (&el_cmp, el_source);

    return (el_cmp);
    }



/*-h- E_LIST *dp_eval_cmp_fmt () ...............................................
 *                                                                             :
 *      Parses compare format statement clause for the 'Set dp chan <ch_expr>  :
 *      cmp_a ...' test statement.                                             :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_cmp_fmt (void) 
    {
    WORD    cmp_fmt;
    E_LIST  *el_cmp;


    /*
     *  SET DP ... CMP_A/B:     no_fail/.../idata_transition ... ;
     */

    if (found_id ("no_fail"))
        cmp_fmt = DP_STATIC_MODE_CFMT_NO_FAIL;

    else if (found_id ("float"))
        cmp_fmt = DP_STATIC_MODE_CFMT_FLOAT;

    else if (found_id ("logic"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOGIC;

    else if (found_id ("logic_float"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOGIC_FLOAT;

    else if (found_id ("hi"))
        cmp_fmt = DP_STATIC_MODE_CFMT_HIGH;

    else if (found_id ("lo"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOW;

    else if (found_id ("data"))
        cmp_fmt = DP_STATIC_MODE_CFMT_DATA;

    else if (found_id ("idata"))
        cmp_fmt = DP_STATIC_MODE_CFMT_IDATA;

/**************   REMOVED UNTIL WE KNOW WHAT A DOUBLET IS
 *
 *    else if (found_id ("data_ts"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_DATA_TS;
 *
 *  else if (found_id ("idata_ls"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_IDATA_LS;
 *
 *   else if (found_id ("its_data"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_ITS_DATA;
 *
 *   else if (found_id ("idata_hi"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_IDATA_HIGH;
 *
 *   else if (found_id ("data_transition"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_DATA_XITION;
 *
 *   else if (found_id ("idata_transition"))
 *       cmp_fmt = DP_STATIC_MODE_CFMT_IDATA_XITION;
 */
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "compare format specification");

    el_cmp = tsc_fill_int_el (ST_WORD, cmp_fmt);
    return (el_cmp);
    }

/*-h- E_LIST *dp_eval_cmp_mode (which_ppf) ..........................................
 *
 *  WORD    which_ppf;    which ppf a or b , (cmp_a or cmp_b)
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> config[uration] to ...
 *       cmp_a/cmp_b "
 *
 *  SYNTAX IT PARSES:
 *
 *        edge/window
 *
 *      NOTE: doublet mode will go here when implemented.
 *
 *  REVISION HISTORY:                                                           
 *  26-Feb-91   wendy    Altered code to reflect above syntax.     DP_QUICK     
 *..............................................................................
 */
E_LIST *dp_eval_cmp_mode (WORD which_ppf) 
    {
    E_LIST  *el_cmp;
    E_LIST  *el_tmp;

    WORD    drv_mode;

    drv_mode = NO;

    el_cmp = el_tmp = (E_LIST *)NULL;
    el_cmp = tsc_fill_int_el(ST_WORD, which_ppf);


    if (found_id ("edge"))
        {
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_EDGE_COMPARE_MODE);
        el_tmp = dp_eval_data_options(drv_mode);
        tsc_append_el (&el_cmp, el_tmp);
        }

    else if (found_id ("window"))
        {
        tsc_fill_and_append_int_el (&el_cmp, ST_WORD, DP_WINDOW_COMPARE_MODE);
        el_tmp = dp_eval_data_options(drv_mode);
        tsc_append_el (&el_cmp, el_tmp);
        }

    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'edge' or 'window'");

    return (el_cmp);
    }
/*-h- E_LIST *dp_eval_control_opt () ..........................................
 *                                                                             :
 *                                                                             :
 *                                                                             :
 *  ALREADY PARSED:                                                            :
 *  "set dp chan <chan_id> config to drv_a/b ... or cmp_a/b ...                :
 *  [two bit.../invert ...]                                                    :
 *                                                                             :
 *  SYNTAX IT PARSES:                                                          :
 *  "with pattern/static control [except for (source/markers/format) {and}]"   :
 *                                                                             :
 *  REVISION HISTORY:                                                          : 
 *  26-Feb-91   wendy    Altered code to reflect above syntax.      DP_QUICK   : 
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_control_opt (void) 
    {
    E_LIST   *el_control;
    WORD    control_opt = PATTERN_CONTR;   /** default**/
    WORD    format_flag = NO;
    WORD    source_flag = NO;
    WORD    marker_flag = NO;

    el_control = (E_LIST *)NULL;

    if (found_id ("with"))
        {
        if (found (K_PATTERN))
            {
            need_id("control");
            if (found_id ("except"))
                {
                need(K_FOR);
                do
                    {
                    if (found_id ("format"))
                        {
                        if (format_flag)
                            p_error (MULT_OPTION, "except for format");
                        else if(source_flag && marker_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_FORMAT;
                            format_flag = YES;
                            }
                        }
                    else if (found_id ("markers"))
                        {
                        if (marker_flag)
                            p_error (MULT_OPTION, "except for markers");
                        else if(source_flag && format_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_MARKERS;
                            marker_flag = YES;
                            }
                        }
                    else if (found_id ("source"))
                        {
                        if (source_flag)
                            p_error (MULT_OPTION, "except for source");
                        else if(marker_flag && format_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_SOURCE;
                            source_flag = YES;
                            }
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "'format','source' or 'markers'");

                    } while (found(K_AND));
                } /*** end of except ****/
            } /**** end of pattern ****/

        else if (found (K_STATIC))
            {
            control_opt = STATIC_CONTR;
            need_id("control");
            if (found_id ("except"))
                {
                need(K_FOR);
                do
                    {
                    if (found_id ("format"))
                        {
                        if (format_flag)
                            p_error (MULT_OPTION, "except for format");
                        else if(source_flag && marker_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_FORMAT;
                            format_flag = YES;
                            }
                        }
                    else if (found_id ("markers"))
                        {
                        if (marker_flag)
                            p_error (MULT_OPTION, "except for markers");
                        else if(source_flag && format_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_MARKERS;
                            marker_flag = YES;
                            }
                        }
                    else if (found_id ("source"))
                        {
                        if (source_flag)
                            p_error (MULT_OPTION, "except for source");
                        else if(marker_flag && format_flag)
                            p_error (MULT_OPTION, "two except for ...");
                        else
                            {
                            control_opt ^= EXCEPT_SOURCE;
                            source_flag = YES;
                            }
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                  "'format','source' or 'markers'");

                    } while (found(K_AND));
                } /*** end of except ****/
            }   /*** end of static ****/

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'pattern' or 'static'");
        }

    el_control = tsc_fill_int_el (ST_WORD, control_opt);

    return (el_control);
    }

/*-h- E_LIST *dp_eval_drv_a_b (btype) ..........................................
 *
 *  WORD    btype;    The board type
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> mode to [load ...] [muxed/unmuxed] { [and/,
 *       (cmp_a/cmp_b ... and/,) drv_b/drv_a"
 *
 *  SYNTAX IT PARSES:
 *  "(tristate arz/frz/nrz/nrz4/active_0/active_1) / (driver (on [optional
 *   markers])/off) / (static format [xtal] (high/hi)/(low/lo)/clkhi12/clklo12/
 *   clkhi34/clklo34/clkhi1234/clklo1234/)"
 *..............................................................................
 */
E_LIST *dp_eval_drv_a_b (WORD btype)
    {

    E_LIST  *el_drv;
    E_LIST  *el_tmp;

    el_drv = el_tmp = (E_LIST *)NULL;

    el_drv = tsc_fill_int_el(ST_WORD, btype);

    if (found_id ("driver"))
        {
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_SET_MODE_DRIVER);

        if (found_id ("on"))
            {
            if (found_id ("optional"))
                {
                need_id ("markers");
                tsc_fill_and_append_int_el (&el_drv, ST_WORD,
                                            DP_SET_MODE_DRV_ON_OPT_MRK);
                }
            else if ( (next_tok () == K_AND) || (next_tok () == O_COMMA) || 
                      (found (L_EOL)) )
                {
                tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_SET_MODE_DRV_ON);
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'optional', 'and', ',' or 'end of line'");
            }
        else if (found_id ("off"))
            tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_SET_MODE_DRV_OFF);
        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on', or 'off'");
        }

    else if (found_id ("tristate"))
        {
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_SET_MODE_TRISTATE);
        el_tmp = dp_eval_tristate_args ();
        tsc_append_el (&el_drv, el_tmp);
        }

    else if (found (K_STATIC))
        {
        need_id ("format");
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_SET_MODE_STATIC_FORMAT);
        el_tmp = dp_eval_static_args ();
        tsc_append_el (&el_drv, el_tmp);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'driver', 'tristate', or 'static'");

    return (el_drv);
    }

/*-h- E_LIST *dp_eval_drv_definition (which_ppf).................................
 *                                                                              :
 *    which_ppf: which side a or b                                              :
 *                                                                              :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> static definition to ...                             :
 *    drv_a/b:                                                                  :
 *                                                                              :
 *                                                                              :
 *  PART OF SYNTAX IT PARSES:                                                   :
 *  [format drv_fmt [with]] [marker[s] t1[,..t8] masked/enabled]                :
 *  [source cpm/dpm/shift/lssd/serial/share/share_d/share_d[d]_da/              :
 *        share_d[d]_mask]                                                      :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  11-Mar-91   wendy    Altered code to reflect above syntax.    DP_QUICK      :
 *                                                                              :
 *..............................................................................:
 */
E_LIST *dp_eval_drv_definition (WORD which_ppf)
    {
    E_LIST  *el_drv, *el_marker, *el_fmt, *el_source; 
    WORD    flag = NO;
    WORD    format_flag = NO;
    WORD    with_flag   = NO;
    WORD    marker_flag = NO;
    WORD    source_flag = NO;
    WORD    source_opt  = NO;

    el_drv = el_fmt = el_marker = el_source = (E_LIST *)NULL;

    el_drv = tsc_fill_int_el(ST_WORD, which_ppf);
    tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_DRV_MODE);

    if (found_id("format"))
        {
        format_flag= YES;
        flag |=STATIC_FORMAT;
        el_fmt  = dp_eval_stat_drv (which_ppf);
        if (found_id ("with"))
            with_flag = YES;
        }

    if (found_id("marker") || found_id("markers"))
        {
        flag |=STATIC_MARKERS;
        marker_flag = YES;
        el_marker = dp_eval_marker_list (which_ppf);
        }
    if (found_id ("source"))
        {
        flag |=STATIC_SOURCE;
        source_flag= YES;
        if (found_id ("dpm"))
            source_opt = DP_STATIC_MODE_SRC_DPM;

        else if (found_id ("cpm"))
            source_opt = DP_STATIC_MODE_SRC_CPM;

        else if (found_id ("serial"))
            source_opt = DP_STATIC_MODE_SRC_SERIAL;

        else if (found_id ("share_d") || found_id("share_data"))
            source_opt = DP_STATIC_MODE_SRC_SHARE;

        else if (found_id ("share"))
            {
            if (found_id("two"))
                {
                need_id("bit");
                source_opt = DP_STATIC_MODE_SRC_SH_D_DA;
                }
            else
            source_opt = DP_STATIC_MODE_SRC_SHARE;
            }


        else if (found_id ("shift") || found_id ("lssd"))
            source_opt = DP_STATIC_MODE_SRC_SHIFT;


/*****      NOT IMPLEMENTED YET !!!!!!!!!!!!
******        else if (found_id ("apg"))
******              source_opt = DP_STATIC_MODE_SRC_APG;
********/          


        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'dpm','cpm','serial','share[_d[ata]]','shift','lssd','share two bit'");
        }
    if (!format_flag && !source_flag && !marker_flag) 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'format', 'marker[s]' or 'source'");

    if (!format_flag)
        tsc_fill_and_append_int_el (&el_fmt, ST_WORD, 0);


    if (!marker_flag)
        tsc_fill_and_append_int_el (&el_marker, ST_WORD, 0);

    el_source = tsc_fill_int_el(ST_WORD, source_opt);
    tsc_fill_and_append_int_el (&el_drv, ST_WORD, flag);
    tsc_append_el (&el_drv, el_fmt);
    tsc_append_el (&el_drv, el_marker);
    tsc_append_el (&el_drv, el_source);

    return (el_drv);
    }



/*-h- E_LIST *dp_eval_drv_fmt () ...............................................
 *                                                                             :
 *      Parses compare format statement clause for the 'Set dp chan <ch_expr>  :
 *      drv_a ...' test statement.                                             :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_drv_fmt (void) 
    {
    WORD    drv_fmt;
    E_LIST  *el_drv;


    /*
     *  SET DP ... DRV_A/B:     sbc/.../iro ... ;
     */

    if (found_id ("no_change"))
        drv_fmt = DP_STATIC_MODE_DFMT_NO_CHANGE;

    if (found_id ("ami_change"))
        drv_fmt = DP_STATIC_MODE_DFMT_AMI_CHANGE;

    else if (found_id ("sbc"))
        drv_fmt = DP_STATIC_MODE_DFMT_SBC;

    else if (found_id ("isbc"))
        drv_fmt = DP_STATIC_MODE_DFMT_ISBC;

    else if (found_id ("nrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_NRZ;

    else if (found_id ("inrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_INRZ;

    else if (found_id ("manchester"))
        drv_fmt = DP_STATIC_MODE_DFMT_MANCHESTER;

    else if (found_id ("imanchester"))
        drv_fmt = DP_STATIC_MODE_DFMT_IMANCHESTER;

    else if (found_id ("snrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_SNRZ;

    else if (found_id ("isnrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_ISNRZ;

    else if (found_id ("pwm"))
        drv_fmt = DP_STATIC_MODE_DFMT_PWM;

    else if (found_id ("ipwm"))
        drv_fmt = DP_STATIC_MODE_DFMT_IPWM;

    else if (found_id ("rz"))
        drv_fmt = DP_STATIC_MODE_DFMT_RZ;

    else if (found_id ("irz"))
        drv_fmt = DP_STATIC_MODE_DFMT_IRZ;

    else if (found_id ("ro"))
        drv_fmt = DP_STATIC_MODE_DFMT_RO;

    else if (found_id ("iro"))
        drv_fmt = DP_STATIC_MODE_DFMT_IRO;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "drive format specification");

    el_drv = tsc_fill_int_el (ST_WORD, drv_fmt);
    return (el_drv);
    }

/*-h- E_LIST *dp_eval_drv_mode (which_ppf) .....................................:
 *                                                                              :
 *  WORD    which_ppf;    which ppf a or b , (drv_a or drv_b)                   :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> config[uration] to drv_b/drv_a ..."                  :
 *                                                                              :
 *  SYNTAX IT PARSES:                                                           :
 *                                                                              :
 *   tristateable/four marker/ [xtal] clock                                     :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  26-Feb-91   wendy    Altered code to reflect above syntax.       DP_QUICK   :
 *..............................................................................:
 */
E_LIST *dp_eval_drv_mode (WORD which_ppf) 
    {
    E_LIST  *el_drv;
    E_LIST  *el_tmp;

    WORD    drv_mode;

    drv_mode = YES;

    el_drv = el_tmp = (E_LIST *)NULL;
    el_drv = tsc_fill_int_el(ST_WORD, which_ppf);


    if (found_id ("tristateable"))
        {
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_TRISTATEABLE_MODE);
        el_tmp = dp_eval_data_options(drv_mode);
        tsc_append_el (&el_drv, el_tmp);
        }

    else if (found_id ("four"))
        {
        need_id("marker");
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_FOUR_MARKER_MODE);
        el_tmp = dp_eval_data_options(drv_mode);
        tsc_append_el (&el_drv, el_tmp);
        }

    else if (found_id ("xtal"))
        {
        need(K_CLOCK);
        need_id("format");
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_XTAL_CLOCK);
        el_tmp = dp_eval_clk_args ();
        tsc_append_el (&el_drv, el_tmp);
        }

    else if (found (K_CLOCK))
        {
        need_id("format");
        tsc_fill_and_append_int_el (&el_drv, ST_WORD, DP_CLOCK);
        el_tmp = dp_eval_clk_args ();
        tsc_append_el (&el_drv, el_tmp);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'[xtal] clock', 'tristateable', or 'four marker'");

    return (el_drv);
    }

/*-h- E_LIST *dp_eval_data_options (drv_mode) ................................. :
 *                                                                              :
 *  WORD drv_mode : if YES then invert data/tristate allowed                    :
 *                  if NO then it is a comparitor and invert data/mask allowed   :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> config[uration] to                                   :
 *        drv_b/drv_a"                                                          :
 *                                                                              :
 *  SYNTAX IT PARSES:                                                           :
 *  "two bit dpm/serial [,] invert data/tristate bit"                           :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  26-Feb-91   wendy    Altered code to reflect above syntax.       DP_QUICK   :
 *                                                                              :
 *..............................................................................:
 */
E_LIST *dp_eval_data_options (WORD drv_mode) 
    {


    E_LIST  *el_data, *el_control, *el_format;
    TEXT     id[MAX_FNAME];
    WORD     data_bit_arg = NO;
    WORD     control_flag = NO;
    BOOL     comma_bool   = NO;

    el_data = el_control = el_format =(E_LIST *)NULL;

    while (( ((next_tok_id (id) == L_IDENT) && streq_nc (id, "two")) ||  
            ((next_tok_id (id) == L_IDENT) && streq_nc (id, "invert")))           
          || ((next_tok_id (id) == L_IDENT) && streq_nc (id, "with")))           
        {
        if (found_id ("two"))
            {
            need_id ("bit");
            if ( found_id ("dpm"))
                {
                data_bit_arg |= TWO_BIT_DPM;
                el_control = dp_eval_control_opt();
                control_flag = YES;
                }
            else if (found_id ("serial"))
                {
                data_bit_arg |= TWO_BIT_SERIAL;
                el_control = dp_eval_control_opt();
                control_flag = YES;
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'dpm' or 'serial'");
            }  /** end of two bit ***/

        else if (found_id ("invert"))
            {
            if (drv_mode == NO)
                {
                if ( found_id ("data"))
                    {
                    data_bit_arg |= INVERT_DATA ;
                    need_id("bit");
                    el_control = dp_eval_control_opt();
                    control_flag = YES;
                    }
                else if (found(K_MASK))
                    {
                    data_bit_arg |= MASK_OR_TRI_INVERT;
                    need_id("bit");
                    el_control = dp_eval_control_opt();
                    control_flag = YES;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'data' or 'mask'");
                }
            else
                {
                if ( found_id ("data"))
                    {
                    data_bit_arg |= INVERT_DATA ;
                    need_id("bit");
                    el_control = dp_eval_control_opt();
                    control_flag = YES;
                    }
                else if (found_id("tristate"))
                    {
                    data_bit_arg |= MASK_OR_TRI_INVERT;
                    need_id("bit");
                    el_control = dp_eval_control_opt();
                    control_flag = YES;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'data' or 'tristate'");
                }
            
            } /*** end of invert ***/
                 
        else if ((next_tok_id (id) == L_IDENT) && streq_nc (id, "with"))
            {
            el_control = dp_eval_control_opt();
            control_flag = YES;
            }


        if (found (O_COMMA))
            comma_bool = YES;

        } /* end of while loop */




    if (!control_flag)
        tsc_fill_and_append_int_el (&el_control, ST_WORD, 0);


    tsc_fill_and_append_int_el (&el_data, ST_WORD, data_bit_arg);
    tsc_append_el (&el_data, el_control);

    return (el_data);
    }


/*-h- E_LIST *dp_eval_for_n_times (for_opt_ptr) ................................
 *                                                                             :
 *      TSC_OPT     *for_opt_ptr    - address of for_opt structure.            :
 *                                                                             :
 *      Parses a "[for <wexpr> times]" test statement clause.                  :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_for_n_times (TSC_OPT *for_opt_ptr)
    {
    E_LIST  *el_for;
    

    el_for = (E_LIST *)NULL;

    /*
     *  ... :   [for <wexpr> times] ;
     */

    if (found (K_FOR))
        {
        for_opt_ptr->found = YES;
        tsc_get_and_append_el (&el_for, word_typ, DEFAULT_TC);
        need_id ("times");
        }

    else 
        {
        for_opt_ptr->found = NO;
        el_for = tsc_fill_int_el (ST_WORD, DP_FOR_DEFAULT);
        }

    return (el_for);
    }

/*-h- E_LIST *dp_eval_format (type, marker_opt, src_opt) .......................
 *                                                                             :
 *      WORD            type            - type of format (drive or compare)    :
 *      TSC_OPT         *marker_opt     - marker option error pointer          :
 *      TSC_OPT         *src_opt        - source option error pointer          :
 *                                                                             :
 *      Parses a set dp static format test statement clause.                   :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_format (WORD  type, TSC_OPT *marker_opt, TSC_OPT  *src_opt)
    {

    E_LIST  *el_format;
    E_LIST  *el_tmp;
    BOOL    with_bool;

   
    /*
     *  SET DP ... DRV_A/CMP_A/DRV_B/CMP_B:     format ... ;
     */

    need_id ("format");

    if (type & DP_DRV_MASK)
        {
        /*
         *  SET DP ... DRV_A/DRV_B FORMAT:  off ;
         */

        if (found_id ("off"))
            {
            el_format = tsc_fill_int_el (ST_WORD, DP_STATIC_MODE_DRV_OFF);

            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            }

        /*
         *  SET DP ... DRV_A/DRV_B FORMAT:  to <drv_fmt> ... ;
         */

        else if (found (K_TO))
            {
            el_format = dp_eval_drv_fmt (); 
    
            /*
             *  SET DP ... <DRV_FMT>: [[with] marker <t_lst> masked/enable]... ;
             */

            if ((with_bool = found_id ("with")) || found_id ("marker"))
                {
                if (with_bool)
                    need_id ("marker");

                marker_opt->found   = YES;
                el_tmp              = dp_eval_t_list (YES);

                if (found_id ("masked"))
                    tsc_fill_and_append_int_el (&el_format, ST_WORD,
                                                    DP_STATIC_MODE_MRK_MASK);
                else if (found_id ("enabled"))
                    tsc_fill_and_append_int_el (&el_format, ST_WORD,
                                                    DP_STATIC_MODE_MRK_ENB);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'masked', or 'enabled'");

                tsc_append_el (&el_format, el_tmp);
                }

            else
                {
                tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                DP_STATIC_MODE_MRK_NULL);
                }

            /*
             *  SET DP ... <DRV_FMT>:   [source apg/.../shift] ... ;
             */

            if (found_id ("source"))
                {
                src_opt->found = YES;

                if (found_id ("apg"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_APG);
                    tsc_get_and_append_el (&el_format, word_typ, DEFAULT_TC);
                    }

                else if (found_id ("dpm"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_DPM);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("cpm"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_CPM);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("serial"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SERIAL);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("share"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SHARE);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("shift"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SHIFT);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else 
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'apg', 'dpm', 'cpm', 'serial', 'share', or 'shift'");
                }
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off', or 'to'"); 
        }

    else
        {
        /*
         *  SET DP ... CMP_A/CMP_B FORMAT:  masked ;
         */

        if (found_id ("masked"))
            {
            el_format = tsc_fill_int_el (ST_WORD, DP_STATIC_MODE_CMP_MASKED);

            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
            }

        /*
         *  SET DP ... CMP_A/CMP_B FORMAT:  to <cmp_fmt> ... ;
         */

        else if (found (K_TO))
            {
            el_format = dp_eval_cmp_fmt (); 

            /*
             *  SET DP ... <CMP_FMT>: [[with] marker <t_lst> masked/enable]... ;
             */

            if ((with_bool = found_id ("with") ) || found_id ("marker"))
                {
                if (with_bool)
                    need_id ("marker");

                marker_opt->found   = YES;
                el_tmp              = dp_eval_t_list (YES);

                if (found_id ("masked"))
                    tsc_fill_and_append_int_el (&el_format, ST_WORD,
                                                    DP_STATIC_MODE_MRK_MASK);
                else if (found_id ("enabled"))
                    tsc_fill_and_append_int_el (&el_format, ST_WORD,
                                                    DP_STATIC_MODE_MRK_ENB);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'masked', or 'enabled'");

                tsc_append_el (&el_format, el_tmp);
                }

            else
                {
                tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                DP_STATIC_MODE_MRK_NULL);
                }

            /*
             *  SET DP ... <CMP_FMT>:   [source apg/.../shift] ... ;
             */

            if (found_id ("source"))
                {
                src_opt->found = YES;

                if (found_id ("apg"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_APG);
                    tsc_get_and_append_el (&el_format, word_typ, DEFAULT_TC);
                    }

                else if (found_id ("dpm"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_DPM);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("cpm"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_CPM);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("serial"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SERIAL);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("share"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SHARE);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else if (found_id ("shift"))
                    {
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 
                                                    DP_STATIC_MODE_SRC_SHIFT);
                    tsc_fill_and_append_int_el (&el_format, ST_WORD, 0);
                    }

                else 
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'apg', 'dpm', 'cpm', 'serial', 'share', or 'shift'");
                }
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'masked', or 'to'"); 
        }

    return (el_format); 
    }

/*-h- E_LIST *dp_eval_load_args () .............................................
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> mode to load"
 *
 *  PART OF SYNTAX IT PARSES:
 *  "on/off/norm/term_lo/term_hi"
 *
 *  REVISION HISTORY:
 *  11-Jan-90   ALEX    Altered code to reflect above syntax.
 *..............................................................................
 */
E_LIST *dp_eval_load_args (void)
    {
    E_LIST  *el_load; 
    WORD     load_arg;


    if (found_id ("on"))
        load_arg = DP_SET_MODE_LOAD_ON;

    else if (found_id ("off"))
        load_arg = DP_SET_MODE_LOAD_OFF;

    else if (found_id ("norm"))
        load_arg = DP_SET_MODE_LOAD_NORM;

    else if (found_id ("term_lo"))
        load_arg = DP_SET_MODE_LOAD_TERM_LO;

    else if (found_id ("term_hi"))
        load_arg = DP_SET_MODE_LOAD_TERM_HI;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'on', 'off', 'norm', 'term_lo', or 'term_hi");

    el_load = tsc_fill_int_el (ST_WORD, load_arg);
    return (el_load);       
    }

/*-h- E_LIST *dp_eval_marker_list (which_ppf) ..................................
 *                                                                             :
 *      which_ppf: which side a or b  if a: only t1-t4 allowed                 :
 *                         if b: all 8 accepted and t4-t8 mapped to t1 -t4     :  
 *                                                                             :
 *      Parses a with markers: <t_list> enabled/masked                         :
 *                                                                             :
 *      NOTE: The marker bits as stored in GATE 22 are inhibit bits, therefore :
 *          t1 masked( or inhibited) = 8h, and                                 :
 *          t1 enabled = 7h (all others are inhibited)                         :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  06-Mar-91   wendy    Altered code to reflect above syntax.      DP_QUICK   :
 *.............................................................................:
 */
E_LIST *dp_eval_marker_list (WORD which_ppf) 
    {
    E_LIST  *el_tlist;
    WORD    t_list;
    BOOL    masked;
    BOOL    enabled;
    BOOL    comma;

    t_list  = 0;

    masked = enabled = comma = NO;

    do
        {
        if (t_list == 0x0F)
            p_error (ALL_OPTIONS, "marker options");


        if (which_ppf == DP_PPF_A) 
            {
            if (found_id ("t1")) 
                {
                if (t_list & DP_T1_MARKER)
                    p_error (MULT_OPTION, "t1");
                t_list |= DP_T1_MARKER;
                }

            else if (found_id ("t2")) 
                {
                if (t_list & DP_T2_MARKER)
                    p_error (MULT_OPTION, "t2");
                t_list |= DP_T2_MARKER;
                }
    
            else if (found_id ("t3"))
                {
                if (t_list & DP_T3_MARKER)
                    p_error (MULT_OPTION, "t3");
                t_list |= DP_T3_MARKER;
                }
    
            else if (found_id ("t4"))
                {
                if (t_list & DP_T4_MARKER)
                    p_error (MULT_OPTION, "t4");
                t_list |= DP_T4_MARKER;
                }
    
            else if ( found_id ("t5") || found_id ("t6") || found_id ("t7") || found_id ("t8") )
                p_error (GENERIC,"Only markers t1-t4 allowed for drv_a or cmp_a");
            else
                if (comma || (t_list == 0))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'t1','t2','t3', or 't4'");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'t1','t2','t3','t4','masked', or 'enabled'");
            }
        else
            {
            if (found_id ("t5") || found_id ("t1"))
                {
                if (t_list & DP_T5_MARKER)
                    p_error (MULT_OPTION, "t5', or 't1");
                t_list |= DP_T5_MARKER;
                }
            else if (found_id ("t6") || found_id ("t2"))
                {
                if (t_list & DP_T6_MARKER)
                    p_error (MULT_OPTION, "t6', or 't2");
                t_list |= DP_T6_MARKER;
                }
    
            else if (found_id ("t7") || found_id ("t3"))
                {
                if (t_list & DP_T7_MARKER)
                    p_error (MULT_OPTION, "t7', or 't3");
                t_list |= DP_T7_MARKER;
                }
    
            else if (found_id ("t8") || found_id ("t4"))
                {
                if (t_list & DP_T8_MARKER)
                    p_error (MULT_OPTION, "t8', or 't4");
                t_list |= DP_T8_MARKER;
                }
            else   
                if (comma || (t_list == 0))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'t1','t2','t3','t4','t5','t6','t7', or 't8'");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'t1','t2','t3','t4','t5','t6','t7','t8','masked', or 'enabled'");
            }

        }   while (   (comma=found(O_COMMA))
                   || !( (enabled=found_id("enabled")) || (masked=found_id("masked")) || (t_list == 0x0F) ) );

    if (enabled)
        t_list =(~t_list) & 0x0F;
    else if (!masked)
        p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'masked' or 'enabled'");

    el_tlist = tsc_fill_int_el (ST_WORD, t_list);

    return (el_tlist);
    }

/*-h- E_LIST *dp_eval_packed_and_width () ......................................
 *                                                                             :
 *      Parses a "[packed <wexpr>] [of size <wexpr>]" test statement clause.   :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_packed_and_width (void)
    {
    E_LIST  *el_packed;
    BOOL    packed_bool;

    /*
     *  ... MSB/LSB:  [packed <wexpr>] mem width <word> data width <word> ... ; 
     */

    if (found_id ("packed"))
        {
        packed_bool = YES;
        el_packed   = tsc_get_el (word_typ, DEFAULT_TC);
        }

    else
        {
        packed_bool = NO;
        el_packed   = tsc_fill_int_el (ST_WORD, DP_PACKED_DEFAULT);
        }
    /*
     *  ... [PACKED <WEXPR>]:   mem width <wexpr> data width <wexpr> ... ; 
     */

    if (!found_id ("mem"))
        {
        if (packed_bool)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'mem'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'packed', or 'mem'");
        }

    need_id ("width");
    tsc_get_and_append_el (&el_packed, word_typ, DEFAULT_TC);

    /*
     *  ... [PACKED <WEXPR>] MEM WIDTH <WEXPR>:  data width <wexpr> ... ; 
     */

    need_id ("data");
    need_id ("width");
    tsc_get_and_append_el (&el_packed, word_typ, DEFAULT_TC);

    return (el_packed);
    }

/*-h- E_LIST *dp_eval_primative_adr () .........................................
 *                                                                             :
 *      Parses a "[hold/incr/decr] adr <lexpr>" test statement clause.         :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_primative_adr (void)
    {
    E_LIST  *el_adr;
    WORD    direction;
    BOOL    dir_found;


    /*
     *  ... DP <DEVICE> <CH_EXPR> <MEM>:   [hold/incr/decr] adr <lexpr> ... ;
     */
    
    if (found_id ("hold"))
        {
        dir_found   = YES;
        direction   = DP_DIR_HOLD;
        }

    else if (found_id ("incr"))
        {
        dir_found   = YES;
        direction   = DP_DIR_INCR;
        }
    
    else if (found_id ("decr"))
        {
        dir_found   = YES;
        direction   = (WORD) DP_DIR_DECR;
        }
    
    else 
        {
        dir_found   = NO;
        direction   = DP_DIR_HOLD;
        }

    el_adr = tsc_fill_int_el (ST_WORD, direction);

    if (!found_id ("adr"))
        {
        if (!dir_found)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'hold', 'incr', 'decr', or 'adr'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'adr'");
        }

    tsc_get_and_append_el (&el_adr, long_typ, DEFAULT_TC);

    return (el_adr);       
    }

/*-h- E_LIST *dp_eval_primative_xfer () ........................................
 *                                                                             :
 *      Parses a "[r818/l818] msb/lsb" test statement clause.                  :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_primative_xfer (void)
    {
    E_LIST  *el_xfer;
    WORD    shift;


    /*
     *  ... DP ... REG/SMEM/DMEM:   [r818/l818] msb/lsb ... :
     */

    if (found_id ("r818"))
        shift = DP_818_RIGHT;

    else if (found_id ("l818"))
        shift = DP_818_LEFT;

    else
        shift = DP_818_NO;

    el_xfer = tsc_fill_int_el (ST_WORD, shift);

    if (found_id ("msb"))
        tsc_fill_and_append_int_el (&el_xfer, ST_WORD, DP_MSB_FIRST);

    else if (found_id ("lsb"))
        tsc_fill_and_append_int_el (&el_xfer, ST_WORD, DP_LSB_FIRST);

    else
        {
        if (shift == DP_818_NO)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'r818', 'l818', 'msb', or 'lsb'");

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'msb', or 'lsb'");
        }

    return (el_xfer);
    }

/*-h- E_LIST *dp_eval_ref () ...................................................
 *                                                                             :
 *      Parses a "ref to <fexpr>" test statement clause.                       :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_ref (void)
    {
    E_LIST  *el_ref;

    
    /*
     *  SET DP CHAN <CH_EXPR> MARKER ... :  ref to <fexpr> ... ;
     */

    need_id ("ref");
    need (K_TO);

    el_ref  = tsc_get_el (float_typ, DEFAULT_TC);
    
    return (el_ref);       
    }

/*-h- E_LIST *dp_eval_static_args () ...........................................
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> mode to ...
 *       ... [load on/off/norm/term_lo/term_hi and/,] [muxed/unmuxed] { [and/,]
 *       drv_a/drv_b static format"
 *
 *  PART OF SYNTAX IT PARSES:
 *  "[xtal] (high/hi)/(low/lo)/clkhi12/clklo12/clkhi34/clklo34/
 *                             clkhi1234/clklo1234/)"
 *
 *  REVISION HISTORY:
 *  11-Jan-90   ALEX    Altered code to reflect above syntax.
 *.............................................................................:
 */
E_LIST *dp_eval_static_args (void)
    {
    E_LIST  *el_static; 
    WORD     static_arg = NO;

    el_static = (E_LIST *)NULL;

    if (found_id ("xtal"))
        static_arg |= DP_SET_MODE_STATIC_FMT_XTAL_BIT;

    if ((found_id ("high")) || (found_id ("hi")))
        static_arg |= DP_SET_MODE_STATIC_FMT_HIGH;

    else if ((found_id ("low")) || (found_id ("lo")))
        static_arg |= DP_SET_MODE_STATIC_FMT_LOW;
   
    else if (found_id ("clkhi12"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKHI12;
   
    else if (found_id ("clklo12"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKLO12;
   
    else if (found_id ("clkhi34"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKHI34;
   
    else if (found_id ("clklo34"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKLO34;
   
    else if (found_id ("clkhi1234"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKHI1234;
   
    else if (found_id ("clklo1234"))
        static_arg |= DP_SET_MODE_STATIC_FMT_CLKLO1234;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'high (hi)', 'low (lo)', 'clkhi12' (34)(1234), or 'clklo12' (34)(1234)");
   
    el_static = tsc_fill_int_el (ST_WORD, static_arg);

    return (el_static);
    }

/*-h- E_LIST *dp_eval_stat_drv (which_ppf).......................................
 *                                                                              :
 *    which_ppf: which side a or b                                              :
 *                                                                              :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> static definition to ...                             :
 *    drv_a/b:                                                                  :
 *                                                                              :
 *                                                                              :
 *  PART OF SYNTAX IT PARSES:                                                   :
 *  no_change/rz/irz/ro/iro/nrz/inrz/sbc/isbc/manchester/imanchester/snrz/isnrz/:
 *  pwm/ipwm                                                                    :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  06-Mar-91   wendy    Altered code to reflect above syntax.       DP_QUICK   :
 *..............................................................................:
 */
E_LIST *dp_eval_stat_drv (WORD )
    {

    E_LIST  *el_drv;
    WORD     drv_fmt = NO;


    if (found_id ("no_change"))
        drv_fmt = DP_STATIC_MODE_DFMT_NO_CHANGE;

    else if (found_id ("sbc"))
        drv_fmt = DP_STATIC_MODE_DFMT_SBC;

    else if (found_id ("isbc"))
        drv_fmt = DP_STATIC_MODE_DFMT_ISBC;

    else if (found_id ("nrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_NRZ;

    else if (found_id ("inrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_INRZ;

    else if (found_id ("manchester"))
        drv_fmt = DP_STATIC_MODE_DFMT_MANCHESTER;

    else if (found_id ("imanchester"))
        drv_fmt = DP_STATIC_MODE_DFMT_IMANCHESTER;

    else if (found_id ("snrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_SNRZ;

    else if (found_id ("isnrz"))
        drv_fmt = DP_STATIC_MODE_DFMT_ISNRZ;

    else if (found_id ("pwm"))
        drv_fmt = DP_STATIC_MODE_DFMT_PWM;

    else if (found_id ("ipwm"))
        drv_fmt = DP_STATIC_MODE_DFMT_IPWM;

    else if (found_id ("rz"))
        drv_fmt = DP_STATIC_MODE_DFMT_RZ;

    else if (found_id ("irz"))
        drv_fmt = DP_STATIC_MODE_DFMT_IRZ;

    else if (found_id ("ro"))
        drv_fmt = DP_STATIC_MODE_DFMT_RO;

    else if (found_id ("iro"))
        drv_fmt = DP_STATIC_MODE_DFMT_IRO;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
          "no_change,[i]rz,[i]ro,[i]nrz,[i]sbc,[i]manchester,[i]snrz,[i]pwm");

    el_drv = tsc_fill_int_el(ST_WORD, drv_fmt);

    return (el_drv);       
    }

/*-h- E_LIST *dp_eval_stat_cmp (which_ppf).......................................
 *                                                                              :
 *    which_ppf: which side a or b                                              :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> static definition to ...                             :
 *    cmp_a/b:                                                                  :
 *                                                                              :
 *                                                                              :
 *  PART OF SYNTAX IT PARSES:                                                   :
 *  masked/float/logic/logic_float/hi[gh]/lo[w]/data/idata                      :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  06-Mar-91   wendy    Altered code to reflect above syntax.     DP_QUICK     :
 *..............................................................................:
 */
E_LIST *dp_eval_stat_cmp (WORD )
    {

    E_LIST  *el_cmp;
    WORD    cmp_fmt = NO;

    if (found(K_FLOAT))
        cmp_fmt =  DP_STATIC_MODE_CFMT_FLOAT;

    else if (found_id ("no_fail"))
        cmp_fmt = DP_STATIC_MODE_CFMT_NO_FAIL;

    else if (found_id ("logic"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOGIC;

    else if (found_id ("logic_float"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOGIC_FLOAT;

    else if (found_id ("hi") || found_id("high"))
        cmp_fmt = DP_STATIC_MODE_CFMT_HIGH;

    else if (found_id ("lo") || found_id("low"))
        cmp_fmt = DP_STATIC_MODE_CFMT_LOW;

    else if (found_id ("data"))
        cmp_fmt = DP_STATIC_MODE_CFMT_DATA;

    else if (found_id ("idata"))
        cmp_fmt = DP_STATIC_MODE_CFMT_IDATA;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "no_fail,float,logic,logic_float,hi[gh],lo[w],[i]data");

    el_cmp = tsc_fill_int_el(ST_WORD, cmp_fmt);


    return (el_cmp);
    }

/*-h- E_LIST *dp_eval_static_mode () ..........................................:
 *                                                                             :
 *  ALREADY PARSED:                                                            :
 *  "set dp chan <chan_id> driver to static ...                                :
 *                                                                             :
 *  PART OF SYNTAX IT PARSES:                                                  :
 *  "(high/hi)/(low/lo)/on/off)"                                               :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *  05-Mar-91   wendy    Altered code to reflect above syntax.      DP_QUICK   :
 *.............................................................................:
 */
E_LIST *dp_eval_static_mode (void)
    {
    E_LIST  *el_static, *el_ppf_cmd; 

    el_static = el_ppf_cmd = (E_LIST *)NULL;

    if ((found_id ("high")) || (found_id ("hi")))
        {
        el_static = tsc_fill_int_el (ST_WORD,DP_STAT_FLAG_HILO );
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DHI_PULSE | PPFCMD_DAH_PULSE));
        }
    else if ((found_id ("low")) || (found_id ("lo")))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_HILO);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD, (PPFCMD_DLO_PULSE | PPFCMD_DAH_PULSE));
        }
    else if (found_id ("on"))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_ONOFF);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD,  PPFCMD_DAH_PULSE);
        }
    else if (found_id ("off"))
        {
        el_static = tsc_fill_int_el (ST_WORD, DP_STAT_FLAG_ONOFF);
        el_ppf_cmd = tsc_fill_int_el (ST_WORD,  PPFCMD_DAL_PULSE);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'high (hi)', 'low (lo)', 'on' or 'off'");
   
    tsc_append_el (&el_static, el_ppf_cmd);

    return (el_static);
    }


/*-h- E_LIST *dp_eval_t_list (pass1_bool) ......................................
 *                                                                             :
 *      Parses a dp <t_list> test statement clause.                            :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *dp_eval_t_list (BOOL    pass1_bool)
    {
    WORD    count;
    E_LIST  *el_tlist;
    TEXT    *err_msg;
    WORD    i;
    WORD    mask;
    WORD    t_set;
    TEXT    txt_buf[MAX_ERR_SIZE];

    PRIVATE WORD    t_list;
    PRIVATE WORD    t_num;
                           

    t_set = 0;

    if (pass1_bool)
        {
        t_list  = 0;
        t_num   = 0;
        }

    /*
     *  SET DP CHAN <CH_EXPR> MARKER:    <t_list> to <fexpr> ... ;
     */

    do
        {
        if (t_list == DP_MARKER_TMASK)
            p_error (ALL_OPTIONS, "timing edge");

        if ((found_id ("t1")) || (found_id ("ta1")))
            {
            if (t_list & DP_MARKER_T1)
                p_error (MULT_OPTION, "t1', or 'ta1");

            t_list |= DP_MARKER_T1;
            t_set  |= DP_MARKER_T1;
            t_num++;
            }

        else if ((found_id ("t2")) || (found_id ("ta2")))
            {
            if (t_list & DP_MARKER_T2)
                p_error (MULT_OPTION, "t2', or 'ta2");

            t_list |= DP_MARKER_T2;
            t_set  |= DP_MARKER_T2;
            t_num++;
            }

        else if ((found_id ("t3")) || (found_id ("ta3")))
            {
            if (t_list & DP_MARKER_T3)
                p_error (MULT_OPTION, "t3', or 'ta3");

            t_list |= DP_MARKER_T3;
            t_set  |= DP_MARKER_T3;
            t_num++;
            }

        else if ((found_id ("t4")) || (found_id ("ta4")))
            {
            if (t_list & DP_MARKER_T4)
                p_error (MULT_OPTION, "t4', or 'ta4");

            t_list |= DP_MARKER_T4;
            t_set  |= DP_MARKER_T4;
            t_num++;
            }

        else if ((found_id ("t5")) || (found_id ("tb1")))
            {
            if (t_list & DP_MARKER_T5)
                p_error (MULT_OPTION, "t5', or 'tb1");

            t_list |= DP_MARKER_T5;
            t_set  |= DP_MARKER_T5;
            t_num++;
            }

        else if ((found_id ("t6")) || (found_id ("tb2")))
            {
            if (t_list & DP_MARKER_T6)
                p_error (MULT_OPTION, "t6', or 'tb2");

            t_list |= DP_MARKER_T6;
            t_set  |= DP_MARKER_T6;
            t_num++;
            }


        else if ((found_id ("t7")) || (found_id ("tb3")))
            {
            if (t_list & DP_MARKER_T7)
                p_error (MULT_OPTION, "t7', or 'tb3");

            t_list |= DP_MARKER_T7;
            t_set  |= DP_MARKER_T7;
            t_num++;
            }

        else if ((found_id ("t8")) || (found_id ("tb4")))
            {
            if (t_list & DP_MARKER_T8)
                p_error (MULT_OPTION, "t8', or 'tb4");

            t_list |= DP_MARKER_T8;
            t_set  |= DP_MARKER_T8;
            t_num++;
            }

        else
            {
            txt_buf[0]  = (TEXT)0;
            err_msg     = txt_buf;
            count       = 0;

            for (i = 0, mask = 1; i < DP_MARKER_T_NUM; i++, mask <<= 1)
                {
                if ((t_list & mask) == 0)
                    {
                    switch (mask) 
                        {
                        case DP_MARKER_T1:
                            strcat (err_msg, "'t1'(ta1)");
                            count++;
                            break;
        
                        case DP_MARKER_T2:
                            strcat (err_msg, "'t2'(ta2)");
                            count++;
                            break;
        
                        case DP_MARKER_T3:
                            strcat (err_msg, "'t3'(ta3)");
                            count++;
                            break;
        
                        case DP_MARKER_T4:
                            strcat (err_msg, "'t4'(ta4)");
                            count++;
                            break;
        
                        case DP_MARKER_T5:
                            strcat (err_msg, "'t5'(tb1)");
                            count++;
                            break;
        
                        case DP_MARKER_T6:
                            strcat (err_msg, "'t6'(tb2)");
                            count++;
                            break;
        
                        case DP_MARKER_T7:
                            strcat (err_msg, "'t7'(tb3)");
                            count++;
                            break;

                        case DP_MARKER_T8:
                            strcat (err_msg, "'t8'(tb4)");
                            count++;
                            break;
                        }

                    if (count == (DP_MARKER_T_NUM - t_num))
                        i = DP_MARKER_T_NUM;

                    else if (count == (DP_MARKER_T_NUM - t_num - 1))
                        strcat (err_msg, ", or ");

                    else
                        strcat (err_msg, ", ");
                    } 
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }

        }   while (found (O_COMMA));

    el_tlist = tsc_fill_int_el (ST_WORD, t_set);

    return (el_tlist);
    }

/*-h- E_LIST *dp_eval_tristate_args () .........................................
 *
 *  ALREADY PARSED:
 *  "set dp chan <chan_id> mode to ...
 *       ... [load on/off/norm/term_lo/term_hi and/,] [muxed/unmuxed] { [and/,]
 *       drv_a/drv_b tristate"
 *
 *  PART OF SYNTAX IT PARSES:
 *  "arz/frz/nrz/nrz4/active_0/active_1"
 *
 *  REVISION HISTORY:
 *  11-Jan-90   ALEX    Altered code to reflect above syntax.
 *..............................................................................
 */
E_LIST *dp_eval_tristate_args (void)
    {
    E_LIST  *el_tri; 
    WORD     tri_arg;

    if (found_id ("nrz4"))
        tri_arg = DP_SET_MODE_TRI_NRZ4;

    else if (found_id ("nrz"))
        tri_arg = DP_SET_MODE_TRI_NRZ;

    else if (found_id ("arz"))
        tri_arg = DP_SET_MODE_TRI_ARZ;

    else if (found_id ("frz"))
        tri_arg = DP_SET_MODE_TRI_FRZ;

    else if (found_id ("active_0"))
        tri_arg = DP_SET_MODE_TRI_ACTIVE_ZERO;

    else if (found_id ("active_1")) 
        tri_arg = DP_SET_MODE_TRI_ACTIVE_ONE;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'nrz4', 'nrz', 'arz', 'frz', 'active_0', 'active_1', or 'no'");

    el_tri = tsc_fill_int_el (ST_WORD, tri_arg);
    return (el_tri);       
    }

/*-h- E_LIST *dp_eval_tri_args (which_ppf)......................................:
 *                                                                              :
 *    which_ppf: which side a or b                                              :
 *                                                                              :
 *                                                                              :
 *  ALREADY PARSED:                                                             :
 *  "set dp chan <chan_id> config[uration] to tristate_a/b:                     :
 *                                                                              :
 *  PART OF SYNTAX IT PARSES:                                                   :
 *  "no_change/arz/frz/anrz/anrz4/active_0/active_1"                            :
 *                                                                              :
 *  REVISION HISTORY:                                                           :
 *  26-Feb-91   wendy    Altered code to reflect above syntax.   DP_QUICK       :
 *..............................................................................:
 */
E_LIST *dp_eval_tri_args (WORD which_ppf)
    {
    E_LIST  *el_tristate; 

    el_tristate = tsc_fill_int_el(ST_WORD, which_ppf);


    if (found_id ("no_change"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_NOCHANGE);

    else if (found_id ("anrz4"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_ANRZ4);

    else if (found_id ("anrz"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_ANRZ);

    else if (found_id ("arz"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_ARZ);

    else if (found_id ("frz"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_FRZ);

    else if (found_id ("active_0"))
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_ZERO_ACTIVE);

    else if (found_id ("active_1")) 
     tsc_fill_and_append_int_el (&el_tristate, ST_WORD, DP_TRISTATE_ONE_ACTIVE);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'no_change','anrz4', 'anrz', 'arz', 'frz', 'active_0', or 'active_1'");


    return (el_tristate);       
    }




