////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      TestSyncRefActiveRscEUT.cpp
//
// Description:
//	unit test for testing SyncRefTable resolve with different active resources 
//      using the the same sync table.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

#include <TIPattern.hxx>

#include <Unison.h>
#include <testerbus/manager/TesterBusIf.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <UTL_ModelInterface.h>
#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>

#include <dev/UTLDriverManager.h>
#include "GX_PatternLV.h"



bool PreSetupPattern()
{
    // true -> force pattern compile.
    bool status = CompilePatterns("TestSyncRefActiveRsc.una", "GX", "", true, "CompileOutput.txt");

    return status;
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); 
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    SetUnitTestCheckAdvisory(true);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestSyncRefActiveRscLIB.utso", "TestSyncRefActiveRsc.una", PreSetupPattern, SetupForTests);
