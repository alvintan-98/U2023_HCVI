/*******************************************************************************
 *  tsc_subs.c - Parser subroutines for LTX2 test statements.
 *******************************************************************************
 */ 
/*******************************************************************************
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  08-03-94    Ken     Fixed Sun compiler problems
 *  26-July-94  alb     Changed ... functions to use varargs so they work on
 *                      SUN platform: tsc_build_write_ap, tsc_check_opt_errs,
 *                      tsc_need_ck_opt_errs, tsc_need_id_ck_opt_errs
 *  17-May-94	bsa	Made some minor changes to make the gnu compiler happy.
 *  02-Mar-94   alski   Changed new_lcalloc to calloc.
 *  27-Jan-94   alski   Cleaned up some anachronisms.
 *  10-Dec-92   JEC     Added E_LIST *tsc_fill_expr_el(E_TERM *expr)
 *  11-04-91	judd	ANSI Task Force
 *  01-29-90    EYM     Changed def of the first arg for
 *                      tsc_build_and_append_fp(FP_LIST **), tsc_build_and_append_fp_fast (FP_LIST **),
 *                      tsc_fill_and_append_flt_el(E_LIST **)
 *                      and tsc_fill_and_append_int_el(E_LIST **);
 *                      was  (FP_LIST *), (FP_LIST *) , (E_LIST *) and (E_LIST *).
 *  09-Oct-90   JHP     Changed size of error buffer in tsc_need_ck_opt_errs and 
 *                      tsc_need_id_ck_opt_errs to MAX_ERR_SIZE
 *  05-24-90    Ken     Add support DPA/CPA Load A or B only
 *  19-Dec-89   ALEX    Altered "tsc_build_write_ap()" to accommodate inclusion
 *                      of the address and size of a read-back variable in the
 *                      WRITE AP rather than issuing a READ AP.
 *  20-Jul-89   ALEX    Initialized lflag to NO in order to make syntax
 *                      "...with <pat_list> overlay" work. Also introduced "adr"
 *                      in the syntax after "cpm at" and "dpm at".
 *  23-May-89   DAW     Fixed bug in parse bank routine.
 *  01-Mar-89   DAW     Changed TSC_OPT_ERR to TSC_OPT .
 *  01-Mar-89   DAW     Added tsc_need_ck_opt_errs () and
 *                      tsc_need_id_ck_opt_errs ().
 *  27-Feb-89   DAW     Added tsc_get_int_cast_to_lword ().
 *  19-Jan-89   DAW     Added tsc_parse_bank_option ().
 *  18-Jan-89   DAW     Added tsc_build_and_append_read_ap ().
 *  05-Jan-89   DAW     Fixed tsc_get_el to pass type checking flags.
 *  16-Nov-88   DAW     Added tsc_build_fp_fast () and cleaned up includes
 *                      and imports.
 *                      Added tsc_fill_and_append_int_el ().
 *                      Added tsc_fill_and_append_flt_el ().
 *  15-Nov-88   DAW     Added tsc_build_read_ap () and tsc_build_fp ().
 *  01-Nov-88   DAW     Added tsc_build_write_ap () and tsc_append_fp ().
 *  02-Sep-88   DAW     Added tsc_get_and_append_el ().
 *  01-Sep-88   DAW     Added l_vd_op argument to tsc_parse_ch_expr ().
 *  26-Aug-88   DAW     Changed tsc _get_elist to tsc_get_el, and 
 *                      tsc_append_elist to tsc_append_el.
 *  25-Aug-88   DAW     Added utility routines.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *                      Added tsc_check_opt_errs ().
 *  23-Aug-88   DAW     Created file.
 *******************************************************************************
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <stdarg.h>

#include "include/ltx_std.h"                              
#include "include/tsc_subs.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/saps.h"
#include "include/tsc_subs.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/panic.h"
#include "include/statement.h"
#include "include/expr.h"
#include "include/debug.h"
#include "include/ltx2_debug.h"
#include "include/decs.h"
#include "include/io.h"
#include "include/bif.h"

//-h- VOID tsc_link_al (head, al) .........................................
//
//      ARG_LIST  *&head;  - Will be set to point to head of list.
//      int       count    - Number of (ARG_LIST *) elements passed in.
//      ...                - Variable number of (ARG_LIST *) elements.
//
//      tsc_link_al assembles a variable number of (ARG_LIST *) elements into
//      a list.  The last (ARG_LIST *) element passed in will be the head.
//
//  USAGE:  tsc_link_al (head, 4, a1, a2, a3, a4);
//                                |           |
//                                |-- Tail    |-- Head
//
///////////////////////////////////////////////////////////////////////////////
VOID tsc_link_al (ARG_LIST *&head, int count, ...)
    {
    int j;
    ARG_LIST *currentArg;
    va_list ap;

    va_start(ap, count);

    head = NULL;

    // For each ARG_LIST...
    for (j = 0; j < count; j++)
        {
        currentArg = va_arg(ap, ARG_LIST *);

        if (currentArg != NULL) // If defined..
            {
            // Make it the new head of the list.
            currentArg->next = head;
            head = currentArg;
            }
        }
    va_end(ap);
    }

/*-h- VOID tsc_append_al (al_head, al) .........................................
 *
 *      ARG_LIST    *al_head;   - head pointer to linked argument list
 *      ARG_LIST    *al         - pointer to argument list to append
 *
 *      Tsc_append_al appends argument list to end of linked argument
 *      list.
 *
 *  USAGE:  tsc_append_al (&al_head, al);
 *
 *  IMPORTANT:  al_head MUST BE INITIALIZED TO BE A "NULL" POINTER OR POINT TO A
 *                      REAL ARGUMENT LIST.
 *..............................................................................
 */ 
VOID tsc_append_al (ARG_LIST  **al_head, ARG_LIST   *al)
    { 
    ARG_LIST  *al_ptr;

    al_ptr = *al_head;

    if (al_ptr == NULL)
        *al_head = al;
    else
        {
        for (;al_ptr->next; al_ptr = al_ptr->next)
            ;

        al_ptr->next = al;
        }

    return;
    }

/*-h- VOID tsc_append_el (el_head, el) .........................................
 *                                                                             :
 *      E_LIST      *el_head;   - head pointer to linked expression list       :
 *      E_LIST      *el         - pointer to expression list to append         :
 *                                                                             :
 *      Tsc_append_el appends expression list to end of linked expression      :
 *      list.                                                                  :
 *                                                                             :
 *  USAGE:  tsc_append_el (&el_head, el);                                      :
 *                                                                             :
 *  IMPORTANT:  el_head MUST BE INITIALIZED TO BE A "NULL" POINTER OR POINT TO :
 *                      A REAL EXPRESSION LIST.                                :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_append_el (E_LIST  **el_head, E_LIST  *el)
    { 
    E_LIST  *el_ptr;


    el_ptr = *el_head;

    if (el_ptr == NULL)
        *el_head = el;

    else
        {
        for (;el_ptr->next; el_ptr = el_ptr->next)
            ;

        el_ptr->next = el;
        }

    return;
    }

/*-h- VOID tsc_append_fp (fp_head, fp) .........................................
 *                                                                             :
 *      FP_LIST     **fp_head;  - head pointer of linked function packet list. :
 *      FP_LIST     *fp;        - pointer to function packet list to append.   :
 *                                                                             :
 *      Tsc_append_fp appends function packet to end of linked function        :
 *      packet list.                                                           :
 *                                                                             :
 *  USAGE:  tsc_append_fp (&fp_list, fp);                                      :
 *                                                                             :
 *  IMPORTANT:  fp_list must be initialized to be a NULL pointer or point to a :
 *      real function list.                                                    :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_append_fp (FP_LIST **fp_head, FP_LIST *fp)
    { 
    FP_LIST *fp_ptr;


    fp_ptr = *fp_head;

    if (fp_ptr == NULL)
        *fp_head = fp;

    else
        {
        for (;fp_ptr->next; fp_ptr = fp_ptr->next)
            ;
    
        fp_ptr->next = fp;
        }

    return;
    }

/*-h- VOID tsc_build_and_append_fp (fp_head, opcode, el) .......................
 *                                                                             :
 *      FP_LIST     *fp_head;   - head pointer of linked function packet list. :
 *      LCOUNT      opcode      - opcode of function packet                    :
 *      E_LIST      *el         - expression list                              :
 *                                                                             :
 *      Tsc_build_fp allocates a function packet and builds it according to    :
 *      the parameters.                                                        :
 *                                                                             :
 *  USAGE:  tsc_build_and_append_fp (&fp_set, AP_SET, el_set);                 :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_build_and_append_fp (FP_LIST **fp_head, LCOUNT  opcode, E_LIST  *el)
    { 
    FP_LIST *fp;
 
 
    fp = tsc_build_fp (opcode, el);
    tsc_append_fp (fp_head, fp);
    return;
    } 

/*-h- VOID tsc_build_and_append_fp_fast (fp_head, opcode, type, data) ..........
 *                                                                             :
 *      FP_LIST    **fp_head;   - head pointer of linked function packet list. :
 *      LCOUNT      opcode      - opcode of function packet.                   :
 *      BASE_TYP        type        - symbol table type of the expression term.    :
 *      LCOUNT      data        - value of the expression term.                :
 *                                                                             :
 *      Tsc_build_fp allocates a function packet and builds it according to    :
 *      the parameters.                                                        :
 *                                                                             :
 *  USAGE:  tsc_build_and_append_fast_fp (&fp_set, AP_SET, ST_WORD, NULL);     :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_build_and_append_fp_fast (FP_LIST **fp_head, LCOUNT  opcode, BASE_TYP type, LCOUNT  data)
    { 
    FP_LIST *fp;
 
 
    fp = tsc_build_fp_fast (opcode, type, data);
    tsc_append_fp (fp_head, fp);
    return;
    } 

/*-h- STMT *tsc_build_and_append_new_stmt ( STMT *s, WORD tmid ) 
 * 
 *       *s   - The statement to append to
 *       tmid - The tmid to send to.
 *
 *  This function walks the linked statement list and creates a
 *  new statement link.  It returns the new statement.
 */
STMT *tsc_build_and_append_new_stmt ( STMT *s, WORD tmid )
    {
    STMT    *next = (STMT *)NULL;
    for ( next = s; next->cont != NULL; next = next->cont );
    next->cont = new_stmt();
    next->cont->typ.write_ap.device  = tmid;
    return next->cont;
    }
    
/*-h- VOID tsc_build_and_append_read_ap (s_head, opcode, lval) ......................
 *                                                                             :
 *      STMT    **s_head    - head pointer of linked list of statements to     :
 *                              append read action packet.                     :
 *      WORD    opcode      - the opcode to be sent to the device              :
 *      LVAL    *lval       - description of the lvalue                        :
 *                                                                             : 
 *      Builds and appends read action packet statement to linked statement    :
 *          list.                                                              :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_build_and_append_read_ap (STMT *s_head, WORD opcode, LVAL *lval)
    {
    STMT    *s_ptr;



    for (s_ptr = s_head; s_ptr->cont; s_ptr = s_ptr->cont)
        ;
    
    s_ptr->cont = new_stmt();

    tsc_build_read_ap (s_ptr->cont, opcode, lval);

    return;
    }

   
/*-h- FP_LIST *tsc_build_fp (opcode, el) ............................................
 *                                                                             :
 *      LCOUNT      opcode      - opcode of function packet                    :
 *      E_LIST      *el         - expression list                              :
 *                                                                             :
 *      Tsc_build_fp allocates a function packet and builds it according to    :
 *      the parameters.                                                        :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *tsc_build_fp (LCOUNT  opcode, E_LIST  *el)
    { 
    FP_LIST *fp;
 
 
    fp          = (FP_LIST *) calloc (1, sizeof (FP_LIST)); 
    fp->opcode  = opcode; 
    fp->elist   = el; 
 
    return (fp); 
    } 

/*-h- FP_LIST *tsc_build_fp_fast (opcode, type, data) ..........................
 *                                                                             :
 *      LCOUNT      opcode  - opcode of function packet                        :
 *      BASE_TYP        type    - symbol table type of the expression term         :
 *      LCOUNT      data    - value of the expression term                     :
 *                                                                             :
 *      Tsc_build_fp_fast allocates an expression list filled as indicated     :
 *      (type Must be ST_INTEGER, ST_LWORD, or ST_WORD) and allocates a        :
 *      function packet and builds it.                                         :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *tsc_build_fp_fast (LCOUNT opcode, BASE_TYP type, LCOUNT data)
    {                           
    E_LIST  *el;
    FP_LIST *fp;
 

    el  = tsc_fill_int_el (type, data);
    fp  = tsc_build_fp (opcode, el);

    return (fp); 
    } 

/*-h- ARG_LIST *tsc_push_all_lval_array_dims ( ARG_LIST *arg, DIM_LIST *dim, LWORD *count ) 
** 
**   *arg   - The arg_list to advance
**   *dim   - The linked list of dimensions
**   *count - The number of dimensions total,
**            must be set to 0 outside and before the call.
**
**  This routine recursively walks the dimension array and advances
**  the arg_list such that all the dimensions will be added to the TC
**  stack.  It returns the pointer to the last arg_list allocated.
**              
**              
*/
ARG_LIST *tsc_push_all_lval_array_dims(ARG_LIST *arg, DIM_LIST *dim, LWORD *count)
    {
    if ( NULL == dim )           return arg;
    else
        {
        *count += 1;
        arg->next = fill_expr_arg (tsc_fill_int_expr ( ST_LCOUNT, dim->hi ));
        return ( tsc_push_all_lval_array_dims ( arg->next, dim->next, count ) );
        }
    }

/*-h- PRIVATE VOID tsc_get_all_array_args (ARG_LIST *arg_list) 
 * 
 *       *arg_list - The arg list to add to
 *
 *  This function gets all the array arguments for a fixed array
 *  or what it can from a conformant array and fills an arg_list.
 *  It is really just a utility function for tsc_build_read_ap().
 */
PRIVATE VOID tsc_get_all_array_args (ARG_LIST *arg_list, WORD tmid)
    {
    ARG_LIST *walk_list;    /* This term picks up the arg_list->next... term */
    LWORD    dim_count = 0; /* This counts the dimensions of the array */
    LCOUNT   desc_off;
    LVAL     *lval_ptr;

    /* get the pointer to the array's SYMBOL stucture */
    lval_ptr = arg_list->arg.lval;

    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */
    if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI)) 
        {
        walk_list = arg_list;
        
        /* calculate the array descriptor's offset */
        desc_off = lval_ptr->sym->offset - conf_descriptor_size( lval_ptr->sym->typ.dim );

        /* conformant array descriptor */
        walk_list->next  = fill_expr_arg( tsc_fill_int_expr(ST_LWORD, LWORD(desc_off)) );
        
        /* push flag - in case of regular array there'd be IMMED flag after channel data */
        /* zero for conformant, one for a slice */
        if( lval_ptr->sym->flags & ST_CONF_ARR )  
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(0)) );
        else 
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(1)) );

        /* advance pointer */
        walk_list = walk_list->next->next;
        }
    else  /* It is an explicitly dimensioned array */
        {
        /* get all the array dimensions and push them one by one */
        dim_count = 0;
        walk_list = tsc_push_all_lval_array_dims ( arg_list,
                                                   lval_ptr->typ.dim, &dim_count );

        /* Push the number of array dimensions */
        walk_list->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, dim_count ) );
    
        /* Get the element size of the array */
        walk_list->next->next = fill_expr_arg (tsc_fill_int_expr ( ST_LCOUNT,
                                                  (LCOUNT)lval_ptr->sym->size ));
        
        /* Push on the IMMED flag so this can be read as a list at the TC */
        walk_list->next->next->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, LWORD(IMMED) ) );

        /* advance walk_list pointer */
        walk_list = walk_list->next->next->next;
        }

    /* Put the tmid on the stack */
    walk_list->next = fill_expr_arg ( tsc_fill_int_expr(ST_WORD, tmid) );
    }

/*-h- VOID tsc_build_read_ap (s, opcode, lval) .................................
 *                                                                             :
 *      STMT    *s      - pointer to statement to be filled                    :
 *      WORD    opcode  - the opcode to be sent to the device                  :
 *      LVAL    *lval   - description of the lvalue                            :
 *                                                                             : 
 *      Fills read action packet statement.                                    :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_build_read_ap (STMT *s, WORD opcode, LVAL *lval)
    {
    ARG_LIST *arg_list;
    /* For multi-dimensional sparse arrays (packed is a misnomer),
     * we have to call the proc call.  Note that if this function
     * is called directly, 's' must be allocated.      
     */
    if (RD_N_DIM_PACKED_ARRAY == opcode)
        {
        arg_list = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        arg_list->is_xpr     = NO;
        arg_list->flags      = SCALAR;

        /* allocate an lval that will not go out of scope, and copy */
        arg_list->arg.lval   = (LVAL *) calloc (1, sizeof (LVAL));
        *arg_list->arg.lval  = *lval;

        tsc_get_all_array_args ( arg_list, (WORD) fp_dev->opcode );
        s->s_type = PROC_CALL;
        fill_proc_call (s, F_READ_N_DIM_ARRAY, no_typ, arg_list);
        }
    else
        {
        s->s_type               = AP_READ; 
        s->typ.read_ap.device   = (WORD) fp_dev->opcode;
        s->typ.read_ap.opcode   = opcode;
        s->typ.read_ap.l_value  = *lval;
        }
 
    return;
    }

/*-h- VOID tsc_build_write_ap (s, el_block, fp) ................................
 *
 *      STMT    *s          - Statement to build into a write action packet.
 *      E_LIST  *el_block   - Pattern/block data expression list.
 *      FP_LIST *fp         - TM_EOAP terminated argument list of function
 *                              packet list pointers.
 *
 *      Tsc_build_write_ap builds the action packet in the statement given.
 *      The 'FP_LIST *fp arguements' can be a linked list of function packets.
 *      The opcode of the last function packet in the arguement list MUST BE
 *      TM_EOAP!  Any NULL function packet pointer is ignored.
 *
 *------------------------------------------------------------------------------
 *  IMPORTANT NOTE:  This routine accommodates the case where the address and
 *                   size of a READ-BACK variable need to be included in a WRITE
 *                   action packet (done when speed is necessary as e.g. in
 *                   "fast read" and "fast measure" for LASER). The flag
 *                   used in this case is passed in the the E_LIST 'flags'
 *                   field as FAST_ADDR_RB. In this case even though we pass
 *                   one E_LIST, we increment the size of the action packet
 *                   by "sizeof(LCOUNT)" for the size of the variable.
 *------------------------------------------------------------------------------
 *  REVISION HISTORY:
 *
 *  19-Dec-89   ALEX    SEE IMPORTANT NOTE ABOVE.
 *..............................................................................
 */
VOID tsc_build_write_ap (STMT *s, E_LIST  *el_block, FP_LIST *fp, ...)
    {
 
    BOOL      end_of_ap;
    LCOUNT    len;
    E_LIST   *el;
    FP_LIST *fpp; // 26-July-94: was **fpp
    FP_LIST  *fp_list;
    FP_LIST  *lp; 
    va_list   ap;
 
 
    len                     = 2;        /* size of length field in the ap   */
    s->s_type               = AP_WRITE; 
    s->typ.write_ap.elist   = el_block; /* pattern/block is never present   */ 
    s->typ.write_ap.fp_list = fp;       /* a device is always present       */ 

    if (s->typ.write_ap.w_ap_flags & PREPARE_TO)
        {
        lp       = fp;
        lp->next = tsc_build_fp (TM_EV_PREPARE_TO, s->typ.write_ap.prep_event);
        lp       = lp->next;

        if (lp->opcode) 
            len += 2; 

        for (el = lp->elist; el; el = el->next) 
                len += b_size_expr (el->expr);
        }

    else   
        lp = fp; 

    va_start (ap, fp); 

    // 26-July-94: was fpp = &fp + 1, ;  ; fpp++)

    end_of_ap = NO;

    do
        { 
        fpp = va_arg (ap, FP_LIST *);
        // 26-July-94: was *fpp
        if (fpp) 
            { 
            // 26-July-94: was *fpp
            for (fp_list = fpp; fp_list; fp_list = fp_list->next)
                {
                lp = (lp->next = fp_list);

                if (lp->opcode) 
                    len += 2; 

                for (el = lp->elist; el; el = el->next) 
                    {
                    if (((el->flags & VD_DATA) == NO) && ((el->flags & FAST_ADDR_RB) == NO))
                        {
                        if (el->expr->typ.base_typ == ST_STRING)
                            {
                            len += (walign (el->expr->value.vals.str.slen) + 2);
    
                            if (el->expr->e_type != L_SCON)
                                panic ("passing a string expr by value");
                            }
    
                        else if (el->expr->typ.base_typ == ST_LIST)
                            {
                            len += (((el->expr->value.vals.list.list_len) + 1) 
                                                            * sizeof (WORD));
    
                            if (el->expr->e_type != X_LISTCON)
                                panic ("passing a list expr by value");
                            }
    
                        else if (el->expr->typ.base_typ == ST_SET)
                            {
                            len += (bit_to_word (el->size) * sizeof (WORD))
                                                            + sizeof (WORD);
                            }
    
                        else
                            {
                            len += b_size_expr (el->expr);
                            }

                        } /* END "if el->flags" */

                    /*  BY ALEX : In case of FAST_ADDR_RB increment the
                     *            ap size by an additional 4 bytes for
                     *            the size of the variable.
                     */
                    else if (el->flags & FAST_ADDR_RB)
                        {
                        len += (2 * sizeof (LCOUNT));
                        }

                    else    
                        {
                        len += sizeof (LCOUNT);
                        s->typ.write_ap.w_ap_flags |= USE_SAP_F;
                        }

                    } /* END "for el" */
                } /* END "for fp_list" */
    
            if (lp->opcode == TM_EOAP)
                end_of_ap = YES;

            } /* END "if fpp" */
        } while (!end_of_ap);

    va_end (ap);

    s->typ.write_ap.length = (WORD) len; 
    return;
    }

/*-h- VOID tsc_check_opt_errs (opt_err, ... , default) .........................
 *                                                                             :
 *      TSC_OPT         opt_err;   - option error info. for last option        :
 *          ...                                                                :
 *                                                                             :
 *      TSC_OPT         default;    - option error info. for no options        :
 *                                                                             :
 *      Tsc_check_opt_errs tests to see if an error has occured in specifying  :
 *      any of n options.  It first tests L_EOL to see if there is anything    :
 *      that got by the option parsing code.  If so, it then searches the NULL :
 *      terminated argument list until it finds the last option recognized and :
 *      calls p_error to print out the associated error message.               :
 *                                                                             :
 *  EXAMPLE:    set tm to speak [loudly]  [to [me ]]  [in [English]]           :
 *                              [softly]      [you]       [French ]            :
 *                                                        [German ]            :
 *                     stren_opt^  rcvr_opt^  lang_opt ^                       :
 *                                                                             :
 *      TSC_OPT      def_opt;                                                  :
 *      TSC_OPT      stren_opt;                                                :
 *      TSC_OPT      rcvr_opt;                                                 :
 *      TSC_OPT      lang_opt;                                                 :
 *                                                                             :
 *  Structure initialization:                                                  :
 *                                                                             :
 *  def_opt.found       = YES                                                  :
 *  stren_opt.found     = NO                                                   :
 *  rcvr_opt.found      = NO                                                   :
 *  lang_opt.found      = NO                                                   :
 *                                                                             :
 *  def_opt.err_txt     = "'loudly', 'softly', 'to', 'in', or 'end of line'"   :
 *  stren_opt.err_txt   = "'to', 'in', or 'end of line'"                       :
 *  rcvr_opt.err_txt    = "'in', or 'end of line'"                             :
 *  lang_opt.err_txt    = "'end of line'"                                      :
 *                                                                             :
 *  If any option is recognized, the "found" field of that option variable     :
 *          should be set to YES.                                              :
 *                                                                             :
 *  Calling sequence:                                                          :
 *                                                                             :
 *      tsc_check_opt_errs (&lang_opt, &rcvr_opt, &stren_opt, &def_opt)        :
 *                                                                             :
 *.............................................................................:
 */
VOID tsc_check_opt_errs (TSC_OPT  *opt, ...)
    {
    TSC_OPT     *curr_opt;
    va_list     ap;

    

    /*
     *  Test for invalid option.
     */

    if (!found (L_EOL))
        {
        /*
         *  Find last option found and print associated error message.
         */

        va_start (ap, opt);
        curr_opt    = opt;  

        while (curr_opt->found == NO)
            curr_opt = va_arg (ap, TSC_OPT *);

        va_end (ap);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), curr_opt->err_txt);
        }

    return; // Who is the idiot that puts in these superfluous returns?
    }

/*-h- VOID tsc_fill_and_append_flt_el (el_head, typ, data) .....................
 *                                                                             :
 *      E_LIST  *el_head    - poflter to expression list to append data to.    :
 *      BASE_TYP    typ     - symbol table type of the expression term         :
 *      DOUBLE  data        - value of the expression term                     :
 *                                                                             :
 *      Appends an expression list (filled as indicated) to given elist.       :
 *      Must be of typ ST_FLOAT or ST_DOUBLE.                                  :
 *                                                                             :
 *  USAGE:  tsc_fill_and_append_int_el (&el_foo, ST_FLOAT, 0.0)                :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_fill_and_append_flt_el (E_LIST  **el_head, BASE_TYP typ, DOUBLE  data)
    {                           
    E_LIST  *el;


    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = tsc_fill_flt_expr (typ, data); 
   
    tsc_append_el (el_head, el);
    return; 
    }

/*-h- VOID tsc_fill_and_append_int_el (el_head, typ, data) .....................
 *                                                                             :
 *      E_LIST  *el_head    - pointer to expression list to append data to.    :
 *      BASE_TYP    typ         - symbol table type of the expression term         :
 *      LCOUNT  data        - value of the expression term                     :
 *                                                                             :
 *      Appends an expression list (filled as indicated) to given elist.       :
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD.                        :
 *                                                                             :
 *  USAGE:  tsc_fill_and_append_int_el (&el_foo, ST_WORD, NULL)                :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_fill_and_append_int_el (E_LIST  **el_head, BASE_TYP typ, LCOUNT  data)
    {                           

    E_LIST  *el;


    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = tsc_fill_int_expr (typ, data); 
   
    tsc_append_el (el_head, el);
    return; 
    }

/*-h- E_LIST *tsc_fill_flt_el (typ, data) ......................................
 *                                                                             :
 *      BASE_TYP        typ     - symbol table type of the expression term         : 
 *      PTR         data    - value of the expression term                     : 
 *                                                                             :
 *      Returns a pointer to an expression list filled as indicated            :
 *      Must be of typ ST_FLOAT or ST_DOUBLE.                                  :
 *                                                                             :
 *.............................................................................:
 */ 
E_LIST *tsc_fill_flt_el (BASE_TYP typ, DOUBLE  data)
    { 
    E_LIST  *el;



    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = tsc_fill_flt_expr (typ, data); 
 
    return (el);
    }

/*-h- E_LIST *tsc_fill_int_el (typ, data) ......................................
 *                                                                             :
 *      BASE_TYP        typ     - symbol table type of the expression term         :
 *      LCOUNT      data    - value of the expression term                     :
 *                                                                             :
 *      Returns a pointer to an expression list filled as indicated            :
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD.                        :
 *                                                                             :
 *.............................................................................:
 */ 
E_LIST *tsc_fill_int_el (BASE_TYP typ, LCOUNT  data)
    {                           

    E_LIST  *el;


    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = tsc_fill_int_expr (typ, data); 
 
    return (el); 
    }

/*-h- E_TERM *tsc_fill_flt_expr (typ, data) ....................................
 *                                                                             :
 *      BASE_TYP        typ     - symbol table type of the expression term         :
 *      DOUBLE      data    - value of the expression term                     :
 *                                                                             : 
 *      Returns a pointer to an expression term filled as indicated            :
 *      Must be of typ ST_FLOAT or ST_DOUBLE                                   :
 *                                                                             :
 *.............................................................................:
 */ 
E_TERM *tsc_fill_flt_expr (BASE_TYP typ, DOUBLE  data)
    { 
    E_TERM  *expr;
 
 
    expr                = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type        = L_FCON; 
    expr->typ.base_typ  = typ; 
    expr->typ.dim       = (DIM_LIST *)NULL;
    expr->value.vals.dn = data; 
 
    return (expr); 
    }

/*-h- E_TERM *tsc_fill_int_expr (typ, val) .....................................
 *                                                                             :
 *      BASE_TYP        typ     - symbol table type of the expression term         :
 *      LCOUNT      val     - value of the expression term                     :
 *                                                                             :
 *      Returns a pointer to an expression term filled as indicated            :
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD                         :
 *                                                                             :
 *.............................................................................:
 */ 
E_TERM *tsc_fill_int_expr (BASE_TYP typ, LCOUNT  val)
    { 
    E_TERM *expr;
 
 
    expr                    = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type            = L_ICON; 
    expr->typ.base_typ      = typ; 
    expr->typ.dim           = (DIM_LIST *)NULL;
    expr->value.vals.val    = val; 
 
    return (expr); 
    }


/*-h- VOID tsc_get_and_append_el (el_head, typ) ................................
 *                                                                             :
 *      E_LIST  *el_head;       - head pointer to linked expression list       :
 *      TDEF    typ             - type of expression to get                    :
 *      WORD    flags           - flags that define how the expression should  :
 *                                  be type checked.  The flags include:       :
 *                                                                             :
 *              SCALAR          - If a scalar can be substituted               :
 *                                for an array.                                :
 *              FORCE_TYP       - Force the expression to one type             :
 *                                if necessary.                                :
 *              NO_CHECK        - Just return the expression, don't            :
 *                                check it for anything.                       :
 *              ANY_ARRAY       - Allow any array dimensions (but don't        :
 *                                accept scalars).                             :
 *              CAST_NUMERIC    - Casts any mismatched numeric expressions     :
 *                                to the expected type.  Works only            :
 *                                on scalars.                                  :
 *              CAST_WIDER_NUM  - Casts any numeric to the expected            :
 *                                type as long as the expected type            :
 *                                is wider than the found type.  Works         :
 *                                only on scalars.                             :
 *              CAST_STRING     - Casts an numeric into a string.  Works only  :
 *                                on scalars.                                  :
 *              DEFAULT_TC      - Default type checking (== FORCE_TYP).        :
 *                                                                             :
 *                                                                             :
 *      Tsc_append_el gets an expression list and appends it to end of linked  :
 *      expression list.                                                       :
 *                                                                             :
 *  USAGE:  tsc_get_and_append_el (&el_foo, word_typ, DEFAULT_TC)              :
 *                                                                             :
 *.............................................................................:
 */ 
VOID tsc_get_and_append_el (E_LIST  **el_head, TDEF typ, WORD flags)
    { 
    tsc_append_el (el_head, tsc_get_el (typ, flags));

    return;
    }

/*-h- E_LIST *tsc_get_el (typ, flags) ..........................................
 *                                                                             :
 *      TDEF    typ             - type of expression to get                    :
 *      WORD    flags           - flags that define how the expression should  :
 *                                  be type checked.  The flags include:       :
 *                                                                             :
 *              SCALAR          - If a scalar can be substituted               :
 *                                for an array.                                :
 *              FORCE_TYP       - Force the expression to one type             :
 *                                if necessary.                                :
 *              NO_CHECK        - Just return the expression, don't            :
 *                                check it for anything.                       :
 *              ANY_ARRAY       - Allow any array dimensions (but don't        :
 *                                accept scalars).                             :
 *              CAST_NUMERIC    - Casts any mismatched numeric expressions     :
 *                                to the expected type.  Works only            :
 *                                on scalars.                                  :
 *              CAST_WIDER_NUM  - Casts any numeric to the expected            :
 *                                type as long as the expected type            :
 *                                is wider than the found type.  Works         :
 *                                only on scalars.                             :
 *              CAST_STRING     - Casts an numeric into a string.  Works only  :
 *                                on scalars.                                  :
 *              DEFAULT_TC      - Default type checking (== FORCE_TYP).        :
 *                                                                             :
 *                                                                             :
 *      Tsc_get_el returns an elist element that contains an                   :
 *      expression of the desired type                                         :
 *                                                                             :
 *.............................................................................:
 */ 
E_LIST *tsc_get_el (TDEF typ, WORD flags)
    { 

    E_LIST  *el; 

 
    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = get_expr (typ, flags); 
    return (el); 
    }

/*-h- E_LIST *tsc_fill_expr_el(E_TERM *expr) ...................................
 *                                                                             :
 *      tsc_fill_expr_el() returns an elist that contains the expression       :
 *      that has been passed in as an argument.                                :
 *      CAUTION: this function assumes the expression is valid -- no checking  :
 *               is done.                                                      :
 *                                                                             :
 *.............................................................................:
 */ 
E_LIST *tsc_fill_expr_el(E_TERM *expr)
    { 

    E_LIST  *el; 

 
    el          = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = expr;
    return (el); 
    }


/*-h- E_LIST *tsc_get_int_cast_to_lword () .....................................
 *                                                                             :
 *      Tsc_get_int_cast_to_lword returns an elist that contains an integer    :
 *      expression that has been cast to an lword length.                      :
 *                                                                             :
 *.............................................................................:
 */ 
E_LIST *tsc_get_int_cast_to_lword (void)
    { 
    E_LIST  *el; 
    E_LIST  *el_cast; 


    el = tsc_get_el (int_typ, DEFAULT_TC);

    if (el->expr->typ.base_typ == ST_WORD)
        {
        el_cast = tsc_fill_int_el (ST_WORD, 0);

        tsc_append_el (&el_cast, el);
        }

    else
        el_cast = el;

    return (el_cast); 
    }

/*-h- VOID tsc_need_ck_opt_errs (t, id, opt_err, ... , default) ................
 *                                                                             :
 *      LEX_VAL         t           - type of token needed                     :
 *      TEXT            *id         - id string of token needed                :
 *      TSC_OPT         opt_err;    - option error info. for last option       :
 *          ...                                                                :
 *                                                                             :
 *      TSC_OPT         default;    - option error info. for no options        :
 *                                                                             :
 *      Tsc_need_ck_opt_errs checks for the specified token type.  If it is    :
 *      not found, an error message is printed out based on which of the       :
 *      previous options have been found, prompting for a correct input.       :
 *                                                                             :
 *                                                                             :
 *  EXAMPLE:    set tm to speak [| loudly |]  [to |me |]  in |English|         :
 *                               | softly |       |you|      |French |         :
 *                                                           |German |         :
 *                      stren_opt^    rcvr_opt^                                :
 *                                                                             :
 *      TSC_OPT      def_opt;                                                  :
 *      TSC_OPT      stren_opt;                                                :
 *      TSC_OPT      rcvr_opt;                                                 :
 *                                                                             :
 *  Structure initialization:                                                  :
 *                                                                             :
 *  def_opt.found       = YES                                                  :
 *  stren_opt.found     = NO                                                   :
 *  rcvr_opt.found      = NO                                                   :
 *                                                                             :
 *  def_opt.err_txt     = "'loudly', 'softly', 'to', or "                      :
 *  stren_opt.err_txt   = "'to', or "                                          :
 *  rcvr_opt.err_txt    = ""                                                   :
 *                                                                             :
 *  If any option is recognized, the "found" field of that option variable     :
 *          should be set to YES.                                              :
 *                                                                             :
 *  Calling sequence:                                                          :
 *                                                                             :
 *      tsc_need_ck_opt_errs (K_IN, "in", &rcvr_opt, &stren_opt, &def_opt);    :
 *                                                                             :
 *.............................................................................:
 */
VOID tsc_need_ck_opt_errs(LEX_VAL t, const char *id, TSC_OPT *opt, ...)
    {
    TEXT        buffer[MAX_ERR_SIZE];
    TSC_OPT     *curr_opt;
    va_list     ap;

    /*
     *  Test for invalid token.
     */

    if (!found (t))
        {
        /*
         *  Find last option found and print associated error message.
         */
        va_start (ap, opt);
        curr_opt    = opt;

        while (curr_opt->found == NO)
            curr_opt = va_arg (ap, TSC_OPT *); 

        va_end (ap);
        sprintf (buffer, "%s'%s'", curr_opt->err_txt, id);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), buffer);
        }

    return;
    }

/*-h- VOID tsc_need_id_ck_opt_errs (t, id, opt_err, ... , default) .............
 *                                                                             :
 *      TEXT            *id         - id string of token needed                :
 *      TSC_OPT         opt_err;    - option error info. for last option       :
 *          ...                                                                :
 *                                                                             :
 *      TSC_OPT         default;    - option error info. for no options        :
 *                                                                             :
 *      Tsc_need_id_ck_opt_errs checks for the specified token id.  If it is :
 *      not found, an error message is printed out based on which of the       :
 *      previous options have been found, prompting for a correct input.       :
 *                                                                             :
 *                                                                             :
 *  EXAMPLE:    set tm to speak [| loudly |]  [to |me |]  in |English|         :
 *                               | softly |       |you|      |French |         :
 *                                                           |German |         :
 *                      stren_opt^    rcvr_opt^                                :
 *                                                                             :
 *      TSC_OPT      def_opt;                                                  :
 *      TSC_OPT      stren_opt;                                                :
 *      TSC_OPT      rcvr_opt;                                                 :
 *                                                                             :
 *  Structure initialization:                                                  :
 *                                                                             :
 *  def_opt.found       = YES                                                  :
 *  stren_opt.found     = NO                                                   :
 *  rcvr_opt.found      = NO                                                   :
 *                                                                             :
 *  def_opt.err_txt     = "'loudly', 'softly', 'to', or "                      :
 *  stren_opt.err_txt   = "'to', or "                                          :
 *  rcvr_opt.err_txt    = ""                                                   :
 *                                                                             :
 *  If any option is recognized, the "found" field of that option variable     :
 *          should be set to YES.                                              :
 *                                                                             :
 *  Calling sequence:                                                          :
 *                                                                             :
 *      tsc_need_id_ck_opt_errs ("in", &rcvr_opt, &stren_opt, &def_opt);       :
 *                                                                             :
 *.............................................................................:
 */
VOID tsc_need_id_ck_opt_errs (const char *id, TSC_OPT *opt, ...)
    {
    TEXT        buffer[MAX_ERR_SIZE];
    TSC_OPT     *curr_opt; 
    va_list     ap;
    

    /*
     *  Test for invalid token.
     */

    if (!found_id (id))
        {
        /*
         *  Find last option found and print associated error message.
         */ 
        va_start (ap, opt);
        curr_opt    = opt;

        while (curr_opt->found == NO)
            curr_opt = va_arg (ap, TSC_OPT *);

        va_end (ap);       
        sprintf (buffer, "%s'%s'", curr_opt->err_txt, id);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), buffer);
        }

    return;
    }

/*-h- FP_LIST *tsc_parse_at_event (opcode, at_opt) .............................
 *                                                                             :
 *      LCOUNT      opcode        - opcode at event function packet.           :
 *      TSC_OPT     *at_opt;      - pointer to option error structure.         :
 *                                                                             :
 *      Tsc_parse_at_event parses an "at event <wexpr>" expression and returns :
 *          a function packet containing the opcode and expression list if     :
 *          expression is found otherwise returns NULL;                        :
 *                                                                             :
 *  USAGE:  fp_event = tsc_parse_at_event (TM_PREPARE_EVT, &at_opt);           :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *tsc_parse_at_event (LCOUNT opcode, TSC_OPT *at_opt)
    {
    E_LIST  *el_event; 
    FP_LIST *fp_event;


    /*
     *  ... :   [at event <wexpr>] ;
     */

    if (found (K_AT))
        {
        at_opt->found = YES;

        need_id ("event");

        el_event    = tsc_get_el (word_typ, DEFAULT_TC);
        fp_event    = tsc_build_fp (opcode, el_event);
        }

    else 
        fp_event = 0;

    return (fp_event);
    }                           

/*-h- FP_LIST *tsc_parse_bank_option (opcode) ..................................
 *                                                                             :
 *      WORD    opcode;     - opcode of bank set routine                       :
 *                                                                             :
 *      Parses analog pin 'bank <wexpr>' option.                               :
 *                                                                             :
 *.............................................................................:
 */
FP_LIST *tsc_parse_bank_option (WORD    opcode)
    {
    E_LIST  *el_bank;
    FP_LIST *fp_bank_opt;


    /*
     *  ... :   [bank <wexpr>] ... ;
     */

    if (found_id ("bank"))
        {
        el_bank = tsc_get_el (word_typ, DEFAULT_TC);
        fp_bank_opt = tsc_build_fp (opcode, el_bank);
        }

    else   
        fp_bank_opt = (FP_LIST *)NULL;

    return (fp_bank_opt);
    }


/*-h- FP_LIST *tsc_parse_ch_expr (typ, set_size, w_op, s_op, l_op) .............
 *                                                                             :
 *      TDEF    typ         - type of expression to get.                       :
 *      WORD    set_size    - maximum number of channels in the set.           :
 *      LCOUNT  w_op        - opcode for <wexpr> channel set function.         :
 *      LCOUNT  s_op        - opcode for <set_expr> channel set function.      :
 *      LCOUNT  l_op        - opcode for const <list_expr> channel set function.
 *      LCOUNT  l_vd_op     - opcode for variable (vd) <list_expr> channel set function.
 *                                                                             :
 *      Tsc_parse_chan_set parses a channel set expression looking for either  :
 *          a word, set or list depending on the type passed.  It returns a    :
 *          function packet containing the correct opcode and expression list. :
 *                                                                             :
 *.............................................................................:
 */ 
FP_LIST *tsc_parse_ch_expr (TDEF typ, WORD set_size, LCOUNT w_op,
                            LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op)
    { 
    /* map pin to word, pin_list to word_list to match previous behavior */
    return (tsc_parse_ch_pin_expr(typ, set_size, w_op, s_op, l_op, l_vd_op, w_op, l_op, l_vd_op));
    } 


/*-h- FP_LIST *tsc_parse_ch_pin_expr(typ, set_size, w_op, s_op, l_op, p_op, pl_op, pl_vd_op)
**
**      TDEF    typ         - type of expression to get.
**      WORD    set_size    - maximum number of channels in the set.
**      LCOUNT  w_op        - opcode for <wexpr> channel set function.
**      LCOUNT  s_op        - opcode for <set_expr> channel set function.
**      LCOUNT  l_op        - opcode for const <list_expr> channel set function.
**      LCOUNT  l_vd_op     - opcode for variable (vd) <list_expr> channel set function.
**      LCOUNT  p_op        - opcode for pin function.
**      LCOUNT  pl_op       - opcode for pin list function.
**      LCOUNT  pl_vd_op    - opcode for variable (vd) pin list function.
**
**      Tsc_parse_chan_pin_expr parses a channel set expression looking for either
**          a word, set or list depending on the type passed.  It returns a
**          function packet containing the correct opcode and expression list.
*/ 
FP_LIST *tsc_parse_ch_pin_expr (TDEF typ, WORD set_size, LCOUNT w_op,
                                LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op,
                                LCOUNT p_op, LCOUNT pl_op, LCOUNT pl_vd_op)
    {
    E_LIST  *el;
    FP_LIST *fp_chan;
                
    /*
    **  ... CHAN:   <ch_expr> ... ;
    */
 
    el = tsc_get_el (typ, DEFAULT_TC);
    fp_chan = tsc_make_ch_pin_expr (el, set_size, w_op, s_op, l_op, l_vd_op, p_op, pl_op, pl_vd_op);
       
    return (fp_chan);
    }


/*-h- FP_LIST *tsc_make_ch_expr (el, set_size, w_op, s_op, l_op, l_vd_op) ......
 *                                                                             :
 *      E_LIST  *el         - The elist to make the fp_list out of.            :
 *      WORD    set_size    - maximum number of channels in the set.           :
 *      LCOUNT  w_op        - opcode for <wexpr> channel set function.         :
 *      LCOUNT  s_op        - opcode for <set_expr> channel set function.      :
 *      LCOUNT  l_op        - opcode for const <list_expr> channel set function.
 *      LCOUNT  l_vd_op     - opcode for variable (vd) <list_expr> channel set function.
 *                                                                             :
 *      Tsc_make_chan_set creates a function packet from an elist of a channel :
 *      set expression.  It looks for either a word, set or list depending on  :
 *      the type passed.  It returns a function packet containing the correct  :
 *      opcode and expression list.                                            :
 *                                                                             :
 *.............................................................................: */
FP_LIST *tsc_make_ch_expr (E_LIST *el, WORD set_size, LCOUNT w_op,
                           LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op)
    { 
    /* map pin to word, pin_list to word_list to match previous behavior */
    return (tsc_make_ch_pin_expr(el, set_size, w_op, s_op, l_op, l_vd_op, w_op, l_op, l_vd_op));
    } 


/*-h- FP_LIST *tsc_make_ch_pin_expr (el, set_size, w_op, s_op, l_op, l_vd_op,
**                                   p_op,  pl_op, pl_vd_op) ..
**
**      E_LIST  *el         - The elist to make the fp_list out of.
**      WORD    set_size    - maximum number of channels in the set.
**      LCOUNT  w_op        - opcode for <wexpr> channel set function.
**      LCOUNT  s_op        - opcode for <set_expr> channel set function.
**      LCOUNT  l_op        - opcode for const <list_expr> channel set function.
**      LCOUNT  l_vd_op     - opcode for variable (vd) <list_expr> channel set function.
**      LCOUNT  p_op        - opcode for pin function.
**      LCOUNT  pl_op       - opcode for pin list function.
**      LCOUNT  pl_vd_op    - opcode for variable (vd) pin list function.
**
**      Tsc_make_chan_set creates a function packet from an elist of a channel
**      set expression.  It looks for either a word, set, list, pin, or pin list depending
**      on the type passed.  It returns a function packet containing the correct
**      opcode and expression list.
*/
FP_LIST *tsc_make_ch_pin_expr (E_LIST *el, WORD set_size, LCOUNT w_op,
                           LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op,
                           LCOUNT p_op, LCOUNT pl_op, LCOUNT pl_vd_op)
    { 
    FP_LIST *fp_chan;

    switch (el->expr->typ.base_typ) 
        {
        case ST_WORD:
            fp_chan = tsc_build_fp (w_op, el);
            break;

        case ST_PIN:
            fp_chan = tsc_build_fp (p_op, el);
            break;

        case ST_SET:
            el->size    = set_size;
            fp_chan     = tsc_build_fp (s_op, el);
            break;

        case ST_LIST:
            if (el->expr->e_type == X_LISTCON)
                fp_chan = tsc_build_fp (l_op, el);

            else
                {
                el->flags   = VD_DATA;
                fp_chan     = tsc_build_fp (l_vd_op, el); 
                }

            break;

        case ST_PIN_LIST:
            if (el->expr->e_type == X_LISTCON)
                fp_chan = tsc_build_fp (pl_op, el);

            else
                {
                el->flags   = VD_DATA;
                fp_chan     = tsc_build_fp (pl_vd_op, el); 
                }

            break;
        default:
            printf("Error in tsc_make_ch_pin_expr: unknown base_typ: %ld\n",
                   el->expr->typ.base_typ);
            return (FP_LIST *)NULL;
        }
       
    return (fp_chan);
    }
