/* for stat_disp.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  00-11-01    yam     Added "add/del -tmlocal sms/dpro support" LTXun11457
 *  12-Aug-94   alb     added prototype for move_point
 *  04/22/94    alb     added prototype of adjust_scroll_sym
 *  03/11/94    alb     changed format() to sd_format(): name conflict with
 *                      plot routine
 *  03/05/94    alb     Restored some variable prototypes.
 *  12/15/93    Alski   Removed variable prototypes.
 *  11/07/91    Ruth    ANSI TASK FORCE
 *  07/22/91    JHP     Changed name of delete to delete_cxx (delete is reserved 
 *                      word in C++)
 *  02/04/91    Ruth    Created for ansi and C++
*/


#ifndef STAT_DISP_H 
#define STAT_DISP_H 

#include <util/ltx_trans_path.h>
#include "include/key_def.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern VOID          add (TOK_LINE *line, int is_multisite = 0);
extern VOID          create (TOK_LINE *line);
extern VOID          delete_cxx (TOK_LINE *line);
extern VOID          del_grp (TOK_LINE *line);
extern VOID          display (TOK_LINE *line);
extern VOID          examine (TOK_LINE *line, BOOL confirm = YES);
extern VOID          ex_mem (TOK_LINE *line);
extern BASE_TYP      find_typ (TEXT *str);
extern VOID          sd_format (TOK_LINE *line);
extern VOID          inq (void);
extern VOID          list (void);
extern VOID          pr_statpg (TOK_LINE *line);
extern VOID          pr_append_statpg (TOK_LINE *line);
extern VOID          show (TOK_LINE *line);
extern VOID          stat_disp (void);
extern VOID          status_cleanup (void);
extern BOOL          do_sd_kd (TOK_LINE *line);
extern VOID          pr_sd_kd (KEY_DEF *trans, COUNT key);
extern VOID          sd_fl (TOK_LINE *line);
extern VOID          sd_del_all_grps (void);
extern VOID          sd_del_one_grp (SDBUF *grp, BOOL display);
extern VOID          sd_delete (TOK_LINE *line, int is_multisite = 0);
extern VOID          title (TOK_LINE *line);
extern VOID          subtitle (TOK_LINE *line);
extern VOID          xaxis (TOK_LINE *line);
extern VOID          yaxis (TOK_LINE *line);
extern VOID          grid (TOK_LINE *line);
extern VOID          scale (void);
extern VOID          units (void);
extern BOOL          current_proc_active (PROC_INFO *pinfo); 
extern VOID          update_sd_tester_banner (void);
extern VOID          adjust_scroll_sym (SDBUF *cur_sdbuf, SYMBOL_LIST *symlist); 
extern VOID          move_point (TOK_LINE *line);

extern VOID          sd_font_size(int size);
extern VOID          sd_html_errors(int levels = 0);
extern VOID          sd_debug_msg(const char* msg, ...);

extern BYTE        *sw_buf_ptr;
extern LOC_INFO    *active_locals;
extern COUNT plot;
extern WORD graph_type;
extern LCOUNT lindex;
extern LCOUNT hindex;
extern DEF_FORMAT boolean_fmt;
extern DEF_FORMAT short_fmt;
extern DEF_FORMAT integer_fmt;
extern DEF_FORMAT word_fmt;
extern DEF_FORMAT lword_fmt;
extern DEF_FORMAT float_fmt;
extern DEF_FORMAT double_fmt;
extern DEF_FORMAT string_fmt;
extern DEF_FORMAT set_fmt;
extern DEF_FORMAT list_fmt;
extern DEF_FORMAT struct_fmt;
extern COUNT      bit_width;
extern BOOL       output_to_pad;
extern BOOL         file_out;
extern BOOL       CallerIsDel ; 
extern BOOL       CallerIsMultisite;      
extern BOOL       changing_site_selections;    
extern BOOL       changing_line_type;    
extern BOOL       skip_display_update;

#ifdef SD_OBSOLETE
extern HEAD        *cur_grp_ptr;
extern SDBUF       *sdbuf_hdr;
extern SDBUF       *cur_sdbuf; 
#endif

#ifdef  _LTX_CXX
    }
#endif          

#endif
