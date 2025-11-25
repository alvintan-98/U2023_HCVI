////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen
// Module:      GXSearchTestLib.cpp
//
// Description:
//      Hardware unit test for testing Stinger GX1 DIGITAL Search operations.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////

// ---------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below Envision's header file
#include <unit_test/LtxUtso.h>
using namespace std;

const double invalidFloat = -1e6;
static StringS ActiveBurst;

// *****************************************************************************

// Set the environment variable GXBurstTestHUT_DEBUG before executing the test. (e.g., $ setenv GXSearchTest_DEBUG 0x1; GXSearchTest.ut)
// BIT_0  = 0x00000001 - To enable ENABLE_SYSTEMCHECK_TEST
// BIT_1  = 0x00000002 - To enable ENABLE_GX_SEARCH_TEST

namespace {
    bool systemFail = false;
    unsigned int hut_debug_code = 0;
    const int ENABLE_SYSTEMCHECK_TEST = 0x00000001;
    const int ENABLE_GX_SEARCH_TEST   = 0x00000002;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "Fail_Connection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "Fail_Connection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "Fail_Connection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "Fail_Connection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "Fail_Connection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "Fail_Connection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}

//----------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------

bool IsOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
} // IsOnTester ()

//----------------------------------------------------------------------------

static TMResultM ExecBurst ()
{
    TMResultM result = DIGITAL.TestPattern (ActiveBurst);
    std::cout << "ExecBurst(ActiveBurst = " << ActiveBurst << ") - result = " << result << std::endl;
    return result;
}


// ***************************************************************************** 

const char* toString(double value)
{ 
    // Yeah, this is a hack!  But for a test case, I wanted a cheap way to convert values in printf() to
    // engineering notation strings.  It supports up to 10 calls before reusing the internal buffers.
    static char buf[10][32];
    static int bufNum = 0;
    char* curBuf;

    curBuf = &buf[bufNum][0];
    bufNum = (bufNum+1) % 10;
    sprintf(curBuf, (value == invalidFloat) ? "INVALID_FLOAT" : "%fns", value * 1e9);
    return curBuf;
}

static void checkEdgeResults(const PinML& pins, double expect, double tolerance,
                             const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int nPins = pins.GetNumPins();

    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s'", (const char *) (pins[pin].GetName()));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                printf("  SITE_%d: %s", (int) *siteItr, toString((double) edgeLoc[*siteItr][pin]));
            printf("\n");
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At:", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            printf("  SITE_%d: %s", (int) *siteItr, toString((double) allPass[*siteItr]));
        printf("\n");
    }
    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At:\n", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            printf("  SITE_%d: %s", (int) *siteItr, toString((double) lastPass[*siteItr]));
        printf("\n");
    }
}

// *******************************************************************************************************
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// *******************************************************************************************************

TEST(GXSearchTestInit)
{
    std::cout << std::endl << std::endl << "Start of TEST(GXSearchTestInit)" << std::endl;

    hut_debug_code = 0;
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL); // To have all sites start with default passing state
    const char *HUT_DEBUG_STRING = getenv("GXSearchTest_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXSearchTest_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_SYSTEMCHECK_TEST", ENABLE_SYSTEMCHECK_TEST },
            { "ENABLE_GX_SEARCH_TEST",   ENABLE_GX_SEARCH_TEST   }
        };

        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "GXSearchTest_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
    std::cout << "End of TEST(GXSearchTestInit)" << std::endl;
}

// *******************************************************************************************************

TEST(GXSystemCheckTest)
{
    systemFail = false;
    if ((!(hut_debug_code & ENABLE_SYSTEMCHECK_TEST)) || !IsOnTester())  {
        cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance ("EvenPins", "OddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance ("OddPins", "EvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

    cout << "End of TEST(GXSystemCheckTest)" << endl;
}

// *******************************************************************************************************

TEST(GXSearchTest)
{
    if (!(hut_debug_code & ENABLE_GX_SEARCH_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXSearchTest)" << endl;
        return;
    }
    std::cout << std::endl << std::endl << "Start of TEST(GXSearchTest)" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "diag_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        PinML testPins("TPins");
        PinML pins("PG1Odd");

        PatternSetup setup1 = RunTime.GetActivePatternSetup();
        setup1.SetActivePins(testPins);
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);

        double w0_per = FloatS("std_per0");
        double stb_fail_2_pass = FloatS("t_expect");
        double stb_pass_2_fail = FloatS("t_expect");
        double stb_spread = FloatS("t_tolerance");

        bool onTester = evc_RunTime::ConnectedToTester();

        DIGITAL.SetTimeout(2);
        int nPins = pins.GetNumPins();

        FloatM1D edgeLoc(nPins, 0);
        FloatM allPass;
        FloatM lastPass;

        // set/check a non-default invalid float value
        DIGITAL.SetInvalidFloatValue(invalidFloat);
        CHECK(DIGITAL.GetInvalidFloatValue() == invalidFloat);

        cout << "-------------------------------------" << endl;
        cout << "  Performing Basic TestPattern(Th1)" << endl;
        cout << "-------------------------------------" << endl;

        CallbackFunction CB(ExecBurst);
        ActiveBurst = "Th1";

        TMResultM resultsM = DIGITAL.TestPattern(ActiveBurst, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultsM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("TestPattern(Th1)\n"));

        cout << "-------------------------------------" << endl;
        cout << "  Performing Basic TestPattern(Th2)" << endl;
        cout << "-------------------------------------" << endl;

        ActiveBurst = "Th2";
        resultsM = DIGITAL.TestPattern(ActiveBurst, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultsM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("TestPattern(Th2)\n"));

        cout << "-------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Linear) - finds FailToPass" << endl;
        cout << "-------------------------------------" << endl;
        ActiveBurst = "Th1";

        double tolerance = stb_spread;
        double expect = stb_fail_2_pass;

        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds FailToPass\n"));
                                                                            
        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Linear) - finds only fail" << endl;
        cout << "------------------------------------------------------" << endl;

        tolerance = 0;
        expect = invalidFloat;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_5Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds only fail\n"));

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Linear) - finds only pass" << endl;
        cout << "------------------------------------------------------" << endl;

        tolerance = 0;
        expect = invalidFloat;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_90Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds only pass\n"));

        cout << "----------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearFailToPass)" << endl;
        cout << "----------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_fail_2_pass;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearFailToPass)\n"));

        cout << "----------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearFailToPass) - finds only fail" << endl;
        cout << "----------------------------------------------------------------" << endl;

        tolerance = 0;
        expect = invalidFloat;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_5Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearFailToPass) - finds only fail\n"));

        cout << "----------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearPassToFail)" << endl;
        cout << "----------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_pass_2_fail;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), ActiveBurst, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearPassToFail)\n"));

        cout << "----------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearPassToFail) - finds only pass" << endl;
        cout << "----------------------------------------------------------------" << endl;

        tolerance = 0;
        expect = invalidFloat;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_90Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearPassToFail) - finds only pass\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearLinear) - finds FailToPass" << endl;
        cout << "-------------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_fail_2_pass;
        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearLinear) - finds FailToPass\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(LinearLinear) - finds PassToFail" << endl;
        cout << "-------------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_pass_2_fail;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), ActiveBurst, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearLinear) - finds PassToFail\n"));

        cout << "-------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Binary) - finds FailToPass" << endl;
        cout << "-------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_fail_2_pass;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds FailToPass\n"));

        cout << "-------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Binary) - finds PassToFail" << endl;
        cout << "-------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_pass_2_fail;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds PassToFail\n"));

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Binary) - finds only fail" << endl;
        cout << "------------------------------------------------------" << endl;

        tolerance = 0;
        expect = invalidFloat;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_5Percent"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds only fail\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(BinaryLinear) - finds FailToPass" << endl;
        cout << "-------------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_fail_2_pass;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(BinaryLinear) - finds FailToPass\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(BinaryLinear) - finds PassToFail" << endl;
        cout << "-------------------------------------------------------------" << endl;

        tolerance = stb_spread;
        expect = stb_pass_2_fail;

        status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), ActiveBurst, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(BinaryLinear) - finds PassToFail\n"));

        cout << "-------------------------------------" << endl;
        cout << "  Performing Basic TestPattern(Th2)" << endl;
        cout << "  SetupSearch()----------------------" << endl;
        cout << "  ExecuteSearchStep(..Th1..) with Th1. " << endl;
        cout << "-------------------------------------" << endl;
        {
            ActiveBurst = "Th2";
            TMResultM resultsM = DIGITAL.TestPattern(ActiveBurst, false, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultsM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", StringS("TestPattern(Th2)\n"));
            const FloatS minimum = 0;
            const FloatS maximum = w0_per * 0.9;
            DIGITAL.SetupSearch(pins, Parameter("cpedge0"), minimum, maximum);
        
            int numSteps = 100;
            double stepSize = (maximum - minimum) / numSteps;
            UnsignedM1D failCounts(nPins, 0);
        
            FloatM1D values(nPins, (double) minimum);
        
            // do linear search for fail-to-pass transition
            ActiveBurst = "Th1";
            for (int step = 0; step <= numSteps; step++) {
                failCounts = DIGITAL.ExecuteSearchStep(ActiveBurst, values);
        
                // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
                if (failCounts[0] == UTL_VOID)
                    break;
        
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int pin = 0; pin < nPins; pin++) {
                        if (failCounts[*siteItr][pin] > 0) {
                            values[*siteItr][pin] += stepSize;
                        }
                    }
                }
            }

            double tolerance = stb_spread;
            double expect = onTester ? stb_fail_2_pass : 0;

            CHECK_CLOSE(expect, values, tolerance);
            if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
                printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
                for (int pin = 0; pin < nPins; pin++) {
                    printf("    Pin '%s'", (const char *) (pins[pin].GetName()));
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        printf("  SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                    printf("\n");
                }
            }
            DIGITAL.RestoreSearchParam();
        }

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing SetupSearch(..Th1..) / ExecuteSearchStep(...Th2...) - finds FailToPass" << endl;
        cout << "------------------------------------------------------------------------------" << endl;
        {
            const FloatS minimum = 0;
            const FloatS maximum = w0_per * 0.9;
            ActiveBurst = "Th1";
            DIGITAL.SetupSearch(pins, Parameter("cpedge0"), minimum, maximum, ActiveBurst);
        
            int numSteps = 150;
            double stepSize = (maximum - minimum) / numSteps;
            UnsignedM1D failCounts(nPins, 0);
        
            FloatM1D values(nPins, (double) minimum);
        
            // do linear search for fail-to-pass transition
            ActiveBurst = "Th2";
            for (int step = 0; step <= numSteps; step++) {
                failCounts = DIGITAL.ExecuteSearchStep(ActiveBurst, values);
        
                // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
                if (failCounts[0] == UTL_VOID)
                    break;
        
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int pin = 0; pin < nPins; pin++) {
                        if (failCounts[*siteItr][pin] > 0) {
                            values[*siteItr][pin] += stepSize;
                        }
                    }
                }
            }

            double tolerance = stb_spread;
            double expect = onTester ? stb_fail_2_pass : 0;
        
            CHECK_CLOSE(expect, values, tolerance);
            if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
                printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
                for (int pin = 0; pin < nPins; pin++) {
                    printf("    Pin '%s'", (const char *) (pins[pin].GetName()));
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        printf("  SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                    printf("\n");
                }
            }
            DIGITAL.RestoreSearchParam();
            ActiveBurst = "Th2";
            resultsM = DIGITAL.TestPattern(ActiveBurst, false, TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", StringS("TestPattern(Th2)\n"));
        }

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing SetupSearch(Th1) / ExecuteSearchStep() - finds FailToPass" << endl;
        cout << "------------------------------------------------------------------------------" << endl;
        {
            const FloatS minimum = 0;
            const FloatS maximum = w0_per * 0.9;
            ActiveBurst = "Th1";
            DIGITAL.SetupSearch(pins, Parameter("cpedge0"), minimum, maximum, ActiveBurst);
        
            int numSteps = 100;
            double stepSize = (maximum - minimum) / numSteps;
            UnsignedM1D failCounts(nPins, 0);
        
            FloatM1D values(nPins, (double) minimum);
        
            // do linear search for fail-to-pass transition
            for (int step = 0; step <= numSteps; step++) {
                failCounts = DIGITAL.ExecuteSearchStep(ActiveBurst, values);
        
                // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
                if (failCounts[0] == UTL_VOID)
                    break;

                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int pin = 0; pin < nPins; pin++) {
                        if (failCounts[*siteItr][pin] > 0) {
                            values[*siteItr][pin] += stepSize;
                        }
                    }
                }
            }

            double tolerance = stb_spread;
            double expect = onTester ? stb_fail_2_pass : 0;

            CHECK_CLOSE(expect, values, tolerance);
            if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
                printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
                for (int pin = 0; pin < nPins; pin++) {
                    printf("    Pin '%s'", (const char *) (pins[pin].GetName()));
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        printf("  SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                    printf("\n");
                }
            }
            DIGITAL.RestoreSearchParam();
        }
        ev_RunTime.Zap();
    }
    std::cout << "End of TEST(GXSearchTest)" << std::endl;
}

// *******************************************************************************************************
