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

#ifndef RFToolsLibrary_H
#define RFToolsLibrary_H

// Following header takes the OS and dev platform preprocessor symbols
// from your project and uses them to include all necessary headers
// (e.g. CS_WIN32 and CS_WXWIN_SHARED)
#include "CSPlatform.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

// Determine project specific linking for classes and explicit template
// instantiation
#ifdef RFTOOLS_STATIC
#   define RFTOOLS_LINKSPEC
#else
#   ifndef RFTOOLS_SHARED
#       define RFTOOLS_SHARED
#   endif
#   ifdef RFTOOLS_PROJECT
#       define RFTOOLS_LINKSPEC    CS_EXPORT
#   else
#       define RFTOOLS_LINKSPEC    CS_IMPORT
#   endif
#endif

#endif
