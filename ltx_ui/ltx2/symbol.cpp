/*  Symbol.c    -- Symbol table functions for Cadence
 *
 *          Copyright 1983 - 1991, LTX Corporation
 *
 *  Revision History (Most recent first)
 *
 *  02-06-10    phu     Modified internal_syms to be SYMBOL_LL data type.
 *  02-03-14    phud    Changed set_proc_symtab ( void * ) to
 *                      set_proc_symtab ( PROC_INFO * )
 *  02-03-11    phud    Added CAST_OK to PROC_INFO * pointer conversion.
 *  02-03-11    phud    Fixed (HASHTAB *) pointer casts at various places.
 *  02-03-11    phud    Used dynamic_cast to downcast class pointers.
 *  99-10-21    wbm     Rework BLTIN_CONFLICT as a warning condition
 *  JTM     16-JUN-88   Changed declaration of sym->name to be array [1] of char
 *                      for the debugger
 */

#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include <string.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/cedsubs.h"
#include "include/dseg.h"
#include "include/ltx2.h"
#include "include/ftab.h"
#include "include/ltx2_error.h"
#include "include/heap.h"
#include "include/statement.h"
#include "include/func_tab.h"
#include "include/decs.h"
#include "include/edsubs.h"
#include "include/subs.h"
#include "include/ll.h"
#include "include/panic.h"
#include "include/cmanag.h"
#include "include/edsym.h"
#include "include/conf.h"
#include "include/gsym.hxx"
#include "include/stat_disp_sup.h"
#include "mtplib/evx_typedefs.hxx"
#include "tr_typedefs.h"
#include "include/ptrlist.h"
#include "include/decs.h"
#include "include/services.hxx"

EXPORT VAL     curval = {0, 0};

EXPORT HASHTAB   *global_hash   = NULL;  /* current global symbol table */
EXPORT HASHTAB   *local_hash    = NULL;  /* current procedure symbol table */
EXPORT SYMBOL_LL *internal_syms = NULL;  /* list of internal symbols */
    
EXPORT  LWORD   bltin_dseg_size = 0;   /* size of dseg allocated by bltin symbols */

PRIVATE HASHTAB bltin_hash = {NULL};    /* builtin symbol table */
EXPORT  HASHTAB service_hash = {NULL};  /* enVision object service symbol table */

SYMBOL *install (HASHTAB *tab, const char *s, COUNT n);
SYMBOL *search_tab (HASHTAB *tab, const char  *s);
SYMBOL *ordered_search_tab (HASHTAB *tab, TEXT *s);

PRIVATE SYMBOL  **hash (HASHTAB *tab, const char *s);
PRIVATE VOID    install_sym (HASHTAB *tab, SYMBOL *sp); 
PRIVATE VOID    ordered_install_sym (HASHTAB *tab, SYMBOL *sym);

PRIVATE TEXT    TR_NO_INT_sym[80];
PRIVATE TEXT    TR_NO_FLOAT_sym[80];
PRIVATE TEXT    BAD_FLOAT_NUMBER_sym[80];
PRIVATE TEXT    EV_MIN_CONSTRAINT_sym[80];
PRIVATE TEXT    EV_MAX_CONSTRAINT_sym[80];

PRIVATE TEXT    MAX_LOGIC_PINS_sym[80];
PRIVATE TEXT    MAX_DIGITAL_PINS_sym[80];

PRIVATE TEXT    MAX_SITES_sym[80];
PRIVATE TEXT    MAX_STRING_sym[80];

PRIVATE const char    *predeclared_syms[] = { 

    TR_NO_INT_sym,
    TR_NO_FLOAT_sym,
    BAD_FLOAT_NUMBER_sym,
    EV_MIN_CONSTRAINT_sym,
    EV_MAX_CONSTRAINT_sym,

    MAX_LOGIC_PINS_sym,
    MAX_DIGITAL_PINS_sym,

    MAX_SITES_sym,
    MAX_STRING_sym,

    " ", // makes dump_internal_syms look cleaner

    // these should be removed when full enum support is added
    "-- from tm_rslt",
    "const FAIL           = 0",
    "const PASS           = 1",
    "const DUT_SETUP_FAIL = 2",
    "const PARAM_FAIL     = 3",
    "const SEARCH_FAIL    = 4",
    "const TIME_OUT_FAIL  = 5",
    "const NO_TEST        = 6",
    "const REPAIRABLE     = 7",
    "const FLOW_SIM_OFF   = 8",
    "const RANDOM_PASS_25 = 9",
    "const RANDOM_PASS_50 = 10",
    "const RANDOM_PASS_75 = 11",
    "const RANDOM_PASS_90 = 12",
    " ", // makes dump_internal_syms look cleaner
    // end from tm_rslt

    // these should be removed when full enum support is added
    "-- from ev_RTLS_meas_method",
    "const PARALLEL = 0",
    "const SERIAL   = 1",
    "const GANGED   = 2",
    "const MM_NC    = TR_NO_INT",
    " ", // makes dump_internal_syms look cleaner
    // end from ev_RTLS_meas_method

    // these should be removed when full enum support is added
    "-- from test_value_mode",
    "const TVM_UNIQUE_PINS           = 0",
    "const TVM_PINS                  = 1",
    "const TVM_LIMITS                = 2",
    "const TVM_UNIQUE_PINS_OR_LIMITS = 3",
    "const TVM_PINS_OR_LIMITS        = 4",
    " ", // makes dump_internal_syms look cleaner
    // end from test_value_mode

    "const AP   = 161", 
    "const UTM  = 163", 
    "const MS   = 130", 
    "const WM   = 130", 
    "const WS   = 130",
    "const PM   = 3", 
    "const DPS  = 162", 
    "const TMU  = 133",
    " ", // makes dump_internal_syms look cleaner

    "const stdout = 1",
    "const stdin  = 2",
    "const errout = 3", 
    "const errin  = 4",
    "const stdhdr = 5",
    "const ocsout = 6",
    "const ocsin  = 7",

    "", // only symbols above this line are dumped in dump_internal_syms

    "static string[MAX_STRING] : test_name", 
    
    "static runtime object: !runtime",  // "!runtime" is an internal symbol only
                                        // used in service calls for the runtime
                                        // object.  It will be set to the 
                                        // address of the runtime object.
    
    "internal_struct boolean_test",
        "const integer             : major_id",
        "const integer             : minor_id",
        "multisite integer tm_rslt : test_result",
        "const pin list[?]         : test_pins",
        "const multisite boolean   : sim_value",
        "const string[50] bin      : fail_bin",
        "const string[?]           : test_text",
    "end_struct",

    "internal_struct float_test",
        "const integer             : major_id",
        "const integer             : minor_id",
        "multisite integer tm_rslt : test_result",
        "const pin list[?]         : test_pins",
        "const multisite double    : low_limit",
        "const multisite double    : high_limit",
        "const multisite double    : sim_value",
        "const string[34]          : units",
        "const string[50] bin      : fail_bin",
        "const string[?]           : test_text",
    "end_struct",

    "internal_struct integer_test",
        "const integer             : major_id",
        "const integer             : minor_id",
        "multisite integer tm_rslt : test_result",
        "const pin list[?]         : test_pins",
        "const multisite integer   : low_limit",
        "const multisite integer   : high_limit",
        "const multisite integer   : sim_value",
        "const string[34]          : units",
        "const string[50] bin      : fail_bin",
        "const string[?]           : test_text",
    "end_struct",

    NULL, 
    }; 

/* These statements and their scope must stick around (SPRs 88231 and 95708) */
#define NUM_PREDECLARED_SYMS (sizeof(predeclared_syms)/sizeof(predeclared_syms[0]))
PRIVATE STMT predeclared_stmts[NUM_PREDECLARED_SYMS];
PRIVATE STMT scope;


/*-h-   VOID check_symbol_def (SYMBOL *sym) 
 * 
 *      SYMBOL  *sym   -  symbol to check 
 * 
 *      Checks symbol for errors. If errors are found, calls p_error().
 */

VOID check_symbol_def (SYMBOL *sym)
    {   
    if (sym->flags & ST_MULTIPLY_RESOLVED)
        p_error (MULTIPLY_RESOLVED, sym->name); 

    if (!(sym->flags & ST_DEFINED))
        p_error (UNDEF_VAR, sym->name);
    if (inside_queue_safe_scope)       // Special restrictions apply
        {
        if (sym && ((sym->sym_class) == SC_GLOBAL || (sym->sym_class) == SC_STATIC))
            p_error (GLOBAL_SYM_IN_Q_SAFE, sym->name);
        if (sym && ((sym->sym_class) == SC_CLASS))
            p_error (CLASS_SYM_IN_Q_SAFE, sym->name);
        if (sym && (is_tmethod_arg(sym->sym_class)))
            p_error (TMD_SYM_IN_Q_SAFE, sym->name);
        if (sym && ((sym->sym_class) == SC_FUNC || (sym->sym_class) == SC_TMETHOD_FUNC))
            p_error (CALL_NOT_Q_SAFE, sym->name);
        }
    }


/*-h-   VOID init_sym () 
 * 
 *      Initializes the predefined variables 
 *      into the global builtin symbol table.
 */ 

VOID init_sym ()    
    { 
    FUNC_DESCR  *f; 
    COUNT       i;
    SYMBOL      *sym;
    SPEC_PROC   *sp;
    STMT        *s;
    TEXT        **sd;
    LEX_VAL     stype;
    BOOL        error;
    COUNT       n_len;

  /*initialize all of the standard built-in functions*/
    for (f = proc_tab, i = nprocs; i; f++, i--)
        {
        n_len = (COUNT)(*f->name);
        sym = install (&bltin_hash, f->name+1, n_len);    
        sym->sym_class = SC_BIF;
        sym->flags = ST_DEFINED | ST_BLTINTAB; 
        sym->value.vals.bif = f;
        }
 
  /*initialize all of the special built-in functions*/ 
    for (sp = spec_proc_tab, i = nsprocs; i; sp++, i--) 
        { 
        n_len = (COUNT)(*sp->name);
        sym = install (&bltin_hash, sp->name+1, n_len);
        sym->sym_class = SC_SBIF;
        sym->flags = ST_DEFINED | ST_BLTINTAB; 
        sym->value.vals.sproc = sp;
        }

  /*initialize all of the predeclared variables*/
    global_hash = &bltin_hash;   /* set global table for now */

  /*initialize enVision service hash table*/
// BOBG: Comment out next line until service code is ready for release
    //build_service_table();

    scope.s_type = K_MAIN;

  /*build the special syms derived from other values */
    sprintf (TR_NO_INT_sym,         "const TR_NO_INT         = %d",   TR_NO_INT);
    sprintf (TR_NO_FLOAT_sym,       "const TR_NO_FLOAT       = %.1f", TR_NO_FLOAT);
    sprintf (BAD_FLOAT_NUMBER_sym,  "const BAD_FLOAT_NUMBER  = %.1f", BAD_FLOAT_NUMBER);
    sprintf (EV_MIN_CONSTRAINT_sym, "const EV_MIN_CONSTRAINT = %.1f", EV_MIN_CONSTRAINT);
    sprintf (EV_MAX_CONSTRAINT_sym, "const EV_MAX_CONSTRAINT = %.1f", EV_MAX_CONSTRAINT);

    sprintf (MAX_LOGIC_PINS_sym,    "const MAX_LOGIC_PINS    = %d", EV_MAX_POSSIBLE_TESTER_PINS_PER_TPA);
    sprintf (MAX_DIGITAL_PINS_sym,  "const MAX_DIGITAL_PINS  = %d", EV_MAX_POSSIBLE_TESTER_PINS);

    sprintf (MAX_SITES_sym,         "const MAX_SITES         = %d", MAX_SITES);
    sprintf (MAX_STRING_sym,        "const MAX_STRING        = %d", MAX_STR_LEN);

    for (sd = (char **) predeclared_syms, s = predeclared_stmts; *sd; sd++, s++) 
        { 
        set_line (*sd);
        memset(s, 0, sizeof(STMT));
        s->flags = STMT_INTERNAL; 
        s->scope = &scope;
        // BOBG: Handy for debugging new code: s->txt = *sd;

        parse_line (&scope, &stype, s, &error);
        if (error) 
            panic ("Error in pre-declared syms: %s", error_text); 

        switch (stype) 
            {
            case VARIABLE_DECLARATION: 
                if (scope.s_type != BEGIN_STRUCT) 
                    panic("Error in pre-declared sym use: VARIABLE_DECLARATION can only appear inside a struct");
                // Fall thru

            case K_GLOBAL: 
            case K_STATIC: 
            case K_MODE: 
            case CONST_STRUCT_FIELD:
                s->status = use_decl (NULL, s);
                if (s->status > MAX_WARN )
                    panic ("Error in pre-declared sym use: %s", error_text);
                break; 
 
            case K_CONST: 
            case ENUM_ENTRY: 
                break; 

            case L_EOL:
                if (scope.s_type == BEGIN_ENUM)
                    p_enum_entry(s);
                break; 
 
            case BEGIN_ENUM: 
            case BEGIN_STRUCT:
                s->status = use_decl (NULL, s);
                if (s->status > MAX_WARN )
                    panic ("Error in pre-declared sym use: %s", error_text);
                memcpy(&scope, s, sizeof(STMT));
                break; 
 
            case K_END_ENUM: 
            case END_STRUCT:
                memset(&scope, 0, sizeof(STMT));
                scope.s_type = K_MAIN;
                break; 
 
            default: 
                panic ("unknown statement type in pre-declared syms: %d", stype); 
            }

        // Free memory for those declarations that have memory that's safe to free
        if (s->s_type == K_CONST || s->s_type == K_MODE || s->s_type == K_STATIC)
            {
            free(s->typ.decl.identifiers->ident);
            free(s->typ.decl.identifiers);
            }
        } //end for
    
    bltin_dseg_size = get_dseg_size (); 

    global_hash = NULL;
    }


/*-h-   void dump_internal_syms()
 *
 *      Routine for dumping internal symbols.
 */

void dump_internal_syms()
    {
    // NOTE: assumes init_sym has already been called
    debug_pf ("-- START OF INTERNAL SYMBOLS --\n\n");
    for (char **sd = (char **) predeclared_syms; *sd && **sd; sd++)
        debug_pf("%s\n", *sd);
    debug_pf ("\n-- END OF INTERNAL SYMBOLS --\n");
    }


/*-h-   HASHTAB *new_symtab ()
 *
 *      Creates a new symbol table and returns it.
 */

HASHTAB *new_symtab ()
    {
    HASHTAB *new_hash = (HASHTAB *) calloc (1, sizeof (HASHTAB));
    return new_hash;
    }


/*-h-   VOID hide_sym (sym) 
 * 
 *      SYMBOL   *sym   - symbol 
 * 
 *      Hides the symbol from the symbol table by setting the
 *      ST_HIDDEN bit, so that the symbol will be ignored.
 */

VOID hide_sym (SYMBOL *sym)
    {
    sym->flags |= ST_HIDDEN;
    }


/*-h-   SYMBOL *find_symbol (const char *name)
 * 
 *      TEXT *name  -  symbol name
 * 
 *      Find_symbol looks up a name in the symbol table and 
 *      returns a pointer to it.  It returns NULL if the symbol 
 *      is not found, or has been deleted.
 *      The tables are searched in the order:
 *      current local table, current global table, builtin table.
 */ 

SYMBOL *find_symbol (const char *name)
    { 
    SYMBOL *sym = NULL;

    // Look in local table
    if (local_hash)
        sym = search_tab (local_hash, name);

    // Look in global table
    if ((!sym || (sym->flags & ST_HIDDEN)) && global_hash)
        sym = search_tab (global_hash, name);

    // Look in builtin table
    if (!sym || (sym->flags & ST_HIDDEN))
        sym = search_tab (&bltin_hash, name);
 
    return sym;    
    }


/*-h-   SYMBOL *find_global_symbol (const char *name)
 * 
 *      TEXT *name  -  symbol name
 * 
 *      Find_global_symbol looks up a name in the global symbol table
 *      and returns a pointer to it.  It returns NULL if the symbol 
 *      is not found, or if it was deleted.
 */ 

SYMBOL *find_global_symbol (const char *name)
    { 
    SYMBOL *sym = NULL;

    if (global_hash)
        {
        sym = search_tab (global_hash, name);
        if (sym && (sym->flags & ST_HIDDEN))
            sym = NULL;
        }

    return sym;
    }


/*-h-   SYMBOL *copy_to_global (sym)
 *
 *      SYMBOL  *sym    - pointer to existing symbol
 *
 *      Creates a copy of the given symbol (which should be a local)
 *      in the global symbol table, if it doesn't already exist.
 *      Returns a pointer to the global symbol.
 */

SYMBOL *copy_to_global (SYMBOL *sym)
    {
    SYMBOL *global_sym; 

    global_sym = search_tab (global_hash, sym->name);

    if (!global_sym)
        global_sym = install (global_hash, sym->name, sym->nsize);

    // if this global was copied from the builtin then clear it so
    // it can be redefined by the new symbol
    else if (global_sym && (global_sym->flags & ST_BLTINTAB))
        {
        clear_declaration(global_sym);
        global_sym->flags |= ST_GLBTAB;
        }

    global_sym->flags &= ~ST_HIDDEN;
    return (global_sym);
    }


/*-h-   SYMBOL *make_global (TEXT *name) 
 * 
 *      TEXT        *name       - symbol name 
 * 
 *      make_global creates the specified symbol in the current global 
 *      table if it doesn't already exists.  Returns a pointer to the 
 *      global symbol 
 */ 

SYMBOL *make_global (TEXT *name) 
    { 
    SYMBOL *global_sym; 
 
    global_sym = search_tab (global_hash, name); 
 
    if (!global_sym) 
        global_sym = install (global_hash, name, strlen (name)); 
 
    global_sym->flags &= ~ST_HIDDEN; 
    return (global_sym); 
    }


/*-h-   SYMBOL *lookup(name) 
 * 
 *      TEXT *name  -  symbol name
 * 
 *      Lookup a name in the symbol table. If not found, installs
 *      it in the current global table. If the symbol is local
 *      but hidden (deleted), it is treated as not found. If the
 *      symbol is global but hidden, and there is no built-in by the
 *      same name, it is made visible.
 */

SYMBOL *lookup(const char *name)
    {
    SYMBOL *local_symbol, *global_symbol, *builtin_symbol, *sym;

    local_symbol = global_symbol = builtin_symbol = sym = NULL;

    if (local_hash)
        {
        local_symbol = search_tab (local_hash, name);
        if (local_symbol && (local_symbol->flags & ST_HIDDEN))
            local_symbol = NULL;
        }
 
    if (!local_symbol && global_hash)
        global_symbol = search_tab (global_hash, name);

    if (!local_symbol && (!global_symbol || (global_symbol->flags & ST_HIDDEN)))
        builtin_symbol = search_tab ( (HASHTAB *)bltin_hash, name);

    if (builtin_symbol && 
        (builtin_symbol->sym_class == SC_STATIC || builtin_symbol->sym_class == SC_GLOBAL))
        { 
        sym = builtin_symbol; 
        } 
    else if (!local_symbol && (!global_symbol || (global_symbol->flags & ST_HIDDEN)))  // No entry in local or global table
        {
        sym = (global_symbol ? global_symbol : install (global_hash, name, strlen (name)));
        // If the symbol is found in builtin table, then we've just installed
        // a symbol that is defined as a builtin.  Copy the declaration
        if (builtin_symbol)
            {
            copy_declaration (sym, builtin_symbol);
            // Need to add the glbtab flag.  Having both the glbtab and bltintab 
            // set is the key to this kind of copied global
            sym->flags |= ST_GLBTAB;
            }
        }
    else if (!local_symbol && global_symbol)  // Use previously hidden global
        sym = global_symbol;
    else
        sym = local_symbol;          // There was a local... use it 

    sym->flags &= ~ST_HIDDEN; 
    add_sym_list (sym);

    return sym;
    } 


/*-h-   SYMBOL *declare_sym (name, s) 
 * 
 *      TEXT    *name  -  symbol name
 *      STMT    *s     -  statement declaring symbol or for routine args, the
 *                        routine declaration (see use_proc_def in proc.cxx) 
 * 
 *      Installs a symbol in the current symbol table, if it's not already
 *      there and if there is no builtin with the same name.  If there is 
 *      no local symbol table, the symbol is installed in the global symbol 
 *      table.  If the symbol was hidden, it will be made visible.
 *
 *      NOTE:  If STMT *s is null, then no check is made against bltins
 */

SYMBOL *declare_sym (TEXT *name, STMT *s)
    {
    SYMBOL *sym;

    /* First check local table */
    if (local_hash)
        {
        sym = search_tab (local_hash, name); 
        if (!sym)
            sym = install (local_hash, name, strlen(name)); 
        }
    else /* no local table -- look up in global table */ 
        { 
        sym = search_tab (global_hash, name); 
        if (!sym)
            sym = install (global_hash, name, strlen(name)); 
        }

    /* Check for conflict with builtin */
    if (s && sym && search_tab (&bltin_hash, name))
        {
        s->warn = name; 
        s->status = BLTIN_CONFLICT;
        }

    sym->flags &= ~ST_HIDDEN;
    return (sym);
    } 


/*-h-   VOID add_sym_list (SYMBOL *sym) 
 * 
 *      SYMBOL  *sym    - symbol to be added to the list 
 * 
 *      Adds the specified symbol to the current list of 
 *      symbols used by this statement, unless the symbol is
 *      from the builtin table.
 *      NOTE: The global variable syms_used (of type SYM_LIST*) is
 *            initialized to NULL at the top of parse_line() and
 *            add_sym_list() is the only function where a symbol
 *            is added to syms_used.  Near the end of parse_line(),
 *            the instruction "s->symbols = syms_used" is used to
 *            attach syms_used to the statement s.
 */

VOID add_sym_list (SYMBOL *sym)
    { 
    SYM_LIST *sl; 

    // Make sure symbol isn't already in current syms_used list
    for (sl = syms_used; sl; sl = sl->next)  
        if (sl->sym == sym)  
            return; 
 
    // Add symbol to current syms_used list
    sl = (SYM_LIST *) calloc (1, sizeof(SYM_LIST)); 
    sl->sym = sym; 
    sl->next = syms_used; 
    syms_used = sl; 
    } 
 

/*-h-   VOID set_proc_symtab (pinfo) 
 * 
 *      PROC_INFO   *pinfo      - procedure to become the local environment 
 * 
 *      Sets the current local symbol table to that of the specified 
 *      procedure.  If the procedure pointer is null, the current symbol 
 *      table is set to null.
 */ 

VOID set_proc_symtab (PROC_INFO *pinfo)
    { 
    PROC_INFO *new_pinfo = pinfo;
 
    local_hash = (new_pinfo && !(new_pinfo->flags & PI_VARS)) ? &(new_pinfo->proc.hashtab) : NULL; 
    }


/*-h-   SYMBOL *get_internal_sym () 
 * 
 *      Get_internal_sym returns a pointer to a nameless symbol. 
 *      No initialization of the symbol is performed.
 */ 

SYMBOL *get_internal_sym () 
    { 
    SYMBOL  *sym; 
 
    sym           = new SYMBOL; 
    sym->flags    = ST_INTERNAL | ST_DEFINED;
    
    if (!internal_syms)
        internal_syms = new SYMBOL_LL; 
    internal_syms->insert(sym);

    return (sym); 
    }


/*-h-   VOID free_internal_sym (SYMBOL *sym) 
 * 
 *      SYMBOL      *sym        - symbol to free 
 *
 *      Free_internal_sym removes sym from the list of internal symbols.
 */ 

VOID free_internal_sym (SYMBOL *sym)
    {
    if (!sym)
        return;
    else if (!internal_syms)
        {
        panic ("In free_internal_sym() function: trying to delete a symbol from an empty list");
        return;
        }
    
    if (internal_syms->del(sym))
        {
        if (sym->name)
            free(sym->name);
        delete sym;
        }
    else  /* we cannot delete sym from the global list of internal_syms */ 
        panic ("internal sym  doesn't exist in the global list of internal_syms( in free_internal_sym ) " );
    }
 

/*-h-   SYMBOL *get_internal_local () 
 * 
 *      Returns a pointer to a nameless symbol in the local 
 *      area.  Flags are set accordingly.
 */ 

SYMBOL *get_internal_local () 
    { 
    SYMBOL *sym = get_internal_sym (); 
    sym->sym_class = SC_LOCAL; 
    return sym;
    }
 

/*-h-   SYMBOL *lookup_bif (bif_name) 
 * 
 *      TEXT    *bif_name        - built in function to lookup 
 * 
 *      Lookup_bif looks for the specified built-in in the 
 *      builtin symbol table and returns its symbol.  If one 
 *      is not found (or it is not a bif) NULL is returned. 
 */ 

SYMBOL *lookup_bif(const char *bif_name)
    { 
    SYMBOL *sym; 

    sym = search_tab (&bltin_hash, bif_name);
    if (sym && (sym->sym_class == SC_BIF)) 
        return sym; 
     
    return NULL; 
    }    
        

/*-h-   VOID    realloc_bltin_data  ()
 *
 *      Reallocates all global and static data in the bltin table.  
 */

VOID    realloc_bltin_data ()    
    {
    SYMBOL     *sym;                                 
    DINIT      *di;
    HASHTAB    *mht;
    SYMFLAGS    ignore;
                       
    ignore = (ST_HIDDEN  | ST_EXTERNAL | ST_IMPORTED);
    
    // Get module symbol hash table and process its symbols
    mht = &bltin_hash; 
    for (INT i = 0; i < HSIZE; i++)
        {
        for (sym = (*mht)[i]; sym; sym = sym->next())
            {
            di = sym->dinit;     

            if (!di)
                continue;

            if (sym->flags & ignore)
                continue;

            switch (sym->sym_class)
                {
                case SC_GLOBAL:
                case SC_STATIC:
                case SC_CONST:    
                   // Add this dinit to appropriate list.
                   // Its offset is already resolved in init_sym.
                    add_dinit (sym->offset, sym->dinit, YES) ;
                    break;   

                case SC_QS_FUNC:
                case SC_FUNC:
                case SC_TMETHOD_FUNC:
                default:
                    break;
                }
            }
        }    
    } 


/*-h-   SYMBOL  **get_bltin_hash () 
 * 
 *      Returns built_in hash table.
 */ 

SYMBOL  **get_bltin_hash () 
    { 
    return bltin_hash; 
    } 


/*-h-   SYMBOL *search_tab (tab, name) 
 * 
 *      HASHTAB     *tab   - hashtable to look in
 *      const char        *name  - symbol name
 * 
 *      Search_tab searches the specified symbol table for the 
 *      name.  It returns a pointer to the symbol found.  If the 
 *      symbol is not found, NULL is returned. 
 */ 

SYMBOL *search_tab (HASHTAB *tab, const char *name)
    { 
    if (!tab)
        return NULL;

    INT len = strlen(name);
    for (SYMBOL *sym = *hash(tab, name); sym; sym = sym->next())
        {
        if (sym->nsize == len && !strncmp(name, sym->name, len))  
            return sym;
        }

    return NULL;
    }


/*-h-   SYMBOL **hash (tab, name) 
 * 
 *      HASHTAB     *tab    - hash table 
 *      TEXT        *name   - name to hash 
 * 
 *      Hash into a table returning a list of SYMBOLS.
 */

PRIVATE SYMBOL **hash (HASHTAB *tab, const char *name)
    {
    COUNT n;

    for (n = 0; *name; )
        n += *name++;
    return (&(*tab)[n & HSIZE-1]);
    }


/*-h-   SYMBOL *install (HASHTAB *tab, TEXT *name, COUNT len)
 * 
 *      HASHTAB  *tab    -  hash table 
 *      const char     *name   -  name to install 
 *      COUNT    len     -  length of name (e.g. strlen(name))
 * 
 *      Install name in symbol table "tab".
 */

SYMBOL *install (HASHTAB *tab, const char  *name, COUNT len)
    {
    SYMBOL *sym;

    sym        = new SYMBOL; 
    sym->nsize = len;
    sym->name  = (TEXT *) calloc(1, len + 1);  // Extra byte for null terminator
    strncpy(sym->name, name, len);
    sym->name[len] = '\0';
    if (*tab == service_hash)
        ordered_install_sym (tab, sym);
    else
        install_sym (tab, sym);

    return sym;
    }


/*-h-   VOID install_sym (HASHTAB *tab, SYMBOL *sym)
 * 
 *      HASHTAB  *tab  - hash table 
 *      SYMBOL   *sym  - symbol to install 
 * 
 *      Installs an allocated symbol in a symbol table. Makes sure
 *	that the HIDDEN flag is not set.
 */

PRIVATE VOID install_sym (HASHTAB *tab, SYMBOL *sym)
    {
    SYMBOL **root;
	
    root = hash (tab, sym->name);
    sym->nxt = *root;
    *root = sym;

    if (*tab == bltin_hash)
        sym->flags |= ST_BLTINTAB;
    else if (tab == global_hash)
        sym->flags |= ST_GLBTAB;
	
    sym->flags &= ~ST_HIDDEN;
    }


/*-h-   SYMBOL *get_left_sym(SYMBOL *sym)
 * 
 *      SYMBOL  *sym  - symbol
 * 
 *      If sym has a dotted name "lname.rname", return symbol for "lname".
 *      Otherwise, return NULL.
 */ 

SYMBOL *get_left_sym(SYMBOL *sym)
{
    TEXT   *p;
    SYMBOL *left_sym = NULL;

    if (!sym)
        return NULL;

    if ((p = strchr(sym->name, '.')))
        {
        *p = '\0';
        left_sym = find_symbol(sym->name);
        *p = '.';
        }

    return left_sym;
}


/*-h-   VOID get_struct_syms(TEXT *name, SYMBOL **left_sym, SYMBOL **field_sym)
 * 
 *      TEXT    *name       - name of symbol
 *      SYMBOL  **left_sym  - pointer to left symbol
 *      SYMBOL  **field_sym - pointer to field symbol
 * 
 *      Handles any symbol, but if symbol has name is "lname.field" and "lname" is
 *      a structure, then sets left_sym and field_sym to point to "lname" and "field".
 *      Otherwise, sets left_sym and field_sym to point to NULL.
 */ 

VOID get_struct_syms(TEXT *name, SYMBOL **left_sym, SYMBOL **field_sym)
{
    SYMBOL *struct_sym;
    TEXT   buf[MAX_PNAME];
    TEXT   full_field_name[2*MAX_TC_NAME_LEN+2];  // Need space for "!leftname.rightname"

    *left_sym = NULL;
    *field_sym = NULL;

    // Handle struct fields (more complex because of arrays of structs)
    get_left_name(name, buf);
    if (*buf)
        {
        *left_sym = find_symbol(buf);
        if (!(*left_sym))  // Return if NULL
            return;

        if (is_struct_type((*left_sym)->typ.base_typ))  // Find field_sym
            {
            struct_sym = (*left_sym)->gsym->get_sym();
            sprintf(full_field_name, "!%s.%s", 
                    struct_sym->name, get_right_name(name, buf));
            *field_sym = find_symbol(full_field_name);
            return;
            }
        }
}


/*-h-   TEXT *get_left_name(TEXT *name, TEXT *buf)
 * 
 *      TEXT   *name - name
 *      TEXT   *buf  - buffer to put left_name in
 * 
 *      If name is "lname.rname", return "lname".
 *      Otherwise, return empty string.
 */ 

TEXT *get_left_name(TEXT *name, TEXT *buf)
{
    TEXT *p;

    *buf = '\0';

    if (!name)
        return buf;

    if ((p = strchr(name, '.')))
        {
        *p = '\0';
        strcpy(buf, name);
        *p = '.';
        }

    return buf;
}


/*-h-   TEXT *get_right_name(SYMBOL *sym, TEXT *buf)
 * 
 *      SYMBOL  *sym  - symbol
 *      TEXT    *buf  - buffer to put right_name in
 * 
 *      If sym has a dotted name "lname.rname", return "rname".
 *      Otherwise, return empty string.
 */ 

TEXT *get_right_name(TEXT *name, TEXT *buf)
{
    TEXT *p;

    *buf = '\0';

    if (!name)
        return buf;

    if ((p = strrchr(name, '.')))
        strcpy(buf, p + 1);

    return buf;
}


/*-h-   STMT *get_active_decl(SYMBOL *sym)
 * 
 *      SYMBOL  *sym  - symbol
 * 
 *      Returns active_decl for sym.  
 *      For struct fields return active_decl for struct since
 *      currently structs are only defined internally.
 */ 

STMT *get_active_decl(SYMBOL *sym)
{
    SYMBOL *left_sym; 
    TEXT   buf[MAX_PNAME];

    // Handle struct fields
    get_left_name(sym->name, buf);
    if (*buf)
        {
        left_sym = find_symbol(buf);
        if (is_struct_type(left_sym->typ.base_typ))
            return left_sym->active_decl;
        }
   
    // Handle regular symbols
    return sym->active_decl;
}


/*-h-   BOOL is_conformant_struct(SYMBOL *sym)
 *
 *      SYMBOL  *sym  - symbol
 * 
 *      Returns YES if sym is a conformant struct.
 *      Otherwise, returns NO.
 */ 

BOOL is_conformant_struct(SYMBOL *sym)
{
    if (!sym || !sym->gsym || !is_struct_type(sym->typ.base_typ))
        return NO;

    return (dynamic_cast<GSYM_STRUCT *>(sym->gsym))->is_conformant();
}


/*-h-   VOID ordered_install_sym (tab, sym) 
 * 
 *      HASHTAB     *tab        - hashed symbol table 
 *      SYMBOL      *sym        - symbol to install 
 * 
 *      Installs an allocated symbol in a symbol table.  Makes sure that
 *      the HIDDEN flag is not set.
 *
 *      NOTE: The hashed symbol tables use ordered buckets for quick search. 
 *            So sym must be installed to preserve the order: 
 *              (1) Shorter strings come first 
 *              (2) Equal length strings are ordered alphabetically.
 */

PRIVATE VOID ordered_install_sym (HASHTAB *tab, SYMBOL *sym)
{
    SYMBOL *p, *last_p; 
    SYMBOL **root;
	
    root = hash(tab, sym->name);

    INT n = sym->nsize;
    TEXT *name = sym->name;
    last_p = NULL;
    for (p = *root; p; p = p->next())
        {
        if (n < p->nsize || (n == p->nsize && strcmp(name, p->name) < 0))
            break;
        last_p = p;
        }

    // Put symbol in bucket chain to preserve order.
    // If last_p is non-NULL, symbol is put after it.
    // If last_p is NULL, symbol is put at front of chain.
    if (last_p)
        {
        sym->nxt = last_p->nxt;
        last_p->nxt = sym;
        }
    else
        {
        sym->nxt = *root;
        *root = sym;
        }

    if (*tab == bltin_hash)
        sym->flags |= ST_BLTINTAB;
    else if (tab == global_hash)
        sym->flags |= ST_GLBTAB;
	
    sym->flags &= ~ST_HIDDEN;
}


/*-h-   SYMBOL *ordered_search_tab (tab, s) 
 * 
 *      HASHTAB     *tab        - hashtable to look in
 *      TEXT        *s          - name to look up 
 * 
 *      Search_tab searches the specified symbol table for the name.  It
 *      returns a pointer to the symbol found.  If not found, NULL is returned. 
 * 
 *      NOTE: The symbol tables are hashed and use ordered buckets for quick 
 *            search.  In the order, shorter strings come first and equal-length
 *            strings are ordered alphabetically.  This means that a search
 *            can return NULL before going through the entire bucket chain.
 *            In the algorithm below, NULL is returned if string s has length
 *            shorter than the name length of symbol being looked at in the
 *            chain, or if string s has the same length as the name length of
 *            this symbol, but comes after the name alphabetically.  In both
 *            cases, it's useless to search further since the symbols in the
 *            remainder of the bucket will continue to have name lengths that
 *            are longer than string s or name lengths that are of the same 
 *            length as s but come after s alphabetically.
 */ 

SYMBOL *ordered_search_tab (HASHTAB *tab, TEXT *s)
    { 
    INT    cmp, n;
    SYMBOL *p; 
 
    if (tab == NULL)
        return NULL;

    n = strlen(s);
    for (p = *hash(tab, s); p; p = p->next())
        {
        if (n == p->nsize)
            {
            cmp = strcmp(s, p->name);
            if (cmp == 0)
                return p;
            else if (cmp < 0)
                return NULL;
            }
        else if (n < p->nsize)
                return NULL;
        }

    return NULL;
    }


/* Hash table dump functions that can also be used to gather statistical
 * data on the hash tables.
 */

#include <math.h>

int total_loop = 0;
int total_gcode_stmt = 0;
int total_parse_line = 0;

extern int total_key_tok;
extern int total_search_tab;
extern int total_scntab;
extern int total_non_loop;
extern clock_t last_time;

extern int before_time;


int n_table_entries = 0;
int overall_max = 0;
int overall_min = 100000;

#define GLOBAL_HSIZE 256

#define ST_AWT_TYPES (ST_UNS | ST_REAL | ST_INTEGER)

char** get_awt_arrays (EDBUFF *ebuff, LWORD active_sites, int& num_arrays, int* sizes, int* flags)
    {
    int i;
    
    LWORD  hsize = HSIZE;
    DIM_LIST *use_dim;
    SYMBOL  **htab; 
    SYMBOL  *sym;
    CONF_DESCR      *conf; 

    BOOL   is_array, is_ms, is_conf_array, is_visible, right_scope, is_numeric;
    int    numDims = 0;
    int    rw_flag = 0;
    int    asize = 0;

    char  *aname;
    char  **result;
    char  **aname_ptr;
    int    site = 0;
    LWORD  mask = 0;

    result = (char**)calloc (sizeof (char*), num_arrays);
    *result = NULL;
    num_arrays = 0;
    aname_ptr = result;  // To save initial value of result to return
    
    // Global
    if (global_hash)
        {
        for (htab = *global_hash, i = HSIZE; i; i--, htab++) 
            {
            for (sym = *htab; sym; sym = sym->next())
                {
                rw_flag = (sym->sym_class == SC_PARM) ? 0x01 : 0x00;
                is_visible = ((sym->flags & ST_HIDDEN) == 0);
                right_scope = (sym->sym_class == SC_GLOBAL) || (sym->sym_class == SC_STATIC);
                is_numeric = ((sym->typ.base_typ & ST_AWT_TYPES) != 0);
            
                if (is_visible && right_scope && is_numeric)
                    {
                    is_array= sym->typ.dim != NULL;
                    is_ms = is_multisite_type(sym->typ.base_typ);
                    numDims = num_dims(sym->typ);
                    if (is_ms && (numDims == 2))
                        {
                        // Skip the multisite dimension
                        asize = num_elements(sym->typ.dim->next);

                        for (site = 1, mask = 1; mask; mask <<= 1, site++)
                            {
                            if (active_sites & mask)  // site is active
                                {
                                aname = (char *)calloc(1, PATH_MAX);
                                sprintf (aname, "GLOBAL/%s/Site%d", sym->name, site);
                                *aname_ptr++ = aname;
                                sizes[num_arrays] = asize;
                                flags[num_arrays] = rw_flag;
                                num_arrays++;
                                }
                            }
                        }
                    else if (!is_ms && (numDims == 1))
                        {
                        aname = (char *)calloc(1, PATH_MAX);
                        sprintf (aname, "GLOBAL/%s", sym->name);
                        *aname_ptr++ = aname;
                        sizes[num_arrays] = num_elements(sym->typ.dim);
                        flags[num_arrays] = rw_flag;
                        num_arrays++;
                        }
                    }
                }
            }    
        }

    
    if (is_var_buff(ebuff))
        {
        printm("################################## is_var_edbuff = TRUE #################\n");
        //        dump_hashtab(NULL, mbuff->env_pinfo->proc.hashtab, HSIZE);
        *aname_ptr = NULL;
        return (result);
        }
    else
        {
        PROC_INFO *pinfo = get_proc_context(ebuff->binfo->top_s);
        char *routine = (pinfo->sym ? pinfo->sym->name : (char *) "<null>");
        //        dump_hashtab(routine, pinfo->proc.hashtab, HSIZE);
        htab = pinfo->proc.hashtab;

        for ( i = HSIZE; i; i--, htab++) 
            {
            for (sym = *htab; sym; sym = sym->next())
                {
                rw_flag = (sym->sym_class == SC_PARM) ? 0x01 : 0x00;
                
                is_visible = ((sym->flags & ST_HIDDEN) == 0);
                right_scope = (is_local (sym->sym_class)) 
                    || (sym->sym_class == SC_GLOBAL) 
                    || (sym->sym_class == SC_STATIC);
                is_numeric = ((sym->typ.base_typ & ST_AWT_TYPES) != 0);
            
                if (is_visible && right_scope && is_numeric)
                    {
                    is_array= sym->typ.dim != NULL;
                    is_ms = is_multisite_type(sym->typ.base_typ);
                    is_conf_array = (sym->flags & ST_CONF_ARR) == ST_CONF_ARR;
                    if (is_conf_array)       // Non-struct conformant array
                        { 
                        conf = get_conf_descr (sym);
                        sym->conf_dim = conf_to_dim (conf);
                        } 
                    use_dim = is_conf_array ? sym->conf_dim : sym->typ.dim;
                    
                    numDims = num_dims(sym->typ);
                    if (is_ms && (numDims == 2))
                        {
                        // Skip the multisite dimension
                        asize = num_elements(use_dim->next);
                        
                        for (site = 1, mask = 1; mask; mask <<= 1, site++)
                            {
                            if (active_sites & mask)  // site is active
                                {
                                aname = (char *)calloc(1, PATH_MAX);
                                sprintf (aname, "LOCAL/%s/Site%d", sym->name, site);
                                *aname_ptr++ = aname;
                                sizes[num_arrays] = asize;
                                flags[num_arrays] = rw_flag;
                                num_arrays++;
                                }
                            }
                        }
                    else if (!is_ms && (numDims == 1))
                        {
                        aname = (char *)calloc(1, PATH_MAX);
                        sprintf (aname, "LOCAL/%s", sym->name);
                        *aname_ptr++ = aname;
                        sizes[num_arrays] = num_elements(use_dim);
                        flags[num_arrays] = rw_flag;
                        num_arrays++;
                        }
                    }
                }
            }
        *aname_ptr = NULL;
        return (result);
        }
    }
    

void dump_vars (EDBUFF *ebuff)
    {
    int i;
    
    int max = 0;
    int min = 100000;
    int total = 0;
    
    const char * routine = "Dump Variables";
    LWORD  hsize = HSIZE;
    SYMBOL  **htab; 
    SYMBOL  *sym;
    
    BOOL   is_array, is_ms;
    int    numDims = 0;
    
    
    // Global
    if (global_hash)
        {
        for (htab = *global_hash, i = HSIZE; i; i--, htab++) 
            {
            for (sym = *htab; sym; sym = sym->next())
                {
                total++;
                if (total == 1 && routine)
                    {
                    printm("------------------------------------------------\n");
                    printm("Global variables\n");
                    }
                if (sym->sym_class == SC_GLOBAL)
                    {
                    is_array= sym->typ.dim != NULL;
                    is_ms = is_multisite_type(sym->typ.base_typ);
                    numDims = num_dims(sym->typ);
                    if (is_ms && (numDims == 2))
                        printm ("Multisite 1D array: ");
                    else if (!is_ms && (numDims == 1))
                        printm ("Singlesite 1D array: ");
                    printm("  %d: '%s' (%x)  offset=%lx, flags=%x\n", i, sym->name, sym, sym->offset, sym->flags);
                    }
                }
            }    
        }
    
    
    if (is_var_buff(ebuff))
        {
        printm("################################## is_var_edbuff = TRUE #################\n");
        //        dump_hashtab(NULL, mbuff->env_pinfo->proc.hashtab, HSIZE);
        return;
        }
    else
        {
        PROC_INFO *pinfo = get_proc_context(ebuff->binfo->top_s);
        routine = (pinfo->sym ? pinfo->sym->name : (char *) "<null>");
        //        dump_hashtab(routine, pinfo->proc.hashtab, HSIZE);
        htab = pinfo->proc.hashtab;
        
        total = 0;
        
        for ( i = HSIZE; i; i--, htab++) 
            {
            for (sym = *htab; sym; sym = sym->next())
                {
                total++;
                if (total == 1 && routine)
                    {
                    printm("------------------------------------------------\n");
                    printm("Local variables\n");
                    }
                if (is_local (sym->sym_class))
                    {
                    is_array= sym->typ.dim != NULL;
                    is_ms = is_multisite_type(sym->typ.base_typ);
                    numDims = num_dims(sym->typ);
                    if (is_ms && (numDims == 2))
                        printm ("Multisite 1D array: )");
                    else if (!is_ms && (numDims == 1))
                        printm ("Singlesite 1D array: )");
                    printm("  %d: '%s' (%x)  offset=%lx, flags=%x\n", i, sym->name, sym, sym->offset, sym->flags);
                    }
                }
            }    
        }
    
    }

void dump_hashtab(char *routine, HASHTAB ht, LWORD hsize)
    {
    int count[GLOBAL_HSIZE], i;
    
    int max = 0;
    int min = 100000;
    int total = 0;
    
    
    for (i = 0; i < hsize; i++)
        {
        count[i] = 0;
        for (SYMBOL *sym = ht[i]; sym; sym = sym->next())
            {
            count[i]++;
            total++;
            if (total == 1 && routine)
                {
                printm("------------------------------------------------\n");
                printm("routine %s:\n", routine);
                }
            printm("  %d: '%s' (%x)  offset=%lx, flags=%x\n", i, sym->name, sym, sym->offset, sym->flags);
            }
        if (count[i] > max) max = count[i];
        if (count[i] < min) min = count[i];
        }    
    
    /*
      double avg = (double)total / (double)hsize;
      double std_dev = 0;
      
      for (i = 0; i < hsize; i++)
      std_dev = std_dev + (avg - count[i]) * (avg - count[i]);
      
      std_dev = std_dev / (hsize - 1);
      std_dev = sqrt(std_dev);
      
      printm("Hash table: total = %3d, min =%3d, max =%3d, avg =%6.2f, std_dev =%6.2f, table = %s, hsize=%ld\n", total, min, max, avg, std_dev, name, hsize);
      for (i = 0; i < hsize; i++)
      printm("   %3d: %4d\n",i,count[i]);
      
      if (max > overall_max) overall_max = max;
      if (min < overall_min) overall_min = min;
      n_table_entries += total;
      
      printm("\n");
      for (i = 0; i < hsize; i++)
      {
      for (SYMBOL *sym = ht[i]; sym; sym = sym->next())
      {
      if (ht == service_hash)
      printm(" %3d: '%4d%s'\n", i, sym->name[0], &sym->name[1]);
      else
      printm(" %3d: '%s'  offset=%lx\n", i, sym->name, sym->offset);
      }
      }    
      printm("\n");
    */
    }


void dump_hash_tables()
    {
    //dump_hashtab("bltin_hash", bltin_hash, HSIZE);
    
    int ntables = 1;
    for (MOD_BUFF *mbuff = mod_buffs.iterate(); mbuff; mbuff = mod_buffs.next())
        {
        if ((mbuff->flags & MOD_INTERNAL))
            continue;
        
        //printm("------------------------------------------------\n");
        printm("================================================\n");
        printm("mbuff = '%s'\n", mbuff->use_path);
        
        for (EDBUFF *ebuff = mbuff->ed_buffs; ebuff; ebuff = ebuff->next)
            {
            if (is_var_buff(ebuff))
                {
                dump_hashtab(NULL, mbuff->env_pinfo->proc.hashtab, HSIZE);
                }
            else
                {
                PROC_INFO *pinfo = get_proc_context(ebuff->binfo->top_s);
                char *routine = (pinfo->sym ? pinfo->sym->name : (char *) "<null>");
                dump_hashtab(routine, pinfo->proc.hashtab, HSIZE);
                }
            ntables++;
            }
        }
    
    //printm("------------------------------------------------\n\n");
    printm("================================================\n");
    
    //printm("Overall stats: ntables =%4d, n_table_entries =%4d\n", ntables, n_table_entries);
    
    //printm("Overall stats: ntables =%4d, n_table_entries =%4d, min =%4d, max =%4d, avg =%6.2f\n", ntables, n_table_entries,
    //overall_min, overall_max, (double)(ntables * hsize) / (double)n_table_entries );
    //printm("ntables*hsize=%d\n", ntables * hsize);
    }












