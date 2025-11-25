/* For modify.cxx
 *  97-03-25    bobg    Removed unused functions, variables, and 
 *                        "#ifdef _LTX_PROTOTYPES".
 *  12-Oct-94   alb     changed return types of undel_* to Boolean
 *  12/30/92    alb     added parameters to cpy_text and pst_text
 *  12/29/92    alb     added prototype of current_line_number()
 *  11/06/91    Ruth    ANSI TASK FORCE
 *  09-15-91    jfs     Altered prototype for pst_text to allow filename for
 *                          source.
 *  02/01/91    Ruth    created for ansi and c++
*/

/*  Required for C++ V2.0  */
#ifndef MOD_H
#define MOD_H 

#include <util/ltx_trans_path.h>
#include <Xm/Xm.h>
#include "include/lpaste_buffer.hxx"

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern VOID     pst_text (TEXT *path, L_PASTE_BUFFER &, BOOL, BOOL);
extern VOID     insert_string (TEXT *str);

#ifdef  _LTX_CXX
    }
#endif          

#endif
