/* 
 * Internal.c - Parses internal statements for the compiler.  Internal 
 *              statements are only valid in statements with the 
 *              STMT_INTERNAL flag turned on. 
 * 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  97-10-20    jrm     Created function parse_or_call().
 *                      Implemented this new funtion to provide back-compatiblity
 *                      for "on_end_of_wafer" functionality.
 *  97-05-14    rice    SPR 10264, Added "on_end_of_wafer" and "on_end_of_product" procedures.
 *  10-Jan-92   HCM     Added rf02_dispatch
 *  20-Oct-91   JHP     Reordered iff_tab to be correctly in alphabetical order
 *  18-Oct-91   HCM     Added wbs_dispatch
 *  25-Jul-91   Sherryl added calls to active_sites_set in internal_code
 *  02-Apr-91   RTP     Added vms8_mode_dispatch, vms20_mode_dispatch,
 *                      vms8_cal_dispatch, and vms20_cal_dispatch
 *                      separate but equal dispatch routines for vms8 and vms20
 *  14-Mar-91   RTP     Added vms_mode_dispatch and vms_cal_dispatch to list of 
 *                      special interface.  vms_cal_dispatch is temporary.
 *  22-Aug-90   JHP     Added rf01_dispatch to list of special interface  
 *                      functions.  Allows the parameters to be checked for 
 *                      correctness.
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include "include/symbol.h" 
#include "include/lex.h"
#include "include/ltx2.h" 
#include "include/dseg.h" 
#include "include/ltx2_error.h"
#include "include/gen_op_types.h"
#include "include/proc_num.h"
#include "include/ftab.h"
#include "include/editor.h"
#include "include/token.h"
#include "include/internal.h"
#include "include/func_tab.h"
#include "include/panic.h"
#include "include/proc.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/strlib.h"

/*****************************************************************************/
/*                     external declarations                                 */
/*****************************************************************************/


IFF_DESCR *dummy_subr_descr (TEXT *name );

/*****************************************************************************/

PRIVATE TOK_TAB trap_tab[] = {
    {"\03mtp", T_TRP_MTP},
    {"\04step", T_TRP_STEP},
    {"\06t_halt", T_TRP_HALT},
    {"\06t_stop", T_TRP_STOP},
    {"\07bad_iff", T_TRP_BAD_IFF},
    {"\10bad_stmt", T_TRP_BAD_STMT},
    {"\12breakpoint", T_TRP_BRKPT},
    {"\12end_of_pgm", T_TRP_EOP},
    {"\14bad_jmp_addr", T_TRP_BAD_ADDR},
}; 
 
#define NTRAPS  (sizeof (trap_tab) / sizeof (TOK_TAB))

/*  Parameter descriptions for the special interface functions  */

PRIVATE PARM no_parms[] = {
    {{0}}
    };
 
PRIVATE PARM p_on_fault[] = {
    {{ST_LWORD}},
    {{0}}
    };

PRIVATE DIM_LIST conf_arr = {CONF_ONLY, 0, NULL};

PRIVATE PARM p_rf01_dispatch[] = { 
    {{ST_WORD, &conf_arr}, IFF_REF}, 
    {{0}} 
    }; 

PRIVATE PARM p_rf02_dispatch[] = { 
    {{ST_WORD, &conf_arr}, IFF_REF}, 
    {{0}} 
    };

PRIVATE PARM p_vms_mode_dispatch[] = { 
    {{ST_WORD, &conf_arr}, IFF_REF}, 
    {{0}} 
    };

PRIVATE PARM p_wbs_dispatch[] = { 
    {{ST_WORD, &conf_arr}, IFF_REF}, 
    {{0}} 
    };

/*  Procedure declaration descriptions for the special interface functions  
 *  These names are looked up using a binary search and thus must be entered 
 *  in sorted order including the first character which is the length of the 
 *  string */

PRIVATE IFF_DESCR iff_tab[] = { 
    {            "\07on_halt",           ON_HALT,            no_parms,        {0}},
    {            "\07on_load",           ON_LOAD,            no_parms,        {0}},
    {            "\07on_stop",           ON_STOP,            no_parms,        {0}},
    {           "\10on_fault",          ON_FAULT,          p_on_fault,        {0}},
    {           "\10on_start",          ON_START,            no_parms,        {0}},
    {          "\11on_unload",         ON_UNLOAD,            no_parms,        {0}}, 
    {         "\12on_restart",        ON_RESTART,            no_parms,        {0}},
    {       "\14wbs_dispatch",                 0,      p_wbs_dispatch, {ST_FLOAT}},
    {      "\15mtp_execution",          MTP_EXEC,            no_parms,        {0}},
    {      "\15rf01_dispatch",                 0,     p_rf01_dispatch, {ST_FLOAT}}, 
    {      "\15rf02_dispatch",                 0,     p_rf02_dispatch, {ST_FLOAT}},
    {    "\17on_end_of_wafer",   ON_END_OF_WAFER,            no_parms,        {0}},
    {  "\21on_end_of_product", ON_END_OF_PRODUCT,            no_parms,        {0}},
    { "\22vms8_mode_dispatch",                 0, p_vms_mode_dispatch, {ST_FLOAT}},
    {"\23immediate_execution",        IMMED_EXEC,            no_parms,        {0}}, 
    {"\23vms20_mode_dispatch",                 0, p_vms_mode_dispatch, {ST_FLOAT}},
}; 
 
#define NPROCS  (sizeof (iff_tab) / sizeof (IFF_DESCR))

EXPORT const char *internal_code[] = { 
    "dummy_proc on_start",     /* First 2 lines must never change unless */
    "body",                    /* mtp_run_start() in tc/tc_intp.c is also changed */
        "test_set_name (test_name)",       /* tell TC where test_name is */
        "call on_start", 
        "call on_stop", 
        "trap end_of_pgm",
    "end_body", 
 
    "dummy_proc on_restart",
    "body",
        "test_set_name (test_name)",
        "call on_restart", 
        "call on_start",
        "call on_stop", 
        "trap end_of_pgm",
    "end_body", 
 
    "dummy_proc on_load",
    "body",
        "test_set_name (test_name)",
        "call on_load", 
        "trap end_of_pgm",
    "end_body", 
 
    "dummy_proc on_unload",
    "body",
        "call on_unload", 
        "trap end_of_pgm",
    "end_body", 
 
    "dummy_proc on_stop",
    "body",
        " ", 
        "trap t_stop",
    "end_body", 

    "dummy_proc on_halt",
    "body",
        " ", 
        "trap t_halt",
    "end_body",

    "dummy_proc on_fault",
    "body",
        "call on_fault (errnum)",
        "trap end_of_pgm",
    "end_body",
 
    "dummy_proc immediate_execution", 
    "body", 
        " ", 
        "trap end_of_pgm", 
    "end_body",

    "dummy_proc on_end_of_wafer",
    "body",
        "or_call on_end_of_wafer , on_start", 
        "trap end_of_pgm",
    "end_body", 

    "dummy_proc on_end_of_product",
    "body",
        "call on_end_of_product", 
        "trap end_of_pgm",
    "end_body", 

    "dummy_proc mtp_execution",
    "body",
        "mtp_call", 
        "trap mtp",
    "end_body", 
 
    NULL
};

 
/*-h-   VOID parse_mtp_call (s) 
 * 
 *      STMT    *s      - statement to fill 
 *
 *      Parse_mtp_call parses the internal mtp_call statement.
 */                                                       
 
VOID parse_mtp_call (STMT *s)
{ 
    s->s_type = MTP_CALL;
} 


/*-h-   VOID parse_call (s) 
 * 
 *      STMT    *s      - statement to fill 
 *
 *      Parse_call parses the internal call statement.  If the user procedure
 *      exists, and there is no error in the declaration, then it gets called
 *      normally. If the procedure does not exist, a NOP is generated. If there
 *      is an error in the procedure's declaration, then a TRAP_BAD_IFF is
 *      generated.
 */                                                       
 
VOID parse_call (STMT *s)
{ 
 
 
    SYMBOL  *sym; 
    LEX_VAL t;

    t = get_tok(); 
    if (t == L_IDENT) 
        { 
        sym = lookup (curval.vals.id); 
        if ((sym->flags & ST_DEFINED) &&
            ((sym->sym_class == SC_FUNC) || (sym->sym_class == SC_QS_FUNC)))
            {
            if (sym->active_decl->status)  /* error in user function */
                {
                s->s_type = GENERATE_TRAP;
                s->typ.trap_val.trap_level = T_TRP_BAD_IFF;
                s->typ.trap_val.proc_sym = sym;
                while (get_tok() != L_EOL) 
                    ; 
                }
            else
                {
                parse_proc (sym, s, (sym->sym_class == SC_QS_FUNC) ? IS_Q_SAFE : NULL);
                }
            }
        else /* procedure is not defined */
            {
            s->s_type = L_EOL;  
            while (get_tok() != L_EOL) 
                ; 
            } 
        } 
    else /* bad identifier */ 
        {
        panic ("bad identifier in internal call statement: %s", cur_lex_txt(t));
        s->status = UNKNOWN_STMT; 
        }
 
} 

/*-h-   VOID parse_or_call (s) 
 * 
 *      STMT    *s      - statement to fill 
 *
 *      Parse_or_call parses the internal or_call statement.
 *      The first user procedure to exist, in the comma separated list,
 *      gets called provided that there is no error in the declaration.
 *      If no procedure exists, a NOP is generated. If there is an error
 *      in the procedure's declaration, then a TRAP_BAD_IFF is generated.
 */                                                       
 
VOID parse_or_call (STMT *s)
{ 
    SYMBOL  *sym; 
    LEX_VAL t;
    
    t = next_tok(); 
    if (t == L_IDENT) 
        {
        do
            {
            need (L_IDENT);
            sym = lookup (curval.vals.id);
            if ((sym->flags & ST_DEFINED) &&
                ((sym->sym_class == SC_FUNC) || (sym->sym_class == SC_QS_FUNC)))
                {
                if (sym->active_decl->status)  /* error in user function */
                    {
                    s->s_type = GENERATE_TRAP;
                    s->typ.trap_val.trap_level = T_TRP_BAD_IFF;
                    s->typ.trap_val.proc_sym = sym;
                    while (get_tok() != L_EOL);
                    return;
                    }
                else
                    {
                    parse_proc (sym, s, (sym->sym_class == SC_QS_FUNC) ? IS_Q_SAFE : NULL);
                    while (get_tok() != L_EOL);
                    return;
                    }
                }
            }
        while ((t = get_tok()) == O_COMMA);
        
        /* procedure is not defined */
        back_tok(t);
        need (L_EOL);
        s->s_type = L_EOL;
        }
    
    else /* bad identifier */ 
        {
        panic ("bad identifier in internal call statement: %s", cur_lex_txt(t));
        s->status = UNKNOWN_STMT; 
        }
 
} 

/*-h-   VOID parse_trap (s) 
 * 
 *      STMT        *s      - statement to fill 
 *
 *      Parse_trap parses the internal trap statement.  The trap 
 *      statement consists of 'trap' followed by the desired 
 *      trap level 
 */ 
 
VOID parse_trap (STMT *s)
{ 
    COUNT   trap;

    s->s_type = GENERATE_TRAP;
    need (L_IDENT); 
    trap = tok_search (trap_tab, NTRAPS, curval.vals.id);     
    if (!trap) 
        p_error (BAD_TRAP_LEVEL, curval.vals.id); 
    s->typ.trap_val.trap_level = trap; 
}

 
/*-h-   VOID parse_dummy_proc (s) 
 * 
 *      STMT        *s      - statement to fill 
 * 
 *      Parse_dummy_proc parses the internal dummy procedure 
 *      statement.  This statement declares the procedures used 
 *      internally to implement the semantics of the on... 
 *      procedures (e.g. on_start, on_load, on_stop etc) 
 */ 
 
VOID parse_dummy_proc (STMT *s)
{ 
    s->s_type = K_PROCEDURE; 
    need (L_IDENT);
    s->typ.subr.name = strmake (curval.vals.id); 
    if (!dummy_subr_names(curval.vals.id))     
        p_error (BAD_DUMMY_NAME, curval.vals.id);

}

/*-h-   IFF_DESCR *dummy_subr_descr (name)
 *
 *      TEXT    *name       - name of subroutine to look up
 *
 *      Returns a pointer to the descriptor for the special interface
 *      function whose name is given. Returns NULL if no name matches.
 */

IFF_DESCR *dummy_subr_descr (TEXT *name )
    {
    int    j, size;
    TEXT   *q;
    const char *r;
    int    diff, mid, lo, hi;

    size = strlen (name);
    hi = NPROCS;

    for (lo = 0; lo < hi; )
        {
        mid = (hi + lo) >> 1;
        r = iff_tab[mid].name;
        if (!(diff = *r++ - size))
            for (j = 0, q = name; j < size; ++j)
                if ((diff = (*r++ - *q++)))
                    break;
        if (diff < 0)
            lo = mid + 1; 
        else if (!diff)
            return (&iff_tab[mid]);
        else
            hi = mid;
        }

    return (NULL);
    }


/*-h-   LWORD dummy_subr_names (name) 
 * 
 *      TEXT    *name       - name of subroutine 
 * 
 *      Dummy_subr_names returns the special number associated 
 *      with the given name.  If the name is not in the list, 0 
 *      is returned. 
 */ 
 
LWORD dummy_subr_names (TEXT *name)
{ 
    IFF_DESCR   *ifd;

    if ((ifd = dummy_subr_descr (name)))
        return (ifd->pnum);
    else
        return (0);
}


/*-h-   TEXT *dummy_subr_text (proc_num) 
 * 
 *      COUNT       proc_num        - procedure number whose dummy 
 *                                    name is desired 
 * 
 *      Dummy_subr_text returns the text associated with the 
 *      specified internal procedure number. 
 */ 
 
const char *dummy_subr_text (COUNT proc_num)
{ 
    for (INT i = 0; i < NPROCS; i++) 
        if ((int)iff_tab[i].pnum == proc_num) 
            return (iff_tab[i].name + 1);   /* skip length byte */
 
    return (NULL);
}


/*-h-   TEXT *trap_text (trap) 
 * 
 *      COUNT       trap        - trap level 
 * 
 *      Trap_text returns the text that is equivalent to the 
 *      specified trap level 
 */ 
 
const char *trap_text (COUNT trap)
{ 
    PRIVATE TEXT    msg[100];
 
    for (INT i = 0; i < NTRAPS; i++) 
        if (trap_tab[i].typ == trap) 
            return (&(trap_tab[i].name[1])); 
 
    sprintf (msg, "Unknown trap level: %d", trap); 
    return (msg);
 
}
