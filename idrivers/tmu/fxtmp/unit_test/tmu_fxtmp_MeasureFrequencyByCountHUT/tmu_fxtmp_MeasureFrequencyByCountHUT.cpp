////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Davit Baghdasaryan
// Module:      digitalFxtmpHUT.cpp
//
// Description:
//      Hardware unit test for testing FX TMU operations.
//
////////////////////////////////////////////////////////////////////////////////

#define UNA_FILE "tmu_fxtmp_MeasureFrequencyByCountHUT.una"
#define UTSO_FILE "tmu_fxtmp_MeasureFrequencyByCountLIB.utso"

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns(UNA_FILE, "FX");
}

//LOAD_RUN_APPLICATION_WITH_PRE_SETUP( UNA_FILE, PreSetupPattern);
LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( UNA_FILE, UTSO_FILE, PreSetupPattern);

