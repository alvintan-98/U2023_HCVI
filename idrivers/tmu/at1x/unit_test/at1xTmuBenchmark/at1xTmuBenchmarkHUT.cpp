// Copyright (C) LTX-Credence Corporation 2016
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetup()
{
    return CompilePatterns("at1xTmuBenchmark.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "at1xTmuBenchmark.una", "at1xTmuBenchmarkLIB.utso", PreSetup);
