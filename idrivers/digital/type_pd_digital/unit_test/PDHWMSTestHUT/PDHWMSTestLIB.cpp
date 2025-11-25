
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      PDHWMSTestLIB.cpp
//
// Description:
//      Hardware unit test for testing PD PatternBurst operations
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <testerbus/manager/TesterBusIf.h> // for displayEvents
#include "core/testerbus/manager/ThreadInfo.h"
#include <testerbus/resource/SegmentRsrcIter.h>
#include "config/phx_pd3x/PD3xGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "PD_WFCompiler.h"

using namespace LTXC;

utl_HWAttr &GetPDDigitalFilter();

static bool DBDone(false);
static int numOfPd3xBoards(0);

// setenv PD3x_HUT_MULTI_SLOT_TEST 1
bool isMultiSlotTest() {
    static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
    return multiSlotTest;
}

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

int32 getTotalCycleCountFunc(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(PD::WFCompilerManager::GetHardwareTypes());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_PD3x::SEG1::PD3::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    return val;
}


void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                               
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pindex = 0; pindex < numPins; pindex++) {
	    const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode
            }
        }
    }
}

void DoHWMSTest(std::string burstName, std::string patName, bool perSite, int sitei)
{
    IMPORT_UT_CONTEXT();

    PinML pins("AllPins");
    PinML logPins("AllComparePins");
    bool has_fail = false;
   
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    UnsignedM expectCycles = 0;
    StringM label;
    int siteIndex = patName.size() + 5;

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)  {
        int expCount(58);
        std::string jsriLabel = patName + std::string(".site1");
        switch (sitei) {
        case 1:
        case 5:
        case 9:
        case 13:
            expCount = 23;
            //jsriLabel = patName + std::string(".site1");
            break;
        case 2: 
        case 6:
        case 10:
        case 14:
            expCount = 28;
            jsriLabel[siteIndex] = '2';
            break;
        case 3:
        case 7:
        case 11:
        case 15:
            expCount = 38;
            jsriLabel[siteIndex] = '3';
            break;
        case 4:
        case 8:
        case 12:
        case 16: 
            expCount = 58;
            jsriLabel[siteIndex] = '4';
            break;
        }
        
        SITE site = (*siteItr);
        switch (site) {
        case SITE_1:
        case SITE_5:
        case SITE_9:
        case SITE_13:
            expectCycles[site] = (perSite) ? 23 : expCount;
            if (perSite == true)
                jsriLabel[siteIndex] = '1';
            label[site] = jsriLabel.c_str();
            break;
        case SITE_2:
        case SITE_6:
        case SITE_10:
        case SITE_14:
            expectCycles[site] = (perSite) ? 28 : expCount;
            if (perSite == true)
                jsriLabel[siteIndex] = '2';
            label[site] = jsriLabel.c_str();
            break;
        case SITE_3:
        case SITE_7:
        case SITE_11:
        case SITE_15:
            expectCycles[site] = (perSite) ? 38 : expCount;
            if (perSite == true)
                jsriLabel[siteIndex] = '3';
            label[site] = jsriLabel.c_str();
            break;
        case SITE_4:
        case SITE_8:
        case SITE_12:
        case SITE_16:
            expectCycles[site] = (perSite) ? 58 : expCount;
            if (perSite == true)
                jsriLabel[siteIndex] = '4';
            label[site] = jsriLabel.c_str();
            break;
        }
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1", "BasicLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        EnableLookbackFails();
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS Functional Tests, BurstName = " << burstName << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        
        DIGITAL.SetJSRIAddress(label);

        StringS DlogMsg, ActiveBurst = burstName.c_str();
        resultM = DIGITAL.TestPattern(StringS(ActiveBurst), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            DlogMsg = StringS(burstName.c_str()) + "/" + ActiveBurst  + "/" + StringS("TestPattern");
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
        }
        if (IsOnTester()) {
            UnsignedM CycleCount;
            
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, expectCycles);
            CHECK_EQUAL(expectCycles, CycleCount);
            if (CycleCount != expectCycles) {
                TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
                DlogMsg = StringS("PDBasicFunc") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
                DLOG.Value(CycleCount, expectCycles, expectCycles, UTL_VOID, DlogMsg);    
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Test - TestPattern(\"HWMSBurst\")\n"));
        else if (has_fail)
            RunTime.Breakpoint("AfterBurstF", StringS("HWMS Test - TestPattern(\"HWMSBurst\")\n"));

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    }        

}

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int numImas(SYS.GetNumberOfIMAModules());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = (numImas > 1) ? "PD3x_8Sites_Mima_AdapterBoard" : "PD3x_4Sites_AdapterBoard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_4Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_8Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_12Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        }
    }

    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
        BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
        if (symb != NULL) {
            EV_CURTP -> SetActiveLoadboard(symb);
            std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
            DBDone = true;
        }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

//----------------------------------------------------------------------------
TEST(PDBasicFunc)
{
    OpVar var("En_BasicFunc");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false) || !DBDone)) {
        cout << endl << endl << "Skipping PDBasicFunc Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDBasicFunc)" << endl;
    PinML pins("AllPins");


    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FuncTest", "ACMask", "DCMask", "FuncSetup1", "BasicLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        EnableLookbackFails();
        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Basic Functional Test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        
        StringS DlogMsg, ActiveBurst = "BasicFunc1";
        resultM = DIGITAL.TestPattern(StringS("BasicFunc1"), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            DlogMsg = StringS("PDBasicFunc") + "/" + ActiveBurst  + "/" + StringS("TestPattern");
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
        }

        UnsignedM ExpectedCycleCount = 256;
        UnsignedM CycleCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
        CHECK_EQUAL(ExpectedCycleCount, CycleCount);
        if (CycleCount != ExpectedCycleCount) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            DlogMsg = StringS("PDBasicFunc") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
            DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(BasicFunc1)\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test

    cout << endl << "End of TEST(PDBasicFunc)" << endl;
}

TEST(PDHWMSTest)
{
    OpVar op_var = OpVar::Find("En_HWMSTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << endl << "Skipping PDHWMSTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDHWMSTest)" << endl;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing HWMS Functional Tests" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    DoHWMSTest("HWMSBurst", "HWMS1", true, -1);
        
    if (!isMultiSlotTest()) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Functional Tests, using site 1 label" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 1);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Functional Tests, using site 2 label " << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 2);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Functional Tests, using site 3 label " << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 3);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Functional Tests, using site 4 label " << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 4);
    } else {
        if (numOfPd3xBoards >= 1) {
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, using site 1 label" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 1);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, using site 2 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 2);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, using site 3 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 3);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, using site 4 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 4);
        }

        if (numOfPd3xBoards >= 2) {
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 5 by using site 1 label" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 5);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 6 by using site 2 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 6);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 7 by using site 3 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 7);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 8 by using site 4 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 8);
        }

        if (numOfPd3xBoards >= 3) {
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 9 by using site 1 label" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 9);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 10 by using site 2 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 10);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 11 by using site 3 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 11);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 12 by using site 4 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 12);
        }

        if (numOfPd3xBoards >= 4) {
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 13 by using site 1 label" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 13);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 14  by using site 2 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 14);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 15 by using site 3 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 15);

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Global Functional Tests, test site 16 by using site 16 label " << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DoHWMSTest("GlobalBurst", "HWMS1_nops", false, 16);
        }
    }

    cout << "End of TEST(PDHWMSTest)" << endl;
}

TEST(PDHWMSSyncRefTest)
{
    OpVar op_var = OpVar::Find("En_HWMSSyncRefTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << endl << "Skipping PDHWMSSyncRefTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDHWMSSyncRefTest)" << endl;
    
    PinML pins("AllPins");
    bool has_fail = false;
    
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1Sync", "BasicLevels", "MySyncTable");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        EnableLookbackFails();
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        UTL::PatternSetup setup("HWMSSetup1Sync");

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        
        StringS const sync1("SyncIn1");
        StringS const sync2("SyncIn2");
        
        PinML trigInPin("trigIn");
        PinML trigIn2Pin("trigIn2");
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS SyncReference Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.ConnectSyncRefs ("HWMSSyncBurst");
        
        SYS.ConnectSyncRef(trigInPin, sync1);
        SYS.ConnectSyncRef(trigIn2Pin, sync2);

        BoolM flag1State = true;
        BoolM flag2State = true;
        BoolM expectedFlag1State = false;
        BoolM expectedFlag2State = false;

        // clear flags at start of pattern
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);                    // clear the F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);                    // clear the F2 flag

        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        DIGITAL.StartPattern(StringS("HWMSSyncBurst"));             // start the pattern
        expectedFlag1State = true;                                  // pattern advances to first flag loop and sets f1 true
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, expectedFlag1State);   // wait until the pattern reaches the point where it sets F1 true
            CHECK_EQUAL(status, false);   
        }                             // no timeout
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL(expectedFlag1State, flag1State);      

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"HWMSSyncBurst\") - All sites in F1 loop\n"));

        //
        // Loop over sites and set flag 1 false one at a time.
        Sites save_sites = ActiveSites;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {

            cout << "looping on site:" << *s1 << endl;

            // clear trigger on all sites and make sure that it is clear
            SYS.ClearTrigger(trigInPin);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, BoolM1D(false)));
            SYS.ClearTrigger(trigIn2Pin);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2Pin, BoolM1D(false)));
            
            DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
            CHECK_EQUAL (expectedFlag1State, flag1State);
            DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
            CHECK_EQUAL (expectedFlag2State, flag2State);

            cout << " Before writing Flag1 false for site " << *s1;
            cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

            // Setting flag 1 to false to release this site to advance to flag loop 2
            expectedFlag1State[*s1] = false;
            expectedFlag2State[*s1] = true;

            // set flag 1 false on a single site
            DIGITAL.SetFlag (DIGITAL_FLAG_F1, expectedFlag1State); // clear flag on 1 site to allow it to continue
            TIME.Wait(.1);
            if (IsOnTester()) {
                BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, expectedFlag2State);   // wait until the pattern reaches the point where it sets F2 true
                CHECK_EQUAL (false, status);                          // no timeout
            }
            // check flags
            DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
            CHECK_EQUAL (expectedFlag1State, flag1State);
            DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
            CHECK_EQUAL (expectedFlag2State, flag2State);

            cout << " After writing Flag1 false for site " << *s1;
            cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

            // Check the trigger state
            BoolM1D expectedTriggerState(1, false);
            expectedTriggerState[*s1][0] = true;
            CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigInPin, expectedTriggerState));
            cout << "site " << *s1 << " triggerState=" <<  SYS.ReadTriggerState(trigInPin, expectedTriggerState) << endl;
            CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigIn2Pin, expectedTriggerState));
            cout << "site " << *s1 << " trigger2State=" <<  SYS.ReadTriggerState(trigIn2Pin, expectedTriggerState) << endl;

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"HWMSSyncBurst\") - Clearing F1 loop for one site\n"));
      
        }

        DIGITAL.AbortPattern();       // just in case any are still running
        DIGITAL.DisconnectSyncRefs();

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Sync Reference Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.ConnectSyncRefs ("GlobalSyncBurst");

        expectedFlag1State = false;
        expectedFlag2State = false;

        // clear flags at start of pattern
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);                    // clear the F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);                    // clear the F2 flag

        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        DIGITAL.StartPattern(StringS("GlobalSyncBurst"));   // start the pattern
        expectedFlag1State = true;                                  // pattern advances to first flag loop and sets f1 true
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, expectedFlag1State);   // wait until the pattern reaches the point where it sets F1 true
            CHECK_EQUAL(status, false);                                // no timeout
        }
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL(expectedFlag1State, flag1State);      
      
        // clear trigger on all sites and make sure that it is clear
        SYS.ClearTrigger(trigInPin);
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, BoolM1D(false)));
            
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        cout << " Before writing Flag1 false";
        cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"GlobalSyncBurst\") - All sites in F1 loop\n"));

        // Setting flag 1 to false to release this site to advance to flag loop 2
        expectedFlag1State = false;
        expectedFlag2State = true;

        // set flag 1 false on a single site
        DIGITAL.SetFlag (DIGITAL_FLAG_F1, expectedFlag1State); // clear flag on 1 site to allow it to continue
        TIME.Wait(.1);
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, expectedFlag2State);   // wait until the pattern reaches the point where it sets F2 true
            CHECK_EQUAL (false, status);                 // no timeout
        }         
        // check flags
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        cout << " After writing Flag1 false";
        cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

        // Check the trigger state
        BoolM1D expectedTriggerState(1, true);
        CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigInPin, expectedTriggerState));
        cout << " triggerState=" <<  SYS.ReadTriggerState(trigInPin, expectedTriggerState) << endl;

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"GlobalSyncBurst\") - All sites in F2 loop\n"));

        DIGITAL.AbortPattern();       // just in case any are still running
        DIGITAL.DisconnectSyncRefs();

    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test

    cout << "End of TEST(PDHWMSSyncRefTest)" << endl;
}

TEST(PDHWMSFlagsCounterTest)
{
    OpVar op_var = OpVar::Find("En_HWMSFlagsCounterTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || !DBDone) {
        cout << endl << endl << "Skipping PDHWMSFlagsCounterTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDHWMSFlagsCounterTest)" << endl;
    
    PinML pins("AllPins");
    PinML logPins("AllComparePins");
    bool has_fail = false;
    
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1", "BasicLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        EnableLookbackFails();
        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        static const DigitalFlagS setFlag[3] = { DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3 };
        static const UnsignedS CountWhenRunning[3] = { 3, 3, 101}; 
        static const UnsignedS CountWhenDone[3] = { 8, 83, 146};
        static const StringS burstName[3] = {"FlagCounterHWMSBurst_F1", "FlagCounterHWMSBurst_F2", "FlagCounterHWMSBurst_F3"};
        static const StringS flagStr[3] = { "_F1", "_F2", "_F3" };
        
        Sites SaveSites = ActiveSites;
        if (IsOnTester()) {
            BoolM flags;
            cout << "-----------------------------------------------" << endl;
            cout << "  Performing HWMS SetFlag / ReadFlag / WaitForFlag"   << endl;
            cout << "-----------------------------------------------" << endl;
            // check CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
            CHECK(flags == false);
            const int maxFlags = 3;
            for (int i = 0; i < maxFlags; i++) {
                DIGITAL.StartPattern(burstName[i], false);
                BoolM flag_status = DIGITAL.WaitForFlag(setFlag[i], true);
                CHECK_EQUAL(false, flag_status);
                DigitalPatternStatusM status = DIGITAL_PATTERN_IDLE, simStatusValue = DIGITAL_PATTERN_RUNNING;
                DIGITAL.ReadPatternStatus(status, simStatusValue);
                CHECK_EQUAL(simStatusValue, status);
                // Check all the sites have flag set
                BoolM flagRead = false;
                DIGITAL.ReadFlag(setFlag[i], flagRead, true);
                cout << " Before SetFlag" << flagStr[i];
                cout << "     flagRead=" << flagRead << endl;
                CHECK_EQUAL(true, flagRead);
                UnsignedM Value(0);
                UnsignedM expCountValue(CountWhenRunning[i]);
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, expCountValue);
                cout << "     CycleCounter=" << Value << endl;
                CHECK_EQUAL(expCountValue, Value);
                // Reset the flag from one site at a time, check the status
                BoolM flagS = true;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    // Set one site false, leaving rest of the sites unchanged
                    flagS[*siteItr] = false;
                    DIGITAL.SetFlag(setFlag[i], flagS);
                    flag_status = DIGITAL.WaitForFlag(setFlag[i], flagS);
                    CHECK_EQUAL(false, flag_status);
                    // Wait for pattern to finish for that site
                    RunTime.SetActiveSites(*siteItr);
                    DIGITAL.WaitForPattern();
                    RunTime.SetActiveSites(SaveSites);
                    // Check the pattern status for all the sites
                    status = DIGITAL_PATTERN_IDLE;
                    simStatusValue[*siteItr] = DIGITAL_PATTERN_IDLE;
                    DIGITAL.ReadPatternStatus(status, simStatusValue);
                    CHECK_EQUAL(simStatusValue, status);
                    // Check all the sites have correct flag state
                    flagRead = true;
                    DIGITAL.ReadFlag(setFlag[i], flagRead, flagS);
                    cout << " After SetFlag" << flagStr[i];
                    cout << "    flagRead=" << flagRead << endl; 
                    CHECK_EQUAL(flagS, flagRead);
                    UnsignedM Value(0);
                    expCountValue[*siteItr] = CountWhenDone[i];
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, expCountValue);
                    cout << "     CycleCounter=" << Value << endl;
                    CHECK_EQUAL(expCountValue, Value);
                }
                // safely abort the flag loop pattern
                DIGITAL.AbortPattern();
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("HWMS Test - TestPattern(\"FlagCounterHWMSBurst\")\n"));
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(PDHWMSFlagsCounterTest)" << endl;
}

