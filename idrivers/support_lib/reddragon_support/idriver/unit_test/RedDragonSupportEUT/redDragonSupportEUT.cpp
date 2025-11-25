/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "unit_test/LtxEutMacros.h"

bool PreSetup()
{
    return true;
}

bool PostSetup()
{
    // return SetActiveAdapterboard("my_lb");
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("redDragonSupportLIB.utso", "redDragonSupportEUT.uno", PreSetup, PostSetup);
