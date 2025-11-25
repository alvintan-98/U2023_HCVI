/*******************************************************************************
 *  rf02_stmts.c - Parser for LTX2 RF02 test statements
 *
 *      Copyright 1989, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  rf02_stmts.c - Parser for LTX2 Radio Frequency 02
 *                           
 *
 *  EXPORT VOID rf02_set_stmts (STMT *s)
 *  EXPORT VOID rf02_connect_stmts (STMT *s)
 *  EXPORT VOID rf02_disconnect_stmts (STMT *s)
 *  EXPORT VOID rf02_gate_stmts (STMT *s, WORD g_state)
 *  EXPORT VOID rf02_store_stmts (STMT *s)
 *  EXPORT VOID rf02_load_stmts (STMT *s)
 *  EXPORT VOID rf02_measure_stmts (STMT *s)
 *  EXPORT VOID rf02_init_stmts (STMT *s)
 *  
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  Jan-10-91   HCM     Ansified file.
 *  Dec-18-91   HCM     File created.
 *
 *******************************************************************************
 */  

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/rf02_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/tsc_subs.h"
#include "include/globals.h"
#include "include/heap.h"
#include "include/statement.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/t_stmts_util.h" 
#include "include/bif.h"
#include "include/expr.h" 
#include "include/rf02_fcttab.h" 

/* PRIVATE FUNCTIONS used to parse calibrate rf02 statement */
PRIVATE FP_LIST *parse_word_set_list ( VOID );
PRIVATE VOID rf02_list_to_set (FP_LIST *fp_rf02_list_to_set);


/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */
 
/*-h- EXPORT VOID rf02_set_stmts (STMT *s) .....................................
 *
 *  SYNTAX :
 *  
 *  1.  set rf02 <rf02_id> [level to <float>] [max <float>] [freq to <double>]                      
 *
 *  2.  set rf02 <rf02_id> aux source [level to <float>] [freq to <double>] 
 *
 *  3.  set rf02 <rf02_id> measure [to max <float>] [freq to <double>] [| long  |]
 *                                                                      | short |
 *                                                                      | async |
 *                                                                      |       |
 *..............................................................................
 */ 

EXPORT VOID rf02_set_stmts 
    (
    STMT *s
    )
    {
    E_LIST  *el_set;
    FP_LIST *fp_set;

    el_set = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
     

    if (found_id ("level"))
    /* SET RF02 <WORD> LEVEL: to <float> [max <float>] [freq to <double>] */
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
        if (found (L_EOL))
            fp_set = tsc_build_fp (RF02_SET_LEVEL, el_set);
        else if (found_id ("max"))
        /* ... MAX: <float> [freq to <double>] */
            { 
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            if (found (L_EOL))
                fp_set = tsc_build_fp (RF02_SET_LEVEL_MAX, el_set);
            else if (found_id ("freq"))
                {
                need (K_TO);
                tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);   
                fp_set = tsc_build_fp (RF02_SET_LEVEL_MAX_FREQ, el_set);
                }                                       
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'freq' or 'end of line'");
            }
        else if (found_id ("freq"))
        /* ... FREQ: to <double> */
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);   
            fp_set = tsc_build_fp (RF02_SET_LEVEL_FREQ, el_set);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'max', 'freq' or 'end of line'");
        }                    


    else if (found_id ("max"))
    /* SET RF02 <WORD> MAX: <float> [freq to <double>] */
        { 
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
        if (found (L_EOL))
            fp_set = tsc_build_fp (RF02_SET_MAX, el_set);
        else if (found_id ("freq"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);   
            fp_set = tsc_build_fp (RF02_SET_MAX_FREQ, el_set);
            }                                       
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                     "'freq' or 'end of line'");
        }


    else if (found_id ("freq"))
    /* SET RF02 <WORD> FREQ: to double */
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);   
        fp_set = tsc_build_fp (RF02_SET_FREQ, el_set);
        }


    else if (found_id ("aux"))
    /* SET RF02 <WORD> AUX: source [level to <float>] [freq to <double>] */
        {
        need_id ("source");
        if (found_id ("level"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
            if (found (L_EOL))
                fp_set = tsc_build_fp (RF02_SET_AUX_LEVEL, el_set);
            else if (found_id ("freq"))
                {
                need (K_TO);
                tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC); 
                fp_set = tsc_build_fp (RF02_SET_AUX_LEVEL_FREQ, el_set);
                }
            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'freq' or 'end of line'");
            }
        else if (found_id ("freq"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC); 
            fp_set = tsc_build_fp (RF02_SET_AUX_FREQ, el_set);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'level' or 'freq'");
        }


    else if (found (K_MEASURE)) 
    /* SET RF02 <WORD> MEASURE: [to max <float>] [freq to <double>] [long/short/async/option] */
        {
        if (found (K_TO))
            {
            need_id ("max");
            tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC); 
            if (found (L_EOL))
                {
                fp_set = tsc_build_fp (RF02_SET_MEAS_MAX, el_set);
                }
            else if (found_id ("freq")) 
                {
                need (K_TO);
                tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);
                if (found (L_EOL))
                    fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_FREQ, el_set);
                else if (found_id ("long"))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPT);
                    fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_FREQ_OPT, el_set);
                    }
                else if (found (K_SHORT))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPT);
                    fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_FREQ_OPT, el_set);
                    }
                else if (found_id ("async"))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPT);
                    fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_FREQ_OPT, el_set);
                    }
                else if (found_id ("option"))
                    {
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, OPTION_OPT);
                    fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_FREQ_OPT, el_set);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                      "'long', 'short', 'async', 'option' or 'end of line'");
                }
            else if (found_id ("long"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_OPT, el_set);
                }
            else if (found (K_SHORT))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_OPT, el_set);
                }
            else if (found_id ("async"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_OPT, el_set);
                }
            else if (found_id ("option"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, OPTION_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_MAX_OPT, el_set);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'freq', 'long', 'short', 'async', 'option' or 'end of line'");
            }
        else if (found_id ("freq"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);
            if (found (L_EOL))
                fp_set = tsc_build_fp (RF02_SET_MEAS_FREQ, el_set);
            else if (found_id ("long"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_FREQ_OPT, el_set);
                }
            else if (found (K_SHORT))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_FREQ_OPT, el_set);
                }
            else if (found_id ("async"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_FREQ_OPT, el_set);
                }
            else if (found_id ("option"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, OPTION_OPT);
                fp_set = tsc_build_fp (RF02_SET_MEAS_FREQ_OPT, el_set);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'short', 'async', 'option' or 'end of line'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to' or 'freq'"); 
        }


    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'level', 'max', 'freq', 'aux' or 'measure'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }
        

/*-h- EXPORT VOID rf02_connect_stmts (STMT *s) .................................
 *
 *  SYNTAX :    "connect rf02 <word>"
 *..............................................................................
 */

EXPORT VOID rf02_connect_stmts
    (
    STMT *s
    )
    {   
    E_LIST  *el_conn;
    FP_LIST *fp_conn;

    el_conn = (E_LIST *)NULL;
    fp_conn = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
    fp_conn = tsc_build_fp (RF02_CONNECT, el_conn);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
    } 


/*-h- EXPORT VOID rf02_disconnect_stmts (STMT *s) ..............................
 *
 *  SYNTAX :    "disconnect rf02 <word>"
 *..............................................................................
 */

EXPORT VOID rf02_disconnect_stmts 
    (
    STMT *s
    )
    {   
    E_LIST  *el_disconn;
    FP_LIST *fp_disconn;

    el_disconn = (E_LIST *)NULL;
    fp_disconn = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_disconn, word_typ, DEFAULT_TC);
    fp_disconn = tsc_build_fp (RF02_DISCONNECT, el_disconn);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_disconn, fp_end);
    }   


/*-h- EXPORT VOID rf02_gate_stmts (STMT *s, WORD g_state) ......................
 *
 *  SYNTAX :    "gate on/off rf02 <word>"
 *
 *  NOTE :  Contrary to other "gate on/off ..." statements for RF02 we pass
 *          0 if "on" and 1 if "off" (Same as RF01).
 *..............................................................................
 */

EXPORT VOID rf02_gate_stmts
    (
    STMT *s,
    WORD g_state
    )
    {     
    E_LIST  *el_gate;
    FP_LIST *fp_gate;                                 

    el_gate = (E_LIST *)NULL;
    fp_gate = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_gate, word_typ, DEFAULT_TC);
    tsc_fill_and_append_int_el (&el_gate, ST_WORD, !g_state);
    fp_gate = tsc_build_fp (RF02_GATE, el_gate);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_gate, fp_end);
    } 


/*-h- EXPORT VOID rf02_store_stmts (STMT *s) ...................................
 *	
 *  SYNTAX :    "store rf02 <word> state <word>"
 *..............................................................................
 */

EXPORT VOID rf02_store_stmts 
    (
    STMT *s
    )
    {   
    E_LIST  *el_store;
    FP_LIST *fp_store;

    el_store = (E_LIST *)NULL;
    fp_store = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_store, word_typ, DEFAULT_TC);
    need_id ("state");
    tsc_get_and_append_el (&el_store, word_typ, DEFAULT_TC);
    fp_store = tsc_build_fp (RF02_STORE_STATE, el_store);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_store, fp_end);
    }
        

/*-h- EXPORT VOID rf02_load_stmts (STMT *s) ....................................
 *
 *  SYNTAX :    "load rf02 <word> state <word>"
 *..............................................................................
 */

EXPORT VOID rf02_load_stmts
    (
    STMT *s
    )
    {   
    E_LIST  *el_load;
    FP_LIST *fp_load;

    el_load = (E_LIST *)NULL;
    fp_load = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
    need_id ("state");
    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
    fp_load = tsc_build_fp (RF02_LOAD_STATE, el_load);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);
    }
 

/*-h- EXPORT VOID rf02_measure_stmts (STMT *s) .................................
 *	
 *  SYNTAX :    "measure rf02 <word> into <float>"
 *
 *              a write action packet is made for   : measure rf02 <word>
 *              and a read action packet for        : into <float>
 *..............................................................................
 */

EXPORT VOID rf02_measure_stmts
    (
    STMT *s
    )
    {   
    E_LIST  *el_meas;
    FP_LIST *fp_meas;
    LVAL     lval;

    el_meas = (E_LIST *)NULL;
    fp_meas = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_meas, word_typ, DEFAULT_TC);
    need_id ("into");
    fp_meas = tsc_build_fp (RF02_MEASURE_INTO, el_meas);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_meas, fp_end);                 

 /* Now collect destination lval and the rd_ap (i.e. read action packet) */
    get_lval (&float_typ, &lval, DEFAULT_TC);

    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
    }
 

/*-h- EXPORT VOID rf02_init_stmts (STMT *s) ....................................
 *
 *  SYNTAX :    "initialize rf02 <word>"
 *..............................................................................
 */

EXPORT VOID rf02_init_stmts
    (
    STMT *s
    )
    {   
    E_LIST  *el_init;
    FP_LIST *fp_init;

    el_init = (E_LIST *)NULL;
    fp_init = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_init, word_typ, DEFAULT_TC);
    fp_init = tsc_build_fp (RF02_INITIALIZE, el_init);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_init, fp_end);
    }

                                                              

/*
 *  CODE BELOW IS USED FOR THE RF02 CALIBRATION STATEMENT ONLY
 */ 
    
/*-h- EXPORT VOID rf02_cal_stmts (STMT *s) .....................................
 *
 *  SYNTAX :    "calibrate rf02 for state <word,set,list> ...
 *               ... [, expiration <float>] [, filename <string>]"
 *..............................................................................
 */

EXPORT VOID rf02_cal_stmts
    (
    STMT *s
    )
    {
    E_LIST  *el_cal; 
    E_LIST  *el_expiration;
    E_LIST  *el_filename;
    FP_LIST *fp_cal;
    FP_LIST *fp_word_set_list;
    FP_LIST *fp_expiration;
    FP_LIST *fp_filename;

    el_cal           = (E_LIST *)NULL;
    el_expiration    = (E_LIST *)NULL;
    el_filename      = (E_LIST *)NULL;
    fp_cal           = (FP_LIST *)NULL;
    fp_word_set_list = (FP_LIST *)NULL;
    fp_expiration    = (FP_LIST *)NULL;
    fp_filename      = (FP_LIST *)NULL;

    
    tsc_get_and_append_el (&el_cal, word_typ, DEFAULT_TC);
    need (K_FOR);
    need_id ("state");
    fp_word_set_list = parse_word_set_list();
    if (found (O_COMMA))
        {
        if (found_id ("expiration"))
            {   
            tsc_get_and_append_el (&el_expiration, float_typ, DEFAULT_TC);
            }
        else if (found_id ("filename"))
            {
            tsc_get_and_append_el (&el_expiration, float_typ, DEFAULT_TC);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_cal, fp_word_set_list, fp_filename, fp_end);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'expiration' or 'filename'");
            } 
        }
    else if (found (L_EOL))
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_cal, fp_word_set_list, fp_end);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"',' or 'end of line'");
    }

/*-h- FP_LIST  *parse_word_set_list () .....................................
 *	
 *	
 *  Parses <word, set, or list>.
 *..........................................................................
 */

PRIVATE FP_LIST *parse_word_set_list ( VOID ) 
    {
    E_LIST  *el_word_set_list;
    FP_LIST *fp_word_set_list;  

    el_word_set_list = (E_LIST *)NULL;
    fp_word_set_list = (FP_LIST *)NULL;

    /*
     *  ... <word,set,list> ... ;
     */

    tsc_get_and_append_el (&el_word_set_list, chid_typ, DEFAULT_TC);

    switch (el_word_set_list->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_word_set_list = tsc_build_fp (RF02_WORD, el_word_set_list);
            break;

        case ST_SET:
            el_word_set_list->size = RF02_SET_SIZE;
            fp_word_set_list = tsc_build_fp (RF02_SET, el_word_set_list);
            break;

        case ST_LIST:
            if (el_word_set_list->expr->e_type == X_LISTCON)
                fp_word_set_list = tsc_build_fp (RF02_LIST, el_word_set_list);
            else
                {
                el_word_set_list->flags = VD_DATA;
                fp_word_set_list = tsc_build_fp (RF02_LIST, el_word_set_list); 
                rf02_list_to_set (fp_word_set_list); 
             /* Have to convert variable data list to set with cadence calling cadence */
                }
        break;
        }
       
    return (fp_word_set_list);
    }

/*-h- VOID *rf02_list_to_set (FP_LIST *fp_rf02_list_to_set) ....................
 *  
 *  Adapted from *wbs_list_to_set in wbs_stmts.c.
 *
 *  Converts a rf02_list to a rf02_set.  This must be done because RF02 is cadence
 *  calling cadence.
 *
 *  Accepts a pointer to a rf02 function packet containing a list and converts
 *  it to a function packet containing a set.
 *
 *  REVISION HISTORY:          
 *  09-Jan-92   HCM     Converted wbs_list_to_set to rf02_list_to_set.
 *  12-Sep-91   HCM     Converted RTP's *convert_list_to_set to work with
 *                      WBS syntax.
 *  
 *..............................................................................
 */

PRIVATE VOID rf02_list_to_set (FP_LIST *fp_rf02_list_to_set)
    {
    ARG_LIST    *arg;
    PROC        *func;
    E_TERM      *term;
    E_LIST      *el_set_vd;

    el_set_vd       = (E_LIST *) calloc(1, sizeof (E_LIST));

    func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = F_LIST_TO_SET; 

    term = tree (FUNC_CALL, fp_rf02_list_to_set->elist->expr->ch_pos, (E_TERM *)NULL, (E_TERM *)NULL);
    term->value.vals.func = func;
    term->typ.base_typ = ST_SET; 
    term->typ.dim = (DIM_LIST *)NULL;

    /* Build the argument list for the function call.
    */ 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 

    arg->arg.xpr = fp_rf02_list_to_set->elist->expr;    
    arg->next = NO;

    func->args = arg;

    el_set_vd->expr = term;

    el_set_vd->size = RF02_SET_SIZE;
    fp_rf02_list_to_set->elist->next = el_set_vd;
    fp_rf02_list_to_set->opcode = RF02_SET;
    }



