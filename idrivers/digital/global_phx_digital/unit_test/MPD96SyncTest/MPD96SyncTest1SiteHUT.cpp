// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MPD96SyncTest1SiteHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPD96SyncTest1SiteHUT.una", "MPD96SyncTest1SiteLIB.utso", PreSetupPattern);
