#ifndef RFAPILibrary_H
#define RFAPILibrary_H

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

#include "RFTools/CSTypes.h"

INTERNAL_USE_FILE

// default case

#ifdef RFAPI_BINARY
#error RFAPI_BINARY should not be defined
#endif

#define RFAPI_LINKSPEC

#ifdef CS_OS_WIN32
#  ifdef RFAPI_SHARED
#    undef RFAPI_LINKSPEC
#    ifdef RFAPI_PROJECT
#       define RFAPI_LINKSPEC __declspec(dllexport) 
#    else
#       define RFAPI_LINKSPEC __declspec(dllimport) 
#    endif
#  endif
#endif

#endif
