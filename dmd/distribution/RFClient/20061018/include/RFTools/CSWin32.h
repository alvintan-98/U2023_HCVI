/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#ifndef CSWin32_H
#define CSWin32_H

/*======================================================================*

    CSWin32.h

    Include this when building any Credence project targeted for Win32 OS.

 *======================================================================*/

#ifdef CS_MEMDEBUG
#include <crtdbg.h>
#define new new(_NORMAL_BLOCK, __FILE__, __LINE__)
#endif

// OTW definitions
#define CACHE_LINE_SIZE         32
#define BEGIN_OVER_THE_WIRE 
#define END_OVER_THE_WIRE

// Linkage definitions
#define CS_EXPORT               __declspec(dllexport) 
#define CS_IMPORT               __declspec(dllimport) 
#define CS_EXPORT_TEMPLATE
#define CS_IMPORT_TEMPLATE      extern

// OS definitions
#if !defined (MSVC)
#   define MSVC
#endif
#if !defined (WINVER)
#   define WINVER                  0x400
#endif
#if !defined (WIN32)
#   define WIN32
#endif
#if !defined (_WINDOWS)
#   define _WINDOWS
#endif
#if !defined (_MBCS)
#   define _MBCS
#endif

// Debug definitions
#if defined (CS_DEBUG)
#   if !defined (_DEBUG)
#       define _DEBUG
#   endif
#else
#   if !defined (NDEBUG)
#       define NDEBUG
#   endif
#endif

// Compiler warning disables
#pragma warning (disable : 4201) // nonstandard extension used : nameless struct/union
#pragma warning (disable : 4231) // extern before template instantiation
#pragma warning (disable : 4251) // inconsistant dll linkage with template
#pragma warning (disable : 4275) // non dll-interface class used as base for dll-interface class
#pragma warning (disable : 4355) // 'this' : used in base member initializer list
#pragma warning (disable : 4503) // exceeding 247 chars in decorated name
#pragma warning (disable : 4512) // The compiler was unable to generate an assignment operator for the given class
#pragma warning (disable : 4514) // The optimizer removed an inline function that is not called
#pragma warning (disable : 4518) // type specifiers unexpected and ignored
#pragma warning (disable : 4660) // template class explicitly instaniated more than once
#pragma warning (disable : 4786) // template expansion over 255 chars in length
#pragma warning (disable : 4663) // C++ language change: to explicitly specialize class template 'codecvt' use the following syntax

#endif // CSWin32_H
