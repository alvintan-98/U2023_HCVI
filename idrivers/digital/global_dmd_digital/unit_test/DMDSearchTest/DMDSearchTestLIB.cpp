////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      DMDSearchTestLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond DIGITAL Search operations.
//
// History:
//      5/24/2013 - Chi Jones - Modify for UDIG
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>

using namespace std;

const double invalidFloat = -1e6;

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

//static StringS ActiveBurst;

//TMResultM ExecBurst ()
//{
//    return DIGITAL.TestPattern (ActiveBurst);
//}


// ***************************************************************************** *************************

TEST(DMDSearchTest)
{
  std::cout << "Start of DMD Search HUT tests" << std::endl;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
  CHECK(setupObjects.Valid());
  {
    bool onTester = evc_RunTime::ConnectedToTester();

    DIGITAL.SetTimeout(2);
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    PinML pins("ChanA");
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

//    CallbackFunction CB(ExecBurst);
//    ActiveBurst = "Th1";
    TMResultM resultsM = DIGITAL.TestPattern(StringS("Th1"), false, TM_PASS);    
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }
//    if (RunTime.BreakpointActive("abc")) RunTime.Breakpoint("abc", StringS("abc(Th1)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing Basic TestPattern(Th2)" << endl;
    cout << "-------------------------------------" << endl;

    resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    DigitalSearchStatusM status =
        DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    double tolerance = 6e-9;
    double expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_0to10ns"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));

    tolerance = 0;
    expect = invalidFloat;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear) - finds only pass" << endl;
    cout << "------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_40to50ns"), StringS("Th1"), DIGITAL_SEARCH_LINEAR);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));

    tolerance = 0;
    expect = invalidFloat;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass)" << endl;
    cout << "----------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass) - finds only fail" << endl;
    cout << "----------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_0to10ns"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));

    tolerance = 0;
    expect = invalidFloat;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail)" << endl;
    cout << "----------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 60e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail) - finds only pass" << endl;
    cout << "----------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_40to50ns"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));

    tolerance = 0;
    expect = invalidFloat;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_LastHalfRange"), StringS("Th1"), DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 60e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FirstHalfRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    if (RunTime.BreakpointActive("AfterBinary_FailToPass")) RunTime.Breakpoint("AfterBinary_FailToPass", StringS("Search_FirstHalfRange(Th1)\n"));

    tolerance = 6e-9;
    expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_LastHalfRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    if (RunTime.BreakpointActive("AfterBinary_PassToFail")) RunTime.Breakpoint("AfterBinary_PassToFail", StringS("Search_LastHalfRange(Th1)\n"));

    tolerance = 6e-9;
    expect = 60e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }
    
    cout << "-------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FullRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    if (RunTime.BreakpointActive("AfterBinary_FailToPass")) RunTime.Breakpoint("AfterBinary_FailToPass", StringS("Search_FullRange(Th1)\n"));

    tolerance = 6e-9;
    expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary) - finds only fail" << endl;
    cout << "------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_0to10ns"), StringS("Th1"), DIGITAL_SEARCH_BINARY);
    CHECK(status == (onTester ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));

    tolerance = 0;
    expect = invalidFloat;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds FailToPass" << endl;
    cout << "-------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_FirstHalfRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 20e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear) - finds PassToFail" << endl;
    cout << "-------------------------------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(pins, Axis("Search_LastHalfRange"), StringS("Th1"), DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);

    tolerance = 6e-9;
    expect = 60e-9;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                toString((double) edgeLoc[SITE_1][pin]), toString((double) edgeLoc[SITE_2][pin]));
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) allPass[SITE_1]), toString((double) allPass[SITE_2]));
    }

    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At: SITE_1: %s, SITE_2: %s\n", toString(expect),
            toString((double) lastPass[SITE_1]), toString((double) lastPass[SITE_2]));
    }

    cout << "-------------------------------------" << endl;
    cout << "  Performing Basic TestPattern(Th2)" << endl;
                cout << "  SetupSearch()----------------------" << endl;
                cout << "  ExecuteSearchStep(..Th1..) with Th1. " << endl;
    cout << "-------------------------------------" << endl;
     {
        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        const FloatS minimum = 0;
        const FloatS maximum = 100e-9;
        DIGITAL.SetupSearch(pins, Parameter("W0_st5"), minimum, maximum);
    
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

        double tolerance = 6e-9;
        double expect = onTester ? 20e-9 : 0;
    
        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                    toString((double) values[SITE_1][pin]), toString((double) values[SITE_2][pin]));
            }
        }
                                DIGITAL.RestoreSearchParam();
    }
                cout << "------------------------------------------------------------------------------" << endl;
                cout << "  Performing SetupSearch(..Th1..) / ExecuteSearchStep(...Th2...) - finds FailToPass" << endl;
                cout << "------------------------------------------------------------------------------" << endl;
    {
                const FloatS minimum = 0;
        const FloatS maximum = 150e-9;
        DIGITAL.SetupSearch(pins, Parameter("W1_st5"), minimum, maximum, StringS("Th1"));
    
        int numSteps = 150;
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

        double tolerance = 6e-9;
        double expect = onTester ? 40e-9 : 0;
    
        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                    toString((double) values[SITE_1][pin]), toString((double) values[SITE_2][pin]));
            }
        }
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
        const FloatS maximum = 100e-9;
        DIGITAL.SetupSearch(pins, Parameter("W0_st5"), minimum, maximum, StringS("Th1"));
    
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

        double tolerance = 6e-9;
        double expect = onTester ? 20e-9 : 0;
    
        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Fail-to-Pass Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                    toString((double) values[SITE_1][pin]), toString((double) values[SITE_2][pin]));
            }
        }
                                DIGITAL.RestoreSearchParam();
    }

    cout << "------------------------------------------------------------------------------" << endl;
    cout << "  Performing SetupSearch(BurstName) / ExecuteSearchStep() - finds PassToFail" << endl;
    cout << "------------------------------------------------------------------------------" << endl;

    {
        const FloatS minimum = 50e-9;
        const FloatS maximum = 100e-9;
        DIGITAL.SetupSearch(pins, Parameter("W0_st5"), minimum, maximum, StringS("Th1"));
    
        int numSteps = 50;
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
                    if (failCounts[*siteItr][pin] == 0) {
                        values[*siteItr][pin] += stepSize;
                    }
                }
            }
        }

        double tolerance = 6e-9;
        double expect = onTester ? 60e-9 : 101e-9;
    
        CHECK_CLOSE(expect, values, tolerance);
        if (values.AnyLess(expect - tolerance) || values.AnyGreater(expect + tolerance)) {
            printf("Pass-to-Fail Transition Expected At: %s, Found At:\n", toString(expect));
            for (int pin = 0; pin < nPins; pin++) {
                printf("    Pin '%s', SITE_1: %s, SITE_2: %s\n", (const char *) (pins[pin].GetName()),
                    toString((double) values[SITE_1][pin]), toString((double) values[SITE_2][pin]));
            }
        }

        // check that a failing test passes after a RestoreSearchParam()
        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th1"), false, TM_FAIL);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.RestoreSearchParam();
        resultsM = DIGITAL.TestPattern(StringS("Th1"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
    }
  }
  std::cout << "End of DMD Search HUT tests" << std::endl;
}
