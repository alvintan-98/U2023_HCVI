/**************************  Unison ******************************************** 
 *
 * Trans_expr.cxx -- Routines for the Cadence to Unison expression tranlator
 * 
 *******************************************************************************
 */                       

/*  REVISION HISTORY     : most recent first
 *
 *  09-02-17    ken     Created
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <ctype.h>
#include "include/ltx_std.h"  
#include "include/translator.h"
#include "include/trans_expr.h"
#include "include/trans_bifs.h"
#include "include/translator_defs.h"
#include <signal.h>
#include <setjmp.h>
#include <stdlib.h>
#include <stdarg.h> 
#include <sys/types.h>
#include <sys/time.h> 
#include <X11/keysym.h> 
#include <Xm/Text.h>
#include "include/ltx_names.h"
#include "include/cmds.h"
#include "include/filename.hxx"
#include "include/prog_info.hxx"
#include "include/ltx2_debug.h"
#include "include/edsubs.h"
#include "include/ltx_fopen.hxx"
#include "include/led_errors.h"
#include "include/strlib_subs.h"
#include "include/led_cmds.h"
#include "include/ltx2_error.h"
#include "include/cedsubs.h"
#include "include/gen_lib.h"
#include "include/gen.h"
#include "include/gen_tstmt.h"
#include "include/gen_instr.h"
#include "include/gen_cadence.h"
#include "include/gen_opcodes.h"
#include "include/gen_op_types.h"
#include "include/gen_ops.h"
#include "include/subs.h"
#include "include/calendar.hxx"
#include "include/decs.h"

/*-h-   char    *xlt_format_str(int len, char* sptr )
 *      E_TERM *index_expr - ptr to eterm holding index
 *
 *      translate_index - returns textual representation of index value
 */              

char    *xlt_format_str(int len, char* sptr )
    {
    char *rstr = 0, *s_tmp = 0, *d_tmp = 0;
    // Just in case
    sptr[len] = 0;
    
    rstr = (char*)calloc(1024, 1);
    d_tmp = rstr;
    
    for (s_tmp = sptr; *s_tmp != 0; s_tmp++)
        {
        if (*s_tmp == '@')
            {
            }
        else if (*s_tmp == 0x0a)
            {
            *d_tmp++ = 0x5c;
            *d_tmp++ = 'n';
            }
        else
            {
            *d_tmp++ = *s_tmp;
            }
        }
    
    return (rstr);
    }

/*-h-   char    *translate_index_expr (E_TERM *index_expr, DIM_LIST *cur_dim)
 *      E_TERM *index_expr - ptr to eterm holding index
 *
 *      translate_index - returns textual representation of index value
 */              

char *translate_index_expr (E_TERM *index_expr, DIM_LIST *cur_dim)
    {
    char *e_idx = 0, *e_tmp = 0;
    LCOUNT  index_val;
    E_TERM  *l, *r;
    DIM_LIST *tmp_dim;
    
    e_idx = (char*)calloc(1024, 1);

    /* optimize for constant index expression */ 
    if (is_const (index_expr->e_type)) 
        {
        sprintf(e_idx, "%d", int(index_expr->value.vals.val/cur_dim->size ));
        }
    /* index is not a constant, so calculate it */
    else
        {
        // Skip all the check limits calculation. Check validity through the
        // 4 layers.
        if (!index_expr || !index_expr->left || !index_expr->left->left ||
            !index_expr->left->left->left)
            {
            xlt_error = 1;
            sprintf (e_idx, "ERROR");
            }
        else
            index_expr = index_expr->left->left->left;
            
        e_tmp = xlt_tree(index_expr); 
        if (e_tmp)
            {
            sprintf(e_idx, "(%s)", e_tmp);
            free (e_tmp);
            e_tmp = NULL;
            }
        }
    return (e_idx);
    }


/*-h-   char    *translate_index (E_TERM *index_expr, TDEF typ)
 *      E_TERM *index_expr - ptr to eterm holding index
 *
 *      translate_index - returns textual representation of index
 */              

char *translate_index (E_TERM *index_expr, TDEF typ)
    {
    char *e_idx = 0, *d1 = 0, *d2 = 0, *d3 = 0;
    LCOUNT  index_val, dim_cnt;
    E_TERM  *l = 0, *r = 0;
    DIM_LIST *cur_dim = 0, *dim2 = 0, *dim3 = 0;
    int     sdim1, sdim2, sdim3, dimv1, dimv2, dimv3;
    BOOL    is_multisite;
    char    str_tmp[1024];
    
/*     debug_pf ("translate_index %0x\n", int(index_expr)); */
/*     d_print_tree (index_expr, indent_size); */
    
    is_multisite = is_multisite_type (typ.base_typ);
    
    e_idx = (char*)calloc(1024, 1);

    dim_cnt = num_dims(typ);

    /* Special handle each number of indexes... */
    if (dim_cnt > 3)
        {
        xlt_error = 1;
        sprintf (e_idx, "ERROR - Too many dimensions");
        }
    else if (dim_cnt == 3)
        {
        cur_dim = typ.dim;
        dim2 = cur_dim->next;
        dim3 = dim2->next;

        sdim1 = cur_dim->hi;
        sdim2 = dim2->hi;
        sdim3 = dim3->hi;

        dimv1 = dimv2 = dimv3 = 0
            ;
        /* If a constant, then all are consts and the dim1 * dim2 * dim3 has already happened */ 
        if (is_const (index_expr->e_type)) 
            {
            index_val = index_expr->value.vals.val;
            index_val = index_val/dim3->size;   // Now # of elements
            dimv1 = index_val / (sdim2 * sdim3);

            if (index_val)
                {
                index_val = index_val % (sdim2 * sdim3);
                dimv2 = index_val / sdim3;
                dimv3 = index_val % sdim3;
                }

            // At this point 1-3 of the dimv# variables are non-zero
            if (dimv3 > 0) // All 3 defined so use SITE if multisite
                {
                if (is_multisite_type (typ.base_typ))
                    sprintf(e_idx, "[SITE(%d)][%d][%d]", dimv1 + 1, dimv2, dimv3);
                else
                    sprintf(e_idx, "[%d][%d][%d]", dimv1, dimv2, dimv3);
                }
            else if (dimv2 > 0) 
                sprintf(e_idx, "[%d][%d]", dimv1, dimv2);
            else
                sprintf(e_idx, "[%d]", dimv1);
            }

        /* index is not a constant, so calculate it */
        else if (index_expr->e_type == O_PLUS)
            {
            l = index_expr->left;
            r = index_expr->right;

            if (is_const (l->e_type))   // dim1 & dim2 are consts dim3 is expr
                {
                index_val = l->value.vals.val;
                index_val = index_val/dim3->size;   // Now # of elements
                dimv1 = index_val / (sdim2 * sdim3);
                index_val = index_val % (sdim2 * sdim3);
                if (index_val)  // Both dim1 & dim2 are non-zero
                    {
                    dimv2 = index_val / sdim3;
                    d2 = (char*)calloc(1024, 1);
                    sprintf (d2, "%d", dimv2);
                    
                    d3 = translate_index_expr(r, dim3);
                    if (!is_const (r->e_type))
                        strcat (d3, " - 1");
                    }
                else           // Only 2 dims specified
                    {
                    d2 = translate_index_expr(r, dim3);
                    if (!is_const (r->e_type))
                        strcat (d2, " - 1");
                    }

                // At this point 2 or 3 of the dimv# variables are non-zero
                if (d3) // All 3 defined so use SITE if multisite
                    {
                    if (is_multisite_type (typ.base_typ))
                        sprintf(e_idx, "[SITE(%d)][%s][%s]", dimv1 + 1, d2, d3);
                    else
                        sprintf(e_idx, "[%d][%s][%s]", dimv1, d2, d3);
                    }
                else if (d2) 
                    sprintf(e_idx, "[%d][%s]", dimv1, d2);
                free (d2);
                if (d3)
                    free (d3);
                d2 = d3 = NULL;
                }

            else if (l->e_type == O_TIMES)   // 2 dims, dim1 is expr
                {
                d1 = translate_index_expr(l, dim3);
                strcat (d1, " - 1");

                if (r->e_type == O_TIMES)   // 2 dims, dim2 is expr
                    {
                    d2 = translate_index_expr(r, dim3);
                    strcat (d2, " - 1");
                    }
                else if (is_const (r->e_type))
                    {
                    index_val = r->value.vals.val;
                    index_val = index_val/dim3->size;   // Now # of elements
                    dimv2 = index_val / sdim3;
                    d2 = (char*)calloc(1024, 1);
                    sprintf (d2, "%d", dimv2);
                    }
                // At this point 2 of the dimv# variables are non-zero
                sprintf(e_idx, "[%s][%s]", d1, d2);
                free (d1);
                free (d2);
                d2 = d1 = NULL;
                }
            else if (l->e_type == O_PLUS)
                {
                if (is_const (l->left->e_type))
                    {
                    index_val = l->left->value.vals.val;
                    index_val = index_val/dim3->size;   // Now # of elements
                    dimv1 = index_val / (sdim2 * sdim3);
                    d1 = (char*)calloc(1024, 1);
                    sprintf (d1, "%d", is_multisite_type (typ.base_typ)? dimv1 + 1 : dimv1);
                    }
                else   // Is expr, add -1 if not a site designation
                    {
                    d1 = translate_index_expr(l->left, cur_dim);
                    if (!is_multisite_type (typ.base_typ))
                        strcat (d1, " - 1");
                    }
                
                if (is_const (l->right->e_type))
                    {
                    index_val = l->right->value.vals.val;
                    index_val = index_val/dim3->size;   // Now # of elements
                    dimv2 = index_val / sdim3;
                    d2 = (char*)calloc(1024, 1);
                    sprintf (d2, "%d",  dimv2);
                    }
                else
                    {
                    d2 = translate_index_expr(l->right, dim2);
                    strcat (d2, " - 1");
                    }

               if (is_const (r->e_type))
                    {
                    index_val = r->value.vals.val;
                    dimv3 = index_val/dim3->size;   // Now # of elements
                    d3 = (char*)calloc(1024, 1);
                    sprintf (d3, "%d",  dimv3);
                    }
                else
                    {
                    d3 = translate_index_expr(r, dim3);
                    strcat (d3, " - 1");
                    }
               
               if (d1 && d2 && d3)
                   {
                   if (is_multisite_type (typ.base_typ))
                       sprintf(e_idx, "[SITE(%s)][%s][%s]", d1, d2, d3);
                   else
                       sprintf(e_idx, "[%s][%s][%s]", d1, d2, d3);
                   free (d1);
                   free (d2);
                   free (d3);
                   d1 = d2 = d3 = NULL;
                   }
                }
            else
                {
                xlt_error = 1;
                sprintf (e_idx, "ERROR - Messed up parsing dimension");
                }
            
            if (d1 || d2 || d3)
                {
                xlt_error = 1;
                sprintf (e_idx, "ERROR - Missing dimension");
                if (d1)
                    free (d1);
                else if (d2)
                    free (d2);
                else if (d3)
                    free (d2);
                d1 = d2 = d3 = NULL;
                }
            }
        else if (index_expr->e_type == O_TIMES)   // 2 dims, dim1 is expr
            {
            d1 = translate_index_expr(index_expr, dim3);
            strcat (d1, " - 1");

            // At this point only 1 of the dimv# variables are non-zero
            sprintf(e_idx, "[%s]", d1);
            free (d1);
            d1 = NULL;
            }
        else
            {
            xlt_error = 1;
            sprintf (e_idx, "ERROR - Messed up parsing dimension");
            }
        }

    else if (dim_cnt == 2)
        {
        cur_dim = typ.dim;
        dim2 = cur_dim->next;

        sdim1 = cur_dim->hi;
        sdim2 = dim2->hi;

        dimv1 = dimv2 = 0;
        
        /* If a constant, then the dim1 * dim2 has already happened */ 
        if (is_const (index_expr->e_type)) 
            {
            index_val = index_expr->value.vals.val;
            index_val = index_val/dim2->size;   // Now # of elements
            dimv1 = index_val / sdim2;
            dimv2 = index_val % sdim2;

            if (dimv2 > 0)
                {
                if (is_multisite_type (typ.base_typ))
                    sprintf(e_idx, "[SITE(%d)][%d]", dimv1 + 1, dimv2);
                else
                    sprintf(e_idx, "[%d][%d]", dimv1, dimv2);
                }
            else
                sprintf(e_idx, "[%d]", dimv1);
            }
        /* index is not a constant, so calculate it */
        else
            {
            if (index_expr->e_type == O_PLUS)
                {
                /* Eterm is + operator with l & r as both dimensions */
                d1 = translate_index_expr(index_expr->left, cur_dim);
                d2 = translate_index_expr(index_expr->right, dim2);
                if (!is_const (index_expr->right->e_type))
                    strcat (d2, " - 1");
            
                if (d1 && d2)
                    {
                    if (is_multisite_type (typ.base_typ))
                        sprintf(e_idx, "[SITE%s][%s]", d1, d2);
                    else
                        {
                        if (!is_const (index_expr->left->e_type))
                            strcat (d1, " - 1");
                        
                        sprintf(e_idx, "[%s][%s]", d1, d2);
                        }
                    free (d1);
                    free (d2);
                    d1 = d2 = NULL;
                    }
                else if (d1 || d2)
                    {
                    xlt_error = 1;
                    sprintf (e_idx, "ERROR - Missing dimension");
                    if (d1)
                        free (d1);
                    if (d2)
                        free (d2);
                    d1 = d2 = NULL;
                    }
                }
            else if (index_expr->e_type == O_TIMES) // 2d array with one index
                {
                d1 = translate_index_expr(index_expr, cur_dim);
                if (d1)
                    {
                    sprintf(e_idx, "[%s - 1]", d1);
                    free (d1);
                    d1 = NULL;
                    }
                }
            else
                {
                xlt_error = 1;
                sprintf (e_idx, "ERROR - Parsing dimension");
                }
            }
        }

    else
        {
        cur_dim = typ.dim;

        /* optimize for constant index expression */ 
        if (is_const (index_expr->e_type)) 
            {
            if (is_multisite_type (typ.base_typ))
                sprintf(e_idx, "[SITE(%d)]", int((index_expr->value.vals.val/cur_dim->size ) + 1));
            else
                sprintf(e_idx, "[%d]", int(index_expr->value.vals.val/cur_dim->size ));
            }
        else
            {
            d1 = translate_index_expr(index_expr, typ.dim); 
            if (d1)
                {
            if (is_multisite_type (typ.base_typ))
                sprintf(e_idx, "[SITE%s]", d1);
            else
                sprintf(e_idx, "[%s - 1]", d1);
                free (d1);
                d1 = NULL;
                }
            }
        }
    return (e_idx);
    }

/*-h-   char    *translate_set (LVAL    *lval)
 *      LVAL    *lval - Lval containing set definition
 *
 *      translate_set - returns textual representation of set
 */              

char *translate_set (LVAL    *lval)
    {
    char *e_str = 0;

    e_str = (char*)calloc(1024, 1);

    if (lval->sym->nsize > 0)  // there is a symbolic name
        strcpy (e_str, lval->sym->name);
    else
        sprintf(e_str, "\t\t Translating set expression [%0X]", int(lval));

    return (e_str);
    }


/*-h-   char    *translate_list (LVAL    *lval)
 *      LVAL    *lval - Lval containing list definition
 *
 *      translate_list - returns textual representation of list
 */              

char *translate_list (LVAL    *lval)
    {
    char *e_str = 0;

    e_str = (char*)calloc(1024, 1);

    if (lval->sym->nsize > 0)  // there is a symbolic name
        strcpy (e_str, lval->sym->name);
    else
        sprintf(e_str, "\t\t Translating list expression [%0X]", int(lval));

    return (e_str);
    }


/*-h-   char    *translate_string (LVAL    *lval)
 *      LVAL    *lval - Lval containing string definition
 *
 *      translate_string- returns textual representation of string
 */              

char *translate_string (LVAL    *lval)
    {
    char *e_str = 0;

    e_str = (char*)calloc(1024, 1);

    if (lval->sym->nsize > 0)  // there is a symbolic name
        strcpy (e_str, lval->sym->name);
    else
        sprintf(e_str, "\t\t Translating string expression [%0X]", int(lval));

    return (e_str);
    }


/*-h-   char    *translate_array (LVAL    *lval)
 *      LVAL    *lval - Lval containing array definition
 *
 *      translate_array - returns textual representation of array
 */              

char *translate_array (LVAL    *lval)
    {
    char *e_str = 0;

    e_str = (char*)calloc(1024, 1);

    if (lval->sym->nsize > 0)  // there is a symbolic name
        strcpy (e_str, lval->sym->name);
    else
        sprintf(e_str, "\t\t Translating array expression [%0X]", int(lval));

    return (e_str);
    }


/*-h-   char    *translate_struct (LVAL    *lval)
 *      LVAL    *lval - Lval containing struct definition
 *
 *      translate_struct - returns textual representation of struct
 */              

char *translate_struct (LVAL    *lval)
    {
    char *e_str = 0;

    e_str = (char*)calloc(1024, 1);

    if (lval->sym->nsize > 0)  // there is a symbolic name
        strcpy (e_str, lval->sym->name);
    else
        sprintf(e_str, "\t\t Translating struct expression [%0X]", int(lval));

    return (e_str);
    }


/*-h-   char    *translate_bif_args (ARG_LIST *args)
 *      ARG_LIST *args - Link list of bif args
 *
 *      translate_bif_args - returns textual representation of bif arguments
 */              

char *translate_bif_args (ARG_LIST *args)
    {
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array; 
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string; 
    BOOL    is_struct;
    BOOL    first_arg = TRUE;
    LVAL    *lval;
    SYMBOL  *sym;

    char *arg_txt_ptr = 0, *e_str = 0, *e_idx = 0;
    
    

    e_str = (char*)calloc(1024, 1);

    sprintf (e_str, "(");  
                
    for (; args; args = args->next)
        {
        if (!first_arg)
            strcat (e_str, ", ");
        
        if (args->is_xpr)  
            {
            arg_txt_ptr = xlt_tree(args->arg.xpr);
            }

        else
            {
            lval        = args->arg.lval;
            sym         = lval->sym;
            index_expr  = lval->offset;
            is_array    = (lval->typ.dim != NULL);
            is_list     = is_list_type(sym->typ.base_typ);
            is_set      = is_set_type(sym->typ.base_typ);
            is_string   = is_string_type(sym->typ.base_typ);
            is_struct   = is_struct_type(sym->typ.base_typ);

            if (is_struct)
                arg_txt_ptr = translate_struct(lval);

            /* offset for array index */ 
            if (index_expr)
                e_idx = translate_index(index_expr, sym->typ);

            if (is_struct)
                arg_txt_ptr = translate_struct(lval);
            
            else if (is_array)
                arg_txt_ptr = translate_array(lval);

            else if (is_string)
                arg_txt_ptr = translate_string(lval);
            
            else if (is_list)
                arg_txt_ptr = translate_list(lval);

            else if (is_set)
                arg_txt_ptr = translate_set(lval);
            
            else  // Simple type
                {
                arg_txt_ptr = (char*)calloc(1024, 1);

                if ((sym->sym_class == SC_CONST) && (sym->name == 0))
                    {
                    sprintf(arg_txt_ptr, "unnamed constant");
                    }
                else
                    strcpy (arg_txt_ptr, sym->name);
                }

            if (e_idx)
                {
                strcat (arg_txt_ptr, e_idx);
                free (e_idx);
                e_idx = NULL;
                }
            }
        strcat (e_str, arg_txt_ptr);
        free (arg_txt_ptr);
        first_arg = FALSE;
        }
    strcat (e_str, ")");  

    return (e_str);     
    }                 


/*-h-   char    *translate_single_arg (ARG_LIST *args)
 *      ARG_LIST *args - Link list of bif args
 *
 *      translate_bif_args - returns textual representation of a single argument
 */              

char *translate_single_arg (ARG_LIST *args)
    {
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array; 
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string; 
    BOOL    is_struct;
    SYMBOL  *sym;
    LVAL   *lval;

    char *arg_txt_ptr = 0, *e_str = 0, *e_idx = 0;
    
    if (args->is_xpr)  
        {
        arg_txt_ptr = xlt_tree(args->arg.xpr);
        }

    else
        {
        lval        = args->arg.lval;
        sym         = lval->sym;
        index_expr  = lval->offset;
        is_array    = (lval->typ.dim != NULL);
        is_list     = is_list_type(sym->typ.base_typ);
        is_set      = is_set_type(sym->typ.base_typ);
        is_string   = is_string_type(sym->typ.base_typ);
        is_struct   = is_struct_type(sym->typ.base_typ);

        if (is_struct)
            arg_txt_ptr = translate_struct(lval);

        /* offset for array index */ 
        if (index_expr)
            e_idx = translate_index(index_expr, sym->typ);

        if (is_struct)
            arg_txt_ptr = translate_struct(lval);
            
        else if (is_array)
            arg_txt_ptr = translate_array(lval);

        else if (is_string)
            arg_txt_ptr = translate_string(lval);
            
        else if (is_list)
            arg_txt_ptr = translate_list(lval);

        else if (is_set)
            arg_txt_ptr = translate_set(lval);
            
        else  // Simple type
            {
            arg_txt_ptr = (char*)calloc(1024, 1);

            if ((sym->sym_class == SC_CONST) && (sym->name == 0))
                {
                sprintf(arg_txt_ptr, "unnamed constant");
                }
            else
                strcpy (arg_txt_ptr, sym->name);
            }

        if (e_idx)
            {
            strcat (arg_txt_ptr, e_idx);
            free (e_idx);
            e_idx = NULL;
            }
        }
    return (arg_txt_ptr);     
    }                 
    
/*-h-   char    *translate_bif_args_array (ARG_LIST *args)
 *      ARG_LIST *args - Link list of bif args
 *
 *      translate_bif_args - returns textual representation of bif arguments
 *
 *      Returns bif args as an array of char*
 */              

char **translate_bif_args_array (ARG_LIST *args)
    {
    BOOL    first_arg = TRUE;
    char  **arg_array;
    char   *arg_txt_ptr = 0, *e_str = 0, *e_idx = 0;
    int     arg_index = 0;
    
    
    arg_array = (char **)calloc(256, sizeof (char*));

    for (arg_index = 0; args; args = args->next, arg_index++)
        {
        if (arg_index > 256)
            {
            e_str = (char*)calloc(24, 1);
            xlt_error = 1;
            sprintf (e_str, "ERROR");
            arg_array[arg_index] = e_str;
            return (arg_array);
            }
        
        arg_txt_ptr = translate_single_arg (args);        
        arg_array[arg_index] = arg_txt_ptr;
        }
    // Just to be sure
    arg_array[arg_index+1] = 0;
    return (arg_array);     
    }                 
    

/*-h-   char    *xlt_proc_args (ARG_LIST *args, const char* ms_index)
 *      ARG_LIST *args - Link list of bif args
 *
 *      translate_bif_args - returns textual representation of bif arguments
 */              

char *xlt_queue_proc_args (ARG_LIST *args, const char* ms_index)
    {
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array, is_list, is_set, is_string, is_struct, is_multisite;
    BOOL    first_arg = TRUE;
    LVAL    *lval;
    SYMBOL  *sym;
    int      sz;
    
    char *arg_txt_ptr = 0, *e_str = 0, *e_idx = 0, *msi = 0, *e_tmp = 0;

    e_str = (char*)calloc(1024, 1);
    e_tmp = (char*)calloc(1024, 1);

    sprintf (e_str, "( ");  
                
    for (; args; args = args->next)
        {
        if (!first_arg)
            strcat (e_str, ", ");
        
        if (args->is_xpr)  
            {
            arg_txt_ptr = xlt_tree(args->arg.xpr);
            is_multisite= is_multisite_type(args->arg.xpr->typ.base_typ);
            if ((is_multisite) && (msi = strchr (arg_txt_ptr, '[')))
                {
                sz = int(msi) - int(arg_txt_ptr);
                strncpy (e_tmp, arg_txt_ptr, sz);
                e_tmp[sz] = 0;
                strcat (e_tmp, ms_index);
                strcat (e_tmp, msi);
                strcpy (arg_txt_ptr, e_tmp);
                }
            else if (is_multisite)
                strcat (arg_txt_ptr, ms_index);
            }

        else
            {
            lval        = args->arg.lval;
            sym         = lval->sym;
            index_expr  = lval->offset;
            is_array    = (lval->typ.dim != NULL);
            is_list     = is_list_type(sym->typ.base_typ);
            is_set      = is_set_type(sym->typ.base_typ);
            is_string   = is_string_type(sym->typ.base_typ);
            is_struct   = is_struct_type(sym->typ.base_typ);
            is_multisite= is_multisite_type(sym->typ.base_typ);

            if (is_struct)
                arg_txt_ptr = translate_struct(lval);

            /* offset for array index */ 
            if (index_expr)
                e_idx = translate_index(index_expr, sym->typ);

            if (is_struct)
                arg_txt_ptr = translate_struct(lval);
            
            else if (is_array)
                arg_txt_ptr = translate_array(lval);

            else if (is_string)
                arg_txt_ptr = translate_string(lval);
            
            else if (is_list)
                arg_txt_ptr = translate_list(lval);

            else if (is_set)
                arg_txt_ptr = translate_set(lval);
            
            else  // Simple type
                {
                arg_txt_ptr = (char*)calloc(1024, 1);

                if ((sym->sym_class == SC_CONST) && (sym->name == 0))
                    {
                    sprintf(arg_txt_ptr, "unnamed constant");
                    }
                else
                    strcpy (arg_txt_ptr, sym->name);
                }

            if (e_idx)
                {
                if (is_multisite)
                    strcat (arg_txt_ptr, ms_index);
                strcat (arg_txt_ptr, e_idx);
                free (e_idx);
                e_idx = NULL;
                }
            }
        strcat (e_str, arg_txt_ptr);
        free (arg_txt_ptr);
        first_arg = FALSE;
        }
    strcat (e_str, " )");  
    free (e_tmp);

    return (e_str);     
    }                 
    


/*-h-   char    *xlt_op_fam (op)
 *      LEX_VAL op; -- lexical value of the operator
 *
 *      xlt_op_fam - returns textual representation of operator
 */              
const char    *xlt_op_fam (LEX_VAL op)
    {   
    TEXT msg[80];

    switch (op)
        {
/*         case SHORT_OP:      return (T_TCS); */
/*         case WORD_OP:       return (T_TCW); */
        case INTEGER_OP:    return ("Int");
        case LWORD_OP:      return ("Unsigned");
        case FLOAT_OP:      return ("Float");
        case DOUBLE_OP:     return ("Float");
/*         case ROUND_OP:      return (T_TCIR);    */

        case ADD_OP:        return ("+");
        case BIT_AND_OP:    return ("&");
        case BIT_NOT_OP:    return ("~");
        case BIT_OR_OP:     return ("|");
        case BIT_XOR_OP:    return ("^");
        case BOOL_AND_OP:   return ("&&");
        case BOOL_NOT_OP:   return ("!");
        case BOOL_OR_OP:    return ("|");
        case BOOL_XOR_OP:   return ("***Boolean XOR***");
        case DIVIDE_OP:     return ("/");
        case EQUALITY_OP:   return ("==");
        case GREAT_OP:      return (">");
        case GREATEQ_OP:    return (">=");
        case LESS_OP:       return ("<");
        case LESSEQ_OP:     return ("<=");
        case MULTIPLY_OP:   return ("*");
        case MOD_OP:        return ("%");
        case NOTEQ_OP:      return ("!=");
        case NEGATE_OP:     return ("-");
        case SUBTRACT_OP:   return ("-");   

        default: 
            sprintf (msg, "unknown operator: %d (xlt_op_fam)", op);
            xlt_error = 1;
            return (0);
        }
    } /* xlt_op_fam */

/*-h-   int  xlt_op_type (op)
 *      LEX_VAL op; -- lexical value of the operator
 *
 *      xlt_op_type - Returns 1 for unary operator 2 for binary
 */              
int xlt_op_type (LEX_VAL op)
    {   
    TEXT msg[80];

    switch (op)
        {
        case SHORT_OP:
        case WORD_OP:
        case INTEGER_OP:
        case LWORD_OP:
        case FLOAT_OP:
        case DOUBLE_OP:
        case ROUND_OP:
            return (1);

        case ADD_OP:
        case BIT_AND_OP:
        case BIT_NOT_OP:
        case BIT_OR_OP:
        case BIT_XOR_OP:
        case BOOL_AND_OP:
        case BOOL_NOT_OP:
        case BOOL_OR_OP:
        case BOOL_XOR_OP:
        case DIVIDE_OP:
        case EQUALITY_OP:
        case GREAT_OP:
        case GREATEQ_OP:
        case LESS_OP:
        case LESSEQ_OP:
        case MULTIPLY_OP:
        case MOD_OP:
        case NOTEQ_OP:
        case NEGATE_OP:
        case SUBTRACT_OP:
            return (2);

        default: 
            sprintf (msg, "unknown operator: %d (xlt_op_fam)", op);
            xlt_error = 1;
            return (0);
        }
    } /* xlt_op_fam */


/*-h-   char *xlt_constant_list (LIST list)
 *      LIST     list  - Ptr to list struct
 *
 *  Get_utl_decl_default returns the default value string
 */

char *xlt_constant_list (LIST list)
    {
    TEXT        msg[80];
    int size, cnt;
    WORD *lptr = list.listptr;
    char  str[80];
    char        *val_str;

    val_str = (char *)calloc(MAX_LINE_SIZE,1);
    if (val_str == NULL)
        {
        sprintf (msg, "Can't allocate memory in xlt_constant");
        g_panic (msg);
        }

    size = list.list_len;  // grab the list size
    for (cnt = 0; cnt < (size - 1); cnt++)
        val_str[cnt] = '(';
    val_str[cnt++] = 0;
    sprintf (str, "UnsignedL(%d,", size);
    strcat (val_str, str);
    sprintf (str, "%d)", *lptr++);
    strcat (val_str, str);
    for (cnt = 0; cnt < (size - 1); cnt++)
        {
        sprintf (str, " + %d)", *lptr++);
        strcat (val_str, str);
        }
    return (val_str);
    }

/*-h-   char*   xlt_constant (e_type, value, tdef)
 *      LEX_VAL e_type  - type of constant
 *      VAL     value   - value of constant
 *      TDEF    tdef    - type definition
 *
 *  Xlt_constant translates a constant value
 */

char  *xlt_constant (LEX_VAL e_type, VAL  value, TDEF    tdef)
    {
    COUNT       i;  
    TEXT        msg[80];
    char        *val_str;
    COUNT       set_bit_len;
    COUNT       set_wd_len;
    TEXT        *str, *list_str = 0;
    SYMBOL      *sym;

    val_str = (char *)calloc(MAX_LINE_SIZE,1);
    if (val_str == NULL)
        {
        sprintf (msg, "Can't allocate memory in xlt_constant");
        g_panic (msg);
        }

    switch (e_type)  
        {
        case L_BCON:
            if ((WORD) (value.vals.val))
                {
                sprintf (val_str, "TRUE");
                return (val_str);
                }
            else
                {
                sprintf (val_str, "FALSE");
                return (val_str);
                }

        case L_ECON:
            sprintf(val_str, "%d", (int)value.vals.val);
            return val_str;

        case L_ICON:  
            switch (simple_type(tdef.base_typ))
                {
                case ST_SHORT: 
                case ST_WORD:
                    sprintf(val_str, "%d", (WORD)value.vals.val);
                    return val_str;
                        
                case ST_LWORD:
                case ST_INTEGER:
                case ST_OBJECT:
                    sprintf(val_str, "%d", (int)value.vals.val);
                    return val_str;

                case ST_FLOAT:
                    sprintf(val_str, "%f", (FLOAT)value.vals.val);
                    return val_str;

                case ST_DOUBLE:
                    sprintf(val_str, "%f", (DOUBLE)value.vals.val);
                    return val_str;

                default:
                    sprintf (msg, "bad type: %lx (g_push_constant)", tdef.base_typ);
                    g_panic (msg);
                    break; 
                }
            break;

        case L_FCON:
            if (tdef.base_typ == ST_FLOAT)
                {
                sprintf(val_str, "%f", (FLOAT)value.vals.dn);
                return val_str;
                }
            else
                {
                sprintf(val_str, "%f", value.vals.dn);
                return val_str;
                }
    
        case L_SCON:
            sprintf (val_str, "\"%s\"", value.vals.str.sptr);
/*             strncpy (val_str, value.vals.str.sptr, value.vals.str.slen); */
/*             val_str[value.vals.str.slen] = 0; */
            return val_str;

        case X_SETCON: 
            sprintf(val_str, "**Cannot translate sets**");
            return val_str;

//             /* push set */
//             set_bit_len = value.vals.set.setlen;
//             set_wd_len  = bit_to_word (set_bit_len); 
//             code_size  += g_make_psh_imm (set_wd_len, value.vals.set.setptr, ST_WORD);

//             /* push length in bits (msb is extend flag) */
//             if (value.vals.set.extend)
//                 set_bit_len |= 0x8000;
//             code_size  += g_make_psh_imm (G_WORD_WSIZE, &set_bit_len, ST_WORD);
//             break;  

        case X_LISTCON:
            list_str = xlt_constant_list(value.vals.list);
            if (list_str)
                {
                strcpy (val_str, list_str);
                free (list_str);
                }
            return val_str;

        default:
            sprintf (msg, "bad constant type: %d (xlt_constant)", e_type);
            g_panic (msg);
            return (0);
        }
    return (NULL);
    } /* xlt_constant */


/*-h-   char*   xlt_tree (e_term *)
 *      E_TERM  *e   - points to the expression term tree to translate
 *
 *   Xlt_tree translates an expression tree. Returns ascii string
 */

char* xlt_tree (E_TERM  *e)
    {
    LWORD   code_size; 
    E_TERM *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set; 
    BOOL    is_string; 
    BOOL    is_struct; 
    SYMBOL *sym;
    LWORD  *bra_adr;
    LWORD   bra_offset;
    WORD    bool_true = YES;
    WORD    bool_false = NO;
    LVAL    *lval;
    char   *e_str, *e_tmp = NULL, *e_idx = NULL;
    char   *e_left = NULL, *e_right = NULL;
    const char *e_op = NULL;
    int     op_type;

    if (!e)
        return (0); 

    /* identifiers - simple variable, arrays, strings, string arrays */

    if (e->e_type == L_IDENT)
        {          
        lval        = &(e->value.vals.lval);
        sym         = e->value.vals.lval.sym;
        index_expr  = e->value.vals.lval.offset;
        is_array    = (e->typ.dim != NULL);
        is_list     = is_list_type(sym->typ.base_typ);
        is_set      = is_set_type(sym->typ.base_typ);
        is_string   = is_string_type(sym->typ.base_typ);
        is_struct   = is_struct_type(sym->typ.base_typ);

        /* offset for array index */ 
        if (index_expr)
            e_idx = translate_index(index_expr, sym->typ);

        if (is_struct)
            e_str = translate_struct(lval);

        else if (is_array)
            e_str = translate_array(lval);
        
        else if (is_string)
            e_str = translate_string(lval);

        else if (is_list)
            e_str = translate_list(lval);
        
        else if (is_set)
            e_str = translate_set(lval);

        else  // Simple type
            {
            e_str = (char*)calloc(1024, 1);
            
            if ((sym->sym_class == SC_CONST) && (sym->name == 0))
                {
                sprintf(e_str, "unnamed constant");
                }
            else
                strcpy (e_str, sym->name);
            }
            
        if (e_idx)
            {
            strcat (e_str, e_idx);
            free (e_idx);
            e_idx = NULL;
            }
        }

    else if (is_const (e->e_type))
        e_str = xlt_constant(e->e_type, e->value, e->typ);

    else if (e->e_type == FUNC_CALL)
        {
        PROC *func;
        xlt_bif_ptr xlt_ptr;

        func = e->value.vals.func;

        xlt_ptr = xlt_bif_func_tab[func->proc_no];

        e_str = (*xlt_ptr)(func, NULL);
        }
         
    else if (e->e_type == USER_FUNC_CALL || e->e_type == SERVICE_FUNC_CALL)
        e_str = xlt_user_or_service_proc_call(e);
   
    /* resolve each side of tree, then generate the code for the operator */

    else    
        {
        e_str = (char*)calloc(1024, 1);

        
        if (is_array_or_struct_op (e))           
            code_size += g_array_op (e);

        else if (is_array_scalar_op (e))    
            code_size += g_array_scalar_op (e);

        else if (is_list_op (e))                 
            code_size += g_list_op (e); 

        else if (is_set_op (e))             
            code_size += g_set_op (e); 

        else if (is_scalar_op (e))          /* must be last test */
            code_size += g_scalar_op (e);

        else if (e->e_type == BOOL_AND_OP || e->e_type == BOOL_OR_OP) 
            {
            e_left =  xlt_tree (e->left);
            e_right = xlt_tree (e->right);
            sprintf (e_str, "(%s %s %s)", e_left, (e->e_type == BOOL_AND_OP)? "&&" : "||", e_right);
            }
        else if (e->e_type == CHECK_OP)
            {
            e_left =  xlt_tree (e->left);
            sprintf(e_str, "%s", e_left);
            if (e_left != NULL)
                free (e_left);
            }
        else if (e->e_type == L_TMID)
            {
            sprintf(e_str, "\t\t Translating tmid expression [%0X]", int(lval));
//             code_size += g_make_psh_imm (G_STK_INTG_WSIZE, &(e->value.vals.val), ST_INTEGER);
            }
         else    /* other scalar type which generates instructions */
            {
            e_right = xlt_tree (e->right);
            e_left =  xlt_tree (e->left);
            e_op = xlt_op_fam (e->e_type);

            if (e_op)
                {
                op_type = xlt_op_type (e->e_type);
                if ((op_type == 2) && (e_right) && e_left)
                    sprintf(e_str, "(%s %s %s)", e_left, e_op, e_right);
                else
                    sprintf(e_str, "(%s (%s))", e_op, e_left);
                    
                }
            else  // I think with no operator only e_left is valid
                {
                sprintf(e_str, "%s", e_left);
                }
            }
        }  

    if (e_right != NULL)
        free (e_right);
    if (e_left != NULL)
        free (e_left);
                  
    return (e_str);
    } /* xlt_tree */

