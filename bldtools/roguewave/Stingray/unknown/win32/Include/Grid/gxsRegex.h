// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Stefan Hoenig
//
// Portions Copyright (C) 1995-1998 X Engineering Software Systems Corp
//

// gxsregex.h: String comparision with regular expressions 

#ifndef _GXSREGEX_H_
#define _GXSREGEX_H_

extern TCHAR * __cdecl _gx_XSre_comp(TCHAR *pat);

extern int __cdecl _gx_XSre_exec(TCHAR *lp);

extern void __cdecl _gx_XSre_modw(TCHAR *s);

extern int __cdecl _gx_XSre_subs(TCHAR *src, TCHAR *dst);

extern void __cdecl _gx_XSre_fail(TCHAR *s, TCHAR c);

#endif // _GXSREGEX_H_
