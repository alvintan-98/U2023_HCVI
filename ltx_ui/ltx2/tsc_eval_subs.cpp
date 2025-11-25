/* tsc_eval_subs.c - Parser subroutines for LTX2 test statements. 
 */ 
/*  
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 */

/*
 *  TSC_EVAL_SUBS.C - Parser for LTX2 test statements. 
 *      
 *      EXPORT  E_LIST  *tsc_eval_on_off_to_bool ();
 *
 *  Revision History:
 *
 *	07-Nov-91   judd    ANSI Task Force
 *      04-Dec-89   DAW     Fixed calls of tsc_get_el to include type checking
 *                              flags.
 *      28-Dec-88   DAW     Added dp_parse_ipg_flags ().
 *                          Created file.
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/tsc_eval_subs.h"
#include "include/subs.h"
#include "include/tsc_subs.h"
#include "include/statement.h"
#include "include/globals.h"
#include "include/ltx2_error.h"


/*-h- E_LIST *tsc_eval_on_off_to_bool () .......................................
 *                                                                             :
 *      Parses a "on/off/'to <bool_expr>'" test statement clause.              :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *tsc_eval_on_off_to_bool ()
    {
    E_LIST  *el_on;


    /*
     *  ... :   on/off/'to <bool_expr>' ... ;
     */

    if (found_id ("on"))
        el_on = tsc_fill_int_el (ST_WORD, YES);

    else if (found_id ("off"))
        el_on = tsc_fill_int_el (ST_WORD, NO);

    else if (found (K_TO))
        el_on = tsc_get_el (bool_typ, DEFAULT_TC);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on', 'off', or 'to'");

    return (el_on);
    }

