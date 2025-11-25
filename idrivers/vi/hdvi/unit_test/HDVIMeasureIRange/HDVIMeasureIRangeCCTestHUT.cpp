/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
#include "unit_test/LtxEutMacros.h"
#include "dev/UTLDriver.h"
#include "dev/unit_test/UTL_UnitTestHutMacros.h"

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"

bool PreSetup()
{
    return true;
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP("./HDVIMeasureIRangeCCTestHUT.una", PreSetup);

