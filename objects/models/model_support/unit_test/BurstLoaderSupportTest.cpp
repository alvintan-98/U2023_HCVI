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

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <UTL_ModelInterface.h>
#include "utl_PinML.h"
#include "PWTResolver.h"

const char *Setup1 = "DigSetup";
const char *Setup2 = "DigSetup2";
const char *Setup3 = "DigSetup3";
const char *LB1 = "Site2";
const char *Th1 = "Th1";
const char *Th2 = "Th2";
const char *Th3 = "Th3";
const char *Th4 = "Th4";
const char* pm_name[] = { "A15", "B15" };

const int NCyclesPat1 = 85;
const int NCyclesPat2 = 26192;

struct burstExpect
{
    const char * name;
    const char * parentName;
    const char * fullName;
    const char * firstPattern;
} bursts[] = {
    { "Th1", "DigSetup", "DigSetup.Th1", "VPat1"},
    { "Th2", "DigSetup", "DigSetup.Th2", "VPat2"},
    { "Th3", "DigSetup", "DigSetup.Th3", "VPat2"},
    { "Th4", "DigSetup", "DigSetup.Th4", "VPat2"}
};

// TEST PatternSetup ******************************************************
TEST(BurstLoaderTest)
{
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
        PWTResolver::Instance()->ExecuteSingle(Setup1);
        setup -> Execute();
        setup -> LoadTiming();
	setup -> RegisterPatSetup();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
    	CHECK(s1.Valid());
    	CHECK(s1.GetNumberOfPatternBurst() == 4);
        int numBurst = s1.GetNumberOfPatternBurst();
        for (int burstIdx = 0; burstIdx < numBurst; burstIdx++)
        {
            const EV_PatternBurst *burst = setup->GetPatternBurst (burstIdx);
            int burstId = burst->GetLoader()->GetLoaderId();
            UTLBurstLoaderSupport loaderSupport(burstId);
            UTL::StringS name = loaderSupport.GetName();
            CHECK_EQUAL (name, bursts[burstIdx].name);
            UTL::StringS parentName = loaderSupport.GetParentName();
            CHECK_EQUAL (parentName, bursts[burstIdx].parentName);
            UTL::StringS fullName = loaderSupport.GetFullName();
            CHECK_EQUAL (fullName, bursts[burstIdx].fullName);
            UTL::StringS patternName = loaderSupport.GetPattern(0).GetName();
            CHECK_EQUAL (patternName, bursts[burstIdx].firstPattern);
        }

        const EV_PatternBurst *burst = setup->GetPatternBurst (0);
        int burstId = burst->GetLoader()->GetLoaderId();
        UTLBurstLoaderSupport loaderSupport(burstId);

        const std::vector<UTL::StringS> &controlRefNamesSend = loaderSupport.GetDSPControlRefNames(UTL_PAT_REF_DSPSend);
        const std::vector<UTL::PinML> &controlRefPinsSend = loaderSupport.GetDSPControlRefPins(UTL_PAT_REF_DSPSend);
        CHECK_EQUAL (controlRefNamesSend.front(), "SerialSend32");
        CHECK_EQUAL (controlRefPinsSend.front(), PinML("P00"));

        const std::vector<UTL::StringS> &controlRefNamesCapture = loaderSupport.GetDSPControlRefNames(UTL_PAT_REF_Capture);
        const std::vector<UTL::PinML> &controlRefPinsCapture = loaderSupport.GetDSPControlRefPins(UTL_PAT_REF_Capture);
        CHECK_EQUAL (controlRefNamesCapture.front(), "SerialCapt32");
        CHECK_EQUAL (controlRefPinsCapture.front(), PinML("P01"));
    }
    ev_RunTime.Zap();
}


// *****************************************************************************
bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    Loadboard* lb = (Loadboard *)TR_FindSymbol(LB1, EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    EVO_PatSetup::CheckAndBindPatterns(TRUE);

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT);   // sets vale of CSCDPIN96Type::m_stopCounter and CSCDPIN96Type::m_storageMode correctly

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("BurstLoaderSupport.una", "D96", "-subr");
        
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("BurstLoaderSupport.una", PresetupPattern, SetupForTests);








