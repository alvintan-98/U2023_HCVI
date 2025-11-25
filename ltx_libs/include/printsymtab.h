/* for printsymtab.c
 *  05/22/01    yux     added get_sym_name_sd which is similar to get_sym_name
 *                      but is used only for status display purpose   
 *  05/18/93    alb     added prototype for get_cmd_line_int & includes
 *  02/10/91    Ruth    created for ansi and c++
*/

#ifndef PRINTSYMTAB_H 
#define PRINTSYMTAB_H   

#include <util/ltx_trans_path.h>
#include "include/max_line_size.h"
#include "include/sts.hxx"
#include "include/token.h"



/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern VOID   ch_frame_ptr (LWORD fp);
extern VOID   examine_symbol (SYMBOL *p, COUNT fw, COUNT dp, COUNT base, WORD flags, WORD um, ARRAY_INFO *arr, BOOL confirm = YES);
extern COUNT  find_max_sym_len (HASHTAB *hashtab, COUNT tabsize);
extern VOID   get_frame_ptr (LWORD *fp);
extern COUNT  get_dim_list (SYMBOL *s, TEXT str[]);
extern const char *get_sym_name (SYMBOL *p);
extern const char *get_sym_name_sd (SYMBOL *p);
extern TEXT  *get_type (SYMBOL *p);
extern VOID   move_n_sym_print (COUNT col, COUNT row, const char *msg); 
extern VOID   get_cmd_line_int (TOK_VAL *, STS &);

typedef enum { EXAMINE_PL, EXAMINE_SP, HTML_PL, HTML_SP, TEXT_SP, TEXT_PL } PinDisplayStyle;
extern VOID   expand_pin_list_details(char* buf, int length, PinDisplayStyle style = EXAMINE_PL);

#else /* not_LTX_PROTOTYPES */ 
extern VOID   ch_frame_ptr ();
extern VOID   examine_symbol ();
extern COUNT  find_max_sym_len ();
extern VOID   get_frame_ptr ();
extern COUNT  get_dim_list ();
extern TEXT  *get_sym_name ();
extern TEXT  *get_sym_name_sd ();
extern TEXT  *get_type ();
extern VOID   move_n_sym_print ();
extern VOID   get_cmd_line_int ();
extern VOID   expand_pin_list_details ();
#endif                        

#ifdef  _LTX_CXX
    }
#endif          

#endif


