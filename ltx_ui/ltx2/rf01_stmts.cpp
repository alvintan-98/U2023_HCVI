/*******************************************************************************
 *  rf01_stmts.c - Parser for LTX2 RF01 test statements
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  DP_STMTS.C - Parser for LTX2 Digital Pin test statements. 
 *      
 *      EXPORT  VOID    rf01_conn_stmts (s)
 *      EXPORT  VOID    rf01_close_stmts (s)
 *      EXPORT  VOID    rf01_dcon_stmts (s)
 *      EXPORT  VOID    rf01_gate_stmts (s, g_state)
 *      EXPORT  VOID    rf01_init_stmts (s)
 *      EXPORT  VOID    rf01_load_stmts (s)
 *      EXPORT  VOID    rf01_meas_stmts (s)
 *      EXPORT  VOID    rf01_open_stmts (s)
 *      EXPORT  VOID    rf01_set_stmts (s)
 *      EXPORT  VOID    rf01_store_stmts (s)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *  
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  05-Nov-91   Wendy	ANSI task force 
 *  09-06-90    FLB     Removed IMPORT of fill_ap_rd from routine rf01_meas_stmts
 *                          because it was defined there as returning an
 *                          (FP_LIST *) rather than a (STMT *) which is how it
 *                          is actually defined and automatically IMPORTed by tsc.h.
 *                          The value it returns is ignored by this routine.
 *  02-Aug-89   ALEX    Rewrote the whole file to make it uniform with the rest
 *                      of the Test-Statement compiler files, added more
 *                      functionality.
 *  08/01/89   JFS/ALEX added rf01_meas_stmts (s).
 * 	06/26/89	JTM		added a file for rf01 parsing
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/rf01_stmts.h"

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
#include "include/rf01_fcttab.h"
#include "include/t_stmts_util.h"


/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */

                                                         
/*-h-	EXPORT VOID	rf01_conn_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "connect rf01 <wexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_conn_stmts (STMT *s)
	{   
    E_LIST  *el_conn;
	FP_LIST	*fp_conn;

    el_conn = (E_LIST *)NULL;
    fp_conn = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_conn, word_typ, DEFAULT_TC);
    fp_conn = tsc_build_fp (RF01_CONNECT, el_conn);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_conn, fp_end);
	}


                                                         
/*-h-	EXPORT VOID	rf01_close_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "close rf01 <wexpr> cbit"
 *..............................................................................
 */

EXPORT VOID rf01_close_stmts (STMT *s)
	{   
    E_LIST  *el_close;
	FP_LIST	*fp_close;

    el_close = (E_LIST *)NULL;
    fp_close = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_close, word_typ, DEFAULT_TC);
    need_id ("cbit");
    fp_close = tsc_build_fp (RF01_CLOSE_CBIT, el_close);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_close, fp_end);
	}


                                                         
/*-h-	EXPORT VOID	rf01_dcon_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "disconnect rf01 <wexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_dcon_stmts (STMT *s)
	{   
    E_LIST  *el_dcon;
	FP_LIST	*fp_dcon;

    el_dcon = (E_LIST *)NULL;
    fp_dcon = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_dcon, word_typ, DEFAULT_TC);
    fp_dcon = tsc_build_fp (RF01_DISCONNECT, el_dcon);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_dcon, fp_end);
	}



/*-h-	EXPORT VOID	rf01_gate_stmts (s, g_state) ...............................
 *	
 *	STMT	*s;
 *  WORD     g_state;
 *
 *  SYNTAX :    "gate on/off rf01 <wexpr>"
 *
 *  NOTE :  Contrary to other "gate on/off ..." statements for RF01 we pass
 *          0 if "on" and 1 if "off".
 *..............................................................................
 */

EXPORT VOID rf01_gate_stmts(STMT *s, WORD g_state)
	{     
	E_LIST	*el_gate;
	FP_LIST *fp_gate;                                 

    el_gate = (E_LIST *)NULL;
    fp_gate = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_gate, word_typ, DEFAULT_TC);
    tsc_fill_and_append_int_el (&el_gate, ST_WORD, !g_state);
	fp_gate = tsc_build_fp (RF01_GATE, el_gate);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_gate, fp_end);
	} 


                                                         
/*-h-	EXPORT VOID	rf01_init_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "init rf01 <wexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_init_stmts (STMT *s)
	{   
    E_LIST  *el_init;
	FP_LIST	*fp_init;

    el_init = (E_LIST *)NULL;
    fp_init = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_init, word_typ, DEFAULT_TC);
    fp_init = tsc_build_fp (RF01_INIT, el_init);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_init, fp_end);
	}


                                                         
/*-h-	EXPORT VOID	rf01_load_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "load rf01 <wexpr> state <wexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_load_stmts (STMT *s)
	{   
    E_LIST  *el_load;
	FP_LIST	*fp_load;

    el_load = (E_LIST *)NULL;
    fp_load = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
    need_id ("state");
    tsc_get_and_append_el (&el_load, word_typ, DEFAULT_TC);
    fp_load = tsc_build_fp (RF01_LOAD_STATE, el_load);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_load, fp_end);
	}
 


/*-h-	EXPORT VOID	rf01_meas_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *
 *  1.  "measure rf01 <wexpr> rms average into <fexpr>"
 *  2.  "measure rf01 <wexpr> into <fexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_meas_stmts (STMT *s)
	{   
 
    E_LIST  *el_meas;
	FP_LIST	*fp_meas;
    LVAL     lval;

    el_meas = (E_LIST *)NULL;
    fp_meas = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_meas, word_typ, DEFAULT_TC);

    if (found_id ("rms"))
        {
        need_id ("average");
        need_id ("into");
        tsc_build_and_append_fp (&fp_meas, RF01_MEAS_RMS, el_meas);
        }
    else if (found_id ("into"))
        {
        tsc_build_and_append_fp (&fp_meas, RF01_MEASURE, el_meas);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'rms' or 'into'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_meas, fp_end);
   
/*  Now collect the destination lval and fill the rd_ap (i.e. read_action_packet)
 */
    get_lval (&float_typ, &lval, DEFAULT_TC);

    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
	}


                                                         
/*-h-	EXPORT VOID	rf01_open_stmts (s) ........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "open rf01 <wexpr> cbit"
 *..............................................................................
 */

EXPORT VOID rf01_open_stmts (STMT *s)
	{   
    E_LIST  *el_open;
	FP_LIST	*fp_open;

    el_open = (E_LIST *)NULL;
    fp_open = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_open, word_typ, DEFAULT_TC);
    need_id ("cbit");
    fp_open = tsc_build_fp (RF01_OPEN_CBIT, el_open);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_open, fp_end);
	}


                                                         
/*-h-	EXPORT VOID	rf01_set_stmts (s) .........................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :
 *
 *  1.  Set RF01 i level to <fexpr>
 *  2.  Set RF01 i max <fexpr>
 *  3.  Set RF01 i freq to <dexpr>
 *  4.  Set RF01 i level to <fexpr> max <fexpr>
 *  5.  Set RF01 i level to <fexpr> freq to <dexpr>
 *  6.  Set RF01 i level to <fexpr> max <fexpr> freq to <dexpr>
 *
 *  7.  Set RF01 i modulation to cw
 *  8.  Set RF01 i modulation  to <fexpr> ...
 *
 *  9.  Set RF01 i measure to max <fexpr>
 *  10. Set RF01 i measure to max <fexpr> freq to <dexpr>
 *  11. Set RF01 i measure freq to <dexpr>
 *  12. Set RF01 i measure to max <fexpr> freq to <dexpr> ...
 *  13. Set RF01 i measure to max <fexpr> ...
 *  14. Set RF01 i measure to max <fexpr> freq to <dexpr> ...
 *  15. Set RF01 i measure ...
 *
 *  16. Set RF01 i cbit to <wexpr>
 *..............................................................................
 */

EXPORT VOID rf01_set_stmts (STMT *s)
	{   

    E_LIST  *el_set;
	FP_LIST	*fp_set;

    el_set = (E_LIST *)NULL;
    fp_set = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);

    if (found_id ("level"))
        {
        rf01_set_level_stmts (s, el_set, fp_set);
        }

    else if (found_id ("max"))
        {
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (RF01_SET_MAX, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }

    else if (found_id ("freq"))
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (RF01_SET_FREQ, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }

    else if (found_id ("modulation"))
        {
        rf01_set_modul_stmts (s, el_set, fp_set);
        }

    else if (found (K_MEASURE))
        {
        rf01_set_meas_stmts (s, el_set, fp_set);
        }

    else if (found_id ("cbit"))
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, word_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (RF01_SET_CBIT, el_set);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'level', 'max', 'freq', 'modulation', 'measure', or 'cbit'");

    }



/*-h-	EXPORT VOID	rf01_store_stmts (s) .......................................
 *	
 *	STMT	*s;
 *
 *  SYNTAX :    "store rf01 <wexpr> state <wexpr>"
 *..............................................................................
 */

EXPORT VOID rf01_store_stmts (STMT *s)
	{   
    E_LIST  *el_store;
	FP_LIST	*fp_store;

    el_store = (E_LIST *)NULL;
    fp_store = (FP_LIST *)NULL;

    tsc_get_and_append_el (&el_store, word_typ, DEFAULT_TC);
    need_id ("state");
    tsc_get_and_append_el (&el_store, word_typ, DEFAULT_TC);
    fp_store = tsc_build_fp (RF01_STORE_STATE, el_store);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_store, fp_end);
	}



/*******************************************************************************
 *  INTERNAL LOWER LEVEL ROUTINES TO MAKE CODE EASIER TO DEAL WITH.
 *******************************************************************************
 */


                                                         
/*-h-	VOID	rf01_set_level_stmts (s, el_set, fp_set) .......................
 *	
 *	STMT	*s;
 *  E_LIST  *el_set;
 *  FP_LIST	*fp_set;
 *
 *  SYNTAX :
 *
 *  1.  Set RF01 i level to <fexpr>
 *  2.  Set RF01 i level to <fexpr> max <fexpr>
 *  3.  Set RF01 i level to <fexpr> freq to <dexpr>
 *  4.  Set RF01 i level to <fexpr> max <fexpr> freq to <dexpr>
 *..............................................................................
 */

VOID    rf01_set_level_stmts (STMT *s, E_LIST  *el_set, FP_LIST	*fp_set)
	{   
    need (K_TO);
    tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);

    if (found (L_EOL))
        {
        fp_set = tsc_build_fp (RF01_SET_LEVEL, el_set);
        }
    else if (found_id ("max"))
        {
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);

        if (found (L_EOL))
            {
            fp_set = tsc_build_fp (RF01_SET_LEV_MAX, el_set);
            }
        else if (!found (L_EOL))
            {
            need_id ("freq");
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);
            fp_set = tsc_build_fp (RF01_SET_LEV_MAX_FREQ, el_set);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'EOL'");
        }
    else if (found_id ("freq"))
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);
        fp_set = tsc_build_fp (RF01_SET_LEV_FREQ, el_set);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'EOL', 'max', or 'freq'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }


                                                         
/*-h-	VOID	rf01_set_meas_stmts (s, el_set, fp_set) ........................
 *	
 *	STMT	*s;
 *  E_LIST  *el_set;
 *  FP_LIST	*fp_set;
 *
 *  SYNTAX :
 *
 *  1.  Set RF01 i measure to max <fexpr>
 *  2.  Set RF01 i measure to max <fexpr> freq to <dexpr>
 *  3.  Set RF01 i measure freq to <dexpr>
 *  4.  Set RF01 i measure to max <fexpr> freq to <dexpr> ...
 *  5.  Set RF01 i measure to max <fexpr> ...
 *  6.  Set RF01 i measure to max <fexpr> freq to <dexpr> ...
 *  7.  Set RF01 i measure ...
 *..............................................................................
 */

VOID    rf01_set_meas_stmts (STMT *s, E_LIST  *el_set, FP_LIST	*fp_set)
	{   
    if (found (K_TO))
        {
        need_id ("max");
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);

        if (found (L_EOL))
            {
            fp_set = tsc_build_fp (RF01_SET_MEAS_MAX, el_set);
            }

        else if (found_id ("freq"))
            {
            need (K_TO);
            tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);

            if (found (L_EOL))
                {
                fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_FREQ, el_set);
                }
            else if (found_id ("long"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPTION);
                fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_FREQ_OPT, el_set);
                }
            else if (found (K_SHORT))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPTION);
                fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_FREQ_OPT, el_set);
                }
            else if (found_id ("async"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPTION);
                fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_FREQ_OPT, el_set);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'long', 'short', 'async', or 'EOL'");
            }

        else if (found_id ("long"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_OPT, el_set);
            }

        else if (found (K_SHORT))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_OPT, el_set);
            }

        else if (found_id ("async"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_MAX_OPT, el_set);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'freq', 'long', 'short', 'async', or 'EOL'");
        }

    else if (found_id ("freq"))
        {
        need (K_TO);
        tsc_get_and_append_el (&el_set, double_typ, DEFAULT_TC);

        if (found (L_EOL))
            {
            fp_set = tsc_build_fp (RF01_SET_MEAS_FREQ, el_set);
            }
        else if (found_id ("long"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_FREQ_OPT, el_set);
            }
        else if (found (K_SHORT))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_FREQ_OPT, el_set);
            }
        else if (found_id ("async"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPTION);
            fp_set = tsc_build_fp (RF01_SET_MEAS_FREQ_OPT, el_set);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'long', 'short', 'async', or 'EOL'");
        }

    else if (found_id ("long"))
        {
        tsc_fill_and_append_int_el (&el_set, ST_WORD, LONG_OPTION);
        fp_set = tsc_build_fp (RF01_SET_MEAS_OPT, el_set);
        }

    else if (found (K_SHORT))
        {
        tsc_fill_and_append_int_el (&el_set, ST_WORD, SHORT_OPTION);
        fp_set = tsc_build_fp (RF01_SET_MEAS_OPT, el_set);
        }

    else if (found_id ("async"))
        {
        tsc_fill_and_append_int_el (&el_set, ST_WORD, ASYNC_OPTION);
        fp_set = tsc_build_fp (RF01_SET_MEAS_OPT, el_set);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'to', 'freq', 'long', 'short', or 'async'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }


                                                         
/*-h-	VOID	rf01_set_modul_stmts (s, el_set, fp_set) .......................
 *	
 *	STMT	*s;
 *  E_LIST  *el_set;
 *  FP_LIST	*fp_set;
 *
 *  SYNTAX :
 *
 *  1.  Set RF01 i modulation to cw
 *  2.  Set RF01 i modulation  to <fexpr> ...
 *..............................................................................
 */

VOID    rf01_set_modul_stmts (STMT *s, E_LIST  *el_set, FP_LIST	*fp_set)
	{   

    need (K_TO);

    if (found_id ("cw"))
        {
        fp_set = tsc_build_fp (RF01_SET_MODUL_CW, el_set);
        }

    else if (!found (L_EOL))
        {
        tsc_get_and_append_el (&el_set, float_typ, DEFAULT_TC);

        if (found (L_EOL))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            }
        else if (found_id ("am"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, AM_DEV);

            if (found (L_EOL))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            else if (found_id ("ws"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, WS_DEV);
            else if (found_id ("external"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, EXTERN_DEV);
            else if (found_id("int"))               
		   	    {                  
		   	    if (found (L_FCON))
                    {
			   	    if (curval.vals.dn == 400.0)
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_400HZ);
			   	    else if (curval.vals.dn == 1000.0)
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_1KHZ);
                    }
		   	    else
			   	    p_error(MISSING_TOK, cur_lex_txt( get_tok()), "'400hz' or '1Khz'");
		   	    }
            else
			    p_error(MISSING_TOK, cur_lex_txt( get_tok()),
                        "'ws', 'external', 'int', or 'EOL'");
            }
        else if (found_id ("phase"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, PHASE_DEV);

            if (found (L_EOL))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            else if (found_id ("ws"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, WS_DEV);
            else if (found_id ("external"))
                tsc_fill_and_append_int_el (&el_set, ST_WORD, EXTERN_DEV);
            else if (found_id("int"))               
		   	    {                  
		   	    if (found (L_FCON))
                    {
			   	    if (curval.vals.dn == 400.0)
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_400HZ);
			   	    else if (curval.vals.dn == 1000.0)
                        tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_1KHZ);
                    }
		   	    else
			   	    p_error(MISSING_TOK, cur_lex_txt( get_tok()), "'400hz' or '1Khz'");
		   	    }
            else
			    p_error(MISSING_TOK, cur_lex_txt( get_tok()),
                        "'ws', 'external', 'int', or 'EOL'");
            }
        else if (found_id ("fm"))
            {
            if (found_id ("stereo"))
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, FM_STEREO_DEV);

                if (found (L_EOL))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
                else if (found_id ("ws"))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, WS_DEV);
                else if (found_id ("external"))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, EXTERN_DEV);
                else if (found_id("int"))               
		   	        {                  
		   	        if (found (L_FCON))
                        {
			   	        if (curval.vals.dn == 400.0)
                            tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_400HZ);
			   	        else if (curval.vals.dn == 1000.0)
                            tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_1KHZ);
                        }
		   	        else
			   	        p_error(MISSING_TOK, cur_lex_txt( get_tok()), "'400hz' or '1Khz'");
		   	        }
                else
			        p_error(MISSING_TOK, cur_lex_txt( get_tok()),
                            "'ws', 'external', 'int', or 'EOL'");
                }
            else
                {
                tsc_fill_and_append_int_el (&el_set, ST_WORD, FM_DEV);

                if (found (L_EOL))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
                else if (found_id ("ws"))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, WS_DEV);
                else if (found_id ("external"))
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, EXTERN_DEV);
                else if (found_id("int"))               
		   	        {                  
		   	        if (found (L_FCON))
                        {
			   	        if (curval.vals.dn == 400.0)
                            tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_400HZ);
			   	        else if (curval.vals.dn == 1000.0)
                            tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_1KHZ);
                        }
		   	        else
			   	        p_error(MISSING_TOK, cur_lex_txt( get_tok()), "'400hz' or '1Khz'");
		   	        }
                else
			        p_error(MISSING_TOK, cur_lex_txt( get_tok()),
                            "'ws', 'external', 'int', or 'EOL'");
                }
            }

        else if (found_id ("ws"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, WS_DEV);
            }
        else if (found_id ("external"))
            {
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);
            tsc_fill_and_append_int_el (&el_set, ST_WORD, EXTERN_DEV);
            }
        else if (found_id("int"))               
		   	{                  
            tsc_fill_and_append_int_el (&el_set, ST_WORD, NO_DEV);

		   	if (found (L_FCON))
                {
			   	if (curval.vals.dn == 400.0)
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_400HZ);
			   	else if (curval.vals.dn == 1000.0)
                    tsc_fill_and_append_int_el (&el_set, ST_WORD, INT_1KHZ);
                }
		   	else
			   	p_error(MISSING_TOK, cur_lex_txt( get_tok()), 
			   	    "'400hz' or '1Khz'");
		   	}
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'am', 'fm', 'phase', 'fm stereo', 'ws', 'external', 'int', or 'EOL'");



        fp_set = tsc_build_fp (RF01_SET_MODULATION, el_set);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cw', or 'float_expr'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
    }

