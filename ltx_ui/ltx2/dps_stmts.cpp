/*******************************************************************************
 *  dps_stmts.c - Parser for LTX2 DPS test statements.
 * 
 *       Copyright 1988-1997, LTX Corporation, Westwood, MA  
 *******************************************************************************
 *  REVISION HISTORY:
 *
 *  97/06/12    ras     SPR #9628 - add measure <: list :> functionality
 *  97/04/11    rice    SPR #9159 - add functionality for
 *                      "set dps <chanid> to fv <farray>...".
 *                      "set dps <chanid> to fi <farray>...".
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  02/24/95    pk      SPR #5639 - update dps_gate_stmts() to handle optional
 *                          'on chan <word_set_list_expr>' clause
 *  20-May-94   alb     fixed gnu warnings in dps_prep_stmts
 *  02-Mar-94   alski   Changed new_lcalloc to calloc.
 *  94-Dec-29   rtp     changed BAD_OPTION, cur_lex_txt (get_tok ()), "read dps...");
 *                      to MISING_TOK to dps_read_stmts
 *  06-Oct-92   tga     Modified "set dps debug flag" to accept a number instead
 *                          of just "on" or "off" (spr 1693).
 *  16-Apr-92   tga     Changed "load dps <chan> state n at event m" action packet
 *                      from AP_EVENT_WT to AP_XEQ_ON_EVENT. Modified dps_meas_stmts 
 *                      so that the "at event" option cannot happen with "measure
 *                      into <farray>".
 *  03-Apr-92   tga     Added "el = el->next = elll" in dps_meas_stmts()
 *                      to append the local variable number.  
 *  05-Nov-91	judd	ANSI Task Force
 *  16-Jan-90   ALEX    Introduced dps_prep_stmts (s), included tsc.h and
 *                          removed doubly imported globals and routines.
 *                      Also removed "IMPORT (subs) SYMBOL *get_lval ();"
 *                          which is declared now as VOID and not (SYMBOL *)
 *  16-Nov-88   DAW     Changed ap_bank to fp_bank.
 *  25-Oct-88   DAW     Deleted unused IMPORT of fill_proc_call.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  02-Aug-88   DAW     Fixed error checking bugs in dps_dcon_stmts.
 *  01-Aug-88   DAW     Fixed error checking bugs in dps_conn_stmts.
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  25-Jul-88   DAW     Deleted 'dev' argument from dps_mask_stmts (), 
 *                          dps_unmask_stmts (), dps_upgrd_stmts () and
 *                          dps_dngrd_stmts ().
 *  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                          because the device number is no longer a 
 *                          parameter to be passed to these routines.
 *  12-Jul-88   DAW     Changed dps_read_stmts (dev, s, t) to 
 *                          dps_read_stmts (s, t).
 *                      Fixed dps_read_stmts to check for bad options.
 *  24-Jun-88   DAW     Added Header.
 *                      Cleaned up code and routine headers.
 *                      Changed #include <ltx_std.h> to "include/ltx_std.h".
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/dps_stmts.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/expr.h"

#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/ap_fcttab.h"
#include "include/dps_opcodes.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"

/***************************************************************/

PRIVATE WORD    dps_meas_fcts[] = { DPS_MM_VBL_SNG,     DPS_MS_VBL_SNG,
                                    DPS_MM_LCL_SNG,     DPS_MS_LCL_SNG,
                                    DPS_MM_VBL_AVG,     DPS_MS_VBL_AVG,   
                                    DPS_MM_LCL_AVG,     DPS_MS_LCL_AVG,   
                                    DPS_E_MM_VBL_SNG,   DPS_E_MS_VBL_SNG,
                                    DPS_E_MM_LCL_SNG,   DPS_E_MS_LCL_SNG,
                                    DPS_E_MM_VBL_AVG,   DPS_E_MS_VBL_AVG,   
                                    DPS_E_MM_LCL_AVG,   DPS_E_MM_LCL_AVG,   
                                  };



/*-h-   VOID dps_prep_stmts (s) ................................................
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "prepare dps <word_set_type> for fast [floating point] measure 
 *                   [at event <wexpr>]"
 *
 *  REVISION HISTORY:
 *
 *  08-Feb-90   ALEX    Altered code to reflect the above syntax in stmt #1.
 *..............................................................................
 */
VOID dps_prep_stmts (STMT    *s)
    { 
    E_LIST  *el_prep;
    E_LIST  *el_temp;
    FP_LIST *fp_chan;
    FP_LIST *fp_prep;

    el_prep = el_temp = (E_LIST *)NULL;
    fp_prep = fp_chan = (FP_LIST *)NULL;
    // gnu wants 0 instead of NULL
    fp_chan = tsc_parse_ch_expr (set_word_typ, dps_set_size, DPS_SSET, DPS_CSET, 
                                                                0, 0);

    need (K_FOR);
    need_id ("fast");

    if (found_id ("floating"))
        {
        need_id ("point");
        el_temp = tsc_fill_int_el (ST_LWORD, YES);
        }
    else if (next_tok () == K_MEASURE)
        el_temp = tsc_fill_int_el (ST_LWORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'floating', or 'measure'");

    need (K_MEASURE);

    if (found (K_AT))
        {
        need_id ("event");
        el_prep = tsc_get_el (word_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'at', or 'end of line'");

    tsc_append_el (&el_prep, el_temp);

    switch (fp_chan->elist->expr->typ.base_typ) 
        {
        case ST_WORD:
            tsc_build_and_append_fp (&fp_prep, DPS_PREP_FAST_S, el_prep);
            break;

        case ST_SET:
            tsc_build_and_append_fp (&fp_prep, DPS_PREP_FAST_M, el_prep);
            break;
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_prep, fp_end);
    }


/*-h-   VOID dps_set_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set dps ..." test statement and returns it                   :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_set_stmts (STMT    *s)
    { 

    FP_LIST *chan_set;
    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *ellll;
    FP_LIST *fp;
    FP_LIST *fp1;
    FP_LIST *fp_event;
    FP_LIST *frc; 
    BOOL    have_list;
    BOOL    limits;
    FP_LIST *ms; 
    BOOL    mx;
    COUNT   opcode;
    WORD    option;
    BOOL    volts;

    if (found_id ("l_adr"))   
        {
        el  = get_elist (long_typ);
        need (K_TO);

        el->next    = get_elist (long_typ);
        fp          = fill_fp (DPS_ST_LADR, el);

        fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
        }

    else if (found_id ("w_adr"))   
        {
        el  = get_elist (long_typ);
        need (K_TO);

        el->next    = get_elist (word_typ);
        fp          = fill_fp (DPS_ST_WADR, el);

        fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
        }

    else if (found_id ("f_adr"))   
        {
        el  = get_elist (long_typ);
        need (K_TO);

        el->next    = get_elist (float_typ);
        fp          = fill_fp (DPS_ST_FADR, el);

        fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
        }

    else if (found (K_LOCAL))   
        {
        need_id ("variable");
        need_id ("size");
        need (K_TO);

        el  = get_elist (word_typ);
        fp  = fill_fp (DPS_SET_LCL, el);

        fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
        }

    else if (found_id ("debug"))   
        {
        fp_event = 0;
        need_id ("flag");

        if (found_id ("on"))
            el  = fill_int_elist (ST_WORD, 1);

        else if (found_id ("off"))   
            el  = fill_int_elist (ST_WORD, 0);

        else if (found (K_TO))
            el  = get_elist (word_typ);

        else   
            p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'on', 'off', or 'to'");
       
        fp  = fill_fp (DPS_SET_DEBUG, el);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (DPS_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, fp_event, fp, fp_end);
        }

    else if (found_id ("bank"))   
        {
        need (K_TO);
        fp = fill_fp (DPS_BANK_SEL, get_elist (word_typ));
        fill_ap_wrt (s, 4, fp_dev, fp, fp_end);
        }

    else
        {
        chan_set    = get_dps_ch_fp (set_list_word_typ);
        have_list   = NO;

        if ((chan_set->opcode == DPS_CLIST)   ||
            (chan_set->opcode == DPS_C_CLIST) ||
            (chan_set->opcode == DPS_D_CLIST) || 
            (chan_set->opcode == DPS_SSET)    ||
            (chan_set->opcode == DPS_CSET)       )
            {
            have_list = YES;
            } 

        if (found (K_TO)) 
            {
            frc = (FP_LIST *)NULL;
            ms  = (FP_LIST *)NULL;
            fp1 = (FP_LIST *)NULL;

            if (found_id ("fv"))
                {  
                el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                el->expr    = get_expr (flt_array_typ, SCALAR + ANY_ARRAY); 
                if (el->expr->typ.dim)
                    {
                    if (!have_list)
                        p_error (WRONG_TYPE, "Array", "float");

                    else   
                        {
                        ellll         = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                        ellll->expr   = fill_int_expr (ST_LWORD, 
                                            num_elements (el->expr->typ.dim)); 
                        ellll->next   = el;
                        el->flags     = VD_DATA; /* el is a float array */
                        frc           = fill_fp (DPS_FV_A, ellll);
                        }
                    }

                else if (found_id ("max")) 
                    { 
                    el->next    = get_elist (float_typ);
                    frc         = fill_fp (DPS_FV_MX, el);
                    }
 
                else 
                    frc = fill_fp (DPS_FV, el);
                }
  
            if (found_id ("fi"))
                {  
                el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                el->expr    = get_expr (flt_array_typ, SCALAR + ANY_ARRAY); 
                if (el->expr->typ.dim)
                    {
                    if (!have_list)
                        p_error (WRONG_TYPE, "Array", "float");

                    else   
                        {
                        ellll         = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                        ellll->expr   = fill_int_expr (ST_LWORD, 
                                            num_elements (el->expr->typ.dim)); 
                        ellll->next   = el;
                        el->flags     = VD_DATA; /* el is a float array */
                        frc           = fill_fp (DPS_FI_A, ellll);
                        }
                    }

                else if (found_id ("max")) 
                    { 
                    el->next    = get_elist (float_typ);
                    frc         = fill_fp (DPS_FI_MX, el);
                    }
 
                else 
                    frc = fill_fp (DPS_FI, el);
                }

            if (frc)/* LTXun17072 */
                if (((frc->opcode == DPS_FV_A) || (frc->opcode == DPS_FI_A))
                    && (chan_set->opcode == DPS_CLIST))
                    {
                    fp1 = fill_fp(DPS_F_VLIST, (E_LIST *)NULL);
                    }
                
            if (found (K_MEASURE))
                { 
                mx      = NO;
                limits  = NO;
                volts   = NO;
                el      = (E_LIST *)NULL;

                if (found_id ("i"))   
                    ;

                else if (found_id ("v"))
                    volts = YES;

                else   
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                "'i' or 'v'");
    
                if (found_id ("max")) 
                    {
                    el  = get_elist (float_typ); 
                    mx  = YES; 
                    }
 
                if (found_id ("limits")) 
                    { 
                    need_id ("max");
                    if (mx) 
                        ell = el->next = get_elist (float_typ);

                    else 
                        ell = el = get_elist (float_typ); 

                    need_id ("min");                        
                    ell->next   = get_elist (float_typ);                    
                    limits      = YES;                                    
                    }
 
                if (volts)
                    {
                    if (mx) 
                        opcode = (limits) ? DPS_MS_V_MX_LM : DPS_MS_V_MX; 

                    else 
                        opcode = (limits) ? DPS_MS_V_LM : DPS_MS_V;
                    }       

                else
                    {
                    if (mx) 
                        opcode = (limits) ? DPS_MS_I_MX_LM : DPS_MS_I_MX; 

                    else 
                        opcode = (limits) ? DPS_MS_I_LM : DPS_MS_I;
                    }       

                 ms = fill_fp (opcode, el);
                }

            if (!ms && !frc) 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'fv', 'fi' or 'measure'");
           
            fill_ap_wrt (s, 7, fp_dev, fp_bank, fp1, chan_set, frc, ms, fp_end);
            }
    
        else if (found_id ("clamps"))   
            {
            need (K_TO);
            need_id ("vmax");
            ell = el = get_elist (float_typ);
            need_id ("vmin");
            ell = (ell->next = get_elist (float_typ));
            need_id ("imax");
            ell = (ell->next = get_elist (float_typ));
            ell->next = 0;
            fp  = fill_fp (DPS_CLAMPS, el);
            fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
            }

        else if (found_id ("loop"))   
            {
            need (K_FOR);
            need_id ("minimum");
            if (found_id ("rise"))
                {
                need_id ("time");
                option = DPS_RISE_TIME;
                }

            else if (found_id ("settling"))   
                {
                need_id ("time");
                option = DPS_SETTLING_TIME;
                }

            else if (found_id ("overshoot"))   
                {
                option = DPS_OVERSHOOT;
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'rise time', 'settling time' or 'overshoot'");

            fp = fill_fp (DPS_LOOP, fill_int_elist (ST_WORD, option));

            if (found_id ("with"))
                {
                need_id ("cap");
                need (K_LOAD);
                need (K_OF);
                fp1 = fill_fp (DPS_CAP, get_elist (float_typ));
                }

            else   
                fp1 = 0;

            fill_ap_wrt (s, 6, fp_dev, fp_bank, chan_set, fp, fp1, fp_end);
            }
        else /* not a valid stmt */
            p_error (MISSING_TOK, cur_lex_txt (get_tok()),
                      "'loop', 'clamps', or 'to'");
        }
   return;
    }


/*-h-   VOID dps_mask_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "mask..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_mask_stmts (STMT    *s)
    { 
    FP_LIST     *chan_set;
    WORD        code;
    FP_LIST     *fp;


    chan_set    = get_dps_ch_fp (chid_typ);
    code        = get_dps_alopt ();
    fp          = fill_wd_fp (DPS_MSK_ALARMS, code);

    need_id ("alarms");
    fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID dps_unmask_stmts (s) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "unmask..." test statement and returns it                     :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_unmask_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    WORD    code;
    FP_LIST *fp;


    chan_set    = get_dps_ch_fp (chid_typ);
    code        = get_dps_alopt ();
    fp          = fill_wd_fp (DPS_UNMSK_ALARMS, code);

    need_id ("alarms");
    fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID dps_upgrd_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "upgrade..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_upgrd_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    WORD    code;
    FP_LIST *fp;


    chan_set    = get_dps_ch_fp (chid_typ);
    code        = get_dps_alopt ();
    fp          = fill_wd_fp (DPS_UPGRD_ALARMS, code);

    need_id ("alarms");
    fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID dps_dngrd_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "downgrade..." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_dngrd_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    WORD    code;
    FP_LIST *fp;


    chan_set    = get_dps_ch_fp (chid_typ);
    code        = get_dps_alopt ();
    fp          = fill_wd_fp (DPS_DNGRD_ALARMS, code);

    need_id ("alarms");
    fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID dps_store_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "store..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_store_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el = (E_LIST  *)NULL;
    FP_LIST *fp;
    FP_LIST *fp_event;


    if (found_id("ltx_internal_use_only"))
        {
        need_id ("apc");
        need_id ("cal");
        need_id ("factors");
        fp = tsc_build_fp (DPS_STORE_APC, (E_LIST  *)NULL);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        /*tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fill_fp (DPS_STORE_APC,el), fp_end);*/
        }
    
    else
        {
        fp_event    = (FP_LIST *)NULL;
        chan_set    = get_dps_ch_fp (chid_typ);

        need_id ("state");

        el  = get_elist (word_typ);
        fp  = fill_fp (DPS_ST_ST, el);


        if (found (K_AT))
            {
            need_id ("event");
            fp_event = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
            fill_ap_wrt (s, 5, fp_dev, fp_event, chan_set, fp, fp_end);
            }

        else
            fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
        }

    return;
    }

/*-h-   VOID dps_load_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "load..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_load_stmts (STMT    *s,  LEX_VAL )
    {       
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;
    FP_LIST *fp_event;

    if (found_id ("nominal"))  
        {
        need_id ("cal");
        need_id ("factors");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_NOM_CAL, (E_LIST *)NULL), fp_end);
        }

    else if (found_id ("cal"))  
        {
        need_id ("factors");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_LOAD_CAL, (E_LIST *)NULL), fp_end);
        }

    else
        {
        chan_set = get_dps_ch_fp (chid_typ);

        if (found_id ("state"))
            {
            el  = get_elist (word_typ);
            fp  = fill_fp (DPS_LD_ST, el);

            if (found (K_AT))
                {
                need_id ("event");
                fp_event = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
                fill_ap_wrt (s, 5, fp_dev, fp_event, chan_set, fp, fp_end);
                }
            else
                fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
            }
        }

    return;
    }

/*-h-   VOID dps_conn_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "connect..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_conn_stmts (STMT    *s, LEX_VAL )
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;
    BOOL    hs_bool;
    BOOL    lf_bool;
    BOOL    ls_bool;
    WORD    opcode;
    WORD    options;


    hs_bool     = NO;
    ls_bool     = NO;
    lf_bool     = NO;
    chan_set    = get_dps_ch_fp (set_word_typ);
    options     = 0;

    if (found (K_TO))
        {
        if (found_id ("head"))
            opcode = DPS_HD_CON;

        else if (found_id ("matrix"))
            opcode = DPS_MT_CON;

        else if (found_id ("cal"))
            opcode = DPS_CL_CON;

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'head', 'matrix', or 'cal'");

        if (found_id ("hs"))
            {
            hs_bool = YES;

            if (found_id ("remote"))
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_HS_REMOTE;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_HS_REMOTE;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_HS_REMOTE;
                        break;
                    }

            else if (found (K_LOCAL))
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_HS_LOCAL;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_HS_LOCAL;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_HS_LOCAL;
                        break;
                    }

            else   
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'remote' or 'local'");
            }

        if (found_id ("ls"))   
            {
            need (K_TO);
            ls_bool = YES;

            if (found_id ("head"))
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_LS_HEAD;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_LS_HEAD;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_LS_HEAD;
                        break;
                    }

            else if (found_id ("crate"))   
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_LS_CRATE;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_LS_CRATE;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_LS_CRATE;
                        break;
                    }

            else   
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'head' or 'crate'");
            }

        if (found_id ("lf"))   
            {
            need (K_TO);
            lf_bool = YES;

            if (found_id ("head"))
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_LF_HEAD;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_LF_HEAD;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_LF_HEAD;
                        break;
                    }

            else if (found_id ("crate"))   
                switch (opcode)
                    {
                    case DPS_HD_CON:
                        options |= DPS_HD_LF_CRATE;
                        break;

                    case DPS_MT_CON:
                        options |= DPS_MT_LF_CRATE;
                        break;

                    case DPS_CL_CON:
                        options |= DPS_D_CAL_LF_CRATE;
                        break;
                    }

            else   
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'head' or 'crate'");
            }

        if (!found (L_EOL))
            {
            if (lf_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'end of line'");

            else if (ls_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'lf' or 'end of line'");

            else if (hs_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ls' or 'lf' or 'end of line'");

            else
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hs', 'ls' or 'lf' or 'end of line'");
            }

        fp  = fill_wd_fp (opcode, options);
        fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
        }   

    else if (found_id ("ripple"))
        {
        need_id ("mux");
        need (K_TO);

        if (found (O_MINUS))
            options = DPS_RPL_NEG;

        else
            options = 0;

        if (found_id ("gnd"))
            options += DPS_RPL_GND;

        else if (found_id ("head"))
            options += DPS_RPL_HEAD;

        else if (found_id ("matrix"))
            options += DPS_RPL_MAT;

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'[-]gnd', '[-]head' or '[-]matrix'");
       
        if (found_id ("with"))
            {
            need_id ("gain");
            need (K_OF);

            el          = fill_int_elist (ST_WORD, options);
            el->next    = get_elist (float_typ);
            fp          = fill_fp (DPS_RIP_WG, el);
            }

        else   
            fp = fill_wd_fp (DPS_RIP, options);

        if (!found (L_EOL))
            {
            if (fp->opcode == DPS_RIP_WG)
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'end of lin'e");

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'with' or 'end of line'");
            }

        fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
        }   

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'to' or 'ripple'");

    return;
    }

/*-h-   VOID dps_dcon_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "disconnect..." test statement and returns it                 :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_dcon_stmts (STMT    *s, LEX_VAL )
    { 
    FP_LIST *chan_set;
    FP_LIST *fp;
    BOOL    hs_bool;
    BOOL    lf_bool;
    BOOL    ls_bool;
    WORD    options;


    hs_bool     = NO;
    ls_bool     = NO;
    lf_bool     = NO;
    options     = 0;
    chan_set    = get_dps_ch_fp (set_word_typ);

    if (found_id ("hs"))
        {
        hs_bool = YES;

        if (found_id ("remote"))
            options |= DPS_D_CAL_HS_REMOTE;

        else if (found (K_LOCAL))
            options |= DPS_D_CAL_HS_LOCAL;

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'remote' or 'local'");
        }

    if (found_id ("ls"))   
        {
        need (K_TO);
        ls_bool = YES;

        if (found_id ("head"))
            options |= DPS_D_CAL_LS_HEAD;

        else if (found_id ("crate"))   
            options |= DPS_D_CAL_LS_CRATE;

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'head' or 'crate'");
        }

    if (found_id ("lf"))   
        {
        need (K_TO);
        lf_bool = YES;

        if (found_id ("head"))
            options |= DPS_D_CAL_LS_HEAD;

        else if (found_id ("crate"))   
            options |= DPS_D_CAL_LS_CRATE;

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'head' or 'crate'");
        }

        if (!found (L_EOL))
            {
            if (lf_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'end of lin'e");

            else if (ls_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'lf' or 'end of line'");

            else if (hs_bool)
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'ls' or 'lf' or 'end of line'");

            else
               p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'hs', 'ls' or 'lf' or 'end of line'");
            }

    fp = fill_wd_fp (DPS_DISCON, options);
    fill_ap_wrt (s, 4, fp_dev, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID dps_clr_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "clear ..." test statement and returns it                     :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_clr_stmts (STMT    *s)
    { 


    need_id ("event"); 
    need_id ("ram");

    fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_CLR_EVENTS, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID dps_gate_stmts (s, g_state) .......................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "gate..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_gate_stmts (STMT    *s, WORD    g_state)
    { 
    E_LIST  *el;
    FP_LIST *fp_chan;

        
    if (found_id("on"))
        {
        need_id("chan");
        fp_chan = tsc_parse_ch_expr (chid_typ, dps_set_size, DPS_SSET, DPS_CSET, 
                                    DPS_C_CLIST, DPS_CLIST);
        el = fill_int_elist (ST_WORD, g_state);
        fill_ap_wrt (s, 4, fp_dev, fp_chan, fill_fp (DPS_GATE, el), fp_end);
        }
    else
        {
        el = fill_int_elist (ST_WORD, g_state + 0x10);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_GATE, el), fp_end);
        }

    return;
    }

/*-h-   VOID dps_read_stmts (s, t) .............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "read dps ..." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_read_stmts (STMT    *s, LEX_VAL )
    { 
    FP_LIST *chan_set;
    WORD    code, cmd, opt;
    E_LIST  *el = (E_LIST  *)NULL;
    LVAL    lval;
    LVAL    lval2;
    STMT    *s_list;

    code = rd_addr (DPS_RD_LADR, DPS_RD_WADR, DPS_RD_FADR, s);

    if (code == NO)
        {
        if (found_id ("compare"))   
            {
            need_id ("results"); 
            need_id ("from"); 
            need (K_LOCAL);

            el      = get_elist (word_typ);
            need_id ("into");
 
            code    = DPS_M_LMT;
            get_lval (&set_typ, &lval2, DEFAULT_TC);

            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SET, 4, &lval2);

            el->next = fill_int_elist (ST_WORD, code);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_RD_LCL, el), fp_end);   
            }

        else if (found_id ("results"))   
            {
            need_id ("from"); 
            need (K_LOCAL);

            el      = get_elist (word_typ);
            need_id ("into"); 

            code    = DPS_M_INTO;
            get_lval (&flt_array_typ, &lval, SCALAR); 

            s_list  = (s->cont = new_stmt());
            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);

            if (found_id ("compare"))   
                {
                need_id ("into");
                code += DPS_M_LMT;
                get_lval (&set_typ, &lval2, DEFAULT_TC);
                s_list->cont = new_stmt();
                fill_ap_rd (s_list->cont, RD_SET, 4, &lval2);
                }

            el->next = fill_int_elist (ST_WORD, code);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (DPS_RD_LCL, el), fp_end);   
            }

        else if (found_id ("stat"))
            {
            chan_set = get_dps_ch_fp (set_word_typ);
            fill_ap_wrt (s, 3, fp_dev, chan_set, fill_fp (AP_CH_STAT, (E_LIST *)NULL),
                            fp_end);
            }

        else if (found_id("ltx_internal_use_only"))
            {
            if (found_id("dp_dac"))
                {
                if (found_id("offset"))
                    opt = 0;
                else if (found_id("reference"))
                    opt = 1;
                el = tsc_fill_int_el (ST_WORD, opt);
                cmd = DPS_RD_DP_DAC;
                }
            else if (found_id("g256"))
                {
                need_id ("gain");
                cmd = DPS_RD_G256;
                }
            else
                {
                if (found_id("bit"))
                    {
                    need_id ("error");
                    need_id ("cals");
                    cmd = DPS_RD_BIT_ERR;
                    }
                else
                    p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
        
                }
            /*fp_send = tsc_build_fp (cmd, el);*/
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fill_fp (cmd, el), fp_end);
            need_id ("into");
            if (cmd != DPS_RD_BIT_ERR)
                {
                get_lval (&flt_word_typ, &lval, DEFAULT_TC);
                tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lval);
                }
            else
                {
                get_lval (&int_flt_array_typ, &lval, SCALAR + ANY_ARRAY);/*DEFAULT_TC);*/
                tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lval);
                }
            }
                
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'compare', 'results', or 'stat'");
        }

    return;
    }


void dps_write_stmts (STMT    *s)
    {
    FP_LIST *fp_write = (FP_LIST *)NULL;
    E_LIST  *el       = (E_LIST  *)NULL;
    E_LIST  *ell       = (E_LIST  *)NULL;
    E_LIST  *el_arr   = (E_LIST  *)NULL;
    WORD    opt, cmd, chk = YES;
    
    if (!found_id("ltx_internal_use_only"))
        p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
    else if (found_id("dp_dac"))
        {
        if (found_id("offset"))
            opt = 0;
        else if (found_id("reference"))
            opt = 1;
        need_id ("with");
        el = tsc_fill_int_el (ST_WORD, opt);
        tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
        fp_write  = tsc_build_fp (DPS_WRT_DP_DAC, el);
        }
    
    else if (found_id("g256"))
        {
        need_id ("gain");
        need_id ("with");
        el = tsc_get_el (float_typ, DEFAULT_TC);
        fp_write  = tsc_build_fp (DPS_WRT_G256, el);
        }
    else
        {
        if (found_id("bit"))
            {
            need_id ("error");
            need_id ("cals");
            cmd = DPS_WRT_BIT_ERR;
            }
        else
            p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));

        need_id ("with");
        el_arr = tsc_fill_expr_el(get_expr (int_flt_array_typ, SCALAR + ANY_ARRAY));/*DEFAULT_TC));*/
        el_arr->flags = VD_DATA;
        tsc_fill_and_append_int_el (&el, ST_LWORD, num_elements (el_arr->expr->typ.dim));
        tsc_append_el (&el, el_arr);
        fp_write = tsc_build_fp (cmd, el);        
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_write, fp_end);   
    }


/*-h-   VOID dps_meas_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "measure..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID dps_meas_stmts (STMT    *s)
    { 
    WORD    assume_sngl;
    E_LIST  *avg_el = (E_LIST  *)NULL;
    FP_LIST *chan_set = (FP_LIST  *)NULL;
    E_LIST  *el     = (E_LIST  *)NULL;
    E_LIST  *elll   = (E_LIST  *)NULL;
    E_LIST  *elst   = (E_LIST  *)NULL;
    FP_LIST *evt_fp = (FP_LIST  *)NULL;
    WORD    fct_code;
    BOOL    have_list;
    LVAL    lval;
    LVAL    lval2;
    WORD    mode, special = NO;
    WORD    need_rdap;
    STMT    *s_list;


    need_rdap   = NO;
    mode        = 0;
    assume_sngl = NO;
    evt_fp      = 0;

    if (found_id ("raw"))
        {
        need_id ("average");
        avg_el = get_elist (word_typ);
        need_id ("into");
        get_lval (&integer_typ, &lval, DEFAULT_TC);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fill_fp (DPS_MS_AVG_RAW, avg_el),fp_end);
        /*fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (DPS_MS_AVG_RAW, avg_el), fp_end);*/
        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
        }
    
    else
        {
        chan_set    = get_dps_ch_fp (set_list_word_typ);
        have_list   = NO;

        if ((chan_set->opcode == DPS_CLIST)   || 
            (chan_set->opcode == DPS_C_CLIST) ||
            (chan_set->opcode == DPS_D_CLIST)       )
            {
            have_list = YES;
            }
        
        if (found_id ("filtered"))
            {
            special = YES;
            fct_code = DPS_MK_HP_MS;
            if (have_list)
                p_error (GENERIC, "channel list not allowed with the filtered option");
        
            }
        
        if (found_id ("diff"))
            mode |= DPS_M_DIFF;
        
        if (found_id ("average"))
            {
            avg_el  = get_elist (word_typ);
            mode   |= DPS_M_AVERAGE;
            }
        
        if (found_id ("into"))   
            {
            mode |= DPS_M_INTO;
            if (found (K_LOCAL))
                {
                mode   |= DPS_M_LCL;
                elll    = get_elist (word_typ);
                s_list  = s;
                }
        
            else
                {
                need_rdap   = YES;
                get_lval (&int_flt_array_typ, &lval, SCALAR + MULTIHACK); 
                s_list      = (s->cont = new_stmt());
                }
            }
        
        else 
            s_list = s;
        
        if (found_id ("save"))
            {
            need_id ("as");
            need (K_NULL);
            mode |= DPS_M_NULL;
            }
        
        if (found_id ("compare"))   /* Compare to limits clause */
            {
            if (mode & DPS_M_AVERAGE)
                p_error_2str (BAD_OPTION, "compare to limits", 
                                "measure average dps"); 
        
            mode |= DPS_M_LMT;
            need (K_TO);
            need_id ("limits");
        
            if (mode & DPS_M_LCL)
                {
                if (found_id ("into"))
                    {
                    mode |= DPS_M_LCL_LMT;
                    get_lval (&set_unsgn_typ, &lval2, DEFAULT_TC);
                    s_list->cont = new_stmt();
        
                    if (lval2.typ.base_typ == ST_SET)
                        fill_ap_rd (s_list->cont, RD_SET, 4, &lval2);
        
                    else
                        {
                        assume_sngl = YES;
                        fill_ap_rd (s_list->cont, RD_SINGLE_VAL, 4, &lval2);
                        }
                    }
                }
        
            else 
                {
                need_id ("into");
                if (found (K_LOCAL))
                    {
                    mode   |= DPS_M_LCL;
                    elll    = get_elist (word_typ);
                    }
        
                else   
                    {
                    get_lval (&set_unsgn_typ, &lval2, DEFAULT_TC);
                    s_list->cont = new_stmt();
        
                    if (lval2.typ.base_typ == ST_SET)
                        fill_ap_rd (s_list->cont, RD_SET, 4, &lval2);
        
                    else
                        {
                        assume_sngl = YES;
                        fill_ap_rd (s_list->cont, RD_SINGLE_VAL, 4, &lval2);
                        }
                    }
                }
            }

        elst = (el = fill_int_elist (ST_WORD, mode));

        if (special)
            {
            if (mode & (DPS_M_DIFF | DPS_M_LCL | DPS_M_NULL | DPS_M_LMT | DPS_M_EVENT))
                p_error (GENERIC, "option(s) not allowed with the filtered option");
            }
        
        if ((mode & DPS_M_LCL) && (need_rdap == NO))
            {
            el = el->next = elll; /* append the local var number */

            if (mode & DPS_M_AVERAGE)
                el = (el->next = avg_el);

            if (found (K_AT))
                {
                mode |= DPS_M_EVENT;
                need_id ("event");

                if (mode & DPS_M_AVERAGE)
                    evt_fp = fill_fp (DPS_XEQ_ON_EVENT, get_elist (word_typ));

                else
                    el = (el->next = get_elist (word_typ));
                }

            fct_code = dps_meas_fcts[((mode & DPS_M_OPCODE_MASK) >> 5)];
            /* fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set, 
             *                 fill_fp (fct_code, elst), fp_end);
             */
            }

        else if (have_list)
            {
            if (special)
                p_error_2str (BAD_OPTION, "channel list not allowed with this option"," ");

            if (assume_sngl)
                p_error_2str (BAD_OPTION, "limits into unsigned", 
                                "multi channel dps"); 

            if (mode & DPS_M_AVERAGE)
                p_error_2str (BAD_OPTION, "average measurements", 
                                "list of channels dps"); 
    
            if (mode & DPS_M_INTO)
                fill_ap_rd (s->cont, RD_SPARSE_ARRAY, 4, &lval);

            else if (found (K_AT))
                {
                need_id ("event");
                evt_fp = fill_fp (DPS_XEQ_ON_EVENT, get_elist (word_typ));
                }

            fct_code = DPS_MK_LST_MS;
            /* fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set, 
             *                 fill_fp (DPS_MK_LST_MS, elst), fp_end);
             */
            }

        else
            {
            if (chan_set->elist->expr->typ.base_typ == ST_SET)
                {
                if (assume_sngl)
                    p_error_2str (BAD_OPTION, "limits into unsigned", 
                                    "multi channel dps"); 
    
                if (mode & DPS_M_INTO)
                    {
                    fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);

                    if (mode & DPS_M_AVERAGE)
                        el->next = avg_el;
                    }
                else
                    {
                    if (mode & DPS_M_AVERAGE)
                        el->next = avg_el;

                    if (found (K_AT))
                        {
                        mode   |= DPS_M_EVENT;
                        need_id ("event");
                        evt_fp  = fill_fp (DPS_XEQ_ON_EVENT, get_elist (word_typ));
                        }
                    }

                if (!special)
                    fct_code = dps_meas_fcts[((mode & DPS_M_OPCODE_MASK) >> 5)];
                /* fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set,
                 *                 fill_fp (fct_code, elst), fp_end);
                 */
                }

            else if (chan_set->elist->expr->typ.base_typ == ST_WORD)
                {
                mode |= DPS_SNGL_CHAN;
                if (mode & DPS_M_INTO)
                    {
                    fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);

                    if (mode & DPS_M_AVERAGE)
                        el->next = avg_el;
                    }
                else
                    {
                    if (mode & DPS_M_AVERAGE)
                        el->next = avg_el;

                    if (found (K_AT))
                        {
                        mode   |= DPS_M_EVENT;
                        need_id ("event");
                        evt_fp  = fill_fp (DPS_XEQ_ON_EVENT, get_elist (word_typ));
                        }
                    }

                if (!special)
                    fct_code = dps_meas_fcts[((mode & DPS_M_OPCODE_MASK) >> 5)];
                /* fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set, 
                 *               fill_fp (fct_code, elst), fp_end);
                 */
                }     

            else if (chan_set->elist->expr->typ.base_typ == ST_LIST)
                {
                if (assume_sngl)
                    p_error_2str (BAD_OPTION, "limits into unsigned", 
                                    "multi channel dps"); 

                if (mode & DPS_M_AVERAGE)
                    p_error_2str (BAD_OPTION, "average measurements", 
                                    "list of channels dps"); 
    
                if (mode & DPS_M_INTO)
                    fill_ap_rd (s->cont, RD_SPARSE_ARRAY, 4, &lval);

                else if (found (K_AT))
                    {
                    mode   |= DPS_M_EVENT;
                    need_id ("event");
                    evt_fp  = fill_fp (DPS_XEQ_ON_EVENT, get_elist (word_typ));
                    }
                fct_code = DPS_MK_LST_MS;
                /* fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set, 
                 *               fill_fp (DPS_MK_LST_MS, elst), fp_end);
                 */
                }
            }

        fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, chan_set, 
                            fill_fp (fct_code, elst), fp_end);
        }

    return;
    }
