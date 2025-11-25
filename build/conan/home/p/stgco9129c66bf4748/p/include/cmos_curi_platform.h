#ifndef _CMOS_CURI_PLATFORM_HEADER_INCLUDED_ // Picket fence
#define _CURI_STRINGIFY_(X) _CURI_STRINGIFY_INTERMEDIATE_(X)
#define _CURI_STRINGIFY_INTERMEDIATE_(X) #X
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
#pragma warning (disable : 4251)

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1))
#endif
#ifndef _strIcmp_
#define _strIcmp_(s1, s2) _stricmp(s1, s2)
#endif

#ifdef _MSC_VER
    #if _MSC_VER >= 1600
        #include <cstdint>
    #else
        typedef __int8              int8_t;
        typedef __int16             int16_t;
        typedef __int32             int32_t;
        typedef __int64             int64_t;
        typedef unsigned __int8     uint8_t;
        typedef unsigned __int16    uint16_t;
        typedef unsigned __int32    uint32_t;
        typedef unsigned __int64    uint64_t;
    #endif
#endif
typedef long CURI_LONG;
typedef unsigned long CURI_ULONG;
#define _CURI_LONG_FS_ ld
#define _CURI_ULONG_FS_ lu
#define _CURI_LONG_X_FS_ lX
#define _CURI_LONG_x_FS_ lx
#define _CURI_LONGLONG_FS_ lld
#define _CURI_ULONGLONG_FS_ llu

#define CURI_THROW throw (CMOS_CURI_exception &)

#else // On a unix system
#define LINUX_CURI
#include <stdint.h>
#ifndef __x86_64__
typedef long CURI_LONG;
typedef unsigned long CURI_ULONG;
typedef long long CURI_LONGLONG;
typedef unsigned long long CURI_ULONGLONG;
#define _CURI_LONG_FS_ ld
#define _CURI_ULONG_FS_ lu
#define _CURI_LONG_X_FS_ lX
#define _CURI_LONG_x_FS_ lx
#define _CURI_LONGLONG_FS_ lld
#define _CURI_ULONGLONG_FS_ llu
#else
typedef int32_t CURI_LONG;
typedef uint32_t CURI_ULONG;
typedef int64_t CURI_LONGLONG;
typedef uint64_t CURI_ULONGLONG;
#define _CURI_LONG_FS_ d
#define _CURI_ULONG_FS_ u
#define _CURI_LONG_X_FS_ X
#define _CURI_LONG_x_FS_ x
#define _CURI_LONGLONG_FS_ ld
#define _CURI_ULONGLONG_FS_ lu
#endif
#define CURI_LIB_PTR void *
#define PLATFORM_CALLBACK
// #define BYTE unsigned char
typedef unsigned char BYTE;
#define CMOS_CURI_API

#if (__GNUC__ >= 10)
#include <cstring>
#endif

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

#if (defined(LINUX_CURI) && (__GNUC__ == 4) && (__GNUC_MINOR__ >= 4))
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#if (__cplusplus >= 201709)
#define CURI_THROW noexecpt(false)
#else
#define CURI_THROW throw (CMOS_CURI_exception &)
#endif


#define _CMOS_CURI_PLATFORM_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_PLATFORM_HEADER_INCLUDED_
