// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MPSyncTest1SiteHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPSyncTest1SiteHUT.una", "MPSyncTest1SiteLIB.utso", PreSetupPattern);
