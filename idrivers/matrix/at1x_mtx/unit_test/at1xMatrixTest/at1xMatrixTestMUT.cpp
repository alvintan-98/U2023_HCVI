// Copyright (C) LTX-Credence Corporation 20013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("at1xMatrixTest.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "at1xMatrixTest.una", "at1xMatrixTestLIB.utso", PreSetupPattern);
