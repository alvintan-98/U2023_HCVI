// Copyright (C) LTX-Credence Corporation 20013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"

bool PreSetupPattern()
{
    return CompilePatterns("tmuGx1ApiEUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "tmuGx1ApiEUT.una", "tmuGx1ApiLIB.utso", PreSetupPattern);
