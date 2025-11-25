
#ifndef CSDebug_H
#define CSDebug_H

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

#include "RFToolsLibrary.h"
#include "CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class CSDataTree;
class CSString;

/*======================================================================*
    class CSDebug                                                       |
                                                                        |
    This is a static class which defines methods to manage debug flags  |
                                                                        |
    A flag is typically registered as:                                  |
        static CSUInt32 debugFlag                                       |
            = CSDebug::Register("CSDebug", debugFlag, 1);               |
                                                                        |
    This allows the programmer fast access to the value:                |
        if (debugFlag) ...                                              |
                                                                        |
    Things can be set externally which will change the actual flags:    |
                                                                        |
        CSDebug::SetValue("CSDebug*", 1);                               |
                                                                        |
 *======================================================================*/
class RFTOOLS_LINKSPEC CSDebug
{

public:

/*======================================================================*
    Get all the flags
    This will return a string of the format key = value \n ...
 *======================================================================*/
    static void GetAllFlags
    (
        CSString& string
    );

/*======================================================================*
    Get a reference to a flag
    Throws if not found
 *======================================================================*/
    static CSUInt32& GetFlag
    (
        const CSChar* dottedName        // [in] dotted name of flag
    );

/*======================================================================*
    Get the current value of a flag
 *======================================================================*/
    static CSUInt32 GetValue
    (
        const CSChar* dottedName        // [in] dotted name of flag
    );

/*======================================================================*
    Register a flag
    Returns: defaultValue
 *======================================================================*/
    static CSUInt32 Register
    (
        const CSChar* dottedName,       // [in] dotted name of flag
        CSUInt32& flag,                 // [in] actual flag to register
        CSUInt32 defaultValue = 0       // [in] optional default value
    );

/*======================================================================*
    Set the current value of the flags based on  a datatree
    Values in the tree should match the name of the flag
 *======================================================================*/
    static void SetFlags
    (
        CSDataTree* pTree               // [in] pointer to data tree
    );

/*======================================================================*
    Set the current value of a flag (by name)
    the dotted name can have wild cards '*'
 *======================================================================*/
    static void SetValue
    (
        const CSChar* dottedName,       // [in] dotted name of flag
        CSUInt32 newValue               // [in] new value
    );
};

#endif
