////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include "TestProg.hxx"
#include <unit_test/LtxSutMacros.h>
#include "EVO_SyncReference.hxx"
#include "UTL_ModelInterface.h"

TEST(SyncReference)
{
    //
    // Test that the EVO_SyncReference copy construtor does not crash.
    EVO_SyncReference* syncRef1 = dynamic_cast<EVO_SyncReference*>(TR_FindSymbol("SyncTable1", EV_SYNC_REFERENCE));
    EVO_SyncReference* syncRef2 = new (BASE_SHARED_SHMINFO) EVO_SyncReference(*syncRef1);
}

// *****************************************************************************
bool SetupForTests()
{
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(true);
      	Loadboard* lb = (Loadboard *)TR_FindSymbol("EvenOdd_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096", EV_LOADBOARD);
      	if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        SetUnitTestCheckAdvisory(true);

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("SyncReferenceSUT.una", "D96", "-subr");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("SyncReferenceSUT.una", PresetupPattern, SetupForTests);
