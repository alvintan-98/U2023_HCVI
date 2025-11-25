/*******************************************************************************
 *  hsc_stmts.c - Parser for LTX2 HSC test statements
 *
 *      Copyright 1989, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  02-10-22    son     Alignment project: Removed PMGR-related calls
 *  97-06-23    rtp     SPR 9647 add read from a list modulo size_of_list
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  96-02-04    RTP     SPR 8076 fix order of read action packets for
 *                      ssdp 'overflow into' variable
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  94-May-17	bsa	made some minor changes to make the gnu compiler happy. 
 *  94-May-04   RTP     Add array size to load ssdp record ap
 *  94-Apr-28   RTP     Add missing ssd record syntax
 *                      Changed 'for ipg vectors' to 'for cpa vectors'
 *  94-Feb-15   RTP     Allow lword and int for load and pass array type
 *  94-Feb-10   RTP     Pass array size in words for ssd record load
 *  94-Jan-27   RTP     Added ssd record read and load
 *  Dec-03-93   Dan     Rearranged the action packet structure of the SSD config
 *                      statement. This was done to accomodate record functionality
 *                      in rev4.6 without having to recompile. (SPR 4793)
 *  Jan-06-93   Dan     Modified dp_hsc_set_stmts() to accept the ssd_stmt which
 *                      will indicate whether the hsc or the ssd was specified.
 *                      Also added all new ssd statements.
 *  Mar-30-92   Dan     Added the [extended] option to the 'set scaler' statement which
 *                      allows the HSC scaler to be as large as 64 for calibration uses.
 *  Mar-19-92   Dan     Removed the 'enable/disable hsc' & 'abort hsc' from this
 *                      file and moved it to dp_stmts.c.  Also modified the
 *                      'set hsc config' algorithm.
 *  Feb-05-92   Dan     Ansified from the 4.3 version
 *  Jan-29-92   Dan     Added the [immediate] option to the HSC marker statement.
 *  Jan-24-91   Dan     Removed dp_hsc_start_stmts() per Change-of-Scope on 01/23/92.
 *  Dec-13-91   HCM     File created.
 *
 *******************************************************************************
 */  

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/statement.h"
#include "include/environment.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/heap.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/t_stmts_util.h"
#include "include/tsc_subs.h" 
#include "include/bif.h"
#include "include/expr.h" 
#include "include/dp_ap_const.h"
#include "include/dp_fcttab.h"
#include "include/dp_eval_subs.h"
#include "include/hsc_stmts.h"
#include "include/psym.hxx"

PRIVATE SYMBOL *found_ssdp_record ( VOID );

PRIVATE const char *config_choices[] = { "'compare'",
                                   "'format'",
                                   "'record'",
                                   "'load'",
                                   "'muxed_down'",
                                   "'muxed_up'",
                                   "'unmuxed'"
                                  };

#define NUMBER_CONFIG_OPTIONS 7

/*-h- VOID dp_hsc_set_stmts (s, fp_chan, ssd_stmt) ........................................
 *                                                                                        :
 *      STMT        *s          - the statement that is parsed                            :
 *      FP_LIST     *fp_chan    - function packet for the chan expr                       :
 *      WORD        hsx_type    - used to specify hsc or ssd statements                   :
 *                                                                                        :
 *      Parses and forms write action packet for the following hsc statements:            :
 *          1.  set dp chan <hsc_id> hsc reg <wexpr> to <wexpr>                           :
 *          2.  set dp chan <hsc_id> hsc marker { | t1 | to <float> } [ ,{} ] [immediate] :
 *                                                | t2 |                                  :
 *          3.  set dp chan <hsc_id> hsc config[uration] to {|format |clkhi| |} [,{}]     :
 *                                                           |       |clklo| |            :
 *                                                           |unmuxed        |            :
 *                                                           |muxed_down     |            :
 *                                                           |muxed_up       |            :
 *          4.  set dp chan <hsc_id> hsc rate scaler to <word> [extended]                 :
 *                                                                                        :
 *                                                                                        :
 *  01/29/92    Dan     Added the [immediate] option to the marker statement.             :
 *  12/13/91    HCM     Moved function from dp_form_subs.c and added                      :
 *                       statements #3 & #4.                                              :
 *  10/24/91    Dan     Created with statement #1 & #2                                    :
 *........................................................................................:  
 */
EXPORT VOID dp_hsc_set_stmts (STMT *s, FP_LIST *fp_chan, WORD ssd_stmt) 
    {
    WORD        config_format   = HSX_CONFIG_UNCHANGED; 
    WORD        config_muxed    = HSX_CONFIG_UNCHANGED; 
#ifdef OBSOLETE
    WORD	record_type     = SSD_RECORD_DEFAULT;
#endif
    WORD        count;
    E_LIST     *el_adr          = NULL;
    E_LIST     *el_hsc;
    E_LIST     *el_size         = NULL;
    E_LIST     *el_label        = NULL;
    TEXT       *err_msg;
    WORD        flag_word       = 0;
    WORD        flags;
    FP_LIST    *fp_hsc          = NULL;   
    WORD        hsx_calc_flag   = DP_HSX_DELAY_CALC;    /* The default if [immediate] option left out */
    WORD        hsx_max_scaler;
    WORD        i;
    BOOL        load_flag       = NO;
    WORD        mask;
    WORD        muxed_down      = 0;
    WORD        muxed_up        = 0;
    WORD        opt_num;
    LEX_VAL     t;
    WORD        t_list          = 0;
    WORD        t_num           = 0;
    WORD        t_set;
    TEXT        txt_buf[257];
    WORD        unmuxed         = 0;
    BOOL        using_adr       = NO;

    /*
     *  SET DP CHAN <ch_expr> HSC: reg <wexpr> to <wexpr>
     */                                                   

    if (found_id ("reg"))
        {
        el_hsc = tsc_get_el (word_typ, DEFAULT_TC);
        need (K_TO);
        tsc_get_and_append_el (&el_hsc, word_typ, DEFAULT_TC);
        fp_hsc = tsc_build_fp (DP_CHAN_SET_HSC_REG, el_hsc);
        } 
    /*
     *  SET DP CHAN <HSC_ID> HSC: marker { | t1 | to <float> } [ ,{} ]  [immediate]
     *                                     | t2 |   
     *
     *  SET DP CHAN <HSC_ID> SSD: marker {[ | t1 | ] to <float> } [ ,{} ]  [immediate]
     *                                      | t2 |   
     */
    else if (found_id ("marker"))
        {
        el_hsc = (E_LIST *)NULL;        /* start with an empty list */

        do    /* evaluate multiple 'tx,ty to float,' segments */
            {
            t_set = 0;
        
            do    /* evaluate 'tx,ty' lists */
                {
                if (t_list == (DP_MARKER_T1 | DP_MARKER_T2))
                    p_error (ALL_OPTIONS, "timing edge");
        
                if (found_id ("t1"))
                    {
                    if (t_list & DP_MARKER_T1)
                        p_error (MULT_OPTION, "t1");
        
                    t_list |= DP_MARKER_T1;
                    t_set  |= DP_MARKER_T1;
                    }
        
                else if (found_id ("t2"))
                    {
                    if (t_list & DP_MARKER_T2)
                        p_error (MULT_OPTION, "t2");
        
                    t_list |= DP_MARKER_T2;
                    t_set  |= DP_MARKER_T2;
                    }
        
                else if ((ssd_stmt) && (t_list == 0))  /* if no markers specified for SSD */
                    t_list = t_set = DP_MARKER_T1 | DP_MARKER_T2;

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'t1' or 't2'");
        
                }   while (found (O_COMMA));
        
            need (K_TO); 

            if (ssd_stmt)
                t_set |= SSD_AP_FLAG;   /* specify in action packet that SSD was used */

            tsc_fill_and_append_int_el (&el_hsc, ST_WORD, t_set);
            tsc_get_and_append_el (&el_hsc, float_typ, DEFAULT_TC);
    
            }   while (found (O_COMMA));

        if (found_id ("immediate"))
            hsx_calc_flag = DP_HSX_IMMEDIATE_CALC;   /* if option left out, flag = DELAY_CALC */
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'immediate' or 'end of line'");
    
        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, 0);  /* NULL participation flag */
        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, hsx_calc_flag);

        fp_hsc = tsc_build_fp (DP_CHAN_HSC_MARKERS, el_hsc);
        }  

    /*
     *  SET DP CHAN <HSC_ID> HSC: config[uration] to { | format |clkhi| | } [,{}]
     *                                                 |        |clklo| |       
     *                                                 | unmuxed        |       
     *                                                 | muxed_down     |       
     *                                                 | muxed_up       |
     */
    else if ( (found_id ("config")) || (found_id ("configuration")) )
        { 
        need (K_TO);

        do
            {
            if   ( (config_format != HSX_CONFIG_UNCHANGED)
                && (config_muxed  != HSX_CONFIG_UNCHANGED)
                && ( !ssd_stmt || load_flag              ) )
                p_error (ALL_OPTIONS, "configuration");
        
            if (found_id ("format"))
                { 
                if (config_format != HSX_CONFIG_UNCHANGED)
                    {
                    if (ssd_stmt)
                        p_error (MULT_OPTION, "compare/format/record option");
                    else
                        p_error (MULT_OPTION, "format option");
                    }
                if (found_id ("clkhi"))
                    config_format = HSX_CONFIG_CLKHI;
                else if (found_id ("clklo"))
                    config_format = HSX_CONFIG_CLKLO;
                else if (ssd_stmt)
                    {
                    if (found_id ("rz"))
                        config_format = SSD_CONFIG_RZ;
                    else if (found_id ("irz"))
                        config_format = SSD_CONFIG_IRZ;
                    else if (found_id ("ro"))
                        config_format = SSD_CONFIG_RO;
                    else if (found_id ("iro"))
                        config_format = SSD_CONFIG_IRO;
                    else if (found_id ("nrz"))
                        config_format = SSD_CONFIG_NRZ;
                    else if (found_id ("inrz"))
                        config_format = SSD_CONFIG_INRZ;
                    else if ( (found_id ("hi")) || (found_id ("high")) )
                        config_format = SSD_CONFIG_HIGH;
                    else if ( (found_id ("lo")) || (found_id ("low")) )
                        config_format = SSD_CONFIG_LOW;
                    else if (found_id ("no_change"))
                        config_format = SSD_CONFIG_NOCHANGE;
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'clkhi', 'clklo', 'hi[gh]', 'inrz', 'iro', 'irz', 'lo[w]', 'no_change', 'nrz', 'ro', or 'rz'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'clkhi' or 'clklo'");

                }

            else if ( ssd_stmt && (found_id ("compare")) )
                { 
                if (config_format != HSX_CONFIG_UNCHANGED)
                    p_error (MULT_OPTION, "compare/format/record option");

                if (found_id ("data"))
                    config_format = SSD_COMPARE_DATA;
                else if (found_id ("logic"))
                    config_format = SSD_COMPARE_LOGIC;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'data' or 'logic'");
                }


    /*
     *  SET DP CHAN <HSC_ID> SSD : to record data at | <label>[[<ipg_no]] [ for <word> max cpa vectors ] |
     *                                               | adr <word>          for <word> max cpa vectors   |
     */
            else if ( ssd_stmt && (found_id ("record")) )
                { 
                if (config_format != HSX_CONFIG_UNCHANGED)
                    p_error (MULT_OPTION, "compare/format/record option");

                config_format = SSD_RECORD_DATA;
                flag_word |= 1;  /* Tell the driver that it is an SSD record statement */

                need_id ("data");
                need (K_AT);

                if (found_id ("adr") || found_id ("address"))
                    {
#ifdef OBSOLETE
                    record_type = SSD_RECORD_ADDRESS; /* record type is address */
#endif
                    el_adr = tsc_get_el (word_typ, DEFAULT_TC);
                    using_adr = YES;
                    }
                else
                    {
		    /* Alignment project */
		    p_error(GENERIC, "Pattern no longer supported");
                    }
                t = get_tok();
                back_tok (t); 
                if ( t == L_EOL || t == O_COMMA ) 
                    { 
		    /* Alignment project */
		    p_error(GENERIC, "Pattern no longer supported");
                    }
                else if (found (K_FOR))
                    {
                    el_size = tsc_get_el (word_typ, DEFAULT_TC);
                    need_id ("max");
                    need_id ("cpa");
                    need_id ("vectors");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'for', 'end of line', or ','");

               }

            else if ( (unmuxed = found_id("unmuxed")) || (muxed_up = found_id("muxed_up"))
                   || (muxed_down = found_id("muxed_down")) )
                {
                if (config_muxed != HSX_CONFIG_UNCHANGED)
                    p_error (MULT_OPTION, "mux option");

                if (unmuxed)
                    config_muxed = HSX_CONFIG_UNMUXED;
                else if (muxed_up)
                    config_muxed = HSX_CONFIG_MUXED_UP;
                else if (muxed_down)
                    config_muxed = HSX_CONFIG_MUXED_DOWN;
                }

            else if ( ssd_stmt && (found (K_LOAD)) )
                { 
                if (load_flag)
                      p_error (MULT_OPTION, "load");
                load_flag = YES;
                fp_hsc = tsc_build_fp (DP_CHAN_LOAD_CURRENT, dp_eval_load_args ());
                }

            else
                {
                txt_buf[0]  = (TEXT)0;
                err_msg     = txt_buf;

                if ( !ssd_stmt )
                    flags = ( 1 | 4 | 8 );  /* compare, record, load */
                else if ( load_flag )
                    flags = 8;              /* load */
                else
                    flags = 0;


                if ( config_muxed != HSX_CONFIG_UNCHANGED )
                    flags |= ( 0x10 | 0x20 | 0x40 );    /* muxed_down, muxed_up, unmuxed */

                if ( config_format != HSX_CONFIG_UNCHANGED )
                    flags |= ( 1 | 2 | 4 );     /* compare, format, record */

                for ( i = 0, mask = 1, opt_num = 0; i < NUMBER_CONFIG_OPTIONS; i++, mask <<= 1 )
                    if (flags & mask)
                        opt_num++;

                for ( i = 0, mask = 1, count = 0; i < NUMBER_CONFIG_OPTIONS; i++, mask <<= 1 )
                    {
                    if (!(flags & mask))
                        {
                        strcat (err_msg, config_choices[i]);
                        count++;

                        if (count == (NUMBER_CONFIG_OPTIONS - opt_num))
                            i = NUMBER_CONFIG_OPTIONS;
                        else if (count == (NUMBER_CONFIG_OPTIONS - 1 - opt_num))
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

        if (ssd_stmt)
            flag_word |= SSD_AP_FLAG;  /* Tell the driver that it is an SSD statement */

        el_hsc = tsc_fill_int_el (ST_WORD, flag_word);
        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, config_format);
        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, config_muxed);

        /* append the record block 'address' and 'size' */
        if ( el_adr )
            tsc_append_el (&el_hsc, el_adr);
        else
            tsc_fill_and_append_int_el (&el_hsc, ST_WORD, 0);

        if ( el_size )
            tsc_append_el (&el_hsc, el_size);
        else
            tsc_fill_and_append_int_el (&el_hsc, ST_WORD, 0);
#ifdef OBSOLETE
        /* append the record type and record label name */
        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, record_type);

        if (el_label)
            tsc_append_el (&el_hsc, el_label);
        else
            tsc_fill_and_append_int_el(&el_hsc, ST_WORD, 0);
#endif
        /* Need to append here in case the 'load' function packet was created */
        tsc_build_and_append_fp (&fp_hsc, DP_CHAN_HSC_CONFIG, el_hsc);
        } 

    /*
     *  SET DP CHAN <HSC_ID> | HSC |: rate scaler to <word>
     *                       | SSD |
     */
    else if (found_id ("rate"))
        {
        need_id ("scaler");
        need (K_TO);
        el_hsc = tsc_get_el (word_typ, DEFAULT_TC);

        if (found_id ("extended"))
            hsx_max_scaler = (ssd_stmt) ? (DP_SSD_EXTENDED_SCALER | SSD_AP_FLAG) : DP_HSC_EXTENDED_SCALER;
        else if (found (L_EOL))
            hsx_max_scaler = (ssd_stmt) ? (DP_SSD_NORM_SCALER | SSD_AP_FLAG) : DP_HSC_NORM_SCALER;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'extended' or 'end of line'");

        tsc_fill_and_append_int_el (&el_hsc, ST_WORD, hsx_max_scaler);

        fp_hsc = tsc_build_fp (DP_CHAN_HSC_SCALER, el_hsc);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'reg', 'marker', 'config[uration]', or ' rate'");
    
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_hsc, fp_end);
    return;
    }

/* -h- VOID dp_hsc_read_stmts (s, fp_chan, read_ssd) ..............................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *      BOOL        read_ssd    - flag for reading ssd not hsc                    :
 *                                                                                :
 *      Parses and forms write action packet for the following hsc statements:    :
 *          1. read dp chan <ch_expr> hsc reg <wexpr> into <wexpr>                :
 *                                                                                :
 *          2. read dp chan |<word>| ssd record memory from ...                   :
 *                          |<set> |                                              :
 *                          |<list>|                                              :
 *                                                                                :
 *  ... |<label>[[<igen_no>]] [with offset <word>] [for <word> cpa vectors]| ...  :
 *      |adr <lword> [with offset <word>] for <word> cpa vectors           |      :
 *                                                                                :
 *          ... ||cvl| data into <warray>       | ...                             :
 *              ||cvh|                          |                                 :
 *              |compare data into |<lwarray>  ||                                 :
 *                                 |<int_array>|                                  :
 *                                                                                :
 *              ... [modulo <integer>] [overflow into <bool_var]                  :
 *                                                                                :
 *  12/13/91    HCM     Moved function from dp_form_subs.c and updated it         :
 *  10/24/91    Dan     Created with statement #1                                 :
 *................................................................................:  
 */
EXPORT VOID dp_hsc_read_stmts (STMT *s, FP_LIST *fp_chan, BOOL read_ssd) 
    {
    DIM_LIST       *dim_ptr;
    LCOUNT          dim_size;
    E_LIST         *el_adr;
    E_LIST         *el_for = NULL;
    E_LIST         *el_hsc;
    E_LIST         *el_packed = NULL;
    E_LIST         *el_size = NULL;
    COUNT           expr_pos;
    FP_LIST        *fp_read;
    FP_LIST        *fp_hsc;   
    LVAL            lval_overflow;
    LVAL            lval_read;
    BOOL            modulo_used = NO;
    BOOL            overflow_into;
    WORD            read_type;
    LEX_VAL         t;
    BOOL            using_adr = NO;

#define     COMPARE     0x8000
#define     CVH         0x4000
#define     CVL         0x2000
#define     USE_FOR     0x1000
#define     READ_PARALLEL 0x800
#define     MODULO_USED 0x400
#define     PACKED_USED 0x200

    /*
     *  READ DP CHAN <ch_expr> HSC: reg <wexpr> into <wexpr>
     *                         SSD:
     */                                                   
    if (found_id ("reg"))
        {
        el_hsc = tsc_get_el (word_typ, DEFAULT_TC);
        fp_hsc = tsc_build_fp (DP_CHAN_READ_HSC_REG, el_hsc);

        need_id ("into");
        get_lval (&word_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_hsc, fp_end);
        return;
        }
    else if ( !read_ssd )
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'reg'");
    else if (found_id ("record"))
        {
        need_id("memory");
        need_id("from");
        if (found_id ("adr") || found_id ("address"))
            {
            el_adr = tsc_get_el (lword_typ, DEFAULT_TC);
            el_size = (E_LIST *)NULL;
            using_adr = YES;
            }
        else
            {
            /* Alignment project */
	    p_error(GENERIC, "Pattern no longer supported");
            }

        if (found_id ("with"))
            {
            need_id("offset");
            tsc_get_and_append_el(&el_adr, word_typ, DEFAULT_TC);
            }
        else
            tsc_fill_and_append_int_el(&el_adr, ST_WORD, 0);

        if ( el_size )
            tsc_append_el ( &el_adr, el_size );
        else
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, 0);

        if (found (K_FOR))
            {
            el_for = tsc_get_el (lword_typ, DEFAULT_TC);
            need_id("cpa");
            need_id("vectors");
            }

        t = get_tok();
        expr_pos = curval.pos;
        back_tok(t);

        if (found_id ("compare"))
            read_type = COMPARE;
        else if (found_id ("cvl"))
            read_type = CVL;
        else if (found_id ("cvh"))
            read_type = CVH;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'compare', 'cvl', or 'cvh'");

        if (found_id ("parallel"))
            {
            if ((fp_chan->opcode == DP_LIST) || (fp_chan->opcode == DP_LIST_VD))
                fp_chan->opcode++;
            else
                p_error (GENERIC, "list required with parallel");
            if ( read_type & COMPARE )
                p_error (GENERIC, "compare not allowed with parallel");
            read_type |= READ_PARALLEL;
            need_id("data");
            }
        else if (!(found_id ("data")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'parallel' or 'data'");

        need_id("into");

        if ( read_type & READ_PARALLEL )
            get_lval (&wd_array_typ, &lval_read, ANY_ARRAY);
        else
            get_lval (&int_lwrd_wrd_array_typ, &lval_read, ANY_ARRAY);

        dim_size = 1;
        for (dim_ptr = lval_read.typ.dim; dim_ptr;dim_ptr = dim_ptr->next)
            dim_size *= dim_ptr->hi;

        if (!el_for)
            if ( using_adr )
                if (!dim_size)
                    {
                    if ( read_type & CVL )
                        p_error_pos (MISSING_TOK, expr_pos, "cvl", "'for'");
                    else if ( read_type & CVH )
                        p_error_pos (MISSING_TOK, expr_pos, "cvh", "'for'");
                    else
                        p_error_pos (MISSING_TOK, expr_pos, "compare", "'for'");
                    }

        if ( read_type & READ_PARALLEL )
            {
            need_id("packed");
            read_type |= PACKED_USED;
            el_packed = tsc_get_el (integer_typ, DEFAULT_TC);
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, 0 );
            }
        else
            {
        /* packed and not parallel ...
            if ( found_id ( "packed" ))
                {
                read_type |= PACKED_USED;
                el_packed = tsc_get_el (integer_typ, DEFAULT_TC);
                }
        */
            if  ( found_id ( "modulo" ))
                {
                modulo_used = YES;
                tsc_get_and_append_el(&el_adr, integer_typ, DEFAULT_TC);
                }
            else
                tsc_fill_and_append_int_el(&el_adr, ST_LWORD, 32 );
            }

        if ( el_for )
            read_type |= USE_FOR;

        read_type |= lval_read.typ.base_typ;
        tsc_fill_and_append_int_el(&el_adr, ST_WORD, read_type);

        if ( found_id ( "overflow" ))
            {
            need_id("into");
            tsc_fill_and_append_int_el(&el_adr, ST_WORD, YES );
            get_lval (&bool_typ, &lval_overflow, DEFAULT_TC);
            overflow_into = YES;
            }
        else
            {
            overflow_into = NO;
            if (!found (L_EOL))
                {
                if ( el_packed )
                    {
                    if ( ( read_type & READ_PARALLEL ) || modulo_used )
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'overflow' or 'end of line'");
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'modulo', 'overflow', or 'end of line'");
                    }
                else if ( modulo_used )
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'overflow' or 'end of line'");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'modulo', 'overflow', or 'end of line'");
                }
            else
                tsc_fill_and_append_int_el(&el_adr, ST_WORD, NO );
            }

        tsc_fill_and_append_int_el(&el_adr, ST_WORD, 0); /* a place for shift count */
        if ( el_for )
            tsc_append_el ( &el_adr, el_for );
        else
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, dim_size);


        tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &lval_read);

        if ( overflow_into )
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_overflow);

        if ( el_packed )
            tsc_append_el ( &el_adr, el_packed );

        fp_read = tsc_build_fp( DP_SSDP_READ_REC_MEM, el_adr);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_read, fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'reg' or 'record'");
    }

/* -h- VOID dp_ssd_load_stmts (s, fp_chan) ........................................
 *                                                                                :
 *      STMT        *s          - the statement that is parsed                    :
 *      FP_LIST     *fp_chan    - function packet for the chan expr               :
 *                                                                                :
 *      Parses and forms write action packet for the following hsc statements:    :
 *          1. load dp chan <ch_expr> ssd record mamory at <label> ... with <wexpr> :
 *                                                                                :
 *          2. load dp chan |<word>| ssd record memory at ...                     :
 *                          |<set> |                                              :
 *                          |<list>|                                              :
 *                                                                                :
 *  ... |<label>[[<igen_no>]] [with offset <word>] [for <word> cpa vectors]| ...  :
 *      |adr <lword> [with offset <word>] for <word> cpa vectors           |      :
 *                                                                                :
 *          ... with <warray> [modulo <integer>]                                  :
 *                                                                                :
 *................................................................................:
 */
EXPORT VOID dp_ssd_load_stmts (STMT *s, FP_LIST *fp_chan)
    {
    DIM_LIST       *dim_ptr;
    LCOUNT          dim_size;
    E_LIST         *el_adr;
    E_LIST         *el_array;
    E_LIST         *el_for = NULL;
    E_LIST         *el_size = NULL;
    COUNT           expr_pos;
    FP_LIST        *fp_load;
    LEX_VAL         t;
    BOOL            using_adr = NO;

    /*
     *  LOAD DP CHAN <ch_expr> SSD record memory at ...
     *
     */
    need_id("ssd");
    need_id("record");
        {
        need_id("memory");
        need(K_AT);
        if (found_id ("adr") || found_id ("address"))
            {
            el_adr = tsc_get_el (lword_typ, DEFAULT_TC);
            el_size = (E_LIST *)NULL;
            using_adr = YES;
            }
        else    /*  need the label bif */
            {
            p_error(GENERIC, "Pattern no longer supported");
            }

        t = get_tok();
        expr_pos = curval.pos;
        back_tok(t);

        if (found (K_FOR))
            {
            tsc_fill_and_append_int_el(&el_adr, ST_WORD, 0);/* null offset */
            el_for = tsc_get_el (lword_typ, DEFAULT_TC);
            need_id("cpa");
            need_id("vectors");
            need_id("with");
            }
        else if (found_id ("with"))
            {
            if (found_id("offset"))
                {
                tsc_get_and_append_el(&el_adr, word_typ, DEFAULT_TC);

                if (found (K_FOR))
                    {
                    el_for = tsc_get_el (lword_typ, DEFAULT_TC);
                    need_id("cpa");
                    need_id("vectors");
                    }
                else
                    {
                    t = get_tok();
                    expr_pos = curval.pos;
                    back_tok(t);
                    }
                need_id("with");
                }
            else
                tsc_fill_and_append_int_el(&el_adr, ST_WORD, 0);
            }
        else
            need_id("with");

        if ( el_size )
            tsc_append_el ( &el_adr, el_size );
        else
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, 0);

        el_array        = tsc_get_el (int_lwrd_wrd_array_typ, ANY_ARRAY);
        el_array->flags = BLK_DATA;

        dim_size = 1;
        for (dim_ptr = el_array->expr->typ.dim; dim_ptr;dim_ptr = dim_ptr->next)
            dim_size *= dim_ptr->hi;

        if (!el_for)
            if ( using_adr )
                if (!dim_size)
                    p_error_pos (MISSING_TOK, expr_pos, "with", "'for'");

        if ( found_id ( "modulo" ))
            tsc_get_and_append_el(&el_adr, integer_typ, DEFAULT_TC);
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'modulo' or 'end of line'");
        else
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, 16 );

        tsc_fill_and_append_int_el(&el_adr, ST_WORD, el_array->expr->typ.base_typ);

        tsc_fill_and_append_int_el(&el_adr, ST_WORD, 0); /* a place for shift count */
        if ( el_for )
            tsc_append_el ( &el_adr, el_for );
        else
            tsc_fill_and_append_int_el(&el_adr, ST_LWORD, dim_size);

        fp_load = tsc_build_fp( DP_SSDP_LOAD_REC_MEM, el_adr);
        tsc_build_write_ap (s, el_array, fp_dev, fp_chan, fp_load, fp_end);
        }
    }

/* -h-   SYMBOL *found_ssdp_record()
 *
 *      Returns a pointer to a ssdp_record symbol if one is found as the next token
 *      or NULL if it is not found.  If it is not found, it leaves then token
 *      where it was when the routine was entered.
 *
 *      If an undefined or multiply resolved symbol is found, an error is
 *      issued.  It is not an error for a symbol of a different type to be
 *      found.
 */

SYMBOL *found_ssdp_record()
    {
    SYMBOL  *sym;

    if (found (L_IDENT))
        {
        sym = lookup (curval.vals.id);
        check_symbol_def (sym);
        //if (sym->typ.base_typ == ST_SSD_BLOCK )
            //return (sym);
        //else /* not a ssdp_record label */
            //{
            //back_tok (L_IDENT);
            //return (NULL);
            //}
        }

    return (NULL);
    }


