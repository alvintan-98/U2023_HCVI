////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPSearchTestLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond DIGITAL Search operations.
//
// History:
//      11/14/2013 - Ta-Wei Po 
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

//#include <DMD_DigCaptMemMgr.h>
#include <unit_test/LtxUtso.h>

using namespace std;

const double invalidFloat = -1e6;

static StringS burstName("");

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(burstName, true, TM_PASS); 
}

static void checkEdgeResults(const PinML& pins, double expect, double tolerance,
                             const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int nPins = pins.GetNumPins();

    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;
    FloatM low_limitM (expect - tolerance);
    FloatM high_limitM (expect + tolerance);
    FloatM1D low_limitM1D (nPins, (expect - tolerance));
    FloatM1D high_limitM1D (nPins, (expect + tolerance));
    TMResultM resultsM;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    StringS DlogMessage1 ("Search");
    resultsM = DLOG.Value (pins, edgeLoc, low_limitM1D, high_limitM1D, "S", DlogMessage1);
    CHECK (resultsM == TM_PASS);

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    StringS DlogMessage2 ("All Pass");
    resultsM = DLOG.Value (allPass, low_limitM, high_limitM, "S", DlogMessage2);
    CHECK (resultsM == TM_PASS);

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    StringS DlogMessage3 ("Last Pass");
    resultsM = DLOG.Value (lastPass, low_limitM, high_limitM, "S", DlogMessage3);
    CHECK (resultsM == TM_PASS);

    DLOG.Text(" "); // Forces a new datalog header
}

// ***************************************************************************** *************************
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ***************************************************************************** *************************

TEST(RunFocusCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Focus Calibration                         " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MPSearchTestHUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);
}

TEST(MPSearchTest)
{
  cout << "----------------------------------------------------" << endl;
  cout << "Start of MP Search HUT tests" << std::endl;
  cout << "----------------------------------------------------" << endl;

  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
  CHECK(setupObjects.Valid());
  {
    const double w0_per = FloatS("W0_per");
    const double stb_fail_2_pass = FloatS("t_expect");
    const double stb_pass_2_fail = FloatS("t_expect");
    const double stb_spread = FloatS("t_tolerance");

    const bool onTester = evc_RunTime::ConnectedToTester();

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    PinML pins("P1D0+P3D0+P6D0+P5D4");
    int nPins = pins.GetNumPins();

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;
    TMResultM resultsM;
    DigitalSearchStatusM status;

    double tolerance;
    double expect;

    // set/check a non-default invalid float value
    DIGITAL.SetInvalidFloatValue(invalidFloat);
    CHECK(DIGITAL.GetInvalidFloatValue() == invalidFloat);

    cout << "-------------------------------------" << endl;
    cout << "  Performing Basic TestPattern(Th1)" << endl;
    cout << "-------------------------------------" << endl;

    burstName = "Th1";
    resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
        resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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

    burstName = "Th2";
    resultsM = DIGITAL.TestPattern(StringS("Th2"), true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
        resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("TestPattern(Th2)\n"));

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_fail_2_pass;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds FailToPass\n"));

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    tolerance = 0;
    expect = invalidFloat;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_All_Fail"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds only fail\n"));

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only pass" << endl;
    cout << "------------------------------------------------------" << endl;

    tolerance = 0;
    expect = invalidFloat;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_All_Pass"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear) - finds only pass\n"));

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass)" << endl;
    cout << "----------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_fail_2_pass;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearFailToPass)\n"));

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass) - finds only fail" << endl;
    cout << "----------------------------------------------------------------" << endl;

    tolerance = 0;
    expect = invalidFloat;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_All_Fail"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearFailToPass) - finds only fail\n"));

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail)" << endl;
    cout << "----------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_pass_2_fail;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearPassToFail)\n"));

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail) - finds only pass" << endl;
    cout << "----------------------------------------------------------------" << endl;

    tolerance = 0;
    expect = invalidFloat;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_All_Pass"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearPassToFail) - finds only pass\n"));

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_fail_2_pass;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearLinear) - finds FailToPass\n"));

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_pass_2_fail;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearLinear) - finds PassToFail\n"));

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_fail_2_pass;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds FailToPass\n"));

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_pass_2_fail;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds PassToFail\n"));

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    tolerance = 0;
    expect = invalidFloat;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_All_Fail"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary) - finds only fail\n"));

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_fail_2_pass;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, expect, tolerance, m_details, testResults_);
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(BinaryLinear) - finds FailToPass\n"));

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    tolerance = stb_spread;
    expect = stb_pass_2_fail;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRangeReverse"), StringS("Th1"), DIGITAL_SEARCH_BINARY_LINEAR);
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
        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        const FloatS minimum = 0;
        const FloatS maximum = w0_per;
        DIGITAL.SetupSearch(pins, Parameter("tcmp1"), minimum, maximum);
    
        int numSteps = 100;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);
    
        FloatM1D values(nPins, (double) minimum);
    
        // do linear search for fail-to-pass transition
        for (int step = 0; step <= numSteps; step++) {
            failCounts = DIGITAL.ExecuteSearchStep(StringS("Th1"), values);
    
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
        StringS DlogMessage ("Setup/Execute Th1");
        FloatM1D low_limit (nPins, (expect - tolerance));
        FloatM1D high_limit (nPins, (expect + tolerance));
        resultsM = DLOG.Value (pins, values, low_limit, high_limit, "S", DlogMessage);
        CHECK (resultsM == TM_PASS);
        DIGITAL.RestoreSearchParam();
    }

    cout << "------------------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch(..Th1..) / ExecuteSearchStep(...Th2...) - finds FailToPass" << endl;
    cout << "------------------------------------------------------------------------------" << endl;

    {
        const FloatS minimum = 0;
        const FloatS maximum = w0_per;
        DIGITAL.SetupSearch(pins, Parameter("tcmp1"), minimum, maximum, StringS("Th1"));
    
        int numSteps = 100;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);
    
        FloatM1D values(nPins, (double) minimum);
    
        // do linear search for fail-to-pass transition
        for (int step = 0; step <= numSteps; step++) {
            failCounts = DIGITAL.ExecuteSearchStep(StringS("Th2"), values);
    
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
        StringS DlogMessage ("Setup Th1, Execute Th2");
        FloatM1D low_limit (nPins, (expect - tolerance));
        FloatM1D high_limit (nPins, (expect + tolerance));
        resultsM = DLOG.Value (pins, values, low_limit, high_limit, "S", DlogMessage);
        CHECK (resultsM == TM_PASS);
        DIGITAL.RestoreSearchParam();

        resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
              }
        }
    }

    cout << "------------------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch(BurstName) / ExecuteSearchStep() - finds FailToPass" << endl;
    cout << "------------------------------------------------------------------------------" << endl;

    {
        const FloatS minimum = 0;
        const FloatS maximum = w0_per;
        DIGITAL.SetupSearch(pins, Parameter("tcmp1"), minimum, maximum, StringS("Th1"));
    
        int numSteps = 100;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);
    
        FloatM1D values(nPins, (double) minimum);
    
        // do linear search for fail-to-pass transition
        for (int step = 0; step <= numSteps; step++) {
            failCounts = DIGITAL.ExecuteSearchStep(StringS("Th1"), values);
    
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
        StringS DlogMessage ("Setup Th1, Execute Th1");
        FloatM1D low_limit (nPins, (expect - tolerance));
        FloatM1D high_limit (nPins, (expect + tolerance));
        resultsM = DLOG.Value (pins, values, low_limit, high_limit, "S", DlogMessage);
        CHECK (resultsM == TM_PASS);
        DIGITAL.RestoreSearchParam();
    }
  }
  std::cout << "End of MP Search HUT tests" << std::endl;
}
