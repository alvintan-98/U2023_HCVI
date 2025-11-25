/*******************************************************************************
 *  cbits_stmts.c - Parser for LTX2 CBITS test statements
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  CBITS_STMTS.C - Parser for LTX2 CBITS test statements. 
 *      
 *      EXPORT  VOID    cbits_set_stmts (s)
 *      EXPORT  VOID    cbits_open_stmts (s)
 *      EXPORT  VOID    cbits_close_stmts (s)
 *      EXPORT  VOID    cbits_read_stmts (s)
 *      EXPORT  VOID    cbits_clr_stmts (s)
 *******************************************************************************
 */
/*******************************************************************************
 *  REVISION HISTORY:  
 *  
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  11-04-91	judd	ANSI Task Force
 *  09-05-90    FLB     Moved routines cbits_set_stmts, cbits_open_stmts,
 *                          cbits_close_stmts, cbits_read_stmts, and cbits_clr_stmts
 *                          to here from file misc_stmts.c to help isolate them and to
 *                          help reduce the size of that file.
 *                      Added routines cbits_load_stmts and cbits_store_stmts to
 *                          support stored states.
 */
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/cbits_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/cbits_ops.h"
#include "include/saps.h"
#include "include/tsc_subs.h"

#include "include/globals.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"

/*******************************************************************************/

/*-h-   VOID cbits_set_stmts (s)
 *
 *  STMT        *s          - the statement that is parsed
 *
 *  Parses set cbits ...
 *  
 *                  to |<set expr>| [on <list expr>]
 *                     |<lexpr>   |
 *      or
 *                  stored state size to <wexpr>
 *      or
 *                  debug flag to <wexpr>
 */
VOID cbits_set_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    FP_LIST     *fp;
    FP_LIST     *fp2;
    FP_LIST     *fp3;

    if (found (K_TO))
        {
        el = get_elist (lng_st_typ);
        if (found_id ("on"))
            {
            ell = get_elist (list_typ);
            fp  = fill_fp (CBITS_SET, (E_LIST *)NULL);
    
            if (el->expr->typ.base_typ == ST_SET) 
                {
                el->size = cbits_set_size;
                fp2 = fill_fp (CB_SET, el);
                }
    
            else   
                fp2 = fill_fp (CB_VALUE, el);
    
            if (ell->expr->e_type == X_LISTCON)
                fp3 = fill_fp (CB_C_LIST, ell);
    
            else
                {
                ell->flags = VD_DATA;
                fp3 = fill_fp (CB_V_LIST, ell);
                }
    
            fill_ap_wrt (s, 5, fp_dev, fp, fp2, fp3, fp_end);
            }
    
        else   
            {
            fp = fill_fp (CBITS_SET_NL, (E_LIST *)NULL);
            if (el->expr->typ.base_typ == ST_SET) 
                {
                el->size = cbits_set_size;
                fp2 = fill_fp (CB_SET, el);
                }
    
            else   
                fp2 = fill_fp (CB_VALUE, el);
    
            fill_ap_wrt (s, 4, fp_dev, fp, fp2, fp_end);
            }
        }
    else if (found_id ("stored"))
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
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'to', 'stored' or 'debug'");
        }
    return;
    }

/*-h-   VOID cbits_open_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "open..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID cbits_open_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    FP_LIST     *fp;
    FP_LIST     *fp2;
    FP_LIST     *fp3;

    el = get_elist (lng_st_typ);
    if (found_id ("on"))
        {
        ell = get_elist (list_typ);
        fp  = fill_fp (CBITS_OPEN, (E_LIST *)NULL);

        if (el->expr->typ.base_typ == ST_SET) 
            {
            el->size = cbits_set_size;
            fp2 = fill_fp (CB_SET, el);
            }

        else   
            fp2 = fill_fp (CB_VALUE, el);

        if (ell->expr->e_type == X_LISTCON)
            fp3 = fill_fp (CB_C_LIST, ell);

        else
            {
            ell->flags = VD_DATA;
            fp3 = fill_fp (CB_V_LIST, ell);
            }

        fill_ap_wrt (s, 5, fp_dev, fp, fp2, fp3, fp_end);
        }

    else   
        {
        fp = fill_fp (CBITS_OPEN_NL, (E_LIST *)NULL);
        if (el->expr->typ.base_typ == ST_SET) 
            {
            el->size = cbits_set_size;
            fp2 = fill_fp (CB_SET, el);
            }

        else   
            fp2 = fill_fp (CB_VALUE, el);

        fill_ap_wrt (s, 4, fp_dev, fp, fp2, fp_end);
        }

    return;
    }

/*-f-   VOID cbits_close_stmts (s) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "close..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID cbits_close_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *ell;
    FP_LIST     *fp;
    FP_LIST     *fp2;
    FP_LIST     *fp3;

    el = get_elist (lng_st_typ);
    if (found_id ("on"))
        {
        ell = get_elist (list_typ);
        fp  = fill_fp (CBITS_CLOSE, (E_LIST *)NULL);

        if (el->expr->typ.base_typ == ST_SET) 
            {
            el->size = cbits_set_size;
            fp2 = fill_fp (CB_SET, el);
            }

        else   
            fp2 = fill_fp (CB_VALUE, el);

        if (ell->expr->e_type == X_LISTCON)
            fp3 = fill_fp (CB_C_LIST, ell);

        else
            {
            ell->flags = VD_DATA;
            fp3 = fill_fp (CB_V_LIST, ell);
            }

        fill_ap_wrt (s, 5, fp_dev, fp, fp2, fp3, fp_end);
        }

    else   
        {
        fp = fill_fp (CBITS_CLOSE_NL, (E_LIST *)NULL);
        if (el->expr->typ.base_typ == ST_SET) 
            {
            el->size = cbits_set_size;
            fp2 = fill_fp (CB_SET, el);
            }

        else   
            fp2 = fill_fp (CB_VALUE, el);

        fill_ap_wrt (s, 4, fp_dev, fp, fp2, fp_end);
        }

    return;
    }

/*-h-   VOID cbits_read_stmts (s)..... .........................................
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX ALREADY PARSED:  "READ CBITS"
 *
 *  SYNTAX : 
 *  1.  "read cbits into <intexpr>/<lwexpr>/<setexpr> [width <listexpr>]"
 *  2.  "read cbits [alarm bits] into <intexpr>/<lwexpr>/<setexpr>
 *                                                    [width <listexpr>]"
 *  3.  "read cbits alarm flag into <boolexpr>"
 *  4.  "read cbits status register into <wexpr>"
 *
 *  REVISION HISTORY:
 *
 *  15-Jun-90   ALEX    Altered code to use new routines (i.e. tsc_?*)
 *                      Added stmts #2, #3 and #4.
 *..............................................................................
 */
VOID cbits_read_stmts (STMT    *s)
    { 
    BOOL     alarm_bits = NO;
    E_LIST  *el_read;
    FP_LIST *fp_read, *fp2, *fp3;
    LVAL     lval_read;

    el_read = (E_LIST *)NULL;
    fp_read = fp2 = fp3 = (FP_LIST *)NULL;

    /* STATEMENT #4
     */
    if (found_id("status"))
        {
        need_id("register");
        fp_read = tsc_build_fp (CBITS_READ_STS_REG, (E_LIST *)NULL);
        need_id("into");
        get_lval (&word_typ, &lval_read, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
        return;
        }        

    /* STATEMENTS #2 AND #3
     */
    else if (found_id ("alarm"))
        {
        /* STATEMENT #3
         */
        if (found_id("flag"))
            {
            fp_read = tsc_build_fp (CBITS_READ_ALARM_FLAG, (E_LIST *)NULL);
            need_id("into");
            get_lval (&bool_typ, &lval_read, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read, fp_end);
            return;
            }

        /* STATEMENT #2
         */
        else if (found_id("bits"))
            {
            need_id("into");
            alarm_bits = YES;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'flag', or 'bits'");
        }

    /* STATEMENT #1
     */
    else if (found_id ("into"))
        {
        alarm_bits = NO;
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'status', 'alarm', or 'into'");

    /* FINISHING STATEMENTS #1 AND #2
     * Get the lval and write the 'read_action_packet'
     */
    get_lval (&lng_st_typ, &lval_read, DEFAULT_TC);

    if (lval_read.typ.base_typ == ST_SET)
        {
        tsc_build_and_append_read_ap (s, RD_SET, &lval_read);
        fp2 = tsc_build_fp (CB_SET, (E_LIST *)NULL);
        }
    else /* If it is an 'integer' or an 'lword' */  
        {
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
        fp2 = tsc_build_fp (CB_VALUE, (E_LIST *)NULL);
        }

    if (found_id ("width"))
        {
        el_read = tsc_get_el (list_typ, DEFAULT_TC);

        if (alarm_bits)
            fp_read = tsc_build_fp (CBITS_READ_ALMS, (E_LIST *)NULL);
        else
            fp_read = tsc_build_fp (CBITS_READ, (E_LIST *)NULL);

        if (el_read->expr->e_type == X_LISTCON)
            {
            fp3 = tsc_build_fp (CB_C_LIST, el_read);
            }
        else
            {
            el_read->flags = VD_DATA;
            fp3 = tsc_build_fp (CB_V_LIST, el_read);
            }

        tsc_append_fp (&fp2, fp3);
        }
    else /* The 'width' option is not present */
        {
        if (alarm_bits)
            fp_read = tsc_build_fp (CBITS_READ_ALMS_NL, (E_LIST *)NULL);
        else
            fp_read = tsc_build_fp (CBITS_READ_NL, (E_LIST *)NULL);
        }

    tsc_append_fp (&fp_read, fp2);
    tsc_append_fp (&fp_read, fp_end);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_read);

    return;
    }

/*-f-   VOID cbits_clr_stmts (s) ...............................................
 *                                                                             : 
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "clear cbits alarm (s)" test statement and returns it         :
 *                                                                             :
 *.............................................................................:
 */
VOID cbits_clr_stmts (STMT    *s)
    {
    if (!found_id ("alarm"))   /* Test for either case -> "alarm (s)"   */
        need_id ("alarms");

    fill_ap_wrt (s, 3, fp_dev, fill_fp (CBITS_CLR_ALMS, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h- PRIVATE VOID cbits_ss_stmts (s, op) ......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *      WORD         op         - the function opcode to use                   :
 *                                                                             :
 *      Parses a "|store| cbits ..." test statement and returns it             :
 *                |load |                                                      :
 *                                                                             :
 *.............................................................................:
 */
PRIVATE VOID cbits_ss_stmts (STMT    *s, WORD     op)
    { 
    E_LIST      *cb_el;
    E_LIST      *ss_el;
    FP_LIST     *fp;
    WORD         data_tag;

    need_id ("state");
    ss_el = get_elist (word_typ);

    if (found_id ("on"))
        {
        cb_el = get_elist (set_list_typ);
        switch (cb_el->expr->typ.base_typ)
            {
            case ST_SET:
                cb_el->size = cbits_set_size;
                data_tag = CB_SET;
                break;

            case ST_LIST:
                if (cb_el->expr->e_type == X_LISTCON)
                    {
                    data_tag = CB_C_LIST;
                    }
                else
                    {
                    data_tag = CB_V_LIST;
                    cb_el->flags = VD_DATA;
                    }
                break;

            default:
                p_error (BAD_TYPE, "expected expression of type 'set' or 'list'");
                break;
            }
        }
    else
        {
        data_tag = CB_ALL_BITS;
        cb_el = (E_LIST *)NULL;
        }

    tsc_append_el (&ss_el, tsc_fill_int_el(ST_WORD, data_tag));
    if (cb_el != NULL)
        {
        tsc_append_el (&ss_el, cb_el);
        }
    fp = tsc_build_fp (op, ss_el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp, fp_end);
    }

/*-f-   VOID cbits_load_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "load cbits ..." test statement and returns it                :
 *                                                                             :
 *.............................................................................:
 */
VOID cbits_load_stmts (STMT    *s)
    { 
    cbits_ss_stmts (s, TM_RESTORE_STATE);
    }

/*-f-   VOID cbits_store_stmts (s) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "store cbits ..." test statement and returns it               :
 *                                                                             :
 *.............................................................................:
 */
VOID cbits_store_stmts (STMT    *s)
    {
    cbits_ss_stmts (s, TM_STORE_STATE);
    }
