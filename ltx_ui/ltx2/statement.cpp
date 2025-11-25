/*******************************************************************************
 *  Parse Statements for LTX2
 *          Copyright 1984 - 1991, LTX Corporation
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  05-13-02    ming    ALIGNMENT project: Changed mod_buffs to use LL.
 *  03-07-02    phud    Fixed suspicious pointer conversions for Component*
 *  97-10-27    jrm     Added new internal statement "or_call".
 *  97-08-06    alam    Modified parse_line() to handle test macros
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  10-Feb-95   alb     marked PURIFY message sites - no code changes
 *  17-Aug-90   JHP :   Added code to install and remove compiler signal handler
 *                      for floating point signals
 *  21-May-90   JHP :   Changed call to array_index to support slices
 *  12-Dec-89   ALEX:   Added new Keyword K_UNLOAD in parse_line() for test st.
 *  15-May-89   DAW :   added K_EXECUTE to parse_line () for vms20 syntax.
 *  04-Mar-89   NDG :   Added PRIVATE processing 
 *                      ( in parse_line, level_check ) 
 *  24-JUL-88   DAW :   Added K_DUMP to test_statement switch in parse_line ().
 *  10-JUN-88   JTM :   added function block_storage_class
 *  07-JUN-88   JTM :   Added storage_class -- end_storage_class scoping
 *  03-may-88   NDG :   Added SHORT type
 *******************************************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>
                 
// gnu: on SUN signal.h includes sys/signal.h, signal.h has the prototype
// for signal()
#if defined (LINUX_TARGET)
#   include <signal.h>
#else
#   include <sys/signal.h>
#endif

#include "include/ltx_std.h"
#include "include/align.hxx"
#include "include/statement.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/gen.h"
#include "include/gsym.hxx"
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/bif.h" 
#include "include/proc_num.h"
#include "include/util.h"
#include "include/globals.h"
#include "include/ptrlist.h"
#include "include/ftab.h"
#include "include/streq.h"
#include "include/expr.h"
#include "include/reduce.h"
#include "include/func_tab.h"
#include "include/subs.h"
#include "include/panic.h"
#include "include/teststmts.h"
#include "include/decs.h"
#include "include/environment.h"
#include "include/ltx2_debug.h"
#include "include/proc.h"
#include "include/cedsubs.h"
#include "include/loops.h"
#include "include/test_blocks.h"
#include "include/internal.h"
#include "include/t_stmts_util.h"
#include "include/strlib.h"
#include "include/gbl_stmts.h"
#include "include/misc_stmts.h"
#include "include/cmanag.h"
#include "include/tmethod.hxx"
#include "include/pin_stmts.h"
#include "include/services.hxx"
#include "../editor/test_macro_mgr.hxx"

//#define BGC_DEBUG 

// Buffer area for long jump exception handler
jmp_buf parse_jmp = {0}; 

EXPORT MOD_BUFF     *cur_mod   = NULL;  /* current module context */
EXPORT MOD_BUFF_LL  mod_buffs;          /* module buffer list */

EXPORT  TEXT error_text[MAX_ERR_SIZE] = {'\0'};
EXPORT COUNT error_pos = -1; 

EXPORT SYM_LIST *syms_used = NULL;

EXPORT BOOL  inside_queue_safe_scope = NO;


// Global information about current compiling line
EXPORT LCOUNT current_tp_lineno;
EXPORT TEXT   current_tp_line[MAX_LINE_SIZE] = {'\0'};

extern jmp_buf extm_parse_jmp;
extern LEX_VAL extm_longjmp_case;


/*-h-   BOOL in_q_safe_scope (scope) 
 *
 *      STMT        *scope      - the statement defining the enclosing
 *                                scope
 *      Is the current scope within a queue_safe procedure?
 */

BOOL in_q_safe_scope (STMT* scope)
    {
    SUBR_DECL *subr;
    PROC_INFO *lcl_pinfo;
    BOOL       pause=YES;


    if (!scope || (scope->flags & STMT_INTERNAL))
        {
#ifdef BGC_DEBUG
        printf ("in_q_safe_scope: scope is empty\n"); 
#endif
        return NO;
	}
    
    while (scope) 
        {
	LEX_VAL clev;

	clev = scope->s_type;

	if (clev == X_PROC)
	    {
            STMT *decl_stmt;
		
            // if any step in the chain is null, return no
            if ((lcl_pinfo = scope->typ.pinfo) == NULL)
                return NO;
            if ((decl_stmt = lcl_pinfo->decl) == NULL)
                return NO;
            if ((subr = &(decl_stmt->typ.subr))== NULL)
                return NO;
#ifdef BGC_DEBUG_OFF
            printf ("in_q_safe_proc: procedure %s, val = %d\n",
                    subr->name, subr->q_flags);
#endif
            return (subr->q_flags & IS_Q_SAFE);
	    }
	
	if (clev == K_PROCEDURE)
	    {
	    if ((subr = &(scope->typ.subr)) == NULL)
                return NO;
#ifdef BGC_DEBUG_OFF
	    printf ("in_q_safe_proc: procedure %s, val = %d\n",
	          subr->name, subr->q_flags);
#endif
            return (subr->q_flags & IS_Q_SAFE);
	    }
		
	if ((clev == K_FUNCTION) || (clev == K_MAIN))
	    return NO;

	scope = scope->scope;
	}

    return NO;
    }

/*-h-   VOID p_error (err, arg1, arg2, arg3, ...)
 *
 *      LCOUNT err      - the number of the error encountered
 *      arg1            - first argument to be included in msg
 *      arg2            - second argument to be included in msg
 *      arg3            - third argument to be included in msg
 *
 *      Places the error message in error_text, so caller can handle
 *      it.  Does NOT return.  Jumps to parse_line error handler.
 */

VOID p_error (LCOUNT  err, ...)
    {                                          
    va_list	ap;

    va_start (ap, err);
    vsprintf ( error_text , err_msg((COUNT)err), ap);
    va_end (ap);

    if(extm_longjmp_case == 1)
        longjmp (extm_parse_jmp, (int)err);
    else
        longjmp (parse_jmp, (int)err);
    }       

/*-h-   VOID p_error_pos (err, pos, arg1, arg2, arg3, ...)
 *
 *      LCOUNT err      - the number of the error encountered
 *      COUNT  pos      - position in line of error
 *      arg1            - first argument to be included in msg
 *      arg2            - second argument to be included in msg
 *      arg3            - third argument to be included in msg
 *
 *      Places the error message in error_text, so caller can handle
 *      it.  Does NOT return.  Jumps to parse_line error handler.
 */

VOID p_error_pos (LCOUNT err, COUNT pos, ...)
    {
    va_list	ap;

    error_pos = pos;
    va_start (ap, pos);
    vsprintf (error_text, err_msg((COUNT)err), ap);
    va_end (ap);

    if(extm_longjmp_case == 1)
        longjmp (extm_parse_jmp, (int)err);
    else
        longjmp (parse_jmp, (int)err);
    }

/*-h-   VOID p_error_str (err, str)
 *
 *      LCOUNT  err         - the number of the error encountered
 *      TEXT    *str        - string to be included in the error message
 *
 *      Places the error message in error_text, so that the caller 
 *      can handle it.  Does NOT return, jumps to parse_line 
 *      error handler.
 */

VOID p_error_str(LCOUNT err, const char *str)
    {
	char str1[201];
	strncpy(str1, str, 200);
	str1[200] = '\0';

    if ( strlen( str )  > 200 ) { str1[57] = str1[58] = str1[59] = '.' ; str1[60] = EOS;  }
    sprintf (error_text, err_msg((COUNT)err), str1, "?");
    if(extm_longjmp_case == 1)
        longjmp (extm_parse_jmp, (int)err);
    else
        longjmp (parse_jmp, (int)err);
    }

/*-h-   VOID p_error_2str (err, str1, str2)
 *
 *      LCOUNT  err         - the number of the error encountered
 *      TEXT    *str1       - first string to be included in  
 *                            the error message 
 *      TEXT    *str2       - second string to be included...
 *
 *      Places the error message in error_text, so that the caller 
 *      can handle it.  Does NOT return, jumps to parse_line 
 *      error handler.
 */

VOID p_error_2str(LCOUNT err, const char *str1, const char *str2)
    {
	char str1tmp[201];
	strncpy(str1tmp, str1, 200);
	str1tmp[200] = '\0';

    if ( strlen( str1 )  > 200 ) { str1tmp[57] = str1tmp[58] = str1tmp[59] = '.' ; str1tmp[60] = EOS;  }
    sprintf (error_text, err_msg((COUNT)err), str1, str2);
    if(extm_longjmp_case == 1)
        longjmp (extm_parse_jmp, (int)err);
    else
        longjmp (parse_jmp, (int)err);
    }

/*-h-   VOID p_error_extm_str (str)
 *
 *      TEXT    *str       - string to be included in the error message 
 *
 *      For MISSING_TOK, places the error message in error_text, so that the caller 
 *      can handle it.  Does NOT return, jumps to parse_line 
 *      error handler.
 */

VOID p_error_extm_str (TEXT *str)
    {
    strcpy (error_text, str);
    longjmp (parse_jmp, (int)MISSING_TOK);
    }

/*-h-   VOID set_error_pos (pos) 
 * 
 *      COUNT   pos     - the position in the line that should be 
 *                        indicated by the next error message 
 * 
 *      sets the error position  
 */ 
 
VOID set_error_pos (COUNT pos)
    { 
    error_pos = pos; 
    }

//-h-   VOID parse_test_macro_def (STMT *s)
//
//      STMT s - Statement to parse
// 
//      Called when parse_line() encounters a K_MACRO_BEGIN type
//      statement.  It makes sure that the line is a valid macro
//      component.  If not, it puts an error on the line.

PRIVATE VOID parse_test_macro_def (STMT *s)
    {
    // Make sure that it is an 'official' macro component.
    if (s->macro_component == NULL)
        p_error(INVALID_MACRO);

    // There are (currently) seven tokens on the line, make sure they
    // are all there.
    for (INT j = 0; j < 7; j++)
        if (get_tok() == L_EOL)
            p_error(INVALID_MACRO);

    if (get_tok() != L_EOL)
        p_error(INVALID_MACRO);

    // Make sure the user label is unique.
    const TestMacro *pMacro = s->macro_component->getParentMacro();
    assert(pMacro != NULL);

    // The prototype for isMacroUnique() is on test_macro_mgr.hxx.  The
    // definition is linked in from either test_macro_mgr.o or ltx2_stubs.o.
    if (!isMacroUnique(*pMacro))
        p_error(MACRO_DUP_USER_LABEL, pMacro->getUserLabel());
    }


/*-h-  PRIVATE BOOL parse_enum_decl(STMT *s)
 *
 *     STMT *s  -  statement being parsed
 *
 *     Returns YES if s starts an enum definition.
 */

PRIVATE BOOL parse_enum_decl(STMT *s)
{
    LEX_VAL   t;
    GSYM_ENUM *gsym;
    SYMBOL    *sym;

    COUNT pos = curval.pos; 
    t = get_tok();
    if (t == L_IDENT)
        {       
        // Don't allow "enum enum" (Bad for M3 inform)
        if (strcasecmp("enum", curval.vals.id) == 0)
            p_error_str(ILLEGAL_ENUM_NAME, curval.vals.id);

        // Check that it's not a redefinition
        sym = find_symbol(const_cast<const char*>(curval.vals.id));
        if (sym)
            {
            if (sym->flags & ST_BLTINTAB)
                p_error_str(BUILTIN_ENUM, curval.vals.id);
            else if (sym->flags & ST_DEFINED)
                p_error_str(ALREADY_DEFINED_ENUM, curval.vals.id);
            }

        // Declare it and set fields
        sym = declare_sym(curval.vals.id, s); 
        sym->sym_class = SC_ENUM_NAME;
        sym->active_decl = s;
        sym->flags |= ST_DEFINED;
        sym->typ.base_typ = ST_TYPE_NAME;
        }
    else
        {
        back_tok(t);
        return NO;
        }

    gsym = new GSYM_ENUM();
    gsym->set_sym(sym);
    sym->gsym = gsym;
    sym->typ.gsym = gsym;
    s->typ.gsym_val.gsym = gsym;
    s->s_type = BEGIN_ENUM;

    return YES;
}


/*-h-  PRIVATE BOOL parse_struct_decl(STMT *s)
 *
 *     STMT *s  -  statement being parsed
 *
 *     Returns YES if "struct" starts a structure definition.
 */

PRIVATE BOOL parse_struct_decl(STMT *s)
{
    LEX_VAL     t;
    GSYM_STRUCT *gsym;
    SYMBOL      *sym;

    COUNT pos = curval.pos; 
    t = get_tok();
    if (t == L_IDENT)
        {       
        // Don't allow "struct struct" or "struct runtime" (because "runtime.service" handled specially)
        if (strcasecmp("struct", curval.vals.id) == 0 || 
            strcasecmp("runtime", curval.vals.id) == 0)  
            {
            p_error_str(ILLEGAL_STRUCT_NAME, curval.vals.id);
            }

        // Check that it's not a redefinition
        sym = find_symbol(const_cast<const char*>(curval.vals.id));
        if (sym)
            {
            if (sym->flags & ST_BLTINTAB)
                p_error_str(BUILTIN_STRUCT, curval.vals.id);
            else if (sym->flags & ST_DEFINED)
                p_error_str(ALREADY_DEFINED_STRUCT, curval.vals.id);
            }

        // Declare it and set fields
        sym = declare_sym(curval.vals.id, s); 
        sym->sym_class = SC_STRUCT;
        sym->active_decl = s;
        sym->flags |= ST_DEFINED;
        sym->typ.base_typ = ST_STRUCT;
        }
    else
        {
        back_tok(t);
        return NO;
        }

    gsym = new GSYM_STRUCT();
    gsym->set_sym(sym);
    sym->gsym = gsym;
    sym->typ.gsym = gsym;
    s->typ.gsym_val.gsym = gsym;
    s->s_type = BEGIN_STRUCT;
    return YES;
}


/*-h-   VOID parse_line (scope, stype, s, error)
 *
 *      STMT        *scope      - the statement defining the enclosing
 *                                scope
 *      LEX_VAL     *stype      - The lexical type of the parsed line
 *      STMT        *s          - Pointer to the statement
 *      BOOL        *error      - flag indicating whether the statement
 *
 *      Parse a line. 
 *
 *  REVISION HISTORY:
 *  26-JUN-88   JTM     It is an error to index into a non-array
 *  13-JUN-88   JTM     Added a flag to indicate that an AP_WRITE statment begins
 *                      with the word SET for determining statement meaning in a
 *                      block storage class declaration
 */

VOID parse_line (STMT *scope, LEX_VAL *stype, STMT *s, BOOL *error)
    {
    SIG_PF      old_sig;
    LEX_VAL     t, t1;
    TEXT        name[MAX_TC_NAME_LEN + 1];
    TEXT        id[2 * MAX_TC_NAME_LEN + 1];  // Need space for "struct.field"
    TEXT        *service_name;
    COUNT       pos;
    LVAL        *lval; 
    LEX_VAL     clev, special_id;
    STMT        *cont;
    SYM_LIST    *sl;            
    BOOL        done, insert, need_rbrack;         
    E_TERM      *t_expr, *bif_call;
    INT         status;
    SYMBOL      *sym = NULL;
    SYMBOL      *left_sym = NULL;
    SYMBOL      *field_sym = NULL;
    SYMBOL      *full_sym = NULL;
    SYMBOL      *gsym_sym = NULL;


    // set the inside_queue_safe_scope for this instruction
    inside_queue_safe_scope = in_q_safe_scope(s);
    
//if (s && s->txt && !(s->flags & STMT_INTERNAL)) printf("parse_line: '%s' %s\n",s->txt, (s->flags & STMT_INTERNAL?"(INTERNAL STMT)":""));

    cur_stmt = s;

    s->flags &= (~STMT_IS_SET & ~STMT_NO_CHECK_OBJ);
    syms_used = (SYM_LIST *)NULL;
    clev = scope->s_type;

    /*record line info */
    current_tp_lineno++;
    if (s->txt && *s->txt)
        strcpy(current_tp_line, s->txt);

    /*handle errors*/
    *error = NO;
    error_pos = -1;
    for (cont = s->cont; cont; cont = cont->cont) 
        cont->status = NO_ERROR;

    if ( (s->status = setjmp(parse_jmp)) )  /* parse errors return here */
        {       
        for (cont = s->cont; cont; cont = cont->cont) 
            cont->status = s->status;             

        /* If an O_GETS or AP_WRITE statement that is a SET ... statement is
           out of an executable block then it is in a bad position so set the
           STMT_BP flag to indicate this even if a syntax error occured */

        if (s->s_type == O_GETS || (s->s_type == AP_WRITE && s->flags & STMT_IS_SET))
            if (!exec_scope(clev))
                s->flags |= STMT_BP;

        if (error_pos < 0) error_pos = curval.pos;
        *error = YES;
        *stype = s->s_type;
        s->symbols = syms_used;
        if (s->flags & STMT_INTERNAL) 
            panic ("Error in internal statement: %s", error_text);
        signal (SIGFPE, old_sig);
        return;
        }

    /*install signal handler*/
    old_sig = signal (SIGFPE, signal_compiler_err_handler);

    /* Get a token.  If it is a device private keyword, change it to that type */
    t = get_tok();
    t = check_if_device_stmt(t);
    s->s_type = t;
    switch (*stype = t)
        {
	case K_QUEUE_SAFE:
            t1 = get_tok();
	    if ((t1 == K_PROCEDURE) || (t1 == K_FUNCTION))
	        {
#ifdef BGC_DEBUG
                printf ("Found a queue_safe declaration\n");
#endif
                parse_routine_def (t1, s, IS_Q_SAFE);
                break;
		}
           
        case K_PRIVATE: 
            /* k_private with begin_private as scope is bad_position */
            if (clev == BEGIN_PRIVATE)
                {
                s->s_type = VARIABLE_DECLARATION;
                s->flags |= STMT_BP; 
                break;
                }    

            s->flags |= STMT_PRIVATE ;   
            if ((t1 = get_tok()) == L_EOL )
                {       
                back_tok(t1);     
                s->s_type = BEGIN_PRIVATE;      

                /*  Finished parsing for a storage_class private block, 
                 *  so break out of enclosing switch statemnent
                 */     
                break;   
                }         
            else if (t1 == K_PROCEDURE || t1 == K_FUNCTION) 
                {  
                parse_routine_def (t1, s, 0); 
                break;
                }
            else if ( t1 == K_QUEUE_SAFE)
                {
                t1 = get_tok();
                if ((t1 == K_PROCEDURE) || (t1 == K_FUNCTION))
                    {
#ifdef BGC_DEBUG
                    printf ("Found a private queue_safe  declaration\n"); 
#endif
                    parse_routine_def (t1, s, IS_Q_SAFE);
                    break;
                    }
                }
                
            else if ( t1 ==  K_CONST ) 
                {      
                s->s_type = t1 ;
                p_const (s, clev); 
                break;
                }

            /* Put the token back onto the input stream and continue
               with the p_decl statement below */
            *stype = t = t1 ;
  
        case K_GLOBAL:
        case K_LOCAL:
        case K_STATIC:
        case K_MODE:
            if ((t1 = get_tok()) == L_EOL)    
                if  ( s->s_type == K_PRIVATE)  
                    {
                    need(  L_IDENT );
                    break;
                    }
                else
                    { 
                    s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                    back_tok(t1);
                    switch (*stype)
                        {
                        case K_GLOBAL:
                            s->s_type = BEGIN_GLOBAL;
                            break;
                        case K_LOCAL:
                            s->s_type = BEGIN_LOCAL;
                            break;
                        case K_STATIC:
                            s->s_type = BEGIN_STATIC;
                            break;
                        case K_MODE:
                            s->s_type = BEGIN_MODE;
                            break;
                        }             
                    /* Finished parsing for a storage_class begin
                       block, so break out of enclosing switch
                       statement */

                    break;
                    } 
            
            /* Put the token back onto the input stream and continue
               with the p_decl statement below */
            back_tok(t1); 
            // PURIFY umr on next line
            s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);

        case K_IN: 
        case K_IN_OUT:      
        case K_OUT:
            p_decl (s, clev, t);
            break;

        case K_CONST: 
            // For const struct fields, call p_decl with stmt type CONST_STRUCT_FIELD
            if (clev == BEGIN_STRUCT)
                {
                p_decl(s, clev, CONST_STRUCT_FIELD);
                break;
                }

            // PURIFY umr on next line
            s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
            if ((t = get_tok()) == L_EOL)
                {       
                back_tok(t);
                s->s_type = BEGIN_CONST;
                /* Finished parsing a begin_constant block so break
                  out of the enclosing switch statement */
                break;
                }       

            /*
              Put the token back and continue with p_const 
            */
            back_tok(t);
            p_const (s, clev); 
            break;  

        case K_IF:
            s->typ.if_val.if_expr = get_expr (bool_typ, DEFAULT_TC); 
            need (K_THEN);
            break;

        case K_ELSEIF:
            if (!s->cont) 
                s->cont = new_stmt();
            s->cont->s_type = K_ELSEIF;
            s->cont->prev = s;
            s->typ.if_val.if_expr = get_expr(bool_typ, DEFAULT_TC); 
            need(K_THEN);
            s->cont->typ.if_val.if_expr = s->typ.if_val.if_expr;
            break;

        case K_WHILE:
            p_while (s);
            break;

        case K_CADENCE:
            need (K_MODULE); 
            need (L_EOL);
            break;

        case K_FOR:
            p_for (s);
            break;

        case K_ELSE:
            if (!s->cont) 
                s->cont = new_stmt();
            s->cont->s_type = K_ELSE;
            s->cont->prev = s;
            break;

        case K_BREAK: 
        case K_NEXT:
        case K_END_FOR:
        case K_END_WHILE:
        case K_END_IF:
        case K_END_STATIC:
        case K_END_GLOBAL:
        case K_END_CONST:
        case K_END_MODE:
        case K_END_LOCAL:
        case K_END_PRIVATE:
        case K_END_ENUM:
            break;

        case L_EOL:
            back_tok (t); 
            break;
    
        case K_WAIT:
            if (found (O_LPAREN)) 
                {
                back_tok (O_LPAREN);            
                sym = lookup ("wait");
                parse_proc (sym, s, 0);
                }
            else if (found_id ("on")) 
                /* parse pm wait statement */ ;
            else 
                test_statements (clev, t, s); 
            break;                    

        case K_AT: 
            break; 
 
        case K_USE: 
            parse_use_stmt (s);
            break; 

        case K_DEFINE_PM_TIMELINE: 
        case K_END_TIMELINE:
            break; 
 
        case K_HALT: 
            exec_proc (s, ON_HALT);
            break; 

        case K_STOP: 
            if (found (L_EOL)) 
                exec_proc (s, ON_STOP);
            else /* must be a test statement */
                test_statements (clev, t, s);  
            break;

        case K_START:
            if (found (L_EOL))
                {
                s->s_type = PROC_CALL; 
                fill_proc_call (s, F_SET_STOP_RESTART, no_typ, (ARG_LIST *)NULL);
                }
            else /* must be a test statement */
                test_statements (clev, t, s);  
            break;

        case K_OPEN: 
        case K_CLOSE: 
        case K_READ: 
        case K_WRITE:
            if (found (O_LPAREN)) 
                { 
                back_tok (O_LPAREN); 
                sym = lookup (curval.vals.id); 
                parse_proc (sym, s, 0); 
                } 
            else /* not a procedure call */ 
                test_statements (clev, t, s); 
            break;        

        case K_TEST:
            test_block (s); 
            break; 
 
        case K_END_TEST: 
            end_test_block (s);
            break;

        case K_EXECUTE:
        case K_INITIALIZE:
            t1 = get_tok();
            back_tok(t1); 
            if (t1 == O_LPAREN || t1 == L_EOL)
                { 
                sym = lookup(curval.vals.id); 
                parse_proc(sym, s, 800); 
                } 
            else /* not a procedure call */ 
                test_statements(clev, t, s); 
            break;        

        case K_ABORT:
        case K_BEGIN:
        case K_CLEAR:
        case K_CLOCK:
        case K_CONNECT: 
        case K_DEFINE:
        case K_DISABLE:
        case K_DISCARD:
        case K_DISCONNECT:
        case K_DOWNGRADE:
        case K_DUMP:
        case K_ENABLE:
        case K_END:
        case K_GATE:
        case K_GENERATE:
        case K_GET:
        case K_GPIB:
        case K_INTERRUPT:
        case K_LISTEN:
        case K_LOAD:
        case K_LOCK:
        case K_MAP:
        case K_MASK:
        case K_MEASURE: 
        case K_MOVE:
        case K_NULL:
        case K_POLL:
        case K_PREPARE:
        case K_PRESCALE:
        case K_PULSE:
        case K_RESET:
        case K_SEND:
            /* K_SET deleted from this section because of use as the
              first delimter on a declaration line.  */
        case K_STEP:
        case K_STORE:
        case K_TALK:
        case K_UNLOAD: 
        case K_UNMASK: 
        case K_UPGRADE:
        case K_CREATE:
        case K_ADD:
        case K_COMPILE:
        case K_SELECT:
        case K_UFLOW: 
            test_statements (clev, t, s);  
            break;  

        case K_FUNCTION: 
        case K_PROCEDURE:
            parse_routine_def (t, s, 0); 
            break;

        case K_QUEUE:
            {
            if (inside_queue_safe_scope)
                p_error (GEN_ERR_IN_Q_SAFE, "Queue instructions themselves");

            t1 = get_tok(); // Get the procedure name
            sym = lookup (curval.vals.id); 
            check_symbol_def(sym);
            parse_proc (sym, s, IS_Q_SAFE); 
            break;
            }


        case K_MACRO_BEGIN: 
            parse_test_macro_def (s);
            break;    
        case K_BODY:
            if (!s->cont) 
                s->cont = new_stmt("body");
            s->cont->s_type = K_BODY;
            s->cont->prev = s;
            break;
        case K_END_BODY: 
            break;
        case K_MACRO_END:
            break;    
        case K_RETURN: 
            parse_return (s);
            break;        

        //  The following is a complete list of things that can occur as the
        //  first element in a type as in parse_typ.  This list must match the
        //  list in parse_typ in order for all declarations to be legal within
        //  a storage_class -- end_storage_class boundary.

        case K_SET:
            /* Set the STMT_IS_SET flag that indicates that this
             statment begins with the keyword SET */
            s->flags |= STMT_IS_SET;
            /* K_SET is a special case because it also appears as the
              first thing in a set test statement.  In this case,
              check to see if we are currently in a containing block
              otherwise parse as a test statement */
            if (clev == BEGIN_CONST || !block_storage_class(clev))
                {
                test_statements (clev, t, s);  
                break;
                }                                          

         /* If an enclosing block exists, parse as any other type */

        case K_ARRAY:
        case K_STRING:
        case K_LIST:
        case K_GROUP:
        case K_BOOLEAN:
        case K_INTEGER:
        case K_WORD:
        case K_UNSIGNED:
        case K_FLOAT:
        case K_DOUBLE:
        case K_SHORT:
            // Note: Any changes to this block may want to be duplicated in
            // the L_IDENT block, below.
            if (clev != BEGIN_CONST && block_storage_class(clev))
                { 
                s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                back_tok(t);
                p_decl(s,clev,VARIABLE_DECLARATION);
                }
            else
                {
                s->s_type = VARIABLE_DECLARATION;
                s->flags |= STMT_BP;
                }
            break;

        // This case for L_IDENT is to look for various identifiers, such
        // as, "multisite", "pin", "test_method", etc..  These identifiers 
        // only have special meaning in certain contexts.  If they appear 
        // in other contexts, they are treated as regular identifiers.
        case L_IDENT:
            special_id = special_id_tok(curval.vals.id);
            done = NO;
            if (special_id != 0)
                {
                switch (special_id)
                    {
                    case I_PIN:
                    case I_PIN_GROUP:
                        if (clev == BEGIN_CONST)         // Cannot be constant
                            break;
                        // Fall thru

                    case I_MULTISITE:
                        // Parsing start of line, so either has to be in 
                        // block storage or scoped under K_MAIN, ... and 
                        // has STMT_BP error.
                        if (block_storage_class(clev))
                            {
                            s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                            back_tok(t);
                            p_decl(s, clev, VARIABLE_DECLARATION);
                            done = YES;
                            break;
                            }
                        else if (clev == K_MAIN || clev == K_FUNCTION ||
                                 clev == K_PROCEDURE || clev == TMETHOD_MOD_DECL)
                            {
                            s->s_type = VARIABLE_DECLARATION;
                            s->flags |= STMT_BP;
                            done = YES;
                            break;
                            }

                    case I_END_STRUCT:
		      done = (s->scope->s_type == BEGIN_STRUCT);
		      if (done)
			  s->s_type = END_STRUCT;
		      break;
		      
                    case I_ENUM:
                        parse_enum_decl(s);
                        done = YES;
                        break;
    
                    case I_CLASS:
                        s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                        done = parse_tmethod_stmt(s, BEGIN_CLASS, TMETHOD_MOD_DECL);
                        if (!done)
                            done = parse_tmethod_stmt(s, BEGIN_CLASS, BEGIN_PRIVATE);
                        break;
    
                    case I_END_CLASS:
                        done = parse_tmethod_stmt(s, END_CLASS, BEGIN_CLASS);
                        break;
    
                    case I_END_ARGS:
                        done = parse_tmethod_stmt(s, END_ARGS, BEGIN_TMETHOD_ARGS);
                        break;
    
                    case I_TEST_METHOD:
                        done = parse_tmethod_decl(s);
                        break;

                    case I_DISPLAY:
                        done = parse_display_decl(s);
                        break;

                    case I_ALLOCATE:
                        done = parse_allocate(s, YES);
                        break;

                    case I_DEALLOCATE:
                        done = parse_allocate(s, NO);
                        break;

// BOBG: Comment out cases I_RUNTIME and I_FOR_EACH until ready for release
/* 
                    case I_RUNTIME:
                        if (next_token_is_single_dot())
                            {
                            service_name = p_service_name();
                            sym = lookup("!runtime");
                            parse_service_proc(service_name, sym, s);
                            done = YES;
                            }
                        break;

                    case I_FOR_EACH:
                        if (next_tok() == L_IDENT)
                            {
                            s->s_type = K_FOR;  // Treat for-each stmts like K_FOR stmts
                            p_for (s);          // to make incremental compiling easy
                            done = YES;
                            }
                        break;
*/
                    }
                }

            if (done)
                break;
            // else fall thru and handle identifier normally

        default:        
            pos = curval.pos;
            insert = NO;
            s->s_type = O_GETS;
            if (t == L_IDENT)
                {
                if (s->flags & STMT_INTERNAL) 
                    { 
                    if (streq_nc (curval.vals.id, "call")) 
                        {
                        parse_call (s); 
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "or_call"))
                        {
                        parse_or_call (s); 
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "trap")) 
                        {
                        parse_trap (s); 
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "dummy_proc"))
                        {
                        parse_dummy_proc (s);
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "mtp_call")) 
                        {
                        s->s_type = MTP_CALL;
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "internal_enum")) 
                        {
                        parse_enum_decl(s);
                        break; 
                        }
                    else if (streq_nc (curval.vals.id, "internal_struct")) 
                        {
                        parse_struct_decl(s);
                        break; 
                        }
                    }

                // For constants and enum entries, the first thing on the line
                // will be an identifier, so check that the enclosing storage
                // class is BEGIN_CONST or BEGIN_ENUM, otherwise treat it as 
                // an assignment.
                if (clev == BEGIN_CONST)
                    {
                    s->s_type = VARIABLE_DECLARATION;
                    back_tok(t);
                    s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                    p_const(s, clev);
                    break;
                    }
                else if (clev == BEGIN_ENUM)
                    {
                    s->s_type = ENUM_ENTRY;
                    back_tok(t);
                    p_enum_entry(s);
                    break;
                    }

                strcpy (name, curval.vals.id);
                pos = curval.pos;
                sym = NULL;

            if (!sym)
                sym = lookup(name);

            if (inside_queue_safe_scope)       // Special restrictions apply
                {
                if (sym && ((sym->sym_class) == SC_GLOBAL || (sym->sym_class) == SC_STATIC))
                    p_error (GLOBAL_SYM_IN_Q_SAFE, name);
                if (sym && ((sym->sym_class) == SC_CLASS))
                    p_error (CLASS_SYM_IN_Q_SAFE, sym->name);
                if (sym && ((sym->sym_class) == SC_FUNC || (sym->sym_class) == SC_TMETHOD_FUNC))
                    p_error (CALL_NOT_Q_SAFE, name);
                }

            // Handle struct or object declaration within block storage
            if (clev != BEGIN_CONST && block_storage_class(clev))
                { 
                if (sym->sym_class == SC_STRUCT || next_token_is_identifier("object"))
                    { 
                    s->flags |= scope->flags & (STMT_PRIVATE ? STMT_PRIVATE : 0);
                    back_tok(t);
                    p_decl(s, clev, VARIABLE_DECLARATION);
                    break;
                    }
                else if (next_tok() == O_COLON)  // Set s_type for incremental compile;
                    {                            // needed when struct def is fixed.
                    s->s_type = VARIABLE_DECLARATION;
                    s->flags |= STMT_BP;
                    break;
                    }
                }

               /*
               **  Here we are where we can add/check for keywords that are
               **  added outside of the previous realm.  The parser has looked
               **  for its keywords and to see if this exists as a symbol in its
               **  symbol table.  We're now safe to use it as potential syntax.
               **  Let's check to see if this is anything useful.  Tim Rice '98
               */
                if (!(sym->flags & ST_DEFINED))
                    {
                    // pass...
                    if (streq_nc (curval.vals.id, "pass"))
                        {
                        test_statements (clev, K_PASS, s);
                        break;
                        }
                    
                    // test_value...
                    if (streq_nc(curval.vals.id, "test_value"))
                        {
                        PinStmts::parseTestValue(s);
                        break;
                        }
                   // activate [ connection | site ]
                    if (streq_nc(curval.vals.id, "activate"))
                        {
                        if (found_id("connection"))
                            {
                            PinStmts::parseActivateConnection(s, FALSE);
                            break;
                            }
                        else if ((found_id("site")) || (found_id("sites")))
                            {
                            PinStmts::parseActivateSite(s, FALSE);
                            break;
                            }
                        }
                    // deactivate [ connection | site ]
                    if (streq_nc(curval.vals.id, "deactivate"))
                        {
                        if (found_id("connection"))
                            {
                            PinStmts::parseActivateConnection(s, TRUE);
                            break;
                            }
                        else if ((found_id("site")) || (found_id("sites")))
                            {
                            PinStmts::parseActivateSite(s, TRUE);
                            break;
                            }
                        }
                    }

                check_symbol_def(sym);

                // Handle procedures and object service calls before variables
                if (is_proc (sym))
                    {
                    parse_proc (sym, s, 0);
                    }
                else if (is_object_type(sym->typ.base_typ) 
                         && (service_name = p_service_name()))
                    {
                    parse_service_proc(service_name, sym, s);
                    }
                else  // Must be a variable
                    {
                    if (sym->sym_class == SC_CONST) 
                        p_error(CONST_ASSIGN, sym->name);
                    else if (inside_queue_safe_scope && sym->sym_class == SC_PARM) 
                        p_error(Q_SAFE_PROC_IN_ARG_ASSIGN, sym->name);
                    else if (sym->typ.base_typ & ST_TYPE_NAME) 
                        p_error(TYPE_NAME_BAD_POS, get_type_name(sym->typ));

                    s->s_type = O_GETS;

                    lval = &s->typ.gets_val.l_value;
                    lval->sym = sym; 
                    lval->typ = lval->sym->typ;

                    if (sym->typ.base_typ & ST_CONST)
                        {
                        if (is_string_type(sym->typ.base_typ))
                            p_error(OBJECT_CANT_BE_LVAL, sym->name);
                        }

                    // Handle objects, structs, and indexing 
                    if (is_object_type(sym->typ.base_typ))
                        { 
                        t_expr = p_object(sym, sym->name, pos);
                        memcpy(&s->typ.gets_val.l_value, &t_expr->value.vals.lval, sizeof(LVAL));
                        } 
                    else if (is_struct_type(sym->typ.base_typ))
                        { 
                        t_expr = p_struct(sym, sym->name, pos, YES);
                        lval->sym = t_expr->value.vals.lval.sym;
                        lval->offset = t_expr->value.vals.lval.offset;
                        memcpy(&lval->typ, &lval->sym->typ, sizeof(TDEF));
                        if (is_struct_type(lval->sym->typ.base_typ))
                            p_error(STRUCT_ASSIGN, lval->sym->name);
                        } 
                    else if ((t = get_tok()) == O_LBRACK) 
                        { 
                        need_rbrack = YES;
                        if (!(lval->typ.dim || is_string_type(sym->typ.base_typ) || is_list_type(sym->typ.base_typ)))
                            {
                            p_error_pos(NOT_ARRAY_LIST_STRING, pos, sym->name);
                            }

                        if (lval->typ.dim)
                            array_index (lval);
                        else
                            back_tok(t);

                        if (is_string_type(sym->typ.base_typ))
                            {
                            if ((t = get_tok()) == O_COMMA || t == O_LBRACK)
                                {
                                insert = 1;
                                if (is_conformant_struct(left_sym))
                                    {
                                    get_right_name(sym->name, name);
                                    gsym_sym = left_sym->gsym->get_sym();
                                    sprintf(id, "!%s.%s", gsym_sym->name, name);
                                    field_sym = lookup(id);
                                    if (field_sym && (field_sym->flags & ST_GLBTAB) && inside_queue_safe_scope)
                                        p_error (GLOBAL_SYM_IN_Q_SAFE, id);

                                    field_sym->left_sym = left_sym;
                                    }
                                t_expr = cast_expression(integer_typ,
                                                         get_expr(int_typ,DEFAULT_TC),
                                                         CAST_NUMERIC);
                                s->s_type = PROC_CALL; 
                                need_rbrack = YES;
                                }
                            else
                                back_tok(t);
                            }
                        else if (is_list_type(sym->typ.base_typ))
                            {
                            if ((t = get_tok()) == O_COMMA || t == O_LBRACK)
                                {       
                                insert = 2;

                                t_expr = cast_expression(integer_typ,
                                                         get_expr(int_typ,DEFAULT_TC),
                                                         CAST_NUMERIC);
                                s->s_type = PROC_CALL;                 
                                if (simple_type(sym->typ.base_typ) == ST_PIN_LIST)
                                    lval->typ = pin_typ;
                                else
                                    lval->typ = word_typ;
                                need_rbrack = YES;
                                }
                            else
                                back_tok(t);
                            }
                        if (need_rbrack)
                            need(O_RBRACK); 
                        }                        
                    else 
                        back_tok(t); 

                    need(O_GETS);

                    // <object_var> = create_object(...) and 
                    // <object_var> = get_unique_object(...) need 
                    // special handling.

                    if (is_object_type(sym->typ.base_typ) && object_constructor())
                        {
                        parse_object_constructor(sym);
                        }
                    else
                        {
                        s->typ.gets_val.gets_expr = get_expr(lval->typ, DEFAULT_TC + SCALAR); 
    
                        if (insert == 1)      
                            {
                            bif_call = fill_func_call(F_INSERT_STRING, p_insert_string,
                                                      0, pos, 3, (CAST_OK E_TERM *)lval, 
                                                      t_expr, s->typ.gets_val.gets_expr); 
                            s->typ.proc = *(bif_call->value.vals.func);
                            }
                        else if (insert == 2)
                            {
                            bif_call = fill_func_call(F_INSERT_LIST, p_insert_list,
                                                      type_of_list(sym->typ.base_typ), 
                                                      pos, 3, (CAST_OK E_TERM *)lval, 
                                                      t_expr, s->typ.gets_val.gets_expr);
                            s->typ.proc = *(bif_call->value.vals.func);
                            }
                        }

                    } 
                } // if (t == L_IDENT)
            else 
                { 
                s->s_type = K_ERROR;
                p_error_str (UNKNOWN_STMT, cur_lex_txt(t));
                }
        }

    need(L_EOL);
    s->symbols = syms_used;

    /* Make sure ALL symbols used by 's' point to it for re-linking data */
    if (syms_used)
        {
        for (sl = syms_used; sl; sl = sl->next)
            sl->sym->used = add_ptrlist (sl->sym->used,(BYTE *) s);
        }

    *stype = s->s_type; 
    *error = YES; 
    error_pos = 0;

    /*restore the old signal handler*/ 
    signal (SIGFPE, old_sig);

    /*check for bad position*/
    status = level_check (clev, s, error_text); 
    if (status) 
        {
        s->status = status;
        return; 
        }

    *error = NO; 
    } 
 

/*-h-   VOID exec_proc (s, proc_num) 
 * 
 *      STMT        *s          - statement to fill with the exec proc call 
 *      COUNT       proc_num    - procedure number to execute
 * 
 *      Exec_proc calls the built-in function F_EXEC_PROC with the 
 *      specified procedure number as a word argument.  F_EXEC_PROC 
 *      unwinds the stack and restarts the program starting at 
 *      the specified procedure number.  The procedure should 
 *      always be one of the internal procedures (see internal.c) 
 */

VOID exec_proc (STMT *s, COUNT proc_num_arg)
    {

    PROC        *proc;
    ARG_LIST    *arg;

    s->s_type = PROC_CALL;
    proc = &(s->typ.proc); 
    proc->typ.base_typ = 0; 
    proc->typ.dim = (DIM_LIST *)NULL;
    proc->proc_no = F_EXEC_PROC; 

    arg = proc->args = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
    arg->is_xpr = YES; 
    arg->arg.xpr = fill_int_expr (ST_WORD, proc_num_arg);
    }

/*-h-   COUNT level_check (clev, s, error_text) 
 * 
 *      LEX_VAL     clev        - enclosing level 
 *      STMT        *s          - the current statement 
 *      TEXT        *error_text - text of error message
 * 
 *      Level check checks to see if stype is valid inside of 
 *      clev.  The error number is returned if it is not valid, 
 *      0 indicates no error. 
 * 
 *      Checks only for executable versus non-executable statements 
 *      does not concern itself with block statement nesting.  
 */ 
 
COUNT level_check (LEX_VAL clev, STMT *s, TEXT *error_text_arg)
    { 
    LEX_VAL stype;

    switch (stype= s->s_type) 
        {    
        case K_PROCEDURE: 
        case K_FUNCTION:
            if (clev == X_PROC)
                return (NO_ERROR);   
            else if (clev != K_MAIN && clev != TMETHOD_MOD_DECL)
                {
                strcpy (error_text_arg, err_msg (PROC_IN_PROC));
                return (PROC_IN_PROC);
                }
            break;
            
        case K_BODY: 
            if ((clev == K_PROCEDURE) || (clev == K_FUNCTION)) 
                return (NO_ERROR); 
            break;
 
        case L_EOL: 
            return (NO_ERROR); 

        case CAD_MOD_DECL:
        case TMETHOD_MOD_DECL:
            if (clev == K_MAIN)
                return(NO_ERROR);
            break;

        case DISPLAY_DIRECTIVE:
            if (clev == BEGIN_TMETHOD_ARGS)
                return NO_ERROR;
            else 
                {
                strcpy(error_text_arg, err_msg(NOT_IN_TMETHOD_ARGS));
                return NOT_IN_TMETHOD_ARGS;
                }

        case BEGIN_CLASS:
            if (clev == BEGIN_PRIVATE)
                return NO_ERROR;
            // Fall thru

        case TMETHOD_PHASE_DEF:
        case BEGIN_TMETHOD_ARGS:
            if (clev == TMETHOD_MOD_DECL)
                return NO_ERROR;
            else 
                {
                strcpy(error_text_arg, err_msg(NOT_IN_TMETHOD_MOD));
                return NOT_IN_TMETHOD_MOD;
                }

        case USE_HDWR: 
        case USE_MODULE:
            if (clev == K_MAIN || clev == CAD_MOD_DECL || 
                clev == TMETHOD_MOD_DECL) 
                return (NO_ERROR);
            break;

    //
    // Variable Declarations:
    //
/*
 The begin blocks can occur at any location valid for other types of declarations
 except that they are not allowed to be nested
*/
        case BEGIN_PRIVATE:
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) || 
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) )
                return (NO_ERROR); 
              break;

        case K_END_PRIVATE:
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) || 
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) ||
                (clev == BEGIN_PRIVATE))
                return (NO_ERROR); 
              break;

        case BEGIN_LOCAL:
            if (clev == K_PROCEDURE || clev == K_FUNCTION || exec_scope(clev))
                return(NO_ERROR);
            break;

        case BEGIN_CONST: 
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) ||
                (clev == TMETHOD_MOD_DECL) ||
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) || 
                (clev == BEGIN_PRIVATE) ||
                exec_scope(clev))
                return (NO_ERROR); 
            break;

        case BEGIN_GLOBAL:
        case BEGIN_STATIC:
            if (exec_scope(clev))
                return (NO_ERROR); 
            // Fall thru

        case BEGIN_MODE:
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) || 
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION)  || 
                (clev == BEGIN_PRIVATE))
                return (NO_ERROR); 
            break;

        case BEGIN_ENUM:    // Currently, have strong restrictions.
        case BEGIN_STRUCT:  // Later can loosen restrictions.
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) || 
                (clev == TMETHOD_MOD_DECL))
                return (NO_ERROR); 
            break;

        case ENUM_ENTRY:
            if (clev == BEGIN_ENUM)
                return (NO_ERROR); 
            break;

        // End of storage class blocks must match with begin storage
        // class, but they are valid everywhere declarations are valid.
        // This is in order to give "Unmatched multi-line statement" error
        // message instead of illegal position message.
        case K_END_STATIC:
        case K_END_GLOBAL:
        case K_END_CONST:
        case END_ARGS:
        case END_CLASS:
        case K_END_ENUM:
        case END_STRUCT:
            if (exec_scope(clev))
                return (NO_ERROR); 
            // Fall thru

        case K_END_MODE:
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) ||
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) ||
                block_storage_class(clev))
                return (NO_ERROR); 
            break;

        case K_END_LOCAL:
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) ||
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) ||
                block_storage_class(clev) || exec_scope(clev))
                return (NO_ERROR); 
            break;

        // Inline declarations:
            
        case K_CONST: 
            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) || 
                (clev == TMETHOD_MOD_DECL) ||
                (clev == BEGIN_PRIVATE) || 
                (clev == BEGIN_TMETHOD_ARGS) || exec_scope(clev))
                return (NO_ERROR);                               
            break;

        case CONST_STRUCT_FIELD: 
            if (clev == BEGIN_STRUCT)
                return (NO_ERROR);                               
            break;

        case K_GLOBAL: 
        case K_STATIC:
            if (exec_scope(clev))
                return (NO_ERROR); 
            // Fall thru

        case K_MODE:
            // Other storage class declarations are not allowed within a block
            // storage class declaration, but it is simply an illegal position error,
            // not another sort of statement error.

            if ((clev == K_MAIN) || (clev == CAD_MOD_DECL) ||
                (clev == TMETHOD_MOD_DECL) || 
                (clev == K_PROCEDURE) || (clev == K_FUNCTION) || 
                (clev == BEGIN_PRIVATE))
                return (NO_ERROR); 
            break;

        case K_IN: 
        case K_IN_OUT: 
        case K_OUT: 
            if ((clev == K_PROCEDURE) || (clev == K_FUNCTION) || (clev == BEGIN_TMETHOD_ARGS))
                return (NO_ERROR); 
            break;

        case K_LOCAL:                                             
            if ((clev == K_PROCEDURE) || (clev == K_FUNCTION) || exec_scope(clev)) 
                return (NO_ERROR); 
            break;
                      
/* for variable declarations, the error must not be only a positional
   one, it must be detected and reported as a syntax error so that no
   symbol table entry gets made.  This is because there is no way to
   declare something in the symbol table without a storage class.
   Also, incorrect code will get generated for references to these
   variables that are "classless".  A class could be assumed, but if
   the line is made correct by an enclosing scope, trouble would
   occur.  This entry exists solely for the use of compound_check in
   determining the validity of a declaration.  */
        case VARIABLE_DECLARATION:
            if (block_storage_class(clev)) 
                return (NO_ERROR); 
            break;
            
        case K_AT: 
        case K_WAIT: 
            if (clev == K_DEFINE_PM_TIMELINE) 
                return (NO_ERROR); 
            break;
 
        case K_END_TIMELINE: 
            if ((clev == K_DEFINE_PM_TIMELINE) || exec_scope(clev))        
                return (NO_ERROR); 
            break; 
             
        case AP_WRITE:
            if (!(s->flags & STMT_IS_SET))
                if (exec_scope(clev))
                    return(NO_ERROR);
                else 
                    break;
            if (block_storage_class(clev) || exec_scope(clev))
                return(NO_ERROR);
            break;

/* O_GETS and K_SET statements are now legal in exec_scope or in
   block_storage_class, because these statements will get re-compiled
   as variable declarations when the proper scope exists.*/

/* O_GETS are only legal in constant declaration blocks */

        case O_GETS:
            if (clev == BEGIN_CONST || exec_scope(clev))
                return(NO_ERROR);
            break;

        case K_MACRO_BEGIN:
        case K_MACRO_END:
            return(NO_ERROR);

        default:  /* executable statements */ 
            if (exec_scope(clev))        
                return (NO_ERROR); 
            break; 
        } 
 
    sprintf (error_text_arg, err_msg(BAD_STMT_POSITION), lex_txt (stype));            
    return (BAD_STMT_POSITION); 
    }

/*-h-   BOOL block_storage_class (stype) 
 * 
 *      LEX_VAL     stype       - statement type 
 * 
 *      block_storage_class returns YES if stype is a valid storage 
 *      block delimiter
 */ 
 
BOOL block_storage_class (LEX_VAL stype)
    { 
    switch (stype)
        { 
        case BEGIN_CONST:
        case BEGIN_GLOBAL:
        case BEGIN_LOCAL:
        case BEGIN_STATIC:
        case BEGIN_MODE:
        case BEGIN_TMETHOD_ARGS:
        case BEGIN_CLASS:
        case BEGIN_ENUM:
        case BEGIN_STRUCT:
            return (YES); 
 
        default: 
            return (NO); 
        } 
    }

/*-h-   BOOL storage_class (stype) 
 * 
 *      LEX_VAL     stype       - statement type 
 * 
 *      Storage_class returns YES if stype is a valid storage 
 *      class. 
 */ 
 
BOOL storage_class (LEX_VAL stype)
    { 
    switch (stype)
        { 
        case K_CONST: 
        case K_GLOBAL: 
        case K_STATIC: 
        case K_MODE:
        case K_LOCAL: 
        case K_IN: 
        case K_OUT: 
        case K_IN_OUT: 
            return (YES); 
 
        default: 
            return (NO); 
        } 
    }

/*-h-   BOOL executable_stmt (stype) 
 * 
 *      LEX_VAL     stype       - statement type 
 * 
 *      Executable_stmt returns YES if stype is an executable 
 *      statement (ie valid in a procedure body). 
 */ 
 
BOOL executable_stmt (LEX_VAL stype)
    { 
    switch (stype) 
        { 
        case K_IF: 
        case K_ELSEIF: 
        case K_ELSE:
        case K_END_IF:
        case K_WHILE: 
        case K_END_WHILE:
        case K_TEST:
        case K_END_TEST:
        case K_FOR: 
        case K_END_FOR:
        case O_GETS:
        case AP_WRITE: 
        case AP_READ: 
        case PROC_CALL: 
        case USER_QUEUE_CALL: 
        case USER_PROC_CALL: 
            return (YES); 

        default: 
            return (NO); 
        } 
    } 

/*-h-   BOOL parameter_decl (stype) 
 * 
 *      LEX_VAL     stype       - statement type 
 * 
 *      Parameter_decl returns YES if stype is a parameter 
 *      declaration, NO otherwise 
 */ 
 
BOOL parameter_decl (LEX_VAL stype)
    { 
    return ((stype == K_IN) || (stype == K_OUT) || (stype == K_IN_OUT));
    } 
