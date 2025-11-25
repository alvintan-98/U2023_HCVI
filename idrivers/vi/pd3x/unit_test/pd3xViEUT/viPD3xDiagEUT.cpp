/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

#include "unit_test/LtxEutMacros.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup()
{
    // using_sim = LTXC::Core::TesterBusIf().isSimMode();
    return true;
}

bool PostSetup()
{
    if (SetActiveAdapterboard("my_lb"))
        return true;
    return false;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viPD3xDiagLIB.utso", "viPD3xDiagEUT.uno", PreSetup, PostSetup);
