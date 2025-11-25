#ifndef CSChar_H
#define CSChar_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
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

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"

/*======================================================================*
    Copy a string and convert it to uppercase
 *======================================================================*/
RFTOOLS_LINKSPEC void CopyUppercase
(
    CSChar* pDest,                  // [out] where to put it
    const CSChar* pSource,          // [in] where it comes from
    CSUInt32 destSize=10000000      // [in] optional length of dest string
);

/*======================================================================*
    Convert a null terminated string to uppercase
 *======================================================================*/
RFTOOLS_LINKSPEC void ToUpperCase
(
    CSChar* pString
);

/*======================================================================*
    Convert a null terminated string to valid C++ identifier.
    This replaces all invalid characters with '_'.
    It does no consider whether the string starts with a number.
 *======================================================================*/
RFTOOLS_LINKSPEC void CopyToCPP
(
    CSChar* pDest,                  // [out] where to put it
    const CSChar* pSource,          // [in] where it comes from
    CSUInt32 destSize=10000000      // [in] optional length of dest string
);

/*======================================================================*
    Convert a null terminated string to valid C++ identifier.
    This replaces all invalid characters with '_'.
    It does no consider whether the string starts with a number.
 *======================================================================*/
RFTOOLS_LINKSPEC void ToCPP
(
    CSChar* pString
);

#endif
