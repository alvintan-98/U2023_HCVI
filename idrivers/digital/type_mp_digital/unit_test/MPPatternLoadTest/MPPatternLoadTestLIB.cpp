////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013-2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MPPatternLoadTestLIB.cpp
//
// Description:
//      Hardware unit test for testing MPT PatternPatternLoad operations
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

//#include <CSCRM_ResMap.h>
#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "config/phx_mp1/MP1Globals.h"

// *****************************************************************************

static unsigned int hut_debug_code = 1;

namespace {
    const int32 Pat0CycleCount = 144;
    const int32 Pat1CycleCount = 131632;
}
// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
}

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
}

//----------------------------------------------------------------------------
void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

//----------------------------------------------------------------------------
void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

//----------------------------------------------------------------------------
int32 getTotalCycleCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());

    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB;
    int32 val = reg.read(regAddr) * 8;

    return val;
}

//----------------------------------------------------------------------------
int getPinIndex(const PinML& pinList, const StringS& pinName)
{
    int numPins = pinList.GetNumPins();
    for (int i = 0; i < numPins; i++) {
        if (pinList[i].GetName() == pinName)
            return i;
    } 
    return -1;
}

// ***************************************************************************** *************************

static StringS burstName("");

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(burstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
TEST(PHXTestPatternLoadInit)
{
    // This must be the first test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    } // if (HUT_DEBUG_STRING != NULL)
}

// This should be the 1st TEST to ensure these variables gets set correctly
TEST(SetGlobalDebugEnvironment)
{
    DisplayEvents("Dump PHX Hardware Events");
} // TEST (SetGlobalDebugEnvironment)

TEST(PHXTestPatternLoad)
{
    cout << endl << "Start of PHX PatternLoad tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        TMResultM resultM;

        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact Test(Th0)" << endl;
        cout << "--------------------------------------"  << endl;

        burstName = "Th0";
        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat0CycleCount);
            if (cycleCount != Pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat0CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0)\n"));
	
        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact On Bigger Pattern Test(Th1)" << endl;
        cout << "--------------------------------------"  << endl;

        burstName = "Th1";
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1)\n"));
	return;

    }
    cout << endl << "End of PHX Burst tests" << endl;
}


TEST(PHXTestFixDiffPatternLoad)
{
    cout << endl << "Start of PHX FixedDiffPatternLoad tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetupFixedDiff");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        TMResultM resultM;

        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact Test(ThDiff)" << endl;
        cout << "--------------------------------------"  << endl;

        burstName = "Th0";
        resultM = DIGITAL.TestPattern(StringS("ThDiff"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat0CycleCount);
            if (cycleCount != Pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat0CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(ThDiff)\n"));

    }
    cout << endl << "End of PHX Burst tests" << endl;
}

