/* t_stmts_util.c - Parser utilities for LTX2 test statements. 
 */ 

/*  
 *      Copyright 1988-1994, LTX Corporation, Westwood, MA  
 */

/* 
 * T_STMTS_UTIL.C - Parser utilites for LTX2 test statements. 
 * 
 *      EXPORT  E_LIST  *get_elist (typ) 
 *      EXPORT  FP_LIST *fill_fp (opcode, elist) 
 *      EXPORT  E_TERM  *fill_set_expr (size, value)
 *      EXPORT  E_LIST  *fill_set_elist (size, value) 
 *      EXPORT  E_TERM  *fill_int_expr (typ, val)
 *      EXPORT  E_LIST  *fill_string_elist (TEXT *val)
 *      EXPORT  E_LIST  *fill_eterm_elist (E_TERM *e_term)
 *      EXPORT  E_LIST  *fill_int_elist (typ, data) 
 *      EXPORT  FP_LIST *fill_wd_fp (opcode, data) 
 *      EXPORT  FP_LIST *fill_int_fp (opcode, data) 
 *      EXPORT  E_TERM  *fill_flt_expr (typ, val)
 *      EXPORT  E_LIST  *fill_flt_elist (typ, data) 
 *      EXPORT  FP_LIST *fill_flt_fp (opcode, data) 
 *      EXPORT  E_TERM  *fill_bool_expr (val)
 *      EXPORT  E_TERM  *fill_str_expr (val)
 *      EXPORT  STMT    *fill_ap_rd (s, opcode, len, lval) 
 *      EXPORT  STMT    *fill_ap_wrt (s, num, fp) 
 *      EXPORT  STMT    *filla_ap_wrt (s, num, fp) 
 *      EXPORT  STMT    *fillad_ap_wrt (s, num, fp, elp) 
 *      EXPORT  FP_LIST *get_ap_ch_fp (typ) 
 *      EXPORT  E_LIST  *get_ap_alopt () 
 *      EXPORT  WORD    get_dps_alopt () 
 *      EXPORT  E_LIST  *get_tmu_alopt () 
 *      EXPORT  FP_LIST *get_dps_ch_fp (typ) 
 *      EXPORT  E_LIST  *get_sgpib_dev () 
 *      EXPORT  E_LIST  *get_list () 
 *      EXPORT  E_LIST  *get_ms_ptn_array () 
 *      EXPORT  E_LIST  *get_thm_id () 
 *      EXPORT  E_LIST  *get_wd_set_list () 
 *      EXPORT  E_LIST  *get_wd_set () 
 *      EXPORT  BOOL    stab (tab, hi, s, size, val)
 *      EXPORT  WORD    rd_addr (l_code, w_code, f_code, s)
 *
 *  Revision History:  
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  08-08-94    Ken     Fixed Sun Compiler problem by taking out lcalloc
 *  08-04-94    Ken     Fixed Sun Compiler incredible garbage bug in stab()
 *  08-03-94    Ken     Fixed Sun compiler problems with fill_ap_wrt
 *  06-23-94    Ken     Fixed bug in fill_ap_wrt... corrected some indenting
 *  94-Apr-20   alski   Put fix back in and fixed bug in it.
 *  94-Apr-20   alski   Backed out last change with ifdef of
 *                      LTX_FILL_AP_WRT_FIX.
 *  94-Apr-12    scott    Changed the variable number of arguments to be
 *            the new style (varargs) instead of the old way
 *            which just played games with the stack pointer.
 *             I also fixed up all those tedious "-h-" header
 *            lines so they match the function definition.
 *            Also, now there is only one indenting style.  Yea!
 *  94-Mar-02   alski    changed new_lcalloc to calloc.
 *  94-Jan-27   alski    cleaned up a bunch of anachronisms.
 *  93-Jun-21   RTP    merge 4.4.1 into 4.5
 *  93-02-28    RTP    added arguments opcode and set_size to 
 *            convert_list_to_set for vmshr
 *  11-04-91    judd    ANSI Task Force
 *  09-19-91    FLB     Changed routine rd_addr to also allow reading 
 *            information into arrays.  This is for checking 
 *            answers from multiple controllers.
 *  05-10-91    RTP    Added convert_list_to_set for ccc
 *  02-27-91    FLB    Deleted import of ap_set_bsize.  It is not
 *            used anywhere.
 *  09-21-90    FLB    Deleted include of pm_opcodes.h since it is not needed.
 *  09-05-90    FLB    Added routine fill_set_expr and fill_set_elist so that 
 *            constant sets can be created by the compiler.
 *            Changed expr->value... into expr->value.vals... 
 *            (8 places) to eliminate compiler warnings about 
 *            the partial member reference into the union 
 *            without mentioning the struct field.  Improved error 
 *            message in routine get_thm_id.
 *  09-Nov-89   ALEX    Added in "get_thm_id ()" the option "bank <wexpr>"
 *  19-Jan-89   DAW    Changed include of ms_ap.h to ms_ap_const.h .
 *  16-NOV-88   DAW    Changed ap_bank to fp_bank.
 *  24-Aug-88   DAW    Cleaned up code with /user/dave/com/c_filter.
 *  19-Aug-88   DAW    Deleted definition of GLBL_EOAP and substituted
 *            correct def. TM_EOAP for it in rd_addr ().
 *  13-Jul-88   DAW    Added Header.
 *            Cleaned up code and routine headers.
#include <util/ltx_trans_path.h>
 *            Changed #include <ltx_std.h> to "include/ltx_std.h".
 *            Changed fill_ap_rd () and rd_addr () to use global 
 *            device info "fp_dev" instead of passing in the
 *            device number as an parameter.
 */ 
 
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include "include/ltx_std.h"
#include "include/t_stmts_util.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/ipcm.h"
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/ap_fcttab.h"
#include "include/ap_ap_const.h"
#include "include/ms_ap_const.h"
#include "include/saps.h"
#include "include/thm_ops.h"
#include "include/sysgpib.h"
#include "include/dps_opcodes.h"
#include "include/tmu_opcodes.h"
#include "include/bif.h"
#include "include/expr.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/panic.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/tsc_subs.h"
#include "include/tm_types.h"

/**************************************************************/
/* The following stuff is particular to fill_ap_vd_write()    */
/**************************************************************/
typedef struct 
    {
    WORD    num_elem;
    WORD    max_elem;
    E_LIST  **el_data;
    }  EL_ARRAY;

PRIVATE BOOL add_all_vd_elists_to_array ( FP_LIST *fp, EL_ARRAY *el_list );
PRIVATE VOID swap_el_values ( E_LIST *item1, E_LIST *item2 );

#define VD_DATA_MAX_ITEMS 100
#define MAX_FUNCTION_PKTS 10   /* expand as necessary */
/**************************************************************/

/*-h- E_LIST *get_elist_flg (TDEF typ, WORD flags) 
 * 
 *       typ   - type of expression to get
 *       flags - flags that define how the expression 
 *               should be type checked.  A listing of the 
 *               possible flags is available at
 *               ltx2/t_stmts_util.c : get_expr()
 */
E_LIST *get_elist_flg (TDEF  typ, WORD flags)
    {
    E_LIST  *el; 

    el      = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = get_expr (typ, flags); 
    return (el); 
    }

/*-h-   E_LIST *get_elist (TDEF typ) 
 *
 *      TDEF    typ     - type of expression to get
 *
 *      Get_elist returns an elist element that contains an
 *      expression of the desired type
 *
 */ 
E_LIST *get_elist (TDEF  typ)
    { 

    E_LIST  *el; 

    el      = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = get_expr (typ, DEFAULT_TC); 
    return (el); 
    }

/*-h-   FP_LIST *fill_fp (LCOUNT opcode, E_LIST *elist) 
 *
 *      LCOUNT      opcode      - opcode of function packet
 *      E_LIST      *el     - expression list
 *
 *      Fill_fp allocates a function packet and fills it
 *      according to the parameters.
 *
 *
 */ 
FP_LIST *fill_fp (LCOUNT  opcode, E_LIST  *elist)
    { 

    FP_LIST *fp;
 
    fp      = (FP_LIST *) calloc (1, sizeof (FP_LIST)); 
    fp->opcode  = opcode; 
    fp->elist   = elist; 
 
    return (fp); 
    } 


/*-h-   E_TERM *fill_set_expr (WORD size, LWORD value) 
 *
 *      WORD    size    - number of significant bits in the set
 *      LWORD    value   - value of the set's least significant LWORD
 *
 *      Returns a pointer to an expression term filled as a set of indicated
 *      size containing the value in the LWORD.  Value is shortened to a WORD
 *      if allowed by set_size.
 *
 */ 
E_TERM *fill_set_expr (WORD size, LWORD   value)
    { 

    E_TERM *expr;
    WORD    val_size;
    WORD   *wptr;
 
    expr        = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type    = X_SETCON; 
    expr->typ.base_typ    = ST_SET;        /* TDEF */
    expr->value.vals.set.setlen = size;        /* VAL.SET */

    if (size > 0)
        {
        val_size = (size + ((sizeof(WORD) * 8) - 1)) / (sizeof(WORD) * 8);
        expr->value.vals.set.setptr = (WORD *) calloc (val_size, sizeof(WORD));
        
        if (val_size == 1)
            {
            expr->value.vals.set.setptr[0] = (WORD) value;
            }
        else 
            {
            wptr = ((WORD *) &value);
            expr->value.vals.set.setptr[(val_size - 2)] = wptr[0];
            expr->value.vals.set.setptr[(val_size - 1)] = wptr[1];
            }
        }
    return (expr); 
    }

/*-h-   E_LIST *fill_set_elist (WORD size, LWORD value)
 *
 *      WORD    size    - number of significant bits in the set
 *      LWORD    value   - value of the set's least significant LWORD
 *
 *      Returns a pointer to an expression list filled as a set of indicated
 *      size containing the value in the LWORD.  Value is shortened to a WORD
 *      if allowed by set size.
 *
 */ 
E_LIST *fill_set_elist (WORD    size, LWORD   value)
    { 
    E_LIST  *el;

    el      = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = fill_set_expr (size, value); 
    el->size    = size;
 
    return (el); 
    }

/*-h-   E_TERM *fill_int_expr (BASE_TYP typ, LCOUNT val)
 *
 *      BASE_TYP    typ     - symbol table type of the expression term
 *      LCOUNT    val     - value of the expression term
 *
 *      Returns a pointer to an expression term filled as indicated
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD
 *
 */ 
E_TERM *fill_int_expr (BASE_TYP typ, LCOUNT  val)
    { 

    E_TERM *expr;
 
    expr        = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type    = L_ICON; 
    expr->typ.base_typ    = typ; 
    expr->typ.dim    = (DIM_LIST *)NULL;
    expr->value.vals.val= val; 
 
    return (expr); 
    }


/*-h-   E_LIST *fill_string_elist (const char *val)
 *
 *      const char    *val    - The string to pack in an elist
 *
 *      Returns a pointer to an expression list filled as indicated
 *      Must be of typ ST_STRING
 *
 */ 
E_LIST *fill_string_elist (const char *val)
    { 
    E_LIST  *el;

    el        = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr  = fill_str_expr (val); 
 
    return (el); 
    }

/*-h-   E_LIST *fill_eterm_elist (E_TERM *e_term)
 *
 *      E_TERM *e_term - The e_term to put in the e_list.
 *
 *      Returns a pointer to an expression list filled with an e_term.
 */ 
E_LIST *fill_eterm_elist (E_TERM *e_term)
    { 
    E_LIST  *el;

    el        = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr  = e_term;
 
    return (el); 
    }


/*-h-   E_LIST *fill_int_elist (BASE_TYP typ, LCOUNT data)
 *
 *      BASE_TYP    typ     - symbol table type of the expression term
 *      LCOUNT    val     - value of the expression term
 *
 *      Returns a pointer to an expression list filled as indicated
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD
 *
 */ 
E_LIST *fill_int_elist (BASE_TYP    typ, LCOUNT  data)
    { 
    E_LIST  *el;

    el        = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = fill_int_expr (typ, data); 
 
    return (el); 
    }

/*-h-   FP_LIST *fill_wd_fp (LCOUNT opcode, WORD data)
 *
 *      LCOUNT    opcode      - opcode of function packet
 *      WORD    data    - data to save as expression list
 *
 *      Fill_fp allocates a function packet and fills it
 *      according to the parameters.
 *
 */ 
FP_LIST *fill_wd_fp (LCOUNT opcode, WORD data)
    {
 
    return (fill_fp (opcode, fill_int_elist (ST_WORD, data)));
    }

/*-h-   FP_LIST *fill_int_fp (LCOUNT opcode, WORD data) 
 *
 *      LCOUNT      opcode      - opcode of function packet
 *      WORD    data    - data to save as expression list
 *
 *      Fill_fp allocates a function packet and fills it
 *      according to the parameters. 
 *
 */ 
FP_LIST *fill_int_fp (LCOUNT  opcode, LWORD   data)
    {
 
    return (fill_fp (opcode, fill_int_elist (ST_INTEGER, data)));
    }

/*-h-   E_TERM *fill_flt_expr (BASE_TYP typ, DOUBLE val)
 *
 *      BASE_TYP    typ     - symbol table type of the expression term
 *      DOUBLE    val     - value of the expression term
 *
 *      Returns a pointer to an expression term filled as indicated
 *      Must be of typ ST_FLOAT or ST_DOUBLE
 *
 */ 
E_TERM *fill_flt_expr (BASE_TYP    typ, DOUBLE  val)
    { 

    E_TERM  *expr;
 
    expr        = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type    = L_FCON; 
    expr->typ.base_typ  = typ; 
    expr->typ.dim       = (DIM_LIST *)NULL;
    expr->value.vals.dn = val; 
 
    return (expr); 
    }

/*-h-   E_LIST *fill_flt_elist (BASE_TYP typ, DOUBLE data)
 *
 *      BASE_TYP    typ     - symbol table type of the expression term
 *      DOUBLE    val     - value of the expression term
 *
 *      Returns a pointer to an expression list filled as indicated
 *      Must be of typ ST_FLOAT or ST_DOUBLE
 *
 */ 
E_LIST *fill_flt_elist (BASE_TYP typ, DOUBLE  data)
    { 

    E_LIST  *el;

    el      = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    el->expr    = fill_flt_expr (typ, data); 
 
    return (el);
    }

/*-h-   FP_LIST *fill_flt_fp (LCOUNT opcode, DOUBLE data)
 *
 *      LCOUNT    opcode    - opcode of function packet
 *      DOUBLE    data    - data to save as expression list
 *
 *      Fill_fp allocates a function packet and fills it
 *      according to the parameters.
 *
 */ 
FP_LIST *fill_flt_fp (LCOUNT  opcode, DOUBLE  data)
    {
 
    return (fill_fp (opcode, fill_flt_elist (ST_FLOAT, data)));
    }

/*-h-   E_TERM *fill_bool_expr (BOOL val) 
 *
 *      BOOL    val     - value of the expression term:
 *
 *      Returns a pointer to an expression term filled as indicated
 *      Must be of typ ST_INTEGER, ST_LWORD or ST_WORD
 *
 */ 
E_TERM *fill_bool_expr (BOOL    val)
    { 

    E_TERM  *expr;
 
    expr        = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type    = L_BCON; 
    expr->typ.base_typ     = ST_BOOLEAN; 
    expr->typ.dim    = (DIM_LIST *)NULL;
    expr->value.vals.val= val; 
 
    return (expr); 
    }

/*-h-   E_TERM *fill_str_expr (const char *val)
 *
 *      const char  *val     - value of the expression term
 *
 *      Returns a pointer to an expression term filled as indicated
 *      Val is a normal C string.
 *
 */ 
E_TERM *fill_str_expr (const char *val)
    { 

    E_TERM *expr;
 
    expr            = (E_TERM *) calloc (1, sizeof (E_TERM)); 
    expr->e_type        = L_SCON; 
    expr->typ.base_typ        = ST_STRING; 
    expr->typ.dim        = (DIM_LIST *)NULL;
    expr->value.vals.str.slen    = strlen (val); 
    expr->value.vals.str.sptr    = (TEXT *) calloc (1, strlen (val) + 1);
    strcpy (expr->value.vals.str.sptr, val);

    return (expr); 
    }


/*-h-   STMT *fill_ap_rd (STMT *s, WORD opcode, WORD len, LVAL *lval)
 *
 *      STMT    *s      - pointer to statement to be filled
 *      WORD    opcode  - the opcode to be sent to the device
 *      WORD    len     - length of the packet
 *      LVAL    *lval   - description of the lvalue
 *
 *      Returns a pointer to the read action packet statement,
 *      filled as indicated
 *
 */ 
STMT *fill_ap_rd (STMT *s, WORD opcode, WORD len, LVAL *lval)
    {   

    s->s_type            = AP_READ; 
    s->typ.read_ap.device    = (WORD) fp_dev->opcode;
    s->typ.read_ap.opcode    = opcode;
    s->typ.read_ap.length    = len; 
    s->typ.read_ap.l_value    = *lval; 
 
    return (s);
    }


/*-h- EXPORT STMT *fill_ap_vd_wrt (STMT *s, COUNT num, ... )
 * 
 *       s   - statement to fill
 *       num - The number of function packets
 *       ... - The list of function packets
 *
 *   NOTES: THIS STATEMENT CAUSES THE 'dp_stmt' COMMAND IN LED TO
 *          RETURN INCORRECT DATA FOR SAP's for non TC drivers.
 *
 *          ALSO NOTE THAT IF ONE HAS TO SEND TWO ACTION PACKETS FROM
 *          THE SAME LINE OF CADENCE, THIS FUNCTION MAY HAVE PROBLEMS.
 *          IT REARRANGES THE ELISTS, SO IF IT GETS APPLIED TWICE TO THE
 *          SAME ELIST, IT MAY PUT IT IN THE WRONG PLACE.  THE SAFE THING
 *          TO DO IN THIS CASE IS TO BUILD UP THE ACTION PACKETS FROM
 *          E_TERMS.  THE SMS SYNTAX FILE SHOWS EXAMPLES OF THIS.
 *
 *    Intended as a replacement for fill_ap_wrt(), it should work
 *    whether there is vd data or not.  This function reorders the SAP
 *    elists inside the respective function packets.  This ensures that
 *    they come out in the right order in the TM.  This works for up to
 *    VD_DATA_MAX_ITEMS (arbitrary) vd elist items.
 *
 *    The method here:
 *        1) Set up a function packet array for the input arguments
 *           so they can be passed on to fill_ap_write().
 *           Set up an array element for each E_LIST*
 *           with the VD_DATA flag in all the function packets.
 *           Increment the # elements of the array to the
 *           new list size every time a VD ELIST* is added.
 *        2) Loop through the list of VD ELIST pointers and
 *           swap the data elements of the ELISTs.  The pointers
 *           can not be swapped wholesale because the 'next' field
 *           must be maintained.
 *
 *    The pointer to the filled statement is returned.  Null if there
 *    is a problem.
 */
EXPORT STMT *fill_ap_vd_wrt (STMT *s, COUNT num, ... )
    {
    E_LIST      *buf[VD_DATA_MAX_ITEMS];
    EL_ARRAY    el_list = { 0, VD_DATA_MAX_ITEMS, NULL };
    va_list     va_fp;
    FP_LIST     *this_fp;
    FP_LIST     *fp[MAX_FUNCTION_PKTS];
    WORD        half_num_elem;
    WORD        tail_index;
    WORD        i;

    el_list.el_data = buf;  /* stupid apollo compiler !! */
    
    /* Step #1: */
    /* Start the variable parm stuff, and absorb the first
     * function packet, as it is assumed to be the device
     */
    va_start(va_fp, num);         
    this_fp = va_arg(va_fp, FP_LIST *);
    fp[0] = this_fp;
    
    /* For each function packet, add to the VD Elist Array */
    for ( i = 1; i < num;  i++ )  
        {
        this_fp = va_arg(va_fp, FP_LIST *);
        fp[i] = this_fp;
        
        /* If the function packet is a linked list, do each link */
        for ( ; this_fp; this_fp = this_fp->next )
            {
            if ( ! add_all_vd_elists_to_array ( this_fp, &el_list ) )
                {
                return NULL;    /* Oops, we screwed up! */
                }
            }
        }
    va_end(va_fp);

    /* Step #2: */
    /* Ok, Now that the array is built up, swap the elements of the array.
    *  If it is a tc-based tm, don't do anything.
    */
    if ( s->typ.write_ap.device > MAX_TC_TM )  /* If it is a non-TC tm */
        {
        half_num_elem = el_list.num_elem/2;
        for ( i = 0; i < half_num_elem; i++ )
            {
            tail_index = el_list.num_elem - ( i + 1 ); 
            swap_el_values ( el_list.el_data[i], el_list.el_data[tail_index] );
            }
        }

    /* This is ugly, but effective.  Expand as necessary */
    switch ( num )
        {
        case 1:
            return ( fill_ap_wrt (s, num, fp[0] ) );
        case 2:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1] ) );
        case 3:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2] ) );
        case 4:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3] ) );
        case 5:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4] ) );
        case 6:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4], fp[5] ) );
        case 7:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4], fp[5], fp[6] ) );
        case 8:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4], fp[5], fp[6], fp[7] ) );
        case 9:                      
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4], fp[5], fp[6], fp[7], fp[8] ) );
        case 10:                     
            return ( fill_ap_wrt (s, num, fp[0], fp[1], fp[2], fp[3], fp[4], fp[5], fp[6], fp[7], fp[8], fp[9] ) );
        default:
            ;  /* Fallthrough */
        }
    
    return NULL;  /* only gets here if there is a problem. */
    }



/*-h- PRIVATE BOOL add_all_vd_elists_to_array ( FP_LIST *fp, EL_ARRAY *el_list ) 
 * 
 *       *fp      -  The function packet holding the elists
 *       *el_list -  The array to add to
 *
 *    This function adds all the vd elists for a single function packet
 *    to the elist array.  It returns False if there is a problem.
 */
PRIVATE BOOL add_all_vd_elists_to_array ( FP_LIST *fp, EL_ARRAY *el_list )
    {
    E_LIST      *el;

    /* If the elist is a linked list, do each link */
    for ( el = fp->elist; el; el = el->next )
       {
       /* If it is vd data, add it to the list */
       if ( el->flags & VD_DATA )
           {
           if ( el_list->num_elem >= el_list->max_elem )  return FALSE;
           el_list->el_data [el_list->num_elem] = el;
           el_list->num_elem++;
           }
       }
    return TRUE;
    }

/*-h- PRIVATE VOID swap_el_values ( E_LIST *item1, E_LIST *item2 ) 
 * 
 *       *item1 - The first item to swap
 *       *item2 - The second item to swap
 *
 *  This function swaps all the data fields in the elists
 *  except the 'next' parameter, which must be maintained.
 */
PRIVATE VOID swap_el_values ( E_LIST *item1, E_LIST *item2 )
    {
    E_LIST      save;

    save.expr  = item1->expr ;
    save.size  = item1->size ;
    save.flags = item1->flags;

    item1->expr  = item2->expr ;
    item1->size  = item2->size ;
    item1->flags = item2->flags;

    item2->expr  = save.expr ;
    item2->size  = save.size ;
    item2->flags = save.flags;
    }

/*-h-   STMT *fill_ap_wrt (STMT *s, COUNT num, ... )
 *
 *      STMT    *s      - statement to fill
 *      COUNT   num     - number of function packets in statement
 *      FP_LIST *fp     - pointer to first function packet,
 *            other function packets are passed as
 *            additional parameters
 *
 *      Fill_ap_wrt fills up a write ap statement of the
 *      new type.  The length is calculated from the function
 *      packets that are passed.  2 is added for the length word
 *      itself and the first fp is ignored as it is assummed to
 *      be the device and the device is not included in the
 *      length.  An fp of NULL is simply ignored.
 *
 */ 
STMT *fill_ap_wrt (STMT *s, COUNT num, ...)
    { 
 
            va_list     va_fp;
             E_LIST      *el;
            FP_LIST        *fp;
    FAST    LCOUNT      len;
            FP_LIST     *lp;
 
    va_start(va_fp, num);        /* Start the variable parm stuff */
    fp = va_arg(va_fp, FP_LIST *);
 
    len        = 2;
    s->s_type    = AP_WRITE; 
    s->typ.write_ap.elist   = 0;    /* pattern/block is never present   */ 
    s->typ.write_ap.fp_list = fp;       /* a device is always present       */ 

    if (s->typ.write_ap.w_ap_flags & PREPARE_TO)
        {
        lp = fp;
        lp = (lp->next = fill_fp (TM_EV_PREPARE_TO, s->typ.write_ap.prep_event));
    
        if (lp->opcode) 
            len += 2; 
    
        for (el = lp->elist; el; el = el->next) 
            len += b_size_expr (el->expr);
        }
    else   
        lp = fp;

    while (--num) 
        {
        fp = va_arg(va_fp, FP_LIST *);
        if (fp) 
            { 
            lp = (lp->next = fp); 
    
            if (lp->opcode) 
                len += 2; 
    
            for (el = lp->elist; el; el = el->next) 
                {
                if ((el->flags & VD_DATA) == NO)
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
                        len += b_size_expr (el->expr);
                    }   
                else    
                    {
                    len += 4;
                    s->typ.write_ap.w_ap_flags |= USE_SAP_F;
                    }
                }
            }
        } 

    va_end(va_fp);
    s->typ.write_ap.length = (WORD) len; 
    return (s);
    }

/*-h-   STMT *filla_ap_wrt (STMT *s, COUNT num, FP_LIST *fp[])
 *
 *      STMT    *s      - statement to fill
 *      COUNT   num     - number of function packets in statement
 *      FP_LIST *fp[]   - pointer to array of function packets
 *
 *      Filla_ap_wrt fills up a write ap statement of the
 *      new type.  The length is calculated from the function
 *      packets that are passed.  2 is added for the length word
 *      itself and the first fp is ignored as it is assummed to
 *      be the device and the device is not included in the
 *      length.  An fp of NULL is simply ignored.
 *
 *      This differs from fill_ap_wrt in that the fp's are
 *      passed as array instead of a series of ptrs.
 *
 */ 
STMT *filla_ap_wrt (STMT *s, COUNT num, FP_LIST *fp[])
    { 

        E_LIST  *el;
        COUNT   index;
    FAST    LCOUNT  len;
        FP_LIST *lp;

    len        = 2;
    s->s_type    = AP_WRITE; 
    s->typ.write_ap.elist   = 0;    /* pattern/block is never present   */ 
    s->typ.write_ap.fp_list = fp[0];    /* a device is always present       */ 
 
    if (s->typ.write_ap.w_ap_flags & PREPARE_TO)
    {
    lp      = fp[0];
    fp[0]   = fill_fp (TM_EV_PREPARE_TO, s->typ.write_ap.prep_event);
    index   = 0;
    }
    else   
    {
    lp      = fp[0];
    index   = 1;
    num--;
    }

    for ( ; num--; index++)
    {
    if (fp[index]) 
        { 
        lp = (lp->next = fp[index]); 

        if (lp->opcode) 
        len += 2; 

        for (el = lp->elist; el; el = el->next) 
        {
        if ((el->flags & VD_DATA) == NO)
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
            len += b_size_expr (el->expr);
            }   

        else    
            {
            len += 4;
            s->typ.write_ap.w_ap_flags |= USE_SAP_F;
            }
        }
        } 
    }

    s->typ.write_ap.length = (WORD) len; 
    return (s);
    }

/*-h-   STMT *fillad_ap_wrt (STMT *s, CONST num, FP_LIST *fp[], E_LIST *elp)
 *
 *      STMT    *s    - statement to fill
 *      COUNT   num     - number of function packets in statement
 *      FP_LIST *fp[]   - pointer to array of function packets
 *      E_LIST  *elp    - pointer to expr list of patterns & data blocks
 *
 *      Fillad_ap_wrt fills up a write ap statement of the
 *      new type.  The length is calculated from the function
 *      packets that are passed.  2 is added for the length word
 *      itself and the first fp is ignored as it is assummed to
 *      be the device and the device is not included in the
 *      length.  An fp of NULL is simply ignored.
 *
 *      This differs from both fill_ap_wrt and filla_ap_wrt in that
 *      it expects an elist of patterns/data blocks.
 *
 */ 
STMT *fillad_ap_wrt (STMT *s, COUNT   num, FP_LIST *fp[], E_LIST  *elp)
    { 

        E_LIST  *el;
        COUNT   index;
    FAST    LCOUNT  len;
        FP_LIST *lp;
        FP_LIST *prep_fp;


    len        = 2;
    s->s_type    = AP_WRITE; 
    s->typ.write_ap.elist   = elp;      /* pattern/block is always present  */ 
    s->typ.write_ap.fp_list = fp[0];    /* a device is always present       */ 
 
    if (s->typ.write_ap.w_ap_flags & PREPARE_TO)
    {
    prep_fp = fill_fp (TM_EV_PREPARE_TO, s->typ.write_ap.prep_event);
    lp      = fp[0];
    fp[0]   = prep_fp;  /* sneak it into line   */
    index   = 0;
    }
    else   
    {
    lp      = fp[0];
    index   = 1;
    num--;
    }

    for ( ; num--; index++)
    {
    if (fp[index]) 
        { 
        lp = (lp->next = fp[index]); 

        if (lp->opcode) 
        len += 2; 

        for (el = lp->elist; el; el = el->next) 
        {
        if ((el->flags & VD_DATA) == NO)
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
            len += b_size_expr (el->expr);
            }   

        else    
            {
            len += 4;
            s->typ.write_ap.w_ap_flags |= USE_SAP_F;
            }
        }
        } 
    }

    s->typ.write_ap.length = (WORD) len; 
    return (s);
    }

/*-h-   FP_LIST *get_dp_ch_fp (TDEF typ)
 *
 *      TDEF    typ     - type of expression to get
 *
 *      Get_dp_ch_fp creates a fct pkt for digital pin channel
 *     identifiers.  It will accept sets, lists, or single
 *    channel identifiers.
 *
 */ 
 
FP_LIST *get_dp_ch_fp (TDEF typ)
    { 
 
    FP_LIST     *chan_set;
    E_LIST      *tmp_el;
 
#define DP_CHAN_SET   1
#define DP_CHAN_LIST  1
#define DP_CHAN_WD    1

    tmp_el = get_elist (typ);

    switch (tmp_el->expr->typ.base_typ) 
    {
    case ST_SET:
        tmp_el->size = dp_set_size;
        chan_set = fill_fp (DP_CHAN_SET, tmp_el);
        break;
    case ST_LIST:
        if (tmp_el->expr->e_type == X_LISTCON)
        {
        chan_set = fill_fp (DP_CHAN_LIST, tmp_el);
        }
        else
        {
        tmp_el->flags = VD_DATA;
        chan_set = fill_fp (DP_CHAN_LIST, tmp_el);
        }
        break;
    case ST_WORD:
        chan_set = fill_fp (DP_CHAN_WD, tmp_el);
        break;
    }
       
    return (chan_set);
    }   


/*-h-   FP_LIST *get_ap_ch_fp (TDEF typ)
 *
 *      TDEF    typ     - type of expression to get
 *
 *      Get_ap_ch_fp creates a fct pkt for analog pin channel
 *      identifiers.  It will accept sets, lists, or single
 *      channel identifiers.
 *
 */ 
FP_LIST *get_ap_ch_fp (TDEF typ)
    { 
 
    FP_LIST *chan_set;
    E_LIST  *tmp_el;

 
    tmp_el = get_elist (typ);

    switch (tmp_el->expr->typ.base_typ) 
    {
    case ST_SET:
        tmp_el->size    = ap_set_size;
        chan_set    = fill_fp (AP_CSET, tmp_el);
        break;

    case ST_LIST:
        if (tmp_el->expr->e_type == X_LISTCON)
        chan_set = fill_fp (AP_C_CLIST, tmp_el);

        else
        {
        tmp_el->flags   = VD_DATA;
        chan_set    = fill_fp (AP_CLIST, tmp_el);
        }

        break;

    case ST_WORD:
        chan_set = fill_fp (AP_SSET, tmp_el);
        break;
    }
       
    return (chan_set);
    }
   
/*-h-   E_LIST *get_ap_alopt (void)
 *
 *      Get_ap_alopt parses the list of ap alarms & returns bitmappe
 *      lwords of the options selcted.  Current alarms processed are:
 *
 *      CLAMP       VLO          MEASURE [VALUE]
 *                          [RANGE]
 *      LIMIT       VHI
 *                       FORCE [VALUE]
 *      COMPARE     CHANNEL ID         [RANGE]
 *                       FORCE [VALUE]
 *      MATRIX      SENSE     GUARD
 *
 */ 
E_LIST *get_ap_alopt (void) 
    { 


    E_LIST  *el;
    LWORD   p_options;
    LWORD   t_options;
    LEX_VAL tk;

    p_options   = 0;
    t_options   = 0;

    if (found_id ("alarms"))
    {
    t_options   = AP_TEMP_ALARM_MASK;
    p_options   = AP_PERM_ALARM_MASK;
    }

    else 
    {
    do
        {
        if (found_id ("clamp"))
        p_options  |= (1 << AP_CLMP_ALARM_ID);

        else if (found_id ("force"))
        {
        if (found_id ("range"))
            p_options  |= (1 << AP_FR_ALARM_ID);

        else if (found_id ("value"))
            p_options  |= (1 << AP_FV_ALARM_ID);

        else
            {
            p_options  |= (1 << AP_FV_ALARM_ID);
            p_options  |= (1 << AP_FR_ALARM_ID);
            }
        }
   
        else if (found (K_MEASURE))
        {
        if (found_id ("range"))
            p_options  |= (1 << AP_MR_ALARM_ID);

        else if (found_id ("value"))
            t_options  |= (1 << AP_MV_ALARM_ID);

        else
            {
            p_options  |= (1 << AP_MR_ALARM_ID);
            t_options  |= (1 << AP_MV_ALARM_ID);
            }
        }   

        else if (found_id ("range"))
        p_options  |= (1 << AP_MRC_ALARM_ID);

        else if (found_id ("vhi"))
        p_options  |= (1 << AP_VHI_ALARM_ID);

        else if (found_id ("vlo"))
        p_options  |= (1 << AP_VLO_ALARM_ID);

        else if (found_id ("limits"))
        p_options  |= (1 << AP_LIM_ALARM_ID);

        else if (found_id ("channel"))
        {
        need_id ("id");
        t_options  |= (1 << AP_DUP_C_ALARM_ID);
        }

        else if (found_id ("compare"))
        t_options  |= (1 << AP_CMP_ALARM_ID);

        else if (found_id ("cbits"))
        t_options  |= (1 << AP_CB_ALARM_ID);

        else if (found_id ("matrix"))
        p_options  |= (1 << AP_MTX_ALARM_ID);

        else if (found_id ("sense"))
        p_options  |= (1 << AP_SNS_ALARM_ID);

        else if (found_id ("guard"))
        p_options  |= (1 << AP_GRD_ALARM_ID);

        else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "alarm identifier");
    
        } while ((tk = get_tok ()) == O_COMMA);
    
    back_tok (tk);   
    need_id ("alarms");
    }

    el        = fill_int_elist (ST_INTEGER, p_options);
    el->next    = fill_int_elist (ST_INTEGER, t_options);

    return (el);
    }

/*-h-   WORD get_dps_alopt (void)
 *
 *      Get_dps_alopt parses the list of dps alarms & returns a bitmapped
 *      word of the options selcted.  Current alarms processed are:
 *
 *      CLAMP            MEASURE [VALUE]
 *                    [RANGE]
 *      LIMIT
 *                FORCE [VALUE]
 *      COMPARE     CHANNEL ID      [RANGE]
 *
 */ 
WORD get_dps_alopt (void) 
    { 

    WORD    options;
    LEX_VAL tk;

 
    options = 0;

    do
    {
    if (found_id ("clamp"))
        options    |= DPS_CLMP_ALARM_MSK;

    else if (found_id ("force"))
        {
        if (found_id ("range"))
        options    |= DPS_FR_ALARM_MSK;

        else if (found_id ("value"))
        options    |= DPS_FV_ALARM_MSK;

        else
        options    |= (DPS_FR_ALARM_MSK | DPS_FV_ALARM_MSK);
        }   

    else if (found (K_MEASURE))
        {
        if (found_id ("range"))
        options    |= DPS_MR_ALARM_MSK;

        else if (found_id ("value"))
        options    |= DPS_MV_ALARM_MSK;

        else
        options    |= (DPS_MR_ALARM_MSK | DPS_MV_ALARM_MSK);
        }   

    else if (found_id ("limits"))
        options    |= DPS_LIM_ALARM_MSK;

    else if (found_id ("channel"))
        {
        need_id ("id");
        options    |= DPS_DUP_C_ALARM_MSK;
        }

    else if (found_id ("compare"))
        options    |= DPS_CMP_ALARM_MSK;

    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "alarm identifier");

    } while ((tk = get_tok ()) == O_COMMA);

    back_tok (tk);   
       
    if (options == 0)
    options = DPS_ALARM_MSK;

    return (options);
    }
   
/*-h-   E_LIST *get_tmu_alopt (void) 
 *
 *      Get_tmu_alopt parses the list of tmu alarms & returns bitmapped    
 *      lwords of the options selcted.
 *
 */ 
E_LIST *get_tmu_alopt (void) 
    { 

    E_LIST  *el;
    LWORD   p_options;
    LWORD   t_options;
    LEX_VAL tk;

 
    p_options   = 0;
    t_options   = 0;

    if (found_id ("alarms"))
    {
    t_options   = TMU_TEMP_ALARM_MSK;
    p_options   = TMU_PERM_ALARM_MSK;
    }
    else
    {
    do
        {
        if (found (K_CLOCK))
        p_options  |= (1 << TMU_PMC_ALARM_ID);

        else if (found_id ("event"))
        p_options  |= (1 << TMU_PME_ALARM_ID);

        else if (found_id ("holdoff"))
        p_options  |= (1 << TMU_HWT_ALARM_ID);

        else if (found_id ("digitizer"))
        p_options  |= (1 << TMU_DGN_ALARM_ID);

        else if (found_id ("range"))
        p_options  |= (1 << TMU_MAX_ALARM_ID);

        else if (found_id ("level"))
        p_options  |= (1 << TMU_LVL_ALARM_ID);

        else if (found_id ("hyst"))
        p_options  |= (1 << TMU_HYS_ALARM_ID);

        else if (found_id ("filter"))
        p_options  |= (1 << TMU_FLT_ALARM_ID);

        else if (found_id ("timeout"))
        t_options  |= (1 << TMU_TOI_ALARM_ID);

        else if (found_id ("timeout_d"))
        t_options  |= (1 << TMU_TOD_ALARM_ID);

        else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                "alarm identifier");
    
        } while ((tk = get_tok ()) == O_COMMA);
    
    back_tok (tk);   
    need_id ("alarms");
    }
       
    el        = fill_int_elist (ST_INTEGER, p_options);
    el->next    = fill_int_elist (ST_INTEGER, t_options);

    return (el);
    }   

/*-h-   FP_LIST *get_dps_ch_fp (TDEF typ)
 *
 *      TDEF    typ     - type of expression to get
 *
 *      Get_dps_ch_fp creates a fct pkt for DPS channel
 *      identifiers.  It will accept sets, lists, or single
 *      channel identifiers.
 *
 */ 
FP_LIST *get_dps_ch_fp (TDEF typ)
    { 

    FP_LIST *chan_set;
    E_LIST  *tmp_el;

 
    if (found (K_LIST))
    chan_set = fill_fp (DPS_D_CLIST, get_elist (word_typ));
    else   
    {
    tmp_el = get_elist (typ);
    
    switch (tmp_el->expr->typ.base_typ) 
        {
        case ST_SET:
        tmp_el->size    = 24;
        chan_set    = fill_fp (DPS_CSET, tmp_el);
        break;

        case ST_LIST:
        if (tmp_el->expr->e_type == X_LISTCON)
            chan_set = fill_fp (DPS_C_CLIST, tmp_el);

        else
            {
            tmp_el->flags   = VD_DATA;
            chan_set    = fill_fp (DPS_CLIST, tmp_el);
            }

        break;

        case ST_WORD:
        chan_set = fill_fp (DPS_SSET, tmp_el);
        break;
        }
    }

    return (chan_set);
    } 
  
/*-h-   FP_LIST *get_sgpib_dev (void) 
 *
 *      Get_sgpib_dev creates a e_list for System Gpib device
 *      addresses.  It will accept lists, or single device addrs.
 *
 */ 
E_LIST *get_sgpib_dev (void) 
    { 
 
    E_LIST  *dev_list;
    E_LIST  *tmp_el;

 
    tmp_el  = get_elist (list_long_typ);

    switch (tmp_el->expr->typ.base_typ) 
    {
    case ST_LIST:
        tmp_el->flags   = VD_DATA;
        dev_list    = fill_int_elist (ST_WORD, DEV_LIST);
        break;

    case ST_LWORD:
    case ST_INTEGER:
        dev_list = fill_int_elist (ST_WORD, DEV_SINGLE);
        break;
    }

    dev_list->next = tmp_el;
    return (dev_list);
    }   


/*-h-   E_LIST *get_list (void)
 *
 *      Get_list reads in a list.  The list is comprised of a
 *      comma separated list of numbers.  These numbers are
 *      formed into a list in which the first word contains
 *      the number of elements in the list.
 */ 
E_LIST *get_list (void) 
    { 
 
    E_LIST  *el;
    E_LIST  *ell;
    WORD    list_size;
    WORD    *list_vals;
    E_LIST  *tmp_el;

 
    tmp_el = get_elist (list_typ);

    if (tmp_el->expr->e_type != X_LISTCON)
    {
    p_error (WRONG_TYPE, "variable", "CONSTANT");  /* temp */
    tmp_el->flags = VD_DATA;
    return (tmp_el);
    }
    else
    {
    list_size   = tmp_el->expr->value.vals.list.list_len; 
    list_vals   = tmp_el->expr->value.vals.list.listptr; 
    ell     = el = fill_int_elist (ST_WORD, list_size);

    while (list_size--)
        ell = (ell->next = fill_int_elist (ST_WORD, *list_vals++));

    return (el);
    }  
    }                

/*-h-   E_LIST *get_ms_ptn_array (void)
 *
 *      Get_ms_ptn_array creates a Expression List of the
 *      following form.
 *
 *      [ 4 words of 0       ]
 *      [ Byte size of array ]
 *      [ FP array       ]
 *
 */ 
E_LIST *get_ms_ptn_array (void) 
    { 
 
    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *elll;
    E_LIST  *ellll;

 
    el            = fill_flt_elist (ST_DOUBLE, 0.0);
    ell     = (el->next    = fill_flt_elist (ST_DOUBLE, 0.0));
    ell     = (ell->next    = fill_flt_elist (ST_FLOAT, 0.0));

    elll    = get_elist (flt_array_typ);
    ellll    = (E_LIST *) calloc (1, sizeof (E_LIST)); 
    ellll->expr = fill_int_expr (ST_LWORD, sizeof (FLOAT) * 
                    num_elements (elll->expr->typ.dim)); 

    ell     = (ell->next = ellll);
    ell     = (ell->next = elll);

    return (el);
    }
   
/*-h-   E_LIST *get_thm_id (void) 
 *
 *      Get_thm_id get the TH Matrix id [A-H] and returns an
 *      *elist of the opcode corresponding to the matrix id.
 *
 */ 
E_LIST *get_thm_id (void) 
    { 
 
    if (found_id ("A"))
    return (fill_int_elist (ST_WORD, THM_A));
    else if (found_id ("B"))
    return (fill_int_elist (ST_WORD, THM_B));
    else if (found_id ("C"))
    return (fill_int_elist (ST_WORD, THM_C));
    else if (found_id ("D"))
    return (fill_int_elist (ST_WORD, THM_D));
    else if (found_id ("E"))
    return (fill_int_elist (ST_WORD, THM_E));
    else if (found_id ("F"))
    return (fill_int_elist (ST_WORD, THM_F));
    else if (found_id ("G"))
    return (fill_int_elist (ST_WORD, THM_G));
    else if (found_id ("H"))
    return (fill_int_elist (ST_WORD, THM_H));
    else if (found_id ("bank"))
    return (tsc_get_el (word_typ, DEFAULT_TC));
    else
    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
            "'A' - 'H' or 'bank <wexpr>'");

    return( NULL );
    }
   
/*-h-   E_LIST *get_wd_set_list (void)
 * 
 *      Get_wd_set_list returns a *E_LIST of a comma separate
 *      list of setsof size 16.   [1,2,3], [3,4,5,6]
 *
 */ 
E_LIST *get_wd_set_list (void) 
    { 

    E_LIST  *el;
    E_LIST  *ell;
    E_LIST  *elll;
    WORD    num;
    LEX_VAL tk;


    for (num = THM_SINGLE_SET, elll = (ell = get_wd_set ()); 
        ((tk = get_tok ()) == O_COMMA); num = THM_MULT_SET)
    {
    elll = (elll->next = get_wd_set ());
    }
 
    back_tok (tk);
   
    el        = fill_int_elist (ST_WORD, num);
    el->next    = ell;

    return (el);
    }   

/*-h-   E_LIST *get_wd_set (void)
 *
 *      Get_wd_set returns a set of size 16.
 *
 */ 
E_LIST *get_wd_set (void) 
    { 

 
    E_LIST  *tmp_el;

    tmp_el    = get_elist (set_typ);
    tmp_el->size= 16;

    return (tmp_el);
    }
   
/*-h-   BOOL stab (DEF_TAB tab, int hi, TEXT *s, int size, LEX_VAL val)
 *
 *      DEF_TAB    *tab    - the ordered list of values to match
 *      int    hi    - maximum item in tab
 *      TEXT    *s    - pointer to string to be looked up
 *      int    size    - number of characters in s
 *      LEX_VAL    *val    - the value found in the table
 *
 *      Scan an ordered list for a match.  Returns YES if the item
 *      is found and NO otherwise
 *
 */
BOOL stab (DEF_TAB *tab, int hi, TEXT *s, int size, LEX_VAL *val)
    {
    FAST int    diff;
    FAST int    j;
    FAST int    mid;
    FAST int    lo;
    FAST TEXT   *q;
    FAST TEXT   *r;

    for (lo = 0; lo < hi; )
    {
    mid = (hi + lo) >> 1;
    r   = (char *) tab[mid].name;

    j = (WORD)*r++;  /********************************************************/
    if (j == 118)    /***** THIS INCREDIBLE JUNK IS BECAUSE THE SUN COMPILER */
        j = 11;      /***** I'M USING CAN'T INITIALIZE RIGHT                 */

    if (!(diff = j - size))
        for (j = 0, q = s; j < size; ++j)
        if ( (diff = (*r++ - *q++)) )
            break;

    if (diff < 0)
        lo = mid + 1; 
    else if (!diff)
        {
        *val = tab[mid].type;
        return (YES);
        }
    else
        hi = mid;
    }

    return (NO);
    }

/*-h-   WORD rd_addr (WORD l_code, WORD w_code, WORD f_code, STMT *s)
 *
 *      WORD     l_code    - code for read l_adr
 *      WORD     w_code    - code for read w_adr
 *      WORD     f_code    - code for read f_adr
 *      STMT    *s    - the statement that is parse
 *
 *      Parses a "read ?_adr .." test statement and returns it    
 *
 */
WORD rd_addr (WORD l_code, WORD w_code, WORD f_code, STMT *s)
    { 


    LVAL    lval;
    E_LIST      *el;


    if (found_id ("l_adr"))   
    {
    el = get_elist (long_typ);
    need_id ("into"); 
    get_lval (&long_array_typ, &lval, SCALAR);
 
    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (LWORD), &lval);

    fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (l_code, el), fp_end);
    }
    else if (found_id ("w_adr"))   
    {
    el = get_elist (long_typ);
    need_id ("into"); 
    get_lval (&wd_array_typ, &lval, SCALAR);

    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (WORD), &lval);

    fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (w_code, el), fp_end);
    }
    else if (found_id ("f_adr"))   
    {
    el = get_elist (long_typ);
    need_id ("into"); 
    get_lval (&flt_array_typ, &lval, SCALAR);

    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (FLOAT), &lval);

    fill_ap_wrt (s, 4, fp_dev, fp_bank, fill_fp (f_code, el), fp_end);
    }
    else 
    return (NO);

    return (YES);
    }


/*-h- VOID convert_list_to_set (FP_LIST *fp_chan_list_to_set, LCOUNT opcode WORD set_size) 
 *
 *  Converts a list to a set.
 *  Accepts a pointer to the chan function packet and converts it to a set
 *
 *  REVISION HISTORY:
 *  91-May-14 RTP  Introduced this routine for VMS cadence calling cadence
 *..............................................................................
 */

VOID convert_list_to_set (FP_LIST *fp_chan_list_to_set, LCOUNT opcode, WORD set_size)
    {

    ARG_LIST    *arg;
    PROC    *func;
    E_TERM      *term;
    E_LIST      *el_set_vd;


    el_set_vd       = (E_LIST *) calloc(1, sizeof (E_LIST));

    func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = F_LIST_TO_SET;

    term = tree (FUNC_CALL, fp_chan_list_to_set->elist->next->expr->ch_pos, 
            (E_TERM *)NULL, (E_TERM *)NULL);
    term->value.vals.func = func;
    term->typ.base_typ = ST_SET;
    term->typ.dim = (DIM_LIST *)NULL;

    /* Build the argument list for the function call.    */

    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    arg->is_xpr = YES;

    arg->arg.xpr = fp_chan_list_to_set->elist->next->expr;
    arg->next = NO;

    func->args = arg;

    el_set_vd->expr = term;

    el_set_vd->size = set_size;
    fp_chan_list_to_set->elist->next = el_set_vd;
    fp_chan_list_to_set->opcode = opcode;
    }


