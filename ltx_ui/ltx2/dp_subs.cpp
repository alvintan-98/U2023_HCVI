/*******************************************************************************
 * dp_subs.c - Parser subroutines for LTX2 DP test statements. 
 *
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  DP_SUBS.C  - Parser for LTX2 DP test statements. 
 *      
 *      EXPORT  E_TERM  *convert_int_to_set (expr)
 *      EXPORT  BOOL     dp_found_device (device_id_ptr)
 *      EXPORT  BOOL     dp_found_memory_options (memtype_ptr)
 *      EXPORT  BOOL     dp_found_static_format (format_ptr)
 *      EXPORT  FP_LIST *dp_parse_chan ()
 *      EXPORT  FP_LIST *dp_parse_chan_no_id ()
 *      EXPORT  FP_LIST *dp_parse_ipg_flags (opcode)
 *      EXPORT  E_LIST  *dp_parse_word_set (max_set_size)
 *      EXPORT  E_LIST  *dp_parse_word_set_special (max_set_size)
 *      EXPORT  E_LIST  *dp_parse_set (max_set_size)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  20-May-94   alb     fixed gnu warnings (search on gnu)
 *  03-Mar-94   alski   Changed new_lcalloc to calloc.
 *  15-Feb-94   alski   Fixed some comparisons to NULL (a void *).
 *  05-Nov-91	judd	ANSI Task Force
 *  01-Oct-90   JHP     changed declaration of txt_buf[256] in dp_parse_ipg_flags() 
 *                      to txt_buf[MAX_ERR_SIZE]
 *  11-May-90   ALEX    Added routine "convert_int_to_set (expr)" and included
 *                      "include/bif.h".
 *  07-May-90   ALEX    Added routine "dp_parse_word_set_special (max_set_size)".
 *  30-Mar-90   ALEX    Added "dpg" as legitimate device in "dp_found_device()".
 *  14-Mar-90   ALEX    Added option "sync_flag" in "dp_parse_ipg_flags()".
 *  13-Mar-90   ALEX    Included "dp_ap_ipg_const.h", as constants for IPG were
 *                      moved from "dp_ap_const.h"
 *  24-Oct-89   ALEX    Added "include/global_opcodes.h" and routines 'dp_parse_
 *                      _word_set(max_set_size)', 'dp_parse_set(max_set_size)'.
 *  14-Sep-89   ALEX    Added "vms8" as legitimate device in "dp_found_device()".
 *  27-Jul-89   ALEX    Added "spg" as legitimate device in "dp_found_device()".
 *  24-Jul-89   ALEX    Added "dp_parse_chan_no_id()" which differs from "dp_parse_
 *                      chan()" only in that it doesn't use the device_id.
 *  15-Mar-89   DAW     Changed dsp to vms20 in dp_found_device ().
 *  27-Jan-89   DAW     Fixed bug in dp_parse_chan initializing set size.
 *  28-Dec-88   DAW     Added dp_parse_ipg_flags ().
 *  25-Nov-88   DAW     Deleted dp_found_mem_options () and added
 *                      dp_found_memory_options () {different routine}.
 *  23-Nov-88   DAW     Moved dp_form_?* routines to dp_form_subs.c.
 *                      Changed dp_parse_chan to new packet format.
 *  18-Nov-88   DAW     Cleaned up imports and includes.
 *  01-Sep-88   DAW     Added arg to call of tsc_parse_ch_expr for variable lists
 *                      - DP_CHAN_LIST_VD.
 *                      Added dp_found_mem_option.
 *  30-Aug-88   DAW     Added dp_form_set_rails.
 *  29-Aug-88   DAW     Changed dp_form_chan_modes to dp_form_set_modes. 
 *  26-Aug-88   DAW     Changed tsc_get_elist to tsc_get_el, and 
 *                      tsc_append_elist to tsc_append_el.
 *                      Moved 'eval' routines to FP_EVAL.C.
 *                      Added pass1_bool arguement to dp_eval_t_list ().
 *                      Added dp_form_chan_modes (s, fp_chan) & deleted get_dp_fct().
 *  25-Aug-88   DAW     Added dp_eval_t_list (), dp_eval_ref (), and
 *                      dp_form_set_marker ().
 *  24-Aug-88   DAW     Created file.
 *                      Added all dp subroutines Ken created from DP_STMTS.C 
 *******************************************************************************
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "include/dp_subs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/t_stmts_util.h"
#include "include/heap.h"
#include "include/expr.h"
#include "include/globals.h"

#include "include/lex.h"
#include "include/bif.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/global_opcodes.h"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/dp_ap_ipg_const.h"
#include "include/dp_subs.h"
#include "include/tm_data_types.h"
#include "include/tsc_subs.h"                                                        
#include "include/tsc_eval_subs.h"                                                        


/* MAXIMUM SET SIZE DEFINED AS IN "tc_bifs/setfct.c"
 * TO BE USED IN ROUTINES "dp_parse_word_set (max_set_size)" and
 * "dp_parse_word_set_special (max_set_size)".
 */
#define   SET_SIZE     0x7FFF


/*-h- BOOL dp_found_device (device_id_ptr) .....................................
 *
 *      WORD    *device_id_ptr;     - address of device id variable to be set
 *                                      to id of device found.
 *
 *      Finds one of 7 device types that are legal for the dp and sets the
 *      device id in the variable address passed.  Returns if a valid device
 *      was found.
 *
 *  USAGE:  if (dp_found_device (&device_id))
 *              ... ;
 *
 *  ACCEPTABLE DEVICES :    clk, ipg, chan, chana, chanb, chanab, vms20,
 *                          vms8, spg, dpg.
 *
 *  REVISION HISTORY:
 *
 *  30-Mar-90   ALEX    Added "dpg" as legitimate device
 *  14-Sep-89   ALEX    Added "vms8" as legitimate device
 *  27-Jul-89   ALEX    Added "spg" as legitimate device
 *..............................................................................
 */
BOOL dp_found_device (WORD *device_id_ptr)
    {
    BOOL    found_bool;


    /*
     *  ... DP:     clk  ... ;
     */

    if (found_id ("clk"))
        {
        found_bool      = YES;
        *device_id_ptr  = DP_CLOCK_BD;
        }

    /*
     *  ... DP:     ipg  ... ;
     */

    else if (found_id ("ipg"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_IPG_BD;
        }
/*
 *  OUCH!   These devices don't exist yet, so don't accept them.
 *
 */    /*
 *     *  ... DP:     apg  ... ;
 *     */
/*
 *    else if (found_id ("apg"))   
 *        {
 *        found_bool      = YES;
 *        *device_id_ptr  = DP_APG_BD;
 *        }
 *
 */   /*
 *     *  ... DP:     apa  ... ;
 *     */
/*
 *    else if (found_id ("apa"))   
 *        {
 *        found_bool      = YES;
 *        *device_id_ptr  = DP_APA_BD;
 *        }
 *
 */
    /*
     *  ... DP:     dpg  ... ;
     */

    else if (found_id ("dpg"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_DPG_BD;
        }

    /*
     *  ... DP:     chan  ... ;
     */

    else if (found_id ("chan"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_CHAN_BD;
        }

    /*
     *  ... DP:     chana  ... ;
     */

    else if (found_id ("chana"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_CHAN_A_BD;
        }

    /*
     *  ... DP:     chanb  ... ;
     */

    else if (found_id ("chanb"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_CHAN_B_BD;
        }

    /*
     *  ... DP:     chanab  ... ;
     */

    else if (found_id ("chanab"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_CHAN_AB_BD;
        }

    /*
     *  ... DP:     vms20  ... ;
     */

    else if (found_id ("vms20"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_DSP_BD;
        }

    /*
     *  ... DP:     vms8  ... ;
     */

    else if (found_id ("vms8"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_VMS8_BD;
        }

    /*
     *  ... DP:     spg  ... ;
     */

    else if (found_id ("spg"))   
        {
        found_bool      = YES;
        *device_id_ptr  = DP_SPG_BD;
        }

    else
        found_bool = NO;

    return (found_bool);
    }

/*-h- BOOL dp_found_memory_options (memtype_ptr) ...............................
 *                                                                             :
 *      WORD    *memtype_ptr;   - address of memtype variable to be set to     :
 *                                  kind of memory found.                      :
 *                                                                             :
 *      Parses a dp set/read/move ... 'reg/dmem/smem' test statement clause    :
 *          and sets the corresponding memory type found.                      :
 *                                                                             :
 *  USAGE:  if (dp_found_memory_options (&mem_type))                           :
 *                                                                             :
 *.............................................................................:
 */
BOOL dp_found_memory_options (WORD  *memtype_ptr)
    {
    BOOL    found_bool;
 

    /*
     *  ... DP <DEVICE> <CH_EXPR>:  reg ... ;
     */

    if (found_id ("reg"))
        {
        found_bool      = YES;
        *memtype_ptr    = DP_REG;
       }

    /*
     *  ... DP <DEVICE> <CH_EXPR>:  smem ... ;
     */

    else if (found_id ("smem"))
        {
        found_bool      = YES;
        *memtype_ptr    = DP_SMEM;
        }

    /*
     *  ... DP <DEVICE> <CH_EXPR>:  dmem ... ;
     */

    else if (found_id ("dmem"))
        {
        found_bool      = YES;
        *memtype_ptr    = DP_DMEM;
        }

   else
        found_bool = NO;

    return (found_bool);
    }

/*-h- BOOL dp_found_static_format (format_ptr) .................................
 *                                                                             :
 *      WORD    *format_ptr;    - address of format variable to be set to      :
 *                                  pin setup found (ie. drv_a/cmp_b etc.)     :
 *                                                                             :
 *      Parses a dp static format 'drv_a/drv_b/cmp_a/cmp_b' test statement     :
 *          clause and sets the format found.                                  :
 *                                                                             :
 *  USAGE:  if (dp_found_memory_options (&format))                             :
 *                                                                             :
 *.............................................................................:
 */
BOOL dp_found_static_format (WORD *format_ptr)
    {
    BOOL    found_bool;


    found_bool = NO;

    /*
     *  SET DP ...:     drv_a/drv_b/cmp_a/cmp_b ... ;
     */

    if (found_id ("drv_a"))
        {
        if (*format_ptr & DP_SIDE_A_MASK)
            p_error (MULT_OPTION, "The static format for side A");

        *format_ptr    |= DP_DRV_A;
        found_bool      = YES;
        }

    else if (found_id ("drv_b"))
        {
        if (*format_ptr & DP_SIDE_B_MASK)
            p_error (MULT_OPTION, "The static format for side A");

        *format_ptr    |= DP_DRV_B;
        found_bool      = YES;
        }

   else  if (found_id ("cmp_a"))
        {
        if (*format_ptr & DP_SIDE_A_MASK)
            p_error (MULT_OPTION, "The static format for side B");

        *format_ptr    |= DP_CMP_A;
        found_bool      = YES;
        }

    else if (found_id ("cmp_b"))
        {
        if (*format_ptr & DP_SIDE_B_MASK)
            p_error (MULT_OPTION, "The static format for side B");

        *format_ptr    |= DP_CMP_B;
        found_bool      = YES;
        }

    return (found_bool);
    }
 
/*-h- FP_LIST *dp_parse_chan (device_id) .......................................
 *                                                                             :
 *      WORD        device_id   - device identifier                            :
 *                                                                             :
 *      Parses a "<ch_expr>" test statement clause.                            :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *dp_parse_chan (WORD device_id)
    {

    E_LIST  *el_chan;
    FP_LIST *fp_chan;


    /*
     *  ... DP CHAN:    <ch_expr> ... ;
     */

    el_chan = tsc_fill_int_el (ST_WORD, device_id);

    tsc_get_and_append_el (&el_chan, chid_typ, DEFAULT_TC);

    switch (el_chan->next->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_chan = tsc_build_fp (DP_WORD, el_chan);
            break;

        case ST_SET:
            el_chan->next->size = dp_set_size;
            fp_chan             = tsc_build_fp (DP_SET, el_chan);
            break;

        case ST_LIST:
            if (el_chan->next->expr->e_type == X_LISTCON)
                fp_chan = tsc_build_fp (DP_LIST, el_chan);

            else
                {
                el_chan->next->flags    = VD_DATA;
                fp_chan                 = tsc_build_fp (DP_LIST_VD, el_chan); 
                }

            break;
        }
       
    return (fp_chan);
    }
 
/*-h- FP_LIST *dp_parse_chan_no_id () ............................................
 *                                                                               :
 *      Parses a "<ch_expr>" test statement clause.  Differs from "dp_parse_chan":
 *      first that it doesn't use "device_id" neither as argument when it is     :
 *      called nor passes it in the function packet list and second that in the  :
 *      case of a set it sets the set_size equal to 2 (used for ipg_1 or ipg_2). :
 *...............................................................................:
 */
EXPORT FP_LIST *dp_parse_chan_no_id (void) 
    {

    E_LIST  *el_chan;
    FP_LIST *fp_chan;


    /*
     *  ... DP CHAN:    <ch_expr> ... ;
     */

    el_chan = (E_LIST *)NULL;

    tsc_get_and_append_el (&el_chan, chid_typ, DEFAULT_TC);

    switch (el_chan->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_chan = tsc_build_fp (DP_WORD, el_chan);
            break;

        case ST_SET:
            /*  The set size is expected to be at most 2 (# of bits set for "ipg")
             *  therefore 1 WORD.
             */
            el_chan->size = DP_IPG_SET_SIZE;
            fp_chan       = tsc_build_fp (DP_SET, el_chan);
            break;

        case ST_LIST:
            if (el_chan->expr->e_type == X_LISTCON)
                fp_chan = tsc_build_fp (DP_LIST, el_chan);

            else
                {
                el_chan->flags = VD_DATA;
                fp_chan        = tsc_build_fp (DP_LIST_VD, el_chan); 
                }

        break;
        }
       
    return (fp_chan);
    }

/*-h- FP_LIST *dp_parse_ipg_flags (opcode) .....................................
 *      WORD    opcode      - opcode of function packet.
 *
 *  PART OF SYNTAX IT PARSES: "f1/f2/f3/sync_flag on/off/(to <bool_expr>)".
 *
 *  REVISION HISTORY:
 *  14-Mar-90   ALEX    Added option "sync_flag".
 *..............................................................................
 */
FP_LIST *dp_parse_ipg_flags (WORD    opcode)
    {
    WORD    count;
    E_LIST  *el_flags;
    E_LIST  *el_f1;
    E_LIST  *el_f2;
    E_LIST  *el_f3;
    E_LIST  *el_sync;
    TEXT    *err_msg;
    FP_LIST *fp_chan;
    FP_LIST *fp_flags;
    WORD    flags;
    WORD    i;
    WORD    mask;
    WORD    opt_num;
    TEXT    txt_buf[MAX_ERR_SIZE];
    
    fp_flags = (FP_LIST *)NULL;

    /*
     *  This label is here in order that this loop can be restarted for 
     *      multiple "ipg <ch_expr> flag ..." clauses.
     */

restart_loop:
    // gnu wants 0 instead of NULL
    flags   = 0;
    opt_num = 0;
    el_f1   = tsc_fill_int_el (ST_WORD, 0);   // gnu wants 0, not NULL
    el_f2   = tsc_fill_int_el (ST_WORD, 0);
    el_f3   = tsc_fill_int_el (ST_WORD, 0);
    el_sync = tsc_fill_int_el (ST_WORD, 0);

    /*
     *  SET DP IPG <CH_EXPR> FLAG:  {f1/f2/f3/sync_flag on/off/(to <bool>)}
     *                                                               [,{}] ;
     */

    do 
        {
        if (found_id ("f1"))
            {
            if (flags & DP_IPG_F1)
                p_error (MULT_OPTION, "f1");

            flags |= DP_IPG_F1;

            el_f1 = tsc_eval_on_off_to_bool ();
            opt_num++;
            }

        else if (found_id ("f2"))
            {
            if (flags & DP_IPG_F2)
                p_error (MULT_OPTION, "f2");

            flags |= DP_IPG_F2;

            el_f2 = tsc_eval_on_off_to_bool ();
            opt_num++;
            }

        else if (found_id ("f3"))
            {
            if (flags & DP_IPG_F3)
                p_error (MULT_OPTION, "f3");

            flags |= DP_IPG_F3;

            el_f3 = tsc_eval_on_off_to_bool ();
            opt_num++;
            }

        else if (found_id ("sync_flag"))
            {
            if (flags & DP_IPG_SYNC_FLAG)
                p_error (MULT_OPTION, "sync_flag");

            flags |= DP_IPG_SYNC_FLAG;

            el_sync = tsc_eval_on_off_to_bool ();
            opt_num++;
            }

        else if (found_id ("ipg"))
            {
            if (flags == (WORD) 0)
                p_error (MISSING_TOK, "ipg", "'f1', 'f2', 'f3' or 'sync_flag'");

            el_flags = tsc_fill_int_el (ST_WORD, flags);

            tsc_append_el (&el_flags, el_f1);
            tsc_append_el (&el_flags, el_f2);
            tsc_append_el (&el_flags, el_f3);
            tsc_append_el (&el_flags, el_sync);

            tsc_build_and_append_fp (&fp_flags, opcode, el_flags);

            fp_chan = dp_parse_chan (DP_IPG_BD);

            tsc_append_fp (&fp_flags, fp_chan);

            need_id ("flag");

            /*
             *  Restart the flag loop since we have found the beginning of a 
             *      new "ipg <ch_expr> flag ..." clause.
             */

            goto restart_loop;
            }

        else 
            {
            if (flags == (WORD) 0)
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'f1', 'f2', 'f3' or 'sync_flag'");

            txt_buf[0]  = '\0';    // gnu wants ascii 0, not NULL
            err_msg     = txt_buf;
            count       = 0;
            sprintf (err_msg, "%s", "'ipg'");

            for (i = 0, mask = 1; i < DP_NUM_IPG_FLAGS; i++, mask <<= 1)
                {
                if ((flags & mask) == 0)
                    {
                    switch (mask) 
                        {
                        case DP_IPG_F1:
                            if (count == 0)
                                strcat (err_msg, ", ");
                            strcat (err_msg, "'f1'");
                            count++;
                            break;
        
                         case DP_IPG_F2:
                             if (count == 0)
                               strcat (err_msg, ", ");
                            strcat (err_msg, "'f2'");
                            count++;
                            break;
        
                        case DP_IPG_F3:
                            if (count == 0)
                                strcat (err_msg, ", ");
                            strcat (err_msg, "'f3'");
                            count++;
                            break;
        
                        case DP_IPG_SYNC_FLAG:
                            if (count == 0)
                                strcat (err_msg, ", ");
                            strcat (err_msg, "'sync_flag'");
                            count++;
                            break;
                        }

                    if (count == (DP_NUM_IPG_FLAGS - opt_num))
                        i = DP_NUM_IPG_FLAGS;

                    else if (count == (DP_NUM_IPG_FLAGS - opt_num - 1))
                        strcat (err_msg, ", or ");

                    else
                        strcat (err_msg, ", ");
                    } 
                }

            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), err_msg);
            }

        } while (found (O_COMMA));


    el_flags = tsc_fill_int_el (ST_WORD, flags);

    tsc_append_el (&el_flags, el_f1);
    tsc_append_el (&el_flags, el_f2);
    tsc_append_el (&el_flags, el_f3);
    tsc_append_el (&el_flags, el_sync);

    tsc_build_and_append_fp (&fp_flags, opcode, el_flags);

    return (fp_flags);
    }

 
/*-h- E_LIST *dp_parse_word_set (max_set_size) .................................
 *
 *      WORD    max_set_size       - maximum allowed set size.
 *
 * NOTE: It parses a "<word_expr>/<set_expr>" with maximum set size acceptable
 *       equal to "max_set_size" and returns a linked list of expression lists
 *       that contains at least 3 WORD's: FIRST WORD has the type (word_type or
 *       set_type), if word_type then SECOND WORD has the data and THIRD WORD
 *       and beyond is NULL, if set_type then SECOND WORD is the set_size and
 *       THIRD WORD and beyond the set elements on a WORD boundary.
 *
 *       PLEASE DO NOT USE hard coded numbers for "max_set_size" when this
 *       routine is called. Define WORD size constants in an include file.
 *..............................................................................
 */

EXPORT E_LIST *dp_parse_word_set (WORD    max_set_size)
    {
    WORD     i;
    WORD     set_len;   /* Number of words needed to contain the set elements */
    E_LIST  *el_list;
    E_LIST  *el_tmp;

    el_list = el_tmp = (E_LIST *)NULL;

    el_tmp = tsc_get_el (set_word_typ, DEFAULT_TC);

    switch (el_tmp->expr->typ.base_typ) 
        {
        case ST_WORD:
            el_list = tsc_fill_int_el (ST_WORD, TM_WORD);

            /* Fill with WORD ZERO as many expression lists as the "set_len"
             */
            set_len = (( max_set_size & SET_SIZE ) + 15) / 16 ;

            for (i = 0; i < set_len; i++)  // gnu wants 0, not NULL
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, 0);

            tsc_append_el (&el_list, el_tmp);
            break;

        case ST_SET:
            el_list = tsc_fill_int_el (ST_WORD, TM_SET);

            if (el_tmp->expr->e_type == X_SETCON)
                {
                if (el_tmp->expr->value.vals.set.setlen > max_set_size)
                    p_error (GENERIC,
                      "Set too large. Called from dp_parse_word_set()");
                else
                    el_tmp->size = max_set_size;
                }
            else
                el_tmp->size = max_set_size;

            tsc_append_el (&el_list, el_tmp);
            break;
        }
       
    return (el_list);
    }

 
/*-h- E_LIST *dp_parse_word_set_special (max_set_size) .........................
 *
 *      WORD    max_set_size       - maximum allowed set size.
 *
 * NOTE: It parses a "<word_expr>/<set_expr>" with maximum set size acceptable
 *       equal to "max_set_size" and returns a linked list of expression lists
 *       that contains at least 2 WORD's: FIRST WORD has the set size which is
 *       zero if word_type, then SECOND WORD has the data if word_type and THIRD
 *       and beyond are NULL, if set_type then SECOND WORD and beyond the set
 *       elements on WORD boundary occupying as many words as max_set_size+15/16
 *
 *       PLEASE DO NOT USE hard coded numbers for "max_set_size" when this
 *       routine is called. Define WORD size constants in an include file.
 *..............................................................................
 */

EXPORT E_LIST *dp_parse_word_set_special (WORD    max_set_size)
    {
    WORD     i;
    WORD     set_len;   /* Number of words needed to contain the set elements */
    E_LIST  *el_list;
    E_LIST  *el_tmp;

    el_list = el_tmp = (E_LIST *)NULL;

    el_tmp = tsc_get_el (set_word_typ, DEFAULT_TC);

    switch (el_tmp->expr->typ.base_typ) 
        {
        case ST_WORD:
            el_list = tsc_fill_int_el (ST_WORD, NO);

            /* Append the E_LIST with the WORD data.
             */
            tsc_append_el (&el_list, el_tmp);

            /* Fill with WORD ZERO as many E_LISTs as "max_set_size+15/16 - 1"
             */
            set_len = ((( max_set_size & SET_SIZE ) + 15) / 16) - 1 ;

            for (i = 0; i < set_len; i++)
                tsc_fill_and_append_int_el (&el_tmp, ST_WORD, NO);

            break;

        case ST_SET:
            if (el_tmp->expr->e_type == X_SETCON)
                {
                if (el_tmp->expr->value.vals.set.setlen > max_set_size)
                    p_error (GENERIC,
                      "Set too large. Called from dp_parse_word_set()");

                el_tmp->size = (LCOUNT) el_tmp->expr->value.vals.set.setlen;
                }
            else
                el_tmp->size = (LCOUNT) max_set_size;

            el_list = el_tmp;
            break;
        }
       
    return (el_list);
    }

 
/*-h- E_LIST *dp_parse_set (max_set_size) ......................................
 *
 *      WORD    max_set_size       - maximum allowed set size.
 *
 * NOTE: It parses a "<set_expr>" with maximum set size acceptable up to
 *       "max_set_size", and returns an expression list containing at least 2
 *       WORD's: the FIRST is the set_size and SECOND and beyond the elements.
 *
 *       PLEASE DO NOT USE hard coded numbers for "max_set_size" when this
 *       routine is called. Define WORD size constants in an include file.
 *..............................................................................
 */

EXPORT E_LIST *dp_parse_set (WORD    max_set_size)
    {
    E_LIST  *el_list;

    el_list = (E_LIST *)NULL;

    el_list = tsc_get_el (set_typ, DEFAULT_TC);

    switch (el_list->expr->typ.base_typ) 
        {
        case ST_SET:
            if (el_list->expr->e_type == X_SETCON)
                {
                if (el_list->expr->value.vals.set.setlen > max_set_size)
                    p_error (GENERIC,
                      "Set too large. Called from dp_parse_set()");
                else
                    el_list->size = max_set_size;
                }
            else
                el_list->size = max_set_size;
            break;

        default:
            p_error (GENERIC,
            "Wrong Data Type, SET expected; 'Called from dp_parse_set()'");
            break;
        }
       
    return (el_list);
    }

 
/*-h- E_TERM *convert_int_to_set (expr) ........................................
 *
 *  Converts an integer expression (16 or 32 bits signed or unsigned) to a set.
 *  Accepts a pointer to the input E_TERM and returns a pointer to an E_TERM.
 *
 *  NOTE:   By placing the first "arg" group in a "FOR" loop this routine can
 *          be more general and generate a set from a linked list of expressions
 *
 *  REVISION HISTORY:  
 *  11-May-90   ALEX    Introduced this routine to help the PM for the Bi-
 *                      directional lines, in the MUX_HEADS project.
 *..............................................................................
 */

EXPORT E_TERM *convert_int_to_set (E_TERM *expr)
    {


    ARG_LIST    *arg;
    PROC        *func;
    E_TERM      *term;
    COUNT        arg_count = NO;

    /* Build the set tree (function call to F_BUILD_SET)
     */ 
    func = (PROC *) calloc (1, sizeof(PROC));

    term = tree (FUNC_CALL, curval.pos, (E_TERM *)NULL, (E_TERM *)NULL);
    term->value.vals.func = func;
    func->proc_no = F_BUILD_SET; 

    /* Build the argument list for the function call.
     */ 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = cast_expression (integer_typ, expr, CAST_NUMERIC);    
    arg_count = 1;

    arg->next = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->next->is_xpr = YES; 
    arg->next->arg.xpr = fill_int_expr (ST_INTEGER, arg_count); 

    func->args = arg;

    term->typ.base_typ = ST_SET; 
    term->typ.dim = (DIM_LIST *)NULL;

    return (term);
    }

