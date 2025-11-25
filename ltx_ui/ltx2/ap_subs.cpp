/* ap_subs.c - Parser subroutines for LTX2 AP test statements. 
 */ 
/*  
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA 
*/

/*
 *  AP_SUBS.C  - Parser for LTX2 AP test statements. 
 *      
 *      EXPORT  VOID        ap_form_explicit_relays (opcode, relay);
 *      EXPORT  FP_LIST     *ap_parse_matrix_options (opcode);
 *      EXPORT  FP_LIST     *ap_parse_on_chan ();
 *      EXPORT  FP_LIST     *ap_parse_output_mode ();
 *
 *  Revision History:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  16-May-94	bsa	Fixed some minor issues with types like the
 *			difference between NULL and zero to make the
 *			gnu compiler happy.
 *  15-Feb-94	alski	Fixed comparisons that were comparing NULL (a
 *			pointer) and integers.
 *  04-Nov-91	judd	ANSI Task Force
 *  27-Jan-89	DAW	Changed AP_SET_MAT to AP_SET_MATRIX and include of 
 *			ap_opcodes.h to ap_fcttab.h .
 *  04-Jan-89	DAW	Fixed calls of tsc_get_el to include type checking
 *			flags.
 *  03-Jan-89	DAW	Added ap_form_explicit_relays ();
 *  15-Dec-88	DAW	Fixed parse_matrix routine for correct syntax.
 *  01-Nov-88	DAW	Created file.
 */ 
 
#include <util/ltx_trans_path.h>
#include <string.h>

#include "include/ap_subs.h"
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/globals.h"
#include "include/saps.h"
#include "include/util.h"
#include "include/ap_fcttab.h"
#include "include/ap_ap_const.h"
#include "include/tsc_subs.h"
#include "include/ap_stmts.h"
#include "include/subs.h"
#include "include/statement.h"

/************************************************************/


/*-h- VOID ap_form_explicit_relays (s, opcode, relay) ..........................
 *                                                                             :
 *      STMT        *s;     - the statement that is parsed.                    :
 *      WORD    opcode;     - opcode of relay operation (connect, disconnect). :
 *      WORD    relay;      - relay parsed in calling routine.                 :
 *                                                                             :
 *      Parses analog pin explicit relay connection options.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID ap_form_explicit_relays (STMT *s, WORD opcode, WORD relay)
    {

    FP_LIST *fp_chan;
    FP_LIST *fp_relay;

    
    /*
     * ... AP {EXPLICIT_?}:     [, {}] on chan <ch_expr> ;
     */

    while (found (O_COMMA))
        {
        if (found_id ("explicit_output"))
            {
            if (relay & AP_EXPLICIT_OUTPUT)
                p_error (MULT_OPTION, "explicit_output");

            relay |= AP_EXPLICIT_OUTPUT;
            }

        else if (found_id ("explicit_sense")) 
            {
            if (relay & AP_EXPLICIT_SENSE)
                p_error (MULT_OPTION, "explicit_sense");

            relay |= AP_EXPLICIT_SENSE;
            }

        else if (found_id ("explicit_guard")) 
            {
            if (relay & AP_EXPLICIT_GUARD)
                p_error (MULT_OPTION, "explicit_guard");

            relay |= AP_EXPLICIT_GUARD;
            }

        else if (found_id ("explicit_local")) 
            {
            if (relay & AP_EXPLICIT_LOCAL)
                p_error (MULT_OPTION, "explicit_local");

            relay |= AP_EXPLICIT_LOCAL;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "explicit relay option");
        }

    fp_relay    = tsc_build_fp_fast (opcode, ST_WORD, relay);
    fp_chan     = ap_parse_on_chan ();
       
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_chan, fp_relay, fp_end); 
    return;
    }

/*-h- FP_LIST *ap_parse_matrix_options (opcode) ................................
 *                                                                             :
 *      WORD    opcode;     - opcode of matrix operation (set, close, open).   :
 *                                                                             :
 *      Parses analog pin matrix connection options.                           :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *ap_parse_matrix_options (WORD opcode)
    {
    

    WORD    count;
    E_LIST  *el_relay;
    E_LIST  *el_tmp;
    TEXT    *err_msg;
    FP_LIST *fp_chan;
    FP_LIST *fp_matrix;
    WORD    i;
    WORD    mask;
    WORD    opt_cnt;
    WORD    options;
    TEXT    txt_buf[64];


    opt_cnt     = 0;
    options     = 0;
    fp_matrix   = (FP_LIST *)NULL;

    /*
     * ... AP MATRIX:    {l1/l1s/l1f/l2/l2s/l2f on chan <ch_expr>} ... ;
     */

    do
        {
        /*
         *  ... :   l1 on chan <ch_expr> ... ;
         */

        if (found_id ("l1"))
            {
            if (options & AP_L1_MASK)
                p_error (MULT_OPTION, "l1', 'l1s', or 'l1f");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L1_MASK); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L1_MASK;
            opt_cnt += 2;
            } 

        /*
         *  ... :   l1s on chan <ch_expr> ... ;
         */

        else if (found_id ("l1s"))
            {
            if (options & AP_L1S)
                p_error (MULT_OPTION, "l1s");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L1S); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L1S;
            opt_cnt++;
            } 

        /*
         *  ... :   l1f on chan <ch_expr> ... ;
         */

        else if (found_id ("l1f"))
            {
            if (options & AP_L1F)
                p_error (MULT_OPTION, "l1f");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L1F); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L1F;
            opt_cnt++;
            } 

        /*
         *  ... :   l2 on chan <ch_expr> ... ;
         */

        else if (found_id ("l2"))
            {
            if (options & AP_L2_MASK)
                p_error (MULT_OPTION, "l2', 'l2s', or 'l2f");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L2_MASK); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L2_MASK;
            opt_cnt += 2;
            } 

        /*
         *  ... :   l2s on chan <ch_expr> ... ;
         */

        else if (found_id ("l2s"))
            {
            if (options & AP_L2S)
                p_error (MULT_OPTION, "l2s");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L2S); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L2S;
            opt_cnt++;
            } 

        /*
         *  ... :   l2f on chan <ch_expr> ... ;
         */

        else if (found_id ("l2f"))
            {
            if (options & AP_L2F)
                p_error (MULT_OPTION, "l2f");

            el_relay = tsc_fill_int_el (ST_WORD, AP_L2F); 

            if (opcode == AP_SET_MATRIX)
                {
                need (K_TO);

                el_tmp          = tsc_get_el (set_typ, DEFAULT_TC);
                el_tmp->size    = ap_set_size;

                tsc_append_el (&el_relay, el_tmp);
                }

            options |= AP_L2F;
            opt_cnt++;
            } 

        else
            {
            txt_buf[0]  = (TEXT)0;
            err_msg     = txt_buf;
            count       = 0;

            for (i = 0, mask = 1; i < AP_NUM_MAT_OPTS; i++, mask <<= 1)
                {
                if ((options & mask) == 0)
                    {
                    switch (mask) 
                        {
                        case AP_L1S:
                            if ((options & AP_L1F) == (WORD) 0)
                                strcat (err_msg, "'l1', ");

                            strcat (err_msg, "'l1s'");
                            count++;
                            break;

                        case AP_L1F:
                            strcat (err_msg, "'l1f'");
                            count++;
                            break;

                        case AP_L2S:
                            if ((options & AP_L2F) == (WORD) 0)
                                strcat (err_msg, "'l2', ");

                            strcat (err_msg, "'l2s'");
                            count++;
                            break;

                        case AP_L2F:
                            strcat (err_msg, "'l2f'");
                            count++;
                            break;
                        }

                    if (count == (AP_NUM_MAT_OPTS - opt_cnt))
                        i = AP_NUM_MAT_OPTS;

                    else if (count == (AP_NUM_MAT_OPTS - opt_cnt - 1))
                        strcat (err_msg, ", or ");

                    else
                        strcat (err_msg, ", ");
                    } 
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }

        fp_chan = ap_parse_on_chan ();

        tsc_append_fp (&fp_matrix, fp_chan);
        tsc_build_and_append_fp (&fp_matrix, opcode, el_relay);

        }   while (found (O_COMMA));
       
    return (fp_matrix);
    }

/*-h- FP_LIST *ap_parse_on_chan () .............................................
 *                                                                             :
 *      Parses an "on chan <set/word/list>" test statement clause.             :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *ap_parse_on_chan (void) 
    {

    FP_LIST *fp_chan;


    /*
     *  ... AP ...:     on chan <ch_expr> ... ;
     */
         
    need_id ("on");
    need_id ("chan");

    fp_chan = tsc_parse_ch_expr (chid_typ, ap_set_size, AP_SSET, AP_CSET, 
                                    AP_C_CLIST, AP_CLIST);
    
    return (fp_chan);
    }

/*-h- FP_LIST *ap_parse_output_mode () .........................................
 *                                                                             :
 *      Parses analog pin output modes.                                        :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *ap_parse_output_mode (void) 
    {
    WORD    count;
    TEXT    *err_msg;
    FP_LIST *fp_guard;
    FP_LIST *fp_guard_ch;
    FP_LIST *fp_local;
    FP_LIST *fp_local_ch;
    FP_LIST *fp_output;
    FP_LIST *fp_remote;
    FP_LIST *fp_remote_ch;
    WORD    i;
    WORD    mask;
    WORD    mode_num;
    WORD    modes;
    TEXT    txt_buf[64];


    fp_output   = (FP_LIST *)NULL;
    modes       = 0;
    mode_num    = 0;

    /*
     * ... OUTPUT TO:   guard/remote/local ... [, ] [, ] [at event <wexpr>] ;
     */

    do
        {
        /*
         *  ... :   guard mode on chan <ch_expr> ... ;
         */

        if (found_id ("guard"))
            {
            if (modes & AP_GUARD)
                p_error (MULT_OPTION, "guard");

            need (K_MODE);

            fp_guard    = tsc_build_fp_fast (AP_OUT_MODE, ST_WORD, AP_GUARD);
            fp_guard_ch = ap_parse_on_chan (); 

            tsc_append_fp (&fp_guard_ch, fp_guard);
            tsc_append_fp (&fp_output, fp_guard_ch);

            modes |= AP_GUARD;
            mode_num++;
            } 

        /*
         *  ... :   remote sense on chan <ch_expr> ... ;
         */

        else if (found_id ("remote"))
            {
            if (modes & AP_REMOTE)
                p_error (MULT_OPTION, "remote");

            need_id ("sense");

            fp_remote    = tsc_build_fp_fast (AP_OUT_MODE, ST_WORD, AP_REMOTE);
            fp_remote_ch = ap_parse_on_chan (); 

            tsc_append_fp (&fp_remote_ch, fp_remote);
            tsc_append_fp (&fp_output, fp_remote_ch);

            modes |= AP_REMOTE;
            mode_num++;
            } 

        /*
         *  ... :   local sense on chan <ch_expr> ... ;
         */

        else if (found (K_LOCAL))
            {
            if (modes & AP_LOCAL)
                p_error (MULT_OPTION, "local");

            need_id ("sense");

            fp_local    = tsc_build_fp_fast (AP_OUT_MODE, ST_WORD, AP_LOCAL);
            fp_local_ch = ap_parse_on_chan (); 

            tsc_append_fp (&fp_local_ch, fp_local);
            tsc_append_fp (&fp_output, fp_local_ch);

            modes |= AP_LOCAL;
            mode_num++;
            } 

        else
            {
            txt_buf[0]  = (TEXT)0;
            err_msg     = txt_buf;
            count       = 0;

            for (i = 0, mask = 1; i < AP_NUM_OUT_MODES; i++, mask <<= 1)
                {
                if ((modes & mask) == 0)
                    {
                    switch (mask) 
                        {
                        case AP_GUARD:
                            strcat (err_msg, "'guard'");
                            count++;
                            break;
        
                        case AP_REMOTE:
                            strcat (err_msg, "'remote'");
                            count++;
                            break;
        
                        case AP_LOCAL:
                            strcat (err_msg, "'local'");
                            count++;
                            break;
                        }

                    if (count == (AP_NUM_OUT_MODES - mode_num))
                        i = AP_NUM_OUT_MODES;

                    else if (count == (AP_NUM_OUT_MODES - mode_num - 1))
                        strcat (err_msg, ", or ");

                    else
                        strcat (err_msg, ", ");
                    } 
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }

        }   while (found (O_COMMA));
       
    return (fp_output);
    }

