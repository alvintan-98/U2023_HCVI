/*******************************************************************************
 *  wbs_stmts.c - Parser for LTX2 WBS test statements
 *
 *      Copyright  1989, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  wbs_stmts.c - Parser for LTX2 Wide Band Sampler
 *                           
 *      EXPORT VOID     wbs_start_stmts (s) 
 *      EXPORT VOID     wbs_wait_stmts (s)
 *      EXPORT VOID     wbs_disconnect_stmts (s)
 *      EXPORT VOID     wbs_connect_stmts (s)
 *      EXPORT VOID     wbs_store_stmts (s)
 *      EXPORT VOID     wbs_load_stmts (s)
 *      EXPORT VOID     wbs_set_stmts (s)
 *
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *  
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  17-Jul-92   WDC     Added set wbs time vernier statement
 *  17-Jul-92   WDC     Made 'divided by' clause in connect wbs to ms statement optional
 *  05-Nov-91  Wendy    ANSI task force
 *  18-Oct-91   HCM     File Ansified.
 *  06-Sep-91   HCM     File created.
 *                      
 *******************************************************************************
 */  

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/symbol.h"

#include "include/wbs_stmts.h"


#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/tsc_subs.h" 
#include "include/bif.h"
#include "include/expr.h" 
#include "include/heap.h"
#include "include/wbs_fcttab.h"

#include "include/subs.h"
#include "include/statement.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"

/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */
                                             

/*-h- VOID *wbs_list_to_set (FP_LIST *fp_wbs_list_to_set) ......................
 *  
 *  Adapted from *convert_list_to_set in t_stmts_util.c
 *
 *  Converts a wbs_list to a wbs_set.  This must be done because WBS is cadence
 *  calling cadence.
 *
 *  Accepts a pointer to a wbs function packet containing a list and converts
 *  it to a function packet containing a set.
 *
 *  REVISION HISTORY:
 *  12-Sep-91   HCM     Converted RTP's *convert_list_to_set to work with
 *                      WBS syntax.
 *  
 *..............................................................................
 */

VOID wbs_list_to_set (FP_LIST *fp_wbs_list_to_set)
    {

    ARG_LIST    *arg;
    PROC        *func;
    E_TERM      *term;
    E_LIST      *el_set_vd;

    el_set_vd       = (E_LIST *) calloc(1, sizeof (E_LIST));

    func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = F_LIST_TO_SET; 

    term = tree (FUNC_CALL, fp_wbs_list_to_set->elist->expr->ch_pos, (E_TERM *)NULL, (E_TERM *)NULL);
    term->value.vals.func = func;
    term->typ.base_typ = ST_SET; 
    term->typ.dim = (DIM_LIST *)NULL;

    /* Build the argument list for the function call.
    */ 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 

    arg->arg.xpr = fp_wbs_list_to_set->elist->expr;    
    arg->next = NO;

    func->args = arg;

    el_set_vd->expr = term;

    el_set_vd->size = WBS_SET_SIZE;
    fp_wbs_list_to_set->elist->next = el_set_vd;
    fp_wbs_list_to_set->opcode = WBS_SET;
    }


/*-h-	FP_LIST  *parse_wbs_id () ..........................................
 *	
 *	
 *  Parses a "<wbs_id>" test statement clause.
 *..........................................................................
 */


EXPORT FP_LIST *parse_wbs_id () 
    {
    E_LIST  *el_wbs_id;
    FP_LIST *fp_wbs_id;


    /*
     *  ... WBS  <wbs_id> ... ;
     */

    el_wbs_id = (E_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_wbs_id, chid_typ, DEFAULT_TC);

    switch (el_wbs_id->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_wbs_id = tsc_build_fp (WBS_WORD, el_wbs_id);
            break;

        case ST_SET:
            el_wbs_id->size = WBS_SET_SIZE;
            fp_wbs_id = tsc_build_fp (WBS_SET, el_wbs_id);
            break;

        case ST_LIST:
            if (el_wbs_id->expr->e_type == X_LISTCON)
                fp_wbs_id = tsc_build_fp (WBS_LIST, el_wbs_id);
            else
                {
                el_wbs_id->flags = VD_DATA;
                fp_wbs_id = tsc_build_fp (WBS_LIST, el_wbs_id); 
                wbs_list_to_set (fp_wbs_id); 
              /* Have to convert list to set with cadence to cadence */
                }

        break;
        }
       
    return (fp_wbs_id);
    }
 
 


/*-h-	FP_LIST  *parse_loop_id () .........................................
 *	
 *
 *  Parses a "<loop_id>" test statement clause.
 *..........................................................................
 */


EXPORT FP_LIST *parse_loop_id () 
    {
    E_LIST  *el_loop_id;
    FP_LIST *fp_loop_id;
    

    /*
     *  ... LOOP  <loop_id> ... ;
     */

    el_loop_id = (E_LIST *)NULL;
    fp_loop_id = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_loop_id, chid_typ, DEFAULT_TC);

    switch (el_loop_id->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_loop_id = tsc_build_fp (LOOP_WORD, el_loop_id);
            break;

        case ST_SET:
            el_loop_id->size = WBS_SET_SIZE;
            fp_loop_id = tsc_build_fp (LOOP_SET, el_loop_id);
            break;

        case ST_LIST:
            if (el_loop_id->expr->e_type == X_LISTCON)
                fp_loop_id = tsc_build_fp (LOOP_LIST, el_loop_id);
            else
                {
                el_loop_id->flags = VD_DATA;
                fp_loop_id = tsc_build_fp (LOOP_LIST, el_loop_id); 
                wbs_list_to_set (fp_loop_id); 
              /* Have to convert list to set with cadence to cadence */
                }

        break;
        }
       
    return (fp_loop_id);
    }



/*-h-	EXPORT VOID wbs_start_stmts ( STMT *s) ................................
 *	
 *
 *  SYNTAX :    "START WBS <wbs_id>"
 *.............................................................................
 */

EXPORT VOID wbs_start_stmts (STMT *s)
    {
    FP_LIST *fp_start;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;

    fp_start = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;

    fp_start = fill_fp (START_SWEEP, (E_LIST *)NULL);
    fp_wbs_id = parse_wbs_id ();   
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_start, fp_load_wbs, fp_end);
	}  


/*-h-	EXPORT VOID wbs_wait_stmts (STMT *s) .................................
 *	
 *
 *  SYNTAX :    "WAIT FOR WBS <wbs_id> timeout <float>"
 *............................................................................
 */

EXPORT VOID wbs_wait_stmts (STMT *s)
   
    {
    E_LIST  *el_wait;
    FP_LIST *fp_wait;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    
    el_wait = (E_LIST *)NULL;
    fp_wait = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
         
    fp_wbs_id = parse_wbs_id (); 
    need_id ("timeout");
    tsc_get_and_append_el (&el_wait, float_typ, DEFAULT_TC);
    fp_wait = tsc_build_fp (WAIT_FOR_WBS, el_wait);
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_wait, fp_load_wbs, fp_end);
	}  


/*-h-	EXPORT VOID wbs_disconnect_stmts (STMT *s) ..........................................
 *	
 *  SYNTAX :    "DISCONNECT WBS  <wbs_id> loop <loop_id> |output             |, [...], [...]"
 *                                                       |clock output       |
 *                                                       |gated clock output |
 *
 *              "DISCONNECT WBS  <wbs_id> from ms"
 *              
 *...........................................................................................
 */

EXPORT VOID wbs_disconnect_stmts (STMT *s)
    {
    FP_LIST *fp_discon;  
    FP_LIST *fp_discon_out;
    FP_LIST *fp_discon_clock;
    FP_LIST *fp_discon_gated;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    FP_LIST *fp_loop_id; 

    fp_discon = (FP_LIST *)NULL;
    fp_discon_out = (FP_LIST *)NULL;
    fp_discon_clock = (FP_LIST *)NULL;
    fp_discon_gated = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;
    fp_loop_id = (FP_LIST *)NULL;
    
    fp_wbs_id = parse_wbs_id (); 
    
    if ( found_id ("from") )
    /*  DISCONNECT WBS <WBS_ID> FROM ms */
        {
        need_id ("ms");
        fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);
        fp_discon = fill_fp (DISCONNECT_FROM_MS, (E_LIST *)NULL);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_discon, fp_load_wbs, fp_end);
        }                                                              

    else if (found_id ("loop"))
    /*  DISCONNECT WBS <WBS_ID> LOOP <loop_id> ... */
        {
        fp_loop_id = parse_loop_id ();
        fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);
        if (found_id ("output"))  
            {
            fp_discon_out = fill_fp (DISCONNECT_OUTPUT, (E_LIST *)NULL);
            if (found (O_COMMA))
                {
                if (found (K_CLOCK))
                    {
                    need_id ("output");
                    fp_discon_clock = fill_fp (DISCONNECT_CLOCK_OUTPUT, (E_LIST *)NULL);
                    if (found (O_COMMA))
                        {
                        need_id ("gated");
                        need (K_CLOCK);  
                        need_id ("output");
                        fp_discon_gated = fill_fp (DISCONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                        }
                    }
                else if (found_id ("gated"))
                    {
                    need (K_CLOCK);  
                    need_id ("output");
                    fp_discon_gated = fill_fp (DISCONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'clock' or 'gated'");
                }
            else if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"',' or 'end of line'");
            }
        else if (found (K_CLOCK))
            {
            need_id ("output");
            fp_discon_clock = fill_fp (DISCONNECT_CLOCK_OUTPUT, (E_LIST *)NULL);
            if (found (O_COMMA))
                {
                need_id ("gated");
                need (K_CLOCK);  
                need_id ("output");
                fp_discon_gated = fill_fp (DISCONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                } 
            else if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"',' or end of line");
            }
        else if (found_id ("gated"))
            {
            need (K_CLOCK);  
            need_id ("output");
            fp_discon_gated = fill_fp (DISCONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'output', 'clock' or 'gated'");
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_discon_out,fp_discon_clock,fp_discon_gated, fp_load_wbs, fp_end);
	    }
  
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'loop' or 'from'");
        
        
    }


/*-h-	EXPORT VOID wbs_store_stmts (STMT *s) ................................
 *	
 *
 *  SYNTAX :    "STORE WBS  <wbs_id> state <word>"
 *............................................................................
 */

EXPORT VOID wbs_store_stmts (STMT *s)
    {
    E_LIST  *el_store;
    FP_LIST *fp_store;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    
    el_store = (E_LIST *)NULL;
    fp_store = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;

    fp_wbs_id = parse_wbs_id ();
    need_id ("state");
    tsc_get_and_append_el (&el_store, word_typ, DEFAULT_TC);
    fp_store = tsc_build_fp (STORE_WBS_STATE, el_store);
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_store, fp_load_wbs, fp_end);
    }

/*-h-	EXPORT VOID wbs_load_stmts (STMT *s) .................................
 *
 *
 *  SYNTAX :    "LOAD WBS  <wbs_id> state <word>"
 *............................................................................
 */

EXPORT VOID wbs_load_stmts (STMT *s)
    {
    E_LIST  *el_load;
    FP_LIST *fp_load;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    
    el_load = (E_LIST *)NULL;
    fp_load = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;
    
    fp_wbs_id = parse_wbs_id ();
    need_id ("state");
    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
    fp_load = tsc_build_fp (LOAD_WBS_STATE, el_load);
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_load, fp_load_wbs, fp_end);
    }



/*-h-	EXPORT VOID wbs_connect_stmts (STMT *s) ...............................................
 *	
 *
 *  SYNTAX :    "CONNECT WBS  <wbs_id> loop <loop_id> | output             |, [...], [...]"
 *                                                    | clock output       |
 *                                                    | gated clock output |                       
 *
 *              "CONNECT WBS  <wbs_id> loop <loop_id> to ms [, clock rate divided by <word>]"
 *
 *              "CONNECT WBS  <wbs_id> loop <loop_id> to  | external |  comparator"
 *                                                        | internal |  
 *
 *              "CONNECT WBS  <wbs_id> sweep enable to  | external | arm [divided by <word>]"
 *                                                      | internal |
 *
 *              "CONNECT WBS  <wbs_id> clock to | external                                |"
 *                                              |                                         |
 *                                              | | internal_225MHz |  divided by <word>  |
 *                                              | | mc1             |                     |
 *                                              | | mc2             |                     |
 *                          ... clock freq <float>
 *
 *.............................................................................................
 */

EXPORT VOID wbs_connect_stmts (STMT *s)
    {
    E_LIST *el_sweep_div;
    E_LIST *el_ext_or_int;
    E_LIST *el_con_clock;
    E_LIST *el_con_mc_div;
    E_LIST *el_con_freq;
    E_LIST *el_con_comp;
    E_LIST *el_con_ms_div;

    FP_LIST *fp_con;  
    FP_LIST *fp_con_out;
    FP_LIST *fp_con_clock;
    FP_LIST *fp_con_gated;
    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    FP_LIST *fp_loop_id;
    FP_LIST *fp_con_sweep;
    FP_LIST *fp_con_sweep_div;

    FP_LIST *fp_con_wbs_clock;
    FP_LIST *fp_con_mc_div;
    FP_LIST *fp_con_freq;
                    
    FP_LIST *fp_con_comp;
    FP_LIST *fp_con_ms_div;

    el_sweep_div = (E_LIST *)NULL;
    el_ext_or_int = (E_LIST *)NULL;
    el_con_clock = (E_LIST *)NULL;
    el_con_mc_div = (E_LIST *)NULL;
    el_con_freq = (E_LIST *)NULL;
    el_con_comp = (E_LIST *)NULL;
    el_con_ms_div = (E_LIST *)NULL;

    fp_con = (FP_LIST *)NULL;
    fp_con_out = (FP_LIST *)NULL;
    fp_con_clock = (FP_LIST *)NULL;
    fp_con_gated = (FP_LIST *)NULL;
    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;
    fp_loop_id = (FP_LIST *)NULL;
    fp_con_sweep = (FP_LIST *)NULL;
    fp_con_sweep_div = (FP_LIST *)NULL;
    fp_con_wbs_clock = (FP_LIST *)NULL;
    fp_con_mc_div = (FP_LIST *)NULL;
    fp_con_freq = (FP_LIST *)NULL;
    fp_con_comp = (FP_LIST *)NULL;
    fp_con_ms_div = (FP_LIST *)NULL;
    
    fp_wbs_id = parse_wbs_id (); 
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);

    
    if ( found_id ("loop") )
    /* CONNECT WBS <WBS_ID> LOOP  <loop_id>  ... */
        {
        fp_loop_id = parse_loop_id ();
        if (found_id ("output"))  
            {
            fp_con_out = fill_fp (CONNECT_OUTPUT, (E_LIST *)NULL);
            if (found (O_COMMA))
                {
                if (found (K_CLOCK))
                    {
                    need_id ("output");
                    fp_con_clock = fill_fp (CONNECT_CLOCK_OUTPUT, (E_LIST *)NULL);
                    if (found (O_COMMA))
                        {
                        need_id ("gated");
                        need (K_CLOCK);  
                        need_id ("output");
                        fp_con_gated = fill_fp (CONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                        }
                    }
                else if (found_id ("gated"))
                    {
                    need (K_CLOCK);  
                    need_id ("output");
                    fp_con_gated = fill_fp (CONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'clock' or 'gated'");
                }
            else if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"',' or 'end of line'");
            }
        else if (found (K_CLOCK))
            {
            need_id ("output");
            fp_con_clock = fill_fp (CONNECT_CLOCK_OUTPUT, (E_LIST *)NULL);
            if (found (O_COMMA))
                {
                need_id ("gated");
                need (K_CLOCK);  
                need_id ("output");
                fp_con_gated = fill_fp (CONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
                } 
            else if (!found (L_EOL))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"',' or 'end of line'");
            }
        else if (found_id ("gated"))
            {
            need (K_CLOCK);  
            need_id ("output");
            fp_con_gated = fill_fp (CONNECT_GATED_CLOCK_OUTPUT, (E_LIST *)NULL);
            }   
        else if (found (K_TO))
        /* CONNECT WBS <WBS_ID> LOOP <LOOP_ID> TO ... */
            {
            if (found_id ("ms"))
                {
                if (found(O_COMMA))
                    {
                    need (K_CLOCK);
                    need_id ("rate");
                    need_id ("divided");
                    need (K_BY);
                    tsc_get_and_append_el (&el_con_ms_div, word_typ, DEFAULT_TC);
                    fp_con_ms_div = tsc_build_fp (SET_MS_CLOCK_DIV, (E_LIST *)NULL);
                    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_con_ms_div, fp_load_wbs, fp_end);
                    }
                else if (found(L_EOL))
                    {
                    fp_con_ms_div = tsc_build_fp (SET_MS_CLOCK_DIV, (E_LIST *)NULL);
                    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_con_ms_div, fp_load_wbs, fp_end);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'comma' or 'end of line'");
                }
            else if (found_id ("external"))
                {
                tsc_fill_and_append_int_el (&el_con_comp, ST_WORD, WBS_EXTERNAL);
                fp_con_comp = tsc_build_fp (CONNECT_COMPARATOR,  el_con_comp);
                need_id ("comparator");
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_con_comp, fp_load_wbs, fp_end);
                }
            else if (found_id ("internal"))
                { 
                tsc_fill_and_append_int_el (&el_con_comp, ST_WORD, WBS_INTERNAL);
                fp_con_comp = tsc_build_fp (CONNECT_COMPARATOR,  el_con_comp);
                need_id ("comparator");
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_con_comp, fp_load_wbs, fp_end);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'ms', 'external' or 'internal'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'output', 'clock', 'gated' or 'to'");
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_loop_id, fp_con_out,fp_con_clock,fp_con_gated, fp_load_wbs, fp_end);

        } /* end found_id (loop) */

       
    else if (found (K_CLOCK))
    /* CONNECT WBS <WBS_ID> CLOCK to ... */
        {
        need (K_TO);
                
        if (found_id ("external"))
            {
            tsc_fill_and_append_int_el (&el_con_clock, ST_WORD, WBS_EXTERNAL);
            }
        else if (found_id ("internal_225MHz"))                                 
            {    
            need_id ("divided");
            need (K_BY);
            tsc_get_and_append_el (&el_con_mc_div, word_typ, DEFAULT_TC);
            fp_con_mc_div = tsc_build_fp (SET_MC_DIVIDER, el_con_mc_div);
            tsc_fill_and_append_int_el (&el_con_clock, ST_WORD, WBS_INTERNAL);
            }
        else if (found_id ("mc1"))
            {
            need_id ("divided");
            need (K_BY);  
            tsc_get_and_append_el (&el_con_mc_div, word_typ, DEFAULT_TC);
            fp_con_mc_div = tsc_build_fp (SET_MC_DIVIDER, el_con_mc_div);
            tsc_fill_and_append_int_el (&el_con_clock, ST_WORD, WBS_MC1);
            }
        else if (found_id ("mc2"))
            {
            need_id ("divided");
            need (K_BY);
            tsc_get_and_append_el (&el_con_mc_div, word_typ, DEFAULT_TC);
            fp_con_mc_div = tsc_build_fp (SET_MC_DIVIDER, el_con_mc_div);
            tsc_fill_and_append_int_el (&el_con_clock, ST_WORD, WBS_MC2);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'external', 'internal_225MHz', 'mc1' or 'mc2'"); 
        fp_con_wbs_clock = tsc_build_fp (CONNECT_WBS_CLOCK,  el_con_clock); 
        
        need (K_CLOCK);
        need_id ("freq");
        tsc_get_and_append_el (&el_con_freq, float_typ, DEFAULT_TC);
        fp_con_freq = tsc_build_fp (SET_CLOCK_FREQ, el_con_freq);
       
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_con_wbs_clock, fp_con_mc_div, fp_con_freq, fp_load_wbs, fp_end);
        } 
     

    else if (found_id ("sweep"))
    /* CONNECT WBS <WBS_ID> SWEEP enable to ... */
        { 
        need (K_ENABLE);
        need (K_TO);

        if (found_id ("external"))
            {
            tsc_fill_and_append_int_el (&el_ext_or_int, ST_WORD, WBS_EXTERNAL);
            fp_con_sweep = tsc_build_fp (CONNECT_INT_EXT_ARM, el_ext_or_int);
            }
        else if (found_id ("internal"))  
            {
            tsc_fill_and_append_int_el (&el_ext_or_int, ST_WORD, WBS_INTERNAL);
            fp_con_sweep = tsc_build_fp (CONNECT_INT_EXT_ARM,  el_ext_or_int);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'external' or 'internal'");

        need_id ("arm");
        
        if (found_id ("divided"))
            {
            need (K_BY);
            tsc_get_and_append_el (&el_sweep_div, word_typ, DEFAULT_TC);
            fp_con_sweep_div = tsc_build_fp (SET_VERNIER_DIVIDER, el_sweep_div);
            }
        else if (!found (L_EOL))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'divided' or 'end of line'");
        
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_con_sweep, fp_con_sweep_div, fp_load_wbs, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'loop', 'clock' or 'sweep'");

    } 



/*-h-	EXPORT VOID wbs_set_stmts (STMT *s) ............................................
 *	
 *
 *  SYNTAX :    "SET WBS <wbs_id> clock voltage to <float>  | rising edge  |"
 *                                                          | falling edge |
 *           
 *              "SET WBS <wbs_id> sweep enable voltage to <float>   | rising edge  |"
 *                                                                  | falling edge |
 *
 *              "SET WBS <wbs_id> mode to   | triggered sweep |"
 *                                          | free run        |
 *
 *              "SET WBS <wbs_id> sweep range to <float>"
 *
 *              "SET WBS <wbs_id> delay to <float>"
 *              
 *              "SET WBS <wbs_id> time vernier divider to increment each <word> clock pulses"
 *              
 *......................................................................................
 */

EXPORT VOID wbs_set_stmts (STMT *s)
    {
    E_LIST *el_set_clock_volt;
    E_LIST *el_set_clock_edge;
    E_LIST *el_set_sweep_volt;
    E_LIST *el_set_sweep_edge;
    E_LIST *el_set_sweep_range;
    E_LIST *el_set_mode;
    E_LIST *el_set_delay;
    E_LIST *el_set_vernier_divider;

    FP_LIST *fp_load_wbs;
    FP_LIST *fp_wbs_id;
    FP_LIST *fp_set_clock_volt;
    FP_LIST *fp_set_clock_edge;
    FP_LIST *fp_set_sweep_volt;
    FP_LIST *fp_set_sweep_edge;
    FP_LIST *fp_set_sweep_range;
    FP_LIST *fp_set_mode;
    FP_LIST *fp_set_delay;
    FP_LIST *fp_set_vernier_divider;
   

    el_set_clock_volt = (E_LIST *)NULL;
    el_set_clock_edge = (E_LIST *)NULL;
    el_set_sweep_volt = (E_LIST *)NULL;
    el_set_sweep_edge = (E_LIST *)NULL;
    el_set_sweep_range = (E_LIST *)NULL;
    el_set_mode = (E_LIST *)NULL;
    el_set_delay = (E_LIST *)NULL;
    el_set_vernier_divider = (E_LIST *)NULL;

    fp_load_wbs = (FP_LIST *)NULL;
    fp_wbs_id = (FP_LIST *)NULL;
    fp_set_clock_edge = (FP_LIST *)NULL;
    fp_set_clock_volt = (FP_LIST *)NULL;
    fp_set_sweep_volt = (FP_LIST *)NULL;
    fp_set_sweep_edge = (FP_LIST *)NULL;
    fp_set_sweep_range = (FP_LIST *)NULL;
    fp_set_mode = (FP_LIST *)NULL;
    fp_set_delay = (FP_LIST *)NULL;
    fp_set_vernier_divider = (FP_LIST *)NULL;

    
    fp_wbs_id = parse_wbs_id (); 
    fp_load_wbs = fill_fp (LOAD_WBS, (E_LIST *)NULL);
    
    /*
     *  SET WBS <WBS_ID> ...
     */

    if (found (K_CLOCK))
    /* SET WBS <WBS_ID> CLOCK voltage to <float> ... */
        {
        need_id ("voltage");
        need (K_TO);
        tsc_get_and_append_el (&el_set_clock_volt, float_typ, DEFAULT_TC);
        fp_set_clock_volt = tsc_build_fp (SET_EXT_CLOCK_VOLTAGE, el_set_clock_volt);
        if (found_id ("rising"))
            {
            need_id ("edge");
            tsc_fill_and_append_int_el (&el_set_clock_edge, ST_WORD, WBS_RISING);
            }
        else if (found_id ("falling"))
            {
            need_id ("edge"); 
            tsc_fill_and_append_int_el (&el_set_clock_edge, ST_WORD, WBS_FALLING);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'rising' or 'falling'");
        fp_set_clock_edge = tsc_build_fp (SET_EXT_CLOCK_EDGE,  el_set_clock_edge);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_clock_volt, fp_set_clock_edge, fp_load_wbs, fp_end);
        }
    else if (found_id ("sweep"))
    /* SET WBS <WBS_ID> SWEEP ... */
        {
        if (found (K_ENABLE))
            {
            need_id ("voltage");
            need (K_TO); 
            tsc_get_and_append_el (&el_set_sweep_volt, float_typ, DEFAULT_TC);
            fp_set_sweep_volt = tsc_build_fp (SET_EXT_ARM_VOLTAGE, el_set_sweep_volt);
            if (found_id ("rising"))
                {
                need_id ("edge");
                tsc_fill_and_append_int_el (&el_set_sweep_edge, ST_WORD, WBS_RISING);
                }
            else if (found_id ("falling"))
                {
                need_id ("edge"); 
                tsc_fill_and_append_int_el (&el_set_sweep_edge, ST_WORD, WBS_FALLING);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'rising' or 'falling'");
            fp_set_sweep_edge = tsc_build_fp (SET_EXT_ARM_EDGE,  el_set_sweep_edge);

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_sweep_volt, fp_set_sweep_edge, fp_load_wbs, fp_end);
            }
        else if (found_id ("range"))
            {
            need (K_TO); 
            tsc_get_and_append_el (&el_set_sweep_range, float_typ, DEFAULT_TC);
            fp_set_sweep_range = tsc_build_fp (SET_SWEEP_RANGE, el_set_sweep_range); 

            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_sweep_range, fp_load_wbs, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'enable' or 'range'");
        }
    else if (found (K_MODE))
    /* SET WBS <WBS_ID> MODE to ... */
        { 
        need (K_TO);
        if (found_id ("triggered"))
            { 
            need_id ("sweep");
            tsc_fill_and_append_int_el (&el_set_mode, ST_WORD, WBS_TRIGGERED); 
            }
        else if (found_id ("free"))
            {                 
            need_id ("run");
            tsc_fill_and_append_int_el (&el_set_mode, ST_WORD, WBS_FREE);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'triggered' or 'free'");
        fp_set_mode = tsc_build_fp (SET_MODE, el_set_mode);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_mode, fp_load_wbs, fp_end);
        }
    else if (found_id ("delay")) 
    /* SET WBS <WBS_ID> DELAY to <float> */
        { 
        need (K_TO); 
        tsc_get_and_append_el (&el_set_delay, float_typ, DEFAULT_TC);
        fp_set_delay = tsc_build_fp (SET_CLK_OUT_DELAY, el_set_delay); 

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_delay, fp_load_wbs, fp_end);
        }
    else if (found_id ("time")) 
    /* SET WBS <WBS_ID> TIME vernier to increment each <float> clock pulse[s] */
        { 
        need_id ("vernier"); 
        need (K_TO); 
        need_id ("increment"); 
        need_id ("each"); 
        tsc_get_and_append_el (&el_set_vernier_divider, word_typ, DEFAULT_TC);
        fp_set_vernier_divider = tsc_build_fp (SET_VERNIER_DIVIDER, el_set_vernier_divider); 
        need (K_CLOCK);
        if (( found (K_PULSE))||( found_id("pulses")))
            ;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'pulse' or 'pulses'");

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_wbs_id, fp_set_vernier_divider, fp_load_wbs, fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'clock', 'sweep', 'mode' or 'delay' or 'time'");

    }
    


