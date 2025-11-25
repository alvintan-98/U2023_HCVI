// Copyright (C) LTX-Credence Corporation 2016
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetup()
{
    return CompilePatterns("viAT1xTest.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "viAT1xTest.una", "viAT1xTestLIB.utso", PreSetup);
