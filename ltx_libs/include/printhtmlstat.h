/* 
 * printhtmlstat.h - contains general purpose routines for printing out html
 * status values from the linked lists of status information.
 *
 *             Copyright 2003, LTX Corporation, Westwood, MA
 */
#ifndef SDBUF
#include <util/ltx_trans_path.h>
#include "include/sd_line.h"
#endif

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define MAX_HTML_LINE 5000

extern COUNT start_html_table(COUNT cur_row);
extern COUNT end_html_table(COUNT cur_row);

extern char* format_html_name_value(char* name, char* value);
extern char* format_html_type_name_value(char* type, char* name, char* value);
extern char* format_html_table_item(char* item, BOOL front_tr=0, BOOL end_tr=0);

extern COUNT print_html_tr_line(char* name, char* value, COUNT row_pos);
extern COUNT print_html_tr_line_3(char* type, char* name, char* value, COUNT row_pos);
  
extern char*    get_html_sym_name(SYMBOL* sym);
extern char*    get_html_var_name(char* name);
extern char*    apply_html_var_changes(char* value);

#ifdef  _LTX_CXX
    }
#endif    
