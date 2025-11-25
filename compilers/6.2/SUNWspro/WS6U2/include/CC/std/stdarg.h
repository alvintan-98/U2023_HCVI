/*
	Copyright 06/21/99 Sun Microsystems, Inc. All Rights Reserved
*/

#ifndef _STDARG_H

#include <sys/feature_tests.h>
#ifdef _ISO_CPP_14882_1998
  #include "stdarg.h"
#else
  #define _STDARG_H

  #pragma ident "@(#)stdarg.h	1.9  06/21/99 C++5.0"   /* SVr4.0 2.34.1.2 */

  #include <stdarg_iso_SUNWCC.h>

  using std::va_list;

  extern "C" {
  #if defined(__EXTENSIONS__) || \
  	(!defined(_POSIX_C_SOURCE) && !defined(_XOPEN_SOURCE))
    #define	va_copy(to, from)	((to) = (from))
  #endif
  }

#endif /* _ISO_CPP_14882_1998 */
#endif	/* _STDARG_H */
