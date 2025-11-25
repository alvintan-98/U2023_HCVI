/****************************************************************************
**  tmethod.cxx - Parser for test method syntax and stored state syntax
**
**      Copyright 1988-2000, LTX Corporation, Westwood, MA  
**
** REVISION HISTORY:
**
**  00-10-17    bobg    Created
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>
#include <assert.h>
                 
#include "include/ltx2.h"
#include "include/lex.h"
#include "include/lex_defs.h"
#include "include/ltx2_debug.h"
#include "include/ltx2_error.h"
#include "include/panic.h"
#include "include/util.h"
#include "include/bif.h"
#include "include/expr.h"
#include "include/globals.h"
#include "include/iostmt.h"
#include "include/statement.h"
#include "include/strlib.h"
#include "include/subs.h"
#include "include/tmid.h"
#include "include/t_stmts_util.h"
#include "include/tc_bif_structs.h"
#include "include/gsym.hxx"
#include "include/func_tab.h"
#include "include/tsc_subs.h"
#include "include/tm_data_types.h"


/*-h-  PRIVATE void bad_tmethod_decl(STMT *s, INT errno)
 *
 *      STMT     *s     - statement being parsed
 *      INT      errno  - error number 
 *
 *     Setup error info.
 */

PRIVATE void bad_tmethod_decl(STMT *s, INT errno)
{
    s->flags |= STMT_USERR;
    s->status = errno;

    // If module lacks tmethod_gsym, then get one (prevents crashes)
    if (!cur_mod->tmethod_gsym)
        cur_mod->tmethod_gsym = new GSYM_TMETHOD(cur_mod);
    if (cur_mod->tmethod_sym)
        {
        cur_mod->tmethod_sym->gsym = cur_mod->tmethod_gsym;
        cur_mod->tmethod_gsym->set_sym(cur_mod->tmethod_sym);
        }
    s->typ.use_mod.name_pos = curval.pos;

    longjmp(parse_jmp, (int)errno);
}


/*-h-  BOOL belongs_to_cur_tmethod(SYMBOL *sym)
 *
 *      SYMBOL   *sym         - symbol
 *      LEX_VAL  *s_type      - type of the parsed line
 *      LEX_VAL  *type_needed - type of scope needed for a correct program
 *
 *     Returns YES if this symbol's tmethod_sym points to tmethod_sym
 *     of current test method.
 */

BOOL belongs_to_cur_tmethod(SYMBOL *sym)
{
    return (sym->tmethod_sym && sym->tmethod_sym == cur_mod->tmethod_sym);
}


/*-h-  COUNT tmethod_decl_error(STMT *s)
 *
 *      STMT     *s        - statement being parsed
 *
 *     Called by check_line() in "editor/cmanag.cxx" to obtain error info.
 */

COUNT tmethod_decl_error(STMT *s)
{
    TEXT *fname = strrchr(cur_mod->path, '/');
    if (fname)
        fname++;   // Incrementing removes '/'
    else
        fname = cur_mod->path;

    switch (s->status) 
        {                            
        case BAD_TMETHOD_MOD_FILE_NAME:
            return setup_error_info(BAD_TMETHOD_MOD_FILE_NAME, 0, fname);

        case NO_ERROR:
            return NO_ERROR; 

        default: 
            panic("Bad error in tmethod_decl_error = %d\n", s->status); 
            break; 
        }

    return NO_ERROR; 
}


/*-h-  BOOL parse_display_decl(STMT *s)
 *
 *      STMT     *s        - statement being parsed
 *
 *     Parses: display if <enVision_expr> 
 */

BOOL parse_display_decl(STMT *s)
{
    LEX_VAL t = get_tok();
    if (t == K_IF)
        {
        if (s->scope->s_type != BEGIN_TMETHOD_ARGS)  // Bad position
            s->flags |= STMT_BP;
        t = get_tok();
        if (t != L_SCON)  // Not a string constant
            p_error(BAD_DISPLAY_DIRECTIVE);
        back_tok(t);
        E_TERM *e_term = get_expr(string_typ, NO_CHECK);  
        s->s_type = DISPLAY_DIRECTIVE;
        s->typ.str_val = e_term->value.vals.str;  // enVision_expr
        return YES;
        }

    return NO;
}


/*-h-  BOOL parse_tmethod_decl(STMT *s)
 *
 *      STMT     *s        - statement being parsed
 *
 *     Parses: test_method module
 *             test_method args
 */

BOOL parse_tmethod_decl(STMT *s)
{
    LEX_VAL t;
    SYMBOL  *sym;
    TEXT    tmethod_name[MAX_TC_NAME_LEN+10];   // Need extra room for '.tmod' and '\0'
    E_TERM      *ph;
    static LWORD curr_mod_id = 1;           // mod_ids start at 1.  Cadence 
                                            // routines must have mod_id = 0

    t = get_tok();
    if (t == K_MODULE)
        {
        s->s_type = TMETHOD_MOD_DECL;
        if (cur_mod->tmethod_sym && (cur_mod->tmethod_sym->flags & ST_DEFINED))
            p_error(MULTIPLE_TMETHOD_MOD_DECL);

        // Get tmethod_name from file
        strcpy (tmethod_name, "!");  // internalize name to avoid conflicts
        TEXT *p = strrchr(cur_mod->path, '/');
        if (p)
            strcat(tmethod_name, p + 1);
        else
            strcat(tmethod_name, cur_mod->path);
        p = strrchr(tmethod_name, '.');
        if (!p || strcasecmp(p, ".tmod") != 0)
            bad_tmethod_decl(s, BAD_TMETHOD_MOD_FILE_NAME);
        *p = '\0';  // No ".tmod" in symbol name

        // Declare symbol and set fields
        set_proc_symtab(NULL);       // Use global symbol table 
        sym = declare_sym(tmethod_name, s); 
        sym->sym_class = SC_TMETHOD_NAME;
        sym->active_decl = s;
        sym->flags |= ST_DEFINED;
        sym->typ.base_typ = ST_NONE;
        cur_mod->tmethod_sym = sym;
        cur_mod->tmethod_sym->gsym = cur_mod->tmethod_gsym;
        if (cur_mod->tmethod_mod_id == 0)
            cur_mod->tmethod_mod_id = curr_mod_id++;
        }

    else if (t == L_IDENT)
        {       
        LEX_VAL special_id = special_id_tok(curval.vals.id);
        if (special_id == I_ARGS)
            {       
            s->s_type = BEGIN_TMETHOD_ARGS;
            if (s->scope->s_type != TMETHOD_MOD_DECL) 
                s->flags |= STMT_BP;
            }
        else if (special_id == I_PHASES)
            {       
            s->s_type = TMETHOD_PHASE_DEF;
            if (s->scope->s_type != TMETHOD_MOD_DECL) 
                s->flags |= STMT_BP;
            ph = get_expr(word_typ, DEFAULT_TC);
            if (!ph || (ph->e_type != L_ICON))
                p_error(CCTEST_BAD_PHASE_TYPE);
            else if (((ph->value.vals.val & 0x01) == 0) ||
                      (ph->value.vals.val < 1))  /* must be odd & >= 1 */
                p_error(CCTEST_BAD_PHASE_VAL);
            else if (cur_mod->tmethod_phases != 0)
                p_error(CCTEST_BAD_PHASE_DUP);
            else    
                cur_mod->tmethod_phases = ph->value.vals.val;
            }
        else
            p_error(BAD_TMETHOD_DECL);
        }

    else  // Using "test_method" as an identifier 
        {
        back_tok(t);
        return NO;
        }

    // If no tmethod_gsym for this module, set one up
    if (!cur_mod->tmethod_gsym)
        {
        cur_mod->tmethod_gsym = new GSYM_TMETHOD(cur_mod);
        if (cur_mod->tmethod_sym)
            {
            cur_mod->tmethod_sym->gsym = cur_mod->tmethod_gsym;
            cur_mod->tmethod_gsym->set_sym(cur_mod->tmethod_sym);
            }
        }
  
    return YES;
}


/*-h-  BOOL parse_tmethod_stmt(STMT *s, LEX_VAL s_type, LEX_VAL type_needed)
 *
 *      STMT     *s           - statement being parsed
 *      LEX_VAL  *s_type      - type of the parsed line
 *      LEX_VAL  *type_needed - type of scope needed for a correct program
 *
 *     Handles after-parsing checks for a test method statement consisting 
 *     of a single special id, such as: "end_args", "class", "end_class".  
 *     Checks for valid scope.  So that these special id's can be used
 *     as procedure names of procedures with no arguments, a YES is only
 *     returned if the scope type is okay or if it is K_MAIN, BEGIN_CLASS,
 *     or BEGIN_TMETHOD_ARGS.
 */

BOOL parse_tmethod_stmt(STMT *s, LEX_VAL s_type, LEX_VAL type_needed)
{
    LEX_VAL scope_type = s->scope->s_type;
    if (scope_type == type_needed)        // Check first since type_needed can be
        {                                 // BEGIN_CLASS or BEGIN_TMETHOD_ARGS
        s->s_type = s_type;               // (they are checked in the else-if)
        return YES;
        }
    else if (scope_type == K_MAIN || 
             scope_type == BEGIN_CLASS ||
             scope_type == BEGIN_TMETHOD_ARGS)
        {
        s->s_type = s_type;
        s->flags |= STMT_BP;
        return YES;
        }
    else if (s->s_type == K_PRIVATE && scope_type != BEGIN_CLASS)
        {
        s->s_type = s_type;
        s->flags |= STMT_BP;
        return YES;
        }

    return NO;
}


/*-h-  BOOL parse_allocate(STMT *s, BOOL allocate)
 *
 *      STMT     *s        - statement being parsed
 *      BOOL     allocate  - YES for allocate, NO for deallocate
 *
 *     Parses: 
 *        allocate <tm_name> stored state id to <word>
 *        allocate system stored state id to <word> on <TM_list>
 *        deallocate <tm_name> stored state id from <word>
 *        deallocate system stored state id from <word> on <TM_list>
 */

BOOL parse_allocate(STMT *s, BOOL allocate)
{
    ARG_LIST  *p_ssid = NULL;
    ARG_LIST  *p_tmid = NULL;
    ARG_LIST  *p_tmlist = NULL;
    LEX_VAL   t;
    COUNT     tmid;
    BOOL      system_state = NO;

    need(L_IDENT);
    if (strcmp("system", curval.vals.id) == 0)
        system_state = YES;
    else 
        {
        tmid = tmname_to_tmid(curval.vals.id);
        if (tmid == 0)
            p_error(UNKNOWN_TMID, curval.vals.id);
        p_tmid = fill_expr_arg(fill_int_expr(ST_WORD, tmid));
        }

    need_id("stored");
    need_id("state");
    need_id("id");
    if (allocate)
        {
        need(K_TO);
        p_ssid = need_lval_arg(&word_typ, DEFAULT_TC);
        }
    else  // deallocate
        {
        need_id("from");
        p_ssid = get_expr_arg(word_typ, DEFAULT_TC);
        }

    // System states need "on <TM list>".  
    // Special code is used to handle "on <: ap, sms :>".
    if (system_state) 
        {
        need_id("on");
        t = get_tok(); 
        if (t == LLIST_OP)  // Handle "<: ap, sms :>"
            {
            p_tmlist = (ARG_LIST *) calloc(1, sizeof (ARG_LIST)); 
            p_tmlist->is_xpr = YES; 
            p_tmlist->arg.xpr = p_list(curval.pos, YES);
            }
        else  // Handle "all_tm_list"
            {
            back_tok(t);
            p_tmlist = get_expr_arg(list_typ, DEFAULT_TC);
            }
        }

    s->s_type = PROC_CALL;
    if (system_state)
        {
        p_tmlist->next = p_ssid;
        p_ssid->next = NULL;
        if (allocate)
            fill_proc_call(s, F_ALLOC_SYSTEM_SSID, no_typ, p_tmlist); 
        else
            fill_proc_call(s, F_DEALLOC_SYSTEM_SSID, no_typ, p_tmlist); 
        }
    else
        {
        p_ssid->next = p_tmid;
        p_tmid->next = NULL;
        if (allocate)
            fill_proc_call(s, F_ALLOC_SSID, no_typ, p_ssid); 
        else
            fill_proc_call(s, F_DEALLOC_SSID, no_typ, p_ssid); 
        }

    return YES;
}


/*-h-  VOID parse_set_stored_state_ids(STMT *s, WORD dev)
 *
 *      STMT     *s        - statement being parsed
 *
 *     This function is called from test_statements() in "teststmts.c".
 *     The parse done here starts at "stored".
 *
 *     Parses: 
 *        set <tm_name> stored state ids from <set>
 */

VOID parse_set_stored_state_ids(STMT *s, WORD dev)
{
    ARG_LIST  *p_set = NULL;
    ARG_LIST  *p_tmid = NULL;

    p_tmid = fill_expr_arg(fill_int_expr(ST_WORD, dev));
    need_id("stored");
    need_id("state");
    need_id("ids");
    need_id("from");
    p_set = get_expr_arg(set_typ, DEFAULT_TC);

    s->s_type = PROC_CALL;
    p_set->next = p_tmid;
    p_tmid->next = NULL;
    fill_proc_call(s, F_SET_SSIDS, no_typ, p_set); 
}


/*-h-  VOID p_log_param_error (BOOL func, STMT *s)
 *
 *      BOOL    func    - YES if a function call / NO if proc call
 *      STMT    *s      - stmt to contain the call
 *
 *     Parses:
 *        log_param_error (<method_arg>, <error_string> [, <row>])
 */

VOID p_log_param_error (BOOL func, STMT *s)
{
    // make sure this is a procedure call
    const char *proc_name = "log_param_error";
    if (func) p_error_str (NOT_A_FUNCTION, proc_name);

    // get the error string
    ARG_LIST *pErrorStr = get_expr_arg (string_typ, DEFAULT_TC);
    need (O_COMMA);

    // get method arg
    INT pos = next_pos();
    ARG_LIST *pMethodArg = getf_lval_arg (all_typ_arrays, SCALAR);
 
    // make sure it's a method argument
    LVAL *lval = pMethodArg->arg.lval;
    SYMBOL *sym = lval->sym;
    if (!is_tmethod_arg(sym->sym_class))
        p_error_pos (NOT_TMETHOD_ARG, pos, sym->name);

    // Get arg name
    ARG_LIST *pArgName = fill_expr_arg(fill_str_expr(sym->name));
 
    // Use offset (if any) to determine the index
    ARG_LIST *pIndex = NULL;
    LWORD index_type = TM_UNDEFINED;

    // Can only have an offset if:
    //   1) No struct field
    //   2) Arg is "array of"
    //   3) Only one index of array is used
    if (lval->offset)
        {
        INT proc_no = (lval->offset->e_type == FUNC_CALL ?
                       lval->offset->value.vals.func->proc_no : F_NOT_A_BIF);

        if (proc_no == F_CSTRUCT_OFFSET || proc_no == F_CFIELD_OFFSET)
            p_error_pos (NOT_TMETHOD_ARG_NAME, pos, proc_name);
        else if (!is_array_of_type(sym->typ.base_typ))
            p_error_pos (NOT_ARRAY_OF_ARG, pos, proc_name);
        else if (num_dims(lval->typ) != num_dims(sym->typ) - 1)
            p_error_pos (NOT_ARRAY_OF_ARG_INDEX, pos, proc_name);
        else if (proc_no == F_CONF_OFFSET)
            {
            pIndex = fill_expr_arg (lval->offset->value.vals.func->args->next->arg.xpr);
            index_type = st_to_tm(pIndex->arg.xpr->typ.base_typ);
            }
        }

    ARG_LIST *pIndexType = fill_expr_arg (fill_int_expr(ST_LWORD, index_type));
    need (O_RPAREN);

    // assemble the arg list
    ARG_LIST *pArgList;
    if (pIndex)
        tsc_link_al (pArgList, 5, pErrorStr, pArgName, pIndexType, pIndex, pMethodArg);
    else
        tsc_link_al (pArgList, 3, pErrorStr, pArgName, pIndexType);
    assert (pArgList != NULL);

    s->s_type = PROC_CALL;
    fill_proc_call (s, F_LOG_PARAM_ERROR, no_typ, pArgList);
}
