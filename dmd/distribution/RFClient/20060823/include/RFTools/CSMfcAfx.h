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

#ifndef CSMfcAfx_H
#define CSMfcAfx_H

/*======================================================================*

    CSMfcAfx.h

    Include this when building a Credence project that uses MFC.

 *======================================================================*/

// Sanity checks
#if !defined(CS_OS_WIN32)
#   error To use the MFC dev environment you must define CS_OS_WIN32 as the operating system!
#else
#   if !defined(CS_MFCAFX)
#       error You must define CS_MFCAFX to include this header file!
#   endif
#endif

// No matter if we are linking our code as static or shared, since we have
// decided to use the multithreaded DLL version of the C Run-time library,
// we MUST use the shared version of MFC library!
#ifndef _AFXDLL
#   define _AFXDLL
#endif
#ifndef _AFXEXT
#   define _AFXEXT
#endif

// AFX header files
#include <afxwin.h>     // MFC core and standard components
#include <afxext.h>     // MFC extensions
#include <afxdisp.h>    // MFC Automation classes
#include <afxdtctl.h>   // MFC support for Internet Explorer 4 Common Controls
#include <afxcmn.h>		// MFC support for Windows Common Controls
#include <afxsock.h>    // MFC support for sockets

#endif // CSMfcAfx_H
