/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

#include "unit_test/LtxHutMacros.h"

bool PreSetupPattern()
{
    return CompilePatterns("pd3xTimeAlignment.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("./pd3xTimeAlignment.una", "./pd3xTimeAlignmentLIB.utso", PreSetupPattern)
