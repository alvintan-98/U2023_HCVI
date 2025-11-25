////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jeff Hanson
// Module:      WFCompilerSupportEUT.cpp
//
// Description:
//	Unit test for testing Diamond WaveForm Compiler operation.
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxEutMacros.h>
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"

bool PreSetupPattern()
{
    bool status = CompilePatterns("WFCompilerSupportEUT.uno","D96");
    return status;
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    //    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("DPIN96_Dual_Sites_Slot0", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT);   // sets vale of CSCDPIN96Type::m_stopCounter and CSCDPIN96Type::m_storageMode correctly
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("WFCompilerSupportEutLib.utso", "WFCompilerSupportEUT.uno", PreSetupPattern, SetupForTests);
