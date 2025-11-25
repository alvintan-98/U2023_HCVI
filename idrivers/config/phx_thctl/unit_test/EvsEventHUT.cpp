////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      EvsEventTestHUT.cpp
//
// Description:
//      Hardware unit test for testing EventFifo handling with the THCTL EventSwitch (EVS) FPGA
//        Test requires 1 GX instrument to generate a pattern based events.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>
bool PreSetupPattern(void)
{
    return CompilePatterns("EvsEventHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("EvsEventHUT.una", "EvsEventLIB.utso", PreSetupPattern);
