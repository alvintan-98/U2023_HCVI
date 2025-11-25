
#ifdef DOC

NAME
    Standard LTX header file for C++ code.

REVISION HISTORY
	93-Jun-21	alski	Added STATIC_MEMBER.
    90-Oct-17   judd    - created

#endif /* DOC */

#ifndef LTX_STD_HXX
#define LTX_STD_HXX

#include <stdlib.h>  // Needed for size_t typedef

#define CTOR
#define DTOR

typedef void GENERIC_CPP;

typedef void (*PrintFn) (const char *format ...);

// CompareFunc is extern "C" because it's only set to strcmp() or strcasecmp()
extern "C" typedef int  (*CompareFunc) (const char*, const char*, size_t);

// Define STATIC_MEMBER only if it is not defined already.
#ifndef STATIC_MEMBER
#	define	STATIC_MEMBER	static
#endif

#endif /* LTX_STD_HXX */
