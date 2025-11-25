/*
 * ap_stmts.c - Parser for LTX2 Analog Pin test statements. 
 *  
 *      Copyright 1988-1997, LTX Corporation, Westwood, MA  
 *
 */

/*
 *  REVISION HISTORY: 
 *
 *  97/03/14    rice    SPR #9159 - add functionality for 
 *			"set ap fi <farray>...".
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 * 26-Apr-94	bsa	Fixed improper usage of NULL to eliminate warnings
 *			from this module from the Sun gnu compiler.
 * 03/01/94	alski	Changed new_lcalloc to calloc.
 *  94/12/28    rtp     added MISSING_TOK to set ap ... read ap ...
 *                      added MISSING_TOK to set ap digital to/pattern
 *                      SPR 6191 added MISSING_TOK to load ap digital
 *                      SPR 6190 DO NOT allow load ap digital
 * 11/01/93	bkd/pk	SPR #4323 - fix processing of 
 *			'set ap to fv <farray> on chan <variable list_expr>' 
 *			syntax generation
 * 30-Sep-92	Wendy	spr700  Changed ap_set_stmts() to accept 
 *			"set ap pattern to <lword/word> on chan <list>
 * 15-Jul-92	tga     Changed ap_set_stmts() to accept 
 *			"set ap to fv <farray>".
 * 16-Apr-92	tga	Changed "load ap state n on chan <chan> at event m" 
 *			action packet from AP_EVENT_WT to AP_XEQ_ON_EVENT. 
 *			Modified ap_meas_stmts so that the "at event" 
 *			option cannot happen with "measure into <farray>".
 * 04-Dec-91	JHP	Fixed ap_dcon_stmts to correctly check for extra 
 *			options at the end of the line (def_opt.found should 
 *			always be YES, was NO)
 * 04-Nov-91   judd	ANSI Task Force
 * 18-Sep-91   DS,FLB	Modified ap_meas_stmts and ap_read_stmts to allow 
 *			answers to be placed in an array.
 * 10-Oct-91	tga	For "set ap cbits... on chan <wexpr>" - changed 
 *			chan_set = *fill_fp(AP_CSET,ell) to 
 *				    fill_fp(AP_SSET,ell).
 * 01-May-91	yur	Commented out code in ap_set_stmts() in order to 
 *			eliminate possibility of passing arrays in 
 *			SET AP TO FV ... and substituted this piece of code 
 *			with another piece which, like in SET AP TO FI ..., 
 *			supports only single values.
 * 11-Apr-91	tga	Changed parsing of ap_set_stmts to accept lists
 *			after "set ap to fv x on chan" --> 
 *			get_elist(chid_type) is done to get the elist
 *			type; if statements handle ST_SET,ST_LIST,ST_WORD.
 * 01-Oct-90	yur	Added parsing of "measure ap ha ..."
 * 29-Nov-89	ALEX	Introduced "ap_prep_stmts ()".
 * 14-Mar-89	DAW	Fixed bug with connect statements passing null options.
 * 01-Mar-89	DAW	Changed TSC_OPT_ERR to TSC_OPT .
 * 09-Feb-89	DAW	Fixed bug with cbits channel sets being missing.
 * 03-Jan-89	DAW	Added explicit relay control syntax.
 * 16-Nov-88	DAW	Changed ap_bank to fp_bank.
 * 01-Nov-88	DAW	Added synchromaster matrix and output syntax.
 * 24-Aug-88	DAW	Cleaned up code with /user/dave/com/c_filter.
 * 15-Aug-88	DAW	Cleaned up code in ap_set_stmts & fixed 'set ap 
 *			debug flag ...' statement.
 * 29-Jul-88	DAW	Fixed error checking bug in ap_set_stmts ().
 *			Fixed error checking bug and parsing disorganization
 *			in ap_conn_stmts ().
 *			Fixed error message in ap_dcon_stmts ().
 * 26-Jul-88	DAW	Deleted 'dev' argument from all statement routines.
 * 25-Jul-88	DAW	Deleted 'dev' argument from ap_mask_stmts (), 
 *			ap_unmask_stmts (), ap_upgrd_stmts () and
 *			ap_dngrd_stmts ().
 * 13-Jul-88	DAW	Changed all calls of fill_ap_rd () and rd_addr ()
 *			because the device number is no longer a 
 *			parameter to be passed to these routines.
 * 12-Jul-88	DAW	Changed ap_read_stmts (dev, s) to ap_read_stmts (s).
 *			Fixed ap_read_stmts to check for bad options.
 * 24-Jun-88	DAW	Added Header.
 *			Cleaned up code and routine headers.
 *			Changed ap_set_stmts (dev, s) to ap_set_stmts (s).
#include <util/ltx_trans_path.h>
 *			Changed #include <ltx_std.h> to "include/ltx_std.h".
 */ 

#include <stdio.h>
#include <stdlib.h>
#include "include/ap_stmts.h"
#include "include/ap_subs.h"
#include "include/cedsubs.h"
#include "include/t_stmts_util.h"
#include "include/ltx2.h"
#include "include/heap.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/globals.h"
#include "include/tc_opcodes.h"
#include "include/ap_fcttab.h"
#include "include/ap_ap_const.h"
#include "include/ipcm.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/tsc_subs.h"
#include "include/expr.h"


/* fct */
/***************************************************************************/


/* extern     E_TERM    *get_expr (TDEF typ, WORD flags); */

/****************************************************************************/
/* #define   GLBL_EOAP    1 */

/* -p-  Function packet opcode arrays */

PRIVATE WORD    ap_set_ms_fcts[] = {AP_MS_V,         AP_MS_V_LM, 
                                    AP_MS_V_MX,      AP_MS_V_MX_LM,
                                    TM_BAD_OPCODE,   TM_BAD_OPCODE,
                                    TM_BAD_OPCODE,   TM_BAD_OPCODE,
                                    AP_MS_I,         AP_MS_I_LM, 
                                    AP_MS_I_MX,      AP_MS_I_MX_LM,
                                    AP_MS_LI,        AP_MS_LI_LM, 
                                    AP_MS_LI_MX,     AP_MS_LI_MX_LM,
                                    AP_MC_V,         AP_MC_V_LM, 
                                    AP_MC_V_MX,      AP_MC_V_MX_LM,
                                    TM_BAD_OPCODE,   TM_BAD_OPCODE,
                                    TM_BAD_OPCODE,   TM_BAD_OPCODE,
                                    AP_MC_I,         AP_MC_I_LM, 
                                    AP_MC_I_MX,      AP_MC_I_MX_LM,
                                    AP_MC_LI,        AP_MC_LI_LM, 
                                    AP_MC_LI_MX,     AP_MC_LI_MX_LM,
                                 };

PRIVATE WORD    ap_meas_fcts[] = {AP_MM_VBL_SNG,        AP_MS_VBL_SNG,
                                  AP_MM_LCL_SNG,        AP_MS_LCL_SNG,
                                  AP_MM_VBL_AVG,        AP_MS_VBL_AVG,   
                                  AP_MM_LCL_AVG,        AP_MS_LCL_AVG,   
                                  AP_MM_VBL_SNG_LI,     AP_MS_VBL_SNG_LI,
                                  AP_MM_LCL_SNG_LI,     AP_MS_LCL_SNG_LI,
                                  AP_MM_VBL_AVG_LI,     AP_MS_VBL_AVG_LI,
                                  AP_MM_LCL_AVG_LI,     AP_MS_LCL_AVG_LI,
                                  AP_E_MM_VBL_SNG,      AP_E_MS_VBL_SNG,
                                  AP_E_MM_LCL_SNG,      AP_E_MS_LCL_SNG,
                                  AP_E_MM_VBL_AVG,      AP_E_MS_VBL_AVG,   
                                  AP_E_MM_LCL_AVG,      AP_E_MS_LCL_AVG,   
                                  AP_E_MM_VBL_SNG_LI,   AP_E_MS_VBL_SNG_LI,
                                  AP_E_MM_LCL_SNG_LI,   AP_E_MS_LCL_SNG_LI,
                                  AP_E_MM_VBL_AVG_LI,   AP_E_MS_VBL_AVG_LI,
                                  AP_E_MM_LCL_AVG_LI,   AP_E_MS_LCL_AVG_LI
                                 };



/*-h-   VOID ap_prep_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *  SYNTAX:
 *  1.  "prepare ap for fast [floating point] measure on chan <word_set_type>
 *                  [at event <wexpr>]"
 *
 */
VOID ap_prep_stmts (STMT    *s)
    { 
    E_LIST  *el_prep;
    E_LIST  *el_temp;
    FP_LIST *fp_chan;
    FP_LIST *fp_prep;

    el_prep = el_temp = (E_LIST *)NULL;
    fp_prep = fp_chan = (FP_LIST *)NULL;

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
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'floating', or 'measure'");

    need (K_MEASURE);
    need_id ("on");
    need_id ("chan");

    fp_chan = tsc_parse_ch_expr (set_word_typ, ap_set_size, AP_SSET, AP_CSET, 
                                                        AP_C_CLIST, AP_CLIST);

    if (found (K_AT))
        {
        need_id ("event");
        el_prep = tsc_get_el (word_typ, DEFAULT_TC);
        }
    else if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'at', or 'end of line'");

    tsc_append_el (&el_prep, el_temp);

    switch (fp_chan->elist->expr->typ.base_typ) 
        {
        case ST_WORD:
            tsc_build_and_append_fp (&fp_prep, AP_PR_FAST_S, el_prep);
            break;

        case ST_SET:
            tsc_build_and_append_fp (&fp_prep, AP_PR_FAST_M, el_prep);
            break;
        }

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_prep, fp_end);
    }


/*-h-   VOID ap_set_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "set ap ..." test statement and returns it
 *
 *
 */
VOID ap_set_stmts ( STMT    *s)
    { 
    TSC_OPT     at_opt;
    FP_LIST     *chan_set;
    FP_LIST     *f_array_vlist = NULL;
    TSC_OPT     def_opt;
    E_LIST      *el;
    E_LIST      *el_set;
    E_LIST      *ell;
    E_LIST      *elll;
    E_LIST      *ellll;
    WORD        f_type;
    FP_LIST     *fp;
    FP_LIST     *fp_event;
    FP_LIST     *fp_output;
    FP_LIST     *fp_set;
    FP_LIST     *frc; 
    BOOL        limits;
    BOOL        low;
    FP_LIST     *ms; 
    BOOL        mx;
    BOOL        need_list;
    COUNT       opcode;
    WORD        options;
    TSC_OPT     out_opt;
    BOOL        volts;


    f_type          = 0;
    fp_event        = (FP_LIST *)NULL;
    fp_set          = (FP_LIST *)NULL;
    options         = 0;
    at_opt.found    = NO;
    out_opt.found   = NO;
    def_opt.found   = YES;

    /*
     *  SET AP:     bank to <wexpr> ;
     */

    if (found_id ("bank"))   
        {
        need (K_TO);

        fp_bank = 0;
        el_set  = get_elist (word_typ);
        fp_set  = fill_fp (AP_BANK_SEL, el_set);

        fill_ap_wrt (s, 3, fp_dev, fp_set, fp_end);
        }

    /*
     *  SET AP:     output to ... ;
     */
    
    else if (found_id ("output"))
        {
        need (K_TO);

        fp_set      = ap_parse_output_mode ();
        fp_event    = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &def_opt);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_set, fp_end);
        }

    /*
     *  SET AP:     matrix l1/l2/l1s/l1f/l2s/l2f on/to chan <ch_expr> ... ;
     */
    
    else if (found_id ("matrix"))
        {
        fp_set = ap_parse_matrix_options (AP_SET_MATRIX);

        if (found_id ("output"))
            { 
            need (K_TO);

            fp_output       = ap_parse_output_mode ();
            out_opt.found   = YES;

            tsc_append_fp (&fp_set, fp_output);
            } 

        fp_event = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (out_opt.err_txt, "%s", "'at', or 'end of line'");
        sprintf (def_opt.err_txt, "%s", "'output', 'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &out_opt, &def_opt);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_set, fp_end);
        }

    /*
     *  SET AP:     to ... ;
     */

    else if (found (K_TO)) 
        {
        need_list   = NO;
        frc         = (FP_LIST *)NULL;
        ms          = (FP_LIST *)NULL;

        /*
         *  SET AP TO:  fv <f_array>/<fexpr> [max <fexpr>] ... ;
         */

       if (found_id ("fv"))
            {  
            el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
            el->expr    = get_expr (flt_array_typ, SCALAR + ANY_ARRAY); 

            if (el->expr->typ.dim)
                {
                need_list       = YES;
                ellll           = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                ellll->expr     = fill_int_expr (ST_LWORD, 
                                             num_elements (el->expr->typ.dim)); 
                ellll->next     = el;                              
                el->flags       = VD_DATA; /* el is a float array */
                frc             = fill_fp (AP_FV_A, ellll);    
                }

            else if (found_id ("max")) 
                { 
                f_type      = AP_S_FV_MX;
                el->next    = get_elist (float_typ);
                frc         = fill_fp (AP_FV_MX, el);
                } 
            else 
                {
                f_type      = AP_S_FV_MX;
                frc         = fill_fp (AP_FV, el);
                }
            }

  
        /*
         *  SET AP TO:  fi <fexpr> [max <fexpr>] ... ;
         */

        else if (found_id ("fi"))
            {  
            el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
            el->expr    = get_expr (flt_array_typ, SCALAR + ANY_ARRAY); 

            if (el->expr->typ.dim)
                {
                need_list       = YES;
                ellll           = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                ellll->expr     = fill_int_expr (ST_LWORD, 
                                             num_elements (el->expr->typ.dim)); 
                ellll->next     = el;                              
                el->flags       = VD_DATA; /* el is a float array */
                frc             = fill_fp (AP_FI_A, ellll);    
                }

            else if (found_id ("max")) 
                { 
                f_type      = AP_S_FI_MX;
                el->next    = get_elist (float_typ);
                frc         = fill_fp (AP_FI_MX, el);
                } 
            else 
                {
                f_type      = AP_S_FI_MX;
                frc         = fill_fp (AP_FI, el);
                }
            }

        if (found (K_MEASURE))
            { 
            low     = NO;
            mx      = NO;
            limits  = NO;
            volts   = NO;
            el      = (E_LIST *)NULL;

            if (found_id ("low")) 
                {
                options    |= AP_SM_LOW_I;
                options    |= AP_SM_I;
                low         = YES;
                need_id ("i");

                if (f_type == (WORD)AP_S_FI_MX)
                    options |= AP_FM_MATCH;
                }

            else if (found_id ("i"))   
                {
                options |= AP_SM_I;

                if (f_type == (WORD)AP_S_FI_MX)
                    options |= AP_FM_MATCH;
                }   

            else if (found_id ("v"))
                {
                if (f_type == (WORD)AP_S_FV_MX)
                    options |= AP_FM_MATCH;
                }

            else   
                p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), "'i' or 'v'");

            if (found_id ("max")) 
                {
                options    |= AP_SM_MX;
                el          = get_elist (float_typ); 
                mx          = YES; 
                } 

            if (found_id ("limits")) 
                { 
                options |= AP_SM_LIM;
                need_id ("max");

                if (options & AP_SM_MX) 
                    ell = el->next = get_elist (float_typ);

                else 
                    ell =  el = get_elist (float_typ); 

                need_id ("min");                        
                ell->next   = get_elist (float_typ);                    
                limits      = YES;                                    
                }
 
            opcode  = ap_set_ms_fcts[(options & AP_SET_OP_MASK)];
            ms      = fill_fp (opcode, el);
            }

        if (!ms && !frc) 
            p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'fv', 'fi' or 'measure'");

        need_id ("on"); 

        if (found (K_LIST))
            {
            ell         = get_elist (word_typ);
            chan_set    = fill_fp (AP_D_CLIST, ell);
            }

        else
            {
            need_id ("chan"); 

            elll = get_elist(chid_typ);

            if (elll->expr->typ.base_typ == ST_SET)
                {
                elll->size    = ap_set_size;
                chan_set = fill_fp (AP_CSET,elll);
                }

            else if (elll->expr->typ.base_typ == ST_LIST)
                {
                if (elll->expr->e_type == X_LISTCON)
                    {
                    chan_set = fill_fp (AP_C_CLIST, elll);
                    }
                else
                    { 
                    elll->flags = VD_DATA;
                    chan_set    = fill_fp (AP_CLIST, elll);
                    if (need_list)
                        {
                        f_array_vlist = fill_fp(AP_F_ARRAY_VLIST, (E_LIST *)NULL);
                        }
                    } 
                }

            else if (elll->expr->typ.base_typ == ST_WORD)
                {
                chan_set = fill_fp (AP_SSET, elll); 
                }
            }

        if (found (K_AT))
            {
            need_id ("event");

            el      = get_elist (word_typ);
            fp_end  = fill_fp (AP_EVENT_WT, el);
            }
                                      
        if ( f_array_vlist != NULL)
            {
            fill_ap_wrt (s, 7, fp_dev, fp_bank, f_array_vlist, chan_set, frc,
                ms, fp_end);
            }
        else
            {
            fill_ap_wrt (s, 6, fp_dev, fp_bank, chan_set, frc, ms, fp_end);
            }
        }

    else if (found_id ("vlo"))   
        {
        need (K_TO);

        el  = get_elist (float_typ);
        fp  = fill_fp (AP_VLO, el);

        need_id ("on"); 
        need_id ("chan"); 
        chan_set = get_ap_ch_fp (chid_typ);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 6, fp_dev, fp_bank, fp_event, chan_set, fp, fp_end);
        }

    else if (found_id ("vhi"))   
        {
        need (K_TO);

        el  = get_elist (float_typ);
        fp  = fill_fp (AP_VHI, el);

        need_id ("on"); 
        need_id ("chan"); 
        chan_set = get_ap_ch_fp (chid_typ);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 6, fp_dev, fp_bank, fp_event, chan_set, fp, fp_end);
        }

    else if (found_id ("clamps"))   
        {
        need (K_TO);
        need_id ("vmax");
        ell = el = get_elist (float_typ);

        need_id ("vmin");
        ell = (ell->next = get_elist (float_typ));

        need_id ("imax");
        ell         = (ell->next = get_elist (float_typ));
        ell->next   = 0;
        fp          = fill_fp (AP_CLAMPS, el);

        need_id ("on"); 
        need_id ("chan"); 
        chan_set = get_ap_ch_fp (chid_typ);

        if (found (K_AT))
            {
            need_id ("event");

            el      = get_elist (word_typ);
            fp_end  = fill_fp (AP_EVENT_WT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
        }

    else if (found (K_PATTERN))   
        {
        need (K_TO);
        el = get_elist (lng_st_typ);

        if (el->expr->typ.base_typ & ST_LONG)
            {
            need_id ("on"); 
            need_id ("chan"); 

            ell = get_elist (chid_typ);

            if (ell->expr->typ.base_typ == ST_SET)
                {
                fp          = fill_fp (AP_VIPTN_SET, el);
                ell->size = ap_set_size;
                chan_set    = fill_fp (AP_CSET, ell);
                }
            else if (ell->expr->typ.base_typ == ST_LIST)
                {
                fp = fill_fp (AP_VIPTN_LST, el);

                if (ell->expr->e_type != X_LISTCON)
                    {
                    ell->flags  = VD_DATA;
                    chan_set    = fill_fp (AP_CLIST, ell);
                    }

                else
                    chan_set = fill_fp (AP_C_CLIST, ell);
                }
            }

        else
            {
            el->size = ap_set_size;
            need_id ("on");
 
            if (found (K_LIST))
                {
                fp          = fill_fp (AP_VPTN_LST, el);
                ell         = get_elist (word_typ);
                chan_set    = fill_fp (AP_D_CLIST, ell);
                }

            else
                {
                need_id ("chan"); 
                ell = get_elist (chid_typ);

                if (ell->expr->typ.base_typ == ST_SET)
                    {
                    ell->size   = ap_set_size;
                    fp          = fill_fp (AP_VPTN_SET, el);
                    chan_set    = fill_fp (AP_CSET, ell);
                    }

                else if (ell->expr->typ.base_typ == ST_LIST)
                    {
                    fp = fill_fp (AP_VPTN_LST, el);

                    if (ell->expr->e_type != X_LISTCON)
                        {
                        ell->flags  = VD_DATA;
                        chan_set    = fill_fp (AP_CLIST, ell);
                        }

                    else
                        chan_set = fill_fp (AP_C_CLIST, ell);
                    }

                else
                    {
                    fp          = fill_fp (AP_VPTN_SET, el);
                    chan_set    = fill_fp (AP_SSET, ell);
                    }
                }
            } 

        if (found (K_AT))
            {
            need_id ("event");

            el      = get_elist (word_typ);
            fp_end  = fill_fp (AP_EVENT_WT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
        }

    else if (found_id ("cbits"))   
        {
        need (K_TO);
        el          = get_elist (set_typ);
        el->size    = ap_set_size;
        need_id ("on"); 

        if (found (K_LIST))
            {
            fp          = fill_fp (AP_CPTN_LST, el);
            ell         = get_elist (word_typ);
            chan_set    = fill_fp (AP_D_CLIST, ell);
            }

        else
            {
            need_id ("chan"); 
            ell = get_elist (chid_typ);

            if (ell->expr->typ.base_typ == ST_SET)
                {
                ell->size   = ap_set_size;
                fp          = fill_fp (AP_CPTN_SET, el);
                chan_set    = fill_fp (AP_CSET, ell);
                }

            else if (ell->expr->typ.base_typ == ST_LIST)
                {
                fp = fill_fp (AP_CPTN_LST, el);

                if (ell->expr->e_type != X_LISTCON)
                    {
                    ell->flags  = VD_DATA;
                    chan_set    = fill_fp (AP_CLIST, ell);
                    }

                else
                    chan_set = fill_fp (AP_C_CLIST, ell);
                }

            else     /* It's gotta be a word */
                {
                fp          = fill_fp (AP_CPTN_SET, el);
                chan_set    = fill_fp (AP_SSET, ell);
                }
            }

        if (found (K_AT))
            {
            need_id ("event");

            el      = get_elist (word_typ);
            fp_end  = fill_fp (AP_EVENT_WT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
        }

    else if (found_id ("l_adr"))   
        {
        fp_event    = 0;
        el          = get_elist (long_typ);

        need (K_TO);

        el->next    = get_elist (long_typ);
        fp          = fill_fp (AP_ST_LADR, el);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, fp_event, fp, fp_end);
        }

    else if (found_id ("w_adr"))   
        {
        fp_event    = 0;
        el          = get_elist (long_typ);

        need (K_TO);

        el->next    = get_elist (word_typ);
        fp          = fill_fp (AP_ST_WADR, el);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, fp_event, fp, fp_end);
        }

    else if (found_id ("f_adr"))   
        {
        fp_event    = 0;
        el          = get_elist (long_typ);

        need (K_TO);

        el->next    = get_elist (float_typ);
        fp          = fill_fp (AP_ST_FADR, el);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, fp_event, fp, fp_end);
        }

    else if (found (K_LIST))   
        {
        el = get_elist (word_typ);
        need (K_TO);
        el->next = (ell = get_elist (list_typ));

        if (ell->expr->e_type != X_LISTCON)
            {
            ell->flags  = VD_DATA;
            fp          = fill_fp (AP_SET_V_LIST, el);
            }

        else
            fp = fill_fp (AP_SET_C_LIST, el);

        fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
        }

    else if (found (K_LOCAL))   
        {
        need_id ("variable");
        need_id ("size");
        need (K_TO);

        el  = get_elist (word_typ);
        fp  = fill_fp (AP_SET_LCL, el);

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
       
        fp  = fill_fp (AP_SET_DEBUG, el);

        if (found (K_AT))
            {
            need_id ("event");

            el          = get_elist (word_typ);
            fp_event    = fill_fp (AP_XEQ_ON_EVENT, el);
            }

        fill_ap_wrt (s, 5, fp_dev, fp_bank, fp_event, fp, fp_end);
        }

    else if (found_id ("digital"))   
        {
        if (found (K_TO))
            {
            need (K_START);
            need_id ("driving");
            need_id ("data");
            need (K_AT);
            need_id ("adr");
            el = get_elist (long_typ);
            
            need (K_CLOCK);
            need (K_AT);
            need_id ("event");

            el->next    = get_elist (word_typ);
            fp          = fill_fp (AP_DD_DPAT, el);

            need_id ("on");
            need_id ("chan");
            chan_set = get_ap_ch_fp (chid_typ);

            fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
            }

        else if (found (K_PATTERN))
            {
            need_id ("size");
            need (K_TO);

            el  = get_elist (long_typ);
            fp  = fill_fp (AP_SET_DPAT, el);

            fill_ap_wrt (s, 4, fp_dev, fp_bank, fp, fp_end);
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'pattern' or 'to'");
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
            "'bank', 'cbits', 'clamps', 'debug', 'digital', 'list', 'local', 'matrix', 'output', 'pattern', 'to', 'vlo', or 'vhi'");

    return;
    }

/*-h-   VOID ap_mask_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "mask..." test statement and returns it
 *
 *
 */
VOID ap_mask_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;


    el = get_ap_alopt ();
    need_id ("on");
    need_id ("chan");

    chan_set    = get_ap_ch_fp (chid_typ);
    fp          = fill_fp (AP_MSK_ALARMS, el);

    fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID ap_unmask_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "unmask..." test statement and returns it
 *
 *
 */
VOID ap_unmask_stmts (STMT *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;


    el = get_ap_alopt ();
    need_id ("on");
    need_id ("chan");

    chan_set    = get_ap_ch_fp (chid_typ);
    fp          = fill_fp (AP_UNMSK_ALARMS, el);

    fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID ap_upgrd_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "upgrade..." test statement and returns it
 *
 *
 */
VOID ap_upgrd_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;


    el = get_ap_alopt ();
    need_id ("on");
    need_id ("chan");

    chan_set    = get_ap_ch_fp (chid_typ);
    fp          = fill_fp (AP_UPGRD_ALARMS, el);

    fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID ap_dngrd_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "downgrade..." test statement and returns it
 *
 *
 */
VOID ap_dngrd_stmts (STMT *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;


    el = get_ap_alopt ();
    need_id ("on");
    need_id ("chan");

    chan_set    = get_ap_ch_fp (chid_typ);
    fp          = fill_fp (AP_DNGRD_ALARMS, el);

    fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID ap_open_stmts (s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "open..." test statement and returns it
 *
 *
 */
VOID ap_open_stmts (STMT    *s)
    {
    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    FP_LIST     *fp_chan;
    FP_LIST     *fp_event;
    FP_LIST     *fp_open;
    FP_LIST     *fp_output;
    TSC_OPT     out_opt;
 
                         
    fp_open         = (FP_LIST *)NULL;
    at_opt.found    = NO;
    out_opt.found   = NO;
    def_opt.found   = YES;

    /*
     *  OPEN AP:    cbits on chan <ch_expr> [at event <wexpr>] ;
     */

    if (found_id ("cbits"))
        {
        fp_chan = tsc_parse_ch_expr (chid_typ, ap_set_size, AP_SSET, AP_CSET, 
                                    AP_C_CLIST, AP_CLIST);
    
        fp_open = fill_fp (AP_CB_OP, (E_LIST *)NULL);

        fp_event = tsc_parse_at_event (AP_EVENT_WT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &out_opt, &def_opt);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_chan, fp_open, 
                                fp_event, fp_end);
        }

    /*
     *  OPEN AP:     matrix l1/l2/l1s/l1f/l2s/l2f on/to chan <ch_expr> ... ;
     */
    
    else if (found_id ("matrix"))
        {
        fp_open = ap_parse_matrix_options (AP_OPEN_MATRIX);

        /*
         *  OPEN AP MATRIX ... :     [output to {guard/remote/local ...}] [] ;
         */

        if (found_id ("output"))
            { 
            need (K_TO);

            fp_output       = ap_parse_output_mode ();
            out_opt.found   = YES;

            tsc_append_fp (&fp_open, fp_output);
            } 

        /*
         *  OPEN AP MATRIX ... []:   ... [at event <wexpr>] ;
         */

        fp_event = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (out_opt.err_txt, "%s", "'at', or 'end of line'");
        sprintf (def_opt.err_txt, "%s", "'output', 'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &out_opt, &def_opt);
    
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_open, 
                                fp_end);
        }

    else 
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), "'cbits', or 'matrix'");

    return;
    }

/*-h-   VOID ap_close_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "close..." test statement and returns it
 *
 *
 */
VOID ap_close_stmts (STMT *s)
    { 

    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    FP_LIST     *fp_chan;
    FP_LIST     *fp_event;
    FP_LIST     *fp_close;
    FP_LIST     *fp_output;
    TSC_OPT     out_opt;


    fp_close        = (FP_LIST *)NULL;
    at_opt.found    = NO;
    out_opt.found   = NO;
    def_opt.found   = YES;

    /*
     *  CLOSE AP:    cbits on chan <ch_expr> [at event <wexpr>] ;
     */

    if (found_id ("cbits"))
        {
        fp_chan     = tsc_parse_ch_expr (chid_typ, ap_set_size, AP_SSET, 
                                            AP_CSET, AP_C_CLIST, AP_CLIST);
        fp_close    = fill_fp (AP_CB_CL, (E_LIST *)NULL);
        fp_event    = tsc_parse_at_event (AP_EVENT_WT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &out_opt, &def_opt);

        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_chan, fp_close, 
                                fp_event, fp_end);
        }

    /*
     *  CLOSE AP:   matrix l1/l2/l1s/l1f/l2s/l2f on/to chan <ch_expr> ... ;
     */
    
    else if (found_id ("matrix"))
        {
        fp_close = ap_parse_matrix_options (AP_CLOSE_MATRIX);

        /*
         *  CLOSE AP MATRIX ... :   [output to {guard/remote/local ...}] [] ;
         */

        if (found_id ("output"))
            { 
            need (K_TO);

            fp_output       = ap_parse_output_mode ();
            out_opt.found   = YES;

            tsc_append_fp (&fp_close, fp_output);
            } 

        /*
         *  CLOSE AP MATRIX ... []: ... [at event <wexpr>] ;
         */

        fp_event = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);

        sprintf (at_opt.err_txt, "%s", "'end of line'");
        sprintf (out_opt.err_txt, "%s", "'at', or 'end of line'");
        sprintf (def_opt.err_txt, "%s", "'output', 'at', or 'end of line'");

        tsc_check_opt_errs (&at_opt, &out_opt, &def_opt);
    
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_close, 
                                fp_end);
        }

    else 
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), "'cbits', or 'matrix'");

    return;
    }

/*-h-   VOID ap_store_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "store..." test statement and returns it
 *
 *
 */
VOID ap_store_stmts (STMT    *s)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp;
    FP_LIST *fp_event;


    fp_event = 0;
    need_id ("state");

    el = get_elist (word_typ);

    need_id ("on"); 
    need_id ("chan");
    chan_set    = get_ap_ch_fp (chid_typ);
    fp          = fill_fp (AP_ST_ST, el);

    if (found (K_AT))
        {
        need_id ("event");
        fp_event = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
        }

    fill_ap_wrt (s, 6, fp_dev, fp_bank, fp_event, chan_set, fp, fp_end);
    return;
    }

/*-h-   VOID ap_send_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "send..." test statement and returns it
 *
 *
 */
VOID ap_send_stmts (STMT *s)
    { 
    E_LIST  *el;


    need_id ("event");
    el = get_elist (word_typ);

    fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_SEND_EVENT, el), fp_end);
    return;
    }

/*-h-   VOID ap_load_stmts (STMT *s, LTX_VAL t)
 *
 *      STMT        *s          - the statement that is parsed
 *      LEX_VAL     t           - token for device id (ap or apn)
 *
 *      Parses a "load ap ..." test statement and returns it
 *
 */
VOID ap_load_stmts (STMT    *s, LEX_VAL )
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    E_LIST  *el_ptn;
    FP_LIST *fp;
    FP_LIST *wmfp[15];
    FP_LIST *fp_event;
    WORD    wmfp_no;


    wmfp_no         = 0;
    wmfp[wmfp_no++] = fp_dev;

    if (found_id ("state"))
        {
        el = get_elist (word_typ);
        need_id ("on"); 
        need_id ("chan");

        chan_set    = get_ap_ch_fp (chid_typ);
        fp          = fill_fp (AP_LD_ST, el);

        if (found (K_AT))
            {
            need_id ("event");
            fp_event = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
            fill_ap_wrt (s, 6, fp_dev, fp_bank, fp_event, chan_set, fp, fp_end);            
            }
         else
            fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
        }

    else if (found_id ("nominal"))  
        {
        need_id ("cal");
        need_id ("factors");
        fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_NOM_CAL, (E_LIST *)NULL), fp_end);
        }

    else if (found_id ("cal"))  
        {
        need_id ("factors");
        fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_LOAD_CAL, (E_LIST *)NULL),
                        fp_end);
        }

    else if ((!fp_bank) &&
             ( s->typ.write_ap.device != TM_ANALOG_PIN )) /*  must be apx NOT ap */
        {
        if (found_id ("digital"))
            {
            need (K_ARRAY);
            el_ptn          = get_elist (unsgn_array_typ);
            el_ptn->flags   = BLK_DATA;

            need (K_AT);
            need_id ("adr");
            el              = get_elist (long_typ);
            wmfp[wmfp_no++] = fill_fp (AP_LOAD_DPAT, el);
            wmfp[wmfp_no++] = fp_end;

            fillad_ap_wrt (s, wmfp_no, wmfp, el_ptn);
            }
        else
            p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'state', 'digital' or '[nominal] cal factors'");
        }

    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'state' or '[nominal] cal factors'");
    return;
    }

/*-h-   VOID ap_conn_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "connect..." test statement and returns it
 *
 *
 */
VOID ap_conn_stmts (STMT    *s)
    { 

    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    FP_LIST     *fp_chan;
    FP_LIST     *fp_conn;
    FP_LIST     *fp_event;
    WORD        relays;


    fp_chan         = (FP_LIST *)NULL;
    at_opt.found    = NO;
    def_opt.found   = YES;

    sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");
    sprintf (at_opt.err_txt, "%s", "'end of line'");
                   
    /*
     *  CONNECT AP:     dz to head/crate [at event <wexpr>] ;
     */

    if (found_id ("dz"))
        {
        need (K_TO);

        if (found_id ("head"))
            fp_conn = fill_fp (AP_DZ_HEAD, (E_LIST *)NULL);

        else if (found_id ("crate"))   
            fp_conn = fill_fp (AP_DZ_CRATE, (E_LIST *)NULL);

        else 
            p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'head' or 'crate'");
        }

    /*
     *  CONNECT AP:     cal [, cal_10m] on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("cal")) 
        {
        if (found (O_COMMA))
            {
            need_id ("cal_10m");
            relays = AP_CAL | AP_CAL_10M;
            }

        else
            relays = AP_CAL;

        fp_chan = ap_parse_on_chan ();
        fp_conn = fill_wd_fp (AP_CAL_CON, relays); 
        }

    /*
     *  CONNECT AP:     cal_10m [, cal] on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("cal_10m")) 
        {
        if (found (O_COMMA))
            {
            need_id ("cal");
            relays = AP_CAL | AP_CAL_10M;
            }

        else
            relays = AP_CAL_10M;

        fp_chan = ap_parse_on_chan ();
        fp_conn = fill_wd_fp (AP_CAL_CON, relays); 
        }

    /*
     *  CONNECT AP:     explicit_output [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_output"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_CONN, AP_EXPLICIT_OUTPUT);
        return;
        }

    /*
     *  CONNECT AP:     explicit_sense [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_sense"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_CONN, AP_EXPLICIT_SENSE);
        return;
        }

    /*
     *  CONNECT AP:     explicit_guard [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_guard"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_CONN, AP_EXPLICIT_GUARD);
        return;
        }

    /*
     *  CONNECT AP:     explicit_local [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_local"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_CONN, AP_EXPLICIT_LOCAL);
        return;
        }

    /*
     *  CONNECT AP:     matrix on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("matrix")) 
        {
        fp_chan = ap_parse_on_chan ();
        fp_conn = fill_fp (AP_MAT_CON, (E_LIST *)NULL); 
        }

    /*
     *  CONNECT AP:     output on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("output")) 
        {
        if (found_id ("remote"))
            {
            need_id ("sense");
            relays = AP_REMOTE_SENSE; 
            }

        else if (found (K_LOCAL))
            {
            need_id ("sense");
            relays = AP_LOCAL_SENSE; 
            }

        else if (found_id ("no"))
            {
            need_id ("guard");
            relays = AP_NO_GUARD; 
            }

        else    
            relays = AP_LOCAL_SENSE; 


        fp_chan = ap_parse_on_chan ();
        fp_conn = fill_wd_fp (AP_OUT_CON, relays); 
        }

    /*
     *  CONNECT AP:     alternate output on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("alternate"))
        {
        need_id ("output");

        fp_chan = ap_parse_on_chan ();
        fp_conn = fill_wd_fp (AP_OUT_CON, AP_ALTERNATE); 
        }

    /*
     *  Note:   The explicit relay syntax is not included here since it is 
     *              Company private functionality
     */

    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), 
                "'dz', 'cal', 'cal_10m', 'matrix', 'alternate', or 'output'");

    /*
     *  CONNECT AP ... :    [at event <wexpr>] ;
     */

    fp_event = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);
    
    tsc_check_opt_errs (&at_opt, &def_opt);

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_chan, fp_conn,
                            fp_end);
    return;
    }

/*-h-   VOID ap_dcon_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "disconnect..." test statement and returns it
 *
 */
VOID ap_dcon_stmts (STMT    *s)
    { 

    TSC_OPT     at_opt;
    TSC_OPT     def_opt;
    FP_LIST     *fp_chan;
    FP_LIST     *fp;
    FP_LIST     *fp_event;
    WORD        relays;


    fp_event        = (FP_LIST *)NULL;   
    at_opt.found    = NO;
    def_opt.found   = YES;

    sprintf (def_opt.err_txt, "%s", "'at', or 'end of line'");
    sprintf (at_opt.err_txt, "%s", "'end of line'");

    /*
     *  DISCONNECT AP:  matrix/alternate/output ... ;
     */

    if (found_id ("matrix")) 
        fp = fill_fp (AP_MAT_DIS, (E_LIST *)NULL);

    else if (found_id ("output")) 
        fp = fill_fp (AP_OUT_DIS, (E_LIST *)NULL);

    else if (found_id ("alternate"))
        {
        need_id ("output");

        fp = fill_fp (AP_OUT_DIS, (E_LIST *)NULL);
        }

    /*
     *  DISCONNECT AP:     explicit_output [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_output"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_DISCONN, AP_EXPLICIT_OUTPUT);
        return;
        }

    /*
     *  DISCONNECT AP:     explicit_sense [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_sense"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_DISCONN, AP_EXPLICIT_SENSE);
        return;
        }

    /*
     *  DISCONNECT AP:     explicit_guard [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_guard"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_DISCONN, AP_EXPLICIT_GUARD);
        return;
        }

    /*
     *  DISCONNECT AP:     explicit_local [, ...] on chan <ch_expr> ;
     */

    else if (found_id ("explicit_local"))
        {
        ap_form_explicit_relays (s, AP_EXPLICIT_DISCONN, AP_EXPLICIT_LOCAL);
        return;
        }

    /*
     *  DISCONNECT AP:  cal [, cal_10m] on chan <ch_expr> [at event <wexpr>] ;
     */

    else if (found_id ("cal"))
        {
        if (found (O_COMMA))
            {
            need_id ("cal_10m");
            relays = AP_CAL | AP_CAL_10M;
            }

        else
            relays = AP_CAL;


        fp = fill_wd_fp (AP_CAL_DIS, relays); 
        }

    /*
     *  DISCONNECT AP:  cal_10m [, cal] on chan <ch_expr> [at event <wexpr>] ;
     */

     else if (found_id ("cal_10m"))
        {
        if (found (O_COMMA))
            {
            need_id ("cal");
            relays = AP_CAL | AP_CAL_10M;
            }

        else
            relays = AP_CAL_10M;


        fp = fill_wd_fp (AP_CAL_DIS, relays); 
        }

    /*
     *  Note:   The explicit relay syntax is not included here since it is 
     *              Company private functionality
     */

    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'cal', 'cal_10m', 'matrix', 'alternate', or 'output'");

    /*
     *  DISCONNECT AP ... :     on chan <ch_expr> [at event <wexpr>] ;
     */

    fp_chan     = ap_parse_on_chan ();
    fp_event    = tsc_parse_at_event (AP_XEQ_ON_EVENT, &at_opt);

    tsc_check_opt_errs (&at_opt, &def_opt);
     
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_event, fp_chan, fp,
                            fp_end);
    return;
    }

/*-h-   VOID ap_clr_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "clear ..." test statement and returns it
 *
 */
VOID ap_clr_stmts (STMT *s)
    { 


    need_id ("event"); 
    need_id ("ram");

    fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_CLR_EVENTS, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID ap_enb_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "enable ..." test statement and returns it
 *
 */
VOID ap_enb_stmts (STMT    *s)
    { 
    FP_LIST *fp_enb;


    /*
     *  ENABLE AP:  events ;
     */

    if (found_id ("events"))
        fp_enb = tsc_build_fp (AP_ENB_EVENT, (E_LIST *)NULL);

    /*
     *  ENABLE AP:  extended low_i meas ranges ;
     */

    else if (found_id ("extended"))
        {
        need_id ("low_i");
        need_id ("meas");
        need_id ("ranges");

        fp_enb = tsc_build_fp (AP_ENB_EXT_LOW_I, (E_LIST *)NULL);
        }

    /*
     *  NOTE:   'extended low_i' functionality is unpublished.  Therefore it
     *              is not included in this error message.
     */

    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), "'events'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_enb, fp_end);
    return;
    }

/*-h-   VOID ap_disabl_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "disabl..." test statement and returns it
 *
 *
 */
VOID ap_disabl_stmts (STMT *s)
    { 
    FP_LIST *fp_dis;


    /*
     *  DISABLE AP:     events ;
     */

    if (found_id ("events"))
        fp_dis = tsc_build_fp (AP_DIS_EVENT, (E_LIST *)NULL);

    /*
     *  DISABLE AP:     extended low_i meas ranges ;
     */

    else if (found_id ("extended"))
        {
        need_id ("low_i");
        need_id ("meas");
        need_id ("ranges");

        fp_dis = tsc_build_fp (AP_DIS_EXT_LOW_I, (E_LIST *)NULL);
        }

    /*
     *  NOTE:   'extended low_i' functionality is unpublished.  Therefore it
     *              is not included in this error message.
     */

    else
        p_error ((LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), "'events'");

    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_bank, fp_dis, fp_end);
    return;
    }

/*-h-   VOID ap_gate_stmts (STMT *s, WORD g_state)
 *
 *      STMT        *s          - the statement that is parsed
 *      WORD        g_state     - State to set the gate 1=ON 0=OFF
 *
 *      Parses a "gate..." test statement and returns it
 *
 */
VOID ap_gate_stmts (STMT    *s, WORD    g_state)
    { 
    FP_LIST *chan_set;
    E_LIST  *el;
    FP_LIST *fp_event;


    fp_event = 0;

    if (found_id ("on"))
        {
        need_id ("chan");
        chan_set    = get_ap_ch_fp (chid_typ);
        el          = fill_int_elist (ST_WORD, g_state);

        if (found (K_AT))
            {
            need_id ("event");
            fp_event = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
            }

        fill_ap_wrt (s, 6, fp_dev, fp_bank, fp_event, chan_set, 
                        fill_fp (AP_GATE, el), fp_end);
        }

    else
        {

        if (found (K_AT))
            {
            need_id ("event");
            fp_end = fill_fp (AP_EVENT_WT, get_elist (word_typ));
            }

        el = fill_int_elist (ST_WORD, g_state + 0x10);
        fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_GATE, el), fp_end);
        }

    return;
    }

/*-h-   VOID ap_read_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed 
 *
 *      Parses a "read..." test statement and returns it
 *
 *
 */
VOID ap_read_stmts (STMT    *s)
    { 
    FP_LIST     *chan_set;
    WORD        code;
    E_LIST      *el;
    FP_LIST     *fp;
    LVAL        lval;
    LVAL        lval2;
    LVAL        lval3;
    STMT        *s_list;


    code = rd_addr (AP_RD_LADR, AP_RD_WADR, AP_RD_FADR, s);

    if (code == NO)
        {
        if (found_id ("pin"))   
            {
            need_id ("type"); 
            need_id ("into");
            /*get_lval (&word_typ, &lval, DEFAULT_TC);*/
            get_lval (&wd_array_typ, &lval, SCALAR);

            s->cont = new_stmt();
            /*fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);*/
            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_RD_PTYPE, (E_LIST *)NULL),
                            fp_end);
            }

        else if (found_id ("stat"))   
            {
            need_id ("on"); 
            need_id ("chan");
            el = get_elist (word_typ);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_CH_STAT, el),
                            fp_end);
            }

        else if (found_id ("cbits"))   
            {
            need_id ("into"); 
            get_lval (&set_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SET, 4, &lval);
            need_id ("on"); 

            if (found (K_LIST))
                {
                el          = get_elist (word_typ);
                chan_set    = fill_fp (AP_D_CLIST, el);
                fp          = fill_fp (AP_RCB_LST, (E_LIST *)NULL);
                }

            else
                {
                need_id ("chan"); 
                chan_set = get_ap_ch_fp (chid_typ);

                if (chan_set->elist->expr->typ.base_typ & (ST_SET + ST_WORD))
                    fp = fill_fp (AP_RCB_SET, (E_LIST *)NULL);

                else if (chan_set->elist->expr->typ.base_typ == ST_LIST)
                    fp = fill_fp (AP_RCB_LST, (E_LIST *)NULL);
                }

            fill_ap_wrt (s, 5, fp_dev, fp_bank, chan_set, fp, fp_end);
            }

        else if (found_id ("compare"))   
            {
            need_id ("results"); 
            need_id ("from"); 
            need (K_LOCAL);
            el      = get_elist (word_typ);
            need_id ("into"); 
            code    = AP_M_LMT;
            get_lval (&set_typ, &lval2, DEFAULT_TC);
            s_list  = (s->cont = new_stmt());
            fill_ap_rd (s->cont, RD_SET, 4, &lval2);

            if (found_id ("fail"))
                {
                need_id ("into");
                code   += AP_M_FAIL;
                get_lval (&bool_typ, &lval3, DEFAULT_TC);
                s_list  = (s_list->cont = new_stmt());
                fill_ap_rd (s_list, RD_SINGLE_VAL, 4, &lval3);
                } 

            el->next = fill_int_elist (ST_WORD, code);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_RD_LCL, el),
                            fp_end);   
            }

        else if (found_id ("fail"))   
            {
            need_id ("from"); 
            need (K_LOCAL);
            el      = get_elist (word_typ);

            need_id ("into"); 
            code    = AP_M_FAIL;
            get_lval (&bool_typ, &lval2, DEFAULT_TC);

            s->cont     = new_stmt();
            el->next    = fill_int_elist (ST_WORD, code);

            fill_ap_rd (s->cont, RD_BOOLEAN, 4, &lval2);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_RD_LCL, el),
                             fp_end);   
            }

        else if (found_id ("results"))   
            {
            need_id ("from"); 
            need (K_LOCAL);
            el      = get_elist (word_typ);
            need_id ("into"); 
            code    = AP_M_INTO;
            get_lval (&flt_array_typ, &lval, SCALAR); 
            s_list  = (s->cont = new_stmt());
            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);

            if (found_id ("compare"))   
                {
                need_id ("into");
                code   += AP_M_LMT;
                get_lval (&set_typ, &lval2, DEFAULT_TC);
                s_list  = (s_list->cont = new_stmt());
                fill_ap_rd (s_list, RD_SET, 4, &lval2);
                }

            if (found_id ("fail"))
                {
                need_id ("into");
                code   += AP_M_FAIL;
                get_lval (&bool_typ, &lval3, DEFAULT_TC);
                s_list  = (s_list->cont = new_stmt());
                fill_ap_rd (s_list, RD_BOOLEAN, 4, &lval3);
                }

            el->next = fill_int_elist (ST_WORD, code);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_RD_LCL, el), 
                            fp_end);   
            }

        else if (found_id ("alarms"))   
            {
            if (found (K_AND))
                {
                need_id ("channels");
                code = AP_RD_C_ALARMS;
                }

            else   
                code = AP_RD_ALARMS;

            need_id ("into"); 
            get_lval (&int_array_typ, &lval2, DEFAULT_TC);
            s->cont = new_stmt();

            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval2);
            fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (code, (E_LIST *)NULL), fp_end);   
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                "'alarms', 'cbits', 'compare', 'fail', or 'results'");
        }

    return;
    }

/*-h-   VOID ap_meas_stmts (STMT *s)
 *
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a "measure..." test statement and returns it
 *
 *
 */
VOID ap_meas_stmts (STMT    *s)
    { 
    WORD    assume_sngl;
    E_LIST  *avg_el;
    BOOL    cmp_set;
    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *elll;
    E_LIST  *ellll;
    E_LIST  *elst;
    FP_LIST *evt_fp;
    WORD    fct_code;
    FP_LIST *fp;
    FP_LIST *fp1;
    LVAL    lval;
    LVAL    lval2;
    LVAL    lval3;
    WORD    mode;
    WORD    need_rdap;
    STMT    *s_list;

    need_rdap   = NO;
    cmp_set     = NO;
    mode        = 0;
    assume_sngl = NO;
    evt_fp      = 0;

    if (found_id ("raw"))
        {
        need_id ("average");
        avg_el  = get_elist (word_typ);
        need_id ("into");
        get_lval (&integer_array_typ, &lval, SCALAR + MULTIHACK); 
        fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (AP_MS_AVG_RAW, avg_el),
                        fp_end);
        s->cont = new_stmt();
        /*fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);*/
        fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
        } 

    else if (found_id ("ha")) /* measure ap ha ... */
        {
        if (found_id ("average"))
            {
            mode |= AP_M_AVERAGE;
            el = tsc_fill_int_el (ST_WORD, mode);
            tsc_get_and_append_el (&el,word_typ, DEFAULT_TC);
            }
        else 
            {
            el = tsc_fill_int_el (ST_WORD, mode);
            tsc_fill_and_append_int_el (&el,ST_WORD, 1);
            }

        if (found_id ("with"))
            {
            tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
            need_id ("second");
            need_id ("passes");
            }
        else
            tsc_fill_and_append_int_el (&el, ST_WORD, 1);
        
        fp1 = tsc_build_fp (AP_HA_MEAS, el);
        need_id ("into");
        get_lval (&flt_array_typ, &lval, SCALAR + MULTIHACK);
        need_id ("on");
        need_id ("chan");
        ell = get_elist (chid_typ);

        if (ell->expr->typ.base_typ == ST_WORD)
            {
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval);
            fp = tsc_build_fp (AP_SSET, ell);
            }
        else if (ell->expr->typ.base_typ == ST_LIST)
            {
            if (ell->expr->e_type != X_LISTCON)
                {
                ell->flags = VD_DATA;
                fp = fill_fp (AP_CLIST,ell);
                }
            else
                fp = fill_fp (AP_C_CLIST,ell);

            tsc_build_and_append_read_ap (s,RD_SPARSE_ARRAY,&lval);
            }
        else 
            p_error((LCOUNT)GENERIC, "single and list channel_id allowed");
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp1 ,fp, fp_end);
        }
    else
        {

/************** Start of Test Code **********************************/

/*       The following code is to test the alarm functions  
         Measure ap [alarm_start]..  
         Measure ap [alarm_window].. 
 */       
        if (found_id ("alarm_start"))
            s->typ.write_ap.w_ap_flags = ALARM_START;

        if (found_id ("alarm_window"))
            s->typ.write_ap.w_ap_flags = ALARM_WNDW;

/************** End of Test Code ************************************/

        if (found_id ("low"))
            {
            need_id ("i");
            mode   |= AP_M_LOW_I;
        
            need_id ("max");
            ellll   = get_elist (float_typ);
            }

        if (found_id ("diff"))
            mode   |= AP_M_DIFF;

        if (found_id ("average"))
            {
            avg_el  = get_elist (word_typ);
            mode   |= AP_M_AVERAGE;
            }

        if (found_id ("into"))   
            {
            mode   |= AP_M_INTO;

            if (found (K_LOCAL))
                {
                mode   |= AP_M_LCL;
                elll    = get_elist (word_typ);
                s_list  = s;
                }

            else
                {
                need_rdap   = YES;
                get_lval (&flt_array_typ, &lval, SCALAR + MULTIHACK); 
                s_list      = (s->cont = new_stmt());
                }
            }

        else 
            s_list  = s;

        if (found_id ("save"))
            {
            need_id ("as");
            need (K_NULL);
            mode   |= AP_M_NULL;
            }

        if (found_id ("compare"))   /* Compare to limits clause */
            {
            if (mode & AP_M_AVERAGE)
                p_error_2str ((LCOUNT)BAD_OPTION, "compare to limits", 
                                "measure average ap"); 

            mode   |= AP_M_LMT;
            need (K_TO);
            need_id ("limits");

            if (mode & AP_M_LCL)
                {
                if (found_id ("into"))
                    {
                    mode |= AP_M_LCL_LMT;
                    get_lval (&set_unsgn_typ, &lval2, DEFAULT_TC);
                    s_list->cont    = new_stmt();
                    s_list          = s_list->cont;

                    if (lval2.typ.base_typ == ST_SET)
                        fill_ap_rd (s_list, RD_SET, 4, &lval2);

                    else
                        {
                        assume_sngl = YES;
                        fill_ap_rd (s_list, RD_SINGLE_VAL, 4, &lval2);
                        }
                    }
                }

            else 
                {
                need_id ("into");
                if (found (K_LOCAL))
                    {
                    mode   |= AP_M_LCL;
                    elll    = get_elist (word_typ);
                    }

                else   
                    {
                    mode |= AP_M_LCL_LMT;
                    get_lval (&set_unsgn_typ, &lval2, DEFAULT_TC);
                    s_list->cont    = new_stmt();
                    s_list          = s_list->cont;

                    if (lval2.typ.base_typ == ST_SET)
                        fill_ap_rd (s_list, RD_SET, 4, &lval2);

                    else
                        {
                        assume_sngl = YES;
                        fill_ap_rd (s_list, RD_SINGLE_VAL, 4, &lval2);
                        }
                    }
                }
            }
    
        if (found_id ("fail"))  /* Compare & generate boolean fail */
            {
            if (mode & AP_M_AVERAGE)
                p_error_2str ((LCOUNT)BAD_OPTION, "fail boolean", "measure average ap"); 

            mode |= AP_M_LMT;
            if (mode & AP_M_LCL)
                {
                if (found_id ("into"))
                    {
                    mode |= AP_M_FAIL;
                    get_lval (&bool_typ, &lval3, DEFAULT_TC);
                    s_list->cont    = new_stmt();
                    s_list          = s_list->cont;
                    fill_ap_rd (s_list, RD_BOOLEAN, 4, &lval3);
                    }
                }

            else 
                {
                need_id ("into");
                if (found (K_LOCAL))
                    {
                    mode   |= AP_M_LCL;
                    elll    = get_elist (word_typ);
                    }

                else   
                    {
                    mode |= AP_M_FAIL;
                    get_lval (&bool_typ, &lval3, DEFAULT_TC);
                    s_list->cont    = new_stmt();
                    s_list          = s_list->cont;
                    fill_ap_rd (s_list, RD_BOOLEAN, 4, &lval3);
                    }
                }
            }
    
        elst = (el = fill_int_elist (ST_WORD, mode));

        if (mode & AP_M_LOW_I)
            el = (el->next = ellll);
        
        need_id ("on"); 
        
        if ((mode & AP_M_LCL) && (need_rdap == NO))
            {
            need_id ("chan"); 
            el  = (el->next = elll);
            ell = get_elist (set_word_typ);

            if (ell->expr->typ.base_typ == ST_SET)
                {
                if (assume_sngl)
                    p_error_2str ( (LCOUNT)BAD_OPTION, "limits into unsigned", 
                                    "multi channel ap"); 
        
                ell->size   = ap_set_size;
                fp          = fill_fp (AP_CSET, ell);
                }

            else if (ell->expr->typ.base_typ == ST_WORD)
                {
                mode   |= AP_SNGL_CHAN;
                fp      = fill_fp (AP_SSET, ell);
                }
        
            if (mode & AP_M_AVERAGE)
                el = (el->next = avg_el);

            if (found (K_AT))
                {
                mode |= AP_M_EVENT;
                need_id ("event");

                if (mode & AP_M_AVERAGE)
                    evt_fp = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));

                else
                    el = (el->next = get_elist (word_typ));
                }

            fct_code = ap_meas_fcts[((mode & AP_M_OPCODE_MASK) >> 5)];

            fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, fp, 
                            fill_fp (fct_code, elst), fp_end);
            }

        else if (found (K_LIST))
            {
            if (assume_sngl)
                p_error_2str ( (LCOUNT)BAD_OPTION, "limits into unsigned", 
                                "multi channel ap"); 

            if (mode & AP_M_LOW_I)
                p_error_2str ( (LCOUNT)BAD_OPTION, "Low I measurements", 
                                "list of channels ap"); 

            if (mode & AP_M_AVERAGE)
                p_error_2str ( (LCOUNT)BAD_OPTION, "average measurements", 
                                "list of channels ap"); 
        
            ell = get_elist (word_typ);
            fp  = fill_fp (AP_D_CLIST, ell);

            if (mode & AP_M_INTO)
                fill_ap_rd (s->cont, RD_SPARSE_ARRAY, 4, &lval);

            else if (found (K_AT))
                {
                need_id ("event");
                evt_fp = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
                }

            fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, fp, 
                            fill_fp (AP_MK_LST_MS, elst), fp_end);
            }

        else
            {
            need_id ("chan"); 
            ell = get_elist (chid_typ);

            if (ell->expr->typ.base_typ == ST_SET)
                {
                if (assume_sngl)
                    p_error_2str ( (LCOUNT)BAD_OPTION, "limits into unsigned", 
                                    "multi channel ap"); 
        
                ell->size   = ap_set_size;
                fp          = fill_fp (AP_CSET, ell);

                if (mode & AP_M_INTO)
                    {
                    fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);

                    if (mode & AP_M_AVERAGE)
                        el->next = avg_el;
                    }
                else
                    {
                    if (mode & AP_M_AVERAGE)
                        el->next = avg_el;

                    if (found (K_AT))
                        {
                        mode   |= AP_M_EVENT;
                        need_id ("event");
                        evt_fp  = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
                        }
                    }

                fct_code = ap_meas_fcts[((mode & AP_M_OPCODE_MASK) >> 5)];

                fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, fp, 
                                fill_fp (fct_code, elst), fp_end);
                } 

            else if (ell->expr->typ.base_typ == ST_WORD)
                {
                mode   |= AP_SNGL_CHAN;
                fp      = fill_fp (AP_SSET, ell);

                if (mode & AP_M_INTO)
                    {
                    fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);

                    if (mode & AP_M_AVERAGE)
                        el->next = avg_el;
                    }
                else
                    {
                    if (mode & AP_M_AVERAGE)
                        el->next = avg_el;

                    if (found (K_AT))
                        {
                        mode   |= AP_M_EVENT;
                        need_id ("event");
                        evt_fp  = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
                        }
                    }

                fct_code = ap_meas_fcts[((mode & AP_M_OPCODE_MASK) >> 5)];

                fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, fp, 
                                fill_fp (fct_code, elst), fp_end);
                }

            else if (ell->expr->typ.base_typ == ST_LIST)
                {
                if (assume_sngl)
                    p_error_2str ( (LCOUNT)BAD_OPTION, "limits into unsigned", 
                                    "multi channel ap"); 
                if (mode & AP_M_LOW_I)
                    p_error_2str ( (LCOUNT)BAD_OPTION, "Low I measurements", 
                                    "list of channels ap"); 

                if (mode & AP_M_AVERAGE)
                    p_error_2str ( (LCOUNT)BAD_OPTION, "average measurements", 
                                    "list of channels ap"); 
        
                if (ell->expr->e_type != X_LISTCON)
                    {
                    ell->flags  = VD_DATA;
                    fp          = fill_fp (AP_CLIST, ell);
                    }

                else 
                    fp = fill_fp (AP_C_CLIST, ell);

                if (mode & AP_M_INTO)
                    fill_ap_rd (s->cont, RD_SPARSE_ARRAY, 4, &lval);

                else if (found (K_AT))
                    {
                    mode   |= AP_M_EVENT;
                    need_id ("event");
                    evt_fp  = fill_fp (AP_XEQ_ON_EVENT, get_elist (word_typ));
                    }

                fill_ap_wrt (s, 6, fp_dev, fp_bank, evt_fp, fp, 
                                fill_fp (AP_MK_LST_MS, elst), fp_end);
                }
            }
        }

    return;
    }

