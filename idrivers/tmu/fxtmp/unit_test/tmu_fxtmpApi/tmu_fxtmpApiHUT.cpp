// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

#define UNA_FILE "tmu_fxtmpApiEUT.una"
#define UTSO_FILE "tmu_fxtmpApiLIB.utso"


bool PreSetupPattern()
{
    return CompilePatterns(UNA_FILE, "FX");
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( UNA_FILE, UTSO_FILE, PreSetupPattern);
