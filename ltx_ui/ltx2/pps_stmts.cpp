/*******************************************************************************
 *  pps_stmts.c - Parser for LTX2 PPS test statements.
 *
 *      Copyright 1998, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  PPS_STMTS.C - Parser for LTX2 PPS test statements.
 *
 *      PRIVATE VOID    send_pm_clk_packet(pm_stmt, pm_el, opcode)
 *      EXPORT  VOID    pps_abort_stmts (s)
 *      EXPORT  VOID    pps_begin_stmts (s)
 *      EXPORT  VOID    pps_clear_stmts (s)
 *      EXPORT  VOID    pps_close_stmts (s)
 *      EXPORT  VOID    pps_conn_stmts (s, t)
 *      EXPORT  VOID    pps_dobsolisconn_stmts (s)
 *      EXPORT  VOID    pps_end_stmts (s)
 *      EXPORT  VOID    pps_gate_stmts (s)
 *      EXPORT  VOID    pps_load_stmts (s, t)
 *      EXPORT  VOID    pps_meas_stmts(s, t);
 *      EXPORT  VOID    pps_open_stmts (s)
 *      EXPORT  VOID    pps_read_stmts (s, t)
 *      EXPORT  VOID    pps_reset_stmts (s)
 *      EXPORT  VOID    pps_set_stmts (s)
 *      EXPORT  VOID    pps_start_stmts (s)
 *      EXPORT  VOID    pps_stop_stmts (s)
 *      EXPORT  VOID    pps_store_stmts (s)
 *      EXPORT  VOID    pps_write_stmts(s)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *
 *  98-02-11    rtp Created from ppvi_stmts.c and the design spec
 *
 *  NOTE:   as of 6/6/91:
 *          The currently approved PPS Syntax Document specifies those PPS statements
 *              which can have an "AT EVENT <wexpr>" clause attached. Driver support
 *              for TM events will not be implemented in Phase 1. The routines in this
 *              file contain a #ifdef'd out call to parse these event clauses in the
 *              appropriate places:
 *
 *              #ifdef PPS_PHASE_2
 *                  fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
 *              #endif
 *
 *              For Phase 2 implementation, just remove the ifdef/endif pairs
 *
 *******************************************************************************
 *******************************************************************************
 *                                                                              
 *SYN:USR: -- PPS USER SYNTAX SUMMARY                                           
 *SYN:USR: -- =======================                                           
 *SYN:USR:                                                                      
 *SYN:LTX: -- PPS LTX-ONLY SYNTAX SUMMARY                                       
 *SYN:LTX: -- ===========================                                       
 *SYN:LTX:                                                                      
 *                                                                              
 * IMPORTANT NOTE:  Please maintain the 'SYN:' prefix.  This lets us generate   
 *                  a syntax sheet from the makefile.                           
 *                                                                              
 *******************************************************************************
 *******************************************************************************
 */

#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/pps_opcodes.h"
#include "include/pps_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h"
#include "include/global_opcodes.h"
#include "include/pps_fcttab.h"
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
#include "include/pps.h"
#include "include/func_tab.h"
#include "include/decs.h"
#include "include/expr.h"

#ifdef PPS_PHASE_2
PRIVATE                     TSC_OPT pps_opt;
#endif

#define PPS_FLOAT_CALS_EVER_EXIST 1

#define CHANGE_TM_CPS_TO_TM_PPS    if ( fp_dev->opcode == TM_CPS ) { fp_dev->opcode = TM_PPS; \
                                      s->typ.write_ap.device = TM_PPS; \
                                      s->typ.use_hdwr.device = TM_PPS; }

#define NEED_SEQUENCE if (found_id("sequence")||found_id("sequencer")); else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'sequence'");

#define NEED_SEQUENCER if (found_id("sequence")||found_id("sequencer")); else p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'sequencer'");

PRIVATE     TEXT    txt_buf[MAX_ERR_SIZE];

/* -h-  PRIVATE BOOL parse_chan_or_pin () ............................
 *                                                                   :
 *      check for chan <word set or list> or pin <word or list>      :
 *                                                                   :
 *      if found then fill PF_LIST and return YES                    :
 *      else                           return NO                     :
 *                                                                   :
 *...................................................................:
 */

PRIVATE ePPS_PIN_CHAN parse_chan_or_pin(FP_LIST **fp_chan)
    {
    if (found_id("chan"))
        {
       *fp_chan = tsc_parse_ch_expr( set_list_word_typ,
                                     PPS_MAX_CHAN,

                                     PPS_CH_WORD,
                                     PPS_CH_SET,
                                     PPS_CH_CLIST,
                                     PPS_CH_VLIST );
        return(PPS_ON_CHAN);
        }
    else if (found_id("pin"))
        {
        if ( fp_dev->opcode == TM_CPS )
            {
           *fp_chan = tsc_parse_ch_expr( list_pin_typ,
                                         PPS_MAX_CHAN,

                                         PPS_CPS_PN_WORD,
                                         0,              /* NO SETS WITH PIN */
                                         PPS_CPS_PN_CLIST,
                                         PPS_CPS_PN_VLIST );
            return(PPS_ON_PIN);
            }
        else
            {
           *fp_chan = tsc_parse_ch_expr( list_pin_typ,
                                         PPS_MAX_CHAN,

                                         PPS_PN_WORD,
                                         0,              /* NO SETS WITH PIN */
                                         PPS_PN_CLIST,
                                         PPS_PN_VLIST );
            return(PPS_ON_PIN);
            }
        }
    else
        return(PPS_NO_CHAN_OR_PIN);
    }

/* -h-  PRIVATE BOOL parse_chan_or_pin () ............................
 *                                                                   :
 *      check for chan <word set or list> or pin <word or list>      :
 *                                                                   :
 *      if found then fill PF_LIST and return YES                    :
 *      else                           return NO                     :
 *                                                                   :
 *...................................................................:
 */

PRIVATE ePPS_PIN_CHAN parse_chan_or_pin_ngrp(FP_LIST **fp_chan)
    {
    if (found_id("chan"))
        {
       *fp_chan = tsc_parse_ch_expr( set_list_word_typ,
                                     PPS_MAX_CHAN,

                                     PPS_CH_WORD_NGRP,
                                     PPS_CH_SET_NGRP,
                                     PPS_CH_CLIST_NGRP,
                                     PPS_CH_VLIST_NGRP );
        return(PPS_ON_CHAN);
        }
    else if (found_id("pin"))
        {
        if ( fp_dev->opcode == TM_CPS )
            {
           *fp_chan = tsc_parse_ch_expr( list_pin_typ,
                                         PPS_MAX_CHAN,

                                         PPS_CPS_PN_WORD_NGRP,
                                         0,              /* NO SETS WITH PIN */
                                         PPS_CPS_PN_CLIST_NGRP,
                                         PPS_CPS_PN_VLIST_NGRP );
            return(PPS_ON_PIN);
            }
        else
            {
           *fp_chan = tsc_parse_ch_expr( list_pin_typ,
                                         PPS_MAX_CHAN,

                                         PPS_PN_WORD_NGRP,
                                         0,              /* NO SETS WITH PIN */
                                         PPS_PN_CLIST_NGRP,
                                         PPS_PN_VLIST_NGRP );
            return(PPS_ON_PIN);
            }
        }
    else
        return(PPS_NO_CHAN_OR_PIN);
    }

/* -h-  PRIVATE VOID send_pm_clk_packet(pm_stmt, pm_el, opcode, op_sys, tm_r, sys_r, src_r)..
 *                                                                                          :
 *      build, and send an action packet to the PACEMAKER to drive, or release              :
 *      the pm clk lines specified in a connect / disconnect statement                      :
 *                                                                                          :
 *..........................................................................................:
 */

PRIVATE VOID send_pm_clk_packet(STMT *pm_stmt, E_LIST *pm_el, LCOUNT opcode,
            LCOUNT op_sys, WORD tm_r, WORD sys_r, WORD src_r)
    {
    FP_LIST *pm_fp;

    pm_el->size = PM_MAX_BIDIR_LINES;

    /* 2nd, set up a STMT for the PM action packet */
    pm_stmt->cont                          = new_stmt();
    pm_stmt->cont->s_type                  = AP_WRITE;
    pm_stmt->cont->typ.write_ap.w_ap_flags = 0;
    pm_stmt->cont->typ.write_ap.device     = TM_PACEMAKER;

    tsc_fill_and_append_int_el(&pm_el, ST_WORD, BIDIR_RULE(tm_r, sys_r, src_r));
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, TM_PPS);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, op_sys);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL), pm_fp, fp_end);
    }

/* -h-  PRIVATE VOID parse_pm_data (el, el_pm) .................................
 *                                                                             :
 *          This routine parses a set or word expression, converting the word  :
 *              expression to a set if found                                   :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE VOID parse_pm_data(E_LIST **el, E_LIST **el_pm)
    {

    *el = tsc_get_el(set_word_typ, DEFAULT_TC);
    *el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));

    if ((*el)->expr->typ.base_typ == ST_SET)
        {
        (*el_pm)->expr = (*el)->expr;
        (*el_pm)->size = (*el)->size = PM_MAX_BIDIR_LINES;
        (*el_pm)->flags = (*el)->flags;
        }
    else if ((*el)->expr->typ.base_typ == ST_WORD)
        {
        (*el_pm)->expr = convert_int_to_set((*el)->expr);
        (*el_pm)->size = (*el)->size = PM_MAX_BIDIR_LINES;
        (*el)->expr    = (*el_pm)->expr;
        (*el)->flags   = (*el_pm)->flags;
        }
    else
        {
        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
            "word or set expression required");
        return;
        }
    }
/******/

/* -h-  PRIVATE ePPS_SENSE parse_sense () ......................................
 *                                                                             :
 *                                                                             :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE ePPS_SENSE parse_sense(void)
    {
    if (found_id("remote"))
        return(PPS_SENSE_REMOTE);
    else if (found(K_LOCAL))
        return(PPS_SENSE_LOCAL);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'local' or 'remote'");

    return(PPS_SENSE_ERROR);
    }

/* -h-  VOID pps_abort_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          abort pps sequence                                                 :
 *
 *                                                                             :
 *SYN:USR: abort pps sequence [ execution ]
 *SYN:USR:     
 *
 *.............................................................................:
 */
VOID pps_abort_stmts (STMT *s)
    {
    E_LIST  *el = NULL;
/* ... ABORT PPS SEQUENCE */
    NEED_SEQUENCE
		
	CHANGE_TM_CPS_TO_TM_PPS
	
	if (found_id("execution"))
		tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_ABORT_SEQUENCE_SOFT, el), fp_end);
	else if (!found(L_EOL))
		p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
			 "'execution' or 'end of line'");
	else
		tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_ABORT_SEQUENCE, el), fp_end);
    }

/* -h-  VOID pps_begin_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          begin pps sequence <wexpr>                                         :
 *                                                                             :
 *
 *SYN:USR: begin pps sequence |<wexpr>  |  
 *SYN:USR:                    |<strexpr>|  
 *
 *.............................................................................:
 */
VOID pps_begin_stmts (STMT *s)
    {
    E_LIST *el;
    E_LIST *seq_id;

/* ... BEGIN PPS SEQUENCE <wexpr> ... */
    NEED_SEQUENCE
    seq_id = tsc_get_el(word_str_typ, DEFAULT_TC);

    if ( seq_id->expr->typ.base_typ == ST_WORD )
        el = tsc_fill_int_el( ST_WORD, PPS_WORD_SEQ_LABEL);
    else if (seq_id->expr->e_type == L_SCON)
        el = tsc_fill_int_el( ST_WORD, PPS_TEXT_SEQ_LABEL);
    else
        {
        el = tsc_fill_int_el( ST_WORD, PPS_VD_TEXT_SEQ_LABEL);
        seq_id->flags = VD_DATA;
        }

#ifdef SEQ_USING
/* ... USING ... */
    if (found_id("using"))
        {
        /* ...STATE <wexpr> */
        if (found_id("state"))
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
        /* ... NO STATE */
        else if (found_id("no"))
            {
            need_id("state");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_NO_STATE);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'state' or 'no'");
        }
#endif
    tsc_append_el(&el, seq_id);

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_BEGIN_SEQUENCE, el), fp_end);
    }

/* -h-  VOID pps_clear_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          clear pps ---> sequencer                                           :
 *                                                                             :
 *SYN:USR: clear pps |indexed local variable memory|
 *SYN:USR:           |sequence <wexpr>             |
 *SYN:USR:           |sequence <strexpr>           |
 *SYN:USR:           |sequencer memory             |
 *
 *.............................................................................:
 */
VOID pps_clear_stmts (STMT *s)
    {
    WORD    op_code;
    E_LIST *el      = NULL;
    E_LIST *seq_id;

    if (found_id("indexed"))
        {
        op_code = PPS_CLEAR_SEQUENCE_N;
        need(K_LOCAL);
        need_id("variable");
        need_id("memory");                
        el = tsc_fill_int_el( ST_LWORD, 0);
        }                   
    else if (found_id("sequence"))
        {
        op_code = PPS_CLEAR_SEQUENCE_N;
        seq_id = tsc_get_el(word_str_typ, DEFAULT_TC);

        if ( seq_id->expr->typ.base_typ == ST_WORD )
            el = tsc_fill_int_el( ST_WORD, PPS_WORD_SEQ_LABEL);
        else if (seq_id->expr->e_type == L_SCON)
            el = tsc_fill_int_el( ST_WORD, PPS_TEXT_SEQ_LABEL);
        else
            {
            el = tsc_fill_int_el( ST_WORD, PPS_VD_TEXT_SEQ_LABEL);
            seq_id->flags = VD_DATA;
            }
        tsc_append_el(&el, seq_id);
        }                   
    else if (found_id("sequencer"))
        {
        need_id("memory");                
        op_code = PPS_CLEAR_SEQUENCER;
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'indexed', 'sequence', or 'sequencer'");
        }                             

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);
    }

/* -h-  VOID pps_close_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          close pps cbits <list_set_word_expr> [at event <wexpr>]            :
 *                                                                             :
 *SYN:USR: close pps cbits on |chan <listexpr>   |   
 *SYN:USR:                    |chan <setexpr>    | 
 *SYN:USR:                    |chan <wexpr>      | 
 *SYN:USR:                    |pin  <pinexpr>    | 
 *SYN:USR:                    |pin  <pinlistexpr>| 
 *SYN:USR:
 *.............................................................................:
 */
VOID pps_close_stmts (STMT *s)
    {
    FP_LIST        *fp;
    FP_LIST        *fp_cbits;
    FP_LIST        *fp_event = NULL;
   ePPS_PIN_CHAN    on_chan  = PPS_NO_CHAN_OR_PIN;

/* ... CLOSE PPS CBITS <l_s_or_word_expr> */

    need_id("cbits");
    need_id("on");
    if (!( on_chan = parse_chan_or_pin_ngrp ( &fp_cbits ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    fp = tsc_build_fp(PPS_CLOSE_CBITS, (E_LIST *)NULL);

/* ... [AT EVENT <wexpr>] */
#ifdef PPS_PHASE_2
    fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_cbits, fp, fp_event, fp_end);
    }

/* -h-  VOID pps_conn_stmts (s, t) ................................................................
 *                                                                                                :
 *      STMT        *s          - the statement that is parsed                                    :
 *      LEX_VAL     t           - token for device id (ws or wm)                                  :
 *                                                                                                :
 *      Options:                                                                                  :
 *                                                                                                :
 *      connect pps --> |-> |chan| <list_set_word_expr> hs | remote | ls | remote | ms            :
 *                      |   |pin |                         | local  |    | local  |               :
 *                      |-> seq_clk --\                                                           :
 *                      |              >--> to drive pm line <set_word_expr>                      :
 *                      \-> flag    --/                                                           :
 *                                                                                                :
 *SYN:USR: connect pps |chan <listexpr>   | |ls local     | |hs local     | |ms           | |remote    |             
 *SYN:USR:             |chan <setexpr>    | |ls remote    | |hs remote    |                
 *SYN:USR:             |chan <wexpr>      |                 
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |ls local     | |ms           | |remote       |                              
 *SYN:USR:             |chan <setexpr>    | |ls remote    |
 *SYN:USR:             |chan <wexpr>      |             
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |ls local     | |measure sense|                          
 *SYN:USR:             |chan <setexpr>    | |ls remote    | |hot switch   |
 *SYN:USR:             |chan <wexpr>      |                
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |hs local     | |ls local     | |ms           | |remote    | |hot switch|            
 *SYN:USR:             |chan <setexpr>    | |hs remote    | |ls remote    |                
 *SYN:USR:             |chan <wexpr>      |                 
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |hs local     | |ls local     | |measure sense|              
 *SYN:USR:             |chan <setexpr>    | |hs remote    | |ls remote    | |hot switch   |
 *SYN:USR:             |chan <wexpr>      |                 
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |hs local     | |ms           | |remote       | |hot switch|                 
 *SYN:USR:             |chan <setexpr>    | |hs remote    |
 *SYN:USR:             |chan <wexpr>      |             
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |hs local     | |measure sense|                          
 *SYN:USR:             |chan <setexpr>    | |hs remote    | |hot switch   |
 *SYN:USR:             |chan <wexpr>      |                
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |measure sense| |remote       | |[hot switch]|
 *SYN:USR:             |chan <setexpr>    |                                               
 *SYN:USR:             |chan <wexpr>      |                   
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |measure sense| |[hot switch]|
 *SYN:USR:             |chan <setexpr>    |                                                 
 *SYN:USR:             |chan <wexpr>      |                 
 *SYN:USR:             |pin  <pinexpr>    |                
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR:
 *SYN:USR: connect pps |chan <listexpr>   | |[hot switch]|                  
 *SYN:USR:             |chan <setexpr>    |                                
 *SYN:USR:             |chan <wexpr>      | 
 *SYN:USR:             |pin  <pinexpr>    | 
 *SYN:USR:             |pin  <pinlistexpr>| 
 *SYN:USR: 
 *SYN:USR: connect pps |chan <listexpr>   | 
 *SYN:USR:             |chan <setexpr>    | 
 *SYN:USR:             |chan <wexpr>      | 
 *SYN:USR:             |pin  <pinexpr>    | 
 *SYN:USR:             |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR: connect pps |seq_clk| to drive pm line |<setexpr>|
 *SYN:USR:             |flag   |                  |<wexpr>  |
 *SYN:USR: 
 *SYN:USR: 
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal calbus_hf to |open                    |
 *SYN:LTX:                                   |chan <setexpr>    |                  |lf + hret               |
 *SYN:LTX:                                   |chan <wexpr>      |                  |lf                      |
 *SYN:LTX:                                   |pin  <pinexpr>    |                  |lf , calbus_lf to hret  |
 *SYN:LTX:                                   |pin  <pinlistexpr>|                  |lf , calbus_lf to open  |
 *SYN:LTX:                                                                         |hret + lf               |
 *SYN:LTX:                                                                         |hret                    |
 *SYN:LTX:                                                                         |hret , calbus_lf to hret|
 *SYN:LTX:                                                                         |hret , calbus_lf to open|
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal calbus_lf to |open|
 *SYN:LTX:                                   |chan <setexpr>    |                  |hret|
 *SYN:LTX:                                   |chan <wexpr>      |     
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal hf_lf to |open  |
 *SYN:LTX:                                   |chan <setexpr>    |              |calbus|
 *SYN:LTX:                                   |chan <wexpr>      |              |remote|
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal hf to |open|
 *SYN:LTX:                                   |chan <setexpr>    |           |dvm |
 *SYN:LTX:                                   |chan <wexpr>      |     
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal lf to |open|
 *SYN:LTX:                                   |chan <setexpr>    |           |dvm |
 *SYN:LTX:                                   |chan <wexpr>      |           |gnd |
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal hs to |local             |
 *SYN:LTX:                                   |chan <setexpr>    |           |open              |
 *SYN:LTX:                                   |chan <wexpr>      |           |calbus hs to local|
 *SYN:LTX:                                   |pin  <pinexpr>    |           |calbus            |
 *SYN:LTX:                                   |pin  <pinlistexpr>|           |zero_a            | 
 *SYN:LTX:                                                                  |remote            |
 *SYN:LTX:                                                                  
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal ls to |local             |
 *SYN:LTX:                                   |chan <setexpr>    |           |calbus ls to local|
 *SYN:LTX:                                   |chan <wexpr>      |           |calbus            |
 *SYN:LTX:                                   |pin  <pinexpr>    |           |remote            |
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal ms to |open  |
 *SYN:LTX:                                   |chan <setexpr>    |           |calbus|
 *SYN:LTX:                                   |chan <wexpr>      |     
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal amm_lf to |dvm |
 *SYN:LTX:                                   |chan <setexpr>    |               |open|
 *SYN:LTX:                                   |chan <wexpr>      |     
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal amm_hs to |dvm |
 *SYN:LTX:                                   |chan <setexpr>    |               |open|
 *SYN:LTX:                                   |chan <wexpr>      |     
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal amm_ls to |dvm |
 *SYN:LTX:                                   |chan <setexpr>    |               |open|
 *SYN:LTX:                                   |chan <wexpr>      | 
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:         
 *SYN:LTX: connect pps ltx_internal_use_only |chan <listexpr>   | cal value to |positive reference|
 *SYN:LTX:                                   |chan <setexpr>    |              |negative reference|
 *SYN:LTX:                                   |chan <wexpr>      |              |dac               |
 *SYN:LTX:                                   |pin  <pinexpr>    | 
 *SYN:LTX:                                   |pin  <pinlistexpr>| 
 *SYN:LTX:     
 *SYN:LTX:     
 *
 *................................................................................................:
 */
VOID pps_conn_stmts (STMT*s, LEX_VAL )
    {
    E_LIST         *el_pm;
    TEXT           *err_msg;

    FP_LIST        *fp_chan     = NULL;
    E_LIST         *el          = NULL;
   ePPS_FIRST_SENSE first_sense;
   ePPS_SENSE       ls_val      = PPS_SENSE_ERROR;
   ePPS_SENSE       hs_val      = PPS_SENSE_ERROR;
   ePPS_SENSE       ms_val      = PPS_SENSE_ERROR;
   ePPS_PIN_CHAN    on_chan     = PPS_NO_CHAN_OR_PIN;
   ePPS_CAL_GROUP   cal_group;
    WORD            pps_cal_num;
    WORD            op_code     = 0;
    WORD            pm_sys      = 0;
    WORD            pps_cal     = 0;
    WORD            opt_cnt     = 0;
    WORD            i;
    WORD            mask;
    WORD            count;
    BOOL            hot_switch  = NO;

/* ... CHAN <l_s_or_w_expr> ...*/
    if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {
        if (found_id("hot"))
	    {
	    need_id("switch");
            tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)PPS_CONN_HOT_SW_STMT);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_CHAN, el), fp_end);
	    }
        else if ((found(L_EOL)                                 && (first_sense = PPS_NO_SENSE))
           || (found_id("ls")   && (ls_val = parse_sense())    && (first_sense = PPS_LOW_SENSE))
           || (found_id("hs")   && (hs_val = parse_sense())    && (first_sense = PPS_HIGH_SENSE))
           || (found(K_MEASURE) && (ms_val = PPS_SENSE_REMOTE) && (first_sense = PPS_MEASURE_SENSE))
           || (found_id("ms")   && (ms_val = PPS_SENSE_REMOTE) && (first_sense = PPS_MS_SENSE)) )
            {
            switch ( first_sense )
                {
                case PPS_LOW_SENSE:
                    if (found_id("hs") && (hs_val = parse_sense()))
                        {
                        if (found_id("ms"))
                            {
                            ms_val = PPS_SENSE_REMOTE;
                            if (found(K_LOCAL))
                                p_error (GENERIC, "Please use: 'disconnect ... ms'");
                            else if (found_id("remote"))
                                ;
                            }
                        else if (found(K_MEASURE))
                            {
                            need_id("sense");
                            ms_val = PPS_SENSE_REMOTE;
                            }
                        else if (found_id("hot"))
                            {
                            need_id("switch");
                            hot_switch = YES;
                            }
                        else if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'hot', 'ms', 'measure', or 'end of line'");
                        }
                    else if (found_id("ms"))
                        {
                        ms_val = PPS_SENSE_REMOTE;
                        if (found(K_LOCAL))
                            p_error (GENERIC, "Please: 'use disconnect ... ms'");
                        else if (found_id("remote"))
                            ;
                        }
                    else if (found(K_MEASURE))
                        {
                        need_id("sense");
                        ms_val = PPS_SENSE_REMOTE;
                        }
                    else if (found_id("hot"))
                        {
                        need_id("switch");
                        hot_switch = YES;
                        }
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hot', 'hs', 'ms', 'measure', or 'end of line'");
                    break;

                case PPS_HIGH_SENSE:
                    if (found_id("ls") && (ls_val = parse_sense()))
                        {
                        if (found_id("ms"))
                            {
                            ms_val = PPS_SENSE_REMOTE;
                            if (found(K_LOCAL))
                                p_error (GENERIC, "Please use: 'disconnect ... ms'");
                            else if (found_id("remote"))
                                {
	    		        if (found_id("hot"))
                                    {
                                    need_id("switch");
                                    hot_switch = YES;
                                    }
                                else if (!found(L_EOL))
                                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                        "'hot' or 'end of line'");
			        }
                            }
                        else if (found(K_MEASURE))
                            {
                            need_id("sense");
                            ms_val = PPS_SENSE_REMOTE;
                            }
                        else if (found_id("hot"))
                            {
                            need_id("switch");
                            hot_switch = YES;
                            }
                        else if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'hot', 'ms', 'measure', or 'end of line'");
                        }
                    else if (found_id("ms"))
                        {
                        ms_val = PPS_SENSE_REMOTE;
                        if (found(K_LOCAL))
                            p_error (GENERIC, "Please use: 'disconnect ... ms'");
                        else if (found_id("remote"))
                            {
			    if (found_id("hot"))
                                {
                                need_id("switch");
                                hot_switch = YES;
                                }
                            else if (!found(L_EOL))
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'hot' or 'end of line'");
			    }
                        }
                    else if (found(K_MEASURE))
                        {
                        need_id("sense");
                        ms_val = PPS_SENSE_REMOTE;
                        }
                    else if (found_id("hot"))
                        {
                        need_id("switch");
                        hot_switch = YES;
                        }
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hot', 'ls', 'ms', 'measure', or 'end of line'");
                    break;

                case PPS_MEASURE_SENSE:
                    need_id("sense");
                    if (found(K_LOCAL))
                        p_error (GENERIC, "Please use: 'disconnect ... ms'");
                    else if (found_id("remote"))
                        {
		        if (found_id("hot"))
                            {
                            need_id("switch");
                            hot_switch = YES;
                            }
                        else if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'hot' or 'end of line'");
		        }
                    else if (found_id("hot"))
                        {
                        need_id("switch");
                        hot_switch = YES;
                        }
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hot', 'remote', or 'end of line'");
                    break;

                case PPS_MS_SENSE:
                    if (found(K_LOCAL))
                        p_error (GENERIC, "Please use: 'disconnect ... ms'");
                    else if (found_id("remote"))
                        {
		        if (found_id("hot"))
                            {
                            need_id("switch");
                            hot_switch = YES;
                            }
                        else if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'hot' or 'end of line'");
			}
                    else if (found_id("hot"))
                        {
                        need_id("switch");
                        hot_switch = YES;
                        }
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hot', 'remote', or 'end of line'");
                    break;

                case PPS_NO_SENSE:
                    default:
                    break;
                }

            if (hot_switch)
                tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)PPS_CONN_HOT_SW_OPT_STMT);
            else
                tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)PPS_NON_CAL_STMT);

            tsc_fill_and_append_int_el(&el, ST_WORD, ls_val);
            tsc_fill_and_append_int_el(&el, ST_WORD, hs_val);
            tsc_fill_and_append_int_el(&el, ST_WORD, ms_val);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_CHAN, el), fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'hot', 'hs', 'ls', 'ms', 'measure', or 'end of line'");
        }

/* ...CONNECT PPS SEQ_CLK | FLAG TO DRIVE PM LINE <set_word_expr> */

    else if ( (found_id("seq_clk") && (op_code = PPS_CONN_SEQ_CLK))
        ||    (found_id("flag")    && (op_code = PPS_CONN_FLAG   )) )
        {
        need(K_TO);
        need_id("drive");
        need_id("pm");
        need_id("line");
        parse_pm_data(&el, &el_pm);
        if (op_code == PPS_CONN_SEQ_CLK)
            pm_sys = PPS_SEQ_CLK_SYS;
        else if (op_code == PPS_CONN_FLAG)
            pm_sys = PPS_FLAG_SYS;

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);

        send_pm_clk_packet(s, el_pm, PM_BIDIR_DRIVE, pm_sys,
            BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
        }
    else if (found_id("ltx_internal_use_only"))
        {
        if (!( on_chan = parse_chan_or_pin ( &fp_chan ) ))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'chan' or 'pin'");
        need_id("cal");
        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_CAL_STMT);

        if (found(O_QUESTION))
            p_error (GENERIC, "Cannot mix per channel and per module connections!");

        if (found_id("who"))
            p_error (GENERIC, "Dan, Dmitriy, Meegan, Phil, Ron, Rylan, and Virgil");

        pps_cal   = 0;
        opt_cnt   = 0;
        cal_group = CAL_GROUP_NONE;

        do  {
            if (((cal_group == CAL_GROUP_OTHER)  && (pps_cal == PPS_CAL_OPT_MASK))
             || ((cal_group == CAL_GROUP_CALBUS) && (pps_cal == PPS_CALBUS_OPT_MASK)))
                p_error (ALL_OPTIONS, "cal");

/* The per module connects ... */
            if ((cal_group != CAL_GROUP_OTHER) && (found_id ("calbus_hf")))
                {
                if (pps_cal & PPS_CALBUS_HF_OPT)
                    p_error (MULT_OPTION, "calbus_hf");

                pps_cal |= PPS_CALBUS_HF_OPT;
                cal_group = CAL_GROUP_CALBUS;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_HF_OPEN);
                else if (found_id ( "lf" ) )
                    {
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_HF_LF);
                    if ( found ( O_PLUS ) )
                        {
                        need_id ( "hret" );
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_HF_HRET);
                        }
                    else if ( found (L_EOL) )
                        ;
                    else if ( found ( O_COMMA ) )
                        back_tok ( O_COMMA );
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'+', ',', or 'end of line'");
                    }
                else if (found_id ( "hret" ) )
                    {
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_HF_HRET);
                    if ( found ( O_PLUS ) )
                        {
                        need_id ( "lf" );
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_HF_LF);
                        }
                    else if ( found (L_EOL) )
                        ;
                    else if ( found ( O_COMMA ) )
                        back_tok ( O_COMMA );
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'+', ',', or 'end of line'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'hret', 'lf', or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_OTHER) && (found_id ("calbus_lf")))
                {
                if (pps_cal & PPS_CALBUS_LF_OPT)
                    p_error (MULT_OPTION, "calbus_lf");

                pps_cal |= PPS_CALBUS_LF_OPT;
                cal_group = CAL_GROUP_CALBUS;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_LF_OPEN);
                else if (found_id ( "hret" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_CALBUS_LF_HRET);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'hret' or 'open'");
                opt_cnt++;
                }

/* The per channel connects ... */
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("hf_lf")))
                {
                if (pps_cal & PPS_CAL_HF_LF_OPT)
                    p_error (MULT_OPTION, "hf_lf");

                pps_cal |= PPS_CAL_HF_LF_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_LF_OPEN);
                else if (found_id ( "calbus" ) )
		  {
		    if ( found(K_AND) )
		      {
			need_id("dvm");
			tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_LF_CALBUS_DVM);
		      }
		    else
		      {
			tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_LF_CALBUS);
		      }
		  }
                else if (found_id ( "remote" ) )
		  {
		    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_LF_REMOTE);
		  }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'calbus' or 'open' or 'remote'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("hf")))
                {
                if (pps_cal & PPS_CAL_HF_OPT)
                    p_error (MULT_OPTION, "hf");

                pps_cal |= PPS_CAL_HF_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_OPEN);
                else if (found_id ( "dvm" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HF_DVM);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'dvm' or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("lf")))
                {
                if (pps_cal & PPS_CAL_LF_OPT)
                    p_error (MULT_OPTION, "lf");

                pps_cal |= PPS_CAL_LF_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LF_OPEN);
                else if (found_id ( "dvm" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LF_DVM);
                else if (found_id ( "gnd" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LF_GND);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "''dvm' or 'open' or 'gnd'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("hs")))
                {
                if (pps_cal & PPS_CAL_HS_OPT)
                    p_error (MULT_OPTION, "hs");

                pps_cal |= PPS_CAL_HS_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_LOCAL) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_LOCAL);
                else if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_OPEN);
                else if (found_id ( "calbus" ) )
                    {
                    if (found_id ( "hs" ) )
                        {
                        need(K_TO);
                        need(K_LOCAL);
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_CALBUS_LCL);
                        }
                    else if (found(O_QUESTION))
                        {
                        back_tok ( O_QUESTION );
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                 "'hs', ',', or 'end of line'");
                        }
                    else
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_CALBUS);
                    }
                else if (found_id ( "zero_a" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_ZERO_A);
                else if (found_id ( "remote" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_HS_REMOTE);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'local', 'calbus', 'open', or 'zero_a', or 'remote'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("ls")))
                {
                if (pps_cal & PPS_CAL_LS_OPT)
                    p_error (MULT_OPTION, "ls");

                pps_cal |= PPS_CAL_LS_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_LOCAL) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LS_LOCAL);
                else if (found_id ( "calbus" ) )
                    {
                    if (found_id ( "ls" ) )
                        {
                        need(K_TO);
                        need(K_LOCAL);
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LS_CALBUS_LCL);
                        }
                    else if (found(O_QUESTION))
                        {
                        back_tok ( O_QUESTION );
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                 "'ls', ',', or 'end of line'");
                        }
                    else
                        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LS_CALBUS);
                    }
                else if (found_id ( "remote" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_LS_REMOTE);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'calbus' or 'local' or 'remote'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("ms")))
                {
                if (pps_cal & PPS_CAL_MS_OPT)
                    p_error (MULT_OPTION, "ms");

                pps_cal |= PPS_CAL_MS_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_MS_OPEN);
                else if (found_id ( "calbus" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_MS_CALBUS);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'calbus' or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("amm_lf")))
                {
                if (pps_cal & PPS_CAL_AMM_LF_OPT)
                    p_error (MULT_OPTION, "amm_lf");

                pps_cal |= PPS_CAL_AMM_LF_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found_id ( "dvm" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_LF_DVM);
                else if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_LF_OPEN);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'dvm' or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("amm_hs")))
                {
                if (pps_cal & PPS_CAL_AMM_HS_OPT)
                    p_error (MULT_OPTION, "amm_hs");

                pps_cal |= PPS_CAL_AMM_HS_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found_id ( "dvm" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_HS_DVM);
                else if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_HS_OPEN);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'dvm' or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("amm_ls")))
                {
                if (pps_cal & PPS_CAL_AMM_LS_OPT)
                    p_error (MULT_OPTION, "amm_ls");

                pps_cal |= PPS_CAL_AMM_LS_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found_id ( "dvm" ) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_LS_DVM);
                else if (found (K_OPEN) )
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_AMM_LS_OPEN);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'dvm' or 'open'");
                opt_cnt++;
                }
            else if ((cal_group != CAL_GROUP_CALBUS) && (found_id ("value")))
                {
                if (pps_cal & PPS_CAL_VALUE_OPT)
                    p_error (MULT_OPTION, "value");

                pps_cal |= PPS_CAL_VALUE_OPT;
                cal_group = CAL_GROUP_OTHER;

                need(K_TO);
                if (found_id ("positive"))
                    {
                    need_id ("reference");
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_SRC_POS_REF);
                    }
                else if (found_id ("negative"))
                    {
                    need_id ("reference");
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_SRC_NEG_REF);
                    }
                else if (found_id ("dac"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, CAL_SRC_DAC);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'dac', 'negative', or 'positive'");
                opt_cnt++;
                }
            else
                {
                txt_buf[0]  = 0;
                err_msg     = txt_buf;
                count       = 0;

                if ( cal_group == CAL_GROUP_OTHER )
                    pps_cal_num = PPS_CAL_NUM;
                else if ( cal_group == CAL_GROUP_CALBUS )
                    pps_cal_num = PPS_CALBUS_NUM;
                else
                    pps_cal_num = (PPS_CALBUS_NUM + PPS_CAL_NUM);

                if ( cal_group == CAL_GROUP_OTHER )
                    mask = PPS_FIRST_CAL_BIT;
                else
                    mask = 1;

                for (i = 0; i < pps_cal_num; i++, mask <<= 1)
                    {
                    if ((pps_cal & mask) == 0)
                        {
                        switch (mask)
                            {

                            case PPS_CAL_HF_LF_OPT:
                                strcat (err_msg, "'hf_lf'");
                                count++;
                                break;

                            case PPS_CAL_HF_OPT:
                                strcat (err_msg, "'hf'");
                                count++;
                                break;

                            case PPS_CAL_LF_OPT:
                                strcat (err_msg, "'lf'");
                                count++;
                                break;

                            case PPS_CAL_HS_OPT:
                                strcat (err_msg, "'hs'");
                                count++;
                                break;

                            case PPS_CAL_LS_OPT:
                                strcat (err_msg, "'ls'");
                                count++;
                                break;

                            case PPS_CAL_MS_OPT:
                                strcat (err_msg, "'ms'");
                                count++;
                                break;

                            case PPS_CAL_AMM_HS_OPT:
                                strcat (err_msg, "'amm_hs'");
                                count++;
                                break;

                            case PPS_CAL_AMM_LF_OPT:
                                strcat (err_msg, "'amm_lf'");
                                count++;
                                break;

                            case PPS_CAL_AMM_LS_OPT:
                                strcat (err_msg, "'amm_ls'");
                                count++;
                                break;

                            case PPS_CALBUS_HF_OPT:
                                strcat (err_msg, "'calbus_hf'");
                                count++;
                                break;

                            case PPS_CALBUS_LF_OPT:
                                strcat (err_msg, "'calbus_lf'");
                                count++;
                                break;

                            case PPS_CAL_VALUE_OPT:
                                strcat (err_msg, "'value'");
                                count++;
                                break;
                           }

                        if (count == (pps_cal_num - opt_cnt))
                            i = pps_cal_num;
                        else if (count == (pps_cal_num - opt_cnt - 1))
                            strcat (err_msg, ", or ");
                        else
                            strcat (err_msg, ", ");
                        }
                    }

                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
                }

            } while (found (O_COMMA));

        if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "',' or 'end of line'");

        tsc_fill_and_append_int_el(&el, ST_WORD, CAL_END);

        CHANGE_TM_CPS_TO_TM_PPS tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_CHAN, el), fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'pmpc', 'pin', 'chan', 'seq_clk', 'ltx_internal_use_only', or 'flag'");
    }

/* -h-  VOID pps_disconn_stmts (s) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          disconnect pps --|-> |chan| <list_set_word_expr>                   :
 *                               |pin |                                        :
 *                           |-> seq_clk --\                                   :
 *                           |              >--> from pm line <set_word_expr>  :
 *                           \-> flag    --/                                   :
 *                                                                             :
 *SYN:USR:  disconnect pps |chan <listexpr>    [measure sense]|                            
 *SYN:USR:                 |chan <setexpr>     [measure sense]|                             	  
 *SYN:USR:                 |chan <wexpr>       [measure sense]|        
 *SYN:USR:                 |pin  <pinexpr>     [measure sense]|                            
 *SYN:USR:                 |pin  <pinlistexpr> [measure sense]|                            
 *SYN:USR:                 |seq_clk from pm line <setexpr>    |
 *SYN:USR:                 |seq_clk from pm line <wexpr>      |
 *SYN:USR:                 |flag    from pm line <setexpr>    |
 *SYN:USR:                 |flag    from pm line <wexpr>      |
 *SYN:USR: 
 *SYN:USR: 
 *
 *.............................................................................:
 */
EXPORT VOID pps_disconn_stmts (STMT *s)
    {

    FP_LIST        *fp_chan = NULL;
    E_LIST         *el      = NULL;
    E_LIST         *el_pm;
    WORD            op_code = 0;
    WORD            pm_sys  = 0;
   ePPS_PIN_CHAN    on_chan = PPS_NO_CHAN_OR_PIN;

/* ... DISCONNECT PPS CHAN <l_s_or_w_expr> ...*/
    if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {
        if (found(L_EOL))
            {
            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_DISCONN_CHAN, (E_LIST *)NULL), fp_end);
            }
        else if (found_id("ms"))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)PPS_DISCO_MS_STMT);
            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_CHAN, el), fp_end);
            }
        else if (found(K_MEASURE))
            {
            need_id("sense");
            tsc_fill_and_append_int_el(&el, ST_WORD, (WORD)PPS_DISCO_MS_STMT);
            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_CHAN, el), fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'ms', 'measure', or 'end of line'");
        }
    else if (( s->typ.write_ap.device == TM_CPS )
          && (!found(L_EOL)                     ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'end of line'");
    /* ...DISCONNECT PPS SEQ_CLK | FLAG FROM DRIVE PM LINE <set_word_expr> */

    else if ( (found_id("seq_clk") && (op_code = PPS_DISCONN_SEQ_CLK))
        ||    (found_id("flag")    && (op_code = PPS_DISCONN_FLAG   )) )
        {
        need_id("from");
        need_id("pm");
        need_id("line");
        parse_pm_data(&el, &el_pm);
        if (op_code == PPS_DISCONN_SEQ_CLK)
            pm_sys = PPS_SEQ_CLK_SYS;
        else if (op_code == PPS_DISCONN_FLAG)
            pm_sys = PPS_FLAG_SYS;

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);

        send_pm_clk_packet(s, el_pm, PM_BIDIR_RELEASE, pm_sys,
            BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'pmpc', 'chan', 'pin', 'seq_clk', 'ltx_internal_use_only', or 'flag'");

    }

/* -h-  VOID pps_end_stmts (s) .............................................
 *                                                                         :
 *      STMT        *s          - the statement that is parsed             :
 *                                                                         :
 *      Options:                                                           :
 *                                                                         :
 *          end pps sequence                                               :
 *                                                                         :
 *SYN:USR: end pps sequence
 *
 *.........................................................................:
 */
VOID pps_end_stmts (STMT *s)
    {
    E_LIST  *el = NULL;

/* ... END PPS SEQUENCE */
    NEED_SEQUENCE
    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_END_SEQUENCE, el), fp_end);
    }

/* -h-  VOID pps_gate_stmts (s) ..........................................................
 *                                                                                       :
 *      STMT        *s          - the statement that is parsed                           :
 *                                                                                       :
 *      Options:                                                                         :
 *                                                                                       :
 *          gate pps --->|chan|<list_set_or_word_expr> | on      |                       :
 *                       |pin |                        | off loz |                       :
 *                                                     | off hiz |                       :
 *                          ... [at event <wexpr>]                                       :
 *                                                                                       :
 *SYN:USR: gate pps |chan <listexpr>   | |on     |
 *SYN:USR:          |chan <setexpr>    | |off loz|
 *SYN:USR:          |chan <wexpr>      | |off hiz|
 *SYN:USR:          |pin  <pinexpr>    | 
 *SYN:USR:          |pin  <pinlistexpr>| 
 *SYN:USR: 
 *
 *.......................................................................................:
 */
VOID pps_gate_stmts (STMT *s)
    {
    FP_LIST          *fp_chan  = NULL;
    FP_LIST          *fp_event = NULL;
    E_LIST           *el;
   ePPS_AMP_GATE_TOK  operand;
   ePPS_PIN_CHAN      on_chan  = PPS_NO_CHAN_OR_PIN;

/* ... GATE PPS PIN | CHAN <l_s_or_w_expr> ... */
    if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {
    /* ... ON | OFF ... */
        if (found_id("on"))
            operand = PPS_GATE_ON_T;
        else if (found_id("off"))
            {
            if (found_id("hiz"))
                operand = PPS_GATE_OFF_HIZ_T;
            else if (found_id("loz"))
                operand = PPS_GATE_OFF_LOZ_T;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'hiz' or 'loz'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'on' or 'off'");

        el = tsc_fill_int_el( ST_WORD, operand);

        /* ... [ AT EVENT <wexpr> ] */
#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_GATE_CHAN, el), fp_event, fp_end);
        }   /* end of if (found(PIN | CHAN)) */
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'pin' or 'chan'");
    }

/* -h-  VOID pps_load_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          load pps ---> [nominal] cal factors                                :
 *                    |-> state on chan <list_set_word_expr> [at event <wexpr>]:
 *                    \-> processor memory for <lexpr> points [hold] at        :
 *                          ...<lexpr> with <array>                            :
 *                                                                             :
 *SYN:USR: load pps state <wexpr> [|on chan <listexpr>   |]  
 *SYN:USR:                         |on chan <setexpr>    |
 *SYN:USR:                         |on chan <wexpr>      |
 *SYN:USR:                         |on pin  <pinexpr>    |
 *SYN:USR:                         |on pin  <pinlistexpr>|
 *SYN:USR:     
 *SYN:USR:     
 *SYN:LTX:  load pps ltx_internal_use_only chan |<listexpr>| ...
 *SYN:LTX:                                      |<setexpr> |     
 *SYN:LTX:                                      |<wexpr>   |     
 *SYN:LTX:                                                                     
 *SYN:LTX:   
 *SYN:LTX:    ... |nominal                    pmpc snum cal factors into driver                      | 
 *SYN:LTX:        |nominal                    pmpc cal      factors into driver                      |                      
 *SYN:LTX:        |nominal                    head amp cal  factors into driver                      |                      
 *SYN:LTX:        |nominal                    head dvm cal  factors into driver                      |                      
 *SYN:LTX:        |eeprom                     pmpc snum cal factors into driver  errors into <setvar>|  
 *SYN:LTX:        |eeprom                     pmpc cal      factors into driver  errors into <setvar>|            
 *SYN:LTX:        |eeprom                     head amp cal  factors into driver  errors into <setvar>|  
 *SYN:LTX:        |eeprom                     head dvm cal  factors into driver  errors into <setvar>|    
 *SYN:LTX:        |quiescent current settings                       into driver  errors into <setvar>|       
 *SYN:LTX:     
 *SYN:LTX:     
 *SYN:OBSOLETE: load pps processor memory for <lexpr> points [hold] at ...
 *SYN:OBSOLETE: 
 *SYN:OBSOLETE:                 ... <lexpr> with <larray> 
 *SYN:OBSOLETE:
 *
 *.............................................................................:
 */
VOID pps_load_stmts (STMT *s, LEX_VAL )
    {
    FP_LIST           *fp_chan      = NULL;
    FP_LIST           *fp_event     = NULL;
    E_LIST            *el           = NULL;
    WORD               op_code      = 0;
   ePPS_CAL_HEAD_RAIL cal_head_rail = (ePPS_CAL_HEAD_RAIL)0;
   eCAL_NOM_ACT       cals_nominal;
   ePPS_PIN_CHAN      on_chan      = PPS_ON_ALL_CHAN;
    LVAL              lv;

/* ... LOAD PPS STATE <wexpr> [ON CHAN <l_s_w_expr>] [AT EVENT <wexpr>] */
    if (found_id("state"))
        {
        el = tsc_get_el(word_typ, DEFAULT_TC);
        if (found_id("on"))
            {
            if (!(on_chan = parse_chan_or_pin ( &fp_chan )))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan' or 'pin'");
            }
        /* append on_chan expression to ELIST */
        tsc_fill_and_append_int_el(&el, ST_WORD, on_chan);
#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(TM_RESTORE_STATE, el), fp_event, fp_end);
        }

/* ... LOAD PPS [NOMINAL] CAL FACTORS */
    else if (found_id("ltx_internal_use_only"))
        {
        need_id("chan");
        fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);

        if (found_id("nominal"))
            cals_nominal = PPS_NOMINAL_CALS;
        else if (found_id("eeprom"))
            cals_nominal = PPS_ACTUAL_CALS;
	else if (found_id("quiescent"))
	  {
	    need_id("current");
	    need_id("settings");
	    cals_nominal = PPS_ACTUAL_CALS;
	    cal_head_rail = PPS_QUIESCENT_SETTINGS;
	  }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nominal', 'eeprom' or 'quiescent'");

	if ( cal_head_rail != PPS_QUIESCENT_SETTINGS )
	  {
	    if (found_id("pmpc"))
	      {
		if (found_id("snum"))
		  {
		    cal_head_rail = PPS_PMPC_SNUM_CALS;
		    need_id("cal");
		  }
		else if (found_id("cal"))
		  cal_head_rail = PPS_PMPC_CALS;
		else
		  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal' or 'snum'");
	      }
	    else if (found_id("head"))
	      {
		if (found_id("amp"))
		  cal_head_rail = PPS_HEAD_AMP_CALS;
		else if (found_id("dvm"))
		  cal_head_rail = PPS_HEAD_DVM_CALS;
		else
		  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'amp' or 'dvm'");
		need_id("cal");
	      }
	    else if (found_id("cal"))
	      cal_head_rail = PPS_ALL_CALS;
	    else
	      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal' or 'nominal'");

	    need_id("factors");
	  }
        need_id("into");
        need_id("driver");
        tsc_fill_and_append_int_el(&el, ST_WORD, cals_nominal);
        tsc_fill_and_append_int_el(&el, ST_WORD, cal_head_rail);
        if ( cals_nominal == PPS_ACTUAL_CALS )
            {
            need_id("errors");
            need_id("into");
            get_lval (&set_typ, &lv,  DEFAULT_TC);
            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_and_append_read_ap(s, RD_SET, &lv);
            }

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_LOAD_CALS, el), fp_end);
        }
/* ... LOAD PPS PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
 *          W_ADR/L_ADR/F_ADR WITH <ARRAY>
 */
    else if (tsc_form_load_proc_mem(s))
        return;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'state', 'processor', or 'ltx_internal_use_only'");

    }

/* -h-  VOID pps_meas_stmts (s) .................................................
 *                                                                              :
 *      STMT        *s          - the statement that is parsed                  :
 *                                                                              :
 *      Options:                                                                :
 *                                                                              :
 *          measure pps |v   | on|chan|<list_set_word_expr> [|average <wexpr>|] :
 *                      |i   |   |pin |                      |indexed        |  :
 *                      |v_i |                                                  :
 *                                                                              :
 *              .... into |<word_array_expr>                     |              :
 *                        |<float_array_expr>                    |              :
 *                        | local <wexpr>   [delayed by <fexpr>] |              :
 *              ... [at event <wexpr>]                                          :
 *                                                                              :
 *SYN:USR:   measure pps |v   | on  |chan <listexpr>   |  ...  
 *SYN:USR:               |i   |     |chan <setexpr>    |       
 *SYN:USR:               |v_i |     |chan <wexpr>      |             
 *SYN:USR:               |ms  |     |pin  <pinexpr>    |                                                 
 *SYN:USR:               |ms_i|     |pin  <pinlistexpr>|                                                 
 *SYN:USR:                                                                    
 *SYN:USR:          ... |average <wexpr> into <farray> sampled every <fexpr>| 
 *SYN:USR:              |indexed for <wexpr> points  sampled every <fexpr>  |               
 *SYN:USR:              |indexed into indexed local variable                |                         
 *SYN:USR:              |into <farray>                                      |                            
 *SYN:USR:                                                                  
 *SYN:USR:                                   
 *SYN:LTX: measure pps ltx_internal_use_only |v  | on chan |<listexpr>| ...        
 *SYN:LTX:                                   |i  |         |<setexpr> |                
 *SYN:LTX:                                                 |<wexpr>   |                      
 *SYN:LTX:                                                                       
 *SYN:LTX:  ... |average <wexpr> into <shortarray> delayed by <fexpr>   |            
 *SYN:LTX:      |average <wexpr> into <shortarray> sampled every <fexpr>|              
 *SYN:LTX:      |into <shortarray>                                      |       
 *SYN:LTX:     
 *SYN:LTX:     
 *SYN:LTX:     
 *SYN:LTX:     
 *
 *..............................................................................:
 */
VOID pps_meas_stmts (STMT *s)
    {
    E_LIST      *el         = NULL;
    E_LIST      *el_delay   = NULL;
    FP_LIST     *fp_chan;
    FP_LIST     *fp_delay   = NULL;
    FP_LIST     *fp_event   = NULL;
    LVAL         lv;         

   ePPS_PIN_CHAN on_chan    = PPS_NO_CHAN_OR_PIN;
    WORD         meas_mode  = 0;
    WORD         meas_type  = PPS_SINGLE_MEAS;
    BOOL         meas_local = NO;
    WORD         meas_flags = 0;
    LWORD        number_dims= 1;
    E_LIST      *max_val    = NULL;

    lv.typ.dim = NULL;

/* ... MEAS PPS ltx_internal_use_only V | I on chan wsl [max <fexpr>] into <short_var> .... */
    if (found_id("ltx_internal_use_only"))
        {
        if (   (found_id("v") && (meas_mode = PPS_MEASURE_VOLTS ))
            || (found_id("i") && (meas_mode = PPS_MEASURE_AMPS )) )
            {
        /* ... ON CHAN <list_set_word_expr> ... */
            meas_mode |= PPS_WORD_VAL;
            need_id("on");
            need_id("chan");
            fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);

            if (found_id("average"))
                {
                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                need_id("into");

                get_lval(&short_array_typ, &lv, SCALAR);

                tsc_fill_and_append_int_el(&el, ST_LWORD, meas_mode | PPS_MEASURE_AVERAGE);
                if (found_id("delayed"))
                    need(K_BY);
                else if (found_id("sampled"))
                    need_id("every");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'sampled'");
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                }
            else if (found_id("into"))
                {
                tsc_fill_and_append_int_el(&el, ST_WORD, 1);

                get_lval(&short_array_typ, &lv, SCALAR);

                tsc_fill_and_append_int_el(&el, ST_LWORD, meas_mode);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'average' or 'into'");

            CHANGE_TM_CPS_TO_TM_PPS

            tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_MEAS_CHAN_ADC, el), fp_end);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'i' or 'v'");
            }
       }
    else if ( (found_id("i")    && (meas_mode = PPS_MEASURE_AMPS ))
           || (found_id("v")    && (meas_mode = PPS_MEASURE_VOLTS ))
           || (found_id("v_i")  && (meas_mode = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS ))
           || (found_id("ms")   && (meas_mode = PPS_MEASURE_VOLTS | PPS_MEASURE_MS ))
           || (found_id("ms_i") && (meas_mode = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS | PPS_MEASURE_MS )) )
        {
    /* ... ON CHAN <list_set_word_expr> ... */
        need_id("on");
        if (!(on_chan = parse_chan_or_pin ( &fp_chan )))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'chan' or 'pin'");
	
   /* ...[AVERAGE <wexpr> ] or [INDEXED] ... */
        if (found_id("indexed") && (meas_type = PPS_MEASURE_INDEXED))
            {
            if (found(K_FOR) && (meas_type = PPS_MEASURE_INDEXED_FOR))
                {
                el = tsc_fill_int_el(ST_WORD, meas_type);
                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                need_id("points");
                }
            else if (found_id("into"))
                {
                need_id("indexed");
                need(K_LOCAL);
                need_id("variable");
                el = tsc_fill_int_el(ST_WORD, meas_type);
                }
            else if (found(L_EOL))
                el = tsc_fill_int_el(ST_WORD, meas_type);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'into indexed local variable', 'for', or 'end of line'");
            }
        else if (found_id("average") && (meas_type = PPS_MEASURE_AVERAGE))
            {
            el = tsc_fill_int_el(ST_WORD, meas_type);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            need_id("into");
            }
	else if (found_id("into"))
	    el = tsc_fill_int_el(ST_WORD, 0);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
		     "'average', 'indexed', or 'into'");
	
    /* INTO <flt_word_array_expr> | LOCAL <wexpr> ... */

        /* INDEXED MEAS already used indexed local variable */
        if (meas_type & (PPS_MEASURE_INDEXED | PPS_MEASURE_INDEXED_FOR))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, meas_mode | PPS_MEASURE_INTO_LCL);
            tsc_fill_and_append_int_el(&el, ST_WORD, 0);/* lvar 0 is indexed */
            }
        else if (found(O_QUESTION))
            {
            back_tok ( O_QUESTION );
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'local' or a float type variable");
            }
        else if (found(K_LOCAL))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, meas_mode | PPS_MEASURE_INTO_LCL);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            }
        else
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, meas_mode);
            get_lval(&flt_array_typ, &lv, ANY_ARRAY | SCALAR);

            CHANGE_TM_CPS_TO_TM_PPS

            if ( on_chan == PPS_ON_PIN )
                tsc_build_and_append_read_ap(s, NEW_RD_SPARSE_ARRAY, &lv);
            else
                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);
            }
	
	if (meas_type & (PPS_MEASURE_AVERAGE | PPS_MEASURE_INDEXED_FOR | PPS_MEASURE_IDDQ))
        /* ... [DELAYED BY <fexpr>] ... */
            {
            if (found_id("delayed"))
                need(K_BY);
            else if (found_id("sampled"))
                need_id("every");
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'sampled'");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
            }
#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
        CHANGE_TM_CPS_TO_TM_PPS

        if (lv.typ.dim)
            {
            /* Multi-dimensioned array or not... */
            if (lv.typ.dim->next)
                {                
                /* Prevent 'division by zero' error... */
                number_dims = ( lv.typ.dim->hi ) ? (num_elements (lv.typ.dim) / lv.typ.dim->hi) : 1;
                }
             else
                number_dims = lv.typ.dim->hi;
            }

        tsc_fill_and_append_int_el(&el, ST_LWORD, number_dims);

        /* For backwards compatibly with old .vti files & enVision, PPS_MEAS_CHAN_X function
           packet has to be supported by the PPS driver, hence PPS_MEAS_CHAN_X2 (enhanced)...
         */
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_MEAS_CHAN_X2, el), fp_event, fp_end);
        }   /* end of found_id(v, i, v_i) */
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'v', 'i', 'v_i', 'ms', 'ms_i', or 'ltx_internal_use_only'");
    }

/* -h-  VOID pps_open_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          open pps cbits <list_set_word_expr> [at event <wexpr>]             :
 *                                                                             :
 *SYN:USR: open pps cbits on |chan <listexpr>   |   
 *SYN:USR:                   |chan <setexpr>    | 
 *SYN:USR:                   |chan <wexpr>      | 
 *SYN:USR:                   |pin  <pinexpr>    | 
 *SYN:USR:                   |pin  <pinlistexpr>| 
 *SYN:USR: 
 *
 *.............................................................................:
 */
VOID pps_open_stmts (STMT *s)
    {
    FP_LIST *fp;
    FP_LIST *fp_cbits;
    FP_LIST *fp_event = NULL;
   ePPS_PIN_CHAN    on_chan = PPS_NO_CHAN_OR_PIN;

/* ... OPEN PPS CBITS <l_s_or_word_expr> [AT EVENT <wexpr>] */

    need_id("cbits");
    need_id("on");
    if (!( on_chan = parse_chan_or_pin_ngrp ( &fp_cbits ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    fp = tsc_build_fp(PPS_OPEN_CBITS, (E_LIST *)NULL);

#ifdef PPS_PHASE_2
    fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_cbits, fp, fp_event, fp_end);
    }

/* -h-  VOID pps_read_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          read pps ---> <word_lword_flt_expr> into <adr_expr>                :
 *                    |                                                        :
 *                    |-> channel set into <set_expr>                          :
 *                    |                                                        :
 *                    |-> alarms into <set_expr>                               :
 *                    |                                                        :
 *                    |->|chan|<list_set_word_expr> [from local <wexpr>] ...   :
 *                    |  |pin | ... into |<flt_array_expr>| [at event <wexpr>] :
 *                    |                                                        :
 *                    |-> used   ---\                                          :
 *                    |              > sequencer memory into <lword_expr>      :
 *                    |-> unused ---/                                          :
 *                    |                                                        :
 *                    |-> cal factor <wexpr> into <wrd_dble_expr>              :
 *                    |                                                        :
 *                    \-> processor memory for <lword_expr> points [hold] ...  :
 *                          ... at <adr_expr> with <array>                     :
 *                                                                             :
 *SYN:USR: read pps alarms into <larray> count into <lvar> 
 *SYN:USR: 
 *SYN:USR: read pps sequencer flag into <boolvar>
 *SYN:USR: 
 *SYN:USR: read pps triggered measure |i   | |chan <listexpr>   | [indexed] ...
 *SYN:USR:                            |v   | |chan <setexpr>    |
 *SYN:USR:                            |v_i | |chan <wexpr>      |
 *SYN:USR:                            |ms  | |pin  <pinexpr>    | 
 *SYN:USR:                            |ms_i| |pin  <pinlistexpr>| 
 *SYN:USR: 
 *SYN:USR:                       ... into <farray> timeout <fexpr> [into <boolvar>]
 *SYN:USR: 
 *SYN:USR: read pps chan |<listexpr>| from local |i   | <wexpr> into <farray>  
 *SYN:USR:               |<setexpr> |            |v   |                        
 *SYN:USR:               |<wexpr>   |            |v_i |                        
 *SYN:USR:                                       |ms  |                        
 *SYN:USR:                                       |ms_i|                              
 *SYN:USR: 
 *SYN:USR: read pps chan |<listexpr>| from indexed local |i   | variable into <farray>  
 *SYN:USR:               |<setexpr> |                    |v   |                        
 *SYN:USR:               |<wexpr>   |                    |v_i |                        
 *SYN:USR:                                               |ms  |                        
 *SYN:USR:                                               |ms_i|                        
 *SYN:USR: 
 *SYN:USR: read pps chan |<listexpr>| |min    | charge into <farray>
 *SYN:USR:               |<setexpr> | |minimum|
 *SYN:USR:               |<wexpr>   | 
 *SYN:USR: 
 *SYN:USR: read pps chan |<listexpr>| voltage into <farray>
 *SYN:USR:               |<setexpr> | 
 *SYN:USR:               |<wexpr>   | 
 *SYN:USR: 
 *SYN:USR: read pps |used  | sequencer memory into <lvar>
 *SYN:USR:          |unused|
 *SYN:USR: 
 *SYN:USR: 
 *SYN:LTX: read pps ltx_internal_use_only driver build info into <strvar>     
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only pin <wexpr> list into <listvar>
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only channel set into <setvar>     
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only fpga |reg     | <lexpr> into <lvar>
 *SYN:LTX:                                     |register|
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only |sequence | memory offset <lexpr> into <larray>    
 *SYN:LTX:                                |sequencer|
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only trigger memory offset <lexpr> into <larray>     
 *SYN:LTX:      
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| temperature from |pmpc    | into <farray>
 *SYN:LTX:                                     |<setexpr> |                  |head amp|
 *SYN:LTX:                                     |<wexpr>   |           
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| measure |v| cal factors into <farray>   
 *SYN:LTX:                                     |<setexpr> |         |i| 
 *SYN:LTX:                                     |<wexpr>   |
 *SYN:LTX:      
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| |reg     | <wexpr> into |<shortarray>|
 *SYN:LTX:                                     |<setexpr> | |register|              |<warray>    |
 *SYN:LTX:                                     |<wexpr>   | 
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| nominal |pmpc snum cal factors into <warray>|      
 *SYN:LTX:                                     |<setexpr> |         |pmpc      cal factors into <farray>|
 *SYN:LTX:                                     |<wexpr>   |         |pmpc      cal factors into <warray>|
 *SYN:LTX:                                                          |head dvm  cal factors into <farray>|
 *SYN:LTX:                                                          |head amp  cal factors into <farray>|
 *SYN:LTX:                                                          |head amp  cal factors into <warray>|
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| pmpc |snum cal      factors into <warray>|
 *SYN:LTX:                                     |<setexpr> |      |     cal      factors into <farray>|
 *SYN:LTX:                                     |<wexpr>   |      |     cal      factors into <warray>|
 *SYN:LTX:                                                       |id eeprom raw         into <warray>|
 *SYN:LTX:     
 *SYN:LTX: read pps ltx_internal_use_only chan |<listexpr>| head |dvm cal factors into <farray>|   
 *SYN:LTX:                                     |<setexpr> |      |amp cal factors into <farray>|
 *SYN:LTX:                                     |<wexpr>   |      |amp cal factors into <warray>|
 *SYN:LTX:
 *SYN:LTX: -- Remove comment below once "Invalid array size: Quiescent Settings
 *SYN:LTX: -- require size of 16" error corrected
 *SYN:LTX: -- read pps ltx_internal_use_only chan |<listexpr>| quiescent current settings into |<farray>|     
 *SYN:LTX: --                                     |<setexpr> |                                 |<warray>|
 *SYN:LTX: --                                     |<wexpr>   | 
 *SYN:LTX:          
 *
 *.............................................................................:
 */
VOID pps_read_stmts (STMT *s, LEX_VAL)
    {
    E_LIST  *el            = NULL;
    E_LIST  *el_size       = NULL;
    E_LIST  *timeout_value = NULL;
    FP_LIST *fp_chan       = NULL;
    FP_LIST *fp_event      = NULL;
    LVAL     lv;
    LVAL     bool_lv;

   ePPS_PIN_CHAN   on_chan        = PPS_NO_CHAN_OR_PIN;
    WORD           cal_factor_src = PPS_ACTUAL_CALS; /* eCAL_NOM_ACT */
    WORD           op_code        = 0;
    WORD           operand        = 0;
    LWORD          number_dims    = 1;

    lv.typ.dim = NULL;

/* ... READ PPS ?*_ADR <lwexpr> INTO <?*expr>... */
    if (tsc_form_read_adr(s))
        return;

/* ... READ PPS ALARMS INTO <set_expr> [AT EVENT <wexpr>] */
   if (found_id("alarms"))
        {
        need_id("into");
        get_lval(&long_array_typ, &lv, DEFAULT_TC);

        CHANGE_TM_CPS_TO_TM_PPS

        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);

	need_id("count");
	need_id("into");
	get_lval(&lword_typ, &lv, DEFAULT_TC);
	tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
//tsc_build_and_append_read_ap(s, (on_chan == PPS_ON_CHAN ? RD_PACKED_ARRAY : RD_PACKED_ARRAY), &lv);
/***************************************
        get_lval(&set_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SET, &lv);
****************************************/

#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_ALARMS, el), fp_event, fp_end);
        }   /* end of "alarm" */

/* ... READ PPS sequencer flag into <bool> */
    else if (found_id("sequencer"))
        {
        need_id("flag");
        need_id("into");
        get_lval(&bool_typ, &bool_lv, DEFAULT_TC);

        CHANGE_TM_CPS_TO_TM_PPS

        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &bool_lv);

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_SEQ_FLAG, NULL), fp_end);
        }

/* ... READ PPS triggered measure chan <wsl> from [indexed] local | v | into <f_var> timeout <f_expr> [ into <b_var> ]
   ... READ PPS triggered measure / v / on chan <wsl> [indexed] into <f_var> timeout <f_expr> [ into <b_var> ] */

    else if (found_id("triggered"))
        {
        need(K_MEASURE);
        if ( (found_id("i")    && (operand |= PPS_MEASURE_AMPS ))
          || (found_id("v")    && (operand |= PPS_MEASURE_VOLTS ))
          || (found_id("v_i")  && (operand |= (PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS )))
          || (found_id("ms")   && (operand |= (PPS_MEASURE_VOLTS | PPS_MEASURE_MS )))
          || (found_id("ms_i") && (operand |= (PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS | PPS_MEASURE_MS ))) )
            ;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'v', 'i', 'v_i', 'ms', or 'ms_i'");

        if (!( on_chan = parse_chan_or_pin ( &fp_chan ) ))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'chan' or 'pin'");

        if (found_id("indexed"))
            {
            need_id("into");
            operand |= PPS_MEASURE_INDEXED;
            }
        else if (!(found_id("into")))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'indexed' or 'into'");

        get_lval(&std_flt_array_typ, &lv, SCALAR | ANY_ARRAY);

        CHANGE_TM_CPS_TO_TM_PPS

        need_id("timeout");
        timeout_value = tsc_get_el(float_typ, DEFAULT_TC);

        if (found_id("into"))
            {
            get_lval(&bool_typ, &bool_lv, DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &bool_lv);
            }
        else if (found(L_EOL))
            operand |= PPS_WAIT_NO_INTO_BOOL;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'into' or 'end of line'");

        if ( on_chan == PPS_ON_PIN )
            tsc_build_and_append_read_ap(s, NEW_RD_SPARSE_ARRAY, &lv);
        else
            tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);

        tsc_fill_and_append_int_el(&el, ST_WORD, operand);
        tsc_append_el(&el, timeout_value);

        if (lv.typ.dim)
            {
            /* Multi-dimensioned array or not... */
            if (lv.typ.dim->next)
                /* Prevent 'division by zero' error... */
                number_dims = ( lv.typ.dim->hi ) ? (num_elements (lv.typ.dim) / lv.typ.dim->hi) : 1;
            else
                number_dims = lv.typ.dim->hi;
            }

        /* For backwards compatibly with old .vti files & enVision, PPS_READ_TRIG_MEAS_CHAN_X function
           packet has to be supported by the PPS driver, hence PPS_READ_TRIG_MEAS_CHAN_X2 (enhanced)...
         */
        tsc_fill_and_append_int_el(&el, ST_LWORD, number_dims);

        tsc_build_write_ap(s, (E_LIST *)NULL,
			   fp_dev,
                           tsc_build_fp(PPS_READ_TRIG_MEAS_CHAN_X2, el),
			   fp_chan,
			   fp_end);
        }

/* ... READ PPS CHAN <l_s_w_expr> FROM LOCAL <wexpr> [AT EVENT <wexpr>] */
    else if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {

        if ( found_id ( "voltage" ) || found_id ( "voltages" ) 
             || found_id ( "current" ) || found_id ( "currents" ) )
            {
            need_id("into");
            get_lval(&flt_array_typ, &lv, SCALAR | ANY_ARRAY);

            CHANGE_TM_CPS_TO_TM_PPS

            if ( on_chan == PPS_ON_PIN )
                tsc_build_and_append_read_ap(s, NEW_RD_SPARSE_ARRAY, &lv);
            else
                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);

            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_VOLTAGE_READ, el), fp_end);
            }

        else if (found_id("from"))
            {
            if (found(K_LOCAL))
                {
                if ( (found_id("i")    && (operand = PPS_MEASURE_AMPS ))
                  || (found_id("v")    && (operand = PPS_MEASURE_VOLTS ))
                  || (found_id("v_i")  && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS ))
                  || (found_id("ms")   && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_MS ))
                  || (found_id("ms_i") && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS | PPS_MEASURE_MS )) )
                    ;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'v', 'i', 'v_i', 'ms', or 'ms_i'");
                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                }
            else if (found_id("indexed"))
                {
                need(K_LOCAL);
                if ( (found_id("i")    && (operand = PPS_MEASURE_AMPS ))
                  || (found_id("v")    && (operand = PPS_MEASURE_VOLTS ))
                  || (found_id("v_i")  && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS ))
                  || (found_id("ms")   && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_MS ))
                  || (found_id("ms_i") && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS | PPS_MEASURE_MS )))
                    ;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'v', 'i', 'v_i', 'ms', or 'ms_i'");
                need_id("variable");
                operand |= PPS_MEASURE_INDEXED;
                tsc_fill_and_append_int_el(&el, ST_WORD, 0 );
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'local' or 'indexed'");

            need_id("into");
            get_lval(&std_flt_array_typ, &lv, SCALAR | ANY_ARRAY);
            tsc_fill_and_append_int_el(&el, ST_WORD, operand);

            CHANGE_TM_CPS_TO_TM_PPS

            if ( on_chan == PPS_ON_PIN )
                tsc_build_and_append_read_ap(s, NEW_RD_SPARSE_ARRAY, &lv);
            else
                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);

            if (lv.typ.dim)
                {
                /* Multi-dimensioned array or not... */
                if (lv.typ.dim->next)
                    /* Prevent 'division by zero' error... */
                    number_dims = ( lv.typ.dim->hi ) ? (num_elements (lv.typ.dim) / lv.typ.dim->hi) : 1;
                else
                    number_dims = lv.typ.dim->hi;
                }

            tsc_fill_and_append_int_el(&el, ST_LWORD, number_dims);

            /* For backwards compatibly with old .vti files & enVision, PPS_READ_CHAN_X function
               packet has to be supported by the PPS driver, hence PPS_READ_CHAN_X2 (enhanced)...
             */
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_READ_CHAN_X2, el), fp_end);
            }
        else if ( s->typ.write_ap.device == TM_PPS )
            {
            if ((found_id("min")) || (found_id("minimum")))
                {
                need_id("charge");
                need_id("into");
                get_lval(&flt_array_typ, &lv, SCALAR | ANY_ARRAY);

                CHANGE_TM_CPS_TO_TM_PPS

                if ( on_chan == PPS_ON_PIN )
                    tsc_build_and_append_read_ap(s, NEW_RD_SPARSE_ARRAY, &lv);
                else
                    tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);

                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_ENERGY_READ, el), fp_end);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'from', 'minimum', or 'voltage'");
            }
        else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'from' or 'voltage'");

        }   /* end of "chan" */

/* ... READ PPS USED/UNUSED SEQUENCER MEMORY INTO <lwexpr> */
    else if ((found_id("used")   && (operand = PPS_USED_SEQ_MEM  ))
        ||   (found_id("unused") && (operand = PPS_UNUSED_SEQ_MEM)) )
        {
        NEED_SEQUENCER
        need_id("memory");
        need_id("into");

        get_lval(&unsigned_typ, &lv, DEFAULT_TC);

        CHANGE_TM_CPS_TO_TM_PPS

        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);

        tsc_fill_and_append_int_el(&el, ST_WORD, operand);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_SEQ_MEM_SIZE, el), fp_end);
        }
/* ...READ PPS CAL FACTOR <WEXPR> INTO <WORD_DBLE_EXPR> */
/* ...READ PPS CAL FACTOR <WEXPR> INTO <WORD_DBLE_EXPR> */
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("driver"))
            {
            need_id("build");
            need_id("info");
            need_id("into");
            get_lval (&string_typ, &lv,  DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_STRING, &lv);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_BUILD_INFO, el), fp_end);
            }
/* ...READ PPS CHANNEL SET INTO <SET_VAR> */
        else if (found_id("pin"))
            {
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            need(K_LIST);
            need_id("into");
            get_lval (&list_typ, &lv,  DEFAULT_TC);
            tsc_build_and_append_read_ap(s, RD_SET, &lv);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_PIN_LIST, el), fp_end);
            }
/* ...READ PPS CHANNEL SET INTO <SET_VAR> */
        else if (found_id("channel"))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, (s->typ.write_ap.device == TM_CPS) ? NO : YES );
            need(K_SET);
            need_id("into");

            get_lval (&set_typ, &lv,  DEFAULT_TC);

            CHANGE_TM_CPS_TO_TM_PPS

            tsc_build_and_append_read_ap(s, RD_SET, &lv);

            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_RD_CHANNEL_SET, el),  fp_end);
            }
        else if (found_id("fpga"))
            {
            if (!(found_id("reg")) && (!(found_id("register"))))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'reg' or 'register'");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_FPGA_REG);
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            need_id("into");
            get_lval(&long_typ, &lv, DEFAULT_TC);

            CHANGE_TM_CPS_TO_TM_PPS

            tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);

            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_REGISTERS, el), fp_end);
            }
        else if (found_id("sequence")||found_id("sequencer"))
            {
            need_id("memory");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_SEQUENCER_MEM);
            need_id("offset");
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            need_id("into");
            get_lval(&long_array_typ, &lv, DEFAULT_TC);
            tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (lv.typ.dim));

            CHANGE_TM_CPS_TO_TM_PPS

            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);

            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_REGISTERS, el), fp_end);
            }
        else if (found_id("trigger"))
            {
            need_id("memory");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_TRIGGER_MEM);
            need_id("offset");
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            need_id("into");
            get_lval(&long_array_typ, &lv, DEFAULT_TC);
            tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (lv.typ.dim));

            CHANGE_TM_CPS_TO_TM_PPS

            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_READ_REGISTERS, el), fp_end);
            }
        else if (found_id("chan"))
            {
            fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);

            if (found_id("temperature"))
                {
                need_id("from");
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_TEMPERATURE);
                if (found_id("pmpc"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_PMPC_CALS);
                else if (found_id("head"))
                    {
                    need_id("amp");
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_HEAD_AMP_CALS);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'head' or 'pmpc'");

                need_id("into");
                get_lval(&flt_array_typ, &lv, SCALAR | ANY_ARRAY);

                CHANGE_TM_CPS_TO_TM_PPS

                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_READ_REGISTERS, el), fp_end);
                }
            else if (found(K_MEASURE))
                {
                if (found_id("v"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_F_STMT_MEAS_V);
                else if (found_id("i"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_F_STMT_MEAS_I);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'v' or 'i'");

                need_id("cal");
                need_id("factors");
                need_id("into");
                get_lval(&flt_array_typ, &lv, SCALAR | ANY_ARRAY);

                CHANGE_TM_CPS_TO_TM_PPS

                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_READ_CAL_FACTS, el), fp_end);
                }
            else if (found_id("reg")||found_id("register"))
                {
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_SERIAL_REG);
                tsc_fill_and_append_int_el(&el, ST_WORD, 0);

                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);

                need_id("into");
                get_lval(&short_wd_array_typ, &lv, SCALAR | ANY_ARRAY);

                CHANGE_TM_CPS_TO_TM_PPS

                if (!( lv.typ.dim))
                    {
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0); 
                    tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
                    }
                else
                    {
                    tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (lv.typ.dim)); 
                    tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
                    }

                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_READ_REGISTERS, el), fp_end);
                }
            else
                {
                if (found_id("nominal"))
                    {
                    cal_factor_src = PPS_NOMINAL_CALS;
                    if (found_id("pmpc"))
                        {
                        if (found_id("snum"))
                            {
                            operand = PPS_PMPC_SNUM_CALS;
                            need_id("cal");
                            }
                        else if (found_id("cal"))
                            operand = PPS_PMPC_CALS;
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal' or 'snum'");
                        }
                    else if (found_id("head"))
                        {
                        if (found_id("dvm"))
                            operand = PPS_HEAD_DVM_CALS;
                        else if (found_id("amp"))
                            operand = PPS_HEAD_AMP_CALS;
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'amp' or 'dvm'");
                        need_id("cal");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'head' or 'pmpc'");
                    }
                else if (found_id("pmpc"))
                    {
                    if (found_id("snum"))
                        {
                        operand = PPS_PMPC_SNUM_CALS;
                        need_id("cal");
                        }
                    else if (found_id("cal"))
                        operand = PPS_PMPC_CALS;
                    else if (found_id("id"))
                        {
                        operand = PPS_PMPC_ID_EEPROM;
                        need_id("eeprom");
                        need_id("raw");
                        }
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal', 'id', or 'snum'");
                    }
                else if (found_id("head"))
                    {
                    if (found_id("dvm"))
                        operand = PPS_HEAD_DVM_CALS;
                    else if (found_id("amp"))
                        operand = PPS_HEAD_AMP_CALS;
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'amp' or 'dvm'");
                    need_id("cal");
                    }
		else if ( found_id("quiescent") )
		  {
		    need_id("current");
		    need_id("settings");
		    operand = PPS_QUIESCENT_SETTINGS;
		  }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'head', 'nominal', 'pmpc', 'quiescent', 'reg', or 'register'");

                if ( (operand != PPS_PMPC_ID_EEPROM) && (PPS_QUIESCENT_SETTINGS != operand) )
                    need_id("factors");

                need_id("into");
                tsc_fill_and_append_int_el(&el, ST_WORD, cal_factor_src);
                tsc_fill_and_append_int_el(&el, ST_WORD, operand);

                if ( fp_chan->opcode == PPS_CH_WORD )
                    {
                    if (( operand == PPS_PMPC_SNUM_CALS ) || ( operand == PPS_PMPC_ID_EEPROM ))
                        get_lval(&word_arr_anydim_typ, &lv, DEFAULT_TC);
                    else if ( operand == PPS_HEAD_DVM_CALS )
                        get_lval(&std_flt_array_typ, &lv, DEFAULT_TC);
                    else
                        get_lval(&flt_wrd_anydim_typ, &lv, DEFAULT_TC);

		    if ( PPS_QUIESCENT_SETTINGS == operand )
		      {
			if ( lv.typ.dim->hi != (LCOUNT)16 )       // this is poor practice, but it is hardcoded for now
			  {
			    p_error ((LCOUNT)GENERIC, "Invalid array size : Quiescent Settings require array size of 16");
			  }
		      }

                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                    tsc_fill_and_append_int_el(&el, ST_LWORD, lv.typ.dim->hi*lv.typ.dim->size);
                    }
                else
                    {
                    if ( operand == PPS_PMPC_SNUM_CALS )
                        get_lval(&word_arr_anydim_typ, &lv, DEFAULT_TC);
                    else if ( operand == PPS_HEAD_DVM_CALS )
                        get_lval(&std_flt_array_typ, &lv, DEFAULT_TC);
                    else
                        get_lval(&flt_wrd_anydim_typ, &lv, DEFAULT_TC);

                    tsc_fill_and_append_int_el(&el, ST_LWORD, lv.typ.dim->hi);
                    tsc_fill_and_append_int_el(&el, ST_LWORD, lv.typ.dim->size);
                    }

                switch(lv.typ.base_typ)
                    {
                    case ST_FLOAT:
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLOAT_ARRAY_VAL);
                        break;
                    case ST_WORD:
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_WORD_ARRAY_VAL);
                        break;
                    default:
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'float', 'lword', or 'word' array");
                        break;
                    }

                CHANGE_TM_CPS_TO_TM_PPS

                tsc_build_and_append_read_ap(s, lv.typ.dim ? RD_PACKED_ARRAY : RD_SINGLE_VAL, &lv);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_RD_CAL_FACTOR, el),  fp_end);
                }
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'chan', 'channel', 'driver', 'fpga', 'measure', 'trigger', or 'sequencer'");
        }
/* ... READ PPS PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
 *          W_ADR/L_ADR/F_ADR WITH <ARRAY>
 */
    else if (tsc_form_read_proc_mem(s))
        return;
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'alarms', 'chan', 'pin', 'processor', 'triggered', or 'ltx_internal_use_only'");
    }

/* -h-  VOID pps_reset_stmts (s) .......................................
 *                                                                     :
 *      STMT        *s          - the statement that is parsed         :
 *                                                                     :
 *      Options:                                                       :
 *                                                                     :
 *          reset pps                                                  : 
 *          reset pps indexed local variable [ indices ]               :
 *          reset pps ltx_internal_use_only initialize driver          : 
 *                                                                     :
 *  NOTE: This routine must also clear any existing PM line connections:
 *                                                                     :
 *SYN:USR: reset pps [indexed local variable [indices]] 
 *SYN:USR:           
 *SYN:USR: 
 *
 *.....................................................................:
 */
VOID pps_reset_stmts(STMT *s)
    {
    E_LIST  *p  = NULL;
    E_LIST  *pm = NULL;
    E_LIST  *pp;
    FP_LIST *fp = NULL;

/* ... RESET PPS */
    if (found_id("indexed"))
        {
        need(K_LOCAL);
        need_id("variable");
        if (found_id("indices"))
            ;
        else if (!(found(L_EOL)))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'indices'");
        tsc_fill_and_append_int_el(&p, ST_WORD, PPS_MEASURE_INDEXED);
        tsc_fill_and_append_int_el(&p, ST_WORD, 0);
        fp = tsc_build_fp(PPS_RESET_LCL_VAR, p);

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
        }
    else if (found_id("ltx_internal_use_only"))
	{
	need(K_INITIALIZE);
	need_id("driver");

	tsc_fill_and_append_int_el(&p, ST_WORD, 1);
	CHANGE_TM_CPS_TO_TM_PPS
	tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_RESET, p), fp_end);

        /* now, send a action packet to the PM, telling it to disconnect all
         * PPS connections
        */
        tsc_fill_and_append_int_el(&pm, ST_WORD, 1);
        pp       = (E_LIST *)calloc(1, sizeof(E_LIST));
        pp->expr = convert_int_to_set(pm->expr);

        send_pm_clk_packet(s, pp, PM_BIDIR_RELEASE, 0,
            BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL);
	}
    else if (found(L_EOL))
        {
	tsc_fill_and_append_int_el(&p, ST_WORD, 0);
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_RESET, p), fp_end);

        /* now, send a action packet to the PM, telling it to disconnect all
         * PPS connections
        */
        tsc_fill_and_append_int_el(&pm, ST_WORD, 1);
        pp       = (E_LIST *)calloc(1, sizeof(E_LIST));
        pp->expr = convert_int_to_set(pm->expr);

        send_pm_clk_packet(s, pp, PM_BIDIR_RELEASE, 0,
            BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'indexed' or 'end of line'");

    }

/* -h-  VOID pps_set_stmts (s) ................................................................
 *                                                                                            :
 *      STMT        *s          - the statement that is parsed                                :
 *                                                                                            :
 *      Options:                                                                              :
 *                                                                                            :
 *      set pps ---> <adr_expr> to <word_lword_flt_expr>                                      :
 *               |-> debug flag to <wexpr>                                                    :
 *               |-> max ---> stored state to <wexpr>                                         :
 *               |        \-> local variable to <wexpr>                                       :
 *               |                                                                            :
 *               |-> local variable size to <wexpr>                                           :
 *               |                                                                            :
 *               |-> global clamps to vmax <fexpr> vmin <fexpr> ...                           :
 *               |                                                                            :
 *               |-> cbits to <lwexpr>                                                         :
 *               |                                                                            :
 *               |-> flag | high |                                                            :
 *               |        | low  |                                                            :
 *               |                                                                            :
 *               |-> sequencer | wait <fexpr>      |                                          :
 *               |             | data to <lw_expr> |                                          :
 *               |             | trace [on | off]  |                                          :
 *               |                                                                            :
 *               |->|chan|<list_set_word_expr> ...                                            :
 *               |  |pin |                                                                    :
 *               \    ... ---> clamps to vmax <fexpr> vmin <fexpr> imax <fexpr> |             :
 *                         |                                                                  :
 *                         |                                                                  :
 *                         |-> voltage loop for min[imum] | rise time     | ...               :
 *                         |                              | settling time |                   :
 *                         |                              | overshoot     |                   :
 *                         |        ... [with cap load of <fexpr>]                            :
 *                         |                                                                  :
 *                         |-> current loop for min[imum] resistance load of <fexpr>          :
 *                         |                                                                  :
 *                         |-> to fi <fexpr> [imax <fexpr>]                                   :
 *                                ... [measure v max <fexpr>           ] ...                  :
 *                         |      ... [measure i] [at event <wexpr>]                          :
 *                         |                                           ] ...                  :
 *                                ... [measure i max <fexpr>]                                 :
 *                                ... [at event <wexpr>]                                      :
 *                                                                                            :
 *
 *SYN:USR: set pps |max| |stored state to <wexpr>  |
 *SYN:USR:               |local variable to <wexpr>|                                                  
 *SYN:USR:                                       
 *SYN:USR: set pps |indexed| |local variable size to <wexpr>|                        
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | |measure| |v| filter  |on |
 *SYN:USR:         |chan <setexpr>    |           |i|         |off|
 *SYN:USR:         |chan <wexpr>      |                
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|                                                                      
 *SYN:USR:
 *SYN:USR:                                                
 *SYN:USR: set pps |chan <listexpr>   | |voltage loop for| |vcc mode| |with cap load of <fexpr>| 
 *SYN:USR:         |chan <setexpr>    |           
 *SYN:USR:         |chan <wexpr>      |                
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | |voltage loop for| |min[imum]| |rise time    | |with cap load of <fexpr>|
 *SYN:USR:         |chan <setexpr>    |                                |settling time|
 *SYN:USR:         |chan <wexpr>      |                                |overshoot    |
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | |current loop for min[imum] |[res[istance]]| load of <fexpr>|
 *SYN:USR:         |chan <setexpr>    |                                
 *SYN:USR:         |chan <wexpr>      |                                
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | cap load [t1 <fexpr>] [t2 <fexpr>] [gain <fexpr>] [ltx_internal_use_only cap_cap on]
 *SYN:USR:         |chan <setexpr>    |                                
 *SYN:USR:         |chan <wexpr>      |                                
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | |clamps to vmax <fexpr> vmin <fexpr> imax <fexpr> [imin <fexpr>]|
 *SYN:USR:         |chan <setexpr>    |                                                    
 *SYN:USR:         |chan <wexpr>      |                                
 *SYN:USR:         |pin  <pinexpr>    |                
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:                                                          
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> [no hold] [max <fexpr>] [|measure| |ms| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |    |fv|                          
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fv| <fexpr> no hold [max <fexpr>] [|measure| |i| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|    
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> no hold [max <fexpr>] [|measure| |v| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|  
 *SYN:USR:
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> [|max <fexpr>|] [|measure| |ms| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |    |fv|                          
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fv| <fexpr> |max <fexpr>| [|measure| |i| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> |max <fexpr>| [|measure| |v| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|    
 *SYN:USR:
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> [|measure| |ms| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |    |fv|                          
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|     
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fv| <fexpr> [|measure| |i| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|    
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |fi| <fexpr> [|measure| |v| |max <fexpr>|]
 *SYN:USR:         |chan <setexpr>    |                              
 *SYN:USR:         |chan <wexpr>      |               
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|  
 *SYN:USR:
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: set pps |chan <listexpr>   | to |measure| |iddq  | mode    
 *SYN:USR:         |chan <setexpr>    |              |normal|
 *SYN:USR:         |chan <wexpr>      |                         
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|                 
 *SYN:USR:  
 *SYN:USR: set pps |chan <listexpr>   | to |pps     | mode                         
 *SYN:USR:         |chan <setexpr>    |    |cps only|
 *SYN:USR:         |chan <wexpr>      |                                 
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|                 
 *SYN:USR:                 
 *SYN:USR: set pps |chan <listexpr>   | gas gauge to <fexpr>                         
 *SYN:USR:         |chan <setexpr>    |  
 *SYN:USR:         |chan <wexpr>      |                                 
 *SYN:USR:         |pin  <pinexpr>    |                 
 *SYN:USR:         |pin  <pinlistexpr>|                 
 *SYN:USR:                                                    
 *SYN:USR: set pps |flag| |high|                                                              
 *SYN:USR:                |low |                                                 
 *SYN:USR:      
 *SYN:USR: set pps cbits to <listexpr>                                                         
 *SYN:USR:                         
 *SYN:USR: set pps |sequence[r]| wait <fexpr>[, wait for pm clk line <setexpr> |high [to low ]|]      
 *SYN:USR:                                                                     |low  [to high]|       
 *SYN:USR:                                                                                      
 *SYN:USR: set pps |sequence[r]| trace |on |                                                               
 *SYN:USR:                             |off|                                                         
 *SYN:USR:                                                               
 *SYN:USR: set pps global limits to vmax <fexpr> vmin <fexpr>
 *SYN:USR:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> [no hold] [max <fexpr>] [|measure| |ms| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |    |fv|                          
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|    
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fv| <fexpr> no hold [max <fexpr>] [|measure| |i| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|    
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> no hold [max <fexpr>] [|measure| |v| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|  
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> [|max <fexpr>|] [|measure| |ms| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |    |fv|                          
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fv| <fexpr> |max <fexpr>| [|measure| |i| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> |max <fexpr>| [|measure| |v| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|    
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> [|measure| |ms| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |    |fv|                          
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|    
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fv| <fexpr> [|measure| |i| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|    
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX: set pps |chan <listexpr>   | to |fi| <fexpr> [|measure| |v| |max <fexpr>|] ...
 *SYN:LTX:         |chan <setexpr>    |                              
 *SYN:LTX:         |chan <wexpr>      |               
 *SYN:LTX:         |pin  <pinexpr>    |                 
 *SYN:LTX:         |pin  <pinlistexpr>|  
 *SYN:LTX:  ...  [ltx_internal_use_only compensation <lexpr> delay <fexpr>]  
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps |sequence | wait <fexpr> ...       
 *SYN:LTX:         |sequencer|                  
 *SYN:LTX: 	                                                                                        
 *SYN:LTX: 	   ... , wait for ltx_internal_use_only ext trigger |high [to low] |                        
 *SYN:LTX: 	                                                    |low  [to high]|      
 *SYN:LTX: 
 *SYN:LTX: set pps ltx_internal_use_only channel set to <setvar>
 *SYN:LTX:                                                      
 *SYN:LTX: set pps ltx_internal_use_only status page to |normal     |
 *SYN:LTX:                                              |independent|                           
 *SYN:LTX:                                                           
 *SYN:LTX: set pps ltx_internal_use_only fpga |reg     | <lexpr> to <lexpr> [on <lexpr>]        
 *SYN:LTX:                                    |register|                                    
 *SYN:LTX:                                                                   
 *SYN:LTX: set pps ltx_internal_use_only trigger memory offset <lexpr> to ... 
 *SYN:LTX:                                                                     
 *SYN:LTX:                 ... <larray> 
 *SYN:LTX:                                                                     
 *SYN:LTX: set pps ltx_internal_use_only |sequence | |memory offset <lexpr> to <larray>|        
 *SYN:LTX:                               |sequencer| |data to <lexpr>                  |                   
 *SYN:LTX:                                           |control to <lexpr>               |                          
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| to |fi| <shortarray> ... 
 *SYN:LTX:                                    |<setexpr> |    |fv|                 
 *SYN:LTX:                                    |<wexpr>   |                         
 *SYN:LTX:                                                                         
 *SYN:LTX:      ...  max <fexpr> [|compensation <lexpr> delay <fexpr>|]      
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| to |fv| |<shortarray> max <fexpr> measure ...
 *SYN:LTX:                                    |<setexpr> |    |fi|                                    
 *SYN:LTX:                                    |<wexpr>   |                                           
 *SYN:LTX:                  
 *SYN:LTX:           |ms      | |max <fexpr>| |[compensation <lexpr> delay <fexpr>]|
 *SYN:LTX:       ... |pos rail|
 *SYN:LTX:           |neg rail|
 *SYN:LTX:               
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| to |fi| |<shortarray> max <fexpr> measure ...
 *SYN:LTX:                                    |<setexpr> |                                            
 *SYN:LTX:                                    |<wexpr>   |                                           
 *SYN:LTX:                  
 *SYN:LTX:       ... |v       | |max <fexpr>| |[compensation <lexpr> delay <fexpr>]|
 *SYN:LTX:            
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| to fv <shortarray> max <fexpr> measure  ...  
 *SYN:LTX:                                    |<setexpr> |                               
 *SYN:LTX:                                    |<wexpr>   |                                    
 *SYN:LTX:                                                                                    
 *SYN:LTX:       ... |i       | |max <fexpr>| |[compensation <lexpr> delay <fexpr]|
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| reg[ister] <wexpr> to ...
 *SYN:LTX:                                    |<setexpr> |                                      
 *SYN:LTX:                                    |<wexpr>   |                                            
 *SYN:LTX:                                                                     
 *SYN:LTX:       ... <shortarray> |on <wexpr> [strobe second rank]|   
 *SYN:LTX:                        |strobe second rank             |                                                         
 *SYN:LTX:                                  
 *SYN:LTX: -- Remove comment line below to activate, once 'v' confused with 'volt'
 *SYN:LTX: -- problem is resolved...
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| v clamps to vmax <fexpr> vmin <fexpr>
 *SYN:LTX:                                    |<setexpr> |             
 *SYN:LTX: --                                 |<wexpr>   |                                      
 *SYN:LTX:                                                                                             
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| i clamps to imax <fexpr> imin <fexpr>
 *SYN:LTX:                                    |<setexpr> |             
 *SYN:LTX:                                    |<wexpr>   |                                      
 *SYN:LTX:                                                                                             
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| measure |i | max to <fexpr> 
 *SYN:LTX:                                    |<setexpr> |         |v |                              
 *SYN:LTX:                                    |<wexpr>   |         |ms|                              
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only alarm and fault ready mask to <lexpr>
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only cable interlock inversion for |ha        | to <lexpr>
 *SYN:LTX:                                                             |controller|
 *SYN:LTX:
 *SYN:LTX; -- below for modifying fi_compensation table in the driver; has no effect in baseline < 4
 *SYN:LTX: set pps ltx_internal_use_only fi compensation table row <wexpr> col <wexpr> to <wexpr>
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only force base to <wexpr>
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only interrupt logmsg to <wexpr>
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only | nominal | isink <fexpr>
 *SYN:LTX:                               | off     |
 *SYN:LTX:
 *SYN:LTX:
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| fv <fexpr>
 *SYN:LTX:                                    |<setexpr> |                                       
 *SYN:LTX:                                    |<wexpr>   |                                           
 *SYN:LTX:                  
 *SYN:LTX: set pps ltx_internal_use_only chan |<listexpr>| fi <fexpr>
 *SYN:LTX:                                    |<setexpr> |                                       
 *SYN:LTX:                                    |<wexpr>   |                                           
 *SYN:LTX:                  
 *
 *............................................................................................:
 */
VOID pps_set_stmts (STMT *s, ePPS_ENABLE_CMD enable)
    {
    E_LIST   *el          = NULL;
    E_LIST   *el_r        = NULL;
    E_LIST   *el_size     = NULL;
    E_LIST   *comp_v_el   = NULL;
    E_LIST   *r_load      = NULL;
    FP_LIST  *fp          = NULL;
    FP_LIST  *fp_chan     = NULL;
    FP_LIST  *fp_event    = NULL;
   ePPS_PIN_CHAN       on_chan = PPS_NO_CHAN_OR_PIN;
    WORD      op_code;
    LWORD     operand     = 0;
    BOOL      found_clamp = NO;
    WORD      filter_mode = (WORD) PPS_FILTER_DEFAULT;


/* ... SET PPS ?*_ADR <lwexpr> TO <?*expr>..., or
 * ... SET PPS DEBUG FLAG TO ON | OFF | <wexpr>
 */
    if (tsc_form_set_adr(s) || tsc_form_set_debug_flag(s))
        {
        CHANGE_TM_CPS_TO_TM_PPS
        return;
        }

    if (found_id("ltx_internal_use_only"))
        {
        if (found_id("channel"))
            {
            need(K_SET);
            need(K_TO);

            el = tsc_get_el( set_typ, DEFAULT_TC);
            el->size = PPS_MAX_CHAN;

            tsc_fill_and_append_int_el(&el, ST_WORD, enable);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_CHANNEL_SET, el), fp_end);
            }
        else if (found_id("status"))
            {
            need_id("page");
            need(K_TO);

            if (found_id("normal"))
                tsc_fill_and_append_int_el(&el, ST_WORD, 0);
            else if (found_id("independent"))
                tsc_fill_and_append_int_el(&el, ST_WORD, 1);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'independent' or 'normal'");

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_STATUS_GROUP_MODE, el), fp_end);
            }
        else if (found_id("fpga"))
            {
            if (!(found_id("reg")) && (!(found_id("register"))))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'reg' or 'register'");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_FPGA_REG);
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            need(K_TO);
            tsc_get_and_append_el(&el, long_typ, DEFAULT_TC);


            if (found_id("on"))
                tsc_get_and_append_el(&el, long_typ, DEFAULT_TC);
            else if (found(L_EOL))
                tsc_fill_and_append_int_el(&el, ST_LWORD, 0xffffffff);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'on' or 'end of line'");

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_REGISTERS, el), fp_end);
            }
        else if (found_id("trigger"))
            {
            need_id("memory");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_TRIGGER_MEM);
            need_id("offset");
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            need(K_TO);
            el_r = tsc_get_el( long_array_typ, ANY_ARRAY);

            if ( is_conf_arr (el_r->expr->typ.dim))
                {
                need(K_FOR);
                tsc_get_and_append_el(&el, integer_typ, DEFAULT_TC);
                need_id("points");
                }
            else
                tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (el_r->expr->typ.dim));

            el_r->flags = VD_DATA; /* el_r is an array */
            tsc_append_el(&el, el_r);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_REGISTERS, el), fp_end);
            }
        else if (found_id("sequence")||found_id("sequencer"))
            {
            op_code = PPS_SET_REGISTERS;
            if (found_id("memory"))
                {
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_SEQUENCER_MEM);
                need_id("offset");
                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                need(K_TO);
                el_r = tsc_get_el( long_array_typ, ANY_ARRAY);

                if ( is_conf_arr (el_r->expr->typ.dim))
                    {
#ifdef OBSOLETE
                    el_size = (E_LIST *) calloc (1, sizeof (E_LIST));
                    el_size->expr  = fill_func_call (F_GET_DIM_SIZE,
                                                     p_get_dim_size,
                                                     ST_LWORD,
                                                     0,  
                                                     2,
                                                     el_r->expr,
                                                     fill_int_expr (ST_INTEGER, 1));
                    tsc_append_el(&el, el_size);
#else
                    need(K_FOR);
                    tsc_get_and_append_el(&el, integer_typ, DEFAULT_TC);
                    need_id("points");
#endif
                    }
                else
                    tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (el_r->expr->typ.dim)); 
                el_r->flags = VD_DATA; /* el_r is an array */
                tsc_append_el(&el, el_r);
                }
    /* ...DATA TO <lw_expr> */
            else if (found_id("data"))
                {
                need(K_TO);
                tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
                tsc_get_and_append_el(&el, long_typ, DEFAULT_TC);
                op_code = PPS_SET_SEQ_DATA;
                }
    /* ...CONTROL TO <lw_expr> */
            else if (found_id("control"))
                {
                need(K_TO);
                tsc_fill_and_append_int_el(&el, ST_WORD, 1); 
                tsc_get_and_append_el(&el, long_typ, DEFAULT_TC);
                op_code = PPS_SET_SEQ_DATA;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'data', 'memory', or 'control'");

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);
            }
        else if (found_id("nominal")) {
           need_id("isink");
           tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
           tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
           op_code = PPS_SET_NOMINAL_ISINK;
           CHANGE_TM_CPS_TO_TM_PPS
           tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);
	}
        else if (found_id("off")) {
           need_id("isink");
           tsc_fill_and_append_int_el(&el, ST_WORD, 1); 
           tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
           op_code = PPS_SET_NOMINAL_ISINK;
           CHANGE_TM_CPS_TO_TM_PPS
           tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);
	}
        else if (found_id("chan"))
            {
            fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);


            if (found(K_TO))
                {
        /* SET PPS LTX_INTERNAL_USE_ONLY CHAN wsl TO FI | FV ... */
                if (  (found_id("fi") && (operand = PPS_FI_STMT))
                    ||(found_id("fv") && (operand = PPS_FV_STMT)) )
                    {
                    operand |= PPS_WORD_VAL;
                    el = tsc_get_el( short_array_typ, SCALAR | ANY_ARRAY);

                    if (el->expr->e_type == L_ICON)
                        {
                        tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
                        tsc_fill_and_append_int_el(&el, ST_LWORD, 0); 
                        }
                    else
                        {
                        if (!( el->expr->typ.dim))
                            {
                            tsc_fill_and_append_int_el(&el, ST_WORD, 0);  /*  */
                            tsc_fill_and_append_int_el(&el, ST_LWORD, 0); /* size is 0 */
                            }
                        else
                            {
                            if ( is_conf_arr (el->expr->typ.dim))
                                {
#ifdef OBSOLETE
                                el_size = (E_LIST *) calloc (1, sizeof (E_LIST));
                                el_size->expr = fill_func_call (F_GET_DIM_SIZE,
                                                                p_get_dim_size,
                                                                ST_LWORD,
                                                                0,  
                                                                2,
                                                                el_r->expr, fill_int_expr (ST_INTEGER, 1));
                                tsc_append_el(&el, el_size);
#else
                                need(K_FOR);
                                tsc_get_and_append_el(&el, integer_typ, DEFAULT_TC);
                                need_id("points");
#endif
                                }
                            else
                                tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (el->expr->typ.dim)); 
                            el->flags = VD_DATA; /* el is an array */
                            }
                        }

                    need_id("max");
                    operand |= PPS_F_STMT_MAX;
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

                    if (found_id("compensation"))
                        {
                        tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                        need_id("delay");
                        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                        operand |= PPS_F_STMT_LW_COMP;
                        }
                    else if (found(K_MEASURE))
                        operand |= PPS_F_STMT_MEAS;
                    else if (found(L_EOL))
                        ;
		    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'measure', 'end of line', or 'compensation'");

                    if ( operand & PPS_F_STMT_MEAS )
                        {
                        if (   ( found_id("ms") && (op_code = PPS_F_STMT_MEAS_MS))
                            || ( found_id("v")  && (op_code = PPS_F_STMT_MEAS_V))
                            || ( found_id("pos") && found_id("rail") && (op_code = PPS_F_STMT_MEAS_POS_RAIL))
                            || ( found_id("neg") && found_id("rail") && (op_code = PPS_F_STMT_MEAS_NEG_RAIL))
                            || ( (!(operand & PPS_FI_STMT)) && found_id("i") && (op_code = PPS_F_STMT_MEAS_I)))
                            {
                            operand &= ~PPS_F_STMT_MEAS;
                            operand |= op_code;
                            if ((op_code == PPS_F_STMT_MEAS_MS)
                                ||((operand & (PPS_FV_STMT|PPS_F_STMT_MEAS_V)) != (PPS_FV_STMT|PPS_F_STMT_MEAS_V)))
                                {
                                operand |= (op_code << 1);
                                need_id("max");
                                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                if (found(L_EOL))
                                    ;
                                else if ( found_id("compensation"))
                                    {
                                    tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                                    need_id("delay");
                                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                    operand |= PPS_F_STMT_LW_COMP;
                                    }
                                else if ( (op_code == PPS_F_STMT_MEAS_I)
                                        ||(operand & PPS_FI_STMT))
                                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                        "'compensation' or 'end of line'");
                                else if (found(K_MEASURE))
                                    operand |= PPS_F_STMT_MEAS;
                                else
                                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                        "'measure', 'compensation', or 'end of line'");
                                }
                            else if ( found_id("compensation"))
                                {
                                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                                need_id("delay");
                                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                operand |= PPS_F_STMT_LW_COMP;
                                }
                            else if (operand & PPS_FI_STMT)
                                ;
                            else if (found(K_MEASURE))
                                operand |= PPS_F_STMT_MEAS;
                            else if (!found(L_EOL))
			        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'measure', 'compensation', or 'end of line'");
                            }
                        else if (operand & PPS_FI_STMT)
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'ms', 'pos rail', 'neg rail', or 'v'");
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'i', 'ms', 'pos rail', 'neg rail', or 'v'");

                        if ( operand & PPS_F_STMT_MEAS )
                            {
                            need_id("i");
                            operand |= PPS_F_STMT_MEAS_I;
                            if (operand & PPS_FV_STMT)
                                need_id("max");
                            operand |= PPS_F_STMT_MEAS_I_MAX;
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            if ( found_id("compensation"))
                                {
                                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                                need_id("delay");
                                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                operand |= PPS_F_STMT_LW_COMP;
                                }
                            else if (!(found(L_EOL)))
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation' or 'end of line'");

                            }
                        }

                    tsc_fill_and_append_int_el(&el_r, ST_LWORD, operand);
                    tsc_append_el(&el_r, el);

                    CHANGE_TM_CPS_TO_TM_PPS

                    fill_ap_vd_wrt(s,
		                   4,
		                   fp_dev,
		                   fp_chan,
		                   tsc_build_fp(PPS_SET_CHAN_FVI_MODE, el_r),
		                   fp_end);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'fi' or 'fv'");
                }
	    else if (found_id("fi") ) {
               tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
               tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
               op_code = PPS_SET_CHAN_FI;
               CHANGE_TM_CPS_TO_TM_PPS
               tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(op_code, el), fp_end);
	    }

	    else if (found_id("fv") ) {
               tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
               tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
               op_code = PPS_SET_CHAN_FV;
               CHANGE_TM_CPS_TO_TM_PPS
               tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(op_code, el), fp_end);
	    }

            else if ( found_id("reg")||found_id("register"))
                {
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_RD_WR_SERIAL_REG);
                tsc_fill_and_append_int_el(&el, ST_WORD, 0);
                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                need(K_TO);

                el_r = tsc_get_el( short_wd_array_typ, SCALAR | ANY_ARRAY);

                if ((el_r->expr->typ.dim) && (is_conf_arr (el_r->expr->typ.dim)))
                    {
                    p_error (GENERIC, "conformant array not allowed");
                    }

                if (found_id("on"))
                    {
                    tsc_fill_and_append_int_el(&el, ST_WORD, 0);
                    tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                    if (found_id("strobe"))
                        {
                        need_id ("second");
                        need_id ("rank");
                        tsc_fill_and_append_int_el(&el, ST_LWORD, 1);
                        }
                    else if (found(L_EOL))
                        tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'strobe' or 'end of line'");
                    }
                else if (found_id("strobe"))
                    {
                    need_id ("second");
                    need_id ("rank");
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0xffffffff);
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 1);
                    }
                else if (found(L_EOL))
                    {
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0xffffffff);
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'on', 'strobe', or 'end of line'");


                if (el_r->expr->e_type == L_ICON)
                    {
                    tsc_fill_and_append_int_el(&el, ST_LWORD, 0); 
                    tsc_fill_and_append_int_el(&el, ST_LWORD, el_r->expr->value.vals.val); 
                    }
                else
                    {
                    if (!( el_r->expr->typ.dim))
                        {
                        tsc_fill_and_append_int_el(&el, ST_LWORD, 0); 
                        tsc_fill_and_append_int_el(&el, ST_WORD, 0); 
                        }
                    else
                        {
                        tsc_fill_and_append_int_el(&el, ST_LWORD, num_elements (el_r->expr->typ.dim)); 
                        el_r->flags = VD_DATA; /* el_r is an array */
                        }
                    tsc_append_el(&el, el_r);
                    }

                CHANGE_TM_CPS_TO_TM_PPS

#ifdef OBSOLETE
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_SET_REGISTERS, el), fp_end);
#else
                fill_ap_vd_wrt(s,
		               4,
		               fp_dev,
		               fp_chan,
		               tsc_build_fp(PPS_SET_REGISTERS, el),
		               fp_end);
#endif
                }
            else if (found_id("v"))
                {
                need_id ("clamps");
                need(K_TO);
                need_id ("vmax");
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                need_id ("vmin");
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

                fp = tsc_build_fp(PPS_SET_CHAN_V_CLAMPS, el);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                }
            else if (found_id("i"))
                {
                need_id ("clamps");
                need(K_TO);
                need_id ("imax");
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                need_id ("imin");
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

                fp = tsc_build_fp(PPS_SET_CHAN_I_CLAMPS, el);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                }
            else if (found(K_MEASURE))
                {
                if (   (found_id("i")  && (operand = PPS_F_STMT_MEAS_I_MAX))
                    || (found_id("v")  && (operand = PPS_F_STMT_MEAS_V_MAX))
                    || (found_id("ms") && (operand = PPS_F_STMT_MEAS_MS_MAX)))
                    {
                    need_id ("max");
                    need(K_TO);
                    tsc_fill_and_append_int_el(&el, ST_LWORD, operand);
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

                    fp = tsc_build_fp(PPS_SET_CHAN_MVI_MODE, el);

                    CHANGE_TM_CPS_TO_TM_PPS
                    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'v', 'i', or 'ms'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'v', 'i', 'measure', 'reg', 'register', or 'to'");
            }
	else if (found_id("alarm"))
	    {
	    need(K_AND);
	    need_id("fault");
	    need_id("ready");
	    need(K_MASK);
	    need(K_TO);
	    tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC );

	    CHANGE_TM_CPS_TO_TM_PPS
	    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_ALRM_FLT_RDY_MSK, el), fp_end );
	    }
	else if (found_id("cable"))
	    {
	    need_id("interlock");
	    need_id("inversion");
	    need(K_FOR);
	    if( found_id("ha" ) )
		{
		need(K_TO);
		tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);

		CHANGE_TM_CPS_TO_TM_PPS
		tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_HA_CABLE_INTERLCK, el), fp_end );
		}
	    else if( found_id("controller") )
		{
		need(K_TO);
		tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
		
		CHANGE_TM_CPS_TO_TM_PPS
		tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_CNTRL_CABLE_INTERLCK, el), fp_end );
		}
	    else
		{
		p_error (MISSING_TOK, cur_lex_txt (get_tok()), "'ha' or 'controller'");
		}
	    

	    }
	else if (found_id("fi"))
	  {
	    need_id("compensation");
	    need_id("table");
	    need_id("row");
	    el = tsc_get_el(word_typ, DEFAULT_TC);                 
	    need_id("col");
	    tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
	    need(K_TO);
	    tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
	    CHANGE_TM_CPS_TO_TM_PPS;
	    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_FI_COMP_TABLE, el), fp_end );
	  }
	else if (found_id("force"))
	  {
	    need_id("base");
	    need(K_TO);
	    el = tsc_get_el(word_typ, DEFAULT_TC);
	    CHANGE_TM_CPS_TO_TM_PPS;
	    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_FORCE_BASE, el), fp_end );
	  }
    else if (found_id("interrupts"))
      {
        need_id("logmsg");
        need(K_TO);                
        el = tsc_get_el(word_typ, DEFAULT_TC);
        CHANGE_TM_CPS_TO_TM_PPS;
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_SET_LOGMSG, el), fp_end );
      }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'status', 'chan', 'fpga', 'trigger', 'sequencer', 'alarm', 'fi', 'force' or 'interrupts' or 'nominal' ");
        }
/* ... SET PPS MAX... */
    else if (found_id("max"))
        {
        /* ... STORED STATE TO <wexpr> ... */
        if (found_id("stored"))
            {
            need_id("state");
            need(K_TO);
            el = tsc_get_el(word_typ, DEFAULT_TC);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(TM_ALLOT_SS, el), fp_end);
            }
        /* ... LOCAL VARIABLE TO <wexpr>... */
        else if (found(K_LOCAL))
            {
            need_id("variable");
            need(K_TO);
            el = tsc_get_el(word_typ, DEFAULT_TC);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(PPS_SET_MAX_LCL_VAR, el), fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'stored' or 'local'");
        }

/* ... SET PPS LOCAL VARIABLE <wexpr> SIZE TO <wepxr> */
    else if (found_id("indexed"))
        {
        need(K_LOCAL);
        need_id("variable");
        need_id("size");
        need(K_TO);
        tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
	CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(PPS_SET_LCL_VAR_DEPTH, el),
            fp_end);
        }

/* ... SET PPS CHAN <lst_set_or_word_expr>... */
    else if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {

	/* .. measure v filter on/off */
	/* .. measure i filter on/off */
	if (found(K_MEASURE))
	    {
	    filter_mode = PPS_FILTER_DEFAULT;
	    
	    if (found_id("v"))
		{
		need_id("filter");
		if (found_id("on"))
		    filter_mode = PPS_V_FILTER_ON;
		else if (found_id("off"))
		    filter_mode = PPS_V_FILTER_OFF;
		else
		    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
			     "'on', or 'off'");
		}
	    else if (found_id("i"))
		{
		need_id("filter");
		if (found_id("on"))
		    filter_mode = PPS_I_FILTER_ON;
		else if (found_id("off"))
		    filter_mode = PPS_I_FILTER_OFF;
		else
		    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
			     "'on', or 'off'");
		}
	    else
		{
		p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
			 "'v', or 'i'");
		}

	    el = fill_int_elist(ST_WORD, filter_mode);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fill_fp(PPS_SET_FILTER_MODE, el), fp_end);

	    }
        /* ... VOLTAGE LOOP FOR MINIMUM ... */
	else if (found_id("voltage"))
            {
            op_code = PPS_SET_CHAN_VLOOP;
            operand = 0;

            need_id("loop");
            need(K_FOR);

            if (found_id("vcc"))
                {
                operand = PPS_VCC_MODE;
                need(K_MODE);
                }
            else if (found_id("min")||found_id("minimum"))
                {
                if (   (found_id("rise")      && found_id("time") && (operand = PPS_MIN_RISE_TIME))
                    || (found_id("settling")  && found_id("time") && (operand = PPS_MIN_SETTLING_TIME))
                    || (found_id("overshoot")                     && (operand = PPS_MIN_OVERSHOOT)))
                    {
                    ;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'rise time', 'settling time' or 'overshoot'");

                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'minimum' or 'vcc'");

            tsc_fill_and_append_int_el(&el, ST_WORD, operand);

            need_id("with");
            need_id("cap");
            need(K_LOAD);
            need(K_OF);
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

            fp = tsc_build_fp(PPS_SET_CHAN_VLOOP_WITH_CAPL, el);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
            }
        /* ... CURRENT LOOP [FOR MINIMUM ...] */
        else if (found_id("current"))
            {
            need_id("loop");

            op_code = PPS_SET_CHAN_ILOOP;

            need(K_FOR);

            if ((!found_id("min"))&&(!found_id("minimum")))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'min' or 'minimum'");

            if (found_id("res")||found_id("resistance"))
                need(K_LOAD);
            else if (found(K_LOAD))
                ;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'resistance' or 'load'");

            need(K_OF);
            r_load  = tsc_get_el(float_typ, DEFAULT_TC);

            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_CHAN_ILOOP_RMIN);
            tsc_append_el(&el, r_load);
            fp = tsc_build_fp(op_code, el);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
            }
	else if (found_id("cap"))
            {
            need(K_LOAD);
            operand = 0;
            if (found_id("t1")) {
               tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
               operand |= PPS_LOAD_COMP_T1;
            }
            if (found_id("t2")) {
               operand |= PPS_LOAD_COMP_T2;
               if (found_id("dc")) {
                  operand |= PPS_LOAD_COMP_T2_DC;
	       } else {
                  tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
	       }
            }
            if (found_id("gain")) {
               tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
               operand |= PPS_LOAD_COMP_GAIN;
            }
            if (found_id("ltx_internal_use_only")) {
               need_id("cal_cap");
               need_id("on");
               operand |= PPS_LOAD_COMP_CAL_CAP_ON;
            }

            tsc_fill_and_append_int_el(&el_r, ST_WORD, operand);
            tsc_append_el(&el_r, el);
            fp = tsc_build_fp(PPS_SET_CHAN_ECPS_LOAD_COMP, el_r);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
            }
        /* ...CLAMPS TO .... */
        else if (found_id("clamps"))
            {
            need(K_TO);
            need_id ("vmax");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

            need_id ("vmin");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

            need_id ("imax");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

            if ( found_id("imin"))
                {
                tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                }
            else if (!found(L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'imin' or 'end of line'");
            else
                tsc_fill_and_append_int_el(&el, ST_LWORD, TM_EOAP * 0x10001);

            fp = tsc_build_fp(PPS_SET_CHAN_CLAMPS, el);

            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
            }
        /* ... TO  CONTINUOUS | PULSE ... */
        else if (found(K_TO))
            {
            op_code = operand = 0;
        /* SET PPS CHAN <wsl> TO FI | FV ... */
            if ((found_id("fi") && (operand = PPS_FI_STMT))
                ||   (found_id("fv") && (operand = PPS_FV_STMT)) )
                {
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el(&el, ST_LWORD, 0); /* the size, 0 == scaler */
                if ( found_id("no"))
                    {
                    need_id ("hold");
                    operand |= PPS_F_STMT_NO_HOLD;
                    if ( found_id("max"))
                        {
                        operand |= PPS_F_STMT_MAX;
                        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                        if (found_id("ltx_internal_use_only"))
                            {
                            need_id ("compensation");
                            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                            need_id("delay");
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            operand |= PPS_F_STMT_LW_COMP;
                            }
                        else if (found(K_MEASURE))
                                operand |= PPS_F_STMT_MEAS;
                        else if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'measure', 'end of line', or 'ltx_internal_use_only'");
                        }
                    else if (found_id("ltx_internal_use_only"))
                        {
                        need_id ("compensation");
                        tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                        need_id("delay");
                        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                        operand |= PPS_F_STMT_LW_COMP;
                        }
                    else if (found(K_MEASURE))
                        operand |= PPS_F_STMT_MEAS;
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'max', 'measure', 'end of line', or 'ltx_internal_use_only'");
                    }
                else if ( found_id("max"))
                    {
                    operand |= PPS_F_STMT_MAX;
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                    if (found_id("ltx_internal_use_only"))
                        {
                        need_id ("compensation");
                        tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                        need_id("delay");
                        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                        operand |= PPS_F_STMT_LW_COMP;
                        }
                    else if (found(K_MEASURE))
                            operand |= PPS_F_STMT_MEAS;
                    else if (!found(L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'measure', 'end of line', or 'ltx_internal_use_only'");
                    }
                else if (found_id("ltx_internal_use_only"))
                    {
                    need_id ("compensation");
                    tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                    need_id("delay");
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                    operand |= PPS_F_STMT_LW_COMP;
                    }
                else if (found(K_MEASURE))
                    operand |= PPS_F_STMT_MEAS;
                else if (!found(L_EOL))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'max', 'no', 'measure', 'end of line', or 'ltx_internal_use_only'");

                if ( operand & PPS_F_STMT_MEAS )
                    {
                    if (   ( found_id("ms") && (op_code = PPS_F_STMT_MEAS_MS))
                        || ( found_id("v")  && (op_code = PPS_F_STMT_MEAS_V))
                        || ( (!(operand & PPS_FI_STMT)) && found_id("i")  && (op_code = PPS_F_STMT_MEAS_I)))
                        {
                        operand &= ~PPS_F_STMT_MEAS;
                        operand |= op_code;
                        if (   ((operand & (PPS_FI_STMT|PPS_F_STMT_MEAS_I)) != (PPS_FI_STMT|PPS_F_STMT_MEAS_I))
                            && ((operand & (PPS_FV_STMT|PPS_F_STMT_MEAS_V)) != (PPS_FV_STMT|PPS_F_STMT_MEAS_V))
                            && found_id("max"))
                            {
                            operand |= (op_code << 1);
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            if ( found_id("ltx_internal_use_only"))
                                {
                                need_id ("compensation");
                                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                                need_id("delay");
                                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                operand |= PPS_F_STMT_LW_COMP;
                                }
                            else if ((!(operand & PPS_FI_STMT)) && found(K_MEASURE))
                                operand |= PPS_F_STMT_MEAS;
                            else if (!found(L_EOL))
                                {
                                if (operand & PPS_F_STMT_MEAS_I)
                                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                        "'compensation', 'max', or 'end of line'");
                                else
                                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                        "'end of line'");
                                }
                            }
                        else if (((operand & PPS_FI_STMT) && (op_code == PPS_F_STMT_MEAS_V))
                               ||(operand & PPS_F_STMT_MEAS_I)
                               ||(op_code == PPS_F_STMT_MEAS_I)
                               ||(op_code == PPS_F_STMT_MEAS_MS))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'max'");
                        else if ((!(operand & PPS_FI_STMT)) && found(K_MEASURE))
                            operand |= PPS_F_STMT_MEAS;
                        else if ( found_id("ltx_internal_use_only"))
                            {
                            need_id ("compensation");
                            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                            need_id("delay");
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            operand |= PPS_F_STMT_LW_COMP;
                            }
                        else if (found(L_EOL))
                            ;
                        else if (    ((operand & (PPS_FI_STMT|PPS_F_STMT_MEAS_I)) != (PPS_FI_STMT|PPS_F_STMT_MEAS_I))
                                 && ((operand & (PPS_FV_STMT|PPS_F_STMT_MEAS_V)) != (PPS_FV_STMT|PPS_F_STMT_MEAS_V)))
                            {
                            if (operand & PPS_FI_STMT)
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation', 'max', or 'end of line'");
                            else
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'measure', 'compensation', 'max', or 'end of line'");
                            }
                        else if (operand & PPS_F_STMT_MEAS_I)
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation', or 'end of line'");
                        else
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'measure', 'compensation', or 'end of line'");
                        }
                    else if (operand & PPS_FI_STMT)
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ms' or 'v'");
                    else if (operand & PPS_FV_STMT)
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'i'");
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'i', 'ms', or 'v'");

                    if ( operand & PPS_F_STMT_MEAS )
                        {
                        need_id("i");
                        operand |= PPS_F_STMT_MEAS_I;
                        if ((operand & PPS_FV_STMT) && found_id("max"))
                            {
                            operand |= PPS_F_STMT_MEAS_I_MAX;
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            if ( found_id("ltx_internal_use_only"))
                                {
                                need_id ("compensation");
                                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                                need_id("delay");
                                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                                operand |= PPS_F_STMT_LW_COMP;
                                }
                            else if (!(found(L_EOL)))
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation', 'max', or 'end of line'");
                            }
                        else if ( found_id("ltx_internal_use_only"))
                            {
                            need_id ("compensation");
                            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                            need_id("delay");
                            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                            operand |= PPS_F_STMT_LW_COMP;
                            }
                        else if (!(found(L_EOL)))
                            {
                            if (operand & PPS_FV_STMT)
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation', 'max', or 'end of line'");
                            else
                                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'compensation' or 'end of line'");
                            }
                        }
                    else if ( found_id("ltx_internal_use_only"))
                        {
                        need_id ("compensation");
                        tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
                        need_id("delay");
                        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                        operand |= PPS_F_STMT_LW_COMP;
                        }
                    else if ( operand & PPS_F_STMT_MEAS_I )
                        {
                        if (!found(L_EOL))
                            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'ltx_internal_use_only' or 'end of line'");
                        }
                    else if (!(found(L_EOL)))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ltx_internal_use_only' or 'end of line'");
                    }

                tsc_fill_and_append_int_el(&el_r, ST_LWORD, operand);

                tsc_append_el(&el_r, el);
                fp = tsc_build_fp(PPS_SET_CHAN_FVI_MODE, el_r);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_event, fp_end);
                }
            else if (found(K_MEASURE))
                {
                if ( found_id("iddq"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_IDDQ_MODE);
                else if ( found_id("normal"))
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_I_NORMAL_MODE);
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'iddq' or 'normal'");
                need (K_MODE);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_SET_PULS_CONT_MODE, el), fp_end);
                }
            else if ( s->typ.write_ap.device != TM_PPS )
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'fi', 'fv', 'measure'");
            else if (((found_id("pps") &&                    (operand = PPS_PULSE_MODE)))
                  || ((found_id("cps") && need_id("only") && (operand = PPS_CONTINUOUS_MODE))))
                {
                need (K_MODE);
                tsc_fill_and_append_int_el(&el, ST_WORD, operand);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_SET_PULS_CONT_MODE, el), fp_end);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'fi', 'fv', 'pps', 'cps only', or 'measure'");
            }
	else if ( found_id ("gas") )
	  {
	    need_id("gauge");
	    need(K_TO);

	    /** read in the gas gauge level voltage **/
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

	    /** send the action packet to PPS **/
	    tsc_build_write_ap(s, 
			       (E_LIST *)NULL, 
			       fp_dev, 
			       fp_chan, 
			       tsc_build_fp(PPS_SET_GAS_GAUGE, el), 
			       fp_end);
	  }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'clamps', 'voltage', 'current', 'gas', 'measure' or 'to' or 'cap'");
        }
/* ... SET PPS FLAG HIGH | LOW */
    else if (found_id("flag"))
        {
        operand = 0;
        if (   (found_id("high") && (operand = PPS_FLAG_HIGH))
            || (found_id("low")  && (operand = PPS_FLAG_LOW )) )
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, operand);
            fp = tsc_build_fp(PPS_SET_FLAG, el);
#ifdef PPS_PHASE_2
            fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
            CHANGE_TM_CPS_TO_TM_PPS
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_event, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'high' or 'low'");

        }
/* ... SET PPS CBITS TO <set_expr> */
    else if (found_id("cbits"))
        {
        need(K_TO);
        fp = tsc_build_fp(PPS_SET_CBITS, (E_LIST *)NULL);
        /****** fill_fp(cbits_list) ********/
        fp_chan = tsc_parse_ch_expr(set_list_typ, PPS_MAX_CHAN, PPS_CH_WORD_NGRP,
                    PPS_CH_SET_NGRP, PPS_CH_CLIST_NGRP, PPS_CH_VLIST_NGRP);

#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_event, fp_end);
        }

/* ... SET PPS SEQUENCER ... */
    else if (found_id("sequence")||found_id("sequencer"))
        {
    /* ...TO WAIT FOR <fexpr> SECONDS */
        if (found(K_WAIT))
            {
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
            if ( found ( O_COMMA ) )
                {
                need(K_WAIT);
                need(K_FOR);
                if ( found_id("ltx_internal_use_only"))
                    {
                    need_id("ext");
                    need_id("trigger");
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_EXT_TRIGGER);
                    }
                else if ( found_id("pm"))
                    {
                    need_id("clk");
                    need_id("line");
                    tsc_fill_and_append_int_el(&el, ST_WORD, PPS_PM_CLK_SET);

                    parse_pm_data(&el_size, &el_r);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'pm' or 'ltx_internal_use_only'");

                if (found_id("high"))
                    {
                    if (found(K_TO))
                        {
                        need_id("low");
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_HIGH_TO_LOW);
                        }
                    else if (found(L_EOL))
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_HIGH);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'to' or 'end of line'");
                    }
                else if (found_id("low"))
                    {
                    if (found(K_TO))
                        {
                        need_id("high");
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_LOW_TO_HIGH);
                        }
                    else if (found(L_EOL))
                        tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_LOW);
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'to' or 'end of line'");
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'high', 'low', 'high to low', or 'low to high'");

                tsc_append_el(&el, el_size);

                fp = tsc_build_fp(PPS_SET_SEQ_WAIT_TRIG, el);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            else if (!found(L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "',' or 'end of line'");
            else
                {
                fp = tsc_build_fp(PPS_SET_SEQ_WAIT, el);

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            }
    /* ...TRACE ON | OFF */
        else if (found_id("trace"))
            {
            operand = 0;
            if (found_id("on"))
                {
                fp = tsc_build_fp(PPS_SET_SEQ_TRACE,
                        tsc_fill_int_el( ST_WORD, PPS_TRACE_ON));

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            else if (found_id("off"))
                {
                fp = tsc_build_fp(PPS_SET_SEQ_TRACE,
                        tsc_fill_int_el( ST_WORD, PPS_TRACE_OFF));

                CHANGE_TM_CPS_TO_TM_PPS
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'on' or 'off'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'wait' or 'trace'");

        }
    /* ...GLOBAL LIMITS TO .... */
    else if (found(K_GLOBAL))
        {
        need_id ("limits");
        need(K_TO);
        need_id ("vmax");
        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

        need_id ("vmin");
        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

	if ( CPS_ENABLE_CMD == enable )
	  {
	    p_error (GENERIC, "cps does not support setting of global limits for power supply rails");
	  }

	fp = tsc_build_fp(PPS_SET_GLOBAL_LIMITS, el);
	tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
	}
    else
      {
	if ( CPS_ENABLE_CMD == enable )
	  {
	    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
		     "'indexed','max','chan','pin','flag','cbits','sequencer', or 'ltx_internal_use_only'");
	  }
	else
	  {
	    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
		     "'indexed','global','max','chan','pin','flag','cbits','sequencer', or 'ltx_internal_use_only'");
	  }
      }
    }

/* -h-  VOID pps_start_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          start pps sequence <wexpr> [loop <wexpr>] [at event <wexpr>]       :
 *                                                                             :
 *SYN:USR: start pps triggered measure |v   | on |chan <listexpr>   | ...   
 *SYN:USR:                             |i   |    |chan <setexpr>    |       
 *SYN:USR:                             |v_i |    |chan <wexpr>      |       
 *SYN:USR:                             |ms  |    |pin  <pinexpr>    |                           
 *SYN:USR:                             |ms_i|    |pin  <pinlistexpr>|                           
 *SYN:USR:                                                                 
 *SYN:USR:     ... |average <wexpr> sampled every <fexpr> when           | ...    
 *SYN:USR:         |indexed for <wexpr> points sampled every <fexpr> when|      
 *SYN:USR:         |when                                                 |        
 *SYN:USR: 
 *SYN:USR:     ... pm clk line <setexpr> |high [to low ]|
 *SYN:USR:                               |low  [to high]|
 *SYN:USR: 
 *SYN:USR: 
 *SYN:USR:  start pps |sequence | |<wexpr>  |  [loop <wexpr>]      
 *SYN:USR:            |sequencer| |<strexpr>|         
 *SYN:USR: 
 *SYN:USR:         
 *SYN:USR: 
 *SYN:USR: 
 *SYN:LTX: start pps triggered measure |v   | on |chan <listexpr>   | ...        
 *SYN:LTX:                             |i   |    |chan <setexpr>    |            
 *SYN:LTX:                             |v_i |    |chan <wexpr>      |            
 *SYN:LTX:                             |ms  |    |pin  <pinexpr>    |                                
 *SYN:LTX:                             |ms_i|    |pin  <pinlistexpr>|                                
 *SYN:LTX:                                                                      
 *SYN:LTX:   ... |average <wexpr> sampled every <fexpr> when           | ...          
 *SYN:LTX:       |indexed for <wexpr> points sampled every <fexpr> when|          
 *SYN:LTX:       |when                                                 |          
 *SYN:LTX:     
 *SYN:LTX:   ... ltx_internal_use_only ext trigger |high [to low ]|     
 *SYN:LTX:                                         |low  [to high]|
 *SYN:LTX:     
 *SYN:LTX:     
 *SYN:LTX: start pps sequence |<wexpr>  | ltx_internal_use_only no fifo read ...
 *SYN:LTX:                    |<strexpr>|                                        
 *SYN:LTX:     
 *SYN:LTX:          ... [loop <wexpr>] 
 *SYN:LTX:     
 *
 *.............................................................................:
 */
VOID pps_start_stmts (STMT *s)
    {
    FP_LIST *fp_chan   = NULL;
    FP_LIST *fp_event  = NULL;
    E_LIST  *el        = NULL;
    E_LIST  *seq_id    = NULL;
    E_LIST  *el_pm     = NULL;
    E_LIST  *el_pm_set = NULL;
    WORD     op_code;
    WORD     meas_type  = PPS_SINGLE_MEAS;
    LWORD    operand;
/* start cps triggered measure | v | on chan <wsl> [ average <w_expr> sampled every <f_expr> ] when pm clk line <set_expr> | high |
                               | i |               [ indexed for <w_expr> points sampled every <f_expr> ]                  | low  |
*/

/* ... START PPS SEQUENCE <wexpr> ... */
    
    if (found_id("triggered"))
        {
        need(K_MEASURE);
        if ( (found_id("i")    && (operand = PPS_MEASURE_AMPS ))
          || (found_id("v")    && (operand = PPS_MEASURE_VOLTS ))
          || (found_id("v_i")  && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS ))
          || (found_id("ms")   && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_MS ))
          || (found_id("ms_i") && (operand = PPS_MEASURE_VOLTS | PPS_MEASURE_AMPS | PPS_MEASURE_MS )))
            ;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'v', 'i', 'v_i', 'ms', or 'ms_i'");

        need_id("on");
        if (!( parse_chan_or_pin ( &fp_chan ) ))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'chan' or 'pin'");

        if (found_id("average"))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, operand | PPS_MEASURE_AVERAGE);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            need_id("sampled");
            need_id("every");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
            need_id("when");
            }
        else if (found_id("indexed"))
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, operand | PPS_MEASURE_INDEXED_FOR);
            need(K_FOR);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            need_id("points");
            need_id("sampled");
            need_id("every");
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
            need_id("when");
            }
        else if (found_id("when"))
            tsc_fill_and_append_int_el(&el, ST_WORD, operand | PPS_SINGLE_MEAS);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'average', 'indexed', or 'when'");

        if ( found_id("ltx_internal_use_only"))
            {
            need_id("ext");
            need_id("trigger");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_EXT_TRIGGER);
            }
        else if ( found_id("pm"))
            {
            need_id("clk");
            need_id("line");
            tsc_fill_and_append_int_el(&el, ST_WORD, PPS_PM_CLK_SET);

            parse_pm_data(&el_pm_set, &el_pm);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'pm' or 'ltx_internal_use_only'");

        if (found_id("high"))
            {
            if (found(K_TO))
                {
                need_id("low");
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_HIGH_TO_LOW);
                }
            else if (found(L_EOL))
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_HIGH);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'to' or 'end of line'");
            }
        else if (found_id("low"))
            {
            if (found(K_TO))
                {
                need_id("high");
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_LOW_TO_HIGH);
                }
            else if (found(L_EOL))
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLAG_LOW);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'to' or 'end of line'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'high' or 'low'");

        tsc_append_el(&el, el_pm_set);

        CHANGE_TM_CPS_TO_TM_PPS

#ifdef OBSOLETE
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan,
            tsc_build_fp(PPS_START_TRIG_MEAS_CHAN_X, el), fp_end);
#else
        fill_ap_vd_wrt(s,
	               4,
	               fp_dev,
	               fp_chan,
	               tsc_build_fp(PPS_START_TRIG_MEAS_CHAN_X, el),
	               fp_end);
#endif

        }
    else if (found_id("sequence")||found_id("sequencer"))
        {
        seq_id = tsc_get_el(word_str_typ, DEFAULT_TC);

#ifdef SEQ_USING
/* ... [USING STATE <wexpr> | NO STATE] ... */
        if (found_id("using"))
            {
            if (found_id("state"))
                tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            else if (found_id("no"))
                {
                need_id("state");PPS_START_TRIG_MEAS_CHAN_X
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_NO_STATE);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'state' or 'no'");
            }
#endif

        if (found_id("ltx_internal_use_only"))
            {
            need_id("no");
            need_id("fifo");
            need(K_READ);
            op_code = PPS_START_NO_FIFO_READ;
            }
        else
            op_code = 0;

/* ... [LOOP <wexpr>] ... */
        if (found_id("loop"))
            el = tsc_get_el(word_typ, DEFAULT_TC);
        else if (!found(L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'loop' or 'end of line'");
        else
            el = tsc_fill_int_el( ST_WORD, 1);

        if ( seq_id->expr->typ.base_typ == ST_WORD )
            op_code |= PPS_WORD_SEQ_LABEL;
        else if (seq_id->expr->e_type == L_SCON)
            op_code |= PPS_TEXT_SEQ_LABEL;
        else
            {
            op_code |= PPS_VD_TEXT_SEQ_LABEL;
            seq_id->flags = VD_DATA;
            }

        tsc_fill_and_append_int_el(&el, ST_WORD, op_code);

        tsc_append_el(&el, seq_id);

#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_START_SEQUENCE, el), fp_event, fp_end);
        }
    else
        p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'triggered' or 'sequence'");

    }

/* -h-  VOID pps_stop_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          stop pps sequence [at event <wexpr>]                               :
 *                                                                             :
 *SYN:USR: stop pps sequence     
 *SYN:USR: 
 *
 *.............................................................................:
 */
VOID pps_stop_stmts (STMT *s)
    {
    FP_LIST *fp_event = NULL;
    E_LIST  *el       = NULL;

/* ... STOP PPS SEQUENCE [ AT EVENT <wexpr> */
    NEED_SEQUENCE

#ifdef PPS_PHASE_2
    fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_STOP_SEQUENCE, el), fp_event, fp_end);
    }

/* -h-  VOID pps_store_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          store pps ---> state <wexpr> [at event <wexpr>]                    :
 *                     \-> cal factor |dble_flt_word_lword_expr> into <wexpr>  :
 *                                                                             :
 *SYN:USR: store pps state <wexpr>   
 *SYN:USR: 
 *SYN:LTX: store pps ltx_internal_use_only chan |<listexpr>| ...      
 *SYN:LTX:                                      |<setexpr> |
 *SYN:LTX:                                      |<wexpr>   |
 *SYN:LTX:                                          
 *SYN:LTX:          ... |pmpc snum                  <farray> cal factors into driver|
 *SYN:LTX:              |pmpc                       <farray> cal factors into driver|
 *SYN:LTX:              |pmpc                       <farray> cal factors into driver|
 *SYN:LTX:              |head dvm                   <farray> cal factors into driver|
 *SYN:LTX:              |head amp                   <farray> cal factors into driver|
 *SYN:LTX: -- Remove comment below once "Invalid array size: Quiescent Settings
 *SYN:LTX: -- require size of 16" error corrected
 *SYN:LTX: --           |quiescent current settings <farray>             into driver|   
 *SYN:LTX:     
 *SYN:OBSOLETE: store pps cal factor |<dexpr>| into <wexpr>
 *SYN:OBSOLETE:                      |<fexpr>|
 *SYN:OBSOLETE:                      |<wexpr>|
 *SYN:OBSOLETE:                      |<lexpr>|
 *SYN:OBSOLETE:
 *
 *.............................................................................:
 */
VOID pps_store_stmts (STMT *s)
    {
    FP_LIST           *fp_event = NULL;
    FP_LIST           *fp_chan  = NULL;
    E_LIST            *el       = NULL;
    E_LIST            *cal_factor;
   ePPS_CAL_HEAD_RAIL  cal_head_rail;

/* ... STORE PPS STATE <wexpr> [AT EVENT <wexpr>] */
    if (found_id("state"))
        {
        tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
/*        el = el;*/
        tsc_fill_and_append_int_el(&el, ST_WORD, 0);    /* system stored state compatibility */
#ifdef PPS_PHASE_2
        fp_event = tsc_parse_at_event(PPS_AT_EVENT, &pps_opt);
#endif

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(TM_STORE_STATE, el), fp_event, fp_end);
        }
/* ... STORE PPS CAL FACTOR <w_lw_flt_array> into <wexpr> */
    else if (found_id("ltx_internal_use_only"))
        {
        need_id("chan");
        fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);

        if (found_id("pmpc"))
            {
            if (found_id("snum"))
                cal_head_rail = PPS_PMPC_SNUM_CALS;
            else if (found(O_QUESTION))
                {
                back_tok ( O_QUESTION );
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'snum' or word or float array");
                }
            else
                cal_head_rail = PPS_PMPC_CALS;
            }
        else if (found_id("head"))
            {
            if (found_id("dvm"))
                cal_head_rail = PPS_HEAD_DVM_CALS;
            else if (found_id("amp"))
                cal_head_rail = PPS_HEAD_AMP_CALS;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'amp' or 'dvm'");
            }
        else if (found_id("quiescent"))
            {
            need_id ("current");
            need_id ("settings");
            cal_head_rail = PPS_QUIESCENT_SETTINGS;           
            }    
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'head','pmpc' or 'quiescent'");

        tsc_fill_and_append_int_el(&el, ST_WORD, cal_head_rail);

        if ( PPS_QUIESCENT_SETTINGS == cal_head_rail )
            {
            /** just one dimensional array **/
            if ( fp_chan->opcode == PPS_CH_WORD )
                {
                cal_factor = tsc_get_el(flt_wrd_anydim_typ, DEFAULT_TC);

		// this is poor practice, but it is hardcoded for now
		if ( cal_factor->expr->typ.dim->hi != (LCOUNT)16 )       
		  {
		    p_error ((LCOUNT)GENERIC, "Invalid array size : Quiescent Settings require array size of 16");
		  }

                tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->hi*cal_factor->expr->typ.dim->size);
                }
            else
                {
                cal_factor = tsc_get_el(flt_wrd_anydim_typ, DEFAULT_TC);
                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->hi);
                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->size);
                }
            }
        else 
            {
            if ( fp_chan->opcode == PPS_CH_WORD )
                {
                if ( cal_head_rail == PPS_HEAD_DVM_CALS )
                    cal_factor = tsc_get_el(std_flt_array_typ, DEFAULT_TC);
                else
                    cal_factor = tsc_get_el(flt_wrd_anydim_typ, DEFAULT_TC);

                tsc_fill_and_append_int_el(&el, ST_LWORD, 0);
                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->hi*cal_factor->expr->typ.dim->size);
                }
            else   
                {
                if ( cal_head_rail == PPS_HEAD_DVM_CALS )
                    cal_factor = tsc_get_el(std_flt_array_typ, DEFAULT_TC);
                else
                    cal_factor = tsc_get_el(flt_wrd_anydim_typ, DEFAULT_TC);

                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->hi);
                tsc_fill_and_append_int_el(&el, ST_LWORD, cal_factor->expr->typ.dim->size);
                }
            }

        switch(cal_factor->expr->typ.base_typ)
            {
            case ST_FLOAT:
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_FLOAT_ARRAY_VAL);
                break;
            case ST_WORD:
                tsc_fill_and_append_int_el(&el, ST_WORD, PPS_WORD_ARRAY_VAL);
                break;
            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'float' or 'word' array");
                break;
            }
        cal_factor->flags = VD_DATA;
        tsc_append_el(&el, cal_factor);

        if ( PPS_QUIESCENT_SETTINGS != cal_head_rail )
            {
            need_id("cal");
            need_id("factors");
            }
        need_id("into");
        need_id("driver");

        CHANGE_TM_CPS_TO_TM_PPS
#ifdef OBSOLETE
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_STORE_CAL_FACTOR, el), fp_end);
#else
        fill_ap_vd_wrt(s,
	               4,
	               fp_dev,
	               fp_chan,
	               tsc_build_fp(PPS_STORE_CAL_FACTOR, el),
	               fp_end);
#endif
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'state', 'cal', or 'ltx_internal_use_only'");
    }

/* -h-  VOID pps_write_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          write pps cal factors                                              :
 *                                                                             :
 *SYN:USR: 
 *SYN:USR: 
 *SYN:LTX: write pps ltx_internal_use_only chan |<listexpr>|  ...  
 *SYN:LTX:                                      |<setexpr> | 
 *SYN:LTX:                                      |<wexpr>   | 
 *SYN:LTX:                                                   
 *SYN:LTX:     
 *SYN:LTX:        ... |pmpc + snum cal    factors| into eeprom 
 *SYN:LTX:            |head amp + dvm cal factors|       
 *SYN:LTX:            |cal                factors|       
 *SYN:LTX:            |quiescent current settings|
 *SYN:LTX:         
 *
 *.............................................................................:
 */
VOID pps_write_stmts (STMT *s)
    {
    FP_LIST           *fp_chan;
    E_LIST            *el = NULL;
   ePPS_CAL_HEAD_RAIL  cal_head_rail;

/* ... WRITE PPS CAL FACTORS DAY */
    need_id("ltx_internal_use_only");
    need_id("chan");
    fp_chan = tsc_parse_ch_expr(chid_typ, PPS_MAX_CHAN, PPS_CH_WORD,
                        PPS_CH_SET, PPS_CH_CLIST, PPS_CH_VLIST);

    if (found_id("pmpc"))
        {
        if (found(O_PLUS))
            {
            cal_head_rail = PPS_ALL_PMPC_CALS;
            need_id("snum");
            need_id("cal");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'+' or 'id'");
        }
    else if (found_id("head"))
        {
        cal_head_rail = PPS_ALL_HEAD_AMP_CALS;
        need_id("amp");
        need( O_PLUS );
        need_id("dvm");
        need_id("cal");
        }
    else if (found_id("cal"))
        cal_head_rail = PPS_ALL_CALS;
    else if (found_id("quiescent"))
    {
      need_id("current");
      need_id("settings");
      cal_head_rail = PPS_QUIESCENT_SETTINGS;
    }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'cal', 'head', 'pmpc' or 'quiescent'");
    tsc_fill_and_append_int_el(&el, ST_WORD, cal_head_rail);

    if ( PPS_QUIESCENT_SETTINGS != cal_head_rail )
      {
	need_id("factors");
      }

    need_id("into");
    need_id("eeprom");

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_WRITE_CAL_FACTORS, el), fp_end);
    }

/* -h-  VOID pps_enable_disable_stmts (s, enable) ..............................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          | enable  | | pps | ltx_internal_use_only over range mode          :
 *          | disable | | cps |                                                :
 *                                                                             :
 *SYN:USR: 
 *SYN:USR: 
 *SYN:LTX: |enable | pps ltx_internal_use_only |extended range mode      | 
 *SYN:LTX: |disable|                           |alarms                   |
 *SYN:LTX:                                     |raw measurements         |
 *SYN:LTX:                                     |i share changes          |
 *SYN:LTX:                                     |i limit dac changes      |
 *SYN:LTX:                                     |loop compensation changes|
 *SYN:LTX:                                     |cap comp changes         |
 *SYN:LTX:                                     |quiescent dac changes    |
 *SYN:LTX:                                     |safety interlocks        |
 *SYN:LTX:                                     |alarm int                |
 *SYN:LTX:                                     |fault int                |
 *SYN:LTX:                                     |interrupts               |
 *SYN:LTX:                                     |hardware fault protection|
 *SYN:LTX:                                     |reg_21 changes           |
 *SYN:LTX:                                     |reg_2e changes           |
 *SYN:LTX:                                     |temperature fault        |
 *SYN:LTX:                                     
 *SYN:LTX:     
 *
 *.............................................................................:
 */
VOID pps_enable_disable_stmts (STMT *s, ePPS_ENABLE_CMD enable)
    {
    E_LIST         *el      = NULL;

    need_id("ltx_internal_use_only");
    if (found_id("extended"))
        {
        need_id("range");
        need (K_MODE);

        tsc_fill_and_append_int_el(&el, ST_WORD, enable);/* ePPS_HV_MODE */
        }
    else if (found_id("alarms"))
        {
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_ALARMS);
        }
    else if (found_id("raw"))
        {
        need_id("measurements");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_RAW);
        }
    else if (found_id("i"))
        {
         if (found_id("share"))
            {
            need_id("changes");
            tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_ISHARE);
            }
        else if (found_id("limit"))
            {
            need_id("dac");
            need_id("changes");
            tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_I_LIMIT_DAC);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'limit' or 'share'");
        }
    else if (found_id("loop"))
        {
        need_id("compensation");
        need_id("changes");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_CAP_COMP);
        }
    else if (found_id("cap"))
        {
        need_id("comp");
        need_id("changes");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_CAP_COMP);
        }
    else if (found_id("reg_2e") || found_id("reg_2E"))
        {
	need_id("changes");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_CAP_COMP);
	}
    else if (found_id("reg_21"))
      {
	need_id("changes");
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_FVI_MI_RNG_REG);
      }
    else if (found_id("quiescent"))
        {
        need_id("dac");
        need_id("changes");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_QUIESC_DAC);
        }
    else if (found_id("safety"))
        {
        need_id("interlocks");
        tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_INTERLOCK);
        }
    else if (found_id("alarm"))
	{
	need_id("int");
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_ALARM_INT);
	}
    else if (found_id("fault"))
	{
	need_id("int");
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_FAULT_INT);
	}
    else if (found_id("interrupts"))
	{
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_ALARM_INT | EN_DISABLE_FAULT_INT);
	}
    else if (found_id("hardware"))
	{
	need_id("fault");
	need_id("protection");
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_HW_FAULT);
	}
    else if (found_id("temperature"))
	{
	need_id("fault");
	tsc_fill_and_append_int_el(&el, ST_WORD, enable | EN_DISABLE_TEMP_FAULT);
	}
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'alarms', 'extended', 'i', 'loop', 'quiescent', 'raw', 'safety', 'alarm', 'fault', 'interrupts', 'reg_21', 'reg_2e', 'hardware' or 'temperature'");

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_ENABLE_DISABLE, el), fp_end);
    }

/* -h-  VOID pps_wait_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          wait for pps sequence timeout <fexpr> into <bool_var>              :
 *          wait for pps chan <wsl> recharge [ to <fexpr> ][ timeout <fexpr> ] :
 *                                                                             :
 *
 *SYN:USR: wait for pps sequence[r] timeout <fexpr> into <boolvar>
 *SYN:USR: 
 *SYN:USR: wait for pps |chan <listexpr>   | to recharge [to <fexpr>] timeout <fexpr> into <boolvar>
 *SYN:USR:              |chan <setexpr>    |                               
 *SYN:USR:              |chan <wexpr>      |
 *SYN:USR:              |pin  <pinexpr>    |
 *SYN:USR:              |pin  <pinlistexpr>|
 *SYN:USR:          
 *SYN:USR:    
 *
 *.............................................................................:
 */
VOID pps_wait_stmts (STMT *s)
    {
    FP_LIST *fp_chan          = NULL;
    E_LIST  *el               = NULL;
    E_LIST  *recharge_percent = NULL;
    E_LIST  *timeout_value    = NULL;
    WORD     recharge_floats  = 0;
   ePPS_PIN_CHAN on_chan      = PPS_NO_CHAN_OR_PIN;

    LVAL     lv;

    if (found_id("sequence")||found_id("sequencer"))
        {
        need_id("timeout");
        timeout_value = tsc_get_el(float_typ, DEFAULT_TC);

        need_id("into");
        get_lval(&bool_typ, &lv, DEFAULT_TC);

        CHANGE_TM_CPS_TO_TM_PPS

        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_WAIT_TIMEOUT, timeout_value), fp_end);
        }
    else if (( on_chan = parse_chan_or_pin ( &fp_chan ) ))
        {
	need(K_TO);
        need_id("recharge");
        if (found(K_TO))
            {
            recharge_percent = tsc_get_el(float_typ, DEFAULT_TC);
            recharge_floats |= PPS_RECHARGE_PERCENT;
            if ( found_id("timeout"))
                {
                timeout_value = tsc_get_el(float_typ, DEFAULT_TC);
                recharge_floats |= PPS_RECHARGE_TIMEOUT;
                }
            else if (!found(L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'timeout' or 'end of line'");
            }
        else if ( found_id("timeout"))
            {
            timeout_value = tsc_get_el(float_typ, DEFAULT_TC);
            recharge_floats |= PPS_RECHARGE_TIMEOUT;
            }

        tsc_fill_and_append_int_el(&el, ST_WORD, recharge_floats );

        if ( recharge_percent )
            tsc_append_el(&el, recharge_percent);
        if ( timeout_value )
            tsc_append_el(&el, timeout_value);

	/* status of 'wait for' stmt needs to be returned */
	need_id("into");
	get_lval (&bool_typ, &lv, DEFAULT_TC);
	tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_ENERGY_WAIT, el), fp_end);
        }
    else if (!(found(L_EOL)))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan', 'end of line', 'pin', or 'sequence'");
    else
        {
        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PPS_WAIT_FOR_TM, (E_LIST *)NULL), fp_end);
        }
    }

/* -h-  VOID pps_define_stmts (s, t) ..............................................................
 *                                                                                                :
 *      STMT        *s          - the statement that is parsed                                    :
 *      LEX_VAL     t           - token for device id (ws or wm)                                  :
 *                                                                                                :
 *      Options:                                                                                  :
 *                                                                                                :
 *          define pps ---->  |-> |chan| as | independant |                                       :
 *                            |   |pin |    | parallel    |                                       :
 *                                          | series      |                                       :
 *                                                                                                :
 *SYN:USR: define pps chan |<listexpr>| as |independent|
 *SYN:USR:                 |<setexpr> |    |parallel   |
 *SYN:USR:                 |<wexpr>   |    |series     |
 *SYN:USR: 
 *SYN:LTX: define pps ltx_internal_use_only |site size as <wexpr>          |
 *SYN:LTX:                                  |maximum pin number as <wexpr> |
 *SYN:LTX:                                  |active sites as <setexpr>     |
 *SYN:LTX:                                  |active sites as <listexpr>    |
 *SYN:LTX:                                  |pin <wexpr> list as <listexpr>|
 *SYN:LTX:     
 *
 *................................................................................................:
 */
VOID pps_define_stmts (STMT *s)
    {
    FP_LIST        *fp_chan = NULL;
    FP_LIST        *fp_cmd  = NULL;
    E_LIST         *el      = NULL;
   ePPS_PIN_CHAN    on_chan = PPS_NO_CHAN_OR_PIN;
    WORD            op_code = 0;
   ePPS_MULTI_CHAN  multi_type;
   LCOUNT           ecps = 0;

    if (found_id("ltx_internal_use_only"))
        {
        if (found_id("site"))
            {
            need_id("size");
            need_id("as");
            el     = tsc_get_el(word_typ, DEFAULT_TC);
            fp_cmd = tsc_build_fp(PPS_DEFINE_SITE_SIZE, el);
            }
        else if (found_id("maximum"))
            {
            need_id("pin");
            need_id("number");
            need_id("as");
            el     = tsc_get_el(word_typ, DEFAULT_TC);
            fp_cmd = tsc_build_fp(PPS_DEFINE_MAX_PIN_SIZE, el);
            }
        else if (found_id("active"))
            {
            need_id("sites");
            need_id("as");
            fp_chan = tsc_parse_ch_expr(set_list_typ, PPS_MAX_CHAN, PPS_CH_WORD_NGRP, PPS_CH_SET_NGRP, PPS_CH_CLIST_NGRP, PPS_CH_VLIST_NGRP);
            fp_cmd  = tsc_build_fp(PPS_DEFINE_ACTIVE_SITE_LIST, el);
            }
        else if (found_id("pin"))
            {
            el      = tsc_get_el(word_typ, DEFAULT_TC);
            need(K_LIST);
            need_id("as");
            fp_chan = tsc_parse_ch_expr(list_typ, PPS_MAX_CHAN, PPS_CH_WORD_NGRP, PPS_CH_SET_NGRP, PPS_CH_CLIST_NGRP, PPS_CH_VLIST_NGRP);
            fp_cmd  = tsc_build_fp(PPS_DEFINE_PIN_LIST, el);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'site', 'active', 'maximum', or 'pin'");

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp_cmd, fp_end);
        }
#ifdef OBSOLETE
    else if (( on_chan = parse_chan_or_pin_ngrp ( &fp_chan ) ))
        {
        tsc_fill_and_append_int_el(&el, ST_WORD, on_chan);

        need_id("as");

        if (found_id("independent"))
            multi_type = PPS_AS_INDEPENDENT;
        else if (found_id("parallel"))
            multi_type = PPS_AS_PARALLEL;
        else if (s->typ.write_ap.device == TM_CPS)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'independent' or 'parallel'");
        else if (found_id("series"))
            multi_type = PPS_AS_SERIES;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'independent', 'parallel', or 'series'");

        tsc_fill_and_append_int_el(&el, ST_WORD, multi_type);

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_GROUP, el), fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'pin', 'chan', 'ltx_internal_use_only'");
#else
    else if (found_id("chan"))
        {
        fp_chan = tsc_parse_ch_expr( set_list_word_typ,
                                     PPS_MAX_CHAN,

                                     PPS_CH_WORD_NGRP,
                                     PPS_CH_SET_NGRP,
                                     PPS_CH_CLIST_NGRP,
                                     PPS_CH_VLIST_NGRP );
        tsc_fill_and_append_int_el(&el, ST_WORD, on_chan);

        need_id("as");

        if (found_id("independent"))
            multi_type = PPS_AS_INDEPENDENT;
        else if (found_id("parallel"))
            multi_type = PPS_AS_PARALLEL;
        else if (s->typ.write_ap.device == TM_CPS)
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'independent' or 'parallel'");
        else if (found_id("series"))
            multi_type = PPS_AS_SERIES;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'independent', 'parallel', or 'series'");
	if ( (multi_type == PPS_AS_INDEPENDENT) || (multi_type == PPS_AS_PARALLEL)) {
	    if (found_id("ecps")) {
	        if (!found(L_EOL)) {
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");
	        }
		ecps = 0xffffffff;
            } else if (!found(L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                          "'ecps' or 'end of line'");
        } else if (!found(L_EOL)) {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");
	}
	           
        tsc_fill_and_append_int_el(&el, ST_WORD, multi_type);
        tsc_fill_and_append_int_el(&el, ST_LCOUNT, ecps);

        CHANGE_TM_CPS_TO_TM_PPS
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PPS_CONN_GROUP, el), fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'ltx_internal_use_only'");
#endif
    }

#ifdef OBSOLETE
| mask      | pps | alarms                   |
| upgrade   |     | average delay            |
| ignore    |     | chan | i clamp |         | p
| unmask    |     |      | v clamp |         | p
| downgrade |     | ctrl cable               |
| clear     |     | eeprom                   | p
                  | fifo full                |
                  | fi | max       |         | p
                  |    | overrange |         | p
                  | fv | max       |         | p
                  |    | overrange |         | p
                  | head amp | i clamp     | |
                  |          | v clamp     | |
                  |          | hs open     | |
                  |          | ls open     | |
                  |          | temperature | |
                  |          | interlock   | |
                  |          | scm         | |
                  | indexed local variable   |
                  | measure | over range |   | t
                  |         | mi max     |   | p
                  |         | ms max     |   | p
                  |         | mv max     |   | p
                  | pmpc | cable         |   |
                  |      | under voltage |   |
                  |      | over voltage  |   |
                  |      | global limit  |   |
                  |      | low energy    |   |
                  |      | temperature   |   |
                  | timer                    | p

#endif

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMANENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

#define PPS_ILLEGAL_TIMER_PERIOD_MASK         (1<<0x0000)
#define PPS_ILLEGAL_ALARM_STS_CODE_MASK       (1<<0x0001)
#define PPS_EEROM_CAL_LOAD_FAILED_MASK        (1<<0x0002)
#define PPS_CHAN_ICLAMP_OUT_OF_RANGE_MASK     (1<<0x0003)
#define PPS_CHAN_VCLAMP_OUT_OF_RANGE_MASK     (1<<0x0004)
#define PPS_CHAN_FI_MAX_OUT_OF_RANGE_MASK     (1<<0x0005)
#define PPS_CHAN_FV_MAX_OUT_OF_RANGE_MASK     (1<<0x0006)
#define PPS_CHAN_MI_MAX_OUT_OF_RANGE_MASK     (1<<0x0007)
#define PPS_CHAN_MS_MAX_OUT_OF_RANGE_MASK     (1<<0x0008)
#define PPS_CHAN_MV_MAX_OUT_OF_RANGE_MASK     (1<<0x0009)
#define PPS_FI_OVERRANGE_MASK                 (1<<0x000A)
#define PPS_FV_OVERRANGE_MASK                 (1<<0x000B)
#define PPS_MEAS_AVE_DLY_TOO_SMALL_MASK       (1<<0x000C)

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

#define PPS_NESTED_EVENTS_MASK                (1<<0x0000)
#define PPS_INTR_HANDLER_NOT_INIT_MASK        (1<<0x0001)
#define PPS_WATCHDOG_TIMEOUT_MASK             (1<<0x0002)
#define PPS_MANY_USE_STATES_MASK              (1<<0x0003)
#define PPS_LARGE_USE_MEM_MASK                (1<<0x0004)
#define PPS_HA_I_CLAMP_ALARM_MASK             (1<<0x0005)
#define PPS_HA_V_CLAMP_ALARM_MASK             (1<<0x0006)
#define PPS_HA_HS_OPEN_KELVIN_MASK            (1<<0x0007)
#define PPS_HA_LS_OPEN_KELVIN_MASK            (1<<0x0008)
#define PPS_HA_TEMP_SHUTDOWN_MASK             (1<<0x0009)
#define PPS_HA_INTERLOCK_OPEN_MASK            (1<<0x000A)
#define PPS_HA_INVALID_SCM_MASK               (1<<0x000B)
#define PPS_PMPC_CTRL_CABLE_OPEN_MASK         (1<<0x000C)
#define PPS_PMPC_PMPC_CABLE_OPEN_MASK         (1<<0x000D)
#define PPS_PMPC_HA_1_CABLE_OPEN_MASK         (1<<0x000E)
#define PPS_PMPC_HA_2_CABLE_OPEN_MASK         (1<<0x000F)
#define PPS_PMPC_UNDER_VOLTAGE_FAULT_MASK     (1<<0x0010)
#define PPS_PMPC_OVER_VOLTAGE_FAULT_MASK      (1<<0x0011)
#define PPS_PMPC_TEMP_SHUTDOWN_MASK           (1<<0x0012)
#define PPS_PMPC_OVER_GLOBAL_LIMIT_MASK       (1<<0x0013)
#define PPS_PMPC_LOW_ENERGY_FAULT_MASK        (1<<0x0014)
#define PPS_TH_POWER_OFF_MASK                 (1<<0x0015)
#define PPS_SEQ_MEAS_OVERANGE_MASK            (1<<0x0016)
#define PPS_SEQ_INDEXED_LVAR_EXCEEDED_MASK    (1<<0x0017)
#define PPS_SEQ_FIFO_FULL_MASK                (1<<0x0018)

#define PPS_TEMP_ALARM_MASK (~(~0<<(0x000D)))
#define PPS_PERM_ALARM_MASK (~(~0<<(0x0019)))

/*-h-   E_LIST *get_pps_alopt (void)
 *
 *      Get_pps_alopt parses the list of pps alarms & returns bitmappe
 *      lwords of the options selcted.  Current alarms processed are:
 *
 *      CLAMP       VLO          MEASURE [VALUE]
 *                          [RANGE]
 *      LIMIT       VHI
 *                       FORCE [VALUE]
 *      COMPARE     CHANNEL ID         [RANGE]
 *                       FORCE [VALUE]
 *      MATRIX      SENSE     GUARD
 *
 *
 **
 *              ...    [|average delay       |] alarms
 *                      |chan i clamp        |        
 *                      |chan v clamp        |        
 *                      |ctrl cable          |        
 *                      |eeprom cal factors  |        
 *                      |fifo full           |        
 *                      |fv max              |        
 *                      |fv over range       |        
 *                      |fi max              |        
 *                      |fi over range       |        
 *                      |head amp temperature|        
 *                      |head amp interlock  |        
 *                      |head amp scm        |        
 *                      |head amp v clamp    |        
 *                      |head amp i clamp    |        
 *                      |head amp hs open    |         
 *                      |head amp ls open    |          
 *                      |indexed local var   |         
 *                      |measure over range  |        
 *                      |measure mi max      |        
 *                      |measure ms max      |        
 *                      |measure mv max      |        
 *                      |pmpc cable          |        
 *                      |pmpc under voltage  |        
 *                      |pmpc over voltage   |        
 *                      |pmpc global limit   |
 *                      |pmpc low energy     |        
 *                      |pmpc temperature    |        
 *                      |timer               |        
 *
 *
 *
 **
 */ 
E_LIST *get_pps_alopt (void) 
    {
    E_LIST  *el;
    LWORD   p_options;
    LWORD   t_options;
    LEX_VAL tk;

    p_options   = 0;
    t_options   = 0;

    if (found_id ("alarms"))
        {
        t_options   = PPS_TEMP_ALARM_MASK;
        p_options   = PPS_PERM_ALARM_MASK;
        }
    else 
        {
        do
            {
            if (found_id ("average"))
                {
                need_id("delay");
                p_options |= PPS_MEAS_AVE_DLY_TOO_SMALL_MASK;
                }
            else if (found_id ("chan"))
                {
                if (found_id ("i"))
                    {
                    need_id("clamp");
                    p_options |= PPS_CHAN_ICLAMP_OUT_OF_RANGE_MASK;
                    }
                else if (found_id ("v"))
                    {
                    need_id("clamp");
                    p_options |= PPS_CHAN_VCLAMP_OUT_OF_RANGE_MASK;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'v' or 'i'");
                }
            else if (found_id ("ctrl"))
                {
                need_id("cable");
                t_options |= PPS_PMPC_CTRL_CABLE_OPEN_MASK;
                }
            else if (found_id ("eeprom"))
                {
                need_id("cal");
                need_id("factors");
                p_options |= PPS_EEROM_CAL_LOAD_FAILED_MASK;
                }
            else if (found_id ("fifo"))
                {
                need_id("full");
                t_options |= PPS_SEQ_FIFO_FULL_MASK;
                }
            else if (found_id ("fv"))
                {
                if (found_id ("max"))
                    p_options |= PPS_CHAN_FV_MAX_OUT_OF_RANGE_MASK;
                else if (found_id ("over"))
                    {
                    need_id("range");
                    p_options |= PPS_CHAN_FV_MAX_OUT_OF_RANGE_MASK;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'max' or 'over'");
                }
            else if (found_id ("fi"))
                {
                if (found_id ("max"))
                    p_options |= PPS_CHAN_FI_MAX_OUT_OF_RANGE_MASK;
                else if (found_id ("over"))
                    {
                    need_id("range");
                    p_options |= PPS_CHAN_FV_MAX_OUT_OF_RANGE_MASK;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'max' or 'over'");
                }
            else if (found_id ("head"))
                {
                need_id("amp");
                if (found_id ("temperature"))
                    t_options |= PPS_HA_TEMP_SHUTDOWN_MASK;
                else if (found_id ("interlock"))
                    t_options |= PPS_HA_INTERLOCK_OPEN_MASK;
                else if (found_id ("scm"))
                    t_options |= PPS_HA_INVALID_SCM_MASK;
                else if (found_id ("v"))
                    {
                    need_id("clamp");
                    t_options |= PPS_HA_V_CLAMP_ALARM_MASK;
                    }
                else if (found_id ("i"))
                    {
                    need_id("clamp");
                    t_options |= PPS_HA_I_CLAMP_ALARM_MASK;
                    }
                else if (found_id ("hs"))
                    {
		    need(K_OPEN); 
                    t_options |= PPS_HA_HS_OPEN_KELVIN_MASK;
                    }
                else if (found_id ("ls"))
                    {
		    need(K_OPEN); 
                    t_options |= PPS_HA_LS_OPEN_KELVIN_MASK;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'v', 'i', 'interlock', 'hs', 'ls', 'scm', or 'temperature'");
                }
            else if (found_id ("indexed"))
                {
		need(K_LOCAL); 
                need_id("var");
                t_options |= PPS_SEQ_INDEXED_LVAR_EXCEEDED_MASK;
                }
            else if (found (K_MEASURE))
                {
                if (found_id ("over"))
                    {
                    need_id ("range");
                    t_options |= PPS_SEQ_MEAS_OVERANGE_MASK;
                    }
                else if (found_id ("mi"))
                    {
                    need_id ("max");
                    p_options |= PPS_CHAN_MI_MAX_OUT_OF_RANGE_MASK;
                    }
                else if (found_id ("ms"))
                    {
                    need_id ("max");
                    p_options |= PPS_CHAN_MS_MAX_OUT_OF_RANGE_MASK;
                    }
                else if (found_id ("mv"))
                    {
                    need_id ("max");
                    p_options |= PPS_CHAN_MV_MAX_OUT_OF_RANGE_MASK;
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'over', 'mi', 'ms', or 'mv'");
                }   
            else if (found_id ("pmpc"))
                {
                if (found_id ("cable"))
                    p_options |= PPS_PMPC_PMPC_CABLE_OPEN_MASK;
                else if (found_id ("under"))
                    {
                    need_id ("voltage");
                    p_options |= PPS_PMPC_UNDER_VOLTAGE_FAULT_MASK;
                    }
                else if (found_id ("over"))
                    {
                    need_id ("voltage");
                    p_options |= PPS_PMPC_OVER_VOLTAGE_FAULT_MASK;
                    }
		else if (found (K_GLOBAL))
                    {
                    need_id ("limit");
                    p_options |= PPS_PMPC_OVER_GLOBAL_LIMIT_MASK;
                    }
                else if (found_id ("low"))
                    {
                    need_id ("energy");
                    p_options |= PPS_PMPC_LOW_ENERGY_FAULT_MASK;
                    }
                else if (found_id ("temperature"))
                    p_options |= PPS_PMPC_OVER_VOLTAGE_FAULT_MASK;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'cable', 'global', 'low', 'over', 'temperature', or 'under'");
                }

            else if (found_id ("timer"))
                t_options |= PPS_ILLEGAL_TIMER_PERIOD_MASK;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'average', 'chan', 'ctrl', 'eeprom', 'fifo', 'fi', 'fv', 'head', 'indexed', 'measure', 'pmpc', or 'timer'");
    
            } while ((tk = get_tok ()) == O_COMMA);
    
        back_tok (tk);   
        need_id ("alarms");
        }

    el       = fill_int_elist (ST_INTEGER, p_options);
    el->next = fill_int_elist (ST_INTEGER, t_options);

    return (el);
    }

/*-h-   VOID pps_mask_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "mask..." test statement and returns it
 *
 *
 *SYN:LTX: mask pps |chan <listexpr>   | [|average delay       |] alarms 
 *SYN:LTX:          |chan <setexpr>    |  |chan i clamp        |        
 *SYN:LTX:          |chan <wexpr>      |  |chan v clamp        |        
 *SYN:LTX:          |pin  <pinexpr>    |  |ctrl cable          |        
 *SYN:LTX:          |pin  <pinlistexpr>|  |eeprom cal factors  |        
 *SYN:LTX:                                |fifo full           |        
 *SYN:LTX:                                |fv max              |        
 *SYN:LTX:                                |fv over range       |        
 *SYN:LTX:                                |fi max              |        
 *SYN:LTX:                                |fi over range       |        
 *SYN:LTX:                                |head amp temperature|        
 *SYN:LTX:                                |head amp interlock  |        
 *SYN:LTX:                                |head amp scm        |        
 *SYN:LTX:                                |head amp v clamp    |        
 *SYN:LTX:                                |head amp i clamp    |        
 *SYN:LTX:                                |head amp hs open    |   
 *SYN:LTX:                                |head amp ls open    |     
 *SYN:LTX:                                |indexed local var   |     
 *SYN:LTX:                                |measure over range  |        
 *SYN:LTX:                                |measure mi max      |        
 *SYN:LTX:                                |measure ms max      |        
 *SYN:LTX:                                |measure mv max      |        
 *SYN:LTX:                                |pmpc cable          |        
 *SYN:LTX:                                |pmpc under voltage  |        
 *SYN:LTX:                                |pmpc over voltage   |        
 *SYN:LTX:                                |pmpc global limit   | 
 *SYN:LTX:                                |pmpc low energy     |        
 *SYN:LTX:                                |pmpc temperature    |        
 *SYN:LTX:                                |timer               |        
 *SYN:LTX: 
 *SYN:LTX: 
 *SYN:LTX: 
 *
 */
VOID pps_mask_stmts (STMT *s)
    { 
    FP_LIST *fp_chan;
    E_LIST  *el;
    FP_LIST *fp;

    if (!( parse_chan_or_pin_ngrp ( &fp_chan ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    el = get_pps_alopt ();
    fp = tsc_build_fp (PPS_MSK_ALARMS, el);

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
    return;
    }

/*-h-   VOID pps_unmask_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "unmask..." test statement and returns it
 *
 *SYN:LTX: unmask pps |chan <listexpr>   | [|average delay       |] alarms 
 *SYN:LTX:            |chan <setexpr>    |  |chan i clamp        |        
 *SYN:LTX:            |chan <wexpr>      |  |chan v clamp        |        
 *SYN:LTX:            |pin  <pinexpr>    |  |ctrl cable          |        
 *SYN:LTX:            |pin  <pinlistexpr>|  |eeprom cal factors  |        
 *SYN:LTX:                                  |fifo full           |        
 *SYN:LTX:                                  |fv max              |        
 *SYN:LTX:                                  |fv over range       |        
 *SYN:LTX:                                  |fi max              |        
 *SYN:LTX:                                  |fi over range       |        
 *SYN:LTX:                                  |head amp temperature|        
 *SYN:LTX:                                  |head amp interlock  |        
 *SYN:LTX:                                  |head amp scm        |        
 *SYN:LTX:                                  |head amp v clamp    |        
 *SYN:LTX:                                  |head amp i clamp    |        
 *SYN:LTX:                                  |head amp hs open    |
 *SYN:LTX:                                  |head amp ls open    |      
 *SYN:LTX:                                  |indexed local var   |     
 *SYN:LTX:                                  |measure over range  |        
 *SYN:LTX:                                  |measure mi max      |        
 *SYN:LTX:                                  |measure ms max      |        
 *SYN:LTX:                                  |measure mv max      |        
 *SYN:LTX:                                  |pmpc cable          |        
 *SYN:LTX:                                  |pmpc under voltage  |        
 *SYN:LTX:                                  |pmpc over voltage   |        
 *SYN:LTX:                                  |pmpc global limit   |      
 *SYN:LTX:                                  |pmpc low energy     |        
 *SYN:LTX:                                  |pmpc temperature    |        
 *SYN:LTX:                                  |timer               |        
 *SYN:LTX: 
 *SYN:LTX: 
 *SYN:LTX: 
 *
 */
VOID pps_unmask_stmts (STMT *s)
    { 
    FP_LIST *fp_chan;
    E_LIST  *el;
    FP_LIST *fp;

    if (!( parse_chan_or_pin_ngrp ( &fp_chan ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    el = get_pps_alopt ();
    fp = tsc_build_fp (PPS_UNMSK_ALARMS, el);

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
    return;
    }

/*-h-   VOID pps_upgrd_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "upgrade..." test statement and returns it
 *
 *SYN:LTX: upgrade pps |chan <listexpr>   | [|average delay       |] alarms
 *SYN:LTX:             |chan <setexpr>    |  |chan i clamp        |        
 *SYN:LTX:             |chan <wexpr>      |  |chan v clamp        |        
 *SYN:LTX:             |pin  <pinexpr>    |  |ctrl cable          |        
 *SYN:LTX:             |pin  <pinlistexpr>|  |eeprom cal factors  |        
 *SYN:LTX:                                   |fifo full           |        
 *SYN:LTX:                                   |fv max              |        
 *SYN:LTX:                                   |fv over range       |        
 *SYN:LTX:                                   |fi max              |        
 *SYN:LTX:                                   |fi over range       |        
 *SYN:LTX:                                   |head amp temperature|        
 *SYN:LTX:                                   |head amp interlock  |        
 *SYN:LTX:                                   |head amp scm        |        
 *SYN:LTX:                                   |head amp v clamp    |        
 *SYN:LTX:                                   |head amp i clamp    |        
 *SYN:LTX:                                   |head amp hs open    |   
 *SYN:LTX:                                   |head amp ls open    |     
 *SYN:LTX:                                   |indexed local var   |      
 *SYN:LTX:                                   |measure over range  |        
 *SYN:LTX:                                   |measure mi max      |        
 *SYN:LTX:                                   |measure ms max      |        
 *SYN:LTX:                                   |measure mv max      |        
 *SYN:LTX:                                   |pmpc cable          |        
 *SYN:LTX:                                   |pmpc under voltage  |        
 *SYN:LTX:                                   |pmpc over voltage   |        
 *SYN:LTX:                                   |pmpc global limit   |  
 *SYN:LTX:                                   |pmpc low energy     |        
 *SYN:LTX:                                   |pmpc temperature    |        
 *SYN:LTX:                                   |timer               |        
 *SYN:LTX: 
 *SYN:LTX: 
 *SYN:LTX: 
 *
 */
VOID pps_upgrd_stmts (STMT *s)
    { 
    FP_LIST *fp_chan;
    E_LIST  *el;
    FP_LIST *fp;

    if (!( parse_chan_or_pin_ngrp ( &fp_chan ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    el = get_pps_alopt ();
    fp = tsc_build_fp (PPS_UPGRD_ALARMS, el);

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
    return;
    }

/*-h-   VOID pps_dngrd_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "downgrade..." test statement and returns it
 *
 *SYN:LTX: downgrade pps |chan <listexpr>   | [|average delay       |] alarms
 *SYN:LTX:               |chan <setexpr>    |  |chan i clamp        |        
 *SYN:LTX:               |chan <wexpr>      |  |chan v clamp        |        
 *SYN:LTX:               |pin  <pinexpr>    |  |ctrl cable          |        
 *SYN:LTX:               |pin  <pinlistexpr>|  |eeprom cal factors  |        
 *SYN:LTX:                                     |fifo full           |        
 *SYN:LTX:                                     |fv max              |        
 *SYN:LTX:                                     |fv over range       |        
 *SYN:LTX:                                     |fi max              |        
 *SYN:LTX:                                     |fi over range       |        
 *SYN:LTX:                                     |head amp temperature|        
 *SYN:LTX:                                     |head amp interlock  |        
 *SYN:LTX:                                     |head amp scm        |        
 *SYN:LTX:                                     |head amp v clamp    |        
 *SYN:LTX:                                     |head amp i clamp    |        
 *SYN:LTX:                                     |head amp hs open    |
 *SYN:LTX:                                     |head amp ls open    |     
 *SYN:LTX:                                     |indexed local var   |   
 *SYN:LTX:                                     |measure over range  |        
 *SYN:LTX:                                     |measure mi max      |        
 *SYN:LTX:                                     |measure ms max      |        
 *SYN:LTX:                                     |measure mv max      |        
 *SYN:LTX:                                     |pmpc cable          |        
 *SYN:LTX:                                     |pmpc under voltage  |        
 *SYN:LTX:                                     |pmpc over voltage   |        
 *SYN:LTX:                                     |pmpc global limit   |     
 *SYN:LTX:                                     |pmpc low energy     |        
 *SYN:LTX:                                     |pmpc temperature    |        
 *SYN:LTX:                                     |timer               |        
 *SYN:LTX: 
 *SYN:LTX: 
 *SYN:LTX: 
 *
 */
VOID pps_dngrd_stmts (STMT *s)
    { 
    FP_LIST *fp_chan;
    E_LIST  *el;
    FP_LIST *fp;

    if (!( parse_chan_or_pin_ngrp ( &fp_chan ) ))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'chan' or 'pin'");

    el = get_pps_alopt ();
    fp = tsc_build_fp (PPS_DNGRD_ALARMS, el);

    CHANGE_TM_CPS_TO_TM_PPS
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
    return;
    }



/*-h-   VOID pps_unload_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "unload..." test statement and returns it
 *
 *
 */
VOID pps_unload_stmts (STMT *s)
    { 
    WORD    op_code;
    E_LIST *el      = NULL;

    op_code = PPS_POWER_DOWN;

    CHANGE_TM_CPS_TO_TM_PPS;
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);

    return;
    }
