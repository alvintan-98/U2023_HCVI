/* 
 * Translator.h - Unison translator types
 *
 *  Revision History:
 *
 *      08-08-20    ken     Created
 */
                                             
#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/sock_ipc.hxx" 
#include "include/ltx_std.h"  
#include "include/filename.hxx"

extern BOOL debug_xlt;
extern int  indent_size;
extern char tm_indent_string[MAXPATHLEN];
extern int  xlt_error;
extern int tmp_var_index;

extern VOID write_utl (char *program_name, LWORD flags, char *alt_save_path);
extern VOID xlt_stmt( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s);
extern VOID write_hdr_info (FILE *prgf, FILE *hdrf, FILE *procf, char *prog_name, char *hdr_name, char *proc_name);
extern char *xlt_user_or_service_proc_call (E_TERM *e);
extern char *xlt_user_or_service_proc_call (STMT *s);
extern char *xlt_ap_read_var (STMT *s);

#endif
