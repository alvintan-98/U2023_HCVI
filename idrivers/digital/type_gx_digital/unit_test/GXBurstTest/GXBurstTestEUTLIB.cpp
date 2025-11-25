////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXBurstTestEUTLib.cpp
//
// Description:
//      Enginerring unit test for testing GX PatternBurst operation based on Dmd PatternBurst.
//
//      GX Sequencer Micro Instruction coverage by different Th PatternBursts.
//           RPT:                         Th1,Th2, Th3, Th4, Th5, Th12, Th13, Th14, Th16
//           LOOP_CPU, ENDLOOP_CPU :                    Th8, Th11 
//           SETFLAG(F1), COND F1, CJGX LoopStart1:     Th9
//           SETFLAG(F2), COND F2, CJGX LoopStart2:     Th9
//           SETFLAG(F3), COND F3, CJGX LoopStart3:     Th9
//           SETFLAG(F1), COND F1, CJGX LoopStart1:     Th9
//           RPT_CPU                                    Th10
//           CLOOPA n, CENDLOOPA F1, SETFLAG(F2)        Th13,TH14,TH15
//           CLOOPB n, CENDLOOPB F2, SETFLAG(F3)        Th13,TH14,TH15
//           LOOPA n,  ENDLOOPA                         Th15
//           STOP_IDLE                                  Th17
//           STOP_FAIL                                  Th18
//           STOP_KA                                    Th19
//           USEQ
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "include/user/UnisonInclude.h"
#include <dev/UTLDriverManager.h>
#include <UTLErrorHandlerSA.hxx>
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"

#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "UTL_ModelInterface.h"

#include "GX_Pattern.h"
#include "TIPattern.hxx"


#define TEST_FAIL_FLAG                    1  
#define TEST_NEGATIVE                     1  
#define TEST_BURST                        1
#define TEST_FAIL_LOG                     1
#define TEST_FLAGS                        1
#define TEST_DATALOG                      1
#define TEST_CONDLOOP                     1
#define TEST_KEEPALIVE                    0
#define TEST_JMPJSRI                      1 
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE 1
#define TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST  1
#define TEST_WALKING_FAIL                 1
#define TEST_DUT_SAFE_MODE                1
#define TEST_GX_SiteBool_CLASS            1
#define TEST_RESOURCE_REPORT              1
#define TEST_JSRI_SITES_SPLIT             0
#define TEST_LACKCYCLES_SPR167826         1
#define TEST_SET_JSRI                     1
#define TEST_INC_MAPPING                  1
// *****************************************************************************


namespace {
    const int32 Th1CycleCount  = 1073; 
    const int32 Pat1CycleCount = 1361; 
    const int32 Pat1Pat11CycleCount = 1104;                                          
    const int32 Th2StopOnCycleCount = 30000;
    const int32 Pat2CycleCount = 62179;
    const int32 Th3CycleCount  = 467; 
    const int32 Th4CycleCount  = Th3CycleCount;
    const int32 Th5CycleCount  = 362; 
}
// ---------------------------------------------------------------------------

////////////////////////////////////////////////////////////////////////////////
namespace
{

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}
}


//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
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
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // GX only
    }
}

// *****************************************************************************
void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}
// ***************************************************************************

//----------------------------------------------------------------------------
// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    DisplayEvents("Dump GX Hardware Events");
} // TEST (SetGlobalDebugEnvironment)


#if TEST_BURST
#include <GX_PatternExec.h>

TEST(GXBurstTest)
{
    cout << endl << endl << "Start of GX Burst tests" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        PinML pins("AllPins");
        PinML logPins("PinsWithoutClks");

        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
#ifdef  TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing Negative Test for TestPattern(), StartPattern() and ExecutePattern() with invalid parameters" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1a"), true, (TMResultM)UTL_VOID);
        CHECK(resultM == TM_FAIL);
        DIGITAL.StartPattern(StringS("Pat1a"));
        DIGITAL.ExecutePattern(StringS("Pat1a"));
#endif // TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Th1)" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, (TMResultM)UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th1)\n"));

        // EV_BreakPoint("After TestPattern(Th1)");

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1.Pat11)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1.Pat11"), true, TM_PASS);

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat1.Pat11)\n"));

        cout << "-------------------------------------------------------------"  << endl;
        cout << "  Performing TestPattern(Th2) with PatternRow & StopOnCount"    << endl;
        cout << "-------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th2)\n"));

        cout << "-------------------------------------------------------------"
                << endl;
        cout << "  Performing TestPattern(Th2)" << endl;
        cout << "-------------------------------------------------------------"
                << endl;

        resultM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th2)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with errors"   << endl;
        cout << "-------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th3"), false, TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th3)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3) with errors"  << endl;
        cout << "-------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat3"), false, TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat3)\n"));

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5) with PatternRow & IgnoreFail Regions"   << endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
        // EV_BreakPoint("After TestPattern(Th5)");

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th1)"   << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(UTL_VOID);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "----------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th2) with PatternRow & StopOnCount"   << endl;
        cout << "----------------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th2"));
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1) with all pins in FastEdge mode"  << endl;
        cout << "----------------------------------" << endl;
        PinML pinsForFastEdge("DIG1Pins");
        StringM1D savedModes(pinsForFastEdge.GetNumPins(), "GX1:PWRMODE:HIVOLTAGE");
        savedModes = DIGITAL.GetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE");
        DIGITAL.SetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE:FASTEDGE");
        CHECK_EQUAL("GX1:PWRMODE:FASTEDGE", DIGITAL.GetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE")); 
        FloatM1D oldVih = DIGITAL.GetVih(pinsForFastEdge);
        FloatM1D fastVih(pinsForFastEdge.GetNumPins(), 2.6);
        DIGITAL.SetVihVil(pinsForFastEdge, fastVih, DIGITAL.GetVil(pinsForFastEdge));
        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        DIGITAL.SetInstrumentMode(pinsForFastEdge, savedModes);
        DIGITAL.SetVihVil(pinsForFastEdge, oldVih, DIGITAL.GetVil(pinsForFastEdge));

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3)"   << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat3)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat3"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), ReadPatternStatus()"   << endl;
        cout << "-----------------------------------------------------" << endl;

        unsigned int poll_cnt = 0;
        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        while (status == DIGITAL_PATTERN_RUNNING) {
            poll_cnt++;
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        }
        cout
                << "After StartPattern, number of times status polled before idle = "
                << poll_cnt << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPatternResult()"   << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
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

        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), Abort Pattern()"   << endl;
        cout << "-------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th4) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th4"), false, TM_PASS);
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
        // EV_BreakPoint("After TestPattern(Th4) with IgnoreCount");

        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, IgnoreCount)"   << endl;
        cout << "--------------------------------------------" << endl;

        int ignoreCount = 40; // failed at 32
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), false, TM_PASS);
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
        // EV_BreakPoint("After TestPattern(Th3, Modes) with IgnoreCount");


        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3, IgnoreCount)"  << endl;
        cout << "--------------------------------------------" << endl;

        ignoreCount = 40;
        resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), false, TM_PASS);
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
        //            EV_BreakPoint("After TestPattern(Pat3, Modes) with IgnoreCount");

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, StopOnFail+2)" << endl;
        cout << "-------------------------------------------" << endl;

        ignoreCount = 34;
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3, IgnoreCount)"   << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3, IgnoreCount+1)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 33;
        DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        FILE *fp;

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(ScanBurst1)" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("ScanBurst1");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ScanBurst1)" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("ScanBurst1");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(ScanBurst1)" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("ScanBurst1");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("DIGScan1.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(ScanBurst1).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        unsigned int burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("DIGPat400");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        fp = fopen("DIGPat400.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(DIGPat400).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp);

#if TEST_NEGATIVE

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI without calling SetJSRIAddress with Extended Validation = false." << endl;
        cout << "-------------------------------" << endl;

        bool savedExtendedValidationMode(EV_CURTP->GetExtendedValidationMode());

        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetTimeout(1);
        DIGITAL.TestPattern("DIGPat400"); // Expect no error message
        DIGITAL.TestPattern("DIGPat400"); // Expect no error message

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI without calling SetJSRIAddress with Extended Validation = true." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.TestPattern("DIGPat400"); // Expect extended validation error message
        DIGITAL.TestPattern("DIGPat400"); // Expect extended validation error message

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): test for label not known as valid subroutine start address with Extended Validation = false." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetJSRIAddress(StringS("DIGPat400.DIGPat400_Begin")); // Expect no error message
        DIGITAL.TestPattern("DIGPat400"); // Expect no error message
        DIGITAL.TestPattern("DIGPat400"); // Expect no error message

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): test for label not known as valid subroutine start address with Extended Validation = true." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.SetJSRIAddress(StringS("DIGPat400.DIGPat400_Begin")); // Expect no error message in simulation because burst is not running
        DIGITAL.TestPattern("DIGPat400"); // Expect extended validation error message
        DIGITAL.TestPattern("DIGPat400"); // Expect extended validation error message

        // JSRI Address with mix of labels; some are valid subroutine start address and some are not
        StringM jsriLabel("DIGPat400_HWMS.JsrLabel1"); // A valid subroutine start addresses
        jsriLabel[*ActiveSites.Begin()] = "DIGPat400_HWMS.DIGPat400_Begin"; // A valid label but not a valid subroutine start address

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS test for label mix known and not known as valid subroutine start address with Extended Validation = false." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetJSRIAddress(jsriLabel); // Expect no error message in simulation because burst is not running
        DIGITAL.TestPattern("DIGPat400_HWMS"); // Expect no error message
        DIGITAL.TestPattern("DIGPat400_HWMS"); // Expect no error message

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS test for label mix known and not known as valid subroutine start address with Extended Validation = true." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.SetJSRIAddress(jsriLabel); // Expect no error message in simulation because burst is not running
        DIGITAL.TestPattern("DIGPat400_HWMS"); // Expect extended validation error message
        DIGITAL.TestPattern("DIGPat400_HWMS"); // Expect extended validation error message

        // Restore to single value
        jsriLabel = "DIGPat400_HWMS.JsrLabel1";
        DIGITAL.SetJSRIAddress(jsriLabel);

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1) with all pins in FastEdge mode, with ExtendedValidation errors"  << endl;
        cout << "----------------------------------" << endl;
        pinsForFastEdge = "DIG1Pins";
        savedModes = "GX1:PWRMODE:HIVOLTAGE";
        savedModes = DIGITAL.GetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE");
        fastVih = 2.6;
        oldVih = DIGITAL.GetVih(pinsForFastEdge);
        DIGITAL.SetVih(pinsForFastEdge, fastVih);
        DIGITAL.SetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE:FASTEDGE");
        CHECK_EQUAL("GX1:PWRMODE:FASTEDGE", DIGITAL.GetInstrumentMode(pinsForFastEdge, "GX1:PWRMODE"));
        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        DIGITAL.SetInstrumentMode(pinsForFastEdge, savedModes);
        DIGITAL.SetVihVil(pinsForFastEdge, oldVih, DIGITAL.GetVil(pinsForFastEdge));
        
        // Restore Extended Validation mode
        EV_CURTP->SetExtendedValidationMode(savedExtendedValidationMode);
        UTL_DRIVER_MANAGER::SetExtendedValidation(savedExtendedValidationMode);

#endif // TEST_NEGATIVE

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpBurstMS) with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpBurstMS");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);    

        fp = fopen("JumpBurstMS.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpBurstMS).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CheckJmpCacheBurst) with same JMP instruction from different pattern burst  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckJmpCacheBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        fp = fopen("CheckJmpCacheBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(CheckJmpCacheBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp);

#if TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LackCyclesBurst)  with invalid JMP instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("LackCyclesBurst");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        
#endif    

        cout << "-------------------------------" << endl;
        cout << "  Performing SegmentLookupTest Jump of pattern error " << endl;
        cout << "-------------------------------" << endl;
        // test seglookup error overrunning when jmping out of pattern into another pattern.
        EVO_TIPattern* tipat = (EVO_TIPattern*)TR_FindSymbol("JumpFrmPatToPatError", EV_TI_PATTERN);
        CHECK(tipat != NULL);
        PatternLV* srclv = tipat->GetGenericPatternLVI();
        CHECK(srclv != NULL);
        
        int patCount = srclv->GetPatternCount();
        CHECK_EQUAL(298, patCount);

        EV_SegmentLookup* seglookup = srclv->GetSegmentLookupI();
        CHECK(seglookup != NULL);
		
        EV_SegData data;
        int fvstatus = seglookup->FindVec (15, 0, 23, data);
        CHECK(fvstatus != 0);

    }
    ev_RunTime.Zap();
    cout << "End of GX Burst tests" << endl;
}

#endif

#ifdef TEST_LACKCYCLES_SPR167826 
TEST(GXBurstTestLackCycle_SPR167826)
{
    cout << endl << endl << "Start of GX BurstLackCycles_SPR167826 tests" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetup_SPR167826");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        PinML pins("AllPins");
        PinML logPins("PinsWithoutClks");

        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        cout << "-------------------------------" << endl;
        cout << "  Performing JumpBurst TestPattern(LackCyclesBurst_JMP_OK)  with invalid JMP instruction pattern at last row in pattern burst" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_JMP_OK"));
        cout << "-------------------------------" << endl;
        cout << "  Performing JumpBurst TestPattern(LackCyclesBurst_CJMP_OK)  with invalid CJMP instruction pattern at last row in pattern burst" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_CJMP_OK"));
        cout << "-------------------------------" << endl;
        cout << "  Performing JumpBurst TestPattern(LackCyclesBurst_JSR_OK)  with invalid JSR instruction pattern at last row in pattern burst" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_JSR_OK"));
        cout << "-------------------------------" << endl;
        cout << "  Performing JumpBurst TestPattern(LackCyclesBurst_CJSR_OK)  with invalid CJSR instruction pattern at last row in pattern burst" << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_CJSR_OK"));

#if TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LackCyclesBurst_JMP)  with invalid JMP instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_JMP"));
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LackCyclesBurst_CJMP)  with invalid CJMP instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_CJMP"));
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LackCyclesBurst_JSR)  with invalid JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_JSR"));
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LackCyclesBurst_CJSR)  with invalid CJSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.StartPattern(StringS("LackCyclesBurst_CJSR"));
#endif
    }
    ev_RunTime.Zap();
    cout << "End of GX Burst tests" << endl;
}
#endif

#if TEST_JMPJSRI
#include <GX_PatternExec.h>

TEST(GXJumpJSRITest) {
    cout << endl;
    cout << "----------------------------------------" << endl;
    cout << "Start of GX JMP/JSR and JSRI tests"        << endl;
    cout << "----------------------------------------" << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "MSDSetup1");
    CHECK(setupObjects.Valid());
    { 
        cout << "-----------------------------------------" << endl;
        cout << "  Entry setup: Mask1, diag_levels1, MSDSetup1  " << endl;
        cout << "-----------------------------------------" << endl;

        PinML pins("AllPins");
        DigitalPatternStatusM status;
        TMResultM resultsM;
        FILE *fp;

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpBurst) with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(JumpBurst)  with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("JumpBurst");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(JumpBurst)  with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("JumpBurst");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTargetCache.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTargetCache).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        unsigned int burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpTargetCacheLimitsBurst) with JMP, JSR instructions out of cache limit" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpTargetCacheLimitsBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTargetCacheLimitsBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTargetCacheLimitsBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpTarget32JmpUsageBurst) with JMP instructions within limit" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpTarget32JmpUsageBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTarget32JmpUsageBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTarget32JmpUsageBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpTarget33JmpUsageBurst) with JMP instructions out of cache limit" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpTarget33JmpUsageBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTarget33JmpUsageBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTarget33JmpUsageBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpTarget32JsrUsageBurst) with JMP instructions within limit" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpTarget32JsrUsageBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTarget32JsrUsageBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTarget32JsrUsageBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpTarget33JsrUsageBurst) with JMP instructions out of cache limit" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("JumpTarget33JsrUsageBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        fp = fopen("JumpTarget33JsrUsageBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(JumpTarget33JsrUsageBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp); 

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MSDBurst1)" << endl;
        cout << "-------------------------------" << endl;


        DIGITAL.SetTimeout(1);
        cout << "-------------------------------" << endl;
        cout << "  Performing Set/GetJSRIAddress()" << endl;
        cout << "-------------------------------" << endl;
        StringM LabelGet = DIGITAL.GetJSRIAddress();
        CHECK(LabelGet.Valid());
        CHECK_EQUAL("", LabelGet);    
        StringM LabelSet("MSDFormats.Subr1");
        DIGITAL.SetJSRIAddress(LabelSet);     
        LabelGet = DIGITAL.GetJSRIAddress();
        CHECK(LabelGet.Valid());
        CHECK_EQUAL(LabelSet, LabelGet);    
        DIGITAL.TestPattern("MSDBurst1", true, TM_PASS);

        fp = fopen("MSDFormats.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing GX_PatternExecMgr::getInstance()->getPatternExec(MSDBurst1).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        GX_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp);

        cout << "-------------------------------" << endl;
        cout << "  Performing WaitForPatternResult(TM_NOTEST)" << endl;
        cout << "-------------------------------" << endl;
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                               << ".  Expected = TM_NOTEST" << endl;
            }
        }

#if TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing Negative Test for Set/GetJSRIAddress() with invalid label" << endl;
        cout << "-------------------------------" << endl;
        StringM InvalidLabel("MSDFormats.Sub1");
        DIGITAL.SetJSRIAddress(InvalidLabel);
        DIGITAL.TestPattern("MSDBurst1", true, TM_PASS);

#endif // TEST_NEGATIVE

     }
    ev_RunTime.Zap();
    cout << endl << "End of GX JMP/JSRI tests." << endl;
}
#endif

#if TEST_FAIL_LOG

TEST(GXFailLogTest)
{
    cout << endl << endl << "Start of GX Fail Log tests"
         << endl << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        StringS Burst_Th1 = "Th1"; // "regular" pattern, no failures
        StringS Burst_Th2 = "Th2"; // long, low-speed pattern
        StringS Burst_Th3 = "Th3"; // pattern with failures (half-way-thru)
        StringS Burst_Th4 = "Th4"; // pattern with failures and ignoreCount to ignore them all

        PinML pins("AllPins");
        PinML logPins("PinsWithoutClks");
        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DigitalPackedFailsStruct cycleData;
        TMResultM resultM;

#if TEST_NEGATIVE
        // testing unsupported APIs for error handling
        cout << "-------------------------------------" << endl;
        cout << "  Testing invalid CaptureFailCycles() calls with invalid Pattern name"     << endl;
        cout << "-------------------------------------" << endl;
        StringS pat("Pat4.Pat4Bad");
        DIGITAL.CaptureFailCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
#endif //TEST_NEGATIVE
         // validate single pattern with legal start label and stop label with offset
        StringS b1 = "Th1";
        CHECK(b1.Valid());
        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1), CaptureFailCycles(), CaptureAllCycles()" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(b1);
        StringS pat1("Pat1");
        DIGITAL.CaptureFailCycles(logPins, pat1, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllCycles(logPins, pat1, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << "Simulation: Skipping GX Fail Log tests" << endl;
        } 
    }
    ev_RunTime.Zap();
    cout << "End of GX Fail Log tests" << endl << endl;
}

#endif

#if TEST_FLAGS
TEST(GXFlagsCountersTest)
{
    cout << endl << "Start of GX Flags and Counters tests" << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        // testing unsupported APIs for error handling
        UnsignedM count;
        UnsignedM1D counts;
        SiteIter siteItr = ActiveSites.Begin();
        flags = true;
        flags[*siteItr] = false;
#if TEST_NEGATIVE
        cout << "-----------------------------------------------" << endl;
        cout << "  Performing negative test for SetFlag / ReadFlag / WaitForFlag with invalid parameters"   << endl;
        cout << "-----------------------------------------------" << endl;
 
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_FAIL, false); // FAIL flag is read-only
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, true); // illegal to set CPU flag true
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_FAIL, true); // illegal to wait for FAIL flag        
        DIGITAL.ReadFlag(pins[0], DIGITAL_FLAG_F1, flags, UTL_VOID); // error only work for FAIL Flag
        DIGITAL.ReadFlag(DIGITAL_FLAG_TA0, flags, UTL_VOID); // invalid flag
        UnsignedM cycs;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, cycs, UTL_VOID);  // no simulated value
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, UnsignedM(0));
        DIGITAL.ReadCounter(pins, DIGITAL_COUNTER_CA, counts, UnsignedM(0)); 
        DIGITAL.ReadCounter(pins, DIGITAL_COUNTER_CA, counts, UTL_VOID); // invalid counter type
 
#endif //TEST_NEGATIVE
        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag"   << endl;
        cout << "-----------------------------------------------" << endl;
        DIGITAL.SetTimeout(0.001);

        // check CPU flag
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, UTL_VOID); 
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, UTL_VOID);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, UTL_VOID);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, UTL_VOID);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        CHECK(status == false);

        // check F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        CHECK(status == false);

        // check F2 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        CHECK(status == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        CHECK(status == false);

        // check F3 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
        CHECK(flags == true);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        CHECK(status == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);

        // restore original values so test can be run repeatedly
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
     
        DIGITAL.SetTimeout(2);
        // check Read of per-site global FLAG_FAIL
        DIGITAL.ExecutePattern(StringS("Th3"));

#if TEST_FAIL_FLAG
        BoolM1D pinFailFlags;
        DIGITAL.ReadFlag(pins, DIGITAL_FLAG_FAIL, pinFailFlags, UTL_VOID);
        CHECK( pinFailFlags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, true);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(true, flags[*siteItr]);
        }

#endif //TEST_FAIL_FLAG

        // check read CYCLE_COUNTER with UTL_VOID
        UnsignedM cycles;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, UTL_VOID);  // no simulated value
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(0, cycles[*siteItr]);
        }
        // check Read of per-site CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, Th3CycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Th3CycleCount, cycles[*siteItr]);
        }

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, 2);//??
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycles[*siteItr]);
        }

        UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(1));
        DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
 
        if (IsOnTester()) {
            // Can not test per pin Fail Count in simulator
            // check Read of per-pin fail counts
            UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(1));
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, pinFailCounts[*siteItr][57]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][58]);
                CHECK_EQUAL(2, pinFailCounts[*siteItr][59]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][60]);
            }
        }

        DIGITAL.SetTimeout(5);

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th8"));
        TMResultM results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th8) with Loop on CPU flag"   << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th8"));
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "-----------------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("Th8"), false, TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th9) with Loop on F1/F2/F3 flags"   << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th9"));

        // wait for F1 to be set, then clear it and wait for F1 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
        if (IsOnTester()) CHECK(status == false);

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);

        // wait for F3 to be set, then clear it and wait for F3 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "---------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Repeat on CPU flag"   << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th10"));
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Repeat on CPU flag (Site1 only)"   << endl;
        cout << "----------------------------------------------------------------------" << endl;

        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);

        DIGITAL.StartPattern(StringS("Th10"));
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        //
        // now do the same thing again to make sure the sequencer was not left running due to site disabling
        //

        DIGITAL.StartPattern(StringS("Th10"));
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        RunTime.SetActiveSites(savedSites);
    }
    ev_RunTime.Zap();
    cout << "End of GX Flags tests" << endl;
}

#endif

#if TEST_DATALOG

TEST(GXDataLogTest)
{
    // can only be run on the tester because it depends on logging specific errors
    if (IsSim()) {
        cout << endl << endl
                << "Skipping GX Data Log tests" << endl;
        return;
    }
}


#endif

#if TEST_CONDLOOP

TEST(GXCondLoopTest)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Skipping GX Conditional Loop tests" << endl;
        return;
    }
}

#endif

#if TEST_KEEPALIVE

TEST(GXKeepAliveTest)
{
    cout << endl;
    cout << "----------------------------------------" << endl;
    cout << "Start of GX Keep Alive tests"        << endl;
    cout << "----------------------------------------" << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        cout << "-----------------------------------------" << endl;
        cout << "  Entry setup: Mask1, diag_levels1, DIGSetup1  " << endl;
        cout << "-----------------------------------------" << endl;
        BoolM flags;
        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(1);
        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th1"));
        TIME.Wait(1.0);
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.StartPattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with KeepAlive pattern PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.TestPattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.TestPattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1) with KeepAlive pattern PatKap"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ExecutePattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------"  << endl;
        cout << "  Performing StartPattern(Pat1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------"  << endl;

        DIGITAL.StartPattern(StringS("Pat1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        DIGITAL.SetActiveKeepAlivePattern(Pattern("Pat2"));

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.StartPattern(StringS("Pat1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.TestPattern(StringS("Pat1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.TestPattern(StringS("Pat1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "---------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKap"   << endl;
        cout << "---------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ExecutePattern(StringS("Th1"));
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    ev_RunTime.Zap();
    cout << endl << "End of GX Keep Alive tests." << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE

TEST(GXNonContiguousBurstWithKeepAliveTest)
{
    cout << endl << endl << "Start of GX Non Contiguous Burst tests" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(1);
        PinML logPins("PinsWithoutClks");
        const int32 Th16CycleCount = 24 /* Pat1: 8*3         */
        + 160008 /* Pat2: 8*20000 + 8 */
        + 24 /* Pat3a 8*3         */
        + 24 /* Pat3a:8*6 + 8*39  */
        + 48;/* Pat3: 8*6         */

        const int32 failCycle1 = 160056;
        const int32 failCycle2 = 160057;
        const int32 failCycle3 = 160474;
        const int32 failCycle4 = 160475;
        DigitalPackedFailsStruct cycleData;
        const int maxFails = 10;
        const bool enableDlog = true;

        TMResultM resultM;
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th16) Non-contiguous Burst with KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        DIGITAL.ExecutePattern(StringS("Th16"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << endl << "Skipping the rest of Non-Contiguous Burst with Datalog and Capture tests" << endl;
            return;
        }

        cout << "----------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "----------------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                DIGITAL_COLLECT_PATTERN, 100), enableDlog, TM_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 4);
        if (numPatInfoRecs != 4)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2."
                    << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th16");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 4);
            if (patternInfo.NumRecords[*siteItr] != 4) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 4." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 4) {
                CHECK(patternInfo.Count[*siteItr][0] == failCycle1);
                CHECK(patternInfo.Count[*siteItr][1] == failCycle2);
                CHECK(patternInfo.Count[*siteItr][2] == failCycle3);
                CHECK(patternInfo.Count[*siteItr][3] == failCycle4);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 33);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 34);
                CHECK(patternInfo.VecOffset[*siteItr][2] == 33);
                CHECK(patternInfo.VecOffset[*siteItr][3] == 34);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][2] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][3] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 73);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 74);
                CHECK(patternInfo.SourceLine[*siteItr][2] == 73);
                CHECK(patternInfo.SourceLine[*siteItr][3] == 74);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
            }
        }

        cout << "--------------------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PIN_FAILS and KAP" << endl;
        cout << "--------------------------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 4);
        if (numPatInfoRecs != 4)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4."
                    << endl;

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
            if (patternInfo.NumRecords[*siteItr] != 4) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 4." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 4) {
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][58] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][60] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][58] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][60] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][58] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][60] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][58] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][60] == true);

                CHECK(patternPinInfo.DatalogChar[*siteItr][0] == "...........................................................F..");
                CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "..........................................................FF..");
                CHECK(patternPinInfo.DatalogChar[*siteItr][2] == "...........................................................F..");
                CHECK(patternPinInfo.DatalogChar[*siteItr][3] == "..........................................................FF..");
            }
        }

        cout << "------------------------------------------------------------------"  << endl;
        cout << "  Performing CaptureFailCycles(Th16) Non-contiguous Burst with KAP"  << endl;
        cout << "------------------------------------------------------------------"  << endl;

        // check captureFail Cycles with pack-by-cycles format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(cycleData.CycleCount[*siteItr] == 4); // Pat3 executed twice and failed 2 cycles each time
            CHECK(cycleData.DataWordSize[*siteItr] ==2); // 62 pins / 32 + (remainder != 0)???
            CHECK(cycleData.FailCycles[*siteItr][0] == failCycle1);
            CHECK(cycleData.FailCycles[*siteItr][1] == failCycle2);
            CHECK(cycleData.FailCycles[*siteItr][2] == failCycle3);
            CHECK(cycleData.FailCycles[*siteItr][3] == failCycle4);
            CHECK(cycleData.Data[*siteItr][0] == 0x00000000); //60th pin failed
            CHECK(cycleData.Data[*siteItr][1] == 0x00000004); //
            CHECK(cycleData.Data[*siteItr][2] == 0x00000000); //59th, 60th both pins failed
            CHECK(cycleData.Data[*siteItr][3] == 0x0000000C); //
            CHECK(cycleData.Data[*siteItr][4] == 0x00000000); //60th pin failed
            CHECK(cycleData.Data[*siteItr][5] == 0x00000004); //
            CHECK(cycleData.Data[*siteItr][6] == 0x00000000); //59th, 60th both pins failed
            CHECK(cycleData.Data[*siteItr][7] == 0x0000000C); //
        }
        // check captureFailCycles with pack-by-pins format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_PINS, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(cycleData.CycleCount[*siteItr] == 4); // Pat3 executed twice and failed 2 cycles each time
            CHECK(cycleData.DataWordSize[*siteItr] ==1); //
            CHECK(cycleData.FailCycles[*siteItr][0] == failCycle1);
            CHECK(cycleData.FailCycles[*siteItr][1] == failCycle2);
            CHECK(cycleData.FailCycles[*siteItr][2] == failCycle3);
            CHECK(cycleData.FailCycles[*siteItr][3] == failCycle4);
            CHECK(cycleData.Data[*siteItr][0] == 0x00000000);// pin0
            CHECK(cycleData.Data[*siteItr][1] == 0x00000000);
            CHECK(cycleData.Data[*siteItr][58] == 0x00000000);
            CHECK(cycleData.Data[*siteItr][59] == 0x50000000);// pin58  failed 2nd & 4th logged cycle
            CHECK(cycleData.Data[*siteItr][60] == 0xF0000000);// pin59: failed first 4 logged cycles
        }
        ev_RunTime.Zap();

        cout << endl << "End of GX Non Contiguous Burst tests."
                << endl;
    }
}

#endif

#if TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST
TEST(GXStopIdleStopKAStopFailMicroInstTest)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl
                << "Skipping GX StopIdle StopKA StopFail Micro Inst tests"
                << endl;
        return;
    }

}
#endif

#if TEST_WALKING_FAIL

TEST(GXTestWalkingFail)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Skipping GX Walking Fail tests" << endl;
        return;
    }

}

#endif

#if TEST_DUT_SAFE_MODE
TEST(GX_DUT_Safe_Mode)
{
    if(!IsSim()) {
        return;
    }

    std::cout << std::endl << std::endl << "Start of DUT Safe Mode EUT tests" << std::endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << "-------------------------------" << endl;
    cout << "  Performing DUT Safe Mode Test" << endl;
    cout << "-------------------------------" << endl;

    utl_IPinML iPins = UTL_GetInternalPinML("AllPins");
    iPins.SetFilter(getHwAttr());
    const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());


    // check to make sure that DUT Safe Mode is disabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT);
            CHECK((data & LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN) == 0);
        }
    }

    UTL_ProcessEvent(UTL_END_TEST_EVENT); 

    // check to make sure that DUT Safe Mode is enabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT);
            CHECK((data & LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN) == LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN);
        }
    }

    UTL_ProcessEvent(UTL_START_TEST_EVENT); 

    // check to make sure that DUT Safe Mode is disabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT);
            CHECK((data & LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN) == 0);
        }
    }

    std::cout << "End of DUT Safe Mode EUT tests" << std::endl;
}
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#if TEST_GX_SiteBool_CLASS
TEST(GX_SiteBool)
{
    std::cout << std::endl << std::endl << "Start of TEST(GX_SiteBool)" << std::endl;

    bool debug_GX_SiteBool = false;
    GX_SiteBool sb;
    if (debug_GX_SiteBool) std::cout << "  sb: " << sb << std::endl;
    if (debug_GX_SiteBool) std::cout << "  ActiveSites: " << ActiveSites << std::endl;

    sb.SetHWMS(true);
    CHECK(sb.GetHWMS() == true);
    if (debug_GX_SiteBool) std::cout << "  >>> sb.SetHWMS(true)  <<< sb: " << sb << std::endl;

    sb.SetHWMS(false);
    CHECK(sb.GetHWMS() == false);
    if (debug_GX_SiteBool) std::cout << "  >>> sb.SetHWMS(false) <<< sb: " << sb << std::endl;

    sb.SetHWMS(true);
    CHECK(sb.GetHWMS() == true);
    if (debug_GX_SiteBool) std::cout << "  >>> sb.SetHWMS(true)  <<< sb: " << sb << std::endl;

    Sites savedSites = ActiveSites;
    Sites evenSites, oddSites;
    bool ping_pong = false;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (ping_pong) {
            ping_pong = false;
            evenSites += *siteItr;
        }
        else {
            ping_pong = true;
            oddSites += *siteItr;
        }
    }
    if (debug_GX_SiteBool) std::cout << "  evenSites: " << evenSites << std::endl;
    if (debug_GX_SiteBool) std::cout << "   oddSites: " << oddSites  << std::endl;
    CHECK(evenSites.GetNumSites() == 1);
    CHECK(evenSites.GetLargestSite() == SITE_2);
    CHECK(oddSites.GetNumSites() == 2);
    CHECK(oddSites.GetLargestSite() == SITE_3);

    struct Test_GX_SiteBool_struct {
        int num_sites;
        int largest_site;
        bool exp_AnyEqual_true;
        bool exp_AllEqual_true;
        bool exp_AnyEqual_false;
        bool exp_AllEqual_false;
    };

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test1" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_1[] = {
            { 1, SITE_1,  true,  true, false, false },
            { 1, SITE_2,  true,  true, false, false },
            { 1, SITE_3,  true,  true, false, false }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = false;
        if (debug_GX_SiteBool) std::cout << "  1. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr, ++test_data_index) {
            RunTime.SetActiveSites(*siteItr);
            sb = true;
            if (debug_GX_SiteBool) std::cout << "    1." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_1[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_1[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_1[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_1[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_1[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_1[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  1. sb ( after): " << sb << std::endl;
    }

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test2" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_2[] = {
            { 1, SITE_1, false, false,  true,  true },
            { 1, SITE_2, false, false,  true,  true },
            { 1, SITE_3, false, false,  true,  true }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = true;
        if (debug_GX_SiteBool) std::cout << "  2. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr, ++test_data_index) {
            RunTime.SetActiveSites(*siteItr);
            sb = false;
            if (debug_GX_SiteBool) std::cout << "    2." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_2[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_2[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_2[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_2[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_2[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_2[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  2. sb ( after): " << sb << std::endl;
    }

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test3" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_3[] = {
            { 1, SITE_1, false, false,  true,  true },
            { 1, SITE_2,  true,  true, false, false },
            { 1, SITE_3, false, false,  true,  true }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = true;
        RunTime.SetActiveSites(oddSites);
        sb = false;
        if (debug_GX_SiteBool) std::cout << "  3. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr, ++test_data_index) {
            RunTime.SetActiveSites(*siteItr);
            if (debug_GX_SiteBool) std::cout << "    3." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_3[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_3[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_3[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_3[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_3[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_3[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  3. sb ( after): " << sb << std::endl;
    }

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test4" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_4[] = {
            { 1, SITE_1,  true,  true, false, false },
            { 1, SITE_2, false, false,  true,  true },
            { 1, SITE_3,  true,  true, false, false }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = false;
        RunTime.SetActiveSites(oddSites);
        sb = true;
        if (debug_GX_SiteBool) std::cout << "  4. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr, ++test_data_index) {
            RunTime.SetActiveSites(*siteItr);
            if (debug_GX_SiteBool) std::cout << "    4." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_4[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_4[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_4[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_4[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_4[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_4[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  4. sb ( after): " << sb << std::endl;
    }

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test5" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_5[] = {
            { 1, SITE_1, false, false,  true,  true },
            { 1, SITE_2,  true,  true, false, false },
            { 2, SITE_2,  true, false,  true, false },
            { 1, SITE_3, false, false,  true,  true },
            { 2, SITE_3, false, false,  true,  true },
            { 2, SITE_3,  true, false,  true, false },
            { 3, SITE_3,  true, false,  true, false }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = true;
        RunTime.SetActiveSites(oddSites);
        sb = false;
        if (debug_GX_SiteBool) std::cout << "  5. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (int ii = 1; ii <= 7; ++ii, ++test_data_index) {
            Sites tempSites;
            if (ii & 0x1) { tempSites += SITE_1; }
            if (ii & 0x2) { tempSites += SITE_2; }
            if (ii & 0x4) { tempSites += SITE_3; }
            RunTime.SetActiveSites(tempSites);
            if (debug_GX_SiteBool) std::cout << "    5." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_5[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_5[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_5[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_5[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_5[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_5[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  5. sb ( after): " << sb << std::endl;
    }

    {
        std::cout << "  ------------------------------" << std::endl;
        std::cout << "  Performing GX_SiteBool - Test6" << std::endl;
        std::cout << "  ------------------------------" << std::endl;

        Test_GX_SiteBool_struct test_data_6[] = {
            { 1, SITE_1,  true,  true, false, false },
            { 1, SITE_2, false, false,  true,  true },
            { 2, SITE_2,  true, false,  true, false },
            { 1, SITE_3,  true,  true, false, false },
            { 2, SITE_3,  true,  true, false, false },
            { 2, SITE_3,  true, false,  true, false },
            { 3, SITE_3,  true, false,  true, false }
        };
        sb.SetHWMS(true);
        RunTime.SetActiveSites(savedSites);
        sb = false;
        RunTime.SetActiveSites(oddSites);
        sb = true;
        if (debug_GX_SiteBool) std::cout << "  6. sb (before): " << sb << std::endl;
        int test_data_index = 0;
        for (int ii = 1; ii <= 7; ++ii, ++test_data_index) {
            Sites tempSites;
            if (ii & 0x1) { tempSites += SITE_1; }
            if (ii & 0x2) { tempSites += SITE_2; }
            if (ii & 0x4) { tempSites += SITE_3; }
            RunTime.SetActiveSites(tempSites);
            if (debug_GX_SiteBool) std::cout << "    6." << test_data_index << " ActiveSites: " << ActiveSites << ", sb: " << sb << ", sb.AnyEqual(true) = " << sb.AnyEqual(true) << ", sb.AllEqual(true) = " << sb.AllEqual(true) << ", sb.AnyEqual(false) = " << sb.AnyEqual(false) << ", sb.AllEqual(false) = " << sb.AllEqual(false) << std::endl;
            CHECK(ActiveSites.GetNumSites() == test_data_6[test_data_index].num_sites);
            CHECK(ActiveSites.GetLargestSite() == test_data_6[test_data_index].largest_site);
            CHECK(sb.AnyEqual(true) == test_data_6[test_data_index].exp_AnyEqual_true);
            CHECK(sb.AllEqual(true) == test_data_6[test_data_index].exp_AllEqual_true);
            CHECK(sb.AnyEqual(false) == test_data_6[test_data_index].exp_AnyEqual_false);
            CHECK(sb.AllEqual(false) == test_data_6[test_data_index].exp_AllEqual_false);
        }
        if (debug_GX_SiteBool) std::cout << "  6. sb ( after): " << sb << std::endl;
    }
    std::cout << "End of TEST(GX_SiteBool)" << std::endl << std::endl;
}
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#if TEST_RESOURCE_REPORT

namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(GXTestResourceReport)
{
    cout << endl << endl << "Start of GX Resource Report Tests" << endl;
    {
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        CheckReport("DIGSetup1");
    }
    {
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "MSDSetup1");
        CHECK(setupObjects.Valid());
        CheckReport("MSDSetup1");
    }
}

#endif

#if TEST_JSRI_SITES_SPLIT

#include "BaseObjSupport.h"


TEST(GXJumpJSRISplitSiteTest)
{

    cout << "--------------------------------------------------------" << endl;
    cout << endl << endl << "Start of TEST(GXJumpJSRISplitSiteTest)" << endl;

    {

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

	// connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM resultM;


	UTL::SITE enabledSites[1] = { SITE_1 };
        utl_Sites::SetEnabledSites(enabledSites,1);

	Sites active_sites = SITE_1;
	RunTime.SetActiveSites(active_sites);

	StringM LabelSet("DIGPat400.JsrLabel2");
	DIGITAL.SetJSRIAddress("DIGPat400.JsrLabel2");     
	StringM LabelGet = DIGITAL.GetJSRIAddress();
	CHECK(LabelGet.Valid());
	CHECK_EQUAL(LabelSet, LabelGet);    

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "   using Set/GetJSRIAddress(): delay job till next run" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);

        DIGITAL.ExecutePattern("DIGPat400");
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    }
    {
	Sites active_sites = ActiveSites;
	UTL::SITE enabledSites[2] = { SITE_2, SITE_3};
	utl_Sites::SetEnabledSites(enabledSites,2);

	active_sites = SITE_2 + SITE_3;
	RunTime.SetActiveSites(active_sites);
	cout << "ActiveSites new2 = " << ActiveSites << endl;

        BoolM flags;
        BoolM status;
        TMResultM resultM;


	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	StringM LabelGet = DIGITAL.GetJSRIAddress();
	CHECK(LabelGet.Valid());

	const char* labelName = (const char*)LabelGet[SITE_2];
	CHECK(labelName != NULL);

	const char* labelName2 = (const char*)LabelGet[SITE_3];
	CHECK(labelName2 != NULL);



        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "   using Set/GetJSRIAddress(): delay job till next run" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);

        DIGITAL.ExecutePattern("DIGPat400");
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }

    cout << endl << "End of TEST(GXJumpJSRITest)" << endl;
}

#endif 




#if TEST_SET_JSRI

#include "BaseObjSupport.h"
#include "UTL_GenBurstExec.h"
#define RUN_BROKEN_TEST 0

TEST(GXJumpJSRIInternal)

{
        cout << endl << endl << "Start of GXJumpJSRIInternal Tests" << endl;
	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1_HWMS");
	CHECK(setupObjects.Valid());

	// connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM resultM;

	StringM LabelSet;
	StringM LabelSet2;
	StringM LabelSet3;

	// set one site active at a time and use the single string API

        Sites savedSites = ActiveSites;
	Sites active_sites = SITE_1;
	LabelSet = "JSRIPat_HWMS.Sub1";
	LabelSet2 = "JSRIPat_HWMS.Sub2";
	LabelSet3 = "JSRIPat_HWMS.Sub3";

	// get the labelIds for each label
	Expr* ees1 = BaseSymbol::ExprLookup("JSRIPat_HWMS.Sub1");
	CHECK(ees1 != NULL);
	const EV_Plid plids1  = ees1->GetPlid();
	CHECK(plids1.Valid());
	Expr* ees2 = BaseSymbol::ExprLookup("JSRIPat_HWMS.Sub2");
	const EV_Plid plids2  = ees2->GetPlid();
	CHECK(plids2.Valid());
	Expr* ees3 = BaseSymbol::ExprLookup("JSRIPat_HWMS.Sub3");
	const EV_Plid plids3  = ees3->GetPlid();
	CHECK(plids3.Valid());

	UTL::IntS jsrLabelidS1;
	UTL::IntS jsrLabelidS2;
	UTL::IntS jsrLabelidS3;

	// Verify the internal contents of the jsriManager labelIds.
	UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
	CHECK(bman != NULL);
        if (bman == NULL) return;


#if RUN_BROKEN_TEST


	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress(LabelSet);     

	active_sites = SITE_2;
	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress(LabelSet2);     

	active_sites = SITE_3;
	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress(LabelSet3);     

	// verify the contents of the labelids for each site
	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL((int)plids1, jsrLabelidS1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL((int)plids2, jsrLabelidS2);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL((int)plids3, jsrLabelidS3);
	
	// clear the jsri manager
	bman->SetActive();

	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL(jsrLabelidS1, -1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL(jsrLabelidS2, -1);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL(jsrLabelidS3, -1);
	
#endif

	// set multisite value to one value, all sites should be the same value
	RunTime.SetActiveSites(savedSites);
	LabelSet = "JSRIPat_HWMS.Sub1";
	DIGITAL.SetJSRIAddress(LabelSet);     

	active_sites = SITE_2;
	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress("JSRIPat_HWMS.Sub2");     

	RunTime.SetActiveSites(savedSites);

	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL((int)plids1, jsrLabelidS1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL((int)plids2, jsrLabelidS2);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL((int)plids1, jsrLabelidS3);

	// clear the jsri manager
	bman->SetActive();
	
	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL(jsrLabelidS1, -1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL(jsrLabelidS2, -1);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL(jsrLabelidS3, -1);

	// set multisite value to one value, all sites should be the same value
	RunTime.SetActiveSites(savedSites);
	LabelSet = "JSRIPat_HWMS.Sub3";
	DIGITAL.SetJSRIAddress(LabelSet);     

	active_sites = SITE_2;
	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress("JSRIPat_HWMS.Sub1");     

	active_sites = SITE_1;
	RunTime.SetActiveSites(active_sites);
	DIGITAL.SetJSRIAddress("JSRIPat_HWMS.Sub2");     

	RunTime.SetActiveSites(savedSites);

	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL((int)plids2, jsrLabelidS1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL((int)plids1, jsrLabelidS2);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL((int)plids3, jsrLabelidS3);





	// clear the jsri manager
	bman->SetActive();
	
	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL(jsrLabelidS1, -1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL(jsrLabelidS2, -1);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL(jsrLabelidS3, -1);


	// set multisite value to one value, all sites should be the same value
	RunTime.SetActiveSites(savedSites);
	LabelSet = "JSRIPat_HWMS.Sub1";
	DIGITAL.SetJSRIAddress(LabelSet);     
	
	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL((int)plids1, jsrLabelidS1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL((int)plids1, jsrLabelidS2);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL((int)plids1, jsrLabelidS3);

	// clear the jsri manager
	bman->SetActive();
	
	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL(jsrLabelidS1, -1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL(jsrLabelidS2, -1);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL(jsrLabelidS3, -1);


	LabelSet[SITE_1] = "JSRIPat_HWMS.Sub1";
	LabelSet[SITE_2] = "JSRIPat_HWMS.Sub2";
	LabelSet[SITE_3] = "JSRIPat_HWMS.Sub3";
	DIGITAL.SetJSRIAddress(LabelSet);     


	// verify the labelids for each of the sites.

	jsrLabelidS1 = bman->GetJSRILabelId(SITE_1);
	CHECK_EQUAL((int)plids1, jsrLabelidS1);

	jsrLabelidS2 = bman->GetJSRILabelId(SITE_2);
	CHECK_EQUAL((int)plids2, jsrLabelidS2);

	jsrLabelidS3 = bman->GetJSRILabelId(SITE_3);
	CHECK_EQUAL((int)plids3, jsrLabelidS3);


}

#endif 

#if TEST_INC_MAPPING

int NumPatsLoaded = 0;

void vldCallback( unsigned int * vldStream, unsigned int len )
{
    
    // only interested in OPCODE packets at this time
    if ( ( *vldStream & 0xf0000000 ) == 0x60000000 ) {
	NumPatsLoaded++;

	// get # of opcodes
	int numOpCodes = (*vldStream & 0x00003fff) + 1; // zero based

    }
}


// This test verifies that a pattern will be reloaded if the timeset mapping for the
// pattern was modified.
TEST(TestDirtyReload)

{
    NumPatsLoaded = 0;
    
    GX_PatternLV::testPortRegisterVldCallback( &vldCallback );
    cout << endl << endl << "Start of TestDirtyReload test" << endl;

    {
        // Execute the first pattern PatIncrAliasMap1 
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    EVO_TIPattern* tipat = (EVO_TIPattern*)TR_FindSymbol("PatIncrAliasMap1", EV_TI_PATTERN);
    CHECK(tipat != NULL);

    EV_Cpgid cpgid = tipat->GetCpgid();
    int namespaceId = (int)cpgid;
    UTLDigitalSlice slice(0, 1);

    GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
    GX::ResAllocator *pResAlloc = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceId) : NULL;
    GX::ResAllocatorSlice *pResAllocSlice = (pResAlloc != NULL) ? pResAlloc->GetSlice(slice) : NULL;
    CHECK(pResAllocSlice != NULL);

    // Verify the PatternDataTransationCount changed 
    int CurrentPatternLoadTransactionCount  =-1;
    int PatternLoadTransactionCount = pResAllocSlice->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    // Verifiy the patern was loaded
    CHECK_EQUAL(1, NumPatsLoaded);

    // Get the LTSA mapping used for the original load of the PatIncrAliasMap1 pattern object.
    std::map<int, std::vector<int>> LtsaMapIncrAliasMap1;
    int numPins  = pResAllocSlice->GetNumPins();
    for (int pgid = 0; pgid < numPins; pgid++) {
        if (pResAllocSlice->ValidPin(pgid)) {
            LtsaMapIncrAliasMap1[pgid] = pResAllocSlice->GetPatternData(pgid);
        }
    }


    {
        // Execute the PatIncrAliasMap2 pattern, this will cause the LTSA mapping to be updated.
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrAliasMapEdit2_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // Verify the PatternDataTransationCount changed 
    PatternLoadTransactionCount = pResAllocSlice->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    // Verifiy the patern was loaded
    CHECK_EQUAL(2, NumPatsLoaded);

    // Get the LTSA mapping used after  PatIncrAliasMap2 pattern object was executed.
    std::map<int, std::vector<int>> LtsaMapIncrAliasMap2;
    numPins  = pResAllocSlice->GetNumPins();
    for (int pgid = 0; pgid < numPins; pgid++) {
        if (pResAllocSlice->ValidPin(pgid)) {
            LtsaMapIncrAliasMap2[pgid] = pResAllocSlice->GetPatternData(pgid);
        }
    }



    {
        // re-execute PatIncrAliasMap1 pattern, this should cause it to be reloaded because the mapping was modified
        // when PatIncrAliasMap2 pattern was executed.
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // Verify the AliasMap timeset mapping did not change (the mapping was changed when IncrAliasMapEdit2_PatSetup
    // was executed, and the new mapping accounts for both IncrAliasMapEdit1_PatSetup and IncrAliasMapEdit2_PatSetup)
    PatternLoadTransactionCount = pResAllocSlice->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount == CurrentPatternLoadTransactionCount);

    // Verifiy the patern was loaded, because the timeset mapping was modified when the
    // IncrAliasMapEdit2_PatSetup was loaded (this modified the mapping, but only loaded
    // the PatIncrAliasMap2 pattern).  Executing the IncrAliasMapEdit1_PatSetup again now causes the PatIncrAliasMap1
    // pattern to be reloaded because of the change in the timeset mapping.
    CHECK_EQUAL(3, NumPatsLoaded);

    // check to see that the mapping is is the same as mapping used by PatIncrAliasMap2
    bool mappingModified = false;
    std::map<int, std::vector<int>>::iterator ltsaIter;
    for (ltsaIter = LtsaMapIncrAliasMap2.begin(); ltsaIter != LtsaMapIncrAliasMap2.end(); ltsaIter++) {
        int pgid = ltsaIter->first;
        std::vector<int> cellIdMap = ltsaIter->second;
        if (cellIdMap != pResAllocSlice->GetPatternData(pgid))
            mappingModified = true;
    }
    CHECK_EQUAL(false, mappingModified);

    // check to see that the new mapping is different than the original mapping used by PatIncrAliasMap1
    mappingModified = false;
    for (ltsaIter = LtsaMapIncrAliasMap1.begin(); ltsaIter != LtsaMapIncrAliasMap1.end(); ltsaIter++) {
        int pgid = ltsaIter->first;
        std::vector<int> cellIdMap = ltsaIter->second;
        if (cellIdMap != pResAllocSlice->GetPatternData(pgid))
            mappingModified = true;
    }
    CHECK_EQUAL(true, mappingModified);


    
    // Test RPTI lookup changes


    CurrentPatternLoadTransactionCount  =-1;
    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrRPTI1_PatSetup");
    CHECK(setupObjects.Valid());
    }

    EVO_TIPattern* tipat1 = (EVO_TIPattern*)TR_FindSymbol("PatIncrRepeatI1", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);

    EV_Cpgid cpgid1 = tipat1->GetCpgid();
    int namespaceId1 = (int)cpgid1;

    GX::ResAllocator *pResAllocRptI = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceId1) : NULL;
    GX::ResAllocatorSlice *pResAllocSliceRptI = (pResAlloc != NULL) ? pResAllocRptI->GetSlice(slice) : NULL;
    CHECK(pResAllocSliceRptI != NULL);

    // verify the pattern load transaction count changed when IncrRPTI1_PatSetup was executed
    PatternLoadTransactionCount = pResAllocSliceRptI->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);

    // Verify a pattern was loaded
    CHECK_EQUAL(4, NumPatsLoaded);

    // verify RPTI assignments
    int loadIndex =0;
    std::map<unsigned int, int>& globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();
    CHECK_EQUAL(3, globalRptIAddr.size());

    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex, 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex ,1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex ,2);


    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrRPTI2_PatSetup");
    CHECK(setupObjects.Valid());
    }

    // verify the pattern load transaction count changed when IncrRPTI2_PatSetup was executed
    PatternLoadTransactionCount = pResAllocSliceRptI->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();

     // verify the pattern was loaded.
    CHECK_EQUAL(5, NumPatsLoaded);

    // verify RPTI assignments
    CHECK_EQUAL(7, globalRptIAddr.size());
    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex , 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex , 1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex , 2);
    loadIndex = globalRptIAddr[1500000-2];
    CHECK_EQUAL(loadIndex , 3);
    loadIndex = globalRptIAddr[3300000-2];
    CHECK_EQUAL(loadIndex , 4);
    loadIndex = globalRptIAddr[3400000-2];
    CHECK_EQUAL(loadIndex , 5);
    loadIndex = globalRptIAddr[8300000-2];
    CHECK_EQUAL(loadIndex , 6);


    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrRPTI1_PatSetup");
    CHECK(setupObjects.Valid());
    }


    // verify the pattern load transaction count did not change, the RTPI mapping was not modified
    PatternLoadTransactionCount = pResAllocSliceRptI->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount == CurrentPatternLoadTransactionCount);

    globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();

    // verify no extra patterns loads occured when IncrRPTI1_PatSetup was run again (the orignal mapping
    // is unchanged for PatIncrRepeatI1
    CHECK_EQUAL(5, NumPatsLoaded);


    // verify RPTI assignments
    CHECK_EQUAL(7, globalRptIAddr.size());
    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex , 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex , 1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex , 2);
    loadIndex = globalRptIAddr[1500000-2];
    CHECK_EQUAL(loadIndex , 3);
    loadIndex = globalRptIAddr[3300000-2];
    CHECK_EQUAL(loadIndex , 4);
    loadIndex = globalRptIAddr[3400000-2];
    CHECK_EQUAL(loadIndex , 5);
    loadIndex = globalRptIAddr[8300000-2];
    CHECK_EQUAL(loadIndex , 6);

    // Test PeriodTS lookup changes

    CurrentPatternLoadTransactionCount  =-1;
    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPeriodTS1_PatSetup");
    CHECK(setupObjects.Valid());
    }


    // get the Gwids used by the PatIncrPeriodTS1 pattern.
    EVO_TIPattern* tipatTS1 = (EVO_TIPattern*)TR_FindSymbol("PatIncrPeriodTS1", EV_TI_PATTERN);
    CHECK(tipatTS1 != NULL);
    PatternLV* patlvTS1 = tipatTS1->GetGenericPatternLVI(0);
    std::set<unsigned int> patTS1gwids;
    patlvTS1->GetGWidsBySlice(slice, patTS1gwids);
    
    EV_Cpgid cpgidTS1 = tipatTS1->GetCpgid();
    int namespaceIdTS1 = (int)cpgidTS1;
    
    GX::ResAllocator *pResAllocPeriodTS = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceIdTS1) : NULL;
    GX::ResAllocatorSlice *pResAllocSlicePeriodTS = (pResAllocPeriodTS != NULL) ? pResAllocPeriodTS->GetSlice(slice) : NULL;
    CHECK(pResAllocSlicePeriodTS != NULL);

    // verify the pattern load transaction count changed when IncrPeriodTS1_PatSetup was executed.
    PatternLoadTransactionCount = pResAllocSlicePeriodTS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    // Verify the pattern was loaded.
    CHECK_EQUAL(6, NumPatsLoaded);


    // store the PeriodTS assignments used for  PatIncrPeriodTS1
    std::vector<int>& globalTsLookup =     (std::vector<int> &) pResAllocSlicePeriodTS->GetGlobalTimesets();  
    
    // get the PeriodTS assignments for the gwids used in the PatIncrPeriodTS1 pattern
    std::map<int, int> GwidToTS1;
    std::set<unsigned int>::iterator gwidIter;
    for (gwidIter = patTS1gwids.begin(); gwidIter != patTS1gwids.end(); gwidIter++) {
        unsigned int gwidID = *gwidIter;
        int gwidIndex = gwidID & EVP_ID_ValueMask;
        GwidToTS1[gwidIndex] = globalTsLookup[gwidIndex];
    }


    {
        // Execute PatIncrPeriodTS2, this should cause the PTSA mapping to change
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPeriodTS2_PatSetup");
    CHECK(setupObjects.Valid());
    }

    // verify the pattern was loaded when IncrPeriodTS2_PatSetup was executed.
    CHECK_EQUAL(7, NumPatsLoaded);
    globalTsLookup =     (std::vector<int> &) pResAllocSlicePeriodTS->GetGlobalTimesets();  

    // verify the pattern load transaction count change when IncrPeriodTS2_PatSetup was executed.
    PatternLoadTransactionCount = pResAllocSlicePeriodTS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;


    // get the Gwids used by the PatIncrPeriodTS2 pattern.
    EVO_TIPattern* tipatTS2 = (EVO_TIPattern*)TR_FindSymbol("PatIncrPeriodTS2", EV_TI_PATTERN);
    CHECK(tipatTS2 != NULL);
    PatternLV* patlvTS2 = tipatTS2->GetGenericPatternLVI(0);
    std::set<unsigned int> patTS2gwids;
    patlvTS2->GetGWidsBySlice(slice, patTS2gwids);


    // get the PeriodTS assignments for the gwids used in the PatIncrPeriodTS2 pattern
    std::map<int, int> GwidToTS2;
    for (gwidIter = patTS2gwids.begin(); gwidIter != patTS2gwids.end(); gwidIter++) {
        unsigned int gwidID = *gwidIter;
        int gwidIndex = gwidID & EVP_ID_ValueMask;
        GwidToTS2[gwidIndex] = globalTsLookup[gwidIndex];
    }



    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPeriodTS1_PatSetup");
    CHECK(setupObjects.Valid());
    }
    
    // verify the pattern was reloaded after IncrPeriodTS1_PatSetup was re-executed (the orignal mapping for 
    // PatIncrPeriodTS1 was modified by the IncrPeriodTS1_PatSetup thus the pattern does need to be reloaded.
    CHECK_EQUAL(8, NumPatsLoaded);

    // verify the pattern load transaction did not change
    PatternLoadTransactionCount = pResAllocSlicePeriodTS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount == CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    // verify to periodTS lookup did not change for PatIncrPeriodTS1 or PatIncrPeriodTS2
    globalTsLookup =     (std::vector<int> &) pResAllocSlicePeriodTS->GetGlobalTimesets();  

    bool mapping_changed = false;
    // verify mapping changed for the PatIncrPeriodTS1 pattern
    std::map<int, int>::iterator patTS1Iter;
    for (patTS1Iter = GwidToTS1.begin(); patTS1Iter != GwidToTS1.end() && mapping_changed == false; patTS1Iter++) {
        int gwidIndex = patTS1Iter->first;
        int origTs = patTS1Iter->second;
        if (origTs !=  globalTsLookup[gwidIndex])
            mapping_changed = true;
    }
    CHECK_EQUAL(true, mapping_changed);
    
    mapping_changed = false;
    // verify mapping did not change for the PatIncrPeriodTS2 pattern
    std::map<int, int>::iterator patTS2Iter;
    for (patTS2Iter = GwidToTS2.begin(); patTS2Iter != GwidToTS2.end() && mapping_changed == false; patTS2Iter++) {
        int gwidIndex = patTS2Iter->first;
        int origTs = patTS2Iter->second;
        if (origTs !=  globalTsLookup[gwidIndex])
            mapping_changed = true;
    }
    CHECK_EQUAL(false, mapping_changed);



    // Test PatSelect lookup changes

    CurrentPatternLoadTransactionCount  =-1;
    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPatSel1_PatSetup");
    CHECK(setupObjects.Valid());
    }
    
    // verify the pattern was loaded.
    CHECK_EQUAL(9, NumPatsLoaded);


    // get the Pselids used by the PatIncrPatSelTS1 pattern
    EVO_TIPattern* tipatPS1 = (EVO_TIPattern*)TR_FindSymbol("PatIncrPatSel1", EV_TI_PATTERN);
    CHECK(tipatPS1 != NULL);
    PatternLV* patlvPS1 = tipatPS1->GetGenericPatternLVI(0);
    std::set<unsigned int> patPS1pselids;
    patlvPS1->GetPatSelIdsBySlice(slice, patPS1pselids);
    
    EV_Cpgid cpgidPS1 = tipatPS1->GetCpgid();
    int namespaceIdPS1 = (int)cpgidPS1;
    
    // Get the ResAllocatorSlice for this nameid and slice
    GX::ResAllocator *pResAllocPatSelPS = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceIdPS1) : NULL;
    GX::ResAllocatorSlice *pResAllocSlicePatSelPS = (pResAllocPatSelPS != NULL) ? pResAllocPatSelPS->GetSlice(slice) : NULL;
    CHECK(pResAllocSlicePatSelPS != NULL);

    // verify the pattern load transaction count did change
    PatternLoadTransactionCount = pResAllocSlicePatSelPS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;


    // get the global PatSelect assignments 
    std::vector<int>& globalPatSelectLookup =     (std::vector<int> &) pResAllocSlicePatSelPS->GetPatSelectAddr();  

    // get the PatSelPS assignments for the pselids used in the PatIncrPatSelPS1 pattern
    std::map<int, int> PselidToPS1;
    std::set<unsigned int>::iterator pselidIter;
    for (pselidIter = patPS1pselids.begin(); pselidIter != patPS1pselids.end(); pselidIter++) {
        unsigned int pselidID = *pselidIter;
        int pselidIndex = pselidID & EVP_ID_ValueMask;
        PselidToPS1[pselidIndex] = globalPatSelectLookup[pselidIndex];
    }


    // Load the Second version of the pattern which contains differnt pattern select usage.
    {
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPatSel2_PatSetup");
    CHECK(setupObjects.Valid());
    }

    // verify the pattern was loaded.
    CHECK_EQUAL(10, NumPatsLoaded);
    globalPatSelectLookup =     (std::vector<int> &) pResAllocSlicePatSelPS->GetPatSelectAddr();  

    // verify the pattern load transaction count did change
    PatternLoadTransactionCount = pResAllocSlicePatSelPS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount != CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;


    // get the Pselids used by the PatIncrPatSelPS2 pattern.
    EVO_TIPattern* tipatPS2 = (EVO_TIPattern*)TR_FindSymbol("PatIncrPatSel2", EV_TI_PATTERN);
    CHECK(tipatPS2 != NULL);
    PatternLV* patlvPS2 = tipatPS2->GetGenericPatternLVI(0);
    std::set<unsigned int> patPS2pselids;
    patlvPS2->GetPatSelIdsBySlice(slice, patPS2pselids);


    // get the PatSelPS assignments for the pselids used in the PatIncrPatSelPS2 pattern
    std::map<int, int> PselidToPS2;
    for (pselidIter = patPS2pselids.begin(); pselidIter != patPS2pselids.end(); pselidIter++) {
        unsigned int pselidID = *pselidIter;
        int pselidIndex = pselidID & EVP_ID_ValueMask;
        PselidToPS2[pselidIndex] = globalPatSelectLookup[pselidIndex];
    }



    {
    // Change back to the original pattern, this does not change the pattern select mapping.
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "IncrPatSel1_PatSetup");
    CHECK(setupObjects.Valid());
    }
    // verify pattern did not reload
    CHECK_EQUAL(10, NumPatsLoaded);

    // verify the pattern load transaction count did not change
    PatternLoadTransactionCount = pResAllocSlicePatSelPS->GetPatternDataTransactionCount();
    CHECK(PatternLoadTransactionCount == CurrentPatternLoadTransactionCount);
    CurrentPatternLoadTransactionCount = PatternLoadTransactionCount;

    // verify to periodPS lookup did not change for PatIncrPatSelPS1 or PatIncrPatSelPS2
    globalPatSelectLookup =     (std::vector<int> &) pResAllocSlicePatSelPS->GetPatSelectAddr();  


    std::map<int, int>::iterator patPS1Iter;
    for (patPS1Iter = PselidToPS1.begin(); patPS1Iter != PselidToPS1.end(); patPS1Iter++) {
        int pselidIndex = patPS1Iter->first;
        int origTs = patPS1Iter->second;
        CHECK_EQUAL(origTs, globalPatSelectLookup[pselidIndex]);
    }
    
    std::map<int, int>::iterator patPS2Iter;
    for (patPS2Iter = PselidToPS2.begin(); patPS2Iter != PselidToPS2.end(); patPS2Iter++) {
        int pselidIndex = patPS2Iter->first;
        int origTs = patPS2Iter->second;
        CHECK_EQUAL(origTs, globalPatSelectLookup[pselidIndex]);
    }


}

#endif // TEST_INC_MAPPING




