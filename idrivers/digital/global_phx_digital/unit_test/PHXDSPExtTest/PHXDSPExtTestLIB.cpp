////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      PHXTestDSPLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond DSP send and capture operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

                                                                                                   
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>

using namespace std;

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // <add local helpers here>
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// ***************************************************************************** 

bool is32M(SITE site)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();

    // get the Diamond signal ID of the first pin in the currently active Pattern Sequence pin group
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter piter = iPins.Begin(site);
    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);

    // get the Diamond resource ID for the signal ID
    int dmdSite = (int) site - 1;
    std::vector<CSCRM_ResChannelPair*> *resChannels = resMap->getResChannel(signalId, dmdSite);
    csc::ResID resourceId = (*resChannels)[0]->getResource();

    // get the vector memory size of the board containing the resource ID
    CSCRM_ResourceInfo* resInfo = resMap->getResourceInfoByID(resourceId);
    csc::Slot slotNum = resInfo->getSlot();
    csc::VecMemSize memSize = instrMgr->getVMemDepth(csc::keInstrumentType_DPin96, slotNum);

    return ( (memSize == CSCCardImpBase::VM_32M) || (memSize == CSCCardImpBase::VM_64M) );
}

bool has32M()
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (is32M(*siteItr)) {
            return true;
        }
    }
    return false;
}

// ***************************************************************************** *************************

TEST(PHXDSPTest_SimpleLoopbackFTest)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of PHXDSPTest_SimpleLoopbackFTest" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "Seq1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    const int32 Th1CycleCount = has32M() ? 75: 78;
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    TMResultM resultsM;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    resultsM = DIGITAL.TestPattern(StringS("Th1"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }
    Breakpoint("AfterSimpleFunc");
    if (onTester) {
        int32 cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == Th1CycleCount);
        if (cycleCount != Th1CycleCount) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << Th1CycleCount << endl;
        }
    }
    
    std::cout << "=========================================" << std::endl;
    std::cout << "END of PHXDSPTest_SimpleLoopbackFTest" << std::endl;
    std::cout << "=========================================" << std::endl;
}

// The pin configuration fails first pass of resolveScanConfig(), but succeeds second pass
TEST(PHXDSPTest_ParallelSend)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of PHXDSPTest_ParallelSend" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "Seq1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   


    const int32 Th1CycleCount = has32M() ? 172: 175;
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    TMResultM resultsM;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    PinML refPins;
    UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("par_send1_ref", refPins);
    CHECK(reftype == UTL_PAT_REF_DSPSend);
    PinML par_send_pins ("P0000+P0001+P0002+P0003+P0004+P0005+P0006");

    DIGITAL.ClearAllSends();

    UnsignedS MaxWords = 100;
    DIGITAL.DefineParallelSend(par_send_pins, "par_send1", "par_send1_ref", MaxWords);

    UnsignedM1D data(128);
    for(int i = 0; i< 128; i++) data.SetValue(i,i);

    DIGITAL.LoadSend ("par_send1", data);

    DIGITAL.StartSend ("par_send1");

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }
    Breakpoint("AfterParallelSend");
    if (onTester) {
        int32 cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == Th1CycleCount);
        if (cycleCount != Th1CycleCount) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << Th1CycleCount << endl;
        }
    }
    
    std::cout << "=========================================" << std::endl;
    std::cout << "END of PHXDSPTest_ParallelSend" << std::endl;
    std::cout << "=========================================" << std::endl;
}

// SPR167588 - shared resource should be counted as only one channel regardless of number of sites.
// The test PHXDSPTest_ParallelSend2 (resource not shared) fails resolveScanConfig() but PHXDSPTest_ParallelSend3 (resource shared) pass    
TEST(PHXDSPTest_ParallelSend2)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of PHXDSPTest_ParallelSend2" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "Seq1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   


    const int32 Th1CycleCount = has32M() ? 172: 175;
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    TMResultM resultsM;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    PinML refPins;
    UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("par_send2_ref", refPins);
    CHECK(reftype == UTL_PAT_REF_DSPSend);
    PinML par_send_pins ("P0007+P0008");

    DIGITAL.ClearAllSends();

    UnsignedS MaxWords = 100;
    DIGITAL.DefineParallelSend(par_send_pins, "par_send2", "par_send2_ref", MaxWords);

    UnsignedM1D data(128);
    for(int i = 0; i< 128; i++) data.SetValue(i,i);

    DIGITAL.LoadSend ("par_send2", data);

    DIGITAL.StartSend ("par_send2");

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
   
    std::cout << "=========================================" << std::endl;
    std::cout << "END of PHXDSPTest_ParallelSend2" << std::endl;
    std::cout << "=========================================" << std::endl;
}

// SPR167588 - shared resource should be counted as only one channel regardless of number of sites.
// The test PHXDSPTest_ParallelSend2 (resource not shared) fails resolveScanConfig() but PHXDSPTest_ParallelSend3 (resource shared) pass    
TEST(PHXDSPTest_ParallelSend3)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of PHXDSPTest_ParallelSend3" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "Seq1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   


    const int32 Th1CycleCount = has32M() ? 172: 175;
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    TMResultM resultsM;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    PinML refPins;
    UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("par_send3_ref", refPins);
    CHECK(reftype == UTL_PAT_REF_DSPSend);
    PinML par_send_pins ("P0007+P0009");

    DIGITAL.ClearAllSends();

    UnsignedS MaxWords = 100;
    DIGITAL.DefineParallelSend(par_send_pins, "par_send3", "par_send3_ref", MaxWords);

    UnsignedM1D data(128);
    for(int i = 0; i< 128; i++) data.SetValue(i,i);

    DIGITAL.LoadSend ("par_send3", data);

    DIGITAL.StartSend ("par_send3");

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
   
    std::cout << "=========================================" << std::endl;
    std::cout << "END of PHXDSPTest_ParallelSend3" << std::endl;
    std::cout << "=========================================" << std::endl;
}


