/* gen.h -- header file for back end
 *
 *  This header file is the property of LTX Corporation.
 *
 *             Copyright 1985 - 1991 , LTX Corporation
 *
 *  REVISION HISTORY  : most recent first 
 *
 *  02-10-03    phu     Alignment proj: change tput, tarr and tend data
 *                      from WORD pointer to LWORD pointer.
 *  02-04-25    ming    Removed MODEV related stuff. -- ALIGNMENT project
 */ 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/tp.h"
#include "include/modev.h"
#include "include/cmanag.h"

#ifndef GEN_H 
#define GEN_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Macro that guards against cur_stk going negative.  If cur_stk is negative,
 * then stack_growth field in PROC_BLOCK can be negative.  This can cause
 * data corruption in the TC since stack_growth is used when a procedure's
 * stack top is set -- see adj_fp() in "tc/tc_debuglib.c".
 */
#define  decrement_cur_stk(n)  \
         cur_stk = (cur_stk > (n) ? cur_stk - (n) : 0)


/* offset list for sap instruction offsets */
            
typedef struct o_list O_LIST;
struct o_list
    {
    O_LIST  *next;
    LCOUNT  offset;
    };

/* procedure list */

typedef struct proc_list PROC_LIST;
struct proc_list
    {
    PROC_LIST   *next;  
    COUNT       proc_num;
    STMT        *s_q;   
    PROC_INFO   *pinfo;
    };
                
/* proc_block list */

typedef struct pb_list PB_LIST;
struct pb_list
    {
    PB_LIST     *next;  
    PROC_BLOCK  *pb;
    };
                  
/* externs */

extern     LWORD       *tarr;
extern     LWORD       *tput;
extern     LWORD       *stack_use;
extern     LWORD       cur_stk;
extern     LWORD       *tend;
extern     LWORD       *proc_code;
extern     LWORD       proc_pc;
extern     STMT        *cur_stmt;
extern     COUNT       g_indent;
extern     BOOL        gen_debug;
 
/* function prototypes for ../ltx2/gen.c */
 
extern     STMT         *g_find_hwm (STMT *begin, STMT *end);
extern     VOID         g_add_brkpt (STMT *s);
extern     VOID         g_delete_brkpt (STMT *s);
extern     VOID         g_resolve_jump (STMT *s_label, COUNT label, STMT *s_ref);
extern     VOID         g_resolve_stmt (STMT *s, PROC_INFO *pinfo, BOOL fix_statics);
extern     VOID         g_resolve_stmt_q (STMT *s_q, PROC_INFO *pinfo, BOOL fix_statics);
#ifdef UNUSED_CADENCE
extern     STMT         *g_stmt (STMT *s);
extern     STMT         *g_stmt_immed (STMT *s, BOOL imm);
extern     LCOUNT       g_stmt_q (STMT *s_q);
#endif // UNUSED_CADENCE
extern     PROC_BLOCK   *gen_make_proc (COUNT proc_no, STMT *s_q, LCOUNT csize, PROC_INFO *pinfo, BOOL fix_statics);
extern     PROC_LIST    *gen_proc_list (STMT *s_q, COUNT *proc_cnt, COUNT *max_proc);
extern     VOID         gen_vti (STMT *s_q, TEXT *fname);
extern     CLSTAB_ENTRY *make_clstab (LWORD& max_mod_id, LWORD& clstab_size);

#ifdef  _LTX_CXX
    }
#endif

#endif /* GEN_H */
