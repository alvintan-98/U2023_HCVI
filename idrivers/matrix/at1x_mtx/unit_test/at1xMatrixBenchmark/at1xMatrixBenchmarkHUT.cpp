// Copyright (C) LTX-Credence Corporation 2016
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetup()
{
    return CompilePatterns("at1xMatrixBenchmark.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "at1xMatrixBenchmark.una", "at1xMatrixBenchmarkLIB.utso", PreSetup);
