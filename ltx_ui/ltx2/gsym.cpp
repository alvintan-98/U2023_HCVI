//  gsym.cxx
//  Copyright 2000, LTX Corporation, Westwood, MA.
//
//  Provides an interface to GSYMs, which handle groups of symbols that are on 
//  multiple lines but must be treated as a unit.  Current kinds of GSYMs:
//
//    GSYM_ENUM -- Handles the definition of enums.  For example:
//
//      enum dcv_LoopMode
//         dcv_LoopOff             = 16#400
//         dcv_LoopOnAddress       = 16#500
//         dcv_LoopOnCount         = 16#600
//         dcv_LoopOnAddressCount  = 16#700
//         dcv_ReloadCounter       = 16#30000
//      end_enum
//
//    GSYM_STRUCT -- Handles the definition of internal structs.  For example:
//
//      internal_struct boolean_test
//         const integer             : major_id
//         const integer             : minor_id
//         multisite integer tm_rslt : test_result
//         const pin list[?]         : test_pins
//         const multisite boolean   : sim_value
//         const string[50] bin      : fail_bin
//         const string[?]           : test_text
//      end_struct
// 
//    GSYM_TMETHOD -- Handles the declaration of tmethod args and class vars.
//                    For example:
//
//      tmethod args
//         in pin list[MAX_PINS]  : mask_pins
//         in integer             : pattern_index_number
//         in integer             : ignore_count_val
//      end_args
// 
//      class
//         integer                : total_runs
//      end_class
// 
//  Original author:  Bob Gray, 05/22/2000

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"
#include "include/cedsubs.h"
#include "include/tp.h"
#include "include/dbg_cmds.h"
#include "include/decs.h"
#include "include/gen.h"
#include "include/gsym.hxx"
#include "include/subs.h"
#include "include/cmanag.h"
#include "include/edsym.h"
#include "include/ltx2_debug.h"
#include "include/ltx2_error.h"
#include "include/statement.h"
#include "include/tc_tmethod.h"

/* #define GSYM_DEBUG     // Uncomment and recompile to debug */

extern BOOL debug_offsets;

PRIVATE STMT_SYM_LIST *add_stmt_sym_list(STMT_SYM_LIST* &list, STMT *front_stmt,                                         STMT *stmt);
PRIVATE STMT_SYM_LIST *append_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt);
PRIVATE void del_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt);
PRIVATE void remove_stmt_sym_list(STMT_SYM_LIST* &list);


/*********************  PUBLIC METHODS FOR GSYM  ***************************/

BOOL GSYM::resume_num = RESUME_OKAY;

const char *GSYM::no_resume_text[NO_RESUME_MAX + 1] = 
    {
    "INTERNAL ERROR: Bad index for GSYM::no_resume_text",
    "struct has changed",
    "Test method arguments or class variables have changed"
    };
    

/*-h-  void GSYM::dump()
 *
 *     Dump GSYM data structures.
 */ 

void GSYM::dump()
{
    debug_pf("GSYM dump: gsym_size=%ld\n", gsym_size);
    gsym_size = 0;
}


/********************  PUBLIC METHODS FOR GSYM_ENUM  *********************/

/*-h-  void GSYM_ENUM::add_entry(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be added
 * 
 *     Add the struct field declarations in stmt.  First find the statement 
 *     in front of stmt so that the new declarations will be added in the 
 *     correct place in the entry list.
 */ 

void GSYM_ENUM::add_entry(STMT *stmt)
{
#ifdef GSYM_DEBUG
    if (stmt && stmt->txt)
        {
        debug_pf("GSYM_ENUM::add_entry: stmt='%s' (stmt->s_type=%d)\n",
                 stmt->txt, stmt->s_type);
        }
#endif

    STMT_SYM_LIST *new_entry;

    if (!cur_mod)  // Predeclared enum (see init_sym() in "symbol.cxx") 
        {
        new_entry = append_stmt_sym_list(entries, stmt);
        }
    else  // User-defined enum (not tested!)
        {
        STMT *front_stmt = NULL;
        for (STMT *s = stmt->prev; s && s->s_type != BEGIN_ENUM; s = s->prev)
            {
            if (s->s_type == ENUM_ENTRY)
                {
                front_stmt = s;
                break;
                }
            }
        new_entry = add_stmt_sym_list(entries, front_stmt, stmt);
        }

    // This code requires that only one enum entry is defined per line
    for (STMT_SYM_LIST *entry = new_entry; entry; entry = entry->next)
        {
        SYMBOL *sym = new_entry->sym;
        if (!(sym->flags & ST_ENUM_VALUE_SET))  // Value not set using '='
            { 
            if (new_entry == entries)           // First entry
                sym->value.vals.val = 0;
            else                                // Later entry
                sym->value.vals.val = new_entry->prev->sym->value.vals.val + 1;
            }
//printf("add_entry: sym='%s' (%x), sym->value.vals.val=%d\n",sym->name,sym,sym->value.vals.val);
        }

#ifdef GSYM_DEBUG
    debug_pf("GSYM_ENUM::add_entry: (end)\n");
    dump();
#endif
}


/*-h-  void GSYM_ENUM::remove_entry(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be removed
 * 
 *     Remove the entry enum in stmt from entries list.
 */ 

void GSYM_ENUM::remove_entry(STMT *stmt)
{
    del_stmt_sym_list(entries, stmt);
}


/*-h-  SYMBOL *GSYM_ENUM::create_enum_entry(E_TERM *expr)
 *
 *     Create an enum_entry symbol.
 */ 

SYMBOL *GSYM_ENUM::create_enum_entry(E_TERM *expr)
{
    return NULL;
}


/*-h-  void GSYM_ENUM::dump()
 *
 *     Dump GSYM_ENUM data structures.
 */ 

void GSYM_ENUM::dump()
{
    GSYM::dump();
    debug_pf("GSYM_ENUM dump:\n");
    dump_stmt_sym_list("Dump of entries:", entries);
}


/********************  PUBLIC METHODS FOR GSYM_STRUCT  *********************/

/*-h-  void GSYM_STRUCT::add_entry(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be added
 * 
 *     Add the struct field declarations in stmt.  First find the statement 
 *     in front of stmt so that the new declarations will be added in the 
 *     correct place in the entry list.
 */ 

void GSYM_STRUCT::add_entry(STMT *stmt)
{
#ifdef GSYM_DEBUG
    if (stmt && stmt->txt)
        {
        debug_pf("GSYM_STRUCT::add_entry: stmt='%s' (stmt->s_type=%d)\n",
                 stmt->txt, stmt->s_type);
        }
#endif

    // For predeclared_syms (see init_sym() in "symbol.cxx") 
    if (!cur_mod)
        {
        append_stmt_sym_list(entries, stmt);
        gsym_size = compute_offsets(entries, 0);
        return;
        }

    // For user-defined structs (not tested!)
    STMT *front_stmt = NULL;
    for (STMT *s = stmt->prev; s && s->s_type != BEGIN_STRUCT; s = s->prev)
        {
        if (s->s_type == VARIABLE_DECLARATION)
            {
            front_stmt = s;
            break;
            }
        }

    add_stmt_sym_list(entries, front_stmt, stmt);
    gsym_size = compute_offsets(entries, 0);
    GSYM::resume_num = NO_RESUME_STRUCT;

#ifdef GSYM_DEBUG
    debug_pf("GSYM_STRUCT::add_entry: (end)\n");
    dump();
#endif
}


/*-h-  void GSYM_STRUCT::conformant_field_offset(SYMBOL *sym_arg)
 *
 *     SYMBOL *sym_arg  - symbol for conformant field
 * 
 *     Uses conformant struct descriptor (see push_cstruct_descr() in
 *     "gen_fct.c" for format) to find and return the conformant field
 *     offset for "sym".
 */ 

INT GSYM_STRUCT::conformant_field_offset(SYMBOL *sym_arg)
{
    return (-sym_arg->offset * 2 - 1) * sizeof(LWORD);
}


/*-h-  void GSYM_STRUCT::conformant_field_offset(SYMBOL *sym_arg)
 *
 *     SYMBOL *sym_arg  - symbol for conformant field
 * 
 *     Uses conformant struct descriptor (see push_cstruct_descr() in
 *     "gen_fct.c" for format) to find and return the size of conformant 
 *     field for "sym".
 */ 

INT GSYM_STRUCT::conformant_size_offset(SYMBOL *sym_arg)
{
    return (-sym_arg->offset * 2) * sizeof(LWORD) + sizeof(LWORD);
}


/*-h-  void GSYM_STRUCT::remove_entry(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be removed
 * 
 *     Remove the struct field declarations in stmt from entries list.
 */ 

void GSYM_STRUCT::remove_entry(STMT *stmt)
{
    del_stmt_sym_list(entries, stmt);
    gsym_size = compute_offsets(entries, 0);
    GSYM::resume_num = NO_RESUME_STRUCT;
}


/*-h-  void GSYM_STRUCT::dump()
 *
 *     Dump GSYM_STRUCT data structures.
 */ 

void GSYM_STRUCT::dump()
{
    GSYM::dump();
    debug_pf("GSYM_STRUCT dump:\n");
    dump_stmt_sym_list("Dump of entries:", entries);
}


/********************  PUBLIC METHODS FOR GSYM_TMETHOD  ********************/
 
/*-h-  void GSYM_TMETHOD::GSYM_TMETHOD(MOD_BUFF *mb)
 *
 *     GSYM_TMETHOD constructor.
 */ 

GSYM_TMETHOD::GSYM_TMETHOD(MOD_BUFF *mb)
    : GSYM()
{
    all_but_args_size = sizeof(CLASS_HDR);
    change_flags = 0;
    header_class_data_size = sizeof(CLASS_HDR);
    patch_info_size = 0; 

    mod_buff = mb;
    class_vars = NULL;
    procs = NULL;
    tmethod_args = NULL;

    debug_offsets = NO;
}


/*-h-  void GSYM_TMETHOD::add_class_decl(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be added
 * 
 *     Add declarations in stmt to class_vars.
 */ 

void GSYM_TMETHOD::add_class_decl(STMT *stmt)
{
    add_stmt_sym_list(class_vars, NULL, stmt);

    // Update offsets and sizes 
    for (DECL_LIST *id = stmt->typ.decl.identifiers; id; id = id->next)
        {
        SYMBOL *p = id->sym;
        p->offset = header_class_data_size;   // Next class var goes at end of class data
        if (p->dinit)
            p->dinit->address = p->offset;
        header_class_data_size += b_size_sym(p);
        all_but_args_size += b_size_sym(p);
        }

    // Update tmethod offsets
    compute_tmethod_arg_offsets();

    change_flags |= CLASS_VAR_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}


/*-h-  void GSYM_TMETHOD::remove_class_decl(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be removed
 * 
 *     Remove declarations in stmt from class_vars.
 */ 

void GSYM_TMETHOD::remove_class_decl(STMT *stmt)
{
    if (class_vars)
        del_stmt_sym_list(class_vars, stmt);

    change_flags |= CLASS_VAR_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}


/*-h-  void GSYM_TMETHOD::add_tmethod_arg(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be added
 * 
 *     Add the declarations in stmt to the proper list.  First find the 
 *     in front of stmt so that the new declarations will be added in the 
 *     correct place in the list.
 */ 

void GSYM_TMETHOD::add_tmethod_arg(STMT *stmt)
{
#ifdef GSYM_DEBUG
    if (stmt && stmt->txt)
        {
        debug_pf("GSYM_TMETHOD::add_tmethod_arg: stmt='%s' (type=%d)\n",stmt->txt,stmt->s_type);
        }
#endif

    recompute_tmethod_args();  // BOBG: Add temporarily to see if BigMethod bug disappears!!

    change_flags |= TMETHOD_ARG_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}


/*-h-  void GSYM_TMETHOD::remove_tmethod_arg(STMT *stmt)
 *
 *     STMT  *stmt  - stmt whose declarations need to be removed
 * 
 *     Remove declarations in stmt from the proper list.
 */ 

void GSYM_TMETHOD::remove_tmethod_arg(STMT *stmt)
{
#ifdef GSYM_DEBUG
    if (stmt && stmt->txt)
        {
        debug_pf("GSYM_TMETHOD::remove_tmethod_arg: stmt='%s' (type=%d)\n", stmt->txt,stmt->s_type);
        }
#endif

    change_flags |= TMETHOD_ARG_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}


/*-h-  void GSYM_TMETHOD::add_proc_sym(SYMBOL *sym_arg)
 *
 *     SYMBOL   *sym_arg  - Proc symbol to add
 * 
 *     Add sym to procs list.
 */ 

void GSYM_TMETHOD::add_proc_sym(SYMBOL *sym_arg)
{
#ifdef GSYM_DEBUG
    if (sym_arg && sym_arg->name)
        {
        debug_pf("GSYM_TMETHOD::add_proc_sym: sym='%s' (%lx), flags=%x\n",
                  sym_arg->name, (long)sym_arg, sym_arg->flags);
        }
#endif

    procs = add_symbol_list(procs, sym_arg);
}


/*-h-  void GSYM_TMETHOD::remove_proc_sym(SYMBOL *sym_arg)
 *
 *     SYMBOL   *sym_arg  - Proc symbol to remove
 * 
 *     Remove sym from procs list, and set it to undefined.
 */ 

void GSYM_TMETHOD::remove_proc_sym(SYMBOL *sym_arg)
{
#ifdef GSYM_DEBUG
    if (sym_arg && sym_arg->name)
        {
        debug_pf("GSYM_TMETHOD::remove_proc_sym: sym='%s' (%lx), flags=%x\n",
                  sym_arg->name, (long)sym_arg, sym_arg->flags);
        }
#endif

    procs = del_sym_list(procs, sym_arg);
    sym_arg->flags &= ~ST_DEFINED;
}


/*-h-  LWORD GSYM_TMETHOD::get_class_master_size()
 *
 *  Return size of class master, which consists of CLASS_HDR
 *  and class DINITs.
 */
 
LWORD GSYM_TMETHOD::get_class_master_size()
{
    LWORD size = sizeof(CLASS_HDR);
    for (STMT_SYM_LIST *entry = class_vars; entry; entry = entry->next)
        {
        if (entry->sym->dinit)
            size += dinit_size(entry->sym->dinit);
        }
    return size;
} 


/*-h-  BOOL GSYM_TMETHOD::make_class_master(CLASS_HDR& *class_hdr)
 *
 *     CLASS_HDR&  *class_hdr  - Pointer to class header and class data 
 *                               (if any data initialized).  
 *
 *  Make a class master instance by filling in fields of class_hdr and
 *  copying over class data initialization if there are any DINIT records.
 *  Returns: YES if class has at least one DINIT record; NO otherwise.
 *
 *  IMPORTANT: This function assumes that the space for a class master
 *             of size header_class_data_size has been allocated.  This
 *             design was done to efficiently support both make_clstab() 
 *             in "gen.c" and add_tmethod_module() in "debugger.cxx".
 */

BOOL GSYM_TMETHOD::make_class_master(CLASS_HDR *class_hdr)
{
    // Initialize class_hdr fields.  Initialize entry_size to 128 LWORDs more 
    // than all_but_args_size.  This is just a guess to avoid wasting too much 
    // space while lowering number of calls to tc_realloc().  When more space 
    // is needed, the TC's mtp_proc_call() will call tc_tmethod_enlarge().

    class_hdr->header_class_data_size = header_class_data_size;
    class_hdr->all_but_args_size = all_but_args_size;
    class_hdr->entry_size = all_but_args_size + 128 * sizeof(LWORD);

    // Put DINITs together for TC
    DINIT *dinit;
    LWORD size;
    DINIT *last_dinit = NULL;
    BYTE  *p = (BYTE *)class_hdr + sizeof(CLASS_HDR);

    for (STMT_SYM_LIST *entry = class_vars; entry; entry = entry->next)
        {
        dinit = entry->sym->dinit;
        if (dinit)
            {
            size = dinit_size(dinit);
            memcpy(p, dinit, size);
            last_dinit = (DINIT *) p;
            p += size;
            }
        }

    // Last DINIT record must have DI_LAST or-ed into typ
    if (last_dinit) 
        {
        last_dinit->typ |= DI_LAST;
        return YES;
        }

    return NO;
} 


/*-h-  void GSYM_TMETHOD::start_edit()
 *
 *     Prepare to edit -- called by MTP_PROC_MGR::startEdit() in
 *     "editor/mtp_proc_mgr.cxx". 
 */ 

void GSYM_TMETHOD::start_edit()
{
    change_flags = 0;
}


/*-h-   void GSYM_TMETHOD::end_edit()
 * 
 *      Handle changes to arguments and class variables in test method by
 *      calling changed_declaration() for all of the appropriate kind of
 *      argument or variable.  This is necessary because a change in one
 *      kind of argument or variable causes the offsets to change in all 
 *      arguments or variables of that kind.
 */

void GSYM_TMETHOD::end_edit()
{
    if (!change_flags)  
        return;

    // Recompute test method argument offsets and run changed_declaration()
    recompute_tmethod_args();
    for (STMT_SYM_LIST *entry = tmethod_args; entry; entry = entry->next)
        changed_declaration(entry->sym);
}


/*-h-  void GSYM_TMETHOD::remove_all_class_vars()
 *
 *     Remove all class vars.
 */ 

void GSYM_TMETHOD::remove_all_class_vars()
{
    if (!class_vars)
        return;

    remove_stmt_sym_list(class_vars);

    change_flags |= CLASS_VAR_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}


/*-h-  void GSYM_TMETHOD::remove_all_tmethod_args()
 *
 *     Remove all test method argument declarations.  
 *     Update offsets for tmethod args, const args, and class vars.
 */ 

void GSYM_TMETHOD::remove_all_tmethod_args()
{
    if (!tmethod_args)
        return;

    remove_stmt_sym_list(tmethod_args);
    compute_tmethod_arg_offsets();

    change_flags |= TMETHOD_ARG_CHANGE;
    change_flags |= CLASS_VAR_CHANGE;
    GSYM::resume_num = NO_RESUME_TMETHOD;
}

    
/*-h-  void GSYM_TMETHOD::remove_all_tmethod_procs()
 *
 *     Remove all test method procedures.
 */ 

void GSYM_TMETHOD::remove_all_tmethod_procs()
{
    if (!procs)
        return;

    for (SYM_LIST* sl = procs; sl; sl = sl->next)
        remove_proc_sym(sl->sym);
}


/*-h-  void GSYM_TMETHOD::dump()
 *
 *     Dump GSYM_TMETHOD data structures.
 */ 

void GSYM_TMETHOD::dump()
{
    GSYM::dump();
    debug_pf("GSYM_TMETHOD dump:\n");
    debug_pf("    header_size            =%5d\n",  sizeof(CLASS_HDR)); 
    debug_pf("    class_data_size        =%5ld\n", header_class_data_size - sizeof(CLASS_HDR));
    debug_pf("    header_class_data_size =%5ld\n", header_class_data_size); 
    debug_pf("    patch_info_size        =%5ld\n", all_but_args_size - header_class_data_size);
    debug_pf("    all_but_args_size      =%5ld\n", all_but_args_size); 
    dump_stmt_sym_list("Dump of tmethod_args:", tmethod_args);
    dump_stmt_sym_list("Dump of class_vars:", class_vars);
    dump_sym_list("Dump of procs:", procs);
}


/********************  PRIVATE METHODS FOR GSYM_TMETHOD  ********************/

void GSYM_TMETHOD::compute_patch_info_size()
{
    LWORD l_size = 0;
    for (STMT_SYM_LIST *p = tmethod_args; p; p = p->next)
        {
        if (p->sym->sym_class == SC_TMETHOD_REFPARM || 
            (p->sym->sym_class == SC_TMETHOD_PARM && (p->sym->flags & ST_CONF_ARR)))
            {
            l_size += 2 * sizeof(LWORD);  // Arg needs 2 LWORDS for patch info
            }
        }
    patch_info_size = l_size;
}


void GSYM_TMETHOD::compute_tmethod_arg_offsets()
{
    if (!tmethod_args)
        return;

    // Compute offsets.  Initial offset subtracts sizeof(FRAME) because
    // parm_offsets() adds sizeof(FRAME) to initial offset.  If there are 
    // patch args, the TC requires an extra LWORD -- see mtp_proc_call().
    LWORD initial_offset = all_but_args_size - sizeof(FRAME);
    if (patch_info_size > 0)
        initial_offset += sizeof(LWORD);

    LWORD offset = parm_offsets_and_size(tmethod_args, initial_offset);
}


/*-h-  void GSYM_TMETHOD::recompute_tmethod_args()
 *
 *     Recompute all test method args and call changed_declaration.
 */ 

void GSYM_TMETHOD::recompute_tmethod_args()
{
    EDBUFF *eb;
    STMT   *last_s, *s;

#ifdef GSYM_DEBUG
    debug_pf("GSYM_TMETHOD::recompute_tmethod_args (top)\n"); 
#endif

    // Find BEGIN_TMETHOD_ARGS
    for (eb = mod_buff->ed_buffs; eb; eb = eb->next)
        {  
        if (eb->binfo->top_s->typ.pinfo->flags & PI_VARS)  // Environment buffer?
            break;
        }  

    if (!eb)
        return;

    remove_all_tmethod_args();

    for (s = eb->binfo->top_s; s; s = s->next)
        {  
        if (s->s_type == BEGIN_TMETHOD_ARGS)
            break;
        if (s->s_type == END_ARGS)
            return;
        }  

    if (!s)
        return;

    last_s = s;
    for (s = s->next; s && s->s_type != END_ARGS; s = s->next)
        {
        if (parameter_decl(s->s_type) && s->status == NO_ERROR)
            {
            add_stmt_sym_list(tmethod_args, last_s, s);
            last_s = s;
            }
        }

    compute_patch_info_size();     // Next 2 lines use patch_info_size
    all_but_args_size = header_class_data_size + patch_info_size;
    compute_tmethod_arg_offsets();  

    // Or-in TMETHOD_ARG_CHANGE to change_flags unless s is NULL, which only
    // happens when the program is loading.  Checking whether s is NULL is an
    // optimization: The TMETHOD_ARG_CHANGE flag causes changed_declaration
    // to be called, and there's no need to change any declarations when a 
    // program is loading.
    if (s)
        change_flags |= TMETHOD_ARG_CHANGE;

#ifdef GSYM_DEBUG
    debug_pf("GSYM_TMETHOD::recompute_tmethod_args (bottom)\n"); 
    GSYM_TMETHOD::dump();
#endif
}


/*************************  PROTECTED METHODS FOR GSYM *************************/

/*-h-  LWORD GSYM::compute_offsets(STMT_SYM_LIST *list, LWORD offset)
 * 
 *     STMT_SYM_LIST   *list  - list of symbols
 *     LWORD           offset - starting offset
 * 
 *     Calculates the correct offsets (in bytes) for each symbol in list.
 */
                       
LWORD GSYM::compute_offsets(STMT_SYM_LIST *list, LWORD offset)
{
    return compute_offsets(list, NULL, offset);
}


/*-h-  LWORD GSYM::compute_offsets(STMT_SYM_LIST *list1, STMT_SYM_LIST *list2,  LWORD offset)
 * 
 *      STMT_SYM_LIST   *list1 - list of symbols
 *      STMT_SYM_LIST   *list2 - list of symbols
 *      LWORD           offset - starting offset
 * 
 *      Calculates the correct offsets (in bytes) for each symbol in list1 and
 *      list2.
 */
                       
LWORD GSYM::compute_offsets(STMT_SYM_LIST *list1, STMT_SYM_LIST *list2, LWORD offset)
{ 
    LWORD    old_offset;
    STMT_SYM_LIST *p;

    if (debug_offsets)
        debug_pf("compute_offsets\n");

    INT conf_field_num = 0;
    for (p = list1; p; p = p->next)
        {
        old_offset = p->sym->offset;
        p->sym->offset = offset;

        // Conformant fields are given negative numbers.
        // Increment offset for non-conformant fields.
        if (b_size_sym(p->sym) == 0)
            p->sym->offset = --conf_field_num;  
        else
            offset += b_size_sym(p->sym); 

        if ((p->sym->flags & ST_DEFINED) && (p->sym->offset != old_offset) && (p->sym->used))
            ;//changed_sym_offset(compile_sym);  // BOBG
        
        // Since offset may have changed, update dinit address
        if (p->sym->dinit)
            p->sym->dinit->address = p->sym->offset;

        if (debug_offsets)
            debug_pf("   %24.24s: flags=%x, offset  %4lx -> %4lx  (%ld), base_typ=%lx\n",
                     p->sym->name, p->sym->flags, old_offset, p->sym->offset, p->sym->offset,
                     p->sym->typ.base_typ);
        }

    for (p = list2; p; p = p->next)
        {
        old_offset = p->sym->offset;
        p->sym->offset = offset;
        if (debug_offsets)
            debug_pf("   %24.24s: flags=%x, offset  %4lx -> %4lx  (%ld), base_typ=%lx\n",
                     p->sym->name, p->sym->flags, old_offset, offset, offset,
                     p->sym->typ.base_typ);
        offset += b_size_sym(p->sym); 

        // Since offset may have changed, update dinit address
        if (p->sym->dinit)
            p->sym->dinit->address = p->sym->offset;

        if ((p->sym->flags & ST_DEFINED) && (p->sym->offset != old_offset) && (p->sym->used))
            ;//changed_sym_offset(compile_sym);  // BOBG
        }

    nconf_fields = -conf_field_num;

    return offset;
}


/***************  PRIVATE FUNCTIONS USED BY GSYM METHODS *********************/

/*-h-  STMT_SYM_LIST *add_stmt_sym_list(STMT_SYM_LIST* &list, STMT *front_stmt,
 *                                      STMT *stmt)
 *
 *     STMT_SYM_LIST* &list       - list to add to 
 *     STMT           *front_stmt - stmt whose entries are just in front of 
 *                                  new ones
 *     STMT           *stmt       - stmt whose entries need to be added
 * 
 *     Add stmt_sym entries for each symbol declared in stmt.  
 *     These entries are added after the entries belonging to front_stmt.
 *     Return last entry added.
 */ 

PRIVATE STMT_SYM_LIST *add_stmt_sym_list(STMT_SYM_LIST* &list, STMT *front_stmt,
                                         STMT *stmt)
{
    STMT_SYM_LIST *back_entry, *front_entry, *last_entry, *entry;

    // Set front_entry to last entry belonging to front_stmt, and
    front_entry = NULL;
    for (entry = list; entry; entry = entry->next)
        {
        if (entry->stmt == front_stmt)
            front_entry = entry;
        if (front_entry && entry->stmt != front_stmt)
            break;
        }

    // Set back_entry to point to entry that will be in back of added entries
    if (front_entry)
        back_entry = front_entry->next;
    else
        back_entry = list;

    // Add new entries between front_entry and back_entry
    DECL_LIST *id_list = stmt->typ.decl.identifiers;
    last_entry = front_entry;
    if (id_list)
        {
        for (DECL_LIST *id = id_list; id; id = id->next)
            {
            entry = (STMT_SYM_LIST *) calloc(1, sizeof(STMT_SYM_LIST)); 
            if (last_entry)
                last_entry->next = entry;
            else
                list = entry;
            entry->sym  = id->sym;
            entry->stmt = stmt;
            entry->prev = last_entry;
            last_entry = entry;
            }
        entry->next = back_entry;
        }

    // If entry is last in list, set list's prev pointer to point at it
    if (!entry->next)
        list->prev = entry;

    return entry;
}


/*-h-  STMT_SYM_LIST *append_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt)
 *
 *     STMT_SYM_LIST* &list       - list to append to 
 *     STMT           *stmt       - stmt whose entries need to be added
 * 
 *     Append to list: all stmt_sym entries belonging to stmt.
 *     Return last new entry that was appended.
 */ 

PRIVATE STMT_SYM_LIST *append_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt)
{
    STMT_SYM_LIST *last_entry, *entry;

    // Set last_entry to last entry in list or to NULL if list empty
    last_entry = (list ? list->prev : NULL);

    // Append new entries 
    DECL_LIST *id_list = stmt->typ.decl.identifiers;
    if (id_list)
        {
        for (DECL_LIST *id = id_list; id; id = id->next)
            {
            entry = (STMT_SYM_LIST *) calloc(1, sizeof(STMT_SYM_LIST)); 
            if (last_entry)
                last_entry->next = entry;
            else
                list = entry;
            entry->sym  = id->sym;
            entry->stmt = stmt;
            entry->prev = last_entry;
            last_entry = entry;
            }
        entry->next = NULL;
        }

    list->prev = entry;  // list's prev pointer points to end of list
    return entry;
}


/*-h-  void del_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt)
 * 
 *     STMT_SYM_LIST* &list   - list to delete from
 *     STMT           *stmt   - stmt whose entries need to be deleted
 * 
 *     Delete from list: all stmt_sym entries belonging to stmt.
 */ 

PRIVATE void del_stmt_sym_list(STMT_SYM_LIST* &list, STMT *stmt)
{
    STMT_SYM_LIST *back_entry, *front_entry, *last_entry, *entry, *next_entry;

#ifdef GSYM_DEBUG
    if (stmt && stmt->txt)
        {
        debug_pf("del_stmt_sym_list: stmt='%s' (type=%d)\n",stmt->txt,stmt->s_type);
        }
#endif

    // Set front_entry to entry just in front of entries belonging to stmt.
    // If no such entry, it will be set to NULL.
    front_entry = NULL;
    last_entry = NULL;
    for (entry = list; entry; entry = entry->next)
        {
        if (entry->stmt == stmt)
            {
            front_entry = last_entry;
            break;
            }
        last_entry = entry;
        }

    // If entry is NULL, there's nothing to delete
    if (!entry)
        return;

    // For each entry belonging to stmt: Undefine symbol and free entry.
    // Set back_entry to point to first entry in back of these.
    back_entry = NULL;
    entry = (front_entry ? front_entry->next : list);

    next_entry = entry->next;
    for ( ; entry; entry = next_entry)
        {
        // Just in case entry gets freed
        next_entry = entry->next;
        
        if (entry->stmt == stmt)
            {
            free(entry);
            }
        else
            {
            back_entry = entry;
            break;
            }
        }

    // Hook up front_entry and back_entry to point at each other
    if (front_entry)
        front_entry->next = back_entry;
    else
        list = back_entry;

    if (back_entry)
        back_entry->prev = front_entry;

    // If no back_entry, then front_entry is end of list.
    // Set list's prev pointer to point at it.
    if (!back_entry)
        list->prev = front_entry;
}


/*-h-  void remove_stmt_sym_list(STMT_SYM_LIST* &list)
 * 
 *     STMT_SYM_LIST* &list   - list to remove
 * 
 *     Remove entire list and free allocated space.
 */ 

PRIVATE void remove_stmt_sym_list(STMT_SYM_LIST* &list)
{
    STMT_SYM_LIST *last_entry = NULL;
    for (STMT_SYM_LIST *entry = list; entry; entry = entry->next)
        {
        if (last_entry)
            free(last_entry);
        last_entry = entry;
        }

    if (last_entry)
        free(last_entry);

    list = NULL;
}
