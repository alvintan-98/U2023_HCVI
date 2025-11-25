/* 
 *  DSP_FUNCTIONS.CXX   - Routines to handle the parsing, semantic analysis and
 *                        so forth of calls to DSP56000 functions from the 
 *                        VMS8 and VMS20 microcode.
 *          Copyright 1989 - 1991, LTX Corporation
 *
 *  NOTE:   These functions were written using the standard UNIX file I/O
 *          and memory management functions to avoid platform dependance problems
 */
 
/*    REVISION HISTORY   : most recent first   
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-04-14    Ken     SPR - 8658 Removed unused tmp_ptr in dsp_convert_dims
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  08-03-94    Ken     included io_blocks.hxx instead of obsolete dsp_file.h
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  02-09-94    Leo     Removed include of patrn.h and dp_mseg.h
 *  07-20-93    Ken     Removed code surrounded by ifdef OLD_PAT
 *  02-14-92    Ken     In load_dsp_functions removed the check for i>0 in deciding
 *                          whether to allocate a hash table.  I have no idea why it was there!
 *  11-07-91   Wendy    ANSI task force
 *  11/01/91   Wendy    added streq.h
 *  10-22-91    JHP     #ifdef out all routines not used by the new pattern 
 *                      compiler. 
 *  09-23-91    JHP     ifdefed out dsp_make_input() because it refers to 
 *                      non-existent things.  dsp_make_input() is not used by 
 *                      the new pattern compiler
 *  09-11-91    Ken     Removed all references to dsp_56000_code_size
 *  05/03/91    EYM     Made dsp_convert_dims() and dsp_convert_trans() global for pat_data.cxx
 *  04/10/91    Ken     Fixed bug in load_dsp_functions [SPR# 425]
 *  01/23/91    Ken     Changed references to dsp_val because its now a pointer
 *  12/13/90    EYM     Converted into C++
 *  07/06/90    NDG     Fixed dsp_convert_double() to return the bitwise Complement in case of negative  number
 *  05/25-90    NDG     If there is no function to free then return in remove_function_use() 
 *                      same for dsp_input_free(), dsp_output_free()
 *  05/11/90    NDG     Initialize input/output files for dsp blocks   
 *                      in dsp_output_alloc(), dsp_input_alloc
 *  11/01/89    KPB     Fixed bug in remove_dsp_block which incorrectly identified VMS20 label
 *  10/03/89    KPB     Fixed bug in dsp_hashname that caused all hashes to be zero.
 *  04/24/89    JTM     Modified the symbol for dsp input blocks causing changes to
 *                      make_dsp_input()
 *  03/09/89    JTM     Created a file to handle DSP function definition
 *                      and use with DSP microcode statements
 */                       

      
#include <util/ltx_trans_path.h>
#include "include/cmanag.h"
#include <stdarg.h>
#include <math.h>              
#include <malloc.h> 
#include <string.h> 

#include "include/io_blocks.hxx"
#include "include/dsp_functions.h"
#include "include/dp_pattern.h"
#include "include/dseg.h"
#include "include/util.h"
#include "include/ltx2_error.h"                 

#include "include/streq.h"
#include "include/files.h"
#include "include/strlib.h"
#include "include/subs.h"
#include "include/globals.h"
#include "include/panic.h"
#include "include/heap.h"
#include "include/reduce.h"
#include "include/cmanag.h"
#include "include/gen_lib.h"
#include "include/func_tab.h"
#include "include/expr.h"
#include "include/statement.h"
#include "include/align.hxx"

/************************************************************************************/
/*            external declarations                                                 */
/************************************************************************************/

/* 
 * Forward Declarations 
 */ 
 
extern "C" {
PRIVATE E_TERM *copy_and_fill(E_TERM *expr, INPUT_PARAMETERS *input_parms);
PRIVATE E_TERM *remove_bifs(E_TERM *expr, INPUT_PARAMETERS *input_parms);
PRIVATE VOID dsp_convert_proc(PROC *pproc, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base);
 
}

/************************************************************************************/

PRIVATE VOID dsp_convert_tree(E_TERM *expr, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base);
/************************************************************************************/

/*-h-   E_TERM  *dsp_reduce( expr, input_parms )
 *
 *  E_TERM  *expr;
 *  INPUT_PARAMETERS *input_parms;
 * 
 *  Reduces the given expression tree with the given inputs
 *  as far as possible and returns a pointer to the new tree
 *  after the reduction.  If the inputs are constant, the output
 *  tree is guaranteed to be constant.
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to reduce DSP function calls
 */

E_TERM *dsp_reduce(E_TERM *expr, INPUT_PARAMETERS *input_parms)
    {          
    E_TERM *dsp_expr;

    dsp_expr = copy_and_fill( expr,input_parms);
    dsp_expr = remove_bifs( dsp_expr, input_parms);
    dsp_expr = reduce_expr(dsp_expr);
    return(dsp_expr);
    }

/*-h-   E_TERM  *copy_and_fill( expr, input_parms )
 *
 *  E_TERM  *expr;
 *  INPUT_PARAMETERS *input_parms;
 *
 *  This routine is intended to copy an expression tree in preperation for
 *  reduction.  Any L_IDENT nodes encountered are converted into the expression
 *  seen in the input parameter position.
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to copy DSP function expressions
 *                          and replace the identifiers
 */

PRIVATE E_TERM *copy_and_fill(E_TERM *expr, INPUT_PARAMETERS *input_parms)
    {
    E_TERM *dup;
    INPUT_PARAMETERS *inp;

    if (!expr)
        return(NULL);
    if (expr->e_type == L_IDENT)
        {
        inp = &(input_parms[expr->value.vals.val]);
        return(dsp_reduce(inp->value,input_parms));
        }                       
 
    dup = (E_TERM *) calloc(1,sizeof(E_TERM));
    *dup = *expr;
    dup->left = copy_and_fill(expr->left,input_parms);
    dup->right = copy_and_fill(expr->right,input_parms);
 
    return(dup);
    }                                      

/*-h-   E_TERM  *remove_bifs( expr, input_parms )
 *
 *  E_TERM  *expr;
 *  INPUT_PARAMETERS    *input_parms;
 *
 *  Traverses the copy of a tree to find any BIF calls
 *  copies and reduces each parameter and then attempts to reduce the
 *  BIF if all parameters are constant.  The
 *  routine for reduction is identified by a call added into func_tab
 *  base on bif number.  The routine will only be able to reduce BIF calls
 *  that the XDSP command produces, so as that gets changed the bif_to_sym
 *  must be changed in lock step
 * 
 *  NOTE:
 *      F_LN_DOUBLE     is the only function call recognized at present
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to remove built in function calls
 *                          from an expression tree.
 */

PRIVATE E_TERM *remove_bifs(E_TERM *expr, INPUT_PARAMETERS *input_parms)
    {
    
    FUNC_DESCR  *fdescr;
    PROC *pdup;
    ARG_LIST *arg_dup,*args,*prev,*arg_list;
    SYMBOL *sym;
    BOOL reduce;

    if (!expr)
        return(NULL);
    expr->left = remove_bifs(expr->left,input_parms);
    expr->right = remove_bifs(expr->right,input_parms);

    if (expr->e_type == FUNC_CALL)
        {             
        pdup = expr->value.vals.func;
        prev = (ARG_LIST *)NULL;
        arg_list = (ARG_LIST *)NULL;
        for (args = pdup->args; args; args = args->next)
            {
            arg_dup = (ARG_LIST *) calloc(1,sizeof(ARG_LIST));
            *arg_dup = *args;
            if (prev)
                prev->next = arg_dup;
            else                  
                arg_list = arg_dup;
            prev = arg_dup;       
            arg_dup->arg.xpr = dsp_reduce(args->arg.xpr,input_parms);
            }               
        if ((sym = bif_to_sym( pdup->proc_no )))
            {
            fdescr = sym->value.vals.bif;
            reduce = reduce_func( expr, fdescr, arg_list );
            }
        else
            reduce = FALSE;

        if (! reduce )
            {
            pdup = (PROC *) calloc(1,sizeof(PROC));
            *pdup = *expr->value.vals.func;
            expr->value.vals.func = pdup;
            pdup->args = arg_list;
            pdup->proc_def = sym;
            }
        }
    return(expr);
    }                

/*-h-   VOID    dsp_convert_trans ( n, transformations, expr_base, proc_base, arg_base )
 *
 *  LWORD n;
 *  TRANSFORMATIONS *transformations;
 *  E_TERM *expr_base;
 *  PROC    *proc_base; 
 *  ARG_LIST *arg_list;
 *
 *  Converts the transformations expressions pointer references as outlined in
 *  dsp_file.h
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to convert the transformation tree's
 *                          expressions.
 */
VOID dsp_convert_trans(LWORD n, TRANSFORMATIONS *transformations, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base )
    {                    
    TRANSFORMATIONS *p;
    
    for (p = transformations; n--; p++)
        {
        p->expr = &(expr_base[(LWORD) p->expr]);
        dsp_convert_tree(p->expr, expr_base, proc_base,arg_base);
        }
    }

    
/*-h- VOID  dsp_convert_tree( expr, expr_base, proc_base, arg_base )
 *
 *  E_TERM  *expr;     
 *  E_TERM  *expr_base;
 *  PROC    *proc_base;
 *  ARG_LIST *arg_base;
 *
 *  Converts the pointers present in the expression tree by using the methods
 *  outlined in dsp_file.h
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to convert a DSP tree
 */

PRIVATE VOID dsp_convert_tree(E_TERM *expr, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base)

    {
    if (!expr)
        return;
    if (expr->left)
        {
        expr->left = &(expr_base[(LWORD) expr->left]);
        dsp_convert_tree(expr->left,expr_base,proc_base,arg_base);
        }
    if (expr->right)
        {
        expr->right = &(expr_base[(LWORD) expr->right]);
        dsp_convert_tree(expr->right,expr_base,proc_base,arg_base);
        }                                             
    if (expr->e_type == FUNC_CALL)
        {
        expr->value.vals.func = (PROC *) &(proc_base[(LWORD) expr->value.vals.func]);
        dsp_convert_proc( expr->value.vals.func, expr_base, proc_base, arg_base );
        }
    }

/*-h- VOID  dsp_convert_proc( proc, expr_base, proc_base, arg_base )
 *
 *  PROC    *proc;
 *  E_TERM  *expr_base;
 *  PROC    *proc_base;
 *  ARG_LIST *arg_base;
 *
 *  Accepts a pointer to the given PROC block for a built in function
 *  and converts the pointers as specified in the dsp_file.h file.
 *
 *  Revision History:
 *      03/18/89    JTM     Added a routine to convert BIF calls in expressions
 *                                                                             
 */

PRIVATE VOID dsp_convert_proc(PROC *pproc, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base)

    {    
    ARG_LIST *arg;

    pproc->args = &(arg_base[(LWORD) pproc->args]);
    for (arg = pproc->args; arg; arg = arg->next)
        {
        arg->arg.xpr =  &(expr_base[ (LWORD) arg->arg.xpr ] );
        dsp_convert_tree( arg->arg.xpr, expr_base, proc_base, arg_base );
        if (arg->next)
            arg->next = &(arg_base[(LWORD) arg->next]);
        }
    }

/*-h- VOID  dsp_convert_dimes( n, outputs, expr_base, proc_base, arg_base )
 *
 *  LWORD   n;
 *  OUTPUT_PARAMETERS *outputs;
 *  E_TERM *expr_base;
 *  PROC    *proc_base;
 *  ARG_LIST    *arg_base;
 *
 *  Converts the given dimension expression's pointers based on the
 *  methods outlines in dsp_file.h
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to convert output variable
 *                          dimension expressions.
 */

VOID dsp_convert_dims(LWORD n, OUTPUT_PARAMETERS *outputs, E_TERM *expr_base, PROC *proc_base, ARG_LIST *arg_base )

    {
    LWORD j;
    OUTPUT_PARAMETERS *p;
    LWORD    tmp_val;
    WORD    *dest;
    WORD    *src;

    for (p = outputs; n--; p++)
        for (j = 0; j<p->number_of_dimensions; j++)
            {
            dest = (WORD *)(&(p->dimensions[j]));
            tmp_val = alignGetLong((VOID *)(&(p->dimensions[j])));
            tmp_val = (LWORD)&(expr_base[tmp_val]);
            src = (WORD *)&tmp_val;
            *dest++ = *src++;
            *dest = *src;
            dsp_convert_tree((E_TERM *)tmp_val, expr_base, proc_base, arg_base );
            }
    }

