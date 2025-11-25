#ifndef _CMOS_CURI_PLATFORM_HEADER_INCLUDED_ // Picket fence

#if (defined(WIN32) || defined(_WINDOWS))

#define WINDOWS_CURI

#define _CRT_SECURE_NO_DEPRECATE // Prevent some of the strict string() function checks.
#define _USE_32BIT_TIME_T // For Visual Studio 2005: Use 32bit timeb until 64bit version is verified.

#ifdef CURI_PLATFORM_USE_WINDOWS_H
#include <windows.h>
#endif

#ifndef _WINDOWS_  // This gets defined by console apps that include windows.h

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#endif //  _WINDOWS_


#define CURI_LIB_PTR HINSTANCE
#define PLATFORM_CALLBACK CALLBACK

#if defined(CMOS_CURI_EXPORTS)
	#define CMOS_CURI_API __declspec(dllexport)
#else
	#define CMOS_CURI_API __declspec(dllimport)
#endif

#pragma warning (disable : 4786)
#pragma warning( disable : 4290 ) // Visual C++ ignores the throw() spec at function decls. this disables it's warning

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1))
#endif
#ifndef _strIcmp_
#define _strIcmp_(s1, s2) _stricmp(s1, s2)
#endif

#else // On a unix system
#define LINUX_CURI

#define CURI_LIB_PTR void *
#define PLATFORM_CALLBACK
// #define BYTE unsigned char
typedef unsigned char BYTE;
#define CMOS_CURI_API

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
#endif
#ifndef _strIcmp_
#define _strIcmp_(s1, s2) stricmp(s1, s2)
#endif

#endif

#include <string>
#include <vector>
#include <map>
#include <ostream>
#include <stdexcept>


#define _CMOS_CURI_PLATFORM_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_PLATFORM_HEADER_INCLUDED_
