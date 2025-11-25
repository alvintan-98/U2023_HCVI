////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      XSTestSearchLib.cpp
//
// Description:
//      Hardware unit test for testing X-Series DIGITAL Search operations.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below Envision's header file
#include <dev/UTL_ModelSupport.h>

#include <unit_test/LtxUtso.h>

using namespace std;

const double invalidFloat = -1e6;

// ***************************************************************************** 

const char* toString(double value)
{ 
    // Yeah, this is a hack!  But for a test case, I wanted a cheap way to convert values in printf() to
    // engineering notation strings.  It supports up to 10 calls before reusing the internal buffers.
    static char buf[10][32];
    static int bufNum = 0;
    char* curBuf;

    curBuf = &buf[bufNum][0];
    bufNum = ++bufNum % 10;
    sprintf(curBuf, (value == invalidFloat) ? "INVALID_FLOAT" : "%fns", value * 1e9);
    return curBuf;
}

static void checkEdgeResults(const PinML& pins, double expect, double tolerance,
                             const FloatM1D& edgeOffsets, const FloatM& allPassOffsets, const FloatM& lastPassOffsets,
                             const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    const int nPins = pins.GetNumPins();
    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    if (expect != invalidFloat)
        edgeLoc -= edgeOffsets;
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s':", (const char *) (pins[pin].GetName()));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                printf(" SITE_%d: %s", (int) *siteItr, toString((double) edgeLoc[*siteItr][pin]));
            }
            printf("\n");
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    if (expect != invalidFloat)
        allPass -= allPassOffsets;
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At:", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            printf(" SITE_%d: %s", (int) *siteItr, toString((double) allPass[*siteItr]));
        }
        printf("\n");
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    if (expect != invalidFloat)
        lastPass -= lastPassOffsets;
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At:", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            printf(" SITE_%d: %s", (int) *siteItr, toString((double) lastPass[*siteItr]));
        }
        printf("\n");
    }
}

// ***************************************************************************** *************************

// works for either VLSI or MSDI mode
static void TestSearch(const StringS& burstName, bool isVLSI,
                       const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    bool onTester = evc_RunTime::ConnectedToTester();

    DIGITAL.SetTimeout(2);

    // TODO: remove the following when the level object is being properly setup
    DIGITAL.SetVil("AllPins", 0);
    DIGITAL.SetVih("AllPins", 3);
    DIGITAL.SetVol("AllPins", 1.2);
    DIGITAL.SetVoh("AllPins", 1.8);
    DIGITAL.SetIol("AllPins", 2e-3);
    DIGITAL.SetIoh("AllPins", -2e-3);
    DIGITAL.SetVref("AllPins", 1.5);

    PinML pins("ChanA");
    const int nPins = pins.GetNumPins();

    double tolerance = 4.5e-9;            // 1.5ns for cal quantization + 1.5ns for meas quantization + 1.5ns for some jitter. Not looking for accuracy in this hut test
    const double cycleLength = 100e-9;
    const double failToPassEdge = 20e-9;
    const double passToFailEdge = 60e-9;

    FloatM1D edgeOffsets(nPins, 0);
    FloatM   allPassOffsets(0);
    FloatM   lastPassOffsets(0);

    // set/check a non-default invalid float value
    DIGITAL.SetInvalidFloatValue(invalidFloat);
    CHECK(DIGITAL.GetInvalidFloatValue() == invalidFloat);

    cout << "-------------------------------------" << endl;
    cout << "  Performing Basic TestPattern()" << endl;
    cout << "-------------------------------------" << endl;

    TMResultM resultsM = DIGITAL.TestPattern(burstName, false, TM_PASS);
    resultsM = DIGITAL.TestPattern(burstName, false, TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst")) {
	StringS str = "After TestPattern for ";
	str += burstName;
	str += ", Result = ";
	str += resultsM.GetText();
        RunTime.Breakpoint("AfterBurst", str);
    }
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        cout << "****  Burst test failed.  Can't continue.  ****" << endl;
        return;
    }

    cout << "-------------------------------" << endl;
    cout << "  Performing Self-Calibration" << endl;
    cout << "-------------------------------" << endl;

    // This HUT uses the ability to wrap the pin driver back to the comparator so that it does not require a
    // load board to route one pin's driver to another's comparator.  Edge timing is calibrated to the load board
    // but the on-board loop-back path is shorter.  So measured edge times will be less than the programmed drive
    // values.  To adjust for that, make an initial edge measurement on all pins and use those values to determine
    // a calibration offset to be used on all following tests.

    StringS axisName = isVLSI ? "VLSI_Search_FullRange" : "MSDI_Search_FullRange";
    DigitalSearchStatusM status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    if (status != DIGITAL_SEARCH_SUCCESSFUL) {
        cout << "****  Self-Calibration failed.  Can't continue.  ****" << endl;
        return;
    }

    DIGITAL.ReadSearchResult(edgeOffsets, FloatM1D(nPins, passToFailEdge));
    edgeOffsets -= passToFailEdge;
    DIGITAL.ReadSearchAllPass(allPassOffsets, FloatM(passToFailEdge));
    allPassOffsets -= passToFailEdge;
    DIGITAL.ReadSearchLastPass(lastPassOffsets, FloatM(passToFailEdge));
    lastPassOffsets -= passToFailEdge;

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FullRange" : "MSDI_Search_FullRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, failToPassEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_0to10ns" : "MSDI_Search_0to10ns";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, invalidFloat, 0, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only pass" << endl;
    cout << "------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_40to50ns" : "MSDI_Search_40to50ns";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, invalidFloat, 0, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass)" << endl;
    cout << "----------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FullRange" : "MSDI_Search_FullRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, failToPassEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass) - finds only fail" << endl;
    cout << "----------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_0to10ns" : "MSDI_Search_0to10ns";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, invalidFloat, 0, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail)" << endl;
    cout << "----------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FullRange" : "MSDI_Search_FullRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, passToFailEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail) - finds only pass" << endl;
    cout << "----------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_40to50ns" : "MSDI_Search_40to50ns";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, invalidFloat, 0, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FullRange" : "MSDI_Search_FullRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, failToPassEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_LastHalfRange" : "MSDI_Search_LastHalfRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, passToFailEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FirstHalfRange" : "MSDI_Search_FirstHalfRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, failToPassEdge, tolerance + 1e-9, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_LastHalfRange" : "MSDI_Search_LastHalfRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, passToFailEdge, tolerance + 1e-9, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_0to10ns" : "MSDI_Search_0to10ns";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_BINARY);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    checkEdgeResults(pins, invalidFloat, 0, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_FirstHalfRange" : "MSDI_Search_FirstHalfRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, failToPassEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    axisName = isVLSI ? "VLSI_Search_LastHalfRange" : "MSDI_Search_LastHalfRange";
    status = DIGITAL.ExecuteSearch(pins, Axis(axisName), burstName, DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    checkEdgeResults(pins, passToFailEdge, tolerance, edgeOffsets, allPassOffsets, lastPassOffsets, m_details, testResults_);

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch() / ExecuteSearchStep() - finds FailToPass" << endl;
    cout << "---------------------------------------------------------------------" << endl;

    {
        // search the whole cycle width
        const FloatS minimum = 0;
        const FloatS maximum = cycleLength * 0.9;
        DIGITAL.SetupSearch(pins, Parameter(isVLSI ? "W0_st5" : "st5"), minimum, maximum);
    
        int numSteps = 90;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);

        double expect = onTester ? failToPassEdge : invalidFloat;
    
        FloatM1D values(nPins, (double) minimum);
    
        // do linear search for fail-to-pass transition
        BoolM1D edgeFound(nPins, false);
        BoolM1D failFound(nPins, false);
        for (int step = 0; step <= numSteps; step++) {

            // With each call to ExecuteSearchStep(), the supplied values are checked to determine that they are
            // within the range recorded by SetupSearch().
            failCounts = DIGITAL.ExecuteSearchStep(burstName, values);
    
            // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
            if (failCounts == UTL_VOID) {
                values = invalidFloat;
                break;
            }

            bool continueSearch = false;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pin = 0; pin < nPins; pin++) {
                    if (!edgeFound[*siteItr][pin]) {
                        if (failCounts[*siteItr][pin] > 0) {
                            // failing step
                            failFound[*siteItr][pin] = true;
                            values[*siteItr][pin] += stepSize;
                            continueSearch = true;
                        }
                        else {
                            // passing step: must have seen fail before a fail-to-pass edge can be seen
                            if (failFound[*siteItr][pin])
                                edgeFound[*siteItr][pin] = true;
                            else
                                continueSearch = true;
                        }
                        // if edge still not found on last step, set the value to invalidFloat (not found)
                        if (step == numSteps && !edgeFound[*siteItr][pin])
                            values[*siteItr][pin] = invalidFloat;
                    }
                }
            }

            if (!continueSearch)
                break;
        }

        if (expect != invalidFloat)
            values -= edgeOffsets;

        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s':", (const char *) (pins[pin].GetName()));
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    printf(" SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                }
                printf("\n");
            }
        }
        DIGITAL.RestoreSearchParam();
    }

    cout << "------------------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch(BurstName) / ExecuteSearchStep() - finds FailToPass" << endl;
    cout << "------------------------------------------------------------------------------" << endl;

    {
        // search the whole cycle width
        const FloatS minimum = 0;
        const FloatS maximum = cycleLength * 0.9;
        DIGITAL.SetupSearch(pins, Parameter(isVLSI ? "W0_st5" : "st5"), minimum, maximum, burstName);
    
        int numSteps = 90;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);

        double expect = onTester ? failToPassEdge : invalidFloat;
    
        FloatM1D values(nPins, (double) minimum);

        // do linear search for fail-to-pass transition
        BoolM1D edgeFound(nPins, false);
        BoolM1D failFound(nPins, false);
        for (int step = 0; step <= numSteps; step++) {

            // With each call to ExecuteSearchStep(), the supplied values are checked to determine that they are
            // within the range recorded by SetupSearch().
            failCounts = DIGITAL.ExecuteSearchStep(burstName, values);
    
            // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
            if (failCounts == UTL_VOID)
                break;
    
            bool continueSearch = false;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pin = 0; pin < nPins; pin++) {
                    if (!edgeFound[*siteItr][pin]) {
                        if (failCounts[*siteItr][pin] > 0) {
                            // failing step
                            failFound[*siteItr][pin] = true;
                            values[*siteItr][pin] += stepSize;
                            continueSearch = true;
                        }
                        else {
                            // passing step: must have seen fail before a fail-to-pass edge can be seen
                            if (failFound[*siteItr][pin])
                                edgeFound[*siteItr][pin] = true;
                            else
                                continueSearch = true;
                        }
                        // if edge still not found on last step, set the value to invalidFloat (not found)
                        if (step == numSteps && !edgeFound[*siteItr][pin])
                            values[*siteItr][pin] = invalidFloat;
                    }
                }
            }

            if (!continueSearch)
                break;
        }

        if (expect != invalidFloat)
            values -= edgeOffsets;
    
        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s':", (const char *) (pins[pin].GetName()));
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    printf(" SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                }
                printf("\n");
            }
        }
        DIGITAL.RestoreSearchParam();
    }

    cout << "------------------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch(BurstName) / ExecuteSearchStep() - finds PassToFail" << endl;
    cout << "------------------------------------------------------------------------------" << endl;

    {
        // search second half of the cycle width
        const FloatS minimum = cycleLength / 2;
        const FloatS maximum = cycleLength * 0.9;
        DIGITAL.SetupSearch(pins, Parameter(isVLSI ? "W0_st5" : "st5"), minimum, maximum, burstName);
    
        int numSteps = 40;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(nPins, 0);

        double expect = onTester ? passToFailEdge : invalidFloat;
    
        FloatM1D values(nPins, (double) minimum);
    
        // do linear search for pass-to-fail transition
        BoolM1D edgeFound(nPins, false);
        BoolM1D passFound(nPins, false);
        for (int step = 0; step <= numSteps; step++) {

            // With each call to ExecuteSearchStep(), the supplied values are checked to determine that they are
            // within the range recorded by SetupSearch().
            failCounts = DIGITAL.ExecuteSearchStep(burstName, values);
    
            // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
            if (failCounts == UTL_VOID)
                break;

            bool continueSearch = false;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pin = 0; pin < nPins; pin++) {
                    if (!edgeFound[*siteItr][pin]) {
                        if (failCounts[*siteItr][pin] == 0) {
                            // passing step
                            passFound[*siteItr][pin] = true;
                            values[*siteItr][pin] += stepSize;
                            continueSearch = true;
                        }
                        else {
                            // failing step: must have seen pass before a pass-to-fail edge can be seen
                            if (passFound[*siteItr][pin])
                                edgeFound[*siteItr][pin] = true;
                            else
                                continueSearch = true;
                        }
                        // if edge still not found on last step, set the value to invalidFloat (not found)
                        if (step == numSteps && !edgeFound[*siteItr][pin])
                            values[*siteItr][pin] = invalidFloat;
                    }
                }
            }

            if (!continueSearch)
                break;
        }

        if (expect != invalidFloat)
            values -= edgeOffsets;

        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Pass-to-Fail Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s':", (const char *) (pins[pin].GetName()));
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    printf(" SITE_%d: %s", (int) *siteItr, toString((double) values[*siteItr][pin]));
                }
                printf("\n");
            }
        }

        // check that a failing test passes after a RestoreSearchParam()
        TMResultM resultsM = DIGITAL.TestPattern(burstName, false, TM_FAIL);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.RestoreSearchParam();
        resultsM = DIGITAL.TestPattern(burstName, false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
    }
}

#if defined(Unison_VLSI) // restore once VLSI is again supported by Unison

TEST(TestSearch_VLSI)
{
  std::cout << "Start of VLSI Search HUT tests" << std::endl;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "PatSeq");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    const bool isVLSI = true;
    TestSearch(StringS("Th1"), isVLSI, m_details, testResults_);
  }

  std::cout << "End of VLSI Search HUT tests" << std::endl;
}

#endif // defined(Unison_VLSI) // restore once VLSI is again supported by Unison

TEST(TestSearch_MSDI)
{
  std::cout << "Start of MSDI Search HUT tests" << std::endl;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "PatSetup");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    const bool isVLSI = false;

    // run once without keep-alive pattern
    TestSearch(StringS("MSDIAllFormat"), isVLSI, m_details, testResults_);

    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKAPCountUp2"));

    // run again with keep-alive pattern
    TestSearch(StringS("MSDIAllFormat"), isVLSI, m_details, testResults_);

    DIGITAL.SetActiveKeepAlivePattern(Pattern());	// disable use of keep-alive pattern

    DIGITAL.AbortPattern();	// terminate last keep-alive burst so test can successfully run again
  }

  std::cout << "End of MSDI Search HUT tests" << std::endl;
}
