/* for sd_line_rec.c
 *  02/04/91    Ruth    created for ansi and c++
*/

#ifndef SD_LINE_REC_H 
#define SD_LINE_REC_H 

#include <util/ltx_trans_path.h>
#include "include/sd_line.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern VOID         reset_sdbuf (SDBUF *buf);
extern VOID         free_sd_line (SD_LINE_REC *sd_line);
extern SD_LINE_REC *copy_sd_line_text (SD_LINE_REC *sd_line);
extern SD_LINE_REC *add_sd_line_to_list (COUNT row, COUNT font, BOOL underline);
extern VOID         add_text_to_sd_line (SD_LINE_REC *sd_line, const char *txt, COUNT col);
extern VOID         add_just_text_to_sd_line (SD_LINE_REC *sd_line, TEXT *txt);
extern SD_LINE_REC *find_sd_line (SD_LINE_REC *sd_line, COUNT row);
extern VOID         text_to_sd_line(const char *value, COUNT col, COUNT row, COUNT font, BOOL underline);
extern BOOL         find_sd_line_text (char* text, SD_LINE_REC* sd_line);
extern VOID         free_sd_line_now (SD_LINE_REC *sd_line);

#else /* not_LTX_PROTOTYPES */ 
extern VOID         reset_sdbuf ();
extern VOID         free_sd_line ();
extern SD_LINE_REC *add_sd_line_to_list ();
extern VOID         add_text_to_sd_line ();
extern SD_LINE_REC *find_sd_line ();
extern VOID         text_to_sd_line ();

#endif  
extern       SD_LINE_REC *sd_cur_l;

#ifdef  _LTX_CXX
    }
#endif          

#endif
