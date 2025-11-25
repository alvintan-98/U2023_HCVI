/*******************************************************************************
 *  pvi_stmts.c - Parser for LTX2 PVI test statements. 
 *
 *      Copyright 1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  PVI_STMTS.C - Parser for LTX2 PVI test statements. 
 * 
 *      PRIVATE VOID    send_pm_clk_packet(pm_stmt, pm_el, opcode)
 *      PRIVATE E_LIST *parse_set_meas(s, fp)
 *      EXPORT  VOID    pvi_abort_stmts (s)
 *      EXPORT  VOID    pvi_begin_stmts (s)
 *      EXPORT  VOID    pvi_clear_stmts (s)
 *      EXPORT  VOID    pvi_close_stmts (s)
 *      EXPORT  VOID    pvi_conn_stmts (s, t)
 *      EXPORT  VOID    pvi_disconn_stmts (s)
 *      EXPORT  VOID    pvi_end_stmts (s)
 *      EXPORT  VOID    pvi_gate_stmts (s)
 *      EXPORT  VOID    pvi_load_stmts (s, t)
 *      EXPORT  VOID    pvi_meas_stmts(s, t);
 *      EXPORT  VOID    pvi_open_stmts (s)
 *      EXPORT  VOID    pvi_read_stmts (s, t)
 *      EXPORT  VOID    pvi_reset_stmts (s)
 *      EXPORT  VOID    pvi_set_stmts (s)
 *      EXPORT  VOID    pvi_start_stmts (s)
 *      EXPORT  VOID    pvi_stop_stmts (s)
 *      EXPORT  VOID    pvi_store_stmts (s)
 *      EXPORT  VOID    pvi_write_stmts(s)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  03/01/94 alski  Changed new_lcalloc to calloc.
 *  11/29/93    pk  SPR #3066 - 'delayed by <fexpr>' clause is valid only in a 
 *                      'measure pvi ...average <> into local <>' statement
 *  09/21/92    pk  SPR #3147 - measure/read pvi ... accept multi-dimensional arrays
 *  07/16/92    pk  add set pvi sequencer data to <lw_expr>, set pvi sequencer trace [on|off]
 *  07/14/92    pk  enable measure pvi v_i, set pvi chan <> current loop...
 *  03/21/92    pk  integrate last minute 4.3.1.A changes
 *  11/05/91  Wendy ANSI task force
 *  09/01/91    pk  add meas pvi raw
 *  08/31/91    pk  pvi_meas_stmts() not getting 'delayed by <fexpr>' clause into action packet *  08/26/91    pk  update to include changes since 7/21
 *  07/21/91    pk  send separate action packet for all channel lists
 *  07/20/91    pk  handle PVI_SET_OPER_RANGE_WITH_CV, PVI_GATE_CHAN_WITH_FT
 *  07/19/91    pk  add PVI_LOAD_ON_CHAN to load pvi state <wexpr>
 *  07/17/91    pk  use #ifdef PVI_PHASE_2,#ifdef PVI_PHASE_N, #else, #endif to
 *                      comment out code which will not be energized until Phase 2,
 *                      or Phase n driver implementation
 *  07/16/91    pk  can't read chan from local into <wexpr>, just into <fexpr>
 *  05/17/91    pk  author
 *
 *  NOTE:   as of 6/6/91:
 *          The currently approved PVI Syntax Document specifies those PVI statements
 *              which can have an "AT EVENT <wexpr>" clause attached. Driver support
 *              for TM events will not be implemented in Phase 1. The routines in this
 *              file contain a #ifdef'd out call to parse these event clauses in the
 *              appropriate places:
 *
 *              #ifdef PVI_PHASE_2
 *                  fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
 *              #endif
 *
 *              For Phase 2 implementation, just remove the ifdef/endif pairs
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/pvi_stmts.h"


#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/pvi_fcttab.h"
#include "include/pvi_opcodes.h"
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

  
#ifdef PVI_PHASE_2
PRIVATE                     TSC_OPT pvi_opt;
#endif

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

    tsc_fill_and_append_int_el(&pm_el, ST_WORD,
        BIDIR_RULE(tm_r, sys_r, src_r));
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, TM_PVI);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, op_sys);
    tsc_fill_and_append_int_el(&pm_el, ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL),
        pm_fp, fp_end);
    
    }
/*-h-   PRIVATE E_LIST *parse_set_meas (s, fp) ...................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      FP_LIST     *fp     - current linked list of function packets          :
 *                                                                             :
 *      this routine parses the optional [measure i max <fexpr>],              :
 *              [measure v max <fexpr> [lpf1khz] ] clauses in a set            :
 *              pvi chan ... statement :                                       :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE E_LIST *parse_set_meas(STMT *, E_LIST **, E_LIST **p_lpf, E_LIST *max_val_el,
    WORD op_code)
    { 
    WORD    operand, lpf = PVI_LPF_OFF;

    E_LIST *imax_el = NULL, *vmax_el = NULL, *p_return = NULL;
 
/* ... [measure i [max <fexpr>] ] ... */
    if (found_id("i"))
        {
        operand = PVI_SET_CHAN_MI_RANGE;
        if (found_id("max"))
            {
            if (op_code == PVI_SET_CHAN_FV_MODE)
                {
                imax_el = tsc_fill_int_el(ST_WORD, operand);
                tsc_get_and_append_el(&imax_el, float_typ, DEFAULT_TC);
                }
            else if (op_code == PVI_SET_CHAN_FI_MODE)
                {
                p_error(BAD_OPTION, cur_lex_txt (get_tok ()),
                    "can't specify measure i max with set fi");
                }
            }   /* end of if (found_id("max")) */
        else if (op_code == PVI_SET_CHAN_FI_MODE)
            {
            imax_el = tsc_fill_int_el(ST_WORD, operand);
            tsc_append_el(&imax_el, tsc_fill_flt_el(ST_FLOAT, max_val_el->expr->value.vals.dn));
            }
         else if (op_code == PVI_SET_CHAN_FV_MODE)
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'max'");
            }
        }   /* end of if found_id("i")) */
/* ...[measure v max <fexpr> [lpf1khz]] ... */
    else if (found_id("v"))
        {             
        operand = PVI_SET_CHAN_MV_RANGE;
        need_id("max");                  
        vmax_el = tsc_fill_int_el(ST_WORD, operand);
        tsc_get_and_append_el(&vmax_el, float_typ, DEFAULT_TC);

    /* ... [lpf1khz] ... */
        if (found_id("lpf1khz"))
            {                         
            lpf = PVI_LPF_1KHZ;
            }                  
        *p_lpf = tsc_fill_int_el(ST_WORD, lpf);
        }
    else
        {
        p_error(MISSING_TOK, cur_lex_txt (get_tok ()),
            "'v' or 'i'");
        }    

    if (vmax_el != NULL)
        {
        p_return = vmax_el;
        }
    if (imax_el != NULL)
        {
        p_return = imax_el;
        }        
    return(p_return);
    }

/*-h-   PRIVATE VOID parse_pm_data (el, el_pm) .................................
 *                                                                             :
 *          This routine parses a set or word expression, converting the word  :
 *              expression to a set if found                                   :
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
        (*el)->expr = (*el_pm)->expr;
        (*el)->flags = (*el_pm)->flags;
        }
    else
        {
        p_error(MISSING_TOK, cur_lex_txt(get_tok()),
            "word or set expression required");
        return;
        }
    }
/******/
/*-h-   PRIVATE WORD parse_sense () ...................................
 *                                                                             :
 *                                                                             :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE WORD parse_sense(void)
    {
    if (found_id("remote"))
        {
        return(PVI_SENSE_REMOTE);
        }
    else if (found(K_LOCAL))
        {
        return(PVI_SENSE_LOCAL);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'local', or 'remote'");
        }               
    return(0);
    }
/*-h-   VOID pvi_abort_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          abort pvi sequence                                                 :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_abort_stmts (STMT*s)
    {  
/* ... ABORT PVI SEQUENCE */
    need_id("sequence");

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_ABORT_SEQUENCE, (E_LIST *)NULL), fp_end);
    }

/*-h-   VOID pvi_begin_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          begin pvi sequence <wexpr>                                         :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_begin_stmts (STMT *s)
    {
    E_LIST *el;

/* ... BEGIN PVI SEQUENCE <wexpr> ... */
    need_id("sequence");
    el = tsc_get_el(word_typ, DEFAULT_TC);

#ifdef SEQ_USING         
/* ... USING ... */
    if (found_id("using"))
        {     
        /* ...STATE <wexpr> */
        if (found_id("state"))
            {
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            }                 
        /* ... NO STATE */
        else if (found_id("no"))
            {
            need_id("state");         
            tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, PVI_NO_STATE);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'state', or 'no'");
            }
        }
#endif
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_BEGIN_SEQUENCE, el),
        fp_end);
    }

/*-h-   VOID pvi_clear_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          clear pvi ---> last sequence                                       :
 *                     \-> sequencer                                           :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_clear_stmts (STMT*s)
    {
    WORD op_code = 0;

    if (found_id("last"))
        {
        need_id("sequence");
        op_code = PVI_CLEAR_LAST_SEQUENCE;
        }                   
    else if (found_id("sequencer"))
        {
        need_id("memory");                
        op_code = PVI_CLEAR_SEQUENCER;
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'last', or 'sequencer'");
        }                             
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, (E_LIST *)NULL), fp_end);
    }

/*-h-   VOID pvi_close_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          close pvi cbits <list_set_word_expr> [at event <wexpr>]            :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_close_stmts (STMT *s)
    { 
    FP_LIST *fp, *fp_cbits, *fp_event = NULL;

/* ... CLOSE PVI CBITS <l_s_or_word_expr> */

    need_id("cbits");
        {
        /****** fill_fp(cbits_list) ********/
        fp_cbits = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);
        fp = tsc_build_fp(PVI_CLOSE_CBITS, (E_LIST *)NULL);

/* ... [AT EVENT <wexpr>] */
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_cbits, fp_event, fp_end);
        }                                    
    }

/*-h-   VOID pvi_conn_stmts (s, t) ................................................................
 *                                                                                                :
 *      STMT        *s          - the statement that is parsed                                    :
 *      LEX_VAL     t           - token for device id (ws or wm)                                  :
 *                                                                                                : 
 *      Options:                                                                                  :
 *                                                                                                :
 *          connect pvi ----> rail [| unipolar |]                                                 :
 *                        |         | bipolar  |
 *                        |-> chan <list_set_word_expr> [ls |remote|] [hs |remote|] [ms |remote|] :
 *                        |                                 |local |      |local |      |local |  :
 *                        |-> seq_clk --\                                                         :
 *                        |              >--> to drive pm line <set_word_expr>                    :
 *                        \-> flag    --/                                                         :
 *................................................................................................:
 */                                                                                                     
VOID pvi_conn_stmts (STMT*s, LEX_VAL)
    { 
    FP_LIST *fp_chan = NULL;
    E_LIST  *el, *el_pm;
    WORD    op_code = 0, pm_sys = 0, polarity = PVI_UNIPOLAR;
    WORD    ls_val = PVI_SENSE_REMOTE, hs_val = PVI_SENSE_REMOTE;
    WORD    ms_val = PVI_SENSE_LOCAL;
    /* WORD    x; */

/* ... CONNECT PVI RAIL [UNIPOLAR | BIPOLAR] */
    if (found_id("rail"))           
        {                                    
        if (found_id("bipolar"))
            {
            polarity = PVI_BIPOLAR;
            }
        else if (found_id("unipolar"))
            {
            polarity = PVI_UNIPOLAR;
            }

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
            tsc_build_fp(PVI_CONN_RAIL, tsc_fill_int_el(ST_WORD, polarity)), fp_end);
        }
/* ... CHAN <l_s_or_w_expr> ...*/
    else if (found_id("chan"))
        {                       
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST); 

    /* ... [(LS | HS | MS (REMOTE | LOCAL))] ... */
        while ( (found_id("ls") && (ls_val = parse_sense())) ||
                (found_id("hs") && (hs_val = parse_sense())) ||
                (found_id("ms") && (ms_val = parse_sense())) )
                {
                ;
                }
        el = tsc_fill_int_el(ST_WORD, ls_val);
        tsc_fill_and_append_int_el(&el, ST_WORD, hs_val);
        tsc_fill_and_append_int_el(&el, ST_WORD, ms_val);
            
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PVI_CONN_CHAN, el),
            fp_end);
        }            
/* ...CONNECT PVI SEQ_CLK | FLAG TO DRIVE PM LINE <set_word_expr> */

    else if ( (found_id("seq_clk") && (op_code = PVI_CONN_SEQ_CLK)) ||
        (found_id("flag") && (op_code = PVI_CONN_FLAG)) )
        {
        need(K_TO);
        need_id("drive");
        need_id("pm");
        need_id("line");
        parse_pm_data(&el, &el_pm);
        if (op_code == PVI_CONN_SEQ_CLK)
            pm_sys = PVI_SEQ_CLK_SYS;
        else if (op_code == PVI_CONN_FLAG)
            pm_sys = PVI_FLAG_SYS;
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);

        send_pm_clk_packet(s, el_pm, PM_BIDIR_DRIVE, pm_sys,
            BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'rail', 'chan', 'seq_clk', or 'flag'");
        } 
    }
/*-h-   VOID pvi_disconn_stmts (s) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          disconnect pvi ----> rail                                          :
 *                           |-> chan <list_set_word_expr>                     :
 *                           |-> seq_clk --\                                   :
 *                           |              >--> from pm line <set_word_expr>  :
 *                           \-> flag    --/                                   :
 *                                                                             :
 *.............................................................................:
 */
EXPORT VOID pvi_disconn_stmts (STMT *s)
    {        

    FP_LIST *fp_chan = NULL;
    E_LIST  *el, *el_pm;
    WORD    op_code = 0, pm_sys = 0;


/* ... DISCONNECT PVI RAIL | CHAN <l_s_or_w_expr> ...*/
    if (found_id("rail"))           
        {
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev,
            tsc_build_fp(PVI_DISCONN_RAIL, (E_LIST *)NULL), fp_end);
        }
    else if (found_id("chan"))
        {                       
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PVI_DISCONN_CHAN, (E_LIST *)NULL),
            fp_end);
        }            
/* ...DISCONNECT PVI SEQ_CLK | FLAG FROM DRIVE PM LINE <set_word_expr> */

    else if ( (found_id("seq_clk") && (op_code = PVI_DISCONN_SEQ_CLK)) ||
        (found_id("flag") && (op_code = PVI_DISCONN_FLAG)) )
        {
        need_id("from");
        need_id("pm");
        need_id("line");
        parse_pm_data(&el, &el_pm);
        if (op_code == PVI_DISCONN_SEQ_CLK)
            pm_sys = PVI_SEQ_CLK_SYS;
        else if (op_code == PVI_DISCONN_FLAG)
            pm_sys = PVI_FLAG_SYS;
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_end);

        send_pm_clk_packet(s, el_pm, PM_BIDIR_RELEASE, pm_sys,
            BIDIR_REPL_CUR, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'rail', 'chan', 'seq_clk', or 'flag'");
        } 
    }
/*-h-   VOID pvi_end_stmts (s) .............................................
 *                                                                         :
 *      STMT        *s          - the statement that is parsed             :
 *                                                                         :
 *      Options:                                                           :
 *                                                                         :
 *          end pvi sequence                                               :
 *                                                                         :
 *.........................................................................:
 */
VOID pvi_end_stmts (STMT *s)
    {                                                                         
/* ... END PVI SEQUENCE */
    need_id("sequence");
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_END_SEQUENCE, (E_LIST *)NULL), fp_end);
    }
/*-h-   VOID pvi_gate_stmts (s) ..........................................................
 *                                                                                       :
 *      STMT        *s          - the statement that is parsed                           :
 *                                                                                       :
 *      Options:                                                                         :
 *                                                                                       :
 *          gate pvi ---> rail | on  | [at event <wexpr>                                 :
 *                    |        | off |                                                   :
 *                    |                                                                  :
 *                    \-> chan <list_set_or_word_expr> | on  | [with timeout of <fexpr>] :
 *                                                     | off |                           :
 *                          ... [at event <wexpr>]                                       :
 *                                                                                       :
 *.......................................................................................:
 */
VOID pvi_gate_stmts (STMT *s)
    { 
    FP_LIST *fp_chan = NULL, *fp_event = NULL;
    E_LIST  *el;
    WORD    op_code = 0, operand = 0;

/* ... GATE PVI RAIL | CHAN <l_s_or_w_expr> ... */
    if ( (found_id("rail") && (op_code = PVI_GATE_RAIL)) || 
        (found_id("chan") && (op_code = PVI_GATE_CHAN)) )           
        {
        if (op_code == PVI_GATE_CHAN)
            {
            fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                        PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);
            } 
    /* ... ON | OFF ... */
        if ( (found_id("on") && (operand = PVI_ON)) ||
            (found_id("off") && (operand = PVI_OFF)) )
            {
            el = tsc_fill_int_el(ST_WORD, operand);
            if (found_id("with"))
                {
                if (op_code == PVI_GATE_CHAN && operand == PVI_ON)
                    {
                    need_id("timeout");
                    need(K_OF);
                    tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                    op_code = PVI_GATE_CHAN_WITH_FT;
                    }
                else if (op_code != PVI_GATE_CHAN)
                    {
                    p_error(BAD_OPTION, cur_lex_txt (get_tok ()),
                        "gate pvi rail");
                    }
                else
                    {
                 p_error(BAD_OPTION, cur_lex_txt (get_tok ()),
                    "gate chan <> off");
                    }
                }   /* end of if found("with")) */
            else if (!found(L_EOL))
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'end of line'");
                }
        /* ... [ AT EVENT <wexpr> ] */
#ifdef PVI_PHASE_2
            fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(op_code, el),
                fp_event, fp_end);
            }   /* end of if (found(ON | OFF)) */
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'on', or 'off'");
            }
        }   /* end of if (found(RAIL | CHAN)) */
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'rail', or 'chan'");
        }
    }
/*-h-   VOID pvi_load_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               : 
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          load pvi ---> [nominal] cal factors                                :
 *                    |-> state on chan <list_set_word_expr> [at event <wexpr>]:
 *                    \-> processor memory for <lexpr> points [hold] at        :
 *                          ...<lexpr> with <array>                            :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_load_stmts (STMT *s, LEX_VAL)
    { 
    FP_LIST *fp_chan = NULL, *fp_event = NULL;
    E_LIST  *el;
    WORD    op_code = 0, operand = 0, on_chan = 0;
      
/* ... LOAD PVI STATE <wexpr> [ON CHAN <l_s_w_expr>] [AT EVENT <wexpr>] */
    if (found_id("state"))
        {
        el = tsc_get_el(word_typ, DEFAULT_TC);
        if (found_id("on"))
            {
            need_id("chan");
            fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                        PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);
            on_chan = PVI_LOAD_ON_CHAN;
            }
        /* append on_chan expression to ELIST */
        tsc_fill_and_append_int_el(&el, ST_WORD, on_chan);
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif                                               
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(TM_RESTORE_STATE, el),
            fp_event, fp_end);
        }

/* ... LOAD PVI [NOMINAL] CAL FACTORS */
    else if ( (found_id("nominal") && (operand = PVI_NOMINAL_CALS)) ||
        (found_id("cal") && (operand = PVI_ACTUAL_CALS)) )
        {                                                 
        if (operand == PVI_NOMINAL_CALS)
            {
            need_id("cal");
            }
        need_id("factors");

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_LOAD_CALS,
            tsc_fill_int_el(ST_WORD, operand)), fp_end);
        }
/* ... LOAD PVI PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
 *          W_ADR/L_ADR/F_ADR WITH <ARRAY>
 */
    else if (tsc_form_load_proc_mem(s))
        return;
    else
        {
       p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'state', 'nominal', 'cal', or 'processor'");
        }

    }

/*-h-   VOID pvi_meas_stmts (s) .................................................
 *                                                                              :
 *      STMT        *s          - the statement that is parsed                  :
 *                                                                              :
 *      Options:                                                                :
 *                                                                              :
 *          measure pvi |v   | on chan <list_set_word_expr> [|average <wexpr>|] :
 *                      |i   |                               |indexed        |  :
 *                      |v_i |                                                  :
 *                      |temp|                                                  :
 *                                                                              :
 *              .... into |<word_array_expr>                     |              :
 *                        |<float_array_expr>                    |              :
 *                        | local <wexpr>   [delayed by <fexpr>] |              :
 *              ... [at event <wexpr>]                                          :
 *                                                                              :
 *          measure pvi raw |average <wexpr>| into | <wexpr> |                  :
 *                          |samples <wexpr>|      | <fexpr> |                  :
 *..............................................................................:
 */
VOID pvi_meas_stmts (STMT *s)
    { 
    E_LIST *el = NULL, *el_delay = NULL;
    FP_LIST *fp_chan, *fp_delay = NULL, *fp_event = NULL;
    LVAL lv;
 
    WORD meas_mode = 0;
    WORD meas_type = PVI_SINGLE_MEAS;
    WORD variable_type = 0;
    BOOL meas_local = NO;


/* ... MEAS PVI V | I | V_I | TEMP .... */
    if ( (found_id("v") && (meas_mode = PVI_MEAS_CHAN_V)) ||
        (found_id("i") && (meas_mode = PVI_MEAS_CHAN_I)) ||
        (found_id("v_i") && (meas_mode = PVI_MEAS_CHAN_V_I)) ||
        (found_id("temp") && (meas_mode = PVI_MEAS_CHAN_TEMP)) )
        {
    /* ... ON CHAN <list_set_word_expr> ... */
        need_id("on");
        need_id("chan");
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);

   /* ...[AVERAGE <wexpr> ] or [INDEXED] ... */
        if ( (found_id("average") && (meas_type = PVI_AVG_MEAS)) ||
            (found_id("indexed") && (meas_type = PVI_INDEXED_MEAS)) ||
            (meas_type == PVI_SINGLE_MEAS) )
            {
            if (meas_mode == PVI_MEAS_CHAN_TEMP && meas_type != PVI_SINGLE_MEAS)
                {
                p_error(BAD_OPTION, "'average' or 'index'", 
                    "'measure pvi temp'");
                }
            else
                {
                el = tsc_fill_int_el(ST_WORD, meas_type);
                if (meas_type == PVI_AVG_MEAS)
                    tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
                }
            }
    /* INTO <flt_word_array_expr> | LOCAL <wexpr> ... */
        need_id("into");                    
        
        /* INDEXED MEAS must use a local variable */
        if ( (meas_type == PVI_INDEXED_MEAS && need(K_LOCAL)) ||
            found(K_LOCAL) )
            {
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            if (meas_mode == PVI_MEAS_CHAN_V)
                meas_mode = PVI_MEAS_LCL_V;
            else if (meas_mode == PVI_MEAS_CHAN_I)
                meas_mode = PVI_MEAS_LCL_I;
            else if (meas_mode == PVI_MEAS_CHAN_V_I)
                meas_mode = PVI_MEAS_LCL_V_I;
            else if (meas_mode == PVI_MEAS_CHAN_TEMP)
                meas_mode = PVI_MEAS_LCL_TEMP;
            meas_local = YES;
            }
        else if (meas_local == NO && meas_type == PVI_INDEXED_MEAS)
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "Indexed Meas Only Allowed Into Local Variable");
            }
        else
            {                    
/******************************************************************
            get_lval(&wd_flt_array_typ, &lv, SCALAR);              
******************************************************************/
            get_lval(&all_num_array_typ, &lv, SCALAR);              
            switch (lv.typ.base_typ)
                {
                case  ST_WORD:
                    variable_type = PVI_WORD_VAL;
                    break;

                case  ST_FLOAT:
                    variable_type = PVI_FLOAT_VAL;
                    break;

                default:
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'word', 'word array','float', or 'float array'");
                    break;
                }
            if (variable_type != 0)
                {
                tsc_fill_and_append_int_el(&el, ST_WORD, variable_type);
                }
            tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
            }
        /* ... [DELAYED BY <fexpr>] ... */
        if (found_id("delayed"))
            {
            if (meas_type != PVI_AVG_MEAS)
                {
                if (meas_type == PVI_INDEXED_MEAS)
                    {
                    p_error(BAD_OPTION, "'delayed by <fexpr>'", 
                        "'measure pvi indexed'");
                    }
                else
                    {
                    p_error(BAD_OPTION, "'delayed by <fexpr>'", 
                        "'measure pvi'");
                    }
                }
            else
                {
                need(K_BY);
                fp_delay = tsc_build_fp(PVI_MEAS_DELAY, tsc_get_el(float_typ, DEFAULT_TC));
                }
            }
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(meas_mode, el),
            fp_delay, fp_event, fp_end);

        }   /* end of found_id(v, i, v_i, or temp) */
/* ... RAW {AVERAGE <WEXPR> INTO <WEXPR> | <FEXPR> */
    else if (found_id("raw"))
        {
        if (found_id("average"))
            {
            el = tsc_fill_int_el(ST_WORD, PVI_MEAS_RAW_AVG);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            }
        else if (found_id("samples"))
            {
            el = tsc_fill_int_el(ST_WORD, PVI_MEAS_RAW_POINTS);
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'average' or 'samples'");
            }
        need_id("into");
        get_lval(&wd_flt_array_typ, &lv, SCALAR);
        switch (lv.typ.base_typ)
            {
            case ST_WORD:
                variable_type = PVI_WORD_VAL;
                break;

            case ST_FLOAT:
                variable_type = PVI_FLOAT_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "bad measure pvi raw variable type");
                break;
            }
        if (variable_type != 0)
            {
            tsc_fill_and_append_int_el(&el, ST_WORD, variable_type);
            }
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_MEAS_RAW, el),
            fp_end);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'v', 'i', 'v_i', 'temp' or 'raw'");
        }
    }

/*-h-   VOID pvi_open_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          open pvi cbits <list_set_word_expr> [at event <wexpr>]            :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_open_stmts (STMT *s)
    { 
    FP_LIST *fp, *fp_cbits, *fp_event = NULL;

/* ... OPEN PVI CBITS <l_s_or_word_expr> [AT EVENT <wexpr>] */

    need_id("cbits");
        {
        /****** fill_fp(cbits_list) ********/
        fp_cbits = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);
        fp = tsc_build_fp(PVI_OPEN_CBITS, (E_LIST *)NULL);
                                                          
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_cbits, fp_event, fp_end);
        }                                    
    }

/*-h-   VOID pvi_read_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          read pvi ---> <word_lword_flt_expr> into <adr_expr>                :
 *                    |                                                        :
 *                    |-> cbits ---> into |local <wexpr>|                      :
 *                    |          |        |<wexpr>      |                      :
 *                    |          \-> from local <wexpr> into <wexpr>           :
 *                    |                                                        :
 *                    |-> alarms into <set_expr>                               :
 *                    |                                                        :
 *                    |-> chan <list_set_word_expr> [from local <wexpr>] ...   :
 *                    |         ... into |<flt_array_expr>| [at event <wexpr>] :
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
 *.............................................................................:
 */
VOID pvi_read_stmts (STMT *s, LEX_VAL)
    {
    E_LIST *el = NULL;
    FP_LIST *fp_chan = NULL, *fp_event = NULL;
    LVAL lv;

    WORD op_code = 0, operand = 0, cal_factor_type = 0;

/* ... READ PVI ?*_ADR <lwexpr> INTO <?*expr>... */
    if (tsc_form_read_adr(s))
        return;             

/* ... READ PVI CBITS INTO ... */
    if (found_id("cbits"))
        {
    /* ... FROM LOCAL <wexpr> INTO <wexpr> */
        if (found_id("from"))
            {
            need(K_LOCAL);
            el = tsc_get_el(word_typ, DEFAULT_TC);
            need_id("into");
        /* ...<wexpr> ... */
            get_lval(&word_typ, &lv, DEFAULT_TC);
            
            op_code = PVI_READ_CBITS_FROM_LCL;
            }
    /* ... INTO [LOCAL] <wexpr> */
        else if (found_id("into"))
            {
            op_code = PVI_READ_CBITS;
             
        /* ... [LOCAL] <wexpr>... */
            if (found(K_LOCAL))
                {
                el = tsc_get_el(word_typ, DEFAULT_TC);
                op_code = PVI_READ_CBITS_TO_LCL;
                }
            else
                {
            /* ...<wexpr> ... */
                get_lval(&word_typ, &lv, DEFAULT_TC);
                }
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'from' or 'into'");
            }
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif

        /* check to see if we need a READ action packet ... */
        if (op_code == PVI_READ_CBITS || op_code == PVI_READ_CBITS_FROM_LCL)
            {
            tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
            }

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(op_code, el), fp_event,
            fp_end);
        }   /* end of "cbits" */                         

/* ... READ PVI ALARMS INTO <set_expr> [AT EVENT <wexpr>] */
    else if (found_id("alarms"))
        {
        need_id("into");                 
        get_lval(&wd_lwd_array_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
/***************************************
        get_lval(&set_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SET, &lv);
****************************************/

#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_READ_ALARMS, (E_LIST *)NULL), fp_event,
            fp_end);
        }   /* end of "alarm" */                                       

/* ... READ PVI CHAN <l_s_w_expr> FROM LOCAL <wexpr> [AT EVENT <wexpr>] */
    else if (found_id("chan"))
        {
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);

    /* ... FROM LOCAL <wexpr> ... */
        need_id("from");
        need(K_LOCAL);
        el = tsc_get_el(word_typ, DEFAULT_TC);

        need_id("into");
/**************************************************
        get_lval(&flt_array_typ, &lv, SCALAR);     
**************************************************/
        get_lval(&all_num_array_typ, &lv, SCALAR);     

        if (lv.typ.base_typ != ST_FLOAT)
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'word', 'word array','float', or 'float array'");
           }
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);


        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, tsc_build_fp(PVI_READ_CHAN_FROM_LCL, el),
            fp_event, fp_end);

        }   /* end of "chan" */

/* ... READ PVI USED/UNUSED SEQUENCER MEMORY INTO <lwexpr> */
    else if ( (found_id("used") && (operand = PVI_USED_SEQ_MEM)) ||
        (found_id("unused") && (operand = PVI_UNUSED_SEQ_MEM)) )
        {
        need_id("sequencer");
        need_id("memory");
        need_id("into");
       
        get_lval(&unsigned_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);

        el = tsc_fill_int_el(ST_WORD, operand);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_READ_SEQ_MEM_SIZE, el),
            fp_end);
        }
/* ...READ PVI CAL FACTOR <WEXPR> INTO <WORD_DBLE_EXPR> */
    else if (found_id("cal"))
        {
        need_id("factor");
        el = tsc_get_el(word_typ, DEFAULT_TC);
        need_id("into");
        get_lval(&all_typ, &lv, DEFAULT_TC);
        switch (lv.typ.base_typ)
            {
            case ST_WORD:
                cal_factor_type = PVI_WORD_VAL;
                break;

            case ST_LONG:
            case ST_UNSIGNED:
                cal_factor_type = PVI_LWORD_VAL;
                break;

#ifdef PVI_FLOAT_CALS_EVER_EXIST
            case ST_FLOAT:
                cal_factor_type = PVI_FLOAT_VAL;
                break;     
#endif

            case ST_DOUBLE:                
                cal_factor_type = PVI_DBLE_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "bad cal factor type");
                break;
            }
        tsc_fill_and_append_int_el(&el, ST_WORD, cal_factor_type);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_RD_CAL_FACTOR, el), 
            fp_end);
        }
/* ... READ PVI PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
 *          W_ADR/L_ADR/F_ADR WITH <ARRAY>
 */
    else if (tsc_form_read_proc_mem(s))
        return;
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'cbits', 'alarms', 'chan', 'used/unused', or 'processor'");
        }
    }
/*-h-   VOID pvi_reset_stmts (s) .......................................
 *                                                                     :
 *      STMT        *s          - the statement that is parsed         : 
 *                                                                     :
 *      Options:                                                       :
 *                                                                     :
 *          reset pvi                                                  :
 *                                                                     :
 *  NOTE: This routine must also clear any existing PM line connections:
 *                                                                     :
 *.....................................................................:
 */
VOID pvi_reset_stmts(STMT *s)
    {  
    E_LIST *p, *pp;
    FP_LIST *fp = NULL;
                  
/* ... RESET PVI */
    if (found(K_LOCAL))
        {
        need_id("variable");
        p = tsc_get_el(word_typ, DEFAULT_TC);
        fp = tsc_build_fp(PVI_RESET_LCL_VAR, p);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
        }
    else if (found(L_EOL))
        {
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_RESET, (E_LIST *)NULL), fp_end);
        /* now, send a action packet to the PM, telling it to disconnect all
         * PVI connections
        */
        p = tsc_fill_int_el(ST_WORD, 1);
        pp = (E_LIST *)calloc(1, sizeof(E_LIST));
        pp->expr = convert_int_to_set(p->expr);

        send_pm_clk_packet(s, pp, PM_BIDIR_RELEASE, 0,
            BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL);
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'end of line'");
        }
    }

/*-h-   VOID pvi_set_stmts (s) ................................................................
 *                                                                                            :
 *      STMT        *s          - the statement that is parsed                                :
 *                                                                                            : 
 *      Options:                                                                              :
 *                                                                                            :
 *          set pvi ---> <adr_expr> to <word_lword_flt_expr>                                  :
 *                   |-> debug flag to <wexpr>                                                :
 *                   |-> max ---> stored state to <wexpr>                                     :
 *                   |        \-> local variable to <wexpr>                                   :
 *                   |        \-> sequence to <wexpr>                                         :
 *                   |                                                                        :
 *                   |-> local variable size to <wexpr>                                       :
 *                   |                                                                        :
 *                   |-> operating range to vmax <fexpr> vmin <fexpr> imax <fexpr> ...        :
 *                   |                                                                        :
 *                   |-> cbits to <wexpr>                                                     :
 *                   |                                                                        :
 *                   |-> flag | high |                                                        :
 *                   |        | low  |                                                        :
 *                   |                                                                        :
 *                   |-> sequencer | wait <fexpr>      |                                      :
 *                   |             | data to <lw_expr> |                                      :
 *                   |             | trace [on | off]  |                                      :
 *                   |                                                                        :
 *                   |-> power | on  |                                                        :
 *                   |         | off |                                                        :
 *                   |                                                                        :
 *                   |-> chan <list_set_word_expr> ...                                        :
 *                   |                                                                        :
 *                          #ifdef PVI_PHASE_2                                                :
 *                   \    ... ---> clamps to [| vmax <fexpr> |]                               :
 *                             |              | vmin <fexpr> |                                :
 *                             |              | imax <fexpr> |                                :
 *                          #endif                                                            :
 *                             |                                                              :
 *                          #ifdef PVI_PHASE_N                                                :
 *                             |-> control to | internal | [at event <wexpr>]                 :
 *                             |              | external |                                    :
 *                             |              | ext_int  |                                    :
 *                             |              | gnd      |                                    :
 *                          #endif                                                            :
 *                             |                                                              :
 *                             |-> voltage loop for minimum | rise time     | ...             :
 *                             |                            | settling time |                 :
 *                             |                            | overshoot     |                 :
 *                             |        ... [with cap load of <fexpr>] [lpf1khz]              :
 *                             |                                                              :
 *                             |-> current loop for minimum load of <fexpr> [lpf1khz]         :
 *                             |                                                              :
 *                             |-> to fi <fexpr> [imax <fexpr>]                               :
 *                                    ... [measure v max <fexpr> [lpf1khz] ] ...              :
 *                             |      ... [measure i] [at event <wexpr>]                      :
 *                             |                                                              :
 *                             \-> to fv <fexpr> [vmax <fexpr>]                               :
 *                                    ... [measure v max <fexpr> [lpf1khz] ] ...              :
 *                                    ... [measure i max <fexpr>]                             :
 *                                    ... [at event <wexpr>]                                  :
 *                                                                                            :
 *............................................................................................:
 */                                                                                           
VOID pvi_set_stmts (STMT *s)
    {
    E_LIST  *el = NULL, *comp_v_el = NULL, *max_val_el = NULL, *cap_load = NULL;
    E_LIST *r_load = NULL;
    E_LIST *lpf_el = NULL, *meas1_el = NULL, *meas2_el = NULL, **p_meas;
    FP_LIST *fp = NULL, *fp_chan = NULL, *fp_event = NULL;
    WORD    op_code, operand, lpf;
    BOOL    found_clamp = NO;


/* ... SET PVI ?*_ADR <lwexpr> TO <?*expr>..., or
 * ... SET PVI DEBUG FLAG TO ON | OFF | <wexpr>
 */       
    if (tsc_form_set_adr(s) || tsc_form_set_debug_flag(s))
        return;

/* ... SET PVI MAX... */
    if (found_id("max"))
        {                   
        /* ... STORED STATE TO <wexpr> ... */
        if (found_id("stored"))
            {
            need_id("state");
            need(K_TO);
            el = tsc_get_el(word_typ, DEFAULT_TC);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(TM_ALLOT_SS, el),
                fp_end);
            }
        /* ... LOCAL VARIABLE TO <wexpr>... */
        else if (found(K_LOCAL))
            {
            need_id("variable");
            need(K_TO);
            el = tsc_get_el(word_typ, DEFAULT_TC);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(PVI_SET_MAX_LCL_VAR, el),
                fp_end);
            }                                             
        /* ... SEQUENCE TO <WEXPR> */
        else if (found_id("sequence"))
            {
            need(K_TO);
            el = tsc_get_el(word_typ, DEFAULT_TC);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(PVI_SET_MAX_SEQUENCE, el),
                fp_end);
            }
        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'stored' or 'local' or 'sequence'");
        }
 
/* ... SET PVI LOCAL VARIABLE <wexpr> SIZE TO <wepxr> */
    else if (found(K_LOCAL))
        {                   
        need_id("variable");
        el = tsc_get_el(word_typ, DEFAULT_TC);
        need_id("size");
        need(K_TO);
        tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fill_fp(PVI_SET_LCL_VAR_DEPTH, el),
            fp_end);
        }

/* ... SET PVI OPERATING RANGE VMAX <fexpr> VMIN <fexpr> IMAX <fexpr>... FOR <fexpr> SECONDS */                                        
    else if (found_id("operating"))
        { 
        need_id("range");
        need(K_TO);

        need_id("vmax");
        el = tsc_get_el(float_typ, DEFAULT_TC);

        need_id("vmin");
        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);

        need_id("imax");
        tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                       
        op_code = PVI_SET_OPER_RANGE;
        if (found_id("with"))
            {
            need_id("compliance");
            need_id("voltage");
            need(K_OF);
            tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
            op_code = PVI_SET_OPER_RANGE_WITH_CV;
            } 
        fp = tsc_build_fp(op_code, el);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
        }

/* ... SET PVI CHAN <lst_set_or_word_expr>... */
    else if (found_id("chan"))
        {                                       
        /* get and convert the channel list to a set expression */
        /****** fill_fp(chan_list) ********/
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);

        /* ... VOLTAGE LOOP FOR MINIMUM ... */
        if (found_id("voltage"))
            {           
            op_code = PVI_SET_CHAN_VLOOP;
            operand = 0;
            lpf = PVI_LPF_OFF;

            need_id("loop");
            need(K_FOR);
            need_id("minimum");
            if ( (found_id("rise") && found_id("time") && (operand = PVI_MIN_RISE_TIME))
                || (found_id("settling") && found_id("time") && (operand = PVI_MIN_SETTLING_TIME))
                || (found_id("overshoot") && (operand = PVI_MIN_OVERSHOOT)))
                {
                el = tsc_fill_int_el(ST_WORD, operand);
                if (found_id("with"))
                    {
                    need_id("cap");
                    need(K_LOAD);
                    need(K_OF);
                    cap_load = tsc_get_el(float_typ, DEFAULT_TC);
                    op_code = PVI_SET_CHAN_VLOOP_WITH_CAPL;
                    }
                if (found_id("lpf1khz"))
                    {         
                    lpf = PVI_LPF_1KHZ;
                    }
                tsc_fill_and_append_int_el(&el, ST_WORD, lpf);
                if (op_code == PVI_SET_CHAN_VLOOP_WITH_CAPL)
                    tsc_append_el(&el, cap_load);
                fp = tsc_build_fp(op_code, el);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'rise', 'settling' or 'overshoot'");
                }
            } 
        /* ... CURRENT LOOP [FOR MINIMUM ...] [ LPF1KHZ] */
        else if (found_id("current"))
            {
            need_id("loop");

            op_code = PVI_SET_CHAN_ILOOP;
            operand = PVI_CHAN_ILOOP_NO_RMIN;
            lpf = PVI_LPF_OFF;
                        
            if (found(K_FOR))
                {
                need_id("minimum");
                need(K_LOAD);
                need(K_OF);
                r_load = tsc_get_el(float_typ, DEFAULT_TC);
                operand = PVI_CHAN_ILOOP_RMIN;
                }
            if (found_id("lpf1khz"))
                {         
                lpf = PVI_LPF_1KHZ;
                }
            if (!found(L_EOL))
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'end of line'");
                }
            else
                {
                el = tsc_fill_int_el(ST_WORD, operand);
                if (operand == PVI_CHAN_ILOOP_RMIN)
                    tsc_append_el(&el, r_load);
                tsc_fill_and_append_int_el(&el, ST_WORD, lpf);
                fp = tsc_build_fp(op_code, el);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                }
            }  
#ifdef PVI_PHASE_2      /* as of 7/16/91, hardware to support channel
                         * clamps delayed until phase 2
                         */
        /* ...CLAMPS TO .... */
        else if (found_id("clamps"))
            { 
            need(K_TO);            
            operand = 0;
            while ( (found_id("vmax") && (operand = PVI_CHAN_VMAX_CLAMP)) ||
                (found_id("vmin") && (operand = PVI_CHAN_VMIN_CLAMP)) ||
                (found_id("imax") && (operand = PVI_CHAN_IMAX_CLAMP)) )
                {
                tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, operand);
                tsc_get_and_append_el(&el, float_typ, DEFAULT_TC);
                }

            if (operand != 0)
                {
                fp = tsc_build_fp(PVI_SET_CHAN_CLAMPS, el);
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_end);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'vmax', 'vmin', or 'imax'");
                }
            }
#endif
#ifdef PVI_PHASE_N  /* as of 7/16/91, hardware group believes this
                     * will never be implemented
                     */
        /* ... CONTROL TO ... */
        else if (found_id("control"))
            {  
            operand = 0;

            need(K_TO);
            if ( (found_id("internal") && (operand = PVI_INTERNAL))
                || (found_id("external") && (operand = PVI_EXTERNAL))
                || (found_id("ext_int") && (operand = PVI_EXT_INT))
                || (found_id("gnd") && (operand = PVI_GROUND)) )
                { 
                fp = tsc_build_fp(PVI_SET_CHAN_CONTROL, tsc_fill_int_el((WORD) ST_WORD, operand));
#ifdef PVI_PHASE_2
                fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_event, fp_end);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'internal', 'external', 'ext_int' or 'gnd'");
                }
            }
#endif
        /* ... TO FI | FV ... */
        else if (found(K_TO))
            {
            op_code = operand = 0;
            if ( (found_id("fi") && (op_code = PVI_SET_CHAN_FI_MODE))
                || (found_id("fv") && (op_code = PVI_SET_CHAN_FV_MODE)) )
                {
                el = tsc_get_el(float_typ, DEFAULT_TC);
                
                /* set operand up, in case imax <> or vmax <> isn't specified */
                operand = PVI_CHAN_NO_MAX;

                /* ... [IMAX <fexpr>, or VMAX <fexpr>] ... ??  */

                if ( ((op_code == PVI_SET_CHAN_FI_MODE) && found_id("imax") &&
                        (operand = PVI_CHAN_IMAX)) ||
                     ((op_code == PVI_SET_CHAN_FV_MODE) && found_id("vmax") &&
                        (operand = PVI_CHAN_VMAX)) )
                    {
                    max_val_el = tsc_get_el(float_typ, DEFAULT_TC);
                    }
                else
                    {
                    max_val_el = tsc_fill_flt_el( ST_FLOAT, el->expr->value.vals.dn);
                    }
                tsc_fill_and_append_int_el(&el, ST_WORD, operand);

                /* now, append max_val_el, if necessary  */
                if (operand != PVI_CHAN_NO_MAX)
                    tsc_append_el(&el, max_val_el);

                /* look for the optional [MEASURE V | I MAX <fexpr>] ...clauses */
                while(found(K_MEASURE))
                    {             
                    if (meas1_el == NULL)
                        p_meas = &meas1_el;
                    else if (meas2_el == NULL)
                        p_meas = &meas2_el;
                    *p_meas = parse_set_meas(s, &el, &lpf_el, max_val_el, op_code);
                    }   /* end of while(found(K_MEASURE)) */
                if (lpf_el == NULL)
                    {
                    /* default LPF to OFF */
                    lpf_el = tsc_fill_int_el(ST_WORD, PVI_LPF_OFF);
                    }                       
                /* and append lpf_el to the E_LIST */
                tsc_append_el(&el, lpf_el);
                 
                if (meas1_el != NULL)
                    tsc_append_el(&el, meas1_el);
                if (meas2_el != NULL)
                    tsc_append_el(&el, meas2_el);

                fp = tsc_build_fp(op_code, el);
#ifdef PVI_PHASE_2
                fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp_chan, fp, fp_event, fp_end);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'fi' or 'fv'");
                }
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'voltage', 'current' or 'to'");
            }
        }
/* ... SET PVI FLAG HIGH | LOW */
    else if (found_id("flag"))
        {
        operand = 0;
        if ((found_id("high") && (operand = PVI_FLAG_HIGH))
            || (found_id("low") && (operand = PVI_FLAG_LOW)))
            {
            el = tsc_fill_int_el(ST_WORD, operand);
            fp = tsc_build_fp(PVI_SET_FLAG, el);
#ifdef PVI_PHASE_2
            fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_event, fp_end);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'high' or 'low'");                         
            }      
        }                        
/* ... SET PVI CBITS TO <l_s_or_word_expr> */
    else if (found_id("cbits"))
        {
        need(K_TO);
        fp = tsc_build_fp(PVI_SET_CBITS, (E_LIST *)NULL);
        /****** fill_fp(cbits_list) ********/
        fp_chan = tsc_parse_ch_expr(chid_typ, pvi_set_size, PVI_CH_WORD,
                    PVI_CH_SET, PVI_CH_CLIST, PVI_CH_VLIST);
        tsc_append_fp(&fp, fp_chan);
                                                          
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_event, fp_end);
        }
                                    
/* ... SET PVI SEQUENCER ... */
    else if (found_id("sequencer"))
        {                      
    /* ...TO WAIT FOR <fexpr> SECONDS */
        if (found(K_WAIT))
            {
            el = tsc_get_el(float_typ, DEFAULT_TC);
            fp = tsc_build_fp(PVI_SET_SEQ_WAIT, el);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
            }
    /* ...DATA TO <lw_expr> */
        else if (found_id("data"))
            {
            need(K_TO);
            el = tsc_get_el(lword_typ, DEFAULT_TC);
            fp = tsc_build_fp(PVI_SET_SEQ_DATA, el);
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
            }
    /* ...TRACE ON | OFF */
        else if (found_id("trace"))
            {
            operand = 0;
            if (found_id("on"))
                {       
                fp = tsc_build_fp(PVI_SET_SEQ_TRACE,
                        tsc_fill_int_el(ST_WORD, PVI_ON));
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            else if (found_id("off"))
                {
                fp = tsc_build_fp(PVI_SET_SEQ_TRACE,
                        tsc_fill_int_el(ST_WORD, PVI_OFF));
                tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'on' or 'off'");                         
                }
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'wait', 'data', or 'trace'");                         
            }      
        }                                              
/* ... SET PVI POWER ON | OFF */
    else if (found_id("power"))
        { 
        operand = 0;
        if ((found_id("on") && (operand = PVI_ON))
            || (found_id("off") && (operand = PVI_OFF)))
            {                                                
            fp = tsc_build_fp(PVI_SET_RPS_MODE,
                tsc_fill_int_el(ST_WORD, operand));
            tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, fp, fp_end);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'on' or 'off'");                         
            }      
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'max','local','operating','chan','flag','cbits','sequencer' or 'power'");                         
        }
    }


/*-h-   VOID pvi_start_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          start pvi sequence <wexpr> [loop <wexpr>] [at event <wexpr>]       :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_start_stmts (STMT *s)
    { 
    FP_LIST *fp_event = NULL;
    E_LIST *el;

/* ... START PVI SEQUENCE <wexpr> ... */
    need_id("sequence");
    el = tsc_get_el(word_typ, DEFAULT_TC);
                  
#ifdef SEQ_USING
/* ... [USING STATE <wexpr> | NO STATE] ... */
    if (found_id("using"))
        {                              
        if (found_id("state"))
            {
            tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
            }
        else if (found_id("no"))
            {
            need_id("state");
            tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, PVI_NO_STATE);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'state', or 'no'");
            }
        }       
#endif

/* ... [LOOP <wexpr>] ... */    
    if (found_id("loop"))
        {                   
        tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
        }
    else
        {
        tsc_fill_and_append_int_el(&el, ST_WORD, 1);
        }
#ifdef PVI_PHASE_2
    fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_START_SEQUENCE, el), fp_event,
        fp_end);

    }
/*-h-   VOID pvi_stop_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          stop pvi sequence [at event <wexpr>]                               :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_stop_stmts (STMT *s)
    {
    FP_LIST *fp_event = NULL;
        
/* ... STOP PVI SEQUENCE [ AT EVENT <wexpr> */
    need_id("sequence");

#ifdef PVI_PHASE_2
    fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_STOP_SEQUENCE, (E_LIST *)NULL),
        fp_event, fp_end);
    }

/*-h-   VOID pvi_store_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          store pvi ---> state <wexpr> [at event <wexpr>]                    :
 *                     \-> cal factor |dble_flt_word_lword_expr> into <wexpr>  :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_store_stmts (STMT *s)
    {    
    FP_LIST *fp_event = NULL;
    E_LIST *el, *cal_factor;
    WORD cal_factor_type = 0;

/* ... STORE PVI STATE <wexpr> [AT EVENT <wexpr>] */
    if (found_id("state"))
        {                                          
        el = tsc_get_el(word_typ, DEFAULT_TC); 
/*        el = el;*/
        tsc_fill_and_append_int_el(&el, ST_WORD, 0);    /* system stored state compatibility */
#ifdef PVI_PHASE_2
        fp_event = tsc_parse_at_event(PVI_AT_EVENT, &pvi_opt);
#endif

        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(TM_STORE_STATE, el),
            fp_event, fp_end);
        }
/* ... STORE PVI CAL FACTOR <w_lw_flt_dble_expr> into <wexpr> */
    else if (found_id("cal"))
        {                                                       
        need_id("factor");
        cal_factor = tsc_get_el(all_typ, DEFAULT_TC);
        switch (cal_factor->expr->typ.base_typ)
            {
            case  ST_WORD:
                cal_factor_type = PVI_WORD_VAL;
                break;

            case  ST_LONG:
            case  ST_UNSIGNED:
                cal_factor_type = PVI_LWORD_VAL;
                break;

#ifdef PVI_FLOAT_CALS_EVER_EXIST
            case  ST_FLOAT:
                cal_factor_type = PVI_FLOAT_VAL;
                break;
#endif

            case  ST_DOUBLE:                
                cal_factor_type = PVI_DBLE_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "bad cal factor type");
                break;
            }        
        el = tsc_fill_int_el(ST_WORD, cal_factor_type);

        need_id("into");
        tsc_get_and_append_el(&el, word_typ, DEFAULT_TC);
    
        tsc_append_el(&el, cal_factor);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_STORE_CAL_FACTOR, el),
            fp_end);
        }                 
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'state', or 'cal'");
        }
    }
/*-h-   VOID pvi_write_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Options:                                                               :
 *                                                                             :
 *          write pvi cal factors                                              :
 *                                                                             :
 *.............................................................................:
 */
VOID pvi_write_stmts (STMT *s)
    { 

/* ... WRITE PVI CAL FACTORS DAY */
    need_id("cal");
    need_id("factors");
    
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(PVI_WRITE_CAL_FACTORS, (E_LIST *)NULL),
        fp_end);
    }




