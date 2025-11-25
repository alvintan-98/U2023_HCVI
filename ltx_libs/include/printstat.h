/* for printstat.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  
 *  95-10-05    jfs     Fixed proto for status_pr_list and status_pr_set for SPR7549.
 *  95-10-04    jfs     Fixed parameter list on print_group for SPR 7346.
 *  04-21-94    alb     added COUNT * parameter to print_list
 *  09-04-92    alb     spr 3078: added parameter to compute_column_info
 *  30-apr-92   sherryl Changed print_set_item()/print_stat_item()/print_val() signatures
 *                           to pass pointer to row.
 *                      Added print_list_item.
 *  11/18/91    Ruth    TASK FORCE ANSI
 *  10/04/91    JHP     Added check_for_bogus_real()
 *  02/01/91    Ruth    Created for ansi and C++
*/

#ifndef PRINTSTAT_H
#define PRINTSTAT_H

#ifndef SDBUF
#include <util/ltx_trans_path.h>
#include "include/sd_line.h"
#endif

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern LWORD    align_ascii (TEXT *str, LWORD len, SYMBOL_LIST_HEAD *head_ptr, SYMBOL_LIST *item_ptr);
extern VOID     ascii_array_element (SYMBOL_LIST *item_ptr, BYTE **array_ptr, BOOL html=0);
extern VOID     ascii_array_item (SYMBOL_LIST *item_ptr, BOOL html=0);
extern VOID     ascii_entire_array (SYMBOL_LIST *item_ptr, DIM_LIST *dim, BYTE **array_ptr, BOOL html=0);
extern VOID     ascii_list (SYMBOL_LIST_HEAD *head_ptr);
extern VOID     ascii_stat_item (SYMBOL_LIST_HEAD *head_ptr, SYMBOL_LIST *item_ptr);
extern VOID     cat_name (TEXT *str, DIM_LIST *dim, SYMBOL_LIST *item, COUNT col, BYTE **array_ptr, COUNT columns, COUNT col_width, BOOL html=0);
extern VOID     compute_column_info (SYMBOL_LIST_HEAD *head_ptr, COUNT col_offset, 
                                     COUNT *col_width, COUNT *columns, BOOL for_arrays, 
                                     SYMBOL_LIST *item_ptr, BOOL html=0);
extern LWORD    convert_to_ascii (TEXT *str, TYPE_LIST *inp, BASE_TYP typ, COUNT fw, COUNT dp, COUNT base, WORD flags, WORD units, BOOL html=0);
extern BOOL     check_for_bogus_real (DOUBLE num);
extern BOOL     check_for_bogus_float (FLOAT *num);
extern VOID     get_const_lst_set_val (SYMBOL *s, WORD **buf, COUNT *size);
extern VOID     get_const_val (SYMBOL *s, TYPE_LIST *genval, COUNT *size);
extern VOID     get_max_name_len (SYMBOL_LIST_HEAD *head_ptr);
extern BOOL     locs_must_disp (HEAD *grp_ptr);
extern COUNT    print_array_item (SYMBOL_LIST *item_ptr, COUNT row, COUNT col, BOOL html=0);
extern BOOL     print_group (SDBUF *cur_grp_ptr, COUNT row_pos, COUNT col_pos);
extern COUNT    print_list (SYMBOL_LIST_HEAD *head_ptr, COUNT row_pos, 
                            COUNT col_pos, COUNT *scroll_row, BOOL html=0, BOOL tmod=0,
                            BOOL show_scope=0);
extern VOID     print_list_item (WORD *setptr, LCOUNT max_size, COUNT *row, COUNT col, SYMBOL *sym=NULL, \
                                 BOOL html=0);
extern VOID     print_set_item (WORD *setptr, COUNT setlen, COUNT *row, COUNT col);
extern BOOL     print_stat_item (SYMBOL_LIST_HEAD *head_ptr, SYMBOL_LIST *item_ptr, COUNT *row, 
                                 COUNT col, BOOL html=0, BOOL tmod=0);
extern LWORD    base_to_buf (TEXT *buff, COUNT base, LWORD buf_len);
extern COUNT    status_pr_list (WORD *listptr, LCOUNT max_size, TEXT *buf, LCOUNT bufsize, BOOL html=0);
extern COUNT    status_pr_set (WORD *setptr, COUNT setlen, TEXT *buf, LCOUNT bufsize);
extern COUNT    print_title (const char *title, COUNT row, COUNT col, COUNT font, BOOL underline, BOOL html, const char* color = "#CCFFFF");
extern COUNT    end_title (COUNT row, COUNT col, COUNT font, BOOL underline, BOOL html);
extern COUNT    print_line (const char *text, COUNT row, COUNT col, COUNT font, BOOL underline, BOOL html=0);
extern VOID     print_item (TEXT *text, COUNT row, COUNT col, COUNT font, BOOL underline);
extern VOID     print_val (TEXT *str, SYMBOL_LIST *item, COUNT *row, COUNT col, BYTE **array_ptr, BOOL html=0);
extern COUNT    print_struct_data (SYMBOL_LIST* cur_ptr, COUNT row_pos, COUNT col_pos, BOOL html=0);
extern char*    make_html_friendly(char* string);
extern BOOL     is_current_module(LWORD mod_id);
extern BOOL     is_ok_to_print(SYMBOL_LIST* item);

#else /* not_LTX_PROTOTYPES */ 
extern LWORD    align_ascii ();
extern VOID     ascii_array_element ();
extern VOID     ascii_array_item ();
extern VOID     ascii_entire_array ();
extern VOID     ascii_list ();
extern VOID     ascii_stat_item ();
extern VOID     cat_name ();
extern VOID     compute_column_info ();
extern LWORD    convert_to_ascii ();
extern BOOL     check_for_bogus_real ();
extern BOOL     check_for_bogus_float ();
extern VOID     get_const_lst_set_val ();
extern VOID     get_const_val ();
extern VOID     get_max_name_len ();
extern BOOL     locs_must_disp ();
extern COUNT    print_array_item ();
extern BOOL     print_group ();
extern COUNT    print_list ();
extern VOID     print_set_item ();
extern BOOL     print_stat_item ();
extern LWORD    base_to_buf ();
extern COUNT    status_pr_list ();
extern COUNT    status_pr_set ();
extern COUNT    print_title ();
extern VOID     print_val ();
extern COUNT    print_line ();
extern VOID     print_item ();
extern COUNT    print_struct_data ();

#endif  

#ifdef  _LTX_CXX
    }
#endif          


extern   LCOUNT array_row;
extern   LCOUNT array_start_row;
extern   LCOUNT set_line_count;

#endif
