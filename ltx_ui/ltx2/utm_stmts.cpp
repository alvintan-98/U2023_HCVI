/* utm_stmts.c - Parser for LTX2 User TM test statements. 
 */ 
/*  
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 */

/*
 *  Revision History:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  17-May-94	bsa	made some minor changes to make the gnu compiler happy.
 *  02-Mar-94   alski   Changed new_lcalloc to calloc.
 *  15-Feb-94   alski   Fixed some casting problems with NULL.
 *  14-Oct-92   tga     Fixed "clear utm instructions for timer interrupt" by substituting 
 *                          NULL for el1 in the fill_fp (...). The new function for opcode 
 *                          UTM_CLR_TMR_INT (24-Mar-92 rev) does not require a list. (spr #3308).
 *  24-Mar-92   FLB     Changed routine get_utm_at_opt to indicate that async was
 *                          present via YES and not present via NO.
 *                          Also changed to new opcode for timer interrupt.
 *                          Removed extra YES/NO from event action packet.
 *                      Also swapped to using new opcodes UTM_ENB_TMR_INT and 
 *                          UTM_CLR_TMR_INT so that the UTM can detect program errors.
 *	05-Nov-91   judd    ANSI Task Force
 *      06-Dec-90   EYM     Converted into ANSI
 *      09-Oct-90   JHP     changed size of txt_buf in utm_option_err to 
 *                          MAX_ERR_SIZE
 *      18-Jan-89   DAW     Fixed bug with 'set utm tm var to true'. 
 *      18-Jan-89   DAW     Fixed bug with 'set utm tm var to ...' and 
 *                              'set utm hardware register to ...' literal type.
 *      12-Sep-88   DAW     Fixed opcode for utm_start_stmts.
 *                          Fixed opcode for utm_end_stmts.
 *      29-Aug-88   DAW     Fixed bug with 'dump hardware regs' using 
 *                              'dump tm regs' opcode.
 *      25-Aug-88   DAW     Fixed bug with calling fill_int_elist for floats.
 *      24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *                          Added singe quotes around all 'end of line' error
 *                              messages.
 *      22-Aug-88   DAW     Fixed bug with initialize hardware reg table size.
 *      19-Aug-88   DAW     Fixed bug with set debug flag.
 *      17-Aug-88   DAW     Added Syntax documentation to 'get' subroutines.
 *      12-Aug-88   DAW     Added Syntax documentation.
 *      26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *      24-Jul-88   DAW     Added utm_dump_stmts (s).
 *      23-Jul-88   DAW     Added utm_stop_stmts (s).
 *                          Added 'async' options to get_utm_at_opt ().
 *      22-Jul-88   DAW     Added new timer functions.
 *      17-Jul-88   DAW     Added new clear, set, and intialize options.
 *      15-Jul-88   DAW     Added utm_option_error () and calls to it.
 *      14-Jul-88   DAW     Added get_utm_for_opt () and calls to it in 
 *                              utm_set_stmts () and utm_move_stmts ().
 *                          Split get_utm_opt () into get_utm_opt () and
 *                              get_utm_at_opt () and fixed calls to them.
 *      13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                              because the device number is no longer a 
 *                              parameter to be passed to these routines.
 *      12-Jul-88   DAW     Changed utm_read_stmts (s, dev) to 
 *                              utm_read_stmts (s).
 *                          Fixed utm_set_stmts to check for bad options.
 *      11-Jul-88   DAW     Fixed get_utm_op2 so that it does error checking.
 *                          Added get_utm_op1 ().
#include <util/ltx_trans_path.h>
 *      24-Jun-88   DAW     Changed #include <ltx_std.h> to "include/ltx_std.h".
 *      23-Jun-88   DAW     Changed utm_set_stmts (s, dev_code) to 
 *                              utm_set_stmts (s) and fixed it so it now uses
 *                              get_utm_dst (), handling all dst cases. 
 *      10-Jun-88   DAW     Cleaned up code and routine headers. 
 *                          Added utm_init_stmts (s).
 *      12-May-88   DAW     Added Header.
 *                          Changed utm_clear_stmts (s, dev) to 
 *                              utm_clr_stmts (s) since dev wasn't used.
 */ 

#include <stdlib.h>

#include "include/utm_stmts.h"

#include "include/ltx2.h"
#include "include/lex.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/heap.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/expr.h"
#include "include/ltx2_debug.h"
#include "include/gen_lib.h"
#include "include/t_stmts_util.h"

#include "include/symbol.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/saps.h"
#include "include/utm_fcttab.h"
#include "include/bif.h"


/*-h-   FP_LIST *get_utm_src () ................................................
 *                                                                             :
 *      Get_utm_src returns a function packet containing code for a            :
 *      source phrase in the utm syntax                                        :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *get_utm_src (void)
    {
    E_LIST  *el;
    FP_LIST *fp;


    fp = (FP_LIST *)NULL;

    /*
     *  ... :   w_adr <lexpr> ... ;
     */

    if (found_id ("w_adr"))
        {
        el  = get_elist (long_typ);
        fp  = fill_fp (UTM_SRC_WADR, el);
        }

    /*
     *  ... :   l_adr <lexpr> ... ;
     */

    else if (found_id ("l_adr"))
        {
        el  = get_elist (long_typ);
        fp  =fill_fp (UTM_SRC_LADR, el) ;
        }

    /*
     *  ... :   f_adr <lexpr> ... ;
     */

    else if (found_id ("f_adr"))
        {
        el  = get_elist (long_typ);
        fp  = fill_fp (UTM_SRC_FADR, el);
        }

    /*
     *  ... :   tm var <wexpr> ... ;
     */

    else if (found_id ("tm"))
        {
        need_id ("var");

        el  = get_elist (word_typ);
        fp  = fill_fp (UTM_SRC_TM_VAR, el);
        }

    /*
     *  ... :   shadow register <wexpr> ... ;
     */

    else if (found_id ("shadow"))
        {
        need_id ("register");

        el  = get_elist (word_typ);
        fp  = fill_fp (UTM_SRC_SHDW_REG, el);
        }

    /*
     *  ... :   stored shadow register <wexpr> ... ;
     */

    else if (found_id ("stored"))
        {
        need_id ("shadow");
        need_id ("register");

        el  = get_elist (word_typ);
        fp  = fill_fp (UTM_SRC_ST_SHDW_REG, el);
        }

    /*
     *  ... :   timer [secs] ... ;
     */

    else if (found_id ("timer"))
        {
        if (found_id ("secs"))      /* Data type is a float, set flag to 3  */
            el  = fill_int_elist (ST_WORD, 3);

        else
            el  = fill_int_elist (ST_WORD, 2);

        fp  = fill_fp (UTM_SRC_TMR, el);
        }

    return (fp);
    }


/*-h-   FP_LIST *get_utm_dst () ................................................
 *                                                                             :
 *      Get_utm_dst returns a function packet containing code for a            :
 *      destination phrase in the utm syntax                                   :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *get_utm_dst (void)
    { 
    E_LIST  *el;
    FP_LIST *fp;


    fp = (FP_LIST *)NULL;

    /*
     *  ... :   w_adr <lexpr> ... ;
     */

    if (found_id ("w_adr"))
        {
        el  = get_elist (long_typ);
        fp  = fill_fp (UTM_DEST_WADR, el);
        }

    /*
     *  ... :   l_adr <lexpr> ... ;
     */

    else if (found_id ("l_adr"))
        {
        el  = get_elist (long_typ);
        fp  = fill_fp (UTM_DEST_LADR, el);
        }

    /*
     *  ... :   f_adr <lexpr> ... ;
     */

    else if (found_id ("f_adr"))
        {
        el  = get_elist (long_typ);
        fp  = fill_fp (UTM_DEST_FADR, el);
        }

    /*
     *  ... :   tm var <wexpr> ... ;
     */

    else if (found_id ("tm"))
        {
        need_id ("var");

        el  = get_elist (word_typ);
        fp  = fill_fp (UTM_DEST_TM_VAR, el);
        }

    /*
     *  ... :   hardware register <wexpr> ... ;
     */

    else if (found_id ("hardware"))
        {
        need_id ("register");

        el  = get_elist (word_typ);
        fp  = fill_fp (UTM_DEST_HW_REG, el);
        }

    /*
     *  ... :   timer [secs] ... ;
     */

    else if (found_id ("timer"))
        {
        if (found_id ("secs"))      /* Data type is a float, set flag to 3  */
            el  = fill_int_elist (ST_WORD, 3);

        else
            el  = fill_int_elist (ST_WORD, 2);

        fp  = fill_fp (UTM_DEST_TMR, el);
        }

    return (fp);
    }

/*-h-   FP_LIST *get_utm_op2 () ................................................
 *                                                                             :
 *      Get_utm_op2 returns a function packet containing the opcode            :
 *      for a utm two operand arithmetic operator.                             :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *get_utm_op2 (void)
    {
    FP_LIST *fp;

    /*
     *  ... :   plus ... ;
     */

    if (found_id ("plus"))
        fp  = fill_fp (UTM_PLUS, (E_LIST *)NULL);

    /*
     *  ... :   minus ... ;
     */

    else if (found_id ("minus"))
        fp  = fill_fp (UTM_MINUS2, (E_LIST *)NULL);

    /*
     *  ... :   times ... ;
     */

    else if (found_id ("times"))
        fp  = fill_fp (UTM_TIMES, (E_LIST *)NULL);

    /*
     *  ... :   divided by ... ;
     */

    else if (found_id ("divided"))
        {
        need (K_BY);

        fp  = fill_fp (UTM_DIVIDE, (E_LIST *)NULL);
        }

    /*
     *  ... :   modulo ... ;
     */

    else if (found_id ("modulo"))
        fp  = fill_fp (UTM_MOD, (E_LIST *)NULL);

    /*
     *  ... :   bitwise or/xor/and ... ;
     */

    else if (found_id ("bitwise"))
        {
        if (found (K_OR))
            fp  = fill_fp (UTM_OR, (E_LIST *)NULL);

        else if (found (K_XOR))
            fp  = fill_fp (UTM_XOR, (E_LIST *)NULL);

        else if (found (K_AND))
            fp  = fill_fp (UTM_AND, (E_LIST *)NULL);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'or', 'xor', or 'and'");
        }
    
    /*
     *  ... :   rotate left/right ... ;
     */

    else if (found_id ("rotate"))
        {
        if (found_id ("left"))
            fp  = fill_fp (UTM_ROTATE_LT, (E_LIST *)NULL);

        else if (found_id ("right"))
            fp  = fill_fp (UTM_ROTATE_RT, (E_LIST *)NULL);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'right' or 'left'");
        }   

    /*
     *  ... :   shift left/right ... ;
     */

    else if (found_id ("shift"))
        {
        if (found_id ("left"))
            fp  = fill_fp (UTM_SHIFT_LT, (E_LIST *)NULL);

        else if (found_id ("right"))
            fp  = fill_fp (UTM_SHIFT_RT, (E_LIST *)NULL);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'right' or 'left'");
        }   

    /*
     *  ... :   greater [or equals] ... ;
     */

    else if (found_id ("greater"))
        {
        if (found (K_OR))
            {
            need_id ("equals");

            fp  = fill_fp (UTM_GRT_EQL, (E_LIST *)NULL);
            }

        else    
            fp  = fill_fp (UTM_GREATER, (E_LIST *)NULL);
        }

    /*
     *  ... :   less [or equals] ... ;
     */

    else if (found_id ("less"))
        {
        if (found (K_OR))
            {
            need_id ("equals");

            fp  = fill_fp (UTM_LESS_EQL, (E_LIST *)NULL);
            }

        else    
            fp  = fill_fp (UTM_LESS, (E_LIST *)NULL);
        }

    /*
     *  ... :   equals ... ;
     */

    else if (found_id ("equals"))
        fp  = fill_fp (UTM_EQUALS, (E_LIST *)NULL);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "utm two operand math operator"); 

    return (fp);
    }   

/*-h-   FP_LIST *get_utm_op1 () ................................................
 *                                                                             :
 *      Get_utm_op1 returns a function packet containing the opcode            :
 *      for a utm single operand arithmetic operator.                          :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *get_utm_op1 (void)
    {
    FP_LIST *fp;


    /*
     *  ... :   not ... ;
     */

    if (found (K_NOT))
        fp  = fill_fp (UTM_NOT, (E_LIST *)NULL);

    /*
     *  ... :   minus ... ;
     */

    else if (found_id ("minus"))
        fp  = fill_fp (UTM_MINUS1, (E_LIST *)NULL);

    /*
     *  ... :   word ... ;
     */

    else if (found (K_WORD))
        fp  = fill_fp (UTM_WORD_CAST, (E_LIST *)NULL);

    /*
     *  ... :   lword ... ;
     */

    else if (found (K_UNSIGNED))
        fp  = fill_fp (UTM_LWORD_CAST, (E_LIST *)NULL);

    /*
     *  ... :   integer ... ;
     */

    else if (found (K_INTEGER))
        fp  = fill_fp (UTM_INTEGER_CAST, (E_LIST *)NULL);

    /*
     *  ... :   float ... ;
     */

    else if (found (K_FLOAT))
        fp  = fill_fp (UTM_FLOAT_CAST, (E_LIST *)NULL);

    /*
     *  ... :   boolean ... ;
     */

    else if (found (K_BOOLEAN))
        fp  = fill_fp (UTM_BOOLEAN_CAST, (E_LIST *)NULL);

    else   
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "utm single operand math operator");

    return (fp);
    }   

/*-h-   FP_LIST *get_utm_opt () ................................................
 *                                                                             :
 *      Get_utm_opt returns a function packet containing code for a utm 'if'   :
 *      or 'while' option clause or NULL if there is none.                     :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *get_utm_opt (void)
    {
    WORD    bool_ans;
    E_LIST  *el;
    FP_LIST *fp;


    fp = (FP_LIST *)NULL;
    
    /*
     *  ... :   while [not] tm var <wexpr> ... ;
     */

    if (found (K_WHILE))
        {
        bool_ans = NO;

        if (found (K_NOT))
            bool_ans = YES;

        if (found_id ("tm"))
            {
            need_id ("var");

            el          = get_elist (word_typ);
            el->next    = fill_int_elist (ST_WORD, bool_ans);
            fp          = fill_fp (UTM_WHILE_TM_VAR, el);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'not', or 'tm'");
        }

    /*
     *  ... :   if [not] tm var <wexpr> ... ;
     */

    else if (found (K_IF))
        {
        bool_ans = NO;

        if (found (K_NOT))
            bool_ans = YES;

        if (found_id ("tm"))
            {
            need_id ("var");

            el          = get_elist (word_typ);
            el->next    = fill_int_elist (ST_WORD, bool_ans);
            fp          = fill_fp (UTM_IF_TM_VAR, el);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'not', or 'tm'");
        }

    return (fp);
    }

/*-h-   FP_LIST *get_utm_at_opt () .............................................
 *                                                                             :
 *      Get_utm_opt2 returns a function packet containing code for a valid     :
 *      utm 'at' option clause or NULL if there is none.                       :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *get_utm_at_opt (void)
    {
    E_LIST  *el;
    FP_LIST *fp;


    fp = (FP_LIST *)NULL;

    /*
     *  ... :   at async/interrupt/timer/event/state ... ;
     */

    if (found (K_AT))
        {
        if (found_id ("async"))
            {
            /*
             *  ... AT ASYNC:   interrupt <wexpr> ... ;
             */

            if (found (K_INTERRUPT))
                {
                el          = fill_int_elist (ST_WORD, YES);
                el->next    = get_elist (word_typ);
                fp          = fill_fp (UTM_ST_AP_INT, el);
                }

            /*
             *  ... AT ASYNC:   timer interrupt ... ;
             */

            else if (found_id ("timer"))
                {
                need (K_INTERRUPT);

                el          = fill_int_elist (ST_WORD, YES);
                fp          = fill_fp (UTM_ST_AP_TMR_INT, el);
                }

            /*
             *  ... AT ASYNC:   event <wexpr> ... ;
             */

            else if (found_id ("event"))
                {
                el          = fill_int_elist (ST_WORD, YES);
                el->next    = get_elist (word_typ);

                fp  = fill_fp (UNUSED, el);  /* OUCH - need opcode   */
                }

            else 
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'interrupt', 'timer', or 'event'");
            }

        /*
         *  ... AT:     interrupt <wexpr> ... ;
         */

        else if (found (K_INTERRUPT))
            {
            el          = fill_int_elist (ST_WORD, NO);
            el->next    = get_elist (word_typ);
            fp          = fill_fp (UTM_ST_AP_INT, el);
            }
        /*
         *  ... AT:     timer interrupt ... ;
         */


        else if (found_id ("timer"))
            {
            need (K_INTERRUPT);

            el          = fill_int_elist (ST_WORD, NO);
            fp          = fill_fp (UTM_ST_AP_TMR_INT, el);
            }

        /*
         *  ... AT:     event <wexpr> ... ;
         */

        else if (found_id ("event"))
            {
            el  = get_elist (word_typ);
            fp  = fill_fp (TM_EV_PREPARE_TO, el);
            }

        /*
         *  ... AT:     state load <wexpr> ... ;
         */

        else if (found_id ("state"))
            {
            need (K_LOAD);
            fp  = fill_fp (UTM_ST_AP_ST_LD, (E_LIST *)NULL);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'async', 'interrupt', 'timer', 'event', or 'state'");
        }

    return (fp);
    }

/*-f-   FP_LIST *get_utm_for_opt () ............................................
 *                                                                             :
 *      Get_utm_for_opt returns a function packet containing code for the      :
 *      utm 'for' option clause or NULL if there is none.                      :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *get_utm_for_opt ()
    {
    E_LIST  *el;
    FP_LIST *fp;
    LCOUNT  fp_opcode;

                    
    fp = (FP_LIST *)NULL;

    /*
     *  ... :   for [tm var] <wexpr> times [with <fexpr> intervals] ... ;
     */

    if (found (K_FOR))
        {
        if (found_id ("tm"))
            {
            need_id ("var");
            fp_opcode = UTM_FOR_TM_VAR;
            }
        
        else
            fp_opcode = UTM_FOR_N;

        el = get_elist (word_typ);  /* get N or TM_VAR #    */
        need_id ("times");
        
        /*
         *  ... FOR [TM VAR] <WEXPR> TIMES:     [with <fexpr> intervals] ... ;
         */

        if (found_id ("with"))
            {
            el->next = get_elist (float_typ);
            need_id ("intervals");
            }

        else
            el->next = fill_flt_elist (ST_FLOAT, 0.0);

        fp  = fill_fp (fp_opcode, el);
        }

    return (fp);
    }

/*-h-   VOID utm_option_error (fp_at, fp_opt, fp_for, for_bool, opt_txt) .......
 *                                                                             :
 *      FP_LIST     *fp_at;         - 'at' options function packet             :
 *      FP_LIST     *fp_opt;        - utm options function packet              :
 *      FP_LIST     *fp_for;        - 'for' options function packet            :
 *      BOOL        for_bool;       - bool to indicate if fp_for is valid      :
 *      TEXT        *opt_txt;       - text for nonstandard options             :
 *                                                                             :
 *      Utm_opt_error tests option function packets to determine correct error :
 *      message to send to user -- never returns to calling routine.           :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_option_error (FP_LIST *fp_at, FP_LIST *fp_opt, FP_LIST *fp_for, BOOL for_bool, const char *opt_txt)
    { 
    TEXT    txt_buf[MAX_ERR_SIZE];

    
    if ((fp_at != NULL) && (*opt_txt == '\0'))
        sprintf (txt_buf, "%s", "'end of line'");

    if ((fp_at != NULL))
        sprintf (txt_buf, "%s, or %s", opt_txt, "'end of line'");

    else if (fp_opt != NULL)
        sprintf (txt_buf, "%s%s", opt_txt, "'at', or 'end of line'");

    else if (for_bool && (fp_for != NULL))
        {
        /*
         *  Test for 'with' clause 
         */

        if (fp_for->elist->next->expr->value.vals.val != (LWORD) NULL) 
            sprintf (txt_buf, "%s%s", opt_txt,
                        "'while', 'if', 'at', or 'end of line'");
        else 
            sprintf (txt_buf, "%s%s", opt_txt,
                        "'with', 'while', 'if', 'at', or 'end of line'");
        }

    else if (for_bool)
        sprintf (txt_buf, "%s%s", opt_txt,
                    "'for', 'while', 'if', 'at', or 'end of line'");

    else
        sprintf (txt_buf, "%s%s", opt_txt,
                    "'while', 'if', 'at', or 'end of line'");

    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), txt_buf);
    }

/*-p-***************************************************************************
 *                          UTM SET INSTRUCTIONS                               *
 *******************************************************************************
 */

/*-h-   VOID utm_set_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set utmx ..." test statement and returns it                  :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_set_stmts (STMT    *s)
    {

    E_LIST  *el1;
    E_LIST  *el2;
    E_LIST  *el3;
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_dst;
    FP_LIST *fp_for;
    FP_LIST *fp_opt;
    BOOL    loop_bool;
    WORD    opcode;
    TEXT    opt_txt[64];
    WORD    type;


    fp_for  = (FP_LIST *)NULL;
    fp_opt  = (FP_LIST *)NULL;
    fp_at   = (FP_LIST *)NULL;

    /*
     *  SET UTM:    <utm dest> ... ;
     */

    if ( (fp_dst = get_utm_dst ()) )
        {
        el1 = fp_dst->elist;

        /*
         *  SET UTM <UTM DEST>:     equal to ... ;
         */

        if (found_id ("equal"))
            utm_math_stmts (s, fp_dst);

        /*
         *  SET UTM <UTM DEST>:     to ... ;
         */

        else if (found (K_TO))
            {
            switch (fp_dst->opcode)
                {
                /*
                 *  SET UTM W_ADR <LEXPR> TO:   <wexpr> <for_opt> <utm_opt> ;
                 */

                case UTM_DEST_WADR:
                    el1->next       = (E_LIST *) calloc (1, sizeof (E_LIST)); 
                    el1->next->expr = get_expr (wd_array_typ, SCALAR+ANY_ARRAY); 
        
                    if (el1->next->expr->typ.dim)
                        opcode  = UTM_SET_ARR;
        
                    else   
                        opcode  = TM_SET_WORD;

                    fp      = fill_fp (opcode, el1);
                    fp_for  = get_utm_for_opt ();
                    fp_opt  = get_utm_opt ();
                    fp_at   = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp, 
                                    fp_end);
                    break;

                /*
                 *  SET UTM L_ADR <LEXPR> TO:   <lexpr> <for_opt> <utm_opt> ;
                 */

                case UTM_DEST_LADR:
                    el1->next   = get_elist (long_typ);
                    fp          = fill_fp (TM_SET_LWORD, el1);
                    fp_for      = get_utm_for_opt ();
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp,
                                    fp_end);
                    break;

                /*
                 *  SET UTM F_ADR <LEXPR> TO:   <fexpr> <for_opt> <utm_opt> ;
                 */

                case UTM_DEST_FADR:
                    el1->next   = get_elist (float_typ);
                    fp          = fill_fp (TM_SET_FLOAT, el1);
                    fp_for      = get_utm_for_opt ();
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp, 
                                    fp_end);
                    break;

                /*
                 *  SET UTM TM VAR <WEXPR> TO:  <expr> <for_opt> <utm_opt> ;
                 */

                case UTM_DEST_TM_VAR:
                    el2 = get_elist (num_bool_typ);
    
                    if (el2->expr->typ.base_typ == ST_WORD) 
                        {
                        type = 1;

                        if (is_const (el2->expr->e_type))
                            type = 6;
                        }   
    
                    else if (el2->expr->typ.base_typ == ST_LWORD) 
                        {
                        type = 2;

                        if (is_const (el2->expr->e_type))
                            type = 6;
                        }   
    
                    else if (el2->expr->typ.base_typ == ST_FLOAT) 
                        type = 3;
    
                    else if (el2->expr->typ.base_typ == ST_INTEGER)
                        {
                        type = 4;

                        if (is_const (el2->expr->e_type))
                            type = 6;
                        }
    
                    else if (el2->expr->typ.base_typ == ST_BOOLEAN) 
                        type = 5;
    
                    else
                        p_error (WRONG_TYPE, d_find_type (el2->expr->typ.base_typ),
                                 "numeric or boolean");
    
                    el3         = fill_int_elist (ST_WORD, type);
                    el1->next   = el3;
                    el3->next   = el2;
                    fp          = fill_fp (UTM_SET_TM_VAR, el1);
                    fp_for      = get_utm_for_opt ();
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp,
                                    fp_end);
                    break;

                /*
                 *  SET UTM HARDWARE REGISTER <WEXPR> TO:   <int expr> <for_opt> 
                 *          <utm_opt> ;
                 */

                case UTM_DEST_HW_REG:
                    el2 = get_elist (int_typ);

                    if (el2->expr->typ.base_typ == ST_WORD)
                        el3 = fill_int_elist (ST_WORD, 1);
    
                    else if (el2->expr->typ.base_typ == ST_LWORD)
                        el3 = fill_int_elist (ST_WORD, 2);

                    else if (el2->expr->e_type == L_ICON)
                        el3 = fill_int_elist (ST_WORD, 6);

                    else
                        p_error (WRONG_TYPE, d_find_type (el2->expr->typ.base_typ), 
                                 "'WORD' or 'LWORD'");
                        
                    el1->next   = el3;
                    el3->next   = el2;
                    el2->next   = 0;
                    fp          = fill_fp (UTM_SET_HW_REG, el1);
                    fp_for      = get_utm_for_opt ();
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp,
                                    fp_end);
                    break;

                /*
                 *  ... TIMER [SECS] TO:  <lexpr>/<fexpr> <for_opt> <utm_opt> ;
                 */

                case UTM_DEST_TMR:
                    if (el1->expr->value.vals.val == 3)    /* Test for <expr> type */
                        el1->next = get_elist (float_typ);

                    else
                        el1->next = get_elist (long_typ);

                    fp          = fill_fp (UTM_SET_TMR, el1);
                    fp_for      = get_utm_for_opt ();
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();

                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

                    fill_ap_wrt (s, 6, fp_dev, fp_at, fp_opt, fp_for, fp,
                                    fp_end);
                     break;
                }
            }    

        /*
         *  SET UTM <UTM DEST>: ... ;   -- Special cases for timer and tm vars.
         */

        else switch (fp_dst->opcode)
            {
            /*
             * SET UTM TM VAR <WEXPR>:  type to <type idenifier> ;
             */

            case UTM_DEST_TM_VAR:
                if (found_id ("type"))
                    {
                    need (K_TO);
                    if (found (K_WORD))
                        type = 1;
    
                    else if (found (K_UNSIGNED))
                        type = 2;
    
                    else if (found (K_FLOAT))
                        type = 3;
    
                    else if (found (K_INTEGER))
                        type = 4;
    
                    else if (found (K_BOOLEAN))
                        type = 5;
    
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'word', 'lword', 'float', 'integer', or 'boolean'");
        
                    el1->next   = fill_int_elist (ST_WORD, type);
                    fp          = fill_fp (UTM_TM_VAR_INIT, el1);
    
                    fill_ap_wrt (s, 4, fp_dev, fp_opt, fp, fp_end);
                    }
   
                else   
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                "'type', 'equal', or 'to'");
                break;

            /*
             *  SET UTM TIMER:  interrupt/function ... ;
             */

            case UTM_DEST_TMR:
                /*
                 *  ... TIMER:  interrupt enable on/off/'to <bool>' <utm_opt> ;
                 */

                if (found (K_INTERRUPT))
                    {
                    need (K_ENABLE);
            
                    if (found_id ("on"))
                        el2 = fill_int_elist (ST_WORD, YES);
            
                    else if (found_id ("off"))   
                        el2 = fill_int_elist (ST_WORD, NO);
            
                    else if (found (K_TO))   
                        el2 = get_elist (bool_typ);
            
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'on', 'off', or 'to <bool_expr>'");
            
                    fp          = fill_fp (UTM_ENB_TMR_INT, el2);
                    fp_opt      = get_utm_opt ();
                    fp_at       = get_utm_at_opt ();
            
                    if (!found (L_EOL))
                        utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

                    fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
                    }

                /*
                 *  SET UTM TIMER:  function to ... ;
                 */

                else if (found (K_FUNCTION))
                    {
                    need (K_TO);
            
                    /*
                     *  SET UTM TIMER FUNCTION TO:  watchdog ... ;
                     */

                    if (found_id ("watchdog"))
                        {
                        /*
                         *  ... TO WATCHDOG: with timeout <fexpr> <utm_opt> ;
                         */

                        if (found_id ("with"))
                            {
                            need_id ("timeout");
                            el1 = get_elist (float_typ);
                            sprintf (opt_txt, "%s", "");
                            }
            
                        /*
                         *  SET UTM TIMER FUNCTION TO WATCHDOG <utm_opt> ;
                         */

                        else
                            {
                            el1 = fill_flt_elist (ST_FLOAT, 0.0);
                            sprintf (opt_txt, "%s", "'with', ");
                            }

                        fp      = fill_fp (UTM_WATDG_FCT, el1);
                        fp_opt  = get_utm_opt ();
                        fp_at   = get_utm_at_opt ();
                        
                        if (!found (L_EOL))
                            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, opt_txt);
            
                        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
                        }
                    
                    /*
                     *  SET UTM TIMER FUNCTION TO:  interval <utm_opt> ;
                     */

                    else if (found_id ("interval"))
                        {
                        fp      = fill_fp (UTM_INTER_FCT, (E_LIST *)NULL);
                        fp_opt  = get_utm_opt ();
                        fp_at   = get_utm_at_opt ();
                        
                        if (!found (L_EOL))
                            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            
                        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
                        }
            
                    /*
                     *  SET UTM TIMER FUNCTION TO:  interrupt ... ;
                     */

                    else if (found (K_INTERRUPT))
                        {
                        /*
                         *  ... FUNCTION TO INTERRUPT:  for <int> times ... ;
                         */

                        if (found (K_FOR))
                            {
                            loop_bool   = YES;
                            el1         = get_elist (integer_typ);

                            need_id ("times");
                            }
            
                        /*
                         *  ... FUNCTION TO INTERRUPT:  forever ...;
                         */

                        else if (found_id ("forever"))
                            {
                            loop_bool   = YES;
                            el1         = fill_int_elist (ST_INTEGER, -1);
                            }
            
                        /*
                         *  ... FUNCTION TO INTERRUPT:  ... ;
                         */

                        else 
                            {
                            loop_bool   = NO;
                            el1         = fill_int_elist (ST_INTEGER, 0);
                            }
            
                        /*
                         *  ... <INT OPTS>:  [with duration <fexpr>] <utm_opt> ;
                         */

                        if (found_id ("with"))
                            {
                            need_id ("duration");
                            el1->next = get_elist (float_typ);
            
                            if (loop_bool)
                                sprintf (opt_txt, "%s", "");
            
                            else
                                sprintf (opt_txt, "%s", "'for', 'forever', ");
                            }

                        else
                            {
                            el1->next = fill_int_elist (ST_FLOAT, 0);

                            if (loop_bool)
                                sprintf (opt_txt, "%s", "'with', ");
            
                            else
                                sprintf (opt_txt, "%s", "'for', 'forever', 'with', ");
                            }
            
                        fp      = fill_fp (UTM_INTUPT_FCT, el1);
                        fp_opt  = get_utm_opt ();
                        fp_at   = get_utm_at_opt ();
                        
                        if (!found (L_EOL))
                            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, opt_txt);
            
                        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
                        }
            
                    else
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                    "'watchdog', 'interval', or 'interrupt'");
                    }

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'secs', 'interrupt', 'function', 'equal', or 'to'");
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                            "'equal', or 'to'");
            }
        }

    /*
     *  SET UTM:    adr of alarm/send/receive/hardware ... ;
     */

    else if (found_id ("adr"))   
        {
        need (K_OF);

        /*
         *  SET UTM ADR OF:     alarm circuit to <lexpr> <utm_opt> ;
         */

        if (found_id ("alarm"))
            {
            need_id ("circuit");
            need (K_TO);

            el1     = get_elist (long_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            }

        /*
         *  SET UTM ADR OF:     send memory counter to <lexpr> <utm_opt> ;
         */

        else if (found (K_SEND))
            {
            need_id ("memory");
            need_id ("counter");
            need (K_TO);

            el1     = get_elist (long_typ);
            fp      = fill_fp (UTM_SET_SEND_CTR, el1);
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            }

        /*
         *  SET UTM ADR OF:     receive memory counter to <lexpr> <utm_opt> ;
         */

        else if (found_id ("receive"))   
            {
            need_id ("memory");
            need_id ("counter");
            need (K_TO);

            el1     = get_elist (long_typ);
            fp      = fill_fp (UTM_SET_RCV_CTR, el1);
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            }

        /*
         *  SET UTM ADR OF:     hardware <type> register <wexpr> to <unsigned> ;
         */

        else if (found_id ("hardware"))    
            {
            if (found (K_WORD))     /* type = "word"    */
                type = 1;

            else   
                {
                need (K_UNSIGNED);  /* type = "lword"   */
                type = 2;
                }

            need_id ("register");
            el1 = get_elist (word_typ);
                            
            need (K_TO);
            el2         = get_elist (unsigned_typ);
            el3         = fill_int_elist (ST_WORD, type);
            el1->next   = el3;
            el3->next   = el2;
            fp          = fill_fp (UTM_HW_REG_INIT, el1);
            }

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'alarm', 'send', 'receive' or 'hardware'");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  SET UTM:    interrupt <wexpr> enable on/off/'to <bool>' <utm_opt> ;
     */

    else if (found (K_INTERRUPT))
        {
        el1 = get_elist (word_typ);
        need (K_ENABLE);

        if (found_id ("on"))
            el1->next = fill_int_elist (ST_WORD, 1);

        else if (found_id ("off"))
            el1->next = fill_int_elist (ST_WORD, 0);

        else if (found (K_TO))   
            el1->next = get_elist (bool_typ);
            
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'on', 'off', or 'to'");

        fp      = fill_fp (UTM_ENB_INT, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }
        
    /*
     *  SET UTM:    debug flag to <wexpr> <utm_opt> ;
     */

    else if (found_id ("debug"))
        {
        need_id ("flag");
        need (K_TO);

        el1     = get_elist (word_typ);
        fp      = fill_fp (UTM_SET_DEBUG, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }
        
    /*
     *  SET UTM:    stored state tm var list to <:list:> ;
     */

    else if (found_id ("stored"))    
        {
        need_id ("state");
        need_id ("tm");
        need_id ("var");
        need (K_LIST);
        need (K_TO);
        el1 = get_elist (list_typ);

        if (el1->expr->e_type == X_LISTCON)
            fp = fill_fp (UTM_ST_ST_TM_VAR_LS_C, el1);

        else
            {
            el1->flags  = VD_DATA;
            fp          = fill_fp (UTM_ST_ST_TM_VAR_LS, el1);
            }

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  SET UTM:    handshake bit/to <wexpr> <utm_opt> ;
     */

    else if (found_id ("handshake"))    
        {
        if (found_id ("bit"))
            opcode = UTM_SET_HS_B;
 
        else if (found (K_TO))   
            opcode = UTM_SET_HS;

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'bit' or 'to'");

        el1     = get_elist (word_typ);
        fp      = fill_fp (opcode, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  SET UTM:    status bit/to <wexpr> <utm_opt> ;
     */

    else if (found_id ("status"))    
        {
        if (found_id ("bit"))
            opcode = UTM_SET_STS_B;

        else if (found (K_TO))   
            opcode = UTM_SET_STS;

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'bit' or 'to'");

        el1     = get_elist (word_typ);
        fp      = fill_fp (opcode, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  SET UTM:    receive memory counter to <unsigned> ;
     */

    else if (found_id ("receive"))    
        {
        need_id ("memory");
        need_id ("counter");
        need_id ("address");
        need (K_TO);
 
        el1 = get_elist (unsigned_typ);
        fp  = fill_fp (UTM_SET_RCV_CTR, el1);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  SET UTM:    send memory counter to <unsigned> ;
     */

    else if (found (K_SEND))    
        {
        need_id ("memory");
        need_id ("counter");
        need_id ("address");
        need (K_TO);

        el1 = get_elist (unsigned_typ);
        fp  = fill_fp (UTM_SET_SEND_CTR, el1);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  SET UTM:    event interrupt enable on/off/'to <bool>' <utm_opt> ;
     */

    else if (found_id ("event"))    
        {
        need (K_INTERRUPT);
        need (K_ENABLE);
        el1 = fill_int_elist (ST_WORD, 4);  /* Timer int is 4 */

        if (found_id ("on"))
            el2 = fill_int_elist (ST_WORD, YES);

        else if (found_id ("off"))   
            el2 = fill_int_elist (ST_WORD, NO);

        else if (found (K_TO))   
            el2 = get_elist (bool_typ);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'on', 'off' or 'to <bool_expr>'");

        el1->next   = el2;
        fp          = fill_fp (UTM_ENB_INT, el1); /* <<< BOGUS!!! */
        fp_opt      = get_utm_opt ();
        fp_at       = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  SET UTM:    alarm interrupt/circuit to ...;
     */

    else if (found_id ("alarm"))
        {
        /*
         *  SET UTM ALARM:  interrupt to <wexpr> <utm_opt> ;
         */

        if (found (K_INTERRUPT))
            {
            need (K_TO);

            el1     = get_elist (word_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }

        /*
         *  SET UTM ALARM:  circuit adr to <lexpr> <utm_opt> ;
         */

        else if (found_id ("circuit"))
            {
            need_id ("adr");
            need (K_TO);

            el1     = get_elist (long_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }
        }

    /*
     *  SET UTM:    user alarm/fault <wexpr> <utm_opt> ;
     */

    else if (found_id ("user"))
        {
        if (found_id ("alarm"))
            {
            el1     = get_elist (word_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            }

        else if (found_id ("fault"))
            {
            el1     = get_elist (word_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "'alarm', or 'fault'");

        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  SET UTM:    to wait <fexpr> <utm_opt> ;
     */

    else if (found (K_TO))
        {
        need (K_WAIT);
        el1     = get_elist (float_typ);
        fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set utm...");

    return;
    }

/*-p-***************************************************************************
 *                          UTM MATH INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h-   VOID utm_math_stmts (s, fp_dst) ........................................
 *                                                                             :
 *      Utm_math_stmts processes statements of the form:                       :
 *                                                                             :
 *      'set utm <dst> equal to | <src> <op> <src> |                           :
 *                              | <op> <src>       |                           :
 *                                                                             :
 *      It is not until the parser reaches the keyword 'equal' that            : 
 *      it knows it is a math statement, so the fp corresponding to            :
 *      <dst> is passed as an argument.                                        :
 *                                                                             :
 *.............................................................................:
 */ 
VOID utm_math_stmts (STMT *s, FP_LIST *fp_dst)
    { 
    FP_LIST *fp_at;
    FP_LIST *fp_op;
    FP_LIST *fp_opt;
    FP_LIST *fp_src1;
    FP_LIST *fp_src2;
                      

    need (K_TO);
   
    /*
     *  SET UTM <UTM DEST> EQUAL TO:  <utm src> <operand> <utm dest> <utm_opt> ;
     */

    if ( (fp_src1 = get_utm_src ()) )
        {
        fp_op = get_utm_op2 ();

        if (!(fp_src2 = get_utm_src ()))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                        "utm source identifier");
        else   
            {
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 8, fp_dev, fp_at, fp_opt, fp_src1, fp_src2, fp_op, 
                            fp_dst, fp_end);
            }
        }

    /*
     *  SET UTM <UTM DEST> EQUAL TO:    <operand> <utm dest> <utm_opt> ;
     */

    else
        {
        fp_op = get_utm_op1 ();

        if (!(fp_src1 = get_utm_src ()))
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "utm source identifier");
        else   
            {
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 7, fp_dev, fp_at, fp_opt, fp_src1, fp_op, fp_dst,
                            fp_end);
            }
        }

    return;
    }

/*-p-***************************************************************************
 *                          UTM CLEAR INSTRUCTIONS                             *
 *******************************************************************************
 */

/*-h-   VOID utm_clr_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "clear utmx ..." test statement                               :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_clr_stmts (STMT *s)
    { 
    E_LIST  *el1;
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_opt;

    
    /*
     *  CLEAR UTM:  alarms <utm_opt> ;
     */

    if (found_id ("alarms"))
        {
        fp      = fill_fp (UNUSED, (E_LIST *)NULL);   /* OUCH - need real opcode  */
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  CLEAR UTM:  instructions for interrupt/timer/event/state ... ;
     */

    else if (found_id ("instructions"))
        {
        need (K_FOR);

        /*
         *  CLEAR UTM INSTRUCTIONS:     for interrupt <wexpr> <utm_opt> ; 
         */

        if (found (K_INTERRUPT))
            {
            el1     = get_elist (word_typ);
            fp      = fill_fp (UTM_CLR_INT, el1);
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }

        /*
         *  CLEAR UTM INSTRUCTIONS:     for timer interrupt <utm_opt> ; 
         */

        else if (found_id ("timer"))
            {
            need (K_INTERRUPT);
            fp      = fill_fp (UTM_CLR_TMR_INT, (E_LIST *)NULL);
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }

        /*
         *  CLEAR UTM INSTRUCTIONS:     for ^event <wexpr> <utm_opt> ; 
         */

        else if (found_id ("event"))
            {
            el1     = get_elist (word_typ);
            fp      = fill_fp (UNUSED, el1);    /* OUCH - need real opcode  */
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }

        /*
         *  CLEAR UTM INSTRUCTIONS:     for ^state load <utm_opt> ; 
         */

        else if (found_id ("state"))
            {
            need (K_LOAD);
            fp      = fill_fp (UNUSED, (E_LIST *)NULL);   /* OUCH - need real opcode  */
            fp_opt  = get_utm_opt ();
            fp_at   = get_utm_at_opt ();

            if (!found (L_EOL))
                utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

            fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'interrupt', 'timer', 'event' or 'state'");
        }

    /*
     *  CLEAR UTM:  status bit <wexpr> <utm_opt> ;
     */

    else if (found_id ("status"))
        {
        need_id ("bit");

        el1     = get_elist (word_typ);
        fp      = fill_fp (UTM_CLR_STS_B, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'alarms', 'instructions' or 'status'");
    return;
    }

/*-p-***************************************************************************
 *                          UTM READ INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h-   VOID utm_read_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "read..." test statement                                      :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_read_stmts (STMT *s)
    { 

    E_LIST  *el1;
    E_LIST  *el2;
    FP_LIST *fp;
    E_LIST  *h_el;
    LVAL    lval1;
    WORD    var_type;


    /*
     *  READ UTM:   w_adr/l_adr/f_adr into ... ;
     */

    if (rd_addr (UTM_READ_LWORD, UTM_READ_WORD, UTM_READ_FLOAT, s))
        return;
    
    /*
     *  READ UTM:   receive memory for <lexpr> points at adr <lexpr> 
     *      into <warray> ;
     */

    else if (found_id ("receive"))
        {
        need_id ("memory");
        need (K_FOR);
        el2 = get_elist (long_typ);

        need_id ("points");
        need (K_AT);
        need_id ("adr");

        el1         = get_elist (long_typ);
        el1->next   = el2;
        need_id ("into");
        get_lval (&wd_array_typ, &lval1, DEFAULT_TC);

        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_RCV_BLOCK, (WORD) b_size_lval (&lval1), &lval1);

        fp = fill_fp (UTM_READ_RCV_MEM, el1);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   processor memory for <lexpr> points [hold] 
     *      at w_adr/l_adr/f_adr adr <lexpr> into <warray> ;
     */

    else if (found_id ("processor"))
        {
        need_id ("memory");
        need (K_FOR);
        el2 = get_elist (long_typ);
        need_id ("points");

        /*
         *  ... FOR <LEXPR> POINTS:   [hold] at ... ;
         */

        if (found_id ("hold"))
            h_el = fill_int_elist (ST_WORD, YES);

        else   
            h_el = fill_int_elist (ST_WORD, NO);

        need (K_AT);

        /*
         *  ... POINTS [HOLD] AT:   w_adr adr <lexpr> into <warray> ;
         */

        if (found_id ("w_adr"))
            {
            h_el->next  = fill_int_elist (ST_WORD, 1);  /* WORD flag    */
            el1         = get_elist (long_typ);
            need_id ("into");
            get_lval (&wd_array_typ, &lval1, DEFAULT_TC);
            }

        /*
         *  ... POINTS [HOLD] AT:   l_adr adr <lexpr> into <warray> ;
         */
        else if (found_id ("l_adr"))   
            {
            h_el->next  = fill_int_elist (ST_WORD, 2);  /* LWORD flag   */
            el1         = get_elist (long_typ);
            need_id ("into");
            get_lval (&int_array_typ, &lval1, DEFAULT_TC);
            }

        /*
         *  ... POINTS [HOLD] AT:   f_adr adr <lexpr> into <warayr> ;
         */

        else if (found_id ("f_adr"))   
            {
            h_el->next  = fill_int_elist (ST_WORD, 3);  /* FLOAT flag   */
            el1         = get_elist (long_typ);
            need_id ("into");
            get_lval (&flt_array_typ, &lval1, DEFAULT_TC);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'w_adr', 'l_adr' or 'f_adr'");

        el1->next   = el2;
        el2->next   = h_el;
        s->cont     = new_stmt();
        fill_ap_rd (s->cont, RD_RCV_BLOCK, (WORD) b_size_lval (&lval1), &lval1);

        fp = fill_fp (UTM_READ_PROC_MEM, el1);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   used program space into <lexpr> ;
     */

    else if (found_id ("used"))   
        {
        need_id ("program");
        need_id ("space");
        need_id ("into");
        get_lval (&long_typ, &lval1, DEFAULT_TC);

        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);

        fp = fill_fp (UTM_RD_SUBR_SPC, fill_int_elist (ST_WORD, 1));
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   unused program space into <lexpr> ;
     */

    else if (found_id ("unused"))   
        {
        need_id ("program");
        need_id ("space");
        need_id ("into");
        get_lval (&long_typ, &lval1, DEFAULT_TC);

        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);

        fp = fill_fp (UTM_RD_SUBR_SPC, fill_int_elist (ST_WORD, 0));
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   shadow register <wexpr> into <wexpr> ;
     */

    else if (found_id ("shadow"))   
        {
        need_id ("register");
        el1 = get_elist (word_typ);
        need_id ("into");
        get_lval (&int_typ, &lval1, DEFAULT_TC);

        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);

        if (lval1.typ.base_typ == ST_WORD)
            el2 = fill_int_elist (ST_WORD, 1);  /* WORD flag    */

        else    
            el2 = fill_int_elist (ST_WORD, 2);  /* LWORD flag   */

        el2->next   = el1;
        fp          = fill_fp (UTM_RD_SHDW_REG, el2);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   tm var <wexpr> into <expr> ;
     */

    else if (found_id ("tm"))   
        {
        need_id ("var");
        el1 = get_elist (word_typ);
        need_id ("into");
        get_lval (&num_bool_typ, &lval1, DEFAULT_TC);

        s->cont = new_stmt();
        fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);

        if (lval1.typ.base_typ == ST_WORD)
            el2 = fill_int_elist (ST_WORD, 1);

        else if (lval1.typ.base_typ == ST_LWORD)   
            el2 = fill_int_elist (ST_WORD, 2);

        else if (lval1.typ.base_typ == ST_FLOAT)   
            el2 = fill_int_elist (ST_WORD, 3);

        else if (lval1.typ.base_typ == ST_INTEGER)   
            el2 = fill_int_elist (ST_WORD, 4);

        else if (lval1.typ.base_typ == ST_BOOLEAN)   
            el2 = fill_int_elist (ST_WORD, 5);

        el2->next   = el1;
        fp          = fill_fp (UTM_RD_TM_VAR, el2);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    /*
     *  READ UTM:   timer [secs] into <lexpr>/<fexpr> ;
     */

    else if (found_id ("timer"))   
        {
        if (found_id ("secs"))
            {
            var_type = 3;   /* FLOAT flag   */
            need_id ("into");
            get_lval (&float_typ, &lval1, DEFAULT_TC);

            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);
            }

        else   
            {
            var_type = 2;   /* LONG flag    */
            need_id ("into");
            get_lval (&long_typ, &lval1, DEFAULT_TC);

            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof (LWORD), &lval1);
            }

        el1 = fill_int_elist (ST_WORD, var_type);
        fp  = fill_fp (UTM_RD_TMR, el1);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "read utm...");

    return;
    }

/*-p-***************************************************************************
 *                          UTM MOVE INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h- VOID utm_move_stmts (s) ..................................................
 *                                                                             :
 *        STMT *s           - the statement to be parsed                       :
 *                                                                             :
 *    Utm_move_stmts parses the "move utmx ...." statements.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_move_stmts (STMT    *s)
    {
    FP_LIST *fp1;
    FP_LIST *fp2;
    FP_LIST *fp_at;
    FP_LIST *fp_for;
    FP_LIST *fp_opt;


    /*
     *  MOVE UTM:   <utm src> to <utm dest> <for_opt> <utm_opt> ;
     */

    if (!(fp1 = get_utm_src ()))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "utm source identifier");
    need (K_TO);     

    if (!(fp2 = get_utm_dst ()))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "utm destination identifier");

    fp_for  = get_utm_for_opt ();
    fp_opt  = get_utm_opt ();
    fp_at   = get_utm_at_opt ();

    if (!found (L_EOL))
        utm_option_error (fp_at, fp_opt, fp_for, YES, "");

    fill_ap_wrt (s, 7, fp_dev, fp_at, fp_opt, fp_for, fp1, fp2, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM LOAD INSTRUCTIONS                              *
 *******************************************************************************
 */ 

/*-h- VOID utm_load_stmts (s) ..................................................
 *                                                                             :
 *        STMT *s           - the statement to be parsed                       :
 *                                                                             :
 *    Utm_load_stmts parses the "load utmx ...." statements.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_load_stmts (STMT    *s)
    {
    TDEF    a_typ;
    E_LIST  *el1;
    E_LIST  *el2;
    E_LIST  *el3;
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_opt;
    E_LIST  *h_el;
    FP_LIST *wmfp[10];
    WORD    wmfp_no;

    
    /*
     *  LOAD UTM:   send/state/processor ... ;
     */

    wmfp_no = 0;

    /*
     *  LOAD UTM:   send memory for <lexpr> points at adr <lexpr> 
     *      with <warray> ;
     */

    if (found (K_SEND))
        {
        need_id ("memory");
        need (K_FOR);
        el1 = get_elist (long_typ);

        need_id ("points");
        need (K_AT);
        need_id ("adr");

        el2         = get_elist (long_typ);                             
        el2->next   = el1;

        need_id ("with");

        el3         = (E_LIST *)calloc (1, sizeof (E_LIST));
        el3->expr   = get_expr (wd_array_typ, SCALAR + ANY_ARRAY);
        el3->flags  = BLK_DATA;

        wmfp[wmfp_no++] = fp_dev;
        wmfp[wmfp_no++] = fill_fp (UTM_LOAD_SEND_MEM, el2);
        wmfp[wmfp_no++] = fp_end;

        fillad_ap_wrt (s, wmfp_no, wmfp, el3);
        }

    /*
     *  LOAD UTM:   state <wexpr> <utm_opt> ;
     */

    else if (found_id ("state"))   
        {
        el1     = get_elist (word_typ);
        fp      = fill_fp (UTM_LD_STATE, el1);
        fp_opt  = get_utm_opt ();
        fp_at   = get_utm_at_opt ();

        if (!found (L_EOL))
            utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");

        fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
        }

    /*
     *  LOAD UTM:   processor memory for <lexpr> points [hold]
     *      at w_adr/l_adr/f_adr with <array> ;
     */

    else if (found_id ("processor"))   
        {
        need_id ("memory");
        need (K_FOR);
        el2 = get_elist (long_typ);
        need_id ("points");

        if (found_id ("hold"))
            h_el = fill_int_elist (ST_WORD, YES);

        else   
            h_el = fill_int_elist (ST_WORD, NO);

        need (K_AT);
        if (found_id ("w_adr"))
            {
            h_el->next  = fill_int_elist (ST_WORD, 1);  /* Flag for WORD xfer */
            a_typ       = wd_array_typ;
            }

        else if (found_id ("l_adr"))   
            {
            h_el->next  = fill_int_elist (ST_WORD, 2);  /* Flag for LWORD xfer */
            a_typ       = int_array_typ;
            }

        else if (found_id ("f_adr"))   
            {
            h_el->next  = fill_int_elist (ST_WORD, 3);  /* Flag for FLOAT xfer */
            a_typ       = flt_array_typ;
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                        "'w_adr', 'l_adr' or 'f_adr'");

        el1         = get_elist (long_typ);
        el1->next   = el2;
        el2->next   = h_el;

        need_id ("with");
        el3         = get_elist (a_typ);
/*        el3         = (E_LIST *) calloc (1, sizeof (E_LIST));
        el3->expr   = get_expr (a_typ, SCALAR + ANY_ARRAY);      OUCH?  */
        el3->flags  = BLK_DATA;

        wmfp[wmfp_no++] = fp_dev;
        wmfp[wmfp_no++] = fill_fp (UTM_LOAD_PROC_MEM, el1);
        wmfp[wmfp_no++] = fp_end;

        fillad_ap_wrt (s, wmfp_no, wmfp, el3);
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'send', 'processor' or 'state'");
    return;
    }

/*-p-***************************************************************************
 *                          UTM STORE INSTRUCTIONS                             *
 *******************************************************************************
 */ 

/*-h- VOID utm_store_stmts (s) .................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_store_stmts parses the "store utmx ...." statements.                 :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_store_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  STORE UTM:  state <wexpr> ;
     */

    need_id ("state");

    el  = get_elist (word_typ);
    fp  = fill_fp (UTM_ST_STATE, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM BEGIN INSTRUCTIONS                             *
 *******************************************************************************
 */ 

/*-h- VOID utm_begin_stmts (s) .................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_begin_stmts parses the "begin utmx ...." statements.                 :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_begin_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  BEGIN UTM:  procedure <wexpr> ;
     */

    need (K_PROCEDURE);

    el  = get_elist (word_typ);
    fp  = fill_fp (UTM_BEG_SUBR, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM DISCARD INSTRUCTIONS                           *
 *******************************************************************************
 */ 

/*-h- VOID utm_discard_stmts (s) ...............................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_discard_stmts parses the "discard utmx ...." statements.             :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_discard_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  DISCARD UTM:  procedure <wexpr> ;
     */

    need (K_PROCEDURE);

    el  = get_elist (word_typ);
    fp  = fill_fp (UTM_DISC_SUBR, el);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM END INSTRUCTIONS                               *
 *******************************************************************************
 */
/*-h- VOID utm_end_stmts (s) ...................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_begin_stmts parses the "begin utmx ...." statements.                 :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_end_stmts (STMT    *s)
    {
    FP_LIST *fp;


    /*
     *  END UTM:  procedure <wexpr> ;
     */

    need (K_PROCEDURE);

    fp = fill_fp (UTM_END_SUBR, (E_LIST *)NULL);

    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM START INSTRUCTIONS                             *
 *******************************************************************************
 */

/*-h- VOID utm_start_stmts (s) .................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_start_stmts parses the "start utmx ...." statements.                 :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_start_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_opt;


    /*
     *  START UTM:  procedure <wexpr> <utm_opt> ;
     */

    if (found (K_PROCEDURE))
        {
        el      = get_elist (word_typ);
        fp      = fill_fp (UTM_CALL_SUBR, el);
        }

    /*
     *  START UTM:  timer <utm_opt> ;
     */

    else if (found_id ("timer"))
        fp      = fill_fp (UTM_TMR_START, (E_LIST *)NULL);

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'procedure', or 'timer'");

    fp_opt  = get_utm_opt ();
    fp_at   = get_utm_at_opt ();

    if (!found (L_EOL))
        utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            
    fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM STOP INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h- VOID utm_stop_stmts (s) ..................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_stop_stmts parses the "stop utmx ...." statements.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_stop_stmts (STMT    *s)
    {
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_opt;


    /*
     *  STOP UTM:  timer <utm_opt> ;
     */

    need_id ("timer");

    fp      = fill_fp (UTM_TMR_STOP, (E_LIST *)NULL);
    fp_opt  = get_utm_opt ();
    fp_at   = get_utm_at_opt ();

    if (!found (L_EOL))
        utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, "");
            
    fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM INIT INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h-   VOID utm_init_stmts (s) ................................................
 *                                                                             :
 *          STMT    *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "initialize ..." test statement and returns it                :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_init_stmts (STMT    *s)
    {

    E_LIST  *el_init;
    FP_LIST *fp_init;
    WORD    opcode;

    /*
     *  INITIALIZE UTM:     hardware register table size to <wexpr> ;
     */

    if (found_id ("hardware"))
        {
        need_id ("register");
        need_id ("table");
        need_id ("size");
        need (K_TO);

        el_init = get_elist (word_typ);
        opcode  = UTM_HW_REG_T_SZ;
        }

    /*
     *  INITIALIZE UTM:     program space to <lexpr> ;
     */

    else if (found_id ("program"))
        {
        need_id ("space");
        need (K_TO);

        el_init = get_elist (long_typ);
        opcode  = UTM_S_SUBR_SPC;
        }

    /*
     *  INITIALIZE UTM:     procedure table size to <wexpr> ;
     */

    else if (found (K_PROCEDURE))
        {
        need_id ("table");
        need_id ("size");
        need (K_TO);

        el_init = get_elist (word_typ);
        opcode  = UTM_SUBR_T_SZ;
        }

    /*
     *  INITIALIZE UTM:     tm var table size to <wexpr> ;
     */

    else if (found_id ("tm"))
        {
        need_id ("var");
        need_id ("table");
        need_id ("size");
        need (K_TO);

        el_init = get_elist (word_typ);
        opcode  = UTM_TM_VAR_T_SZ;
        }

    /*
     *  INITIALIZE UTM:     ;
     */

    else if (found (L_EOL))
        {
        el_init = (E_LIST *)NULL;
        opcode  = UTM_INITIALIZE;    
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "initialize utm...");

    fp_init = fill_fp (opcode, el_init);
    fill_ap_wrt (s, 3, fp_dev, fp_init, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM DUMP INSTRUCTIONS                              *
 *******************************************************************************
 */

/*-h- VOID utm_dump_stmts (s) ..................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_dump_stmts parses the "dump utmx ...." statements.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_dump_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;
    FP_LIST *fp_at;
    FP_LIST *fp_opt;
    BOOL    from_bool;
    LCOUNT  opcode;
    TEXT    opt_txt[64];


    /*
     *  DUMP UTM:   stored procedures [from <wexpr>] [thru <wexpr>] <utm_opt> ;
     */

    if (found_id ("stored"))
        {
        need_id ("procedures");
        opcode = UTM_DP_ST_SUBR;
        }
    
    /*
     *  DUMP UTM:   tm vars [from <wexpr>] [thru <wexpr>] <utm_opt> ;
     */

    else if (found_id ("tm"))
        {
        need_id ("vars");
        opcode = UTM_DP_TM_VARS;
        }
    
    /*
     *  DUMP UTM:   hardware registers [from <wexpr>] [thru <wexpr>] <utm_opt> ;
     */

    else if (found_id ("hardware"))
        {
        need_id ("registers");
        opcode = UTM_DP_HW_REGS;
        }

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                    "'stored', 'tm', or 'hardware'");

    /*
     * DUMP UTM ...:    [from <wexpr>] ... ;
     */

    if (found_id ("from"))
        {
        from_bool   = YES;
        el          = get_elist (word_typ);
        }

    else
        {
        from_bool   = NO;
        el          = fill_int_elist (ST_WORD, 0);
        }

    /*
     * DUMP UTM ...:    [thru <wexpr>] ... ;
     */

    if (found_id ("thru"))
        {
        el->next = get_elist (word_typ);

        if (from_bool)
            sprintf (opt_txt, "%s", "");

        else
            sprintf (opt_txt, "%s", "'from', ");
        }

    else
        {
        el->next = fill_int_elist (ST_WORD, 0);

        if (from_bool)
            sprintf (opt_txt, "%s", "'thru', ");

        else
            sprintf (opt_txt, "%s", "'from', 'thru', ");
        }


    fp      = fill_fp (opcode, el);
    fp_opt  = get_utm_opt ();
    fp_at   = get_utm_at_opt ();

    if (!found (L_EOL))
        utm_option_error (fp_at, fp_opt, (FP_LIST *)NULL, NO, opt_txt);
            
    fill_ap_wrt (s, 5, fp_dev, fp_at, fp_opt, fp, fp_end);
    return;
    }

/*-p-***************************************************************************
 *                          UTM ALARM INSTRUCTIONS                             *
 *******************************************************************************
 */

/*-h- VOID utm_upgrd_stmts (s) .................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_upgrd_stmts parses the "upgrade utmx ...." statements.               :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_upgrd_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  UPGRADE UTM:    <lexpr> alarms ;
     */ 

    el  = get_elist (long_typ);
    fp  = fill_fp (UNUSED, el); /* OUCH - need real opcode  */

    need_id ("alarms");
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-h- VOID utm_dngrd_stmts (s) .................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_dngrd_stmts parses the "downgrade utmx ...." statements.             :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_dngrd_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  DOWNGRADE UTM:    <lexpr> alarms ;
     */ 

    el  = get_elist (long_typ);
    fp  = fill_fp (UNUSED, el); /* OUCH - need real opcode  */

    need_id ("alarms");
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-h- VOID utm_mask_stmts (s) ..................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_mask_stmts parses the "mask utmx ...." statements.                   :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_mask_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  MASK UTM:    <lexpr> alarms ;
     */ 

    el  = get_elist (long_typ);
    fp  = fill_fp (UNUSED, el); /* OUCH - need real opcode  */

    need_id ("alarms");
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }

/*-h- VOID utm_unmask_stmts (s) ................................................
 *                                                                             :
 *        STMT  *s          - the statement to be parsed                       :
 *                                                                             :
 *    Utm_unmask_stmts parses the "unmask utmx ...." statements.               :
 *                                                                             :
 *.............................................................................:
 */
VOID utm_unmask_stmts (STMT    *s)
    {
    E_LIST  *el;
    FP_LIST *fp;


    /*
     *  UNMASK UTM:    <lexpr> alarms ;
     */ 

    el  = get_elist (long_typ);
    fp  = fill_fp (UNUSED, el); /* OUCH - need real opcode  */

    need_id ("alarms");
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    return;
    }
