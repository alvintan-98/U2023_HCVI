/* Include file for editor/edsym.cxx
 * 
 * REVISION HISTORY:
 *  01/29/91    rah created for ansi
*/

#ifndef EDSYM_H
#define EDSYM_H

#include <util/ltx_trans_path.h>
#include "include/ltx2.h" 
#include "include/cmanag.h" 

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern VOID      add_sym_refs (STMT *s); 
extern VOID      changed_declaration (SYMBOL *sym);
extern VOID      changed_proc_def (PROC_INFO *pinfo, STMT *proc);
extern VOID      changed_public_decl (SYMBOL *sym);
extern VOID      changed_use (ENV *tm, BOOL digital);
extern VOID      clear_declaration(SYMBOL *sym);
extern VOID      clear_stmt (STMT *s);
extern VOID      compress_local_statics (PROC_INFO *pinfo);
extern VOID      copy_declaration (SYMBOL *dsym, SYMBOL *sym);
extern VOID      del_proc_def (PROC_INFO *pinfo, STMT *s);
extern VOID      delete_code (STMT *s); 
extern VOID      gcode_stmt (STMT *s);
extern EDBUFF    *get_buff_context(STMT *s);
extern LCOUNT    get_line_no (BUFF_INFO *binfo, STMT *stmt);
extern MOD_BUFF  *get_mod_context (STMT *s);
extern PROC_INFO *get_proc_context (STMT *s);
extern VOID      link_symbols (MOD_BUFF *ubuff, MOD_BUFF *mbuff);
extern VOID      parse_stmt (STMT *s); 
extern VOID      remove_internals_of_stmt (PROC_INFO *pinfo, STMT *s);
extern VOID      remove_local_sym (PROC_INFO *pinfo, SYMBOL *sym);
extern VOID      remove_parm (SYMBOL *sym);
extern VOID      remove_sym_refs (STMT *s); 
extern VOID      reuse_proc (PROC_INFO *pinfo); 
extern VOID      undeclare_proc (STMT *s);
extern VOID      unlink_symbols (MOD_BUFF *ubuff, MOD_BUFF *mbuff);
extern VOID      update_sym_refs (SYMBOL *sym); 
extern VOID      update_sym_refs_module(MOD_BUFF *mbuff);

#ifdef  _LTX_CXX
    }
#endif

#endif 
