/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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

#ifndef CSPlatform_H
#define CSPlatform_H

/*======================================================================*
    
    CSPlatform.h

    This should be included in ALL projects regardless of compiler, OS
    or development platform.  It defines the proper symbols and includes 
    the applicable headers for the operating system and platform of your 
    target whether that target is an application, shared or static lib.
    
 *======================================================================*/

// Include the appropriate operating system specific header file for 
// non-G4 compiles.  If only MSVC is defined (as for VisualATE) then we
// make sure all appropriate symbols are defined and the CSWin32 header
// is included by default.
#ifdef _DIAB_TOOL
#   ifndef CS_WINDRIVER
#       define CS_WINDRIVER
#   endif
#else
#   ifdef CS_OS_LINUX
#       include "CSLinux.h"
#   else 
#       ifdef CS_OS_UNIX
#           include "CSUnix.h"
#       else
#           ifndef CS_OS_WIN32
#               ifdef MSVC  // For Visual ATE builds
#                   define CS_OS_WIN32
#                   define _CONSOLE
#                   define RFTOOLS_STATIC
#                   define RFAPI_STATIC
#                   define RFHOST_STATIC
#               else
#                   error You must define one of the following operating system preprocessor symbols: CS_OS_WIN32, CS_OS_LINUX or CS_OS_UNIX!
#               endif
#           endif
#           include "CSWin32.h"
#       endif
#   endif
#endif

// Include the appropriate development platform or compiler specific header file.
// NOTE: Defaults to what is necessary for VisualATE compilation
#ifdef CS_WINDRIVER
#   include "CSWindRiver.h"
#else
#   ifdef CS_WXWIN_SHARED
#       include "CSWxWindows.h"
#   else
#       ifdef CS_WXWIN_STATIC
#           include "CSWxWindows.h"
#       else
#           ifdef CS_MFCAFX
#               include "CSMfcAfx.h"
#           else
#               ifdef CS_WINSDK
#                   include "CSWinSDK.h"
#               endif
#           endif
#       endif
#   endif
#endif

#endif // CSPlatform_H
