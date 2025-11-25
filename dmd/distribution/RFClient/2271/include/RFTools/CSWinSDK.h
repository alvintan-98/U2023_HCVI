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

#ifndef CSWinSDK_H
#define CSWinSDK_H

/*======================================================================*

    CSWinSDK.h

    Include this when building a Credence project that uses the Win32 SDK.

 *======================================================================*/

// Sanity checks
#if !defined(CS_WIN32)
#   error To use the Win32 SDK dev environment you must define CS_WIN32 as the operating system!
#else
#   if !defined(CS_WINSDK)
#       error You must define CS_WINSDK to include this header file!
#   endif
#endif

// Include Windows.h
#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers
#include <windows.h>

#endif // CSWinSDK_H
