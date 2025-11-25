// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PDSyncTestMultiSiteHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PDSyncTestMultiSiteHUT.una", "PDSyncTestMultiSiteLIB.utso", PreSetupPattern);
