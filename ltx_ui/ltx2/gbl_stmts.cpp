/* gbl_stmts.c - Parser for LTX2 global driver test statements. 
** 
**  
**      Copyright 1988-1995, LTX Corporation, Westwood, MA  
**
** GBL_STMTS.C - Parser for LTX2 global driver test statements. 
** 
**  Revision History:  
**
**  02-22-10    son     Alignment project: Remove the option 'test head power'
**                      in disable statement
**  00-03-09    cheil   Same as below but this time for read uth syntax.
**  00-02-11    yam     Removed the validity check for slot in set_uth_syntax().
**                      You can not check the contents of variable at this
**                      point. (SPR09136)
**  99-07-28    rtp     Add disconnect dvm modules
**  96-09-24    tomb    Resolve compilation messages reported by insight of
**                      insure++ 3.0 (SPR 9306).
**  96-02-13    bkd     Removed tmux_add_id(), because this needs to be done
**                          at run-time in the TC, instead of at compile-time,
**                          because the user can supply a tm_list variable with
**                          the TMU in it, and we can't deal with this case at
**                          compile time.  (TC_GLB_TM_ID_SET and TC_GLB_TMID_SET_VAL,
**                          the commands used to specify a list of TMs to the TC,
**                          now cause the TC to execute the routine
**                          make_tm_list_add_tmux() instead of make_tm_list().)
**  95-11-30    bkd     Added tmux_add_id() to add TM_TMUX to tmid list for
**                          system stored state related syntax, if TM_TMU is found.
**  20-May-94   alb     fixed gnu warnings in glb_disabl_stmts
**  01-Mar-94   alski   Changed new_lcalloc to calloc.
**  28-Sep-92   tga     Added "enable test head power" (spr#3055).
**  15-Apr-92   FLB     Modified routine gbl_ontm_fp to accept a list constant
**                          which contains TMIDs.
**  10-Feb-92   FLB     Added gbl_load_stmts and gbl_store_stmts and modified 
**                          glbl_set_stmts to handle system stored state syntax.
**  03-Nov-91   Wendy   ANSI task force
**  06-Dec-90   EYM     Converted into ANSI
**  06-Dec-90   EYM     Changed type of glbl_io_phrase() from VOID to WORD (as used)
**  19-Jan-89   DAW     Cleaned up include list.
**  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
**  15-Aug-88   DAW     Moved wait procedure to MISC_STMTS.C.
**  15-Aug-88   KPB     Added wait procedure moved from PM_STMTS.C [DEC integ]
**  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
**  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
**                          because the device number is no longer a 
**                          parameter to be passed to these routines.
**  12-Jul-88   DAW     Changed gbl_read_stmts (dev, s, t) to 
**                          gbl_read_stmts (s, t).
**  24-Jun-88   DAW     Added Header.
**                      Cleaned up code and routine headers.
#include <util/ltx_trans_path.h>
**                      Changed #include <ltx_std.h> to "include/ltx_std.h".
**                      Changed TM_GLOBAL to TM_TC_GLOBAL in gbl_clr_stmts 
**                          and gbl_set_stmts.
*/ 

#include <stdlib.h>

#include "include/ltx_std.h"

#include "include/gbl_stmts.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ph_ops.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/globals.h"
#include "include/heap.h"
#include "include/statement.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/tsc_subs.h"
#include "include/t_stmts_util.h"
#include "include/expr.h"
#include "include/sbif.h"
#include "include/iostmt.h"
#include "include/teststmts.h"

PRIVATE FP_LIST *gbl_ontm_fp(VOID);
PRIVATE VOID tmux_add_id(FP_LIST *tmid_fp);
PRIVATE VOID gbl_ss_stmts(STMT *s, WORD op);
PRIVATE VOID set_uth_syntax (STMT *s);
PRIVATE VOID read_uth_syntax (STMT *s);
PRIVATE VOID reset_uth_syntax (STMT *s);
extern LEX_VAL get_device ();
  
PRIVATE DIM_LIST  wd_dim_list = {0, 0, NULL};
PRIVATE TDEF      wd_or_wd_arr = {ST_WORD, &wd_dim_list };



/*-h-   VOID gbl_clr_stmts (s) .................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 : 
**                                                                             :
**      Parses a "clear ..." test statement and returns it                     :
**                                                                             :
**.............................................................................:
*/
EXPORT VOID gbl_clr_stmts ( STMT    *s)
    { 
    E_LIST  *ap_elist;
    FP_LIST *ap_fp;
    FP_LIST *cookie_fp;
    E_LIST  *link;
    E_LIST  *tm_id;
    FP_LIST *tm_id_fp;


    if (found_id ("all"))
        {
        need_id ("events");
        if (found_id ("on"))
            {
            tm_id = get_elist (list_typ);
            if (tm_id->expr->e_type != X_LISTCON)
                {
                tm_id->flags   |= VD_DATA;  /* gbl driver always wants saps */
                tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
                }

            else   
                tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }

        else   
            tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_EV_RAM_CLEAR);
        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, cookie_fp, fp_end);
        }

    else if (found_id ("event"))   
        {
        link    = ap_elist      = fill_int_elist (ST_WORD, 4);
        link    = (link->next   = fill_int_elist (ST_WORD, TM_EV_CLEAR));
        link    = (link->next   = get_elist (word_typ));
        link    = (link->next   = fill_int_elist (ST_WORD, TM_EOAP));
        ap_fp   = fill_fp (TC_GLB_APK_PKT, ap_elist);

        if (found_id ("on"))
            {
            tm_id = get_elist (list_typ);
            if (tm_id->expr->e_type != X_LISTCON)
                {
                tm_id->flags   |= VD_DATA;  /* gbl driver always wants saps */
                tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
                }
            else   
                tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }

        else   
            tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, ap_fp, fp_end);
        }

    else if (found_id ("alarms"))   
        {
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_CLEAR_ALARMS, no_typ, (ARG_LIST *)NULL);
        }

    else if (found_id ("fail"))
        {
        if (found_id ("on"))
            {
            tm_id = get_elist (list_typ);
            if (tm_id->expr->e_type != X_LISTCON)
                {
                tm_id->flags   |= VD_DATA;  /* gbl driver always wants saps */
                tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
                }

            else   
                tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }

        else   
            tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_FAIL_CLEAR);
        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, cookie_fp, fp_end);
        }
    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'all events', 'alarms', or TM identifier");
    return;
    }


/*-h-   VOID gbl_enb_stmts (s) .................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "enable ..." test statement and returns it                    :
**                                                                             :
**.............................................................................:
*/
VOID gbl_enb_stmts (STMT    *s)
    { 
    FP_LIST *cookie_fp;
    E_LIST  *el;
    E_LIST  *tm_id;
    FP_LIST *tm_id_fp;


    if (found_id ("events"))
        {
        if (found_id ("on"))
            {
            tm_id = get_elist (list_typ);
            if (tm_id->expr->e_type != X_LISTCON)
                {
                tm_id->flags   |= VD_DATA; /* gbl driver always wants saps */
                tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
                }

            else   
                tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }

        else   
            tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_EV_ENABLE);
        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, cookie_fp, fp_end);
        }

    else if (found_id ("alarms"))   
        {
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_ENABLE_ALARMS, no_typ, (ARG_LIST *)NULL);
        }

    else if (found_id ("parallel"))
        {
        need_id ("port");
        need_id ("output");
        need_id ("on");
        el                      = get_elist (long_typ);
        fp_dev                  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);
        s->typ.write_ap.device  = TM_PH_CONTROL;   
        fp_end                  = fill_fp (TM_EOAP, (E_LIST *)NULL);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHP_ENABLE, el), fp_end);
        }
    else if (found (K_TEST))
        {
        p_error(GENERIC, "'test' option is no longer supported in this OS");
        }
    else if (found_id ("background"))
        {
        if (inside_queue_safe_scope)
            p_error(GEN_ERR_IN_Q_SAFE, "enable background stmts");
        need_id ("execution");
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_ENABLE_BACKGROUND, no_typ, (ARG_LIST *)NULL);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'events', 'alarms', 'parallel', 'background' or TM identifier");

    return;
    }


/*-h-   VOID gbl_disabl_stmts (s) ..............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 : 
**                                                                             :
**      Parses a "disabl..." test statement and returns it                     :
**                                                                             :
**.............................................................................:
*/
VOID gbl_disabl_stmts (STMT    *s)
    { 
    FP_LIST *cookie_fp;
    E_LIST  *tm_id;
    FP_LIST *tm_id_fp;


    if (found_id ("events"))
        {
        if (found_id ("on"))
            {
            tm_id = get_elist (list_typ);
            if (tm_id->expr->e_type != X_LISTCON)
                {             
                tm_id->flags   |= VD_DATA; /* gbl driver always wants saps */
                tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
                }

            else   
                tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }

        else   
            tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_EV_DISABLE);
        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, cookie_fp, fp_end);
        }

    else if (found_id ("alarms"))   
        {
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_DISABLE_ALARMS, no_typ, (ARG_LIST *)NULL);
        }

    else if (found_id ("parallel"))
        {
        need_id ("port");
        fp_dev                  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);
        s->typ.write_ap.device  = TM_PH_CONTROL;   
        fp_end                  = fill_fp (TM_EOAP, (E_LIST *)NULL);

        if (found_id ("a"))  // gnu wants 0, not NULL for arg 1
            fill_ap_wrt (s, 3, fp_dev, fill_fp (0, (E_LIST *)NULL), fp_end);

        else if (found_id ("b")) // gnu wants 0, not NULL for arg 1
            fill_ap_wrt (s, 3, fp_dev, fill_fp (0, (E_LIST *)NULL), fp_end);

        else 
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a' or 'b'");
        }
    else if (found_id ("background"))
        {
        if (inside_queue_safe_scope)
            p_error(GEN_ERR_IN_Q_SAFE, "disable background stmts");
        need_id ("execution");
        s->s_type = PROC_CALL; 
        fill_proc_call (s, F_DISABLE_BACKGROUND, no_typ, (ARG_LIST *)NULL);
        }

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'events', 'alarms', 'parallel', 'background' or TM identifier");

    return;
    }


/*-h-   VOID gbl_gate_stmts (s, g_state) .......................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**      WORD        g_state     - State to set the gate 1=ON 0=OFF             :
**                                                                             :
**      Parses a "gate..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID gbl_gate_stmts (STMT    *s, WORD    g_state)
    { 
    FP_LIST *cookie_fp;
    FP_LIST *tm_id_fp;

    tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);

    if (g_state == 0)
        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_GATE_OFF);

    else
        cookie_fp = fill_wd_fp (TC_GLB_SEND_COOK, CK_GATE_ON);

    fill_ap_wrt (s, 4, fp_dev, tm_id_fp, cookie_fp, fp_end);
    return;
    }


/*-h-   VOID gbl_read_stmts (s, t) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**      LEX_VAL     t           - token for device id (ws or wm)               :
**                                                                             :
**      Parses a "read..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID gbl_read_stmts (STMT    *s,  LEX_VAL )
    { 
    ARG_LIST    *al_val;
    E_LIST      *el1;
    LVAL        lval;
    FP_LIST     *wmfp[20];
    WORD        wmfp_no;

    wmfp_no = 0;

    wmfp[wmfp_no++] = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL); 

    if (found_id ("parallel"))
        {
        need_id ("port");
        s->typ.write_ap.device  = TM_PH_CONTROL;   
        fp_dev                  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);
        fp_end                  = fill_fp (TM_EOAP, (E_LIST *)NULL);

        need_id ("into"); 
        get_lval (&long_typ, &lval, DEFAULT_TC);
        s->cont = new_stmt();

        fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHP_READ, (E_LIST *)NULL), fp_end);
        }

    else if (found_id ("alarms"))
        {
        need_id ("into");
        al_val = getf_lval_arg (bool_unsgn_ar_typ, SCALAR);
 
       if (al_val->arg.lval->typ.base_typ == ST_BOOLEAN)
            {
            s->s_type = PROC_CALL; 
            fill_proc_call (s, F_RD_ALARMS_BOOL, no_typ, al_val);
            }

        else 
            {
            need_id ("count");
            need_id ("into");
            al_val->next    = getf_lval_arg (int_typ, DEFAULT_TC);
            s->s_type       = PROC_CALL; 
            fill_proc_call (s, F_RD_ALARMS_ARRAY, no_typ, al_val);
            }
        }

    else if (found_id ("swapblock"))
        {
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_READ, (E_LIST *)NULL); 
        wmfp[wmfp_no++] = fill_fp (IDEE_SWAPBLK, (E_LIST *)NULL); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_READ);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return ;
        }

    else if (found_id ("socket"))   
        {
        need_id ("adapter");
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_READ, (E_LIST *)NULL); 
        wmfp[wmfp_no++] = fill_fp (IDEE_SKT_ADPTR, (E_LIST *)NULL); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_READ);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return ;
        }

    else if (found (K_TEST))   
        {
        need_id ("head");
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_READ, (E_LIST *)NULL); 

        need_id ("slot");
        wmfp[wmfp_no++] = fill_fp (IDEE_TH, get_elist (int_typ)); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_READ);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return ;
        }

    else if (found_id ("crate"))   
        {
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_READ, (E_LIST *)NULL); 
        el1             = get_elist (int_typ);

        need_id ("slot");
        el1->next       = get_elist (int_typ);
        wmfp[wmfp_no++] = fill_fp (IDEE_CRATE, el1);
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_READ);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return ;
        }

    else if (found_id ("uth") )
        {
        read_uth_syntax (s);
        return;
        }
    
    else   
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read ...");

    return;
    }


/*-h- PRIVATE E_TERM *p_tmid_list ()
** 
** 
** This routine is meant to parse a comma separated list of TMIDs.
** It assumes at least one TMID must be present and will terminate when a comma is 
** not found after a TMID.  It will complain if something other than a TMID is
** found between the commas.
*/
PRIVATE E_TERM *p_tmid_list ( VOID )
    {
    ARG_LIST    *farg; 
    ARG_LIST    *larg;
    ARG_LIST    *arg;
    E_TERM      *term;
/*    PROC        *func;*/
    COUNT       arg_count;
    LEX_VAL     t;
    LIST        *list;
    WORD        *elem;
    COUNT        pos = curval.pos;

        /* parse the list */
    farg = larg = (ARG_LIST *)NULL;
    arg_count = 0;

    do
        { 
        arg = fill_expr_arg (get_tmid());
        add_list (farg, larg, arg); 
        arg_count++; 
        }
    while ((t = get_tok()) == O_COMMA); 
    back_tok (t); 
    
        /* build the list term */
    term = tree (X_LISTCON, pos, (E_TERM *)NULL, (E_TERM *)NULL); 
    list = &(term->value.vals.list);
    list->list_len = arg_count;
    list->listptr = elem = (WORD *) calloc (2, arg_count);
    for (arg = farg; arg; arg = arg->next)
        {
        *elem++ = (WORD) arg->arg.xpr->value.vals.val;
        }
    return (term);
    }


/*-h- PRIVATE E_LIST *get_tmid_list_elist ()
** 
** 
** This routine is meant to get the constant TM list expression which
** follows the '<:' in the source code.  It mimics all the functionality
** below get_elist with the added assumptions than the '<:' has already
** been parsed out of the input stream, and what follows will be comma separated
** TMIDs.  It will parse off the ':>'.
*/
PRIVATE E_LIST *get_tmid_list_elist ( VOID )
    {
    E_LIST  *el; 
 
    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = p_tmid_list ();
    el->expr->typ.base_typ = ST_LIST;

    need(RLIST_OP);

    return (el); 
    }


/*-h- PRIVATE FP_LIST *gbl_ontm_fp(VOID)
**  
**  Parses the optional "on <tmlist>" section of a global driver statement.
**  Returns the correct FP_LIST for what is found.
*/
PRIVATE FP_LIST *gbl_ontm_fp (VOID)
    { 
    E_LIST  *tm_id;
    FP_LIST *tm_id_fp;

    if (found_id ("on"))
        {
        if (found(LLIST_OP))
            {
            tm_id = get_tmid_list_elist ();
            }
        else
            {
            tm_id = get_elist (list_typ);
            }
        if (tm_id->expr->e_type != X_LISTCON)
            {
            tm_id->flags   |= VD_DATA;  /* gbl driver always wants saps */
            tm_id_fp        = fill_fp (TC_GLB_TM_ID_SET, tm_id);
            }
        else   
            {
            tm_id_fp = fill_fp (TC_GLB_TMID_SET_VAL, tm_id);
            }
        }
    else   
        {
        tm_id_fp = fill_fp (TC_GLB_SEND_ALL, (E_LIST *)NULL);
        }
    return (tm_id_fp);
    }


/*-h- PRIVATE VOID gbl_ss_stmts (s, op)
**  
**  STMT    *s  - the statement being parsed.
**  WORD     op - the opcode to use to indicate if this is a load or store stmt.
**  
**  Parses a "|load | ..." test statement and returns it.
**            |store|
**  
**  Syntax supported is:
**  
**      |load | system state <wexpr> [on |<tm_list>|]
**      |store|                          |<tm_set> |
*/
PRIVATE VOID gbl_ss_stmts (STMT *s, WORD op)
    { 
    E_LIST  *ap_elist;
    FP_LIST *ap_fp;
    E_LIST  *link;
    FP_LIST *tm_id_fp;

    if (found_id ("system"))
        {
        need_id ("state");

        link    = ap_elist      = fill_int_elist (ST_WORD, 5);
        link    = (link->next   = fill_int_elist (ST_WORD, op));
        link    = (link->next   = get_elist (word_typ));
        link    = (link->next   = fill_int_elist (ST_WORD, 0));
        link    = (link->next   = fill_int_elist (ST_WORD, TM_EOAP));
        ap_fp   = fill_fp (TC_GLB_APK_PKT, ap_elist);
        
        tm_id_fp = gbl_ontm_fp();

        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, ap_fp, fp_end);
        }
    else   
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'system', or TM identifier");
        }
    }


/*-h- EXPORT VOID gbl_load_stmts (s)
**  
**  STMT    *s  - the statement being parsed
**  
**  Parses a "load ..." test statement and returns it.
**  
**  Syntax supported is:
**  
**      load system stored state <wexpr> [on |<tm_list>|]
**                                           |<tm_set> |
*/
EXPORT VOID gbl_load_stmts (STMT *s)
    { 
    gbl_ss_stmts (s, TM_RESTORE_STATE);
    }


/*-h- EXPORT VOID gbl_store_stmts (s)
**  
**  STMT    *s  - the statement being parsed
**  
**  Parses a "store ..." test statement and returns it.
**  
**  Syntax supported is:
**  
**      store system stored state <wexpr> [on |<tm_list>|]
**                                            |<tm_set> |
*/
EXPORT VOID gbl_store_stmts (STMT *s)
    { 
    gbl_ss_stmts (s, TM_STORE_STATE);
    }


/*-p-***************************************************************************
**                          ID EEPROM Instructions                             *
********************************************************************************
*/

/*-h-   E_LIST *glbl_set_elist (sptr, dir ) ....................................
**                                                                             :
**      E_LIST  **sptr          - the statement that is parsed                 : 
**      WORD    dir             - global opcode for eeprom instruction         :
**                                                                             :
**      Returns the expression list for global eeprom set phrases              :
**                                                                             :
**.............................................................................:
*/
E_LIST *glbl_set_elist (STMT    **sptr, WORD    dir)
    {
    E_LIST  *el1;
    LVAL    lval;
    E_LIST  *val;


    if (dir == TC_GLB_IDEE_SET)
        {
        need (K_TO);
        val = get_elist (int_str_typ);

        if (val->expr->typ.base_typ == ST_STRING)
            {
            if (val->expr->e_type != L_SCON)
                {
                val->flags  = VD_DATA;
                el1         = fill_int_elist (ST_WORD, IDEE_SAP_STR);
                el1->next   = val;
                }

            else   
                {
                el1         = fill_int_elist (ST_WORD, IDEE_STRING);
                el1->next   = val;
                }
            }

        else   
            {
            el1         = fill_int_elist (ST_WORD, IDEE_VALUE);
            el1->next   = val;
            }
        }

    else   
        {
        need_id ("into");
        need_lval (&int_str_typ, &lval);

        if (lval.typ.base_typ == ST_STRING)
            {
            el1     = fill_int_elist (ST_WORD, IDEE_STRING);
            *sptr   = ((*sptr)->cont = new_stmt());
            fill_ap_rd (*sptr, RD_STRING, 4, &lval);
            }

        else   
            {
            el1     = fill_int_elist (ST_WORD, IDEE_VALUE);
            *sptr   = ((*sptr)->cont = new_stmt());
            fill_ap_rd (*sptr, RD_SINGLE_VAL, 4, &lval);
            }
        }
    
    return (el1);
    }


/*-h-  WORD glbl_io_phrase (s, num, wmfp, dir) .........................
**                                                                             :
**      STMT    *s          - the statement that is parsed                     :
**      WORD    num         - the wmfp number to be returned                   :
**      FP_LIST *wmfp[]     - function packet list to be filled                :
**      WORD    dir         - global opcode for eeprom instruction             :
**                                                                             :
**      Returns returns the 'wm' function packet number for eeprom io phrases  :
**                                                                             :
**.............................................................................:
*/
  WORD glbl_io_phrase (STMT *s, WORD    num, FP_LIST *wmfp[], WORD dir)
    {   
    LEX_VAL tk;
    STMT    *slist;
    STMT    **sptr;

    slist   = s;
    sptr    = &slist;

    do  {
        if (found_id ("user"))
            {
            if (found_id ("id"))
                wmfp[num++] = fill_fp (IDEE_USER_ID, 
                                        glbl_set_elist (sptr, dir));   

            else if (found_id ("rev"))   
                wmfp[num++] = fill_fp (IDEE_USER_REV, 
                                        glbl_set_elist (sptr, dir));   

            else if (found_id ("variation"))
                wmfp[num++] = fill_fp (IDEE_USER_VAR,
                                        glbl_set_elist (sptr, dir));   
            }

        else if (found_id ("id"))   
            wmfp[num++] = fill_fp (IDEE_ID, glbl_set_elist (sptr, dir));   

        else if (found_id ("rev"))   
            wmfp[num++] = fill_fp (IDEE_REV, glbl_set_elist (sptr, dir));   

        else if (found_id ("variation"))   
            wmfp[num++] = fill_fp (IDEE_VAR, glbl_set_elist (sptr, dir));   

        else if (found_id ("serial"))   
            {
            need_id ("number");
            wmfp[num++] = fill_fp (IDEE_SNUM, glbl_set_elist (sptr, dir));   
            }

        } while ((tk = get_tok ()) == O_COMMA);

    back_tok (tk);   
    wmfp[num++] = fill_fp (IDEE_DONE, (E_LIST *)NULL);   
    return (num);        
    }


/*-h-EXPORT WORD glbl_set_stmts (s)
**  
**  STMT        *s          - the statement that is parsed
**  
**  Parses "set swapblock/socket adapter/test head/crate..." statement
**  
**  Syntax Supported is:
**  
**      set |swapblock     | [user] |id            | to <expr>
**          |socket adapter|        |rev           |
**          |test head     |        |variation     |
**          |crate         |        |serial number |
**    and
**      set system stored state [table] size to <wexpr>
**    and
**      set uth <str_expr> |<wexpr>   | to |<wexpr>       |
**                         |<set_expr>|    |<w_array_expr>|
*/
EXPORT WORD glbl_set_stmts (STMT *s)
    { 
    E_LIST  *el1;
    FP_LIST *wmfp[20];
    WORD     wmfp_no;

    E_LIST  *ap_elist;
    FP_LIST *ap_fp;
    E_LIST  *link;
    FP_LIST *tm_id_fp;

    wmfp_no         = 0;
    wmfp[wmfp_no++] = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL); 

    if (found_id ("swapblock"))
        {
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_SET, (E_LIST *)NULL); 
        wmfp[wmfp_no++] = fill_fp (IDEE_SWAPBLK, (E_LIST *)NULL); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_SET);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return (NO);
        }

    else if (found_id ("socket"))   
        {
        need_id ("adapter");

        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_SET, (E_LIST *)NULL); 
        wmfp[wmfp_no++] = fill_fp (IDEE_SKT_ADPTR, (E_LIST *)NULL); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_SET);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return (NO);
        }

    else if (found (K_TEST))   
        {
        need_id ("head");
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_SET, (E_LIST *)NULL); 

        need_id ("slot");

        wmfp[wmfp_no++] = fill_fp (IDEE_TH, get_elist (int_typ)); 
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_SET);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s,wmfp_no, wmfp);
        return (NO);
        }

    else if (found_id ("crate"))   
        {
        wmfp[wmfp_no++] = fill_fp (TC_GLB_IDEE_SET, (E_LIST *)NULL); 
        el1             = get_elist (int_typ);

        need_id ("slot");

        el1->next       = get_elist (int_typ);
        wmfp[wmfp_no++] = fill_fp (IDEE_CRATE, el1);
        wmfp_no         = glbl_io_phrase (s, wmfp_no, wmfp, TC_GLB_IDEE_SET);
        wmfp[wmfp_no++] = fill_fp (TM_EOAP, (E_LIST *)NULL);

        filla_ap_wrt (s, wmfp_no, wmfp);
        return (NO);
        }
    else if (found_id ("system"))
        {
        need_id ("stored");
        need_id ("state");
        if (found_id ("table"))
            ;/* ignore it, it's optional to make the syntax read better */
        need_id ("size");
        need (K_TO);

        link    = ap_elist      = fill_int_elist (ST_WORD, 4);
        link    = (link->next   = fill_int_elist (ST_WORD, TM_ALLOT_SS));
        link    = (link->next   = get_elist (word_typ));
        link    = (link->next   = fill_int_elist (ST_WORD, TM_EOAP));
        ap_fp   = fill_fp (TC_GLB_APK_PKT, ap_elist);

        tm_id_fp = gbl_ontm_fp();

        fp_dev = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
        fill_ap_wrt (s, 4, fp_dev, tm_id_fp, ap_fp, fill_fp (TM_EOAP, (E_LIST *)NULL));
        return (NO);
        }
    else if (found_id ("uth"))
        {
        set_uth_syntax ( s );
        return (NO);
        }
    else
        return (YES);
    }

/*-h- PRIVATE VOID set_uth_syntax (STMT *s) 
 * 
 *       *s - the statement that is parsed
 *
 *  This function directs a call to one of four functions,
 *  depending upon the types of the arguments.
 *
 *  Syntax Supported is:
 *  
 *      set uth <str_expr> |<wexpr>   | to |<wexpr>       |
 *                         |<set_expr>|    |<w_array_expr>|
 *
 *		set uth  | socket_adapter |  to | <wexpr>        |
 *		         |      scm       |  to | <w_array_expr> |
 */
PRIVATE VOID set_uth_syntax (STMT *s)
{
    ARG_LIST  *uth_name;    /* A string which is the uth card name */
    ARG_LIST  *chan_set;    /* A channel set or a single channel word */
    ARG_LIST  *word_array;  /* A word array or a single word */
    COUNT     fnum;         /* Which function we will send the data to
                             * depending upon the types input.  */
	E_TERM    *e_strexp = (E_TERM   *) NULL;
	E_TERM    *e_wrdexp = (E_TERM   *) NULL;
	BOOL	  sockAdapt = FALSE;
    
	if ( found_id( "socket_adapter" ) || found_id( "scm" ) )
	{
		sockAdapt = TRUE;
		/* e_strexp = fill_str_expr( "socket_adapter" ); */
		e_strexp = fill_str_expr( "" );
		uth_name = fill_expr_arg( e_strexp );
		e_wrdexp = fill_int_expr( ST_WORD, 1001 );
		chan_set = fill_expr_arg( e_wrdexp );
	}
	else
	{
		/* Do just like an sbif */  
		uth_name = need_expr_arg( string_typ, DEFAULT_TC);
		if ( strcmp( uth_name->arg.xpr->value.vals.str.sptr, "socket_adapter" ) == 0 )
		{
			sockAdapt = TRUE;
		}
		chan_set = need_expr_arg( set_word_typ, DEFAULT_TC );
	}

	need (K_TO);
    word_array = need_expr_arg( wd_or_wd_arr, SCALAR + ANY_ARRAY );
    
    /*  Figure out the function to call from the data types input.
    */
   if (word_array->arg.xpr->typ.dim != NULL)    /* True if it is an array */
       {
       if ( chan_set->arg.xpr->typ.base_typ == ST_SET )
           {
		   sockAdapt = FALSE;
           fnum = F_SET_UTH_ADDR_ARRAY_SET;
           }
       else  fnum = F_SET_UTH_ADDR_ARRAY_WORD;
       }
   else          /* It is just a single word entry */
       {
       if ( chan_set->arg.xpr->typ.base_typ == ST_SET )
           {
		   sockAdapt = FALSE;
           fnum = F_SET_UTH_ADDR_WORD_SET;
           }
       else  fnum = F_SET_UTH_ADDR_WORD_WORD;
       }
       
    /* Set the links in the linked list */
    uth_name->next = chan_set;
    chan_set->next = word_array;
    word_array->next = NULL;
    
	/*	
	**	NOte that even though uth_name is filled, it is bypassed and therefore
	**	not sent to the tm if this is the socket adapter being referred to 
	*/

    /*  fill up the statement  */
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.args = ( ! sockAdapt ) ? uth_name : chan_set;
    s->typ.proc.proc_no = fnum;

    return;
}

/*-h- PRIVATE VOID read_uth_syntax (STMT *s) 
 * 
 *       *s - the statement that is parsed
 *
 *  This function directs a call to read from the specified
 *  user testhead card.
 *
 *  Syntax Supported is:
 *  
 *      read uth <str_expr> <wexpr> register <wexpr> into <wexpr>
 */
PRIVATE VOID read_uth_syntax (STMT *s)
{
    ARG_LIST  *uth_name;     /* A string which is the uth card name */
    ARG_LIST  *chan;         /* A channel word */
    ARG_LIST  *uth_addr;     /* A word address on the uth card */
    ARG_LIST  *cadence_addr; /* The address of a cadence variable */
    
	E_TERM    *e_strexp = (E_TERM   *) NULL;
	E_TERM    *e_wrdexp = (E_TERM   *) NULL;
	BOOL	  sockAdapt = FALSE;
    
	if ( found_id( "socket_adapter" ) || found_id( "scm" ) )
	{
		sockAdapt = TRUE;
		/* e_strexp = fill_str_expr( "socket_adapter" ); */
		e_strexp = fill_str_expr( "" );
		uth_name = fill_expr_arg( e_strexp );
		e_wrdexp = fill_int_expr( ST_WORD, 1001 );
		chan     = fill_expr_arg( e_wrdexp );
	}
	else
	{
		/* Do just like an sbif */  
		uth_name = need_expr_arg( string_typ, DEFAULT_TC);
		if ( strcmp( uth_name->arg.xpr->value.vals.str.sptr, "socket_adapter" ) == 0 )
		{
			sockAdapt = TRUE;
		}
		chan     = need_expr_arg( word_typ, DEFAULT_TC );
	}

    need_id ("register");
    uth_addr     = need_expr_arg( word_typ, DEFAULT_TC );
    need_id ("into");
    cadence_addr = need_lval_arg (&word_typ);
    
    /* Set the links in the linked list */
    uth_name->next     = chan;
    chan->next         = uth_addr;
    uth_addr->next     = cadence_addr;
    cadence_addr->next = NULL;
    
	/*	
	**	NOte that even though uth_name is filled, it is bypassed and therefore
	**	not sent to the tm if this is the socket adapter being referred to 
	*/

    /*  fill up the statement  */
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.args = ( ! sockAdapt ) ? uth_name : chan;
    s->typ.proc.proc_no = F_READ_UTH_ADDR_WORD;

    return;
}

/*-h-EXPORT WORD glbl_reset_stmts (s)
**  
**  STMT        *s          - the statement that is parsed
**  
**  Parses    reset uth bus
*/
EXPORT WORD glbl_reset_stmts (STMT *s)
    { 
   
    if (found_id ("uth"))
        {
        reset_uth_syntax ( s );
        return (NO);
        }
    else
        return (YES);
    }

/*-h- PRIVATE VOID reset_uth_syntax (STMT *s) 
 * 
 *       *s - the statement that is parsed
 *
 *  Syntax Supported is:
 *  
 *      set uth bus
 */
PRIVATE VOID reset_uth_syntax (STMT *s)
    {
    
    need_id ("bus");

    /*  fill up the statement  */
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.args = NULL;
    s->typ.proc.proc_no = F_RESET_UTH_BUS;

    }

/*-h-EXPORT WORD glbl_connect_stmts (s)
**  
**  STMT        *s          - the statement that is parsed
**  
**  Parses    connect dvm |ltx_internal_use_only to|<tm_id>
**                                                 |<multi_id> bank<n>
**                        |to head [ modules ]
**                                 [ socket  ]
**                        
*/
EXPORT WORD glbl_connect_stmts (STMT *s)
    {
    ARG_LIST  *tmid;         /* A tmid word */
    ARG_LIST  *bank;         /* A bank word */
    LEX_VAL    dev;
    WORD       proc_no;
    
    if (found(O_QUESTION))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'dz', 'dvm', or 'TMID'");
    else if (found_id ("dvm"))
        {
	if (found_id ("ltx_internal_use_only"))
	    {
	    need (K_TO);
	    	    
	    dev          = get_device ();
	    if (dev)
	        {
	        /* Push the TMID on the TC stack */
		tmid = fill_expr_arg (tsc_fill_int_expr (ST_WORD, dev));

		if (next_tok () != L_EOL)
	            bank           = need_expr_arg( word_typ, DEFAULT_TC );
		
		else
	            bank = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 99));

		tmid->next     = bank;
		bank->next     = NULL;
	    
		/*  fill up the statement  */
		s->typ.proc.proc_no      = F_CONNECT_DVM_CRATE;
		s->typ.proc.args         = tmid;

		s->s_type                = PROC_CALL;
		s->typ.proc.typ.base_typ = 0;
		s->typ.proc.typ.dim      = NULL;
	
		return(NO);
		}
	    else
	        {
		p_error (GENERIC, "Invalid TM identifier");
		}
	    }
	else if ( found (K_TO))
	    {
	    need_id ("head");

            if (found(L_EOL))
                proc_no = F_CONNECT_DVM_HEAD;
	    else if (found_id ("modules"))
                {
                if (found(L_EOL))
                    proc_no = F_CONNECT_DVM_MODULE;
                else if (found_id ("two"))
                    {
                    proc_no = F_CONNECT_DVM_MODULE_2WIRE;
                    need_id("wire");
                    need (K_MODE);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'two' or 'end of line'");
                }
	    else if (found_id ("socket"))
                {
                if (found(L_EOL))
                    proc_no = F_CONNECT_DVM_SOCKET;
                else if (found_id ("two"))
                    {
                    proc_no = F_CONNECT_DVM_SOCKET_2WIRE;
                    need_id("wire");
                    need (K_MODE);
                    }
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'two' or 'end of line'");
                }
	    else if (found_id ("two_wire_mode"))
		proc_no = F_CONNECT_DVM_2WIRE;
            else if (found_id ("two"))
                {
		proc_no = F_CONNECT_DVM_2WIRE;
                need_id("wire");
                need (K_MODE);
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'modules' or 'socket'");

	    /*  fill up the statement  */
	    s->typ.proc.proc_no      = proc_no;
	    s->typ.proc.args         = NULL;

	    s->s_type                = PROC_CALL;
	    s->typ.proc.typ.base_typ = 0;
	    s->typ.proc.typ.dim      = NULL;

	    return(NO);
	    }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'to' or 'ltx_internal_use_only'");
	}
    else if (found_id ("dz"))
        {
        need (K_TO);
        need_id ("head_ret");

        /*  fill up the statement  */
        s->typ.proc.proc_no      = F_CONNECT_DZ_HRET;
        s->typ.proc.args         = NULL;

        s->s_type                = PROC_CALL;
        s->typ.proc.typ.base_typ = 0;
        s->typ.proc.typ.dim      = NULL;
	
        return(NO);
        }

    return(YES);
    }

/*-h-EXPORT WORD glbl_disconnect_stmts (s)
**  
**  STMT        *s          - the statement that is parsed
**  
**  Parses    disconnect dvm | ltx_internal_use_only from all |
**                           | from head [ modules ]          |
**                                       [ socket  ]
**                           
*/
EXPORT WORD glbl_disconnect_stmts (STMT *s)
    {
    ARG_LIST  *tmid = (ARG_LIST *)NULL;         /* A tmid word */
    LEX_VAL  dev;
    WORD     proc_no;

    if (found(O_QUESTION))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'dz', 'dvm', or 'TMID'");
    else if (found_id ("dvm"))
        {
        if (found_id ("ltx_internal_use_only"))
            {
            need_id ("from");
                        
            dev = get_device ();
            if (dev)
                {
                /* Push the TMID on the TC stack */
                tmid = fill_expr_arg (tsc_fill_int_expr (ST_WORD, dev));

                tmid->next     = NULL;
            
                /*  fill up the statement  */
                s->typ.proc.proc_no      = F_DISCONNECT_DVM_CRATE;
                s->typ.proc.args         = tmid;

                s->s_type                = PROC_CALL;
                s->typ.proc.typ.base_typ = 0;
                s->typ.proc.typ.dim      = NULL;

                return(NO);
                }
	    else
		p_error (GENERIC, "Invalid TM identifier");
            }
        else if (found_id ("from"))
            {
            if (found_id ("head"))
                {
                if (found(L_EOL))
                    proc_no = F_DISCONNECT_DVM_HEAD;
                else if (found_id ("modules"))
                    proc_no = F_DISCONNECT_DVM_MODULE;
                else if (found_id ("socket"))
                    proc_no = F_DISCONNECT_DVM_SOCKET;
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'modules' or 'socket'");

                /*  fill up the statement  */
                s->typ.proc.args    = NULL;
                s->typ.proc.proc_no = proc_no;
                }
            else if (found_id ("all"))
                {
                /*dev = get_device ();/ * don't leave it hanging */
                tmid = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 0));
                /* the above means a disconnect down in the bif (ie tmid = 0)*/
                tmid->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, 0));
                tmid->next->next = NULL;

                proc_no = F_CONNECT_DVM_CRATE;

                /*  fill up the statement  */
                s->typ.proc.args    = tmid;
                s->typ.proc.proc_no = proc_no;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'all' or 'head'");

            s->s_type                = PROC_CALL;
            s->typ.proc.typ.base_typ = 0;
            s->typ.proc.typ.dim      = NULL;

            return(NO);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'from' or 'ltx_internal_use_only'");
        }
    else if (found_id ("dz"))
        {
        need_id ("from");
        need_id ("head_ret");

        /*  fill up the statement  */
        s->typ.proc.args         = NULL;
        s->typ.proc.proc_no      = F_DISCONNECT_DZ_HEAD_RET;
        
        s->s_type                = PROC_CALL;
        s->typ.proc.typ.base_typ = 0;
        s->typ.proc.typ.dim      = NULL;

        return(NO);
        }
    return(YES);
    }
