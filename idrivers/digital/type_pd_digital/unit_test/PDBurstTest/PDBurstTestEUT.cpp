////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      PDBurstTestEUT.cpp
//
// Description:
//	Hardware unit test for testing PD PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

bool PreSetup()
{
    bool status = CompilePatterns("PDBurstTestEUT.una", "PD");
    return status;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("PDBurstTestEUTLIB.utso", "PDBurstTestEUT.una", PreSetup);
