/**************************  Unison ******************************************** 
 *
 * Translator.cxx -- Routines for the Cadence to Unison tranlator
 * 
 *******************************************************************************
 */                       

/*  REVISION HISTORY     : most recent first
 *
 *  08-08-20    ken     Created
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <ctype.h>
#include "include/ltx_std.h"  
#include "include/translator.h"
#include "include/trans_expr.h"
#include "include/translator_defs.h"
#include "include/trans_bifs.h"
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
#include "include/tm_types.h"
#include "include/trans_ppvi.h"
#include "include/trans_cpmu.h"
#include "include/trans_extm.h"
#include "include/trans_dctm.h"
#include "include/trans_dighr.h"
#include "include/trans_cbit.h"

BOOL debug_xlt = YES;
BOOL inside_tm = FALSE;
int  indent_size = 0;
char tm_indent_string[MAXPATHLEN];
char tm_method_name[MAXPATHLEN];   // Name of method for translating test methods
int  xlt_error = 0;
int tmp_var_index = 0;

/* typedef char* ((*xlt_bif_ptr) (PROC *)); */

/* extern  xlt_bif_ptr *xlt_bif_func_tab; */


/*-h-   const char*   get_utl_decl_dir (stmt_typ)
 *      LEX_VAL stmt_typ  - Type of statement
 *
 *  get_utl_decl_dir returns TM_INPUT_PARAM, TM_OUTPUT_PARAM or
 *  TM_INPUT_OUTPUT_PARAM depending on the statement type
 *
 */

const char  *get_float_tmp_var (LEX_VAL stmt_typ)
    {
    switch (stmt_typ)
        {
        case K_IN:
            return ("TM_INPUT_PARAM");

        case K_OUT:
            return ("TM_OUTPUT_PARAM");

        case K_IN_OUT:
            return ("TM_INPUT_OUTPUT_PARAM");
            
        default:
            xlt_error = 1;
            return ("***More_than_3_Dimensions***");
        }
    }



/*-h-   const char*   get_utl_decl_dir (stmt_typ)
 *      LEX_VAL stmt_typ  - Type of statement
 *
 *  get_utl_decl_dir returns TM_INPUT_PARAM, TM_OUTPUT_PARAM or
 *  TM_INPUT_OUTPUT_PARAM depending on the statement type
 *
 */

const char  *get_utl_decl_dir (LEX_VAL stmt_typ)
    {
    switch (stmt_typ)
        {
        case K_IN:
            return ("TM_INPUT_PARAM");

        case K_OUT:
            return ("TM_OUTPUT_PARAM");

        case K_IN_OUT:
            return ("TM_INPUT_OUTPUT_PARAM");
            
        default:
            xlt_error = 1;
            return ("***More_than_3_Dimensions***");
        }
    }


/*-h-   const char*   get_utl_decl_dimsize (decl_typ)
 *      TDEF *decl_typ  - decl to translate
 *
 *  Get_utl_decl_dimsize returns the text of the dim size
 */

const char  *get_utl_decl_dim_text (TDEF& decl_typ)
    {
    COUNT       i;  
    BASE_TYP    cad_type = decl_typ.base_typ;
    DIM_LIST    *dl = decl_typ.dim;

    if (is_multisite_type(cad_type))   // Skip the multisite dimension
        dl = dl->next;

    if (dl == NULL)
        return ("");
    
    if (dl->next == NULL)
        return ("1D");

    if (dl->next->next == NULL)
        return ("2D");

    if (dl->next->next->next == NULL)
        return ("3D");

    xlt_error = 1;
    return ("***More_than_3_Dimensions***");
    }

/*-h-  VOID get_utl_dim_def ( dim_txt, decl_typ)
 *      char *dim_txt   - resulting text
 *      TDEF *decl_typ  - decl to translate
 *
 *  Get_utl_dim_def returns the unison dimension definition text
 */

VOID get_utl_dim_def (char * dim_txt, TDEF& decl_typ)
    {
    COUNT       i;  
    BASE_TYP    cad_type = decl_typ.base_typ;
    DIM_LIST    *dl = decl_typ.dim;
    int         dcnt, d1, d2, d3;
    char        d1_txt[20], d2_txt[20], d3_txt[20];

    if (is_array_of_type(cad_type))   // Skip the 'array of' dimension
        dl = dl->next;

    if (is_multisite_type(cad_type))   // Skip the multisite dimension
        dl = dl->next;

    if (dl == NULL)
        {
        dim_txt[0] = 0;
        return;
        }

    d1 = dl->hi;
    dl = dl->next;

    if (d1 == 0)
        sprintf(d1_txt, " ? ");
    else
        sprintf(d1_txt, "%d", d1);
    
    
    if (dl == NULL)
        {
        sprintf(dim_txt, "(%s", d1_txt);
        return;
        }

    d2 = dl->hi;
    dl = dl->next;

    if (d2 == 0)
        sprintf(d2_txt, " ? ");
    else
        sprintf(d2_txt, "%d", d2);

    if (dl == NULL)
        {
        sprintf(dim_txt, "(%s, %s", d1_txt, d2_txt);
        return;
        }

    d3 = dl->hi;
    dl = dl->next;

    if (d3 == 0)
        sprintf(d3_txt, " ? ");
    else
        sprintf(d3_txt, "%d", d3);

    if (dl == NULL)
        {
        sprintf(dim_txt, "(%s, %s, %s", d1_txt, d2_txt, d3_txt);
        return;
        }

    xlt_error = 1;
    sprintf(dim_txt, "(***More_than_3_Dimensions***");
    return;
    }


/*-h-   VOID  get_utl_typedef (typ_txt, decl_typ)
 *      char *typ_txt   - resulting text
 *      TDEF *decl_typ  - decl to translate
 *
 *  get_utl_typedef returns the unison version of the type definition
 */

VOID get_utl_typedef (char *typ_txt, TDEF &decl_typ)
    {
    COUNT       i;  
    BASE_TYP    cad_type = decl_typ.base_typ;
    const char        *array_spec = (is_array_of_type(cad_type))?"ArrayOf":"";

    if (cad_type & ST_BOOLEAN)
        {
        sprintf(typ_txt, "%sBool%s%s", array_spec, is_multisite_type(cad_type) ? "M" : "S", 
                                     get_utl_decl_dim_text(decl_typ));
        }

    else if (cad_type & (ST_INTEGER | ST_LCOUNT | ST_SHORT))
        {
        sprintf(typ_txt, "%sInt%s%s", array_spec, is_multisite_type(cad_type) ? "M" : "S", 
                                     get_utl_decl_dim_text(decl_typ));
        }

    else if (cad_type & (ST_WORD | ST_LWORD | ST_UNSIGNED))
        {
        sprintf(typ_txt, "%sUnsigned%s%s", array_spec, is_multisite_type(cad_type) ? "M" : "S", 
                                     get_utl_decl_dim_text(decl_typ));
        }

    else if (cad_type & (ST_FLOAT | ST_DOUBLE))
        {
        sprintf(typ_txt, "%sFloat%s%s", array_spec, is_multisite_type(cad_type) ? "M" : "S", 
                                     get_utl_decl_dim_text(decl_typ));
        }

    else if (cad_type & ST_STRING)
        {
        sprintf(typ_txt, "%sString%s%s", array_spec, is_multisite_type(cad_type) ? "M" : "S", 
                                     get_utl_decl_dim_text(decl_typ));
        }

    else if (cad_type & ST_LIST)
        {
        sprintf(typ_txt, "%sUnsigned%sL", array_spec, is_multisite_type(cad_type) ? "M" : "S");
        }

    else if (cad_type & ST_PIN)
        {
        sprintf(typ_txt, "%sPinM%s", array_spec, get_utl_decl_dim_text(decl_typ));
        }
    else if (cad_type & ST_PIN_LIST)
        {
        sprintf(typ_txt, "%sPinML%s", array_spec, get_utl_decl_dim_text(decl_typ));
        }
    else 
        {
        xlt_error = 1;
        sprintf (typ_txt, "%s***Unsupported_type***", array_spec);
        }
    }

/*-h-   VOID get_utl_decl_default (result, dlist_ptr)
 *      DECL_LIST *dlist_ptr  - decl to translate
 *      char     *result    - string to put result in
 *
 *  Get_utl_decl_default returns the default value string
 */

VOID get_utl_decl_default (char *result, DECL_LIST *dlist_ptr)
    {
    COUNT       i;  
    TDEF        decl_typ = dlist_ptr->typ;
    BASE_TYP    cad_type = dlist_ptr->typ.base_typ;
    char       *tmp_result = 0;

    if (dlist_ptr->init == FALSE)   // No default value
        {
        result[0] = 0;
        return;
        }

    else if (cad_type & (ST_INTEGER | ST_LCOUNT | ST_SHORT | ST_WORD | ST_LWORD | ST_UNSIGNED))
        {
        sprintf(result, "%d", int(dlist_ptr->init_val.vals.val));
        }

    else if (cad_type & (ST_FLOAT | ST_DOUBLE))
        {
        sprintf(result, "%12g", dlist_ptr->init_val.vals.dn);
        }

    else if (cad_type & ST_BOOLEAN)
        {
        sprintf(result, "%s", (dlist_ptr->init_val.vals.val == 0) ? "FALSE" : "TRUE");
        }

    else if (cad_type & ST_STRING)
        {
        sprintf(result, "\"%s\"", dlist_ptr->init_val.vals.str.sptr);
        }

    else if (cad_type & ST_LIST)
        {
        tmp_result = xlt_constant_list (dlist_ptr->init_val.vals.list);
        if (tmp_result)
            {
            strcpy (result, tmp_result);
            free(tmp_result);
            }
        }

    else if (cad_type & ST_PIN)
        {
        sprintf(result, "*** Pin default ***");
        }

    else if (cad_type & ST_PIN_LIST)
        {
        tmp_result = xlt_constant_list (dlist_ptr->init_val.vals.list);
        if (tmp_result)
            {
            strcpy (result, tmp_result);
            free(tmp_result);
            }
        }

    else 
        {
        xlt_error = 1;
        sprintf (result, "***Unsupported_type***");
        }
    }



XLT_E_LIST *translate_e_list(E_LIST * el)
    {
    XLT_E_LIST *xel;

    xel = (XLT_E_LIST *)calloc (1, sizeof (XLT_E_LIST));
    xel->size = el->size;
    xel->flags = el->flags;

    if (el->expr)
        {
        xel->expr_str = xlt_tree(el->expr);
        xel->expr = el->expr;
        }
    if (el->next)
        xel->next = translate_e_list(el->next);
    
    return (xel);
    }

XLT_FP_LIST *translate_fp(FP_LIST * fp)
    {
    XLT_FP_LIST *xfp;

    xfp = (XLT_FP_LIST *)calloc (1, sizeof (XLT_FP_LIST));
    xfp->opcode = fp->opcode;
    if (fp->elist)
        xfp->elist = translate_e_list(fp->elist);

    if (fp->next)
        xfp->next = translate_fp(fp->next);
    
    return (xfp);
    }


void  xlt_eol( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    if (strlen(s->txt) > 1)
        {
        char *str = (char*)calloc(1024, 1);
        strcat (str, s->txt);
        
        char *comment = strstr (str, "--");  // Look for comment
        if (comment)
            {
            comment[0] = '/';
            comment[1] = '/';
            }
        fprintf (prgf, "%s\n",str);
        free (str);
        }
    else
        fprintf (prgf, "%s\n",s->txt);
    }


void  xlt_test_method_decl( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    Calendar cal;
    COUNT year, month, day;

    cal.set();
    cal.get_date(&year, &month, &day);
    fprintf (hdrf, "#include \"CoreFamily.h\"\n");
    fprintf (hdrf, "\n");
    fprintf (hdrf, "class %s : public CoreFamily\n", tm_method_name);
    fprintf (hdrf, "    {\n");
    fprintf (hdrf, "    protected:\n");
    fprintf (hdrf, "    // Parameters and class data\n");    
    fprintf (hdrf, "\n");
       
    fprintf (prgf, "#include \"%s.h\"\n", tm_method_name);
    fprintf (prgf, "\n");
    fprintf (prgf, "TMFAMILY_CLASS (%s)\n", tm_method_name);
    fprintf (prgf, "\n");
    fprintf (prgf, "%s::%s()\n", tm_method_name, tm_method_name);
    fprintf (prgf, "    {\n");
    }

void  xlt_elseif ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    E_TERM *expr;
    char   *eptr = 0;
    
    fprintf (prgf, "%selseif (", tm_indent_string);
    
    expr = s->typ.if_val.if_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, "%s)", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }

    fprintf (prgf, "\n%s{\n", tm_indent_string);
        
    }

void  xlt_else ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%selse\n%s{\n", tm_indent_string, tm_indent_string);
    }

void  xlt_end_if ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%s}\n", tm_indent_string);
    }

void  xlt_while ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    E_TERM *expr;
    char   *eptr = 0;
    
    fprintf (prgf, "%swhile (", tm_indent_string);
    
    expr = s->typ.while_val.while_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, "%s)", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }

    fprintf (prgf, "\n%s{\n", tm_indent_string);
    }


void  xlt_end_while ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%s}\n", tm_indent_string);
    }


void  xlt_break ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%sbreak;\n", tm_indent_string);
    }


void  xlt_next ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%snext;\n", tm_indent_string);
    }


void  xlt_user_proc_def ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    char        utl_typ_txt[80], dim_arg_txt[80], decl_txt[MAXPATHLEN];
    SUBR_DECL  *subr;
    ID_LIST    *parms;
    
    subr = &(s->typ.subr);
    
    if (subr->return_len)  // If its a function
        {
        get_utl_typedef(utl_typ_txt, subr->typ);  
        fprintf (hdrf, "%sextern %s %s(", tm_indent_string, utl_typ_txt, subr->name);
        fprintf (prgf, "%s%s %s(", tm_indent_string, utl_typ_txt, subr->name);
        }
    else
        {
        fprintf (hdrf, "%sextern %s(", tm_indent_string, subr->name);
        fprintf (prgf, "%s%s(", tm_indent_string, subr->name);
        }
    
    for (parms = subr->parm_ids; parms; parms = parms->next)
        {
        get_utl_typedef(utl_typ_txt, parms->sym->typ); 
        fprintf (hdrf, "%s %s", utl_typ_txt, parms->id);
        fprintf (prgf, "%s %s", utl_typ_txt, parms->id);
        if (parms->next)
            {
            fprintf (hdrf, ", ");
            fprintf (prgf, ", ");
            }
        }
    fprintf (hdrf, "); \n");
    fprintf (prgf, ")\n%s    { \n", tm_indent_string);
    }


void  xlt_user_proc_body ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    // doesn't need to do anything
    //    fprintf (prgf, "Translate Procedure body\n%s\n", s->txt);
    }


void  xlt_bif_proc ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    char* bif_txt = 0, *bif_args = 0;
    unsigned proc_no = 0;
    PROC *proc_ptr = &s->typ.proc;
    xlt_bif_ptr xlt_ptr;

    xlt_ptr = &xlt_bad_bif;
    bif_txt = (*xlt_ptr)(proc_ptr, s);
        
    proc_no = proc_ptr->proc_no;
    
    xlt_ptr = xlt_bif_func_tab[proc_no];

    bif_txt = (*xlt_ptr)(proc_ptr, s);
    
    if (bif_txt)
        {
        fprintf (prgf, "%s%s;\n",  tm_indent_string, bif_txt);
        free (bif_txt);
        }
    }


void  xlt_user_queue_proc_call ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    char *proc_args = 0;
    unsigned proc_no = 0;
    PROC *proc_ptr = &s->typ.proc;
    char proc_txt[1024];

    fprintf (prgf, "%sfor (SiteIter AutoVar_si1 = ActiveSites.Begin(); !AutoVar_si1.End(); AutoVar_si1++)\n%s    {\n",
             tm_indent_string, tm_indent_string );

    if (proc_ptr->args)
        {
        sprintf (proc_txt, "%s    %s ", tm_indent_string, proc_ptr->proc_def->name);
        proc_args = xlt_queue_proc_args(proc_ptr->args, "[*AutoVar_si1]");
    
        if (proc_args)
            {
            strcat (proc_txt, proc_args);
            free (proc_args);
            }
        fprintf (prgf, "%s   %s ()\n%s    }\n", tm_indent_string,
                 proc_txt, tm_indent_string);
        }
    else
        {
        fprintf (prgf, "%s   %s ()\n%s    }\n", tm_indent_string,
                 proc_ptr->proc_def->name, tm_indent_string);
        }
    return;
    }


char *xlt_user_or_service_proc_call (STMT *s)
    {
    char *proc_args = 0;
    unsigned proc_no = 0;
    PROC *proc_ptr = &s->typ.proc;
    char *proc_txt = (char*)calloc(1024, 1);


    if (proc_ptr->args)
        {
        sprintf (proc_txt, "%s%s ", tm_indent_string, proc_ptr->proc_def->name);
        proc_args = translate_bif_args(proc_ptr->args);
    
        if (proc_args)
            {
            strcat (proc_txt, proc_args);
            free (proc_args);
            }
        }
    else
        sprintf (proc_txt, "%s%s ()", tm_indent_string, proc_ptr->proc_def->name);

    return (proc_txt);
    }

char *xlt_user_or_service_proc_call (E_TERM *e)
    {
    char *proc_args = 0;
    unsigned proc_no = 0;
    PROC *proc_ptr = NULL;
    char *proc_txt = (char*)calloc(1024, 1);

    proc_ptr =  e->value.vals.func;
    
    if (proc_ptr->args)
        {
        sprintf (proc_txt, " %s ", proc_ptr->proc_def->name);
        proc_args = translate_bif_args(proc_ptr->args);
    
        if (proc_args)
            {
            strcat (proc_txt, proc_args);
            free (proc_args);
            }
        }
    else
        sprintf (proc_txt, "%s ()", proc_ptr->proc_def->name);

    return (proc_txt);
    }


void  xlt_user_proc_end ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    //fprintf (prgf, "Translate Procedure end\n%s\n", s->txt);
    fprintf (prgf, "%s    }\n \n", tm_indent_string);
    }


void  xlt_user_return ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "Translate Return\n%s\n", s->txt);
    }


void  xlt_decl ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    char        utl_typ_txt[80], dim_arg_txt[80], decl_txt[MAXPATHLEN];
    DECL_LIST   *dlist = s->typ.decl.identifiers;
    TDEF        decl_typ = dlist->typ;
    BASE_TYP    cad_type = decl_typ.base_typ;
    char *arg_name;
    const char *storage_class;

    if (s->scope->s_type == BEGIN_TMETHOD_ARGS)
        {
        // Get the identifier
        arg_name = dlist->ident;

        // Fill in the .h entry first... simple decl
        get_utl_typedef(utl_typ_txt, decl_typ); 
        get_utl_dim_def(dim_arg_txt, decl_typ);  
        fprintf (hdrf, "%s%s\t\t%s%s);\n", tm_indent_string, utl_typ_txt, arg_name, dim_arg_txt);
        
        // Then the parameter declaration

        // If there is a unit specifier, then set that first
        if (s->typ.decl.env_type_modifier)
            {
            fprintf (prgf, "%s%s.SetUnits (\"%s\");\n", tm_indent_string, arg_name, 
                                                        s->typ.decl.env_type_modifier);
            }

        get_utl_decl_default (decl_txt, s->typ.decl.identifiers);
        fprintf (prgf, "%sAddParameter (%s, \"%s\", \"%s\", %s);\n", tm_indent_string, arg_name, 
                                                arg_name, decl_txt, get_utl_decl_dir(s->s_type));
        }
    else
        {
        if ((s->scope->s_type != K_MAIN) || (s->scope->s_type != K_LOCAL))
            {    // Get variable class
            storage_class =  "";
            switch (s->typ.decl.s_class)
                {
                case BEGIN_STATIC:
                    storage_class = "static ";
                    break;
                case BEGIN_GLOBAL:
                    // Note: Global class may require another file to put them
                    // outside of any function definition
                    storage_class = "global ";
                    break;
                default:
                    break;
                }
            }
        for(dlist = s->typ.decl.identifiers; dlist; dlist = dlist->next)
            {
            decl_typ = dlist->typ;

            // Get the identifier
            arg_name = dlist->ident;

            get_utl_typedef(utl_typ_txt, decl_typ); 
            get_utl_dim_def(dim_arg_txt, decl_typ); 
            get_utl_decl_default (decl_txt, dlist);

            // Lists don't support arrays and the size information is in a
            // different place
            if (is_list_type(cad_type))
                {
                if (dim_arg_txt[0] != 0)  // Can't support array of lists
                    {
                    xlt_error = 1;
                    strcat (dim_arg_txt, "*** Array of lists not supported ***");
                    }
                sprintf(dim_arg_txt, "(%d", s->typ.decl.bsize);
                }
            if (decl_txt[0] == 0)
                {
                fprintf (prgf, "%s%s%s\t\t%s%s%s;\n", tm_indent_string, storage_class, utl_typ_txt, 
                         arg_name, dim_arg_txt, (dim_arg_txt[0] == 0) ? "" : ")");
                }
            else
                {
                fprintf (prgf, "%s%s%s\t\t%s%s%s%s);\n", tm_indent_string, storage_class, utl_typ_txt, 
                         arg_name, dim_arg_txt, (dim_arg_txt[0] == 0) ? "(" : ", ", decl_txt);
                }
            }
        }
    }

void  xlt_end_args( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (hdrf, "    }\n");
    fprintf (hdrf, "\n");
       
    fprintf (prgf, "    }\n");
    fprintf (prgf, "\n");
    }


void  xlt_trap ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "Translate Trap (shouldn't get here)\n%s\n", s->txt);
    }


/*-h-   char    *xlt_ap_read_var (STMT *s)
 *      STMT    *s;         - points to a AP statement
 *      LWORD   code_size;   - counts code already generated.
 *
 *  xlt_ap_read translates a read instruction's lval
 *      
 */     

char * xlt_ap_read_var (STMT *s)
    {
    READ_AP    *ap;
    E_TERM  *index_expr;
    BOOL    index_on_stack;
    LCOUNT  index_val;
    LVAL    *lval; 
    SYMBOL  *sym;
    WORD    opcode;
    char   *e_str, *e_tmp = NULL, *e_idx = NULL;
    char   *e_left = NULL, *e_right = NULL;

    e_str = (char*)calloc(1024, 1);

    if (!s)
        {
        sprintf (e_str, "XLT_ERROR - no read statement");
        return(e_str);
        }

    ap = &s->typ.read_ap;
           
    lval        = &ap->l_value; 
    index_expr  = lval->offset;   
    sym         = lval->sym;
    
    if (index_expr)   /* offset for array index */ 
        {    
        /* optimize for constant index expression */ 
        if (is_const (index_expr->e_type)) 
            {
            index_on_stack  = NO; 
            index_val       = index_expr->value.vals.val;
            index_val = (index_val / get_size(index_expr->typ.base_typ)) + 1;
            e_idx = (char*)calloc(1024, 1);
            sprintf(e_idx, "[%d]", int(index_val));
            }
        else
            {
            // Skip all the check limits calculation. Check validity through the
            // 4 layers.
            if (!index_expr || !index_expr->left || !index_expr->left->left ||
                !index_expr->left->left->left)
                {
                xlt_error = 1;
                e_idx = 0;
                }
            else
                index_expr = index_expr->left->left->left;
            
            e_tmp = xlt_tree(index_expr); 
            if (e_tmp)
                {
                e_idx = (char*)calloc(1024, 1);
                sprintf(e_idx, "[%s - 1]", e_tmp);
                free (e_tmp);
                e_tmp = NULL;
                }
            index_on_stack  = YES;
            index_val       = 0;  
            }
        }
    
    strcat (e_str, sym->name);
    
    if (e_idx)
        {
        strcat (e_str, e_idx);
        free (e_idx);
        e_idx = NULL;
        }
    
    return(e_str);
             
    } /* xlt_ap_read_var */

/*-h-   STMT    *xlt_ap_read ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
 *      STMT    *s;         - points to a AP statement
 *      LWORD   code_size;   - counts code already generated.
 *
 *  xlt_ap_read translates a read instruction
 *      
 */     

void xlt_ap_read ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    READ_AP    *ap;
    LVAL    *lval; 
    WORD    opcode;
    char   *e_str;

    ap = &s->typ.read_ap;
    lval        = &ap->l_value; 
 
    e_str = xlt_ap_read_var(s);

    opcode = s->typ.read_ap.opcode + g_swap_size(lval->sym->typ.base_typ);
    
    // Eventually this will just check for an extm instrument.
    if ((ap->device != TM_EXTM_06) && (ap->device != TM_EXTM_13) && (ap->device != TM_EXTM_12) && (ap->device != TM_EXTM_14)) // 
        {
        fprintf (prgf, "\tvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv\n");
        fprintf (prgf, "\t\tRead AP FP device # = %d, opcode = %d\n", ap->device, int(opcode));
        fprintf (prgf, "\t\t\t Arg = %s\n", e_str);
        fprintf (prgf, "\t^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n");
        }

    free (e_str);
    return;
             
    } /* xlt_ap_read */


void  xlt_ap_write ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    WRITE_AP    *ap;
    ENV         *tm;
    SYMBOL      *sym;        
    SYMBOL       save_sym;        
    FP_LIST     *fp;       
    XLT_FP_LIST *xlt_fp, *fp_tmp;
    E_TERM      *e;          
    E_LIST      *el, *new_patt, *new_vd, *patt_list, *vd_list, *vd_tail;    
    E_LIST      *new_rb, *rb_list, *rb_tail;    
    XLT_E_LIST  *xel_tmp;
    O_LIST      *o_list;     
    BOOL         is_array, is_set, use_sap, proc_based_tm;
    COUNT        offsets, patt_offsets, size;
    WORD         ap_offset;   
    WORD         read_back_addr = NO;
    LWORD        code_size = 0;

    if (!s)
        return;

    //fprintf (prgf, "\n\n//%s\n\n", s->txt);

    o_list = (O_LIST *)NULL;
    vd_list = vd_tail = patt_list = (E_LIST *)NULL;
    new_rb = rb_list = rb_tail = (E_LIST *)NULL;

    ap = &s->typ.write_ap;
    tm = get_ap_tm (s);           

    proc_based_tm = (ap->device > MAX_TC_TM) ? YES : NO;

    /* Check for and accumulate list of patterns and block data
     * List will be backwards from incoming e_list to facilitate stack 
     * pushing.  If any data found, push onto stack before any action 
     * packet stuff.
     */
    patt_offsets    = 0;
    
    if (ap->elist)
        {
        fprintf (prgf, "There is a pattern/block data ap elist = %0x\n", int(ap->elist));
        
        for (el = ap->elist; el; el = el->next)
            {
            patt_offsets++;
            new_patt        = (E_LIST *) calloc (1, sizeof (E_LIST)); 
            new_patt->expr  = el->expr; 
            new_patt->size  = el->size; 
            new_patt->next  = patt_list;
            patt_list       = new_patt;
            }
        }

    /* Generate code for non-constant expressions.  If need to generate 
     * sap instruction, accumulate list of variable data (VDs)
     */
    
    use_sap     = ap->w_ap_flags & USE_SAP_F;
    offsets     = 0;
    ap_offset   = 0;
    ap_offset  += sizeof (WORD);        /* increment offset for ap length */
    
    if (ap->fp_list)
        {
        fp = ap->fp_list;
        xlt_fp = translate_fp(fp);     /* convert to translator function packet */
        

        // Eventually this will just check for an extm instrument.
        if ((xlt_fp->opcode == TM_EXTM_06) ||  // ppvi
            (xlt_fp->opcode == TM_EXTM_13) ||  // cpmu
            (xlt_fp->opcode == TM_EXTM_12) ||  // dctm 
            (xlt_fp->opcode == TM_EXTM_32) ||  // cbit 
            (xlt_fp->opcode == TM_EXTM_14))    // dighr 
            {
            trans_extm(prgf, hdrf, procf, s, xlt_fp);
            }
        else
            {

            fprintf (prgf, "\tvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv\n");
            fprintf (prgf, "\t%s device # = %d, action packet length = %d, fplist = %0x\n",
             proc_based_tm ? "Proc_based" : "Tc_based", ap->device, ap->length, int(ap->fp_list));

 
            for (fp_tmp = xlt_fp; fp_tmp; fp_tmp = fp_tmp->next)
                {
                fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_tmp->opcode));
                for (xel_tmp = fp_tmp->elist; xel_tmp; xel_tmp = xel_tmp->next)
                    fprintf (prgf, "\t\t\t Arg = %s\n", xel_tmp->expr_str);
                }
            fprintf (prgf, "\t^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\n");
            }
        }
        
    return; 
    } 




void  xlt_gets ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    E_TERM  *index_expr;
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string;
    BOOL    is_struct;
    SYMBOL  *sym;
    LVAL    *lval;
    char    *expr_str = 0, *lval_str = 0, *e_idx = 0;

    expr_str = xlt_tree (s->typ.gets_val.gets_expr);   

    lval        = &s->typ.gets_val.l_value;
    sym         = lval->sym;
    index_expr  = lval->offset; 
    is_array    = (lval->typ.dim != NULL);
    is_list     = is_list_type(sym->typ.base_typ);
    is_set      = is_set_type(sym->typ.base_typ);
    is_string   = is_string_type(sym->typ.base_typ);
    is_struct   = is_struct_type(sym->typ.base_typ);

    /* offset for array index */ 
    if (index_expr)
        e_idx = translate_index(index_expr, sym->typ);

    if (is_struct)
        lval_str = translate_struct(lval);
            
    else if (is_array)
        lval_str = translate_array(lval);

    else if (is_string)
        lval_str = translate_string(lval);
            
    else if (is_list)
        lval_str = translate_list(lval);

    else if (is_set)
        lval_str = translate_set(lval);
            
    else  // Simple type
        {
        lval_str = (char*)calloc(1024, 1);

        if ((sym->sym_class == SC_CONST) && (sym->name == 0))
            {
            sprintf(lval_str, "unnamed constant");
            }
        else
            strcpy (lval_str, sym->name);
        }
            
    if (e_idx)
        {
        strcat (lval_str, e_idx);
        free (e_idx);
        e_idx = NULL;
        }

    if (lval_str && expr_str)
        {
        fprintf (prgf, "%s%s = %s;\n", tm_indent_string, lval_str, expr_str);

        free (expr_str);
        free (lval_str);
        }
    }


void  xlt_for ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    SYMBOL *sym;
    E_TERM *expr;
    char   *eptr = 0;
    BOOL    loop_up = TRUE;
    
    fprintf (prgf, "%sfor (", tm_indent_string);
    sym = s->typ.for_val.for_l_value;
    fprintf (prgf, "%s", sym->name);
    loop_up = (s->typ.for_val.loop_type == LOOP_UP);
    
    expr = s->typ.for_val.init_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, " = %s;", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }

    expr = s->typ.for_val.term_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, "%s %s %s;",sym->name, loop_up ? "<=": ">=", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }

    expr = s->typ.for_val.step_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, "%s %s %s)",sym->name, loop_up ? "+=": "-=", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }
    


    fprintf (prgf, "\n%s{\n", tm_indent_string);
        
    }


void  xlt_end_for ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "%s}\n", tm_indent_string);
    }


void  xlt_if ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    E_TERM *expr;
    char   *eptr = 0;
    
    fprintf (prgf, "%sif (", tm_indent_string);
    
    expr = s->typ.if_val.if_expr;
    if (expr != 0)
        {
        eptr = xlt_tree (expr);
        if (eptr)
            {
            fprintf (prgf, "%s)", eptr);
            free (eptr);
            eptr = 0;
            }
        }
    else
        {
        xlt_error = 1;
        fprintf (prgf, " = ERROR;");
        }

    fprintf (prgf, "\n%s{\n", tm_indent_string);
        
    }


void  xlt_put_opcode( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "Translate put_opcode\n%s\n", s->txt);
    }


void  xlt_use_hardware( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    // Doesn't need to do anything.
    //    fprintf (prgf, "Translate use hardware\n%s\n", s->txt);
    }

void  xlt_use_module( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    {
    fprintf (prgf, "Translate use_module\n%s\n", s->txt);
    }



/*-h-   VOID xlt_stmt( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
 * 
 *     FILE *prgf  - File ptr for program code output.
 *     FILE *hdrf  - File ptr for header output.
 *     FILE *procf - File ptr for procedure list output.
 *                           
 *     STMT *s     - ptr to current statement
 *
 *     This routine converts a cadence statement into Unison code and writes
 *     the result to the appropriate file.
 */ 
 
VOID  xlt_stmt( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s)
    { 
    STMT    *next_s; 
    LWORD   loffset;
    TEXT    msg[80];
    char   *result_str;
                  
    if (!s)
        return;
                                            
    if (debug_xlt && (s->txt != 0))
        debug_pf ("... Translating: %s\n", s->txt);

    // Copy the indent string to the global
    if (s->txt)
        {
        strcpy (tm_indent_string, s->txt);
        for (indent_size = 0; isspace (s->txt[indent_size]); )
            indent_size++;
        tm_indent_string[indent_size] = 0;
        }

    if (s->s_type == K_ELSEIF)
        xlt_elseif (prgf, hdrf, procf, s);

    else if (s->s_type == K_ELSE)                                 
        xlt_else (prgf, hdrf, procf, s);

    else if (s->s_type == K_END_IF)
        xlt_end_if (prgf, hdrf, procf, s);

    else
        {
        if ((s->status && s->status != BLTIN_CONFLICT) || (s->flags & STMT_BP))
            {
            fprintf (prgf, "//Error - %s\n", s->txt);
            return;
            }
         else 
            {
            switch (s->s_type)
                {
                case AP_READ:
                    xlt_ap_read (prgf, hdrf, procf, s);
                    break;
                case AP_WRITE:
                    xlt_ap_write (prgf, hdrf, procf, s);
                    break;
                case O_GETS:
                    xlt_gets (prgf, hdrf, procf, s);
                    break;
                case K_FOR:               
                    xlt_for (prgf, hdrf, procf, s);
                    break;
                case K_END_FOR:
                    xlt_end_for (prgf, hdrf, procf, s);
                    break;
                case K_IF:                                 
                    xlt_if (prgf, hdrf, procf, s);
                    break;
                case K_WHILE:
                    xlt_while (prgf, hdrf, procf, s);
                    break;
                case K_END_WHILE:
                    xlt_end_while (prgf, hdrf, procf, s);
                    break; 
                case K_BREAK:
                    xlt_break (prgf, hdrf, procf, s);
                    break;
                case K_NEXT:
                    xlt_next (prgf, hdrf, procf, s);
                    break;
                case K_FUNCTION:
                case K_PROCEDURE:
                    xlt_user_proc_def (prgf, hdrf, procf, s);
                    break; 
                case K_BODY:
                    xlt_user_proc_body (prgf, hdrf, procf, s);
                    break;
                case K_TEST: 
                case K_END_TEST:
                case PROC_CALL:
                    xlt_bif_proc (prgf, hdrf, procf, s);
                    break;   
                case USER_QUEUE_CALL:
                    xlt_user_queue_proc_call (prgf, hdrf, procf, s);
                    break;  
                case USER_PROC_CALL:
                case SERVICE_PROC_CALL:
                    result_str = xlt_user_or_service_proc_call (s);
                    if (result_str)
                        {
                        fprintf (prgf, "%s%s;\n", tm_indent_string, result_str);
                        free (result_str);
                        }
                    break;  
                case K_END_BODY:
                    xlt_user_proc_end (prgf, hdrf, procf, s);
                    break;  
                case K_RETURN:
                    xlt_user_return (prgf, hdrf, procf, s);
                    break; 
                case K_CONST:
                case K_IN:
                case K_IN_OUT:
                case K_OUT:
                case K_GLOBAL:
                case K_LOCAL:
                case K_STATIC:
                case K_MODE:

/* Declarations within storage class blocks */

                case VARIABLE_DECLARATION:
                    xlt_decl (prgf, hdrf, procf, s);
                    break;

                case END_ARGS:
                    xlt_end_args (prgf, hdrf, procf, s);
                    break;


                case L_EOF:   /* end of a main program sequence */
                    xlt_trap (prgf, hdrf, procf, s); 
                    return ;

/* Statements that generate no code */

                case TMETHOD_PHASE_DEF:
                case BEGIN_PRIVATE:
                case K_END_PRIVATE:
                case BEGIN_LOCAL:
                case K_END_LOCAL:
                case BEGIN_STATIC:
                case K_END_STATIC:
                case BEGIN_GLOBAL:
                case K_END_GLOBAL:
                case BEGIN_CONST:
                case K_END_CONST:
                case BEGIN_MODE:
                case K_END_MODE:
                case X_PROC:
                case X_END_PROC:
                case K_MACRO_BEGIN:
                case K_MACRO_END:
                case K_MAIN:
                case CAD_MOD_DECL:
                case DISPLAY_DIRECTIVE:
                case BEGIN_TMETHOD_ARGS:
                case BEGIN_CLASS:
                case END_CLASS:
                case BEGIN_ENUM:
                case ENUM_ENTRY:
                case K_END_ENUM:
                case BEGIN_STRUCT:
                case END_STRUCT:
                case CONST_STRUCT_FIELD:
                    break; 

                case TMETHOD_MOD_DECL:
                    xlt_test_method_decl(prgf, hdrf, procf, s);
                    break;

                case L_EOL:
                    xlt_eol(prgf, hdrf, procf, s);
                    break;

                case GENERATE_TRAP:
                    xlt_trap (prgf, hdrf, procf, s);
                    break;

                case USE_HDWR:
                    xlt_use_hardware (prgf, hdrf, procf, s);
                    break;

                case USE_MODULE:
                    xlt_use_module (prgf, hdrf, procf, s);
                    break;

                case MTP_CALL:
                    xlt_put_opcode(prgf, hdrf, procf, s);
                    break;

                default:
                    sprintf (msg, "unknown stmt type: %d (xlt_stmt)\n", 
                             s->s_type);  
                    g_panic (msg);
                    break;
                }    
            }

        // Assume the driver translators handle all continuations
        if ((s->cont) && (s->s_type != AP_WRITE) && (!debug_xlt))
            xlt_stmt (prgf, hdrf, procf, s->cont); 
        }

    return;    
    }



    
/*-h-   VOID write_utl (char *program_name, LWORD flags, char *alt_save_path) 
 * 
 *      char  *program_name    - Name of translation file, cadencename_tp default
 *      LWORD  flags           - argument flags to translator.
 *             XLT_CADENCE_AS_COMMENT  0x00000001
 *      char  *alt_save_path   - Alternate save path .eva path default
 * 
 *      Writes out the unison source code for a cadence program.
 */ 
 
VOID write_utl (char *program_name, LWORD flags, char *alt_save_path) 
    { 
    MOD_BUFF        *mbuff;
    PGM_BLOCK        pblk; 
    PGMHDR          *phdr;
    FILE            *prgf, *hdrf, *procf;
    EDBUFF          *buff;
    LWORD            psize;
    LWORD            pcnt;
    BUFF_INFO       *buff_info;
    CLSTAB_ENTRY    *clstab;
    LWORD            clstab_size;
    LWORD            max_mod_id;
    LWORD            dlog_size;                  
    STS              sts;
    char             prog_name[MAXPATHLEN];
    char             temp_name[MAXPATHLEN];
    char             hdr_name[MAXPATHLEN];
    char             proc_name[MAXPATHLEN];
    TEXT            *mname, *dot_ptr, *slash_ptr;
    STMT                    *s, *sl;
    INT              lnum;
    BOOL             comment;
    FILENAME         fname;

    tmp_var_index = 0;   // Reinitialize for new run
    
    comment = (flags & XLT_CADENCE_AS_COMMENT);
    
    if ((program_name == 0) || (program_name[0] == 0))
        {
        prog_info->program_name().leaf (prog_name);
        remove_extension (prog_name, ".tp");
        }
    strcat (prog_name, ".cpp");
    
    printm ("Unison Translator\n\n");

    for (mbuff = mod_buffs.iterate(); mbuff; mbuff = mod_buffs.next())
        {
/*         if (!mbuff->path || (strlen(mbuff->path) == 0)) */
/*             return; */

        if (mbuff->flags & MOD_INTERNAL)
            {
            printm ("Module is internal\n");
            continue;
            }

        strcpy( prog_name, mbuff->path);

        // Check for and use alt save path if defined.
        if ((alt_save_path != 0) && (alt_save_path[0] != 0))
            {
            strcpy (temp_name, alt_save_path);
            slash_ptr = strrchr(prog_name, '/');
            strcat (temp_name, slash_ptr);
            strcpy (prog_name, temp_name);
            }

        
        // Convert to _ext.cpp
        dot_ptr = strrchr(prog_name, '.');

        // Check for a test module and save the module name.
        if (dot_ptr && !(strcmp (dot_ptr, ".tmod")))
            {
            *dot_ptr = 0;     // delete the .tmod
            slash_ptr = strrchr(prog_name, '/');

            strcpy (tm_method_name, ++slash_ptr);
            }
        else if (dot_ptr)     // Otherwise just change '.' to '_'
            *dot_ptr = '_';

        strcpy (hdr_name, prog_name);
        strcpy (proc_name, prog_name);
        strcat(hdr_name, ".h");
        strcat(prog_name, ".cpp");
        strcat(proc_name, ".proc");
        
        // Open program and header files
        fname = prog_name;
        if (fname.exists() && fname.is_reg() && ((flags & XLT_REPLACE_FILES)== 0))
            led_error (XLT_OUTPUT_FILE_EXISTS, prog_name );
            
        else if ( !(prgf = ltx_fopen (prog_name, "w", sts)) ) 
            led_error (CANT_OPEN_OUTPUT, prog_name );
        else
            printm ("Opened %s as program file\n", prog_name);

        fname = hdr_name;
        if (fname.exists() && fname.is_reg() && ((flags & XLT_REPLACE_FILES)== 0))
            led_error (XLT_OUTPUT_FILE_EXISTS, hdr_name );
            
        else if ( !(hdrf = ltx_fopen (hdr_name, "w", sts)) ) 
            led_error (CANT_OPEN_OUTPUT, hdr_name ); 
        else
            printm ("Opened %s as header file\n", hdr_name);

        fname = proc_name;
        if (fname.exists() && fname.is_reg() && ((flags & XLT_REPLACE_FILES)== 0))
            led_error (XLT_OUTPUT_FILE_EXISTS, proc_name );
            
        else if ( !(procf = ltx_fopen (proc_name, "w", sts)) ) 
            led_error (CANT_OPEN_OUTPUT, proc_name ); 
        else
            printm ("Opened %s as procedure list file\n", proc_name);

        write_hdr_info (prgf, hdrf, procf, prog_name, hdr_name, proc_name);

        for (buff = mbuff->ed_buffs; buff; buff = buff->next)
            {
            // Find missing function returns and unreachable code and print warnings
            PROC_INFO *pinfo = buff->binfo->top_s->typ.pinfo;
            set_proc_symtab(pinfo);
            if (pinfo->decl)  // Is a function or procedure
                {
                fprintf (procf, "Proc: %s \n",buff->binfo->top_s->next->txt );
                printm ("Proc: %s \n",buff->binfo->top_s->next->txt );
                }
            
            // Print other warnings
            for (s = buff->binfo->top_s->next, lnum = 1; s->next; s = s->next, ++lnum) 
                {
                if (comment)
                    {
                    printm ("//%4d: ", lnum);
                    if (stmt_status(s) != OK && s->status <= MAX_WARN)
                        {
                        printm ("Error:");
                        }
                    printm ("%s\n", s->txt);
                    if (strlen(s->txt))
                        fprintf (prgf, "\n//[%d] %s\n", lnum,s->txt);
                    }

                // Translate this line
                xlt_stmt(prgf, hdrf, procf, s);
                if (xlt_error)
                    {
                    fprintf (prgf, "//---ERROR ----- Original Cadence line ----------\n//%s\n", s->txt);
                    fprintf (prgf, "//-----------------------------------------------\n\n");
                    }
                xlt_error = 0;
                }
            }
        rewind(prgf);
        rewind(hdrf);
        rewind(procf);
        fclose (prgf);
        fclose (hdrf);
        fclose (procf);
        led_print ("Created program file %s\n", prog_name);
        }
    } 


VOID write_hdr_info (FILE *prgf, FILE *hdrf, FILE *procf, char *prog_name, char *hdr_name, char *proc_name)
    {
    Calendar cal;
    COUNT year, month, day;

    cal.set();
    cal.get_date(&year, &month, &day);
    fprintf (hdrf, "// ************************************************************\n");
    fprintf (hdrf, "// Program     : %s\n", hdr_name);
    fprintf (hdrf, "// Description : Translated from Cadence\n");
    fprintf (hdrf, "// History     :\n");
    fprintf (hdrf, "//\t%02d-%02d-%4d\t Initial translation\n", month, day, year);
    fprintf (hdrf, "//\n");
    fprintf (hdrf, "// ************************************************************\n");
    fprintf (hdrf, "#include <UnisonBIFS.h>\n");
    fprintf (hdrf, "\n");

       
    fprintf (prgf, "// ************************************************************\n");
    fprintf (prgf, "// Module      : %s\n", prog_name);
    fprintf (prgf, "// Description : Translated from Cadence\n");
    fprintf (prgf, "// History     :\n");
    fprintf (prgf, "//\t%02d-%02d-%4d\t Initial translation\n", month, day, year);
    fprintf (prgf, "//\n");
    fprintf (prgf, "// ************************************************************\n");
    fprintf (prgf, "#include \"%s\"\n", hdr_name);
    fprintf (prgf, "\n");
    }
