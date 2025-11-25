/* ws_eval_subs.c - Parser for LTX2 WS test statements. 
 */ 
/*  
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 */

/* 
 * WS_EVAL_SUBS.C - Parser for LTX2 WS test statements. 
 * 
 *      EXPORT  E_LIST  *ws_eval_into_mem ()
 *      
 *
 *  Revision History:  
 *
 *  	05-Nov-91   Wendy	ANSI task force
 *      15-Feb-89   DAW     Created file.
 *
 */

#include <util/ltx_trans_path.h>
#include "include/ws_eval_subs.h"

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/ms_fcttab.h"
#include "include/ms_ap_const.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/subs.h"
#include "include/statement.h"


/*-h- E_LIST *ws_eval_into_mem () ..............................................
 *                                                                             :
 *      Parses 'into mem a/b adr <int_expr>' clause for the 'load ws ...' test :
 *      statement.                                                             :
 *                                                                             :
 *.............................................................................:
 */
E_LIST *ws_eval_into_mem ()
    {
    E_LIST  *el_into;
    E_LIST  *el_tmp;


    /*
     *  LOAD WS ...:    into mem a/b adr <wexpr> ... ;
     */

    need_id ("into");
    need_id ("mem");

    if (found_id ("a"))
        el_into = tsc_fill_int_el (ST_WORD, MS_PAGE_A); 

    else if (found_id ("b"))
        el_into = tsc_fill_int_el (ST_WORD, MS_PAGE_B); 
    
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', or 'b'");

    need_id ("adr");

    el_tmp = tsc_get_int_cast_to_lword ();

    tsc_append_el (&el_into, el_tmp);

    return (el_into);
    }
