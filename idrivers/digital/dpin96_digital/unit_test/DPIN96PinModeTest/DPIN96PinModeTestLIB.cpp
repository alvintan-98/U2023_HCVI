////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank D. Nguyen
// Module:      DPIN96PinModeTestLIB.cpp
//
// Description:
//      Hardware unit test for testing Diamond PatternSequence's pinmode operations.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif


#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <stdio.h>
#include "testerbus/manager/TesterBusIf.h"

#include <unit_test/LtxUtso.h>

using namespace std;

// *****************************************************************************

static unsigned int hut_debug_code = 0;
bool IsBreakpointSet (const char* BPName, unsigned int hut_debug = 0)
{
    bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName)))
        brk = TRUE;
    return(brk);
}

void Breakpoint (const char* BPName)
{
    //char *BPName = "AfterBurst";
    if (RunTime.BreakpointActive(BPName))
        {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
}

void UnRegisterPsetup(const char *Name) {
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
        if (symb -> GetType() == EV_PAT_SETUP) {
            EVO_PatSetup *setup = (EVO_PatSetup *)symb;
            ev_RunTime.UnregisterPatSetup(setup);
        }
    }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

TEST(InitialSystemDefaultsTest)
{
    std::cout << "Testing Initial System defaults..." << std::endl;
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

    // No PinConfig defined in the PatternSetup - default to the pintypes:
    // Drive Off, Compare Mask, Load Off for input, output, and bidirect pins
    PinML all_pins("AllPins");
    CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(all_pins));
    CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(all_pins));
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(all_pins));
}

TEST(PinModeDefaultsTest)
{
    std::cout << "Testing the Pattern Setup's PinMode defaults for missing PinConfig ..." << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "Mask1", "pwt_levels1", "BasicPatSetup1");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
        {
            PinML all_pins("AllPins");

            // No PinConfig defined in the PatternSetup - default to the pintypes
            // Drive Pattern, Compare Pattern, Load Off for input, output, and bidirect pins

	    // TODO: Update to DIGITAL_DRV_MODE_OFF when GENERIC Layer PinConfig Settings are updated
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(all_pins));
	    // TODO: Update to DIGITAL_CMP_MODE_MASK when GENERIC Layer PinConfig Settings are updated
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(all_pins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(all_pins));

	    UnRegisterPsetup("BasicPatSetup1");
        }
	ev_RunTime.Zap();
}

TEST(PinModeDirectionOverridesTest)
{
    std::cout << "Testing Pattern Setup's default PinMode direction overrides..." << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "Mask1", "pwt_levels1", "BasicPatSetup2");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
        {
            PinML Apins("ChanA");
            PinML Bpins("ChanB");
            PinML Cpins("ChanC");
            PinML Dpins("ChanD");

            // Check Pattern Setup's PinConfig default overrides
            // ChanA - Dir:Input
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Apins));
	    // TODO: Update to DIGITAL_CMP_MODE_MASK when GENERIC Layer PinConfig Settings are updated
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Apins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(Apins));
            // ChanB - Dir:Output
	    // TODO: Update to DIGITAL_DRV_MODE_OFF when GENERIC Layer PinConfig Settings are updated
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Bpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Bpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(Bpins));
            // ChanC - Dir:Bidirect
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Cpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Cpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(Cpins));
            // ChanD - Dir:Bidirect
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Dpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Dpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(Dpins));

	    UnRegisterPsetup("BasicPatSetup2");
        }

    ev_RunTime.Zap();
}


TEST(PinModeOverridesMiscellaneousTest)
{
    std::cout << "Testing Pattern Setup's pinmode miscellaneous overrides settings..." << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "Mask1", "pwt_levels1", "BasicPatSetup3");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
        {
            PinML Apins("ChanA");
            PinML Bpins("ChanB");
            PinML Cpins("ChanC");
            PinML Dpins("ChanD");

            // check pinmode overrides
            // ChanA - Dir:Output
            CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(Apins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Apins));
            CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(Apins));
            // ChanB - Dir:Input
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Bpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(Bpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(Bpins));
            // ChanC - Dir:Bidirect
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Cpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Cpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(Cpins));
            // ChanD - Dir:Bidirect
            CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(Dpins));
            CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(Dpins));
            CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(Dpins));

	    UnRegisterPsetup("BasicPatSetup3");
        }

    ev_RunTime.Zap();
}

TEST(PinModeDriveOnDynamicTest)
{
    std::cout << "Testing Drive ON using a pattern" << std::endl;

    bool onTester = evc_RunTime::ConnectedToTester();
    const int32 Th1CycleCount = 32;

    UnitTestSetupObjects setupObjects("TestGroup_FuncTest_DriveOn__0", "Mask1", "pwt_levels1", "BasicPatDriveOn");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    {
	PinML pins("AllPins");
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	cout << "------------------------------------" << endl;
	cout << "  Performing TestPattern(BurstDrvOn)" << endl;
	cout << "------------------------------------" << endl;

	TMResultM resultsM = DIGITAL.TestPattern(StringS("BurstDrvOn"), true, TM_PASS);
	DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

	CHECK_EQUAL(TM_PASS, resultsM);

	if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(BusrtDriveOn)\n"));

	UnRegisterPsetup("BasicPatDriveOn");
    }

    ev_RunTime.Zap();
}

TEST(PinModeDriveOnDynamicReversedTest)
{
    std::cout << "Testing Drive ON with BiDirect pins Reversed using a pattern" << std::endl;

    bool onTester = evc_RunTime::ConnectedToTester();
    const int32 Th1CycleCount = 32;

    UnitTestSetupObjects setupObjects("TestGroup_FunctTest_DriveOn_Reversed__0", "Mask1", "pwt_levels1", "BasicPatDriveOnReversed");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    {
	PinML pins("AllPins");
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	cout << "------------------------------------" << endl;
	cout << "  Performing TestPattern(BurstDrvOnReversed)" << endl;
	cout << "------------------------------------" << endl;

	TMResultM resultsM = DIGITAL.TestPattern(StringS("BurstDrvOnReversed"), true, TM_PASS);
	DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

	CHECK_EQUAL(TM_PASS, resultsM);

	if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(BusrtDriveOnReversed)\n"));

	UnRegisterPsetup("BasicPatDriveOnReversed");
    }

    ev_RunTime.Zap();
}


