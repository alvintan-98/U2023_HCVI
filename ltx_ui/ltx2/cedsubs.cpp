/* 
 * cedsubs.cxx - Common routines to editor backend and compiler front end
 *
 *          Copyright 1988 - 1991, LTX Corporation
 *
 * Revision History:
 *
 *  02-03-14    phud    Changed new_stmt (const TEXT *txt, void *component)
 *                      to new_stmt (const TEXT *txt, Component *component)
 *  97-01-15    bobg    SPR 9741: In dispose_stmt(): If stmt being disposed
 *                         is cur_stmt, set cur_stmt to NULL.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  10-11-94    jhp     Added a global boolean named debug_pf_force_stdout
 *                      that will force debug printouts to standard out
 *                      rather than to the transcript pad.  This makes
 *                      debugging easier because the transcript pad doesn't
 *                      always keep up when you're in the C debugger.  
 *                      Currently the only way to set this is from the 
 *                      debugger.
 *  NDG     16-apr-90   Added signal error handlers used by the compiler
 */

#include <util/ltx_trans_path.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <string.h>      
 
#include "include/calendar.hxx"
#include "include/cedsubs.h"
#include "include/ltx_std.h" 
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/util.h"
#include "include/heap.h"
#include "include/globals.h"
#include "include/cmanag.h"
#include "include/statement.h"
#include "include/panic.h"
#include "include/edsubs.h"
#include "include/gdmp_lib.h"
#include "include/gen.h"
#include "editor/component.hxx"

EXPORT FILE *debug_pf_file_ptr = NULL;
EXPORT BOOL debug_pf_force_stdout = NO;


/*-h VOID debug_pf(TEXT *format, ...)
 * 
 *   Prints a printf type statement to a file, to led's transcript pad, 
 *   or to stdout.  To print to a file, debug_pf_file_ptr must be set to 
 *   the file's FILE pointer.
 * 
 *   Calls led_print (editor/ifsubs.cxx) which checks 2 globals: 
 *   startup and write_to_pad.  led_print writes to output pad 
 *   if (!startup && write_to_pad).  Otherwise, it writes to stdout.  
 *   write_to_pad is set to YES in editor/editor_if.cxx/main after output 
 *   pad is initialized.  This doesn't happen in batch mode.
 *   To force a write to stdout, it is necessary to call printf directly.
*/

VOID debug_pf(const TEXT *format, ...)
    { 
    static TEXT output_str[MAX_LINE_SIZE];

    va_list arg_p;
    va_start(arg_p, format);
    vsprintf (output_str, format, arg_p);
    va_end(arg_p);      

    if (debug_pf_force_stdout)
        printf ("%s", output_str);
    else if (debug_pf_file_ptr)
        fprintf (debug_pf_file_ptr, "%s", output_str);
    else
        led_print ("%s", output_str);
    }


/*-h- VOID signal_compiler_err_handler (sig)
 ********************************************************************************
 *                                                                              
 *                           SIGNAL_ERR_HANDLER
 *                                                                              
 *          This routine handles unix signals 
 *          This routine does NOT return to its caller. sig is implicitly passed
 *           by signal
 *...............................................................................
 */
void signal_compiler_err_handler (int sig)
    {
    TEXT  generic_str[MAX_PNAME];

    /* reset for next interrupt */
    signal (sig, signal_compiler_err_handler);
        
    /* disable signal caught (prevent infinite loops) 
     * signal (sig, SIG_IGN);      
     */

    if (debug_signals || debug_stmt) 
        {
        debug_pf ("COMPILER : While compiling line `%s'\n", cur_s->txt );
        debug_pf ("COMPILER : Caught target program signal: (%s)\n", signal_names[sig]);
        }

    switch (sig)
        { 
        case SIGFPE:  
            sprintf(generic_str, "Caught target program signal: (%s)\n", signal_names[sig]); 
            p_error(GENERIC, generic_str, "", "", "");
            break;

        default:
            break;
        }
    }


/*-h-   STMT *insert_stmt (scope, cs, s) 
 * 
 *      STMT    *scope      - pointer to the outer scope for this 
 *                            statement 
 *      STMT    *cs         - pointer to statement that will preceed
 *                            the inserted statement 
 *      STMT    *s          - statement to insert 
 * 
 *      Inserts statement s immediately after statement cs.  The 
 *      scope of s is set to scope, returns a pointer to s
 */ 

STMT *insert_stmt (STMT *scope, STMT *cs, STMT *s)
    { 
    s->scope = scope; 
    s->prev = cs; 
    s->next = cs->next; 
    cs->next->prev = s; 
    cs->next = s; 
    return (s);
    }     
 

/*-h-   VOID init_sq (top_s, bot_s, cur_s) 
 * 
 *      STMT    **top_s     - pointer to top of statement queue 
 *      STMT    **bot_s     - pointer to bottom of statement queue 
 *      STMT    **cur_s     - pointer to current statement 
 * 
 *      Initializes top_s, bot_s and cur_s to an empty file.  top_s 
 *      and bot_s always exist -- they are fake statements for the 
 *      convenience of the editor 
 */ 
 
VOID init_sq (STMT **ptop_s, STMT **pbot_s, STMT **pcur_s) 
    { 
    *ptop_s = new_stmt ("top of file"); 
    *pbot_s = new_stmt ("bottom of file"); 
    (*ptop_s)->next = *pbot_s; 
    (*pbot_s)->prev = *ptop_s; 
    (*ptop_s)->s_type = K_MAIN; 
    (*pbot_s)->s_type = L_EOF;
    *pcur_s = *ptop_s; 
    } 
 

/*-h-   STMT *new_stmt()
 * 
 *      Allocate a new statement and zero it.
 */

STMT *new_stmt()
    { 
    STMT *s = (STMT *) malloc(sizeof(STMT));
    memset(s, 0, sizeof(STMT));
    return s;
    }


/*-h-   STMT *new_stmt (txt, component)
 * 
 *      const TEXT  *txt  - the text that comprises the statement 
 *      VOID  *component  - New statement's associated macro com-
 *                          ponent.  NULL if none.
 *
 *      Allocate a new statement with the specified text and macro
 *      component.
 */

STMT *new_stmt (const TEXT *txt, Component *component /* = NULL */)
    { 
    STMT *s = new_stmt();

    s->txt  = (TEXT *) malloc(strlen(txt) + 1);
    strcpy(s->txt, txt);
    s->macro_component = component;

    return s;
    }


/*-h-   VOID dispose_stmt (s)
 * 
 *      STMT    *s      - statement whose memory is to be freed up 
 * 
 *      Returns "all" of the memory used by s back to the heap 
 */ 
 
VOID dispose_stmt (STMT *s)
    { 
    dispose_stmt_ptrs (s);
    if (s == cur_stmt)
        cur_stmt = NULL;
    if (s)
        free(s);
    }


/*-h-   VOID dispose_stmt_ptrs (s) 
 * 
 *      STMT    *s      - statement whose pointers are to be freed up 
 * 
 *      Returns "all" of the memory used by s, but not s itself back 
 *      to the heap 
 */ 
 
VOID dispose_stmt_ptrs (STMT *s)
    {
    if (s->txt)
        free(s->txt);
    } 

 
/*-h-   VOID free_stmt_list (sl) 
 * 
 *      STMT_LIST       *sl     - statement list to free up 
 * 
 *      Free_stmt_list frees up the statement list.  It does NOT 
 *      free the actual statements themselves. 
 */ 
 
VOID free_stmt_list (STMT_LIST *sl)
    { 

    STMT_LIST   *nsl;

    while (sl) 
        { 
        nsl = sl->next; 
        lfree( ((TEXT *)sl) );
        sl = nsl; 
        } 
    }        

/*-h-   LEX_VAL *s_begins (typ) 
 * 
 *      LEX_VAL     typ     - the type of closing statement 
 *                           
 *      Returns the matching type of opening statement for 
 *      the specified type of closing statement 
 */ 
 
LEX_VAL *s_begins (LEX_VAL typ)
    { 
    switch (typ)  
        { 
        case K_END_PRIVATE:             return private_begin;                    
        case K_END_STATIC:              return static_begin;                    
        case K_END_GLOBAL:              return global_begin;
        case K_END_CONST:               return const_begin;  
        case K_END_MODE:                return mode_begin;
        case K_END_LOCAL:               return local_begin;
        case K_END_FOR:                 return for_begin; 
        case K_END_WHILE:               return while_begin; 
        case K_END_IF:                  return if_begin; 
        case K_ELSEIF:                  return elseif_begin; 
        case K_ELSE:                    return else_begin; 
        case K_BODY:                    return body_begin; 
        case K_END_BODY:                return end_body_begin;
        case K_END_TIMELINE:            return end_timeline_begin;
        case K_END_TEST:                return end_test_begin;
        case END_ARGS:                  return tmethod_args_begin;
        case END_CLASS:                 return class_begin;
        case K_END_ENUM:                return enum_begin;
        case END_STRUCT:                return struct_begin;

        default:                        
            panic("unknown type (s_begins): %d", typ);
        } 
    return private_begin; 
    }
 
 
/*-h-   STMT_LIST *add_stmt_list (list, stmt) 
 * 
 *      STMT_LIST   *sym    - list to add to 
 *      STMT        *stmt   - statement to add 
 * 
 *      Adds stmt to the list, Returns a pointer to the list  
 */ 
 
STMT_LIST *add_stmt_list (STMT_LIST *list, STMT *stmt)
    { 
    STMT_LIST *s; 
 
  /*make sure the statement isn't already in the list*/ 
    for (s = list; s; s = s->next) {
        if (s->s == stmt) return (list); 
    }
 
  /*add the statement to the list*/ 
    s = (STMT_LIST *) malloc(sizeof(STMT_LIST)); 
    s->s = stmt; 
    s->next = list; 
    return (s); 
    } 


/*-h-   STMT_LIST *del_stmt_list (list, stmt) 
 * 
 *      STMT_LIST   *list       - List to delete from
 *      STMT        *stmt       - statement to delete 
 * 
 *      Deletes stmt from the list  
 */ 

STMT_LIST *del_stmt_list (STMT_LIST *list, STMT *stmt)
    { 
    STMT_LIST   *s, *last;

  /*find the statement and delete it*/  
    for (last = (STMT_LIST *)NULL, s = list; s; last = s, s = s->next) { 
        if (s->s == stmt) {
            if (last == NULL) list = list->next; 
            else last->next = s->next; 
        lfree((TEXT *)s);
        } 
    }
 
    return (list);
    }     


/*-h-   SYM_LIST *del_sym_list (list, sym) 
 * 
 *      SYM_LIST    *list       - List to delete from
 *      SYMBOL      *sym        - symbol to delete 
 * 
 *      Deletes sym from the list, sym can appear only once
 */ 
 
SYM_LIST *del_sym_list (SYM_LIST *list, SYMBOL *sym)
    { 
    SYM_LIST   *s, *last;

  /*find the statement and delete it*/  
    for (last = (SYM_LIST *)NULL, s = list; s; last = s, s = s->next)  
        if (s->sym == sym)
            {            
            if (last == NULL)  
                list = list->next; 
            else  
                last->next = s->next; 
            lfree((TEXT *)s);
            break;
            } 
 
    return (list);
    }     
 
/*-h-   SYM_LIST *add_symbol_list (list, sym) 
 * 
 *      SYM_LIST    *list    - list to add to 
 *      SYMBOL      *sym     - symbol to add 
 * 
 *      Adds sym to the list.  Returns a pointer to the list. 
 *      NOTE: This function is used to produce lists, whose first element is
 *            at the end of the list.  For example, in "decs.cxx", we have:
 *              pinfo->proc.parms = add_symbol_list (pinfo->proc.parms, p);
 *            Symbol p is placed at the front of the pinfo->proc.parms list, 
 *            in front of the elements that were previously added.
 */ 
 
SYM_LIST *add_symbol_list (SYM_LIST *list, SYMBOL *sym)
    { 
    SYM_LIST *l; 
 
  /*make sure symbol isn't already in the list*/ 
    for (l = list; l; l = l->next) 
        if (l->sym == sym)  
            return (list); 
 
  /*add symbol to the list*/ 
    l = (SYM_LIST *) malloc(sizeof(SYM_LIST)); 
    l->sym = sym; 
    l->next = list; 
    return (l); 
    } 
 

/*-h-   VOID free_sym_list(SYM_LIST *symlist)
 * 
 *      SYM_LIST       *symlist     - symbol list to free 
 * 
 *      Frees the symbol list.  Does not free symbols because they should
 *      stay in the symbol table.  
 */ 
 
VOID free_sym_list(SYM_LIST *symlist)
{ 
    SYM_LIST *next;

    for (SYM_LIST *p = symlist; p; p = next)
        {
        next = p->next;
        lfree(p);
        }
}


/*-h-   BOOL is_proc(SYMBOL *sym)
 *
 *      SYMBOL   *sym - symbol 
 *
 *      Returns YES if a symbol is some kind of procedure
 *      (either a BIF, an SBIF, a user routine, or a user test method routine).
 */

BOOL is_proc(SYMBOL *sym)
    {
    SYMCLASS sym_class = sym->sym_class;
    
    return (sym_class == SC_BIF || sym_class == SC_SBIF ||
            sym_class == SC_QS_FUNC  ||
            sym_class == SC_FUNC || sym_class == SC_TMETHOD_FUNC);
    }

 
/*-h-   VOID print_time (const char *fmt, ...)
 *
 *      Prints out the time followed by the specified information.
 *      The time is specified down to the nearest msec.  It also
 *      prints out the difference (in msecs) since the last
 *      call
 */

VOID print_time(const char *fmt, ...)
    { 
    PRIVATE Calendar	calLast;
    Calendar	    	calNow;
    TEXT                szMsg [MAX_LINE_SIZE];
    va_list 	    	ap;
	
    va_start(ap, fmt);
    vsprintf (szMsg, fmt, ap);
    va_end(ap);      
	
    led_print ("%s %s", calNow.get_string ("%H:%M:%S"), szMsg);
    calLast.set ();
}


/*-h-   void dump_stmt_list (list) 
 * 
 *      STMT_LIST   *list    - list to dump
 * 
 *      Prints stmt list.
 */ 
 
void dump_stmt_list (STMT_LIST *list)
{ 
    printf("DUMP stmt_list %8lx\n", (long)list);
    for (STMT_LIST *p = list; p; p = p->next) 
        {
        char *txt = p->s->txt;
        printf("    %8lx:  '%s'\n", (long)&(p->s), (txt ? txt : "(nil)"));
        }
} 


/*-h-   void dump_sym_list(const char *msg, SYM_LIST *list)
 * 
 *      TEXT      *msg   - message to print before dump
 *      SYM_LIST  *list  - list to dump
 * 
 *      Dumps sym list.
 */ 
 
void dump_sym_list(const char *msg, SYM_LIST *list)
{ 
    printf("%s\n", msg);
    for (SYM_LIST *p = list; p; p = p->next) 
        {
        if (p->sym)
            {
            char *name = p->sym->name;
            printf("    %8lx: (sym=%lx) %3ld flags=%x '%s'\n",
                   (long)p, 
                   (long)(p->sym), p->sym->offset, p->sym->flags, (name ? name : "(nil)"));
            }
        }
} 

 
/*-h-   void dump_stmt_sym_list(const char *msg, STMT_SYM_LIST *list, LWORD flags)
 * 
 *      TEXT           *msg   - message to print before dump
 *      STMT_SYM_LIST  *list  - list to dump
 *      LWORD          flags  - DUMP_STMT, DUMP_SYM
 * 
 *      Dump stmt-sym list.
 */ 
 
void dump_stmt_sym_list(const char *msg, STMT_SYM_LIST *list, LWORD flags)
{ 
    printf("%s\n", msg);
    for (STMT_SYM_LIST *p = list; p; p = p->next) 
        {
        if (!p->sym)
            continue;

        if (flags & DUMP_STMT)
            {
            char *txt = p->stmt->txt;
            printf("  %8lx: prev = %lx, next = %lx\n",
                   (long)p, (long)(p->prev), (long)(p->next));
            printf("            stmt = '%s' (%lx)\n",
                   (txt ? txt : "(nil)"), (long)(p->stmt));
            }

        if (flags & DUMP_SYM)
            {
            char *name = p->sym->name;
            printf("            sym  = '%s' (%lx) off=%3ld flags=%x sym_class=%d\n",
                   (name ? name : "(nil)"),
                   (long)(p->sym), 
                   p->sym->offset, 
                   p->sym->flags, 
                   p->sym->sym_class); 
            if (p->sym->dinit)
                   dump_dinit(p->sym->dinit);
            }
        }
} 
