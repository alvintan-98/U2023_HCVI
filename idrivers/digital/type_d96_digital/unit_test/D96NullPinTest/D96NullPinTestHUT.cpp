// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    bool status = CompilePatterns("D96NullPinTestHUT.una","D96");
    return status;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "D96NullPinTestHUT.una", "D96NullPinTestLIB.utso", PreSetupPattern);
