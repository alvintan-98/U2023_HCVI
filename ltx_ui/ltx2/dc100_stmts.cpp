/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * dc100_stmts.c  --  Parser for LTX2 DC100 test statements.
 * 
 *******************************************************************************
 */

#include <stdlib.h>

#include "include/dc100_stmts.h"
#include "include/dc100.h"
#include "include/cedsubs.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/expr.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
/* #include "include/gpib_cmds.h" */
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/dps_fcttab.h"
#include "include/saps.h"
#include "include/bif.h"/* needed for F_CONNECT_DVM_CRATE */
#include "include/tsc_subs.h"

/***************************************************************/


/*-h- void dc100_set_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *      Parses a "set dc100 ..." test statement and returns it
 *
 *   SYNTAX:
 *
 *   set dc100 | to [max <fexpr>] [max_dev <fexpr>] [filter |on/off|] |
 *
 *            or
 *                                                          | <wexpr>  |
 *             | ltx_internal_use_only | common_mode_dac to | nominal  | | |
 *                                                          |calibrated|                      
 *                                    or
 *
 *                                     | cal_dac to <fexpr> | |
 *
 *                                    or
 *                                             [reset]
 *                                     | debug [no_cvt] [no_cal] |
 *
 *                                    or
 *
 *                                     | mode <w_expr> to <w_expr> |
 *                                     | cal factor <w_expr> to <lword> | 
 */
void dc100_set_stmts  (STMT    *s)
    {
    FP_LIST *fp_set = (FP_LIST *)NULL;
    E_LIST  *el     = (E_LIST  *)NULL;
    TSC_OPT def_opt;
    TSC_OPT max_opt;
    TSC_OPT maxdev_opt;
    TSC_OPT flt_opt;

    /* initialize *_opt */
    def_opt.found       = NO;
    max_opt.found       = NO;
    maxdev_opt.found    = NO;
    flt_opt.found       = NO;

    /* start parsing */
    if (found(K_TO))
        {
        def_opt.found = YES;
        
        sprintf (def_opt.err_txt, "%s",
                 "'max', 'max_dev', or 'filter'");

        sprintf (max_opt.err_txt, "%s", 
                    "'max_dev', 'filter', or 'end of line'");      

        sprintf (maxdev_opt.err_txt, "%s",
                 "'filter', or 'end of line'");

        sprintf (flt_opt.err_txt, "%s",
                 "'end of line'");

        if (found_id ("max"))
            {
            max_opt.found = YES;
            el = tsc_get_el (float_typ, DEFAULT_TC);
            tsc_build_and_append_fp (&fp_set, DPS_DC100_MAX_V, el);
            }
        if (found_id ("max_dev"))
            {
            maxdev_opt.found = YES;
            el = tsc_get_el (float_typ, DEFAULT_TC);
            tsc_build_and_append_fp (&fp_set, DPS_DC100_MAX_DEV, el);
            }
        if (found_id ("filter"))
            {
            flt_opt.found = YES;
            if (found_id("on"))
                el = tsc_fill_int_el (ST_WORD,1);
            else if (found_id("off"))
                el = tsc_fill_int_el (ST_WORD,0);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'on' or 'off'");
            
            tsc_build_and_append_fp (&fp_set, DPS_DC100_FILTER, el);
            }
        tsc_check_opt_errs (&flt_opt, &maxdev_opt, &max_opt, &def_opt);

        if (!flt_opt.found) /* if this option is omitted then default is filter off */
            {
            el = tsc_fill_int_el (ST_WORD,0);
            tsc_build_and_append_fp (&fp_set, DPS_DC100_FILTER, el);
            }
        }
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("common_mode_dac"))
            {
            need (K_TO);
            if (found_id("nominal"))
                {
                el = tsc_fill_int_el (ST_WORD, DC100_NOMINAL);
                /*tsc_fill_and_append_int_el (&el, ST_WORD, 0);*/
                fp_set = tsc_build_fp (DPS_DC100_SET_CMRR, el);
                }
            else if (found_id("calibrated"))
                {
                el = tsc_fill_int_el (ST_WORD, DC100_CALIBRT);
                /*tsc_fill_and_append_int_el (&el, ST_WORD, 0);*/
                fp_set = tsc_build_fp (DPS_DC100_SET_CMRR, el);
                }
            else
                {
                el = tsc_fill_int_el (ST_WORD, DC100_VALUE);
                /*tsc_get_and_append_el (&el, ST_WORD, DEFAULT_TC);*/
                tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
                fp_set = tsc_build_fp (DPS_DC100_SET_CMRR, el);
                }   
            }
        else if (found_id("cal_dac"))
            {
            need (K_TO);
            fp_set = tsc_build_fp (DPS_DC100_SET_CAL, tsc_get_el (float_typ, DEFAULT_TC)); 
            }
        
        else if (found_id("debug"))
            {
            WORD dbg_flg = DC100_DBG_MSGS;

            if (found(K_RESET)) /*_id("reset"))*/
                dbg_flg = DC100_DBG_RESET;

            fp_set = tsc_build_fp (DPS_DC100_DBG, tsc_fill_int_el (ST_WORD, dbg_flg));          
            }
        
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'common_mode_dac' or 'cal_dac'");
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'to'");
    
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }

/*-h- void dc100_conn_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *      Parses a "connect dc100 ..." test statement and returns it.
 *
 *   SYNTAX:
 *
 * connect dc100 to | dvm |
 *
 *                 or
 *
 *                  | ltx_internal_use_only cal |[cmrr]
 *
 *                 or 
 *                                 |   balanced   |       
 *                  | chan <wexpr> |single ended +| |[with [max <fexpr>][max_dev <fexpr>][filter |on|off|]
 *                                 |single ended -|     
 */
void dc100_conn_stmts (STMT    *s)                            
    {                                                         
    FP_LIST *fp_chan = (FP_LIST *)NULL;                       
    FP_LIST *fp_conn = (FP_LIST *)NULL;                       
    FP_LIST *fp_opt  = (FP_LIST *)NULL;                       
    E_LIST  *el      = (E_LIST  *)NULL;                       
    TSC_OPT def_opt;                                          
    TSC_OPT max_opt;                                          
    TSC_OPT maxdev_opt;
    TSC_OPT flt_opt;
    ARG_LIST  *tmid;         /* A tmid word */

    /* initialize *_opt */
    def_opt.found       = NO;
    max_opt.found       = NO;
    maxdev_opt.found    = NO;
    flt_opt.found       = NO;
    
    /* start parsing */
    need (K_TO);
    if (found_id ("dvm"))
        {
        fp_conn = tsc_build_fp (DPS_DC100_DVM, (E_LIST  *)NULL);
/* Needs further discussion */
        /* Push the TMID & Bank No. on the TC stack */
        tmid = fill_expr_arg (tsc_fill_int_expr (ST_WORD, TM_DC100));
        /* TM_DC100 is equiv. to TM_DPS_1 'ergo' its bank specific */
        tmid->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 99));
        tmid->next->next = NULL;
        /* Create and set up a statement for TC bif: connect_dvm_crate() */
        s->cont = new_stmt();
        s->cont->s_type = PROC_CALL;

        fill_proc_call( s->cont, F_CONNECT_DVM_CRATE, no_typ, tmid);        
        }
    else if (found_id("ltx_internal_use_only"))
        {
        /* jrm - add disconnect chan relays here */
        fp_conn = tsc_build_fp_fast (DPS_DC100_CHAN, ST_WORD, 0);
        need_id("cal");
        if (found_id ("cmrr"))
            tsc_build_and_append_fp_fast (&fp_conn, DPS_DC100_CONN, ST_WORD, DC100_CAL_CMRR);
            /*fp_conn = tsc_build_fp_fast (DPS_DC100_CONN, ST_WORD, DC100_CAL_CMRR);*/
        else
            tsc_build_and_append_fp_fast (&fp_conn, DPS_DC100_CONN, ST_WORD, DC100_CAL);
            /*fp_conn = tsc_build_fp_fast (DPS_DC100_CONN, ST_WORD, DC100_CAL);*/
        }
    else if (found_id ("chan"))
        {
        /* get the channel info */
        fp_chan = tsc_build_fp (DPS_DC100_CHAN, tsc_get_el(word_typ, DEFAULT_TC));
        
        /*check for modes */
        if (found_id ("balanced"))
            fp_conn = tsc_build_fp_fast (DPS_DC100_CONN, ST_WORD, DC100_BALANCED);
        else if (found_id ("single"))
            {
            need_id ("ended");
            
            if (found (O_PLUS))
                fp_conn = tsc_build_fp_fast (DPS_DC100_CONN, ST_WORD, DC100_SE_POS);
            else if (found (O_MINUS))
                fp_conn = tsc_build_fp_fast (DPS_DC100_CONN, ST_WORD, DC100_SE_NEG);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'+' or '-'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'balanced' or 'single_ended'");

        if (found_id ("with"))
            {
            def_opt.found = YES;
        
            /* initialize option error text */
            sprintf (def_opt.err_txt, "%s",
                     "'max', 'max_dev', or 'filter'");
    
            sprintf (max_opt.err_txt, "%s", 
                     "'max_dev', 'filter', or 'end of line'");      
    
            sprintf (maxdev_opt.err_txt, "%s",
                     "'filter', or 'end of line'");
    
            sprintf (flt_opt.err_txt, "%s",
                     "'end of line'");
            
            /* now check for options */
            if (found_id ("max"))
                {
                max_opt.found = YES;
                el = tsc_get_el (float_typ, DEFAULT_TC);
                tsc_build_and_append_fp (&fp_opt, DPS_DC100_MAX_V, el);
                }
            if (found_id ("max_dev"))
                {
                maxdev_opt.found = YES;
                el = tsc_get_el (float_typ, DEFAULT_TC);
                tsc_build_and_append_fp (&fp_opt, DPS_DC100_MAX_DEV, el);
                }
            if (found_id ("filter"))
                {
                flt_opt.found = YES;
                if (found_id("on"))
                    el = tsc_fill_int_el (ST_WORD,1);
                else if (found_id("off"))
                    el = tsc_fill_int_el (ST_WORD,0);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                             "'on' or 'off'");
                
                tsc_build_and_append_fp (&fp_opt, DPS_DC100_FILTER, el);
                }
            tsc_check_opt_errs (&flt_opt, &maxdev_opt, &max_opt);
            }
        
        if (!flt_opt.found) /* if this option is omitted then default is filter off */
            {
            el = tsc_fill_int_el (ST_WORD,0);
            tsc_build_and_append_fp (&fp_opt, DPS_DC100_FILTER, el);
            }
            
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'chan' or 'dvm'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_conn, fp_opt, fp_end);
    }

/*-h- void dc100_dcon_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *      Parses a "disconnect dc100 ..." test statement and returns it
 *
 *   SYNTAX:
 *
 *   disconnect dc100 [dvm]
 *                    [ltx_internal_use_only cal]
 */
void dc100_dcon_stmts (STMT    *s)            
    {
    FP_LIST   *fp_dcon = (FP_LIST *)NULL;
    E_LIST    *el      = (E_LIST  *)NULL;
    ARG_LIST  *tmid;         /* A tmid word */
        
    /* start parsing */
    if (found_id ("dvm"))
        {
        fp_dcon = tsc_build_fp_fast (DPS_DC100_DCON, ST_WORD, DC100_DVM);
/*  Needs further discussion */
	/* Push the TMID & Bank No. on the TC stack */
	tmid = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 0));
        /* 0 means disconnect */
        tmid->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 0));
        tmid->next->next = NULL;
        /* Create and set up a statement for TC bif: connect_dvm_crate() */
        s->cont = new_stmt();
        s->cont->s_type = PROC_CALL;

        fill_proc_call( s->cont, F_CONNECT_DVM_CRATE, no_typ, tmid);        
        }
    else if (found_id("ltx_internal_use_only"))
        {
        need_id("cal");
        fp_dcon = tsc_build_fp_fast (DPS_DC100_DCON, ST_WORD, (DC100_CAL | DC100_CAL_CMRR));
        }
    else
        {
        /* otherwise disconnect channels and make an idle connection */
        fp_dcon = tsc_build_fp_fast (DPS_DC100_CHAN, ST_WORD, 0);
        tsc_build_and_append_fp_fast (&fp_dcon, DPS_DC100_DCON, ST_WORD, DC100_DVM);
        tsc_build_and_append_fp_fast (&fp_dcon, DPS_DC100_CONN, ST_WORD, DC100_IDLE);
        }
    
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
    }

/*-h- void dc100_meas_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *  SYNTAX:
 *
 *  measure dc100 [diff [save null]] [avg [<wexpr>]] into <f_var>
 */
void dc100_meas_stmts (STMT    *s)            
    {
    FP_LIST *fp_meas = (FP_LIST *)NULL;
    E_LIST  *el      = (E_LIST  *)NULL;
    E_LIST  *el_opt  = (E_LIST  *)NULL;
    LVAL    lv;
    BOOL    hv_into  = NO;
    WORD    ms_mode  = 0;
    WORD    dif_opt  = 0;
    
    if (found_id("diff"))
        {
        ms_mode |= DC100_DIFF;
        if (found_id("save"))
            {
            need (K_NULL);
            dif_opt |= DC100_SV_NULL;
            }
        tsc_fill_and_append_int_el (&el_opt, ST_WORD, dif_opt);
        }

    if (found_id ("avg"))
        {
        ms_mode |= DC100_AVERAGE;
        if (found_id("into"))
            {
            hv_into = YES;
            tsc_fill_and_append_int_el (&el_opt, ST_WORD, DC100_AVG_DFLT);
            }
        else
            tsc_get_and_append_el (&el_opt, word_typ, DEFAULT_TC);
        }

    tsc_fill_and_append_int_el (&el, ST_WORD, ms_mode);
    tsc_append_el (&el, el_opt);
    fp_meas = tsc_build_fp (DPS_DC100_MS, el);
    
    tsc_build_write_ap (s,(E_LIST *)NULL, fp_dev, fp_meas, fp_end);
    
    if (!hv_into)
        need_id("into");
    
    /*get_lval (&float_typ, &lv, DEFAULT_TC);*/
    get_lval (&flt_lword_typ, &lv, DEFAULT_TC);
    tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
    }
 
/*-h- void dc100_null_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 *
 *  SYNTAX:
 *
 *  null dc100 [avg [<wexpr>]] [nowait]
 */
void dc100_null_stmts (STMT    *s)            
    {
    FP_LIST *fp_null  = (FP_LIST *)NULL;
    FP_LIST *fp_wait  = (FP_LIST *)NULL;
    E_LIST  *el       = (E_LIST  *)NULL;
    WORD     wait     = NO;
    WORD     avg_dflt = NO;

    if (found_id ("avg"))
        {
        el = tsc_fill_int_el (ST_WORD, DC100_AVERAGE);
        
        if (found(L_EOL))
            {
            wait = YES;
            avg_dflt = YES;
            }
        else if (found_id ("nowait"))
            avg_dflt = YES;
        
        if (avg_dflt)
            tsc_fill_and_append_int_el (&el, ST_WORD, DC100_AVG_DFLT);
        else
            {
            tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
            if (!found_id ("nowait"))
                wait = YES;
            }
        }
    else/* no averaging */
        el = tsc_fill_int_el (ST_WORD, DC100_VANILLA);
    
    fp_null = tsc_build_fp (DPS_DC100_NULL, el);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_null, fp_end);

    if (wait)
        {
        s->cont                          = new_stmt();
        s->cont->s_type                  = AP_WRITE;
        s->cont->typ.write_ap.w_ap_flags = 0;
        s->cont->typ.write_ap.device     = TM_DC100;
        
        fp_wait = tsc_build_fp (DPS_DC100_DBG, tsc_fill_int_el (ST_WORD, DC100_DBG_RESET));
        tsc_build_write_ap (s->cont, (E_LIST *)NULL, tsc_build_fp(TM_DC100, (E_LIST *)NULL), fp_wait, fp_end);
        }
    }

/*-h- void dc100_load_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 *
 *  SYNTAX:
 *
 *  load dc100 ltx_internal_use_only [nominal] cal factors
 */
void dc100_load_stmts (STMT    *s)
    {
    FP_LIST *fp_load = (FP_LIST *)NULL;
    if (!found_id("ltx_internal_use_only"))
        p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
    else
        {
        if (found_id ("nominal"))  
            {
            need_id ("cal");
            need_id ("factors");
            fp_load = tsc_build_fp (DPS_DC100_NOM_CAL, (E_LIST  *)NULL);
            }

        else if (found_id ("cal"))  
            {
            need_id ("factors");
            fp_load = tsc_build_fp (DPS_DC100_LOAD_CAL, (E_LIST  *)NULL);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'nominal' and/or 'cal factors'");
        }
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);    
    }

/*-h- void dc100_store_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 *
 *  SYNTAX:
 *
 *                                    
 *  store dc100 ltx_internal_use_only | cal factors |           
 *                                        or                    
 *                                    | common_mode_dac <wexpr>|
 */
void dc100_store_stmts (STMT    *s)
    {
    FP_LIST *fp_store = (FP_LIST *)NULL;
    E_LIST  *el       = (E_LIST  *)NULL;
    
    if (!found_id("ltx_internal_use_only"))
        p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
    else
        {
        if (found_id ("cal"))  
            {
            need_id ("factors");
            fp_store = tsc_build_fp (DPS_DC100_STORE_CAL, (E_LIST  *)NULL);
            }
        else if (found_id ("common_mode_dac"))
            {
            el = tsc_fill_int_el (ST_WORD, (DC100_VALUE | DC100_SAV_BIT));
            tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
            fp_store = tsc_build_fp (DPS_DC100_SET_CMRR, el); 
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal factors'");
        }
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_store, fp_end);    
    }

/*-h- void dc100_write_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *  SYNTAX:
 *
 *                                    
 *  write dc100 ltx_internal_use_only   [gain]  cals for filter <w_expr> with <f_array>
 *                                     [offset] 
 *                                        or
 *                                      [dif]   cals for filter <w_expr> range <w_expr> with <f_array>
 *                                        or
 *                                   [bit error] cals with <f_array>
 *
 *                                    [cal_src] |[pos]| voltages with <f_array>
 *                                               [neg]
 *
 *                                     [g256] gain with <f_expr>
 *
 *                                    [dp_dac] cals with <w_expr>
 */
void dc100_write_stmts (STMT    *s)
    {
    FP_LIST *fp_write = (FP_LIST *)NULL;
    E_LIST  *el       = (E_LIST  *)NULL;
    E_LIST  *ell       = (E_LIST  *)NULL;
    E_LIST  *el_arr   = (E_LIST  *)NULL;
    WORD    opt, cmd, chk = YES;
    
    if (!found_id("ltx_internal_use_only"))
        p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
    else if (found_id("dp_dac"))
        {
        if (found_id("offset"))
            opt = 0;
        else if (found_id("reference"))
            opt = 1;
        need_id ("with");
        el = tsc_fill_int_el (ST_WORD, opt);
        tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
        fp_write  = tsc_build_fp (DPS_WRT_DP_DAC, el);
        }
    
    else if (found_id("g256"))
        {
        need_id ("gain");
        need_id ("with");
        el = tsc_get_el (float_typ, DEFAULT_TC);
        fp_write  = tsc_build_fp (DPS_WRT_G256, el);
        }
    else
        {
        if (found_id ("cal_src"))
            {
            if (found_id ("base"))
                opt = DC100_CALSRC_BASE;
            else if (found_id ("diff"))
                opt = DC100_CALSRC_DIFF;
            else/*chk = NO;*/
                opt = DC100_CALSRC;

            el = tsc_fill_int_el (ST_WORD, opt);
            
            if (found_id ("pos"))
                opt = DC100_CALSRC_POS;/*0;*/
            else if (found_id ("neg"))
                opt = DC100_CALSRC_NEG;/*1;*/
            else
                p_error (MISSING_TOK,
                         cur_lex_txt (get_tok ()), "'pos' or 'neg'");

            tsc_fill_and_append_int_el (&el, ST_WORD, opt);
            need_id ("voltages");
            /*if (chk)
             *   {
             *   need_id ("range");
             *   tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
             *   }
             */
            cmd = DPS_DC100_STOR_VCALS;
            }            
        else if (found_id("bit"))
            {
            need_id ("error");
            need_id ("cals");
            cmd = DPS_WRT_BIT_ERR;
            }
        else
            {
            cmd = DPS_DC100_WRITE_CALS;
            
            if (!found_id ("dif"))  
                chk = NO;
            
            if (found_id ("gain"))
                {
                if (chk)
                    opt = DC100_DIF_GAIN;
                else
                    opt = DC100_RNG_GAIN;
                }
            else if (found_id ("offset"))
                {
                if (chk)
                    opt = DC100_DIF_OFF;
                else
                    opt = DC100_RNG_OFF;
                }
            else
                p_error (MISSING_TOK,
                         cur_lex_txt (get_tok ()),
                               "'g256', 'dif', 'gain', 'offset', 'bit', or 'cal_src'");
        
            el = tsc_fill_int_el (ST_WORD, opt);

            need_id ("cals");
            need(K_FOR);

            if (opt & DC100_CALS_MSK)
                {
                need_id ("filter");
                tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
                if (opt & DC100_DIF_MSK)
                    {
                    need_id ("range");
                    tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
                    }
                }
            }
    
        need_id ("with");
        el_arr = tsc_fill_expr_el(get_expr (int_flt_array_typ, SCALAR + ANY_ARRAY));/*DEFAULT_TC));*/
        el_arr->flags = VD_DATA;
        tsc_fill_and_append_int_el (&el, ST_LWORD, num_elements (el_arr->expr->typ.dim));
        tsc_append_el (&el, el_arr);
        fp_write = tsc_build_fp (cmd, el);
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_write, fp_end);   
    }

/*-h- void dc100_read_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed 
 * 
 *  SYNTAX:
 *
 *                             
 *    read dc100 ltx_internal_use_only [gain]  cals for filter <w_expr> into <f_array>
 *                                    [offset] 
 *                                       or
 *                                     [dif]   cals for filter <w_expr> range <w_expr> into <f_array>
 *                                       or
 *                                  [bit error] cals into <f_array>
 *
 *                                    [cal_src] |[pos]| voltages into <f_array>
 *                                               [neg]
 * 
 *                                     [g256] gain into <f_expr>
 *
 *                                    [dp_dac] cals into <w_expr>
 */
void dc100_read_stmts (STMT    *s)
    {
    FP_LIST *fp_send  = (FP_LIST *)NULL;
    E_LIST  *el       = (E_LIST  *)NULL;
    LVAL    lv;
    WORD    opt, cmd, chk = YES;
    WORD    arr_data = NO;
    
    if (!found_id("ltx_internal_use_only"))
        p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
    else if (found_id("dp_dac"))
        {
        if (found_id("offset"))
            opt = 0;
        else if (found_id("reference"))
            opt = 1;
        el = tsc_fill_int_el (ST_WORD, opt);
        cmd = DPS_RD_DP_DAC;
        }
    else if (found_id("g256"))
        {
        need_id ("gain");
        cmd = DPS_RD_G256;
        }
    else if (found_id ("cal_src"))
        {
        arr_data = YES;
        if (found_id ("base"))
            opt = DC100_CALSRC_BASE;
        else if (found_id ("diff"))
            opt = DC100_CALSRC_DIFF;
        else/*chk = NO;*/
            opt = DC100_CALSRC;

        el = tsc_fill_int_el (ST_WORD, opt);
        
        if (found_id ("pos"))
            opt = DC100_CALSRC_POS;
        else if (found_id ("neg"))
            opt = DC100_CALSRC_NEG;
        else
            p_error (MISSING_TOK,
                     cur_lex_txt (get_tok ()), "'pos' or 'neg'");
        tsc_fill_and_append_int_el (&el, ST_WORD, opt);
        need_id ("voltages");
        /*if (chk)
         *  {
         *  need_id ("range");
         *  tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
         *  }
         */
        cmd = DPS_DC100_RTRV_VCALS;
        }    
    else
        {
        arr_data = YES;
        if (found_id("bit"))
            {
            cmd = DPS_RD_BIT_ERR;
            need_id ("error");
            need_id ("cals");
            }
        else
            {
            cmd = DPS_DC100_READ_CALS;
            if (!found_id ("dif"))
                chk = NO;

            if (found_id ("gain"))
                {
                if (chk)
                    opt = DC100_DIF_GAIN;
                else
                    opt = DC100_RNG_GAIN;
                }
            else if (found_id ("offset"))
                {
                if (chk)
                    opt = DC100_DIF_OFF;
                else
                    opt = DC100_RNG_OFF;
                }
            else
                p_error (MISSING_TOK,
                         cur_lex_txt (get_tok ()), "'dif', 'gain', 'offset', 'bit', or 'cal_src'");
            
        
            el = tsc_fill_int_el (ST_WORD, opt);
            need_id ("cals");
            need(K_FOR);
            need_id ("filter");
            tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
            if (opt & DC100_DIF_MSK)
                {
                need_id ("range");
                tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
                }        
            }/*jrm*/
        }

    fp_send = tsc_build_fp (cmd, el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_send, fp_end);
    need_id ("into");
    if (!arr_data)
        {
        get_lval (&flt_word_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        }
    else
        {
        get_lval (&int_flt_array_typ, &lv, SCALAR + ANY_ARRAY);/*DEFAULT_TC);*/
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
        }
    }

void dc100_wait_for_stmts (STMT    *s)
    {
    FP_LIST *fp_wait  = (FP_LIST *)NULL;

    fp_wait = tsc_build_fp (DPS_DC100_DBG, tsc_fill_int_el (ST_WORD, DC100_DBG_RESET));
    
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wait, fp_end);
    }
/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */

