////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      DmsdBurstSupportSUT.cpp
//
// Description:
//	Unit test for MSDI Pattern Exec operation.
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include "Device.hxx" // for TR_FindSymbol
#include "PatternLV.hxx"

#include <RunTimeData.hxx>
#include <PatSetup.hxx>

#include <Unison.h>
#include <dev/UTLBurstSupport.h>
#include <dev/UTLPatternSupport.h>

bool PreSetup(void)
{
    CompilePatterns("DmsdBurstSupportSUT.uno", "FX");	
    PatternLV::SetArtSegmentTest();
    return true;
}
bool PostSetup(void)
{
    { // load adapter board
	SharedMemory::lock shmLock; // get semaphore to access shared memory
	EV_CURTP->SetActiveLoadboard(TR_FindSymbol("OddEven_6Sites", EV_LOADBOARD));
    } // release semaphore

    return true;
}

TEST(DmsdBurstSupportTests)
{
    cout << "Start of DmsdBurstSupport SUT tests" << endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "DCMask", "MPSA");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
	bool errFound = false;

        PatternSetup s1 = RunTime.GetActivePatternSetup();
        CHECK(s1.Valid());
        CHECK(s1.GetNumberOfPatternBurst() == 0);	// no bursts for MSDI model

	// =====================================================================================

        Pattern p1 = "MPatA";
        CHECK(p1.Valid());
	int threadId1 = UTLDmsdBurstSupport::ActivateBurst(p1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
        CHECK(threadId1 >= 0);

	UTLDmsdBurstSupport bs1(threadId1);

	CHECK(bs1.GetPatSetupName() == "MPSA");
	CHECK(bs1.GetThreadName() == "MPatA");

	UTLPatternLV patLV1 = bs1.GetPatternLV(p1.GetIdentifier(), 0);
	CHECK(patLV1.Valid());
	StringS labelName1 = patLV1.GetLabel(0);
	CHECK(labelName1.Valid());
	CHECK(labelName1 == StringS("func_pat_a1"));

	CHECK(bs1.GetActiveKeepAlivePattern(errFound).Valid() == false);
	CHECK(bs1.GetActiveKeepAlivePatName() == "");

	CHECK(bs1.HasStartLabel() == false);
	CHECK(bs1.GetStartLabel().Valid() == false);
	CHECK(bs1.HasIgnoreLabel() == false);
	CHECK(bs1.GetIgnoreLabel().Valid() == false);
	CHECK(bs1.HasTriggerLabel() == false);
	CHECK(bs1.GetTriggerLabel().Valid() == false);

	CHECK(bs1.GetIgnoreCount() == 0);
	CHECK(bs1.GetExecMode() == EVP_ExecuteNormal);
	CHECK(bs1.GetThreadReloadId(true) == 0);
	CHECK(bs1.GetDSPPins(UTL_DSP_SEND) == -1);
	CHECK(bs1.GetHardwareMultisiteFlag() == false);
	CHECK(bs1.GetExecStatus() == EVP_Dmsd_ExecUpToDate);

	// =====================================================================================

        Pattern p2 = "MPatB";
        CHECK(p2.Valid());
        int threadId2 = UTLDmsdBurstSupport::ActivateBurst(p2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
	CHECK(threadId2 >= 0);

	UTLDmsdBurstSupport bs2(threadId2);

	CHECK(bs2.GetPatSetupName() == "MPSA");
	CHECK(bs2.GetThreadName() == "MPatB");

	UTLPatternLV patLV2 = bs2.GetPatternLV(p2.GetIdentifier(), 0);
	CHECK(patLV2.Valid());
	StringS labelName2 = patLV2.GetLabel(0);
	CHECK(labelName2.Valid());
	CHECK(labelName2 == StringS("func_pat_b1"));

	CHECK(bs2.GetActiveKeepAlivePattern(errFound).Valid() == false);
	CHECK(bs2.GetActiveKeepAlivePatName() == "");

	CHECK(bs2.HasStartLabel() == false);
	CHECK(bs2.GetStartLabel().Valid() == false);
	CHECK(bs2.HasIgnoreLabel() == false);
	CHECK(bs2.GetIgnoreLabel().Valid() == false);
	CHECK(bs2.HasTriggerLabel() == false);
	CHECK(bs2.GetTriggerLabel().Valid() == false);

	CHECK(bs2.GetIgnoreCount() == 0);
	CHECK(bs2.GetExecMode() == EVP_ExecuteNormal);
	CHECK(bs2.GetThreadReloadId(true) == 1);
	CHECK(bs2.GetDSPPins(UTL_DSP_SEND) == -1);
	CHECK(bs2.GetHardwareMultisiteFlag() == false);
	CHECK(bs2.GetExecStatus() == EVP_Dmsd_ExecUpToDate);
    }
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("DmsdBurstSupportSUT.uno", PreSetup, PostSetup);

