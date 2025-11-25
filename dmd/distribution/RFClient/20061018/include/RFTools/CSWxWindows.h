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

#ifndef CSWxWindows_H
#define CSWxWindows_H

/*======================================================================*
    CSWxWindows.h

    This header file contains wxWindows specific information and should
    be included in each project's library header file where wxWindows
    is to be used.
 *======================================================================*/

#undef WXUSINGDLL
#undef WXMAKINGDLL
#undef WX_PRECOMP

// Sanity checks
#if (defined (G4) || defined (_DIAB_TOOL))
#   error You cannot compile with wxWindows for G4!
#endif
#if (!defined (CS_WXWIN_STATIC) && !defined (CS_WXWIN_SHARED))
#   error You cannot include CSWxWindows.h without defining CS_WXWIN_STATIC or CS_WXWIN_SHARED!
#endif

// Define OS related symbols for wxWindows
#if defined (CS_OS_WIN32)
#   if !defined (_CONSOLE)
#       define _CONSOLE
#   endif
#   if !defined (_MT)
#       define _MT
#   endif
#   if !defined (wxUSE_GUI)
#       define wxUSE_GUI    1
#   endif
#endif

// If we are using shared libraries, then import wxWindows shared library 
// else link in wxWindows as a static library.
#if defined(CS_WXWIN_SHARED)
#   define WXUSINGDLL
#endif

// Always use precompiled headers for wxWindows if precompiling Credence software
#if defined(CS_PRECOMPILE)
#   define WX_PRECOMP
#endif

// Always include wxprec.h, but also include wx.h if not precompiling
#include <wx/wxprec.h>           // Precompiled header 
#if !defined(WX_PRECOMP)
#   include <wx/wx.h>           // Header for non-precompilation
#endif

#endif // CSWxWindows_H
