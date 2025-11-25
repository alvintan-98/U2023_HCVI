
#ifndef Version_H
#define Version_H

 /*======================================================*
  |                                                      |
  | Copyright (C) 2001, Credence Systems Corp.           |
  | 7899 Lexington Drive, Suite 201                      |
  | Colorado Springs, CO 80920                           |
  |                                                      |
  | All rights reserved.                                 |
  | The source code contained in this file is a          |
  | proprietary trade secret of Credence Systems Corp.   |
  | No part of this program may be copied,               |
  | transmitted, or duplicated by any means without      |
  | prior written approval of Credence Systems Corp.     |
  |                                                      |
  *======================================================*/

 /*=======================================================*
  | Purpose:
  |     The purpose of this class is to report the version
  |     of the main providence code base.
  |
  | Usage:
  |     Version::GetVersionText(string);
  |
  *=======================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSString.h"
#include "RFTools/CSTypes.h"

INTERNAL_USE_FILE

class RFAPI_LINKSPEC Version
{

public:

/*============================================================*
    Get the current version information as text
 *============================================================*/
    static void GetVersionText
    (
        CSString& versionText    // [out] current version information
    );

/*============================================================*
    Get the current version information as a CSChar
 *============================================================*/
    static const CSChar* GetVersionString();

/*============================================================*
    Get the current version information as a number
    the version number is 0x12345678 = 1234.56.78
 *============================================================*/
    static CSUInt32 GetNumber();

/*============================================================*
    Get the current version as a formatted string:
    1234.56.78
 *============================================================*/
    static const CSChar* GetNumberString
    (
        CSChar* buffer,         // [in] buffer to write into (returned as result)
        CSUInt32 version = GetNumber()
    );

/*============================================================*
    Test the version number 
    Throws: CSStatus if versionToTest does not match the current Version
 *============================================================*/
    static void TestVersion
    (
        CSUInt32 versionToTest
    );

private:

};

#endif   // ifndef Version_H



