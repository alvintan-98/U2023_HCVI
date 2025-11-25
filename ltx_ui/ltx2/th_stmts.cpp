/*******************************************************************************
 *  th_stmts.c - Parser for LTX2 TH test statements
 *
 *      Copyright 1989-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:  
 *  
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  11-05-91	judd	ANSI Task Force
 *  09-05-90    FLB     Moved routines th_set_stmts, th_open_stmts and
 *                          th_close_stmts to here from file misc_stmts.c to help 
 *                          isolate them and to help reduce the size of that file.
 *                      Added routines th_load_stmts and th_store_stmts to
 *                          support stored states.
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/th_stmts.h"
#include "include/dp_subs.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/heap.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/thm_ops.h"
#include "include/tsc_subs.h"


/*-f-   VOID th_set_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set th matrix ..." test statement and returns it             :
 *                                                                             :
 *.............................................................................:
 */

VOID th_set_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    FP_LIST     *fp;

    need_id ("matrix");
    if (found_id ("stored"))
        {
        need_id ("state");
        need_id ("size");
        need (K_TO);
        el = get_elist (word_typ);
        fp = fill_fp (TM_ALLOT_SS, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }
    else if (found_id ("debug"))
        {
        need_id ("flag");
        if (found_id ("on"))
            {
            el = fill_int_elist (ST_WORD, 1);
            }
        else if (found_id ("off"))
            {
            el = fill_int_elist (ST_WORD, 0);
            }
        else if (found (K_TO))
            {
            el = get_elist (word_typ);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'on', 'off' or 'to'");
            }
        fp = fill_fp (TM_SET_DEBUG_FLAG, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }
    else
        {
        ell = (el = get_thm_id ());
    
        if (found_id ("lines"))
            {
            need (K_TO);
            ell = (ell->next = get_wd_set_list ());
            fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_SET, el), fp_end);
            }
        else if (found_id ("line"))   
            {
            ell = (ell->next = get_elist (word_typ));
            need (K_TO);
            ell = (ell->next = get_wd_set ());
            fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_SET_LINE, el), fp_end);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'line' or 'lines'");
            }
        }
    return;
    }

/*-h-   VOID th_open_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "open..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */

VOID th_open_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;

    need_id ("matrix");
        {
        ell = (el = get_thm_id ());
    
        if (found_id ("lines"))
            {
            need (K_TO);
            ell = (ell->next = get_wd_set_list ());
            fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_OPEN, el), fp_end);
            }
 
       else if (found_id ("line"))   
            {
            ell = (ell->next = get_elist (word_typ));
            need (K_TO);
            ell->next = get_wd_set ();
            fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_OPEN_LINE, el), fp_end);
            }
        }

    return;
    }

/*-f-   VOID th_close_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "close..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID th_close_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;

    need_id ("matrix");
    ell = (el = get_thm_id ());

    if (found_id ("lines"))
        {
        need (K_TO);
        ell = (ell->next = get_wd_set_list ());
        fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_CLOSE, el), fp_end);
        }

    else if (found_id ("line"))   
        {
        ell = (ell->next = get_elist (word_typ));
        need (K_TO);
        ell->next = get_wd_set ();
        fill_ap_wrt (s, 3, fp_dev, fill_fp (THM_CLOSE_LINE, el), fp_end);
        }

    return;
    }

/*-h- PRIVATE VOID th_ss_stmts (s, op) .........................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *      WORD         op         - the function opcode to use                   :
 *                                                                             :
 *      Parses a "|load | th matrix state ..." test statement and returns it   :
 *                |store|                                                      :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE VOID th_ss_stmts (STMT *s, WORD op)
    { 

    E_LIST      *ss_el;
    E_LIST      *bnk_el;
    E_LIST      *tmp_el;
    FP_LIST     *fp;

    need_id ("matrix");
    need_id ("state");

    ss_el = get_elist (word_typ);
    
    if (found_id ("on"))
        {
        need_id ("bank");
        tmp_el = get_elist (set_word_typ);
        
        if (tmp_el->expr->typ.base_typ != ST_SET)
            {
            bnk_el = (E_LIST *) calloc(1, sizeof (E_LIST));
            bnk_el->expr = convert_int_to_set (tmp_el->expr);
            bnk_el->size = THM_MAX_BANKS;
            }
        else
            {
            bnk_el = tmp_el;
            bnk_el->size = THM_MAX_BANKS;
            }
        }
    else
        {
        bnk_el = tsc_fill_int_el (ST_WORD, 0); /* a define should be here */
        }
    tsc_append_el (&ss_el, bnk_el);
    fp = tsc_build_fp (op, ss_el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
    }


/*-f-   VOID th_load_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "load th ..." test statement and returns it                :
 *                                                                             :
 *.............................................................................:
 */
VOID th_load_stmts (STMT *s)
    { 
    th_ss_stmts (s, TM_RESTORE_STATE);
    }

/*-f-   VOID th_store_stmts (s) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "store th ..." test statement and returns it               :
 *                                                                             :
 *.............................................................................:
 */
VOID th_store_stmts (STMT *s)
    { 
    th_ss_stmts (s, TM_STORE_STATE);
    }
