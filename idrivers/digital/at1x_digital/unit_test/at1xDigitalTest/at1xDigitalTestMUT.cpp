// Copyright (C) LTX-Credence Corporation 2017
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("at1xDigitalTest.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "at1xDigitalTest.una", "at1xDigitalTestLIB.utso", PreSetupPattern);
