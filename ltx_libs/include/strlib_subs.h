/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * strlib_subs.h  --  
 * 
 *******************************************************************************
 */

#ifndef STRLIB_SUBS_H
#define STRLIB_SUBS_H

#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
extern const char *leafname (const char *fullname);
extern TEXT *ltxDirname  (TEXT *buffer, TEXT *fullname);
extern TEXT *remove_quotes (TEXT *str, TEXT qc);
extern TEXT *strip    (TEXT *str, TEXT pre,TEXT post);
extern TEXT *tab_text (INT   indent);
extern TEXT *str_trunc_copy (TEXT *dest, TEXT *src,
					INT maxlen);
extern INT   stricmp  (const char *s1, TEXT *s2);
extern LWORD char_count(TEXT *str, TEXT ch);  
extern TEXT  *itoa_ltx (INT val, TEXT *str, INT base );
extern TEXT *strncat_ltx(TEXT *dst, const char *src, size_t n);
extern WORD put_string_into_word_array ( WORD *arr, TEXT *str,
                                                    WORD maxlen );

#ifdef  _LTX_CXX
    }
#endif

     
#endif /* STRLIB_SUBS_H */


