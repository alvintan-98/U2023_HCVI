// services.cxx
// Copyright 2004, LTX Corporation, Westwood, MA.
//
// Handles object services.
// 
// Original author:  Bob Gray, 01/07/2004

#include <stdio.h>
#include <string.h>
#include <setjmp.h>

#include "include/ltx_std.hxx"
#include "include/ltx2.h"
#include "include/ltx2_debug.h" 
#include "include/ltx2_error.h" 
#include "include/cedsubs.h"
#include "include/decs.h"
#include "include/edsubs.h"
#include "include/errout.hxx"
#include "include/expr.h"
#include "include/gen.h"
#include "include/globals.h"
#include "include/statement.h" 
#include "include/strlib.h" 
#include "include/subs.h" 
#include "include/symbol_defs.h" 
#include "mtplib/evx_utils.hxx" 

extern jmp_buf parse_jmp;
extern HASHTAB service_hash;
extern SYMBOL *install (HASHTAB *tab, const char *s, COUNT n);

static TEXT cur_service_name[MAX_TC_NAME_LEN+1];
static TEXT cur_object_type_name[MAX_TC_NAME_LEN+1];

typedef struct {
    ev_type object_type;
    LWORD   service_no;
    const char    *service_prototype;
} SERVICE_DESCR; 


EXPORT SERVICE_DESCR service_tab[] = { 
    { EV_ETEST, 1, "num_blocks(): integer" },
    //{ EV_ETEST, 2, "!etest(in integer: i)" },
    //{ EV_ETEST, 3, "!etest(in integer: i, in integer: j = 5)" },
    //{ EV_RUNTIME, 1, "num_blocks(in integer: i)" },
    { EV_RUNTIME, 1, "num_blocks(in integer: i, in integer: j = 5): integer" },
    { EV_RUNTIME, 2, "num_blocks(in float: f, in integer: j = 5): integer" },
    { EV_ETEST, 4, "num_blocks(in integer: i, in integer: j = 5)" },
    { EV_AXIS, 10, "cur_axis(in integer: i, in string[5]: s = \"jenna\", in_out integer: i = 5)" },
    //{ EV_ETEST, 5, "num_blocks(in_out integer: i)" },
    //{ EV_ETEST, 6, "num_blocks(in integer: i = 5)" },
    //{ EV_ETEST, 7, "num_blocks(): integer" },
    { EV_ETEST, 8, "num_blocks(in integer: i[5,8], in_out float: f=3.14159, in_out integer: i = 5)" },
    { EV_ETEST, 9, "num_blocks(in integer: i, in_out axis object: a): integer" },
    //{ EV_ETEST, 10, "num_blocsk(in integer: i, in_out axis object: a)" },
    //{ EV_AXIS,  1, "vp_gather4(in integer: i, in_out axis object: a): integer[4,?]" },
    //{ EV_AXIS,  2, "awghs_ptc(in integer: i, in_out axis object: a)" },
    //{ EV_AXIS,  3, "test_name(in integer: i, in_out axis object: a)" },
    //{ EV_RUNTIME, 1, "cur_axis(in integer: i, in string[5]: s = \"jenna\", in_out integer: i = 5)" },
};
#define N_SERVICE_DESCR (sizeof (service_tab) / sizeof (SERVICE_DESCR))


PRIVATE ARG_LIST *add_object_default_args(SYMBOL *obj_sym, SYMBOL *service_sym, ARG_LIST *user_args);
PRIVATE SYMBOL   *get_first_service_sym(ev_type object_type, TEXT *service_name);
PRIVATE SYMBOL   *get_service_sym(SYMBOL *first_service_sym, ARG_LIST *user_args);
PRIVATE SYMBOL   *get_service_info(SYMBOL *obj_sym, TEXT *service_name, ARG_LIST **args);
PRIVATE ARG_LIST *parse_user_service_args();

void d_print_service_info(SERVICE_INFO *service_info);  // Move to debug.cxx??


/*-h-   VOID build_service_table()
 * 
 *      Builds service table as the hash table "service_hash".  Called by 
 *      init_sym() in "symbol.cxx", which initializes system symbol tables.
 */ 
 
void build_service_table()
{
    INT           argno, n_default_args;
    INT           i, len;
    TDEF          typ;   
    LCOUNT        bsize; 
    SYM_LIST      *sym_list, *last_sym_list;
    DIM_LIST      *dim;  
    TEXT          *env_type_modifier;
    SETJMP_SAFE_TYPE(SERVICE_DESCR*) sd = service_tab;
    SERVICE_INFO  service_info; 
    SYMBOL        *sym;
    LEX_VAL       t;
    TEXT          full_name[MAX_C_STR_LEN];

    // Variables needed for calls to parse_typ() and parse_init()
    DECL_VAL  *decl       = (DECL_VAL *) malloc(sizeof(DECL_VAL));
    DECL_LIST *id_decl    = (DECL_LIST *) malloc(sizeof(DECL_LIST));
    STMT      *dummy_stmt = new_stmt();
    SYMBOL    *dummy_type_sym = NULL;
    
    memset(decl, 0, sizeof(DECL_VAL));
    memset(id_decl, 0, sizeof(DECL_LIST));

    // Set jump back to here for handling parse errors
    if (setjmp(parse_jmp))
        {       
        printf("INTERNAL ERROR IN SERVICE TABLE: %s\n", error_text);
        for (i = 1; i < error_pos; ++i)
            printf("-");
        printf("v\n");
        printf("%s\n\n", sd->service_prototype);
        printf("Exiting . . .\n");
        exit(1);
        }
    
    // Loop thru service descriptors.  For each descriptor, add a symbol 
    // containing descriptor's info to service_hash table.
    for (i = 0, sd = service_tab; i < N_SERVICE_DESCR; i++, sd++)
        { 
        set_line(sd->service_prototype);
        t = get_tok();
        if (t == O_EXCL_POINT)  // Internal symbol for cconstructors start with '!'
            {
            get_tok();
            //full_name_len = strlen(curval.vals.id) + 2;  // "+ 2" handles '!' and char representing object_type
            sprintf(full_name, "%c!%s", (char) sd->object_type, curval.vals.id);
            }
        else
            {
            //full_name_len = strlen(curval.vals.id) + 1;  // "+ 1" handles char representing object_type   
            sprintf(full_name, "%c%s", (char) sd->object_type, curval.vals.id);
            }
        need(O_LPAREN);
    
        argno = 0;
        n_default_args = 0;
        last_sym_list = NULL;
    
        // service_info is used to gather info about service.  Only its
        // args field should be set to NULL.
        service_info.args = NULL;
    
        // Loop thru descriptor's service args, gathering info about args
        for (;;)
            {
            t = get_tok();
    
            // If t == O_RPAREN, we're done parsing service args
            if (t == O_RPAREN)
                {
                t = get_tok();
                if (t != O_COLON)  // Service is a procedure -- done parsing
                    {
                    service_info.return_typ = no_typ;
                    break;
                    }
    
                // Otherwise, service is a function -- parse return value 
                memset(&typ, 0, sizeof(typ));
                env_type_modifier = NULL;
                parse_typ(&typ, dummy_stmt, &env_type_modifier, &bsize, NO, 
                          &dummy_type_sym);
                typ.dim = parse_dims(typ, bsize);
                service_info.return_typ = typ;
                break;
                }
    
            // Parse next service arg
            argno++;           
            if (argno > 1) 
                {
                if (t == O_COMMA)
                    t = get_tok();
                else
                    p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), "','");
                }
    
            if (t != K_IN && t != K_IN_OUT) 
                p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), "'in' or 'in_out'");
    
            memset(&typ, 0, sizeof(typ));
            env_type_modifier = NULL;
            parse_typ(&typ, dummy_stmt, &env_type_modifier, &bsize, NO, 
                      &dummy_type_sym);
    
            need(O_COLON);
            need(L_IDENT);                        
    
            sym_list = (SYM_LIST *) calloc(1, sizeof(SYM_LIST));   
            sym = sym_list->sym = new SYMBOL; 
            len = strlen(curval.vals.id);
            sym->name = (TEXT *) calloc(1, len + 1);  // extra byte for '\0'
            strcpy(sym->name, curval.vals.id);
            sym->nsize = len;
            sym->typ = typ;
            sym->sym_class = (t == K_IN ? SC_PARM : SC_REFPARM);
    
            // Get array dimensions (if any)
            dim = sym->typ.dim = parse_dims(typ, bsize);
            if (dim)                                          
                sym->size = dim->hi * dim->size;
    
            // Parse initializer (if any)
            id_decl->typ = typ;
            decl->bsize = bsize;
            decl->s_class = t;
            parse_init(PARSE_SERVICE_ARG, decl, id_decl);
            if (id_decl->init)
                {
                n_default_args++;
                if (id_decl->init_typ & ST_INT)
                    sym->con_typ = L_ICON;
                else if (id_decl->init_typ & ST_REAL)
                    sym->con_typ = L_FCON;
                else if (id_decl->init_typ & ST_STRING)
                    sym->con_typ = L_SCON;
                sym->value = id_decl->init_val;
                }
            else if (n_default_args > 0)
                {
                p_error_pos(GENERIC, curval.pos, 
                            "Previous arg had default -- all args after previous arg must have defaults");
                }

            if (argno == 1)
                service_info.args = sym_list;
            else
                last_sym_list->next = sym_list;
    
            last_sym_list = sym_list;
            }
    
        // Install symbol in service_hash table
        sym = install(&service_hash, full_name, strlen(full_name));
        sym->sym_class = SC_SERVICE;
        sym->typ.object_type = sd->object_type;
        sym->flags = ST_DEFINED | ST_BLTINTAB; 
        sym->service_info = (SERVICE_INFO *) calloc(1, sizeof(SERVICE_INFO));   
        sym->service_info->call_no = (sd->object_type << 16) | sd->service_no;
        sym->service_info->n_args = argno;
        sym->service_info->n_default_args = n_default_args;
        sym->service_info->args = service_info.args;
        sym->service_info->return_typ = service_info.return_typ;
        sym->service_info->service_prototype = const_cast<char *>( sd->service_prototype);
    
/*
printf("\n------------------------------------------------\n");
printf("service_info for \"%s\":\n", sd->service_prototype);
d_print_service_info(sym->service_info);
*/
        }
    
    free(decl);
    free(id_decl);
    free(dummy_stmt);
    
//dump_hashtab("service_hash", service_hash, HSIZE);
}
    

/*-h-   VOID d_print_service_args (decl, indent) 
 * 
 *      DECL_LIST *id_decl     - declaration info 
 *      INT       indent       - number of spaces to indent
 *
 *      Prints out service args.
 */ 
 
VOID d_print_service_args (SYM_LIST *sl, INT indent)
    { 
    for (int argno = 1; sl; sl = sl->next, argno++)
        {
        SYMBOL *sym = sl->sym;

        tab(indent > 4 ? indent - 4 : indent);
        debug_pf("arg #%d\n", argno);

        //tab(indent);
        //debug_pf("ident = '%s'\n", sym->name);

        tab(indent);
        debug_pf("class = %s\n", d_find_sym_class(sym->sym_class));

        tab(indent);
        debug_pf("typ:\n");
        d_print_typ(sym->typ, indent + 4);
        if (sym->con_typ) 
            {
            BASE_TYP base_typ = sym->typ.base_typ;
            tab(indent);
            debug_pf("init_typ: %x (%s)\n", base_typ, d_find_type(base_typ));
            tab(indent);
            if (base_typ & ST_INT)
                debug_pf("init_val = %d\n", sym->value.vals.val);
            else if (base_typ & ST_REAL)
                debug_pf("init_val = %g\n", sym->value.vals.dn);
            else if (base_typ & ST_STRING)
                {
                debug_pf("init_val = \"%s\" (len=%d)\n", sym->value.vals.str.sptr,
                         sym->value.vals.str.slen);
                }
            else
                debug_pf("init_val: ERROR: BAD init_typ = %x!!\n", base_typ);
            }

        //tab(indent);
        //debug_pf("symbol = ");
        //d_print_symbol(sym, indent + 4); 
        }
    }


    
// BOBG: Move to debug.cxx ??
void d_print_service_info(SERVICE_INFO *service_info)
{
    if (!service_info)
        {
        printf("    service_info == NULL\n");
        return;
        }
    
    printf("    call_no=%lx\n", service_info->call_no);
    printf("    n_args=%d\n", service_info->n_args);
    printf("    n_default_args=%d\n", service_info->n_default_args);
    d_print_service_args(service_info->args, 8);
    if (service_info->return_typ.base_typ)
        {
        printf("    function return_type:\n");
        d_print_typ(service_info->return_typ, 8);
        }
    else
        printf("    procedure (no return type)\n");
    printf("    service_prototype= '%s'\n", service_info->service_prototype);
}
    
// BOBG: temp
static const char *d_find_types1 (TDEF *typ)
{ 
    PRIVATE TEXT    str[256]; 
    BASE_TYP        types[20];
    COUNT           num; 
    COUNT           i;
    DIM_LIST        *dim, *first_dim;
     
    *str = '\0';
    
    first_dim = typ->dim;
    if (is_array_of_type(typ->base_typ) && first_dim)
        {
        strcpy (str, "array of ");
        first_dim = first_dim->next;
        } 
    
    if (is_multisite_type(typ->base_typ) && first_dim)
        first_dim = first_dim->next;
    
    if (first_dim)  
        { 
        strcpy (str, "array [");
        if (first_dim->hi == ANY_DIM) 
            strcat (str, "*..."); 
        else if (first_dim->hi == ANY_HI) 
            strcat (str, "*");
        else if (first_dim->hi == CONF_ONLY) 
            strcat (str, "?");
        else
            sprintf (&str[strlen(str)], "%d", (int)first_dim->hi); 
        for (dim = first_dim->next; dim; dim = dim->next) 
            { 
            if (dim->hi)
                sprintf (&str[strlen(str)], ",%d", (int)dim->hi); 
            else 
                strcat (str, ",*");
            } 
        strcat (str, "] of ");                        
        } 
    
    if (is_multisite_type(typ->base_typ))
        strcat (str, "multisite ");
    
    num = 0; 
    if (ST_BOOLEAN & typ->base_typ)    types[num++] = ST_BOOLEAN; 
    if (ST_INTEGER & typ->base_typ)    types[num++] = ST_INTEGER; 
    if (ST_SHORT  & typ->base_typ)     types[num++] = ST_SHORT; 
    if (ST_WORD & typ->base_typ)       types[num++] = ST_WORD; 
    if (ST_LWORD & typ->base_typ)      types[num++] = ST_LWORD; 
    if (ST_FLOAT & typ->base_typ)      types[num++] = ST_FLOAT; 
    if (ST_DOUBLE & typ->base_typ)     types[num++] = ST_DOUBLE;
    if (ST_STRING & typ->base_typ)     types[num++] = ST_STRING; 
    if (ST_SET & typ->base_typ)        types[num++] = ST_SET; 
    if (ST_LIST & typ->base_typ)       types[num++] = ST_LIST;
    if (ST_GROUP & typ->base_typ)      types[num++] = ST_GROUP;
    if (ST_VP_ACC & typ->base_typ)     types[num++] = ST_VP_ACC;
    if (ST_TMID & typ->base_typ)       types[num++] = ST_TMID; 
    if (ST_PIN & typ->base_typ)        types[num++] = ST_PIN;
    if (ST_PIN_LIST & typ->base_typ)   types[num++] = ST_PIN_LIST;
    if (ST_PIN_GROUP & typ->base_typ)  types[num++] = ST_PIN_GROUP;
     
    // Handle objects and structs
    if (num == 0)
        {
        if (is_object_type(typ->base_typ))
            {
            if (typ->object_type == EV_NOTHING)  // Object type not known at compile time
                strcat (str, "object");
            else
                {
                strcat (str, object_type_to_string(typ->object_type));
                strcat (str, " object");
                }
            return (str);
            }
        else if (is_struct_type(typ->base_typ) && typ->gsym)
            {
            strcat (str, typ->gsym->get_sym()->name);
            return (str);
            }
        else
            return ( "No Type");
        }
    
    // Handle other data types
    for (i = 0; i < num - 1; i++) 
        { 
        if (i > 0) 
            strcat (str, ", "); 
        strcat (str, d_find_simple_type(types[i]));    
        } 
    if (num > 1) 
        strcat (str, " or "); 
    strcat (str, d_find_simple_type(types[num-1]));
    
    return (str); 
}
    
    
VOID d_print_typ_ptr(TDEF *typ)
{
    //tab(indent);
    debug_pf("type: %x (%s)\n", typ->base_typ, d_find_types1(typ));
    if (typ->dim)
        {
        DIM_LIST *dl;
        INT      n;
        for (dl = typ->dim, n = 1; dl; dl = dl->next, n++) 
            {
            //tab(indent + 4);
            debug_pf("dim %2d: hi = %d, size = %d\n", n, dl->hi, dl->size);
            }
        }
}
    

/*-h-  E_TERM *parse_service_func(TEXT *service_name, SYMBOL *sym, COUNT pos)
 * 
 *     TEXT    *service_name - name of service
 *     SYMBOL  *sym          - symbol of object whose service is being called
 *     COUNT   *pos          - position of function name on the line
 * 
 *     Parses a service function call.
 *     Will be positioned after "<object>.<service_name>".
 */ 

E_TERM *parse_service_func(TEXT *service_name, SYMBOL *sym, COUNT pos)
{
    SYMBOL   *service_sym;
    E_TERM   *term;
    ARG_LIST *args;

    service_sym = get_service_info(sym, service_name, &args);

    term = tree(SERVICE_FUNC_CALL, pos, NULL, NULL);
    term->value.vals.func = (PROC *) calloc(1, sizeof(PROC));        
    term->value.vals.func->args = args;
    term->value.vals.func->proc_def = service_sym;
    term->value.vals.func->proc_no = service_sym->service_info->call_no;
    term->typ = term->value.vals.func->typ = service_sym->service_info->return_typ;

    return term;
}
    
    
/*-h-  VOID parse_service_proc(TEXT *service_name, SYMBOL *sym, STMT *s)
 * 
 *     TEXT    *service_name - name of service
 *     SYMBOL  *sym          - symbol of object whose service is being called
 *     STMT    *s            - statement to parse procedure into
 * 
 *     Parses a service procedure call.
 *     Will be positioned after "<object>.<service_name>".
 */ 

void parse_service_proc(TEXT *service_name, SYMBOL *sym, STMT *s)
{
    SYMBOL   *service_sym;
    ARG_LIST *args;

    service_sym = get_service_info(sym, service_name, &args);

    s->s_type = SERVICE_PROC_CALL;
    s->typ.proc.args = args;
    s->typ.proc.proc_def = service_sym;
    s->typ.proc.proc_no = service_sym->service_info->call_no;
    s->typ.proc.typ = service_sym->service_info->return_typ;
}


/*-h-  SYMBOL *get_service_info(SYMBOL *obj_sym, TEXT *service_name,
 *                              ARG_LIST **args)
 *
 *     SYMBOL   *obj_sym       - object symbol belonging to service call
 *     TEXT     *service_name  - name of service to look up
 *     ARG_LIST **args         - arg list belonging to service call
 *
 *   Parse service call.  Returns the service symbol associated with the
 *   call (taking into account overloading), and the args needed for
 *   the call.  The first argument in args is the object the call is
 *   being done for, next come the user arguments (if any), and finally
 *   the default arguments (if any).
 */

PRIVATE SYMBOL *get_service_info(SYMBOL *obj_sym, TEXT *service_name,
                                 ARG_LIST **args)
{
    SYMBOL   *first_sym, *service_sym;
    ARG_LIST *user_args;

    // Set cur_service_name and cur_object_type_name.  
    // If service_name starts with '!', the service is object constructor
    // and cur_service_name was already set in parse_object_constructor().

    if (service_name[0] != '!')
        strcpy(cur_service_name, service_name);
    strcpy(cur_object_type_name, object_type_to_string(obj_sym->typ.object_type));

    // Call the functions that compute service_sym and args.
    // NOTE: Since service_name points to curval.vals.id, 
    //       get_first_service_sym() must be called before 
    //       parse_user_service_args(), which changes curval.

    first_sym = get_first_service_sym(obj_sym->typ.object_type, service_name);
    user_args = parse_user_service_args();
    service_sym = get_service_sym(first_sym, user_args);

    *args = add_object_default_args(obj_sym, service_sym, user_args);
    return service_sym;
}
    

/*-h-  SYMBOL *get_first_service_sym(ev_type object_type, TEXT *service_name)
 *
 *     ev_type  object_type    - type of object
 *     TEXT     *service_name  - name of service to look up
 *
 *  Find first match in service_hash for object_type and service_name.  
 *  Because service_hash uses ordered hash buckets, other symbols with 
 *  the same object_type and service_name will follow it in the bucket.
 *  Return symbol of first match.
 */

PRIVATE SYMBOL *get_first_service_sym(ev_type object_type, TEXT *service_name)
{
    TEXT full_name[MAX_C_STR_LEN];

    sprintf(full_name, "%c%s", (char) object_type, service_name);

    // Lookup symbol that defines service.  If NULL, print error msg.
    SYMBOL *first_sym = ordered_search_tab(&service_hash, full_name);
    if (!first_sym)
        {
// BOBG: Later: Print out valid ones or implement Alan's GUI idea
        p_error(OBJECT_SERVICE_BAD_NAME, service_name, 
                object_type_to_string(object_type));
        }

    return first_sym;
}


/*-h-  ARG_LIST *parse_user_service_args(SYMBOL *sym) 
 * 
 *     SYMBOL  *sym  -  symbol of routine 
 * 
 *  Runs through the arguments for a service call building an arg list.
 *  Then matches arg list with the declared parameters for services whose
 *  name is sym->name.  If there's a match, returns the arg list.  
 *  Otherwise, issues error message.
 */

PRIVATE ARG_LIST *parse_user_service_args()
{
    ARG_LIST *farg  = NULL;
    ARG_LIST *larg  = NULL; 
    
    LEX_VAL t = get_tok();
    if (t == L_EOL)   // No args, return NULL
        return NULL;
    
    // Must have an O_LPAREN
    if (t != O_LPAREN)
        p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), "'('");
    
    // Loop and parse args of user's service call
    INT argno = 0;
    for (;;) 
        {
        t = get_tok();
        if (t == O_RPAREN)  // Done -- return arg list
            return farg;
        else
            back_tok(t);
        
        argno++;           
        if (argno > 1) 
            {
            if (t == O_COMMA)
                t = get_tok();
            else
                p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), "','");
            }
    
        ARG_LIST *arg = (ARG_LIST *) calloc(1, sizeof(ARG_LIST));
        E_TERM   *expr = get_expr(no_typ, NO_CHECK);
        if (lval_expr(expr))
            { 
            LVAL *lval = (LVAL *) calloc (1, sizeof (LVAL)); 
            expr_to_lval(expr, lval);
            arg->is_xpr = NO;
            arg->arg.lval = lval;
            }
        else
            { 
            arg->is_xpr = YES; 
            arg->arg.xpr = expr;
            } 
    
        add_list(farg, larg, arg);
        }
}


/*-h-  SYMBOL *get_service_sym(SYMBOL *first_sym, ARG_LIST *user_args)
 *
 *     SYMBOL   *first_sym - first symbol having proper object_name and service
 *     ARG_LIST *user_args - user arguments for service call.
 *
 *  This function handles overloading and default arguments of service calls.
 *  Starting at first_sym, go through symbol_hash looking for a match on
 *  user_args.  If a match is found, keep going to make sure there isn't a
 *  second match -- this should never happen since the C++ compiler should
 *  discover any ambiguities in service calls when enVision is compiled.
 *  Return symbol of service call if a match is found.  Otherwise, 
 *  return NULL.
 *  
 *  NOTE: Because service_hash uses ordered hash buckets, other symbols 
 *        with the same object_type and service_name will follow it in 
 *        the bucket.
 */

PRIVATE SYMBOL *get_service_sym(SYMBOL *first_sym, ARG_LIST *user_args)
{
#define MAX_BIG_BUF 4098

    TEXT big_buf[MAX_BIG_BUF];
    INT  err;
    
    COUNT pos = curval.pos;
    
    // Loop thru service symbols having same name as first_sym.
    // Need to match on argument lists.
    SYMBOL *match_sym = NULL;
    SYMBOL *sym;
    
    for (sym = first_sym; 
         sym && strcmp(first_sym->name, sym->name) == 0;
         sym = sym->next())
        {
/*
printf("\n--------------------------------------- SERVICE LOOP\n");
d_print_service_info(sym->service_info);
*/
        SERVICE_INFO *service_info = sym->service_info;
        INT first_default_argno = service_info->n_args - service_info->n_default_args + 1;
        SYM_LIST *service_args = service_info->args;
        ARG_LIST *user_arg = user_args;
        BOOL service_err = NO;
        
        // Loop thru service args -- do they agree with call args?
        for (INT argno = 1; argno <= service_info->n_args; argno++)  // Arg loop
            {
            SYMBOL *service_arg = service_args->sym;
/*
printf("\n--------------------------------------- ARG LOOP\n");
printf("   argno=%d, default_arg=%d\n",argno, argno >= first_default_argno);
*/
            TDEF *user_typ;
            TDEF *service_typ = &service_arg->typ;
            if (user_arg)
                {
//printf("  ========> use call arg (is_xpr=%d)\n", user_arg->is_xpr);
                if (user_arg->is_xpr)
                    {
                    if (service_arg->sym_class != SC_PARM)  // in arg
                        {
                        service_err = YES;
                        break;
                        }
                    user_typ = &user_arg->arg.xpr->typ;
                    if (!(service_typ->base_typ & user_typ->base_typ))  // Not compatible?
                        service_err = YES;
                    }
                else
                    {
                    user_typ = &user_arg->arg.lval->typ;
                    if (service_typ->base_typ != user_typ->base_typ)  // Not equal?
                        service_err = YES;
                    }
    
                if ((service_typ->dim && !user_typ->dim) ||     // Check dim info
                    (!service_typ->dim && user_typ->dim))
                    service_err = YES;
                else if (service_typ->dim)
                    service_err = check_dims(service_typ, user_typ, NO_ERROR_PRINT);
                }
            else if (argno >= first_default_argno)  // No user_arg, use default
                {
//printf("  ========> use default arg\n");
                }
            else
                {
//printf("  ========> ERROR\n");
                service_err = YES;
                }
    
            if (user_arg)
                user_arg = user_arg->next;
            service_args = service_args->next;
            }
    
        // No errors and used all user args?  Then have a match.
        if (!service_err && !user_arg)
            {
            if (match_sym)   // Already have a match
                {
                if (first_sym->name[1] == '!')
                    {
                    err = OBJECT_CONSTRUCTOR_AMBIGUITY;
                    led_error_print(NO, ERR_ERROR, 
                                    "\nERROR: On line \"%s\"\n%s %s call ambiguity, possible calls include:\n   %s%s\n   %s%s\n\n",
                                    cur_stmt->txt, cur_object_type_name, cur_service_name,
                                    cur_service_name,
                                    strchr(match_sym->service_info->service_prototype, '('),
                                    cur_service_name,
                                    strchr(sym->service_info->service_prototype, '('));
                    }
                else
                    {
                    err = OBJECT_SERVICE_AMBIGUITY;
                    led_error_print(NO, ERR_ERROR, 
                                    "\nERROR: On line \"%s\"\nService call ambiguity, possible services include:\n   %s\n   %s\n\n",
                                    cur_stmt->txt,
                                    match_sym->service_info->service_prototype,
                                    sym->service_info->service_prototype);
                    }
                p_error(err, cur_object_type_name, cur_service_name);
                }
            match_sym = sym;
/*
printf("\ncur_stmt='%s'\n", (cur_stmt&&cur_stmt->txt?cur_stmt->txt:"null"));
printf("MATCH: '%s'\n", sym->service_info->service_prototype);
*/
            }
        else
            {
/*
printf("\ncur_stmt='%s'\n", (cur_stmt&&cur_stmt->txt?cur_stmt->txt:"null"));
printf("NO MATCH: '%s'\n", sym->service_info->service_prototype);
*/
            }
    };

    if (!match_sym)
        {
        if (first_sym->name[1] == '!')
            {
            err = OBJECT_CONSTRUCTOR_NO_MATCH;
            sprintf(big_buf, 
                    "\nERROR: On line \"%s\"\nCall args do not match any \"%s %s\" function.  Acceptable functions:",
                    cur_stmt->txt, cur_object_type_name, cur_service_name);
            }
        else
            {
            err = OBJECT_SERVICE_NO_MATCH;
            sprintf(big_buf, 
                    "\nERROR: On line \"%s\"\nCall args do not match any '%s.%s' service.  Acceptable services:",
                    cur_stmt->txt, cur_object_type_name, cur_service_name);
            }
    
        for (sym = first_sym; 
             sym && strcmp(first_sym->name, sym->name) == 0;
             sym = sym->next())
            {
            if (strlen(big_buf) + strlen(sym->service_info->service_prototype) + 10 < MAX_BIG_BUF)
                {
                strcat(big_buf, "\n   ");
                if (err == OBJECT_CONSTRUCTOR_NO_MATCH)
                    {
                    strcat(big_buf, cur_service_name);
                    strcat(big_buf, strchr(sym->service_info->service_prototype, '('));
                    }
                else
                    strcat(big_buf, sym->service_info->service_prototype);
                }
            }
    
    	strcat(big_buf, "\n\n");
        led_error_print(NO, ERR_ERROR, big_buf);
    
        p_error(err, cur_object_type_name, cur_service_name);
        }

/*
printf("\nmatch_sym (return) =%x\n",match_sym);
printf("\n--------------------------------------- get_service_sym: user_args=\n");
d_print_arg_list(user_args);
*/
    return match_sym;
}


/*-h-  ARG_LIST *add_object_default_args(SYMBOL *obj_sym, SYMBOL *service_sym,
 *                                       ARG_LIST *user_args)
 *
 *     SYMBOL   *obj_sym      -  symbol of object whose service is called
 *     SYMBOL   *service_sym  -  service being called
 *     ARG_LIST *user_args    -  arguments supplied by user
 *
 *  Add default args (if any needed) to end of user_args.
 *  Create an arg for obj_sym and put it in front of user_args.
 *  Return the resulting argument list.
 */

PRIVATE ARG_LIST *add_object_default_args(SYMBOL *obj_sym, SYMBOL *service_sym,
                                          ARG_LIST *user_args)
{
    ARG_LIST *arg  = user_args;
    ARG_LIST *farg = user_args;
    ARG_LIST *larg = NULL; 
    
/*
printf("\nadd_object_default_args (top): user_args=\n");
d_print_arg_list(user_args); 
*/

    INT n_args = service_sym->service_info->n_args;
    SYM_LIST *service_args = service_sym->service_info->args;

    add_list(farg, larg, arg);
    for (INT argno = 1; argno <= n_args; argno++)
        {
        if (arg)  // User arg 
            {
            arg->sym = service_args->sym;
            larg = arg;
            }
        else      // Add default arg to arg_list
            {
            SYMBOL *sym = service_args->sym;
            arg = get_const_arg(sym->typ.base_typ, &sym->value.vals);
            arg->sym = service_args->sym;
            add_list(farg, larg, arg);
            }
        arg = arg->next;
        service_args = service_args->next;
        }
    
    // Put object arg at front of arg list
    TDEF obj_typ;
    obj_typ.base_typ = ST_OBJECT;
    obj_typ.dim = NULL;
    obj_typ.object_type = obj_sym->typ.object_type;

    ARG_LIST *obj_arg = fill_sym_arg(obj_sym, obj_typ, NULL, NULL);
    obj_arg->sym = obj_sym;
    obj_arg->next = user_args;
/*
printf("\nadd_object_default_args (bot): returning ARG_LIST =\n");
d_print_arg_list(obj_arg); 
*/
    return obj_arg;
}


/*-h- TEXT *p_service_name()
 *
 *    Parse service name.  Returns a pointer to curval.vals.id, which points to
 *    the service name.  If there's not a service name, NULL is returned.
 *
 *    When called, the object name has been read, so a dot comes next, such as:
 *         srch.change_axis_object(my_axis)  
 *    where srch is a search object variable.  p_service_name() reads the dot 
 *    and then gets the service name "change_axis_object".
 */

TEXT *p_service_name()
{
    LEX_VAL t;
    TEXT    txt_buf[MAX_ERR_SIZE];
    
    if (next_token_is_single_dot())
        {
        t = get_tok();   // Get dot
        t = get_tok();   // Get service name
        if (t != L_IDENT && t > LAST_K)   // Keywords can be service names
            {
            sprintf(txt_buf, "'%s'", lex_txt(L_IDENT));
            p_error_pos(MISSING_TOK, curval.pos, cur_lex_txt(t), txt_buf);
            }
        return curval.vals.id;
        }
    
    return NULL;
}



// BOBG: Just some checks to remember for parse_user_service_args():
/*
    SYM_LIST *parms = sym->value.vals.proc_parms;
    
    // If no parameters, just return NULL
    if (!parms) 
        { 
        if (found(O_LPAREN)) 
            need(O_RPAREN);
        return NULL;
        } 
    
    // Otherwise, handle parameters
    ARG_LIST *larg  = NULL; 
    ARG_LIST *farg  = NULL;
    need(O_LPAREN);
    
    while (parms)
        { 
        SYMBOL *parm_sym = parms->sym;
        ARG_LIST *arg = (ARG_LIST *) calloc(1, sizeof(ARG_LIST));
        if (!(parm_sym->flags & ST_DEFINED))
            p_error(PARM_NOT_DECL, parm_sym->name, sym->name);
    
        if (is_ref_arg(parm_sym->sym_class))  // Pass by reference
            { 
            arg->is_xpr = NO;
            arg->arg.lval = (LVAL *) calloc(1, sizeof(LVAL)); 
            need_lval(&parm_sym->typ, arg->arg.lval, DEFAULT_TC | ARRAY_OF_AGREE); 
    
            SYMBOL *lval_sym = arg->arg.lval->sym;
            if (lval_sym->typ.base_typ & ST_CONST)  // ST_CONST variables can't be passed by ref
                {
                SYMBOL *field_sym;
                SYMBOL *struct_sym;
                TEXT   *field_name = NULL;
                TEXT   *struct_name = NULL;
    
                get_struct_syms(lval_sym->name, &struct_sym, &field_sym);
                if (field_sym)
                    {
                    field_name = strrchr(field_sym->name, '.');
                    field_name++;
                    }
    
                if (struct_sym)
                    struct_name = struct_sym->gsym->get_sym()->name;
    
                // Can't pass const struct fields by ref
                if (field_name && struct_name)
                    p_error(CONST_FLD_CANT_BE_REFPARM, field_name, struct_name);
    
                // Can't pass strings that represent objects (and are declared
                // by: "in_out string <object_name>: . . .") by reference
                if (is_string_type(lval_sym->typ.base_typ))
                    p_error(OBJECT_CANT_BE_REFPARM, lval_sym->name);
                } 
            } 
    
        else  // Pass by value -- accept expressions
            { 
            arg->is_xpr = YES; 
            arg->arg.xpr = get_expr(parm_sym->typ, DEFAULT_TC | ARRAY_OF_AGREE); 
            } 
    
        add_list(farg, larg, arg);
        parms = parms->next; 
        if (parms) 
            need(O_COMMA); 
        }                
    need(O_RPAREN);
    
    return farg;
}
*/
    

BOOL object_constructor()
{
    LEX_VAL t = get_tok();
    back_tok(t);
    
    if (t != L_IDENT)
        return NO;
    
    if (find_symbol(const_cast<const char*>(curval.vals.id)))
        return NO;
    
    if (strcmp(curval.vals.id, "create_object") == 0 ||
        strcmp(curval.vals.id, "get_unique_object") == 0)
        {
        return YES;
        }
    
    return NO;
}
    
    
VOID parse_object_constructor(SYMBOL *sym)
{
    printf("In parse_object_constructor\n");
    LEX_VAL t = get_tok();
    printf("curval.vals.id='%s'\n",curval.vals.id);
    
    // Set static cur_service_name
    strcpy(cur_service_name, curval.vals.id);
    
    TEXT service_name[MAX_TC_NAME_LEN + 1];
    sprintf(service_name, "!%s", object_type_to_string(sym->typ.object_type));
    parse_service_func(service_name, sym, curval.pos);
}
