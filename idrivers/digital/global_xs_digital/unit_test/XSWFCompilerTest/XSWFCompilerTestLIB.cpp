// ***************************************************************************** 
// File:     XSWFCompilerTestLIB.cpp
// Header:   
// Created:  7/16/2011 Henk Zantman
// ***************************************************************************** 

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "rtts_stubs.h"
#include "dev/UTLDigitalSupport.h"
#include "XS_WFCompiler.h"

#include "unit_test/LtxUtso.h"

using namespace std;
using namespace XS;
using namespace UTL;

// ***************************************************************************** 

inline bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

inline bool IsSim() {
    return !IsOnTester();
}

static std::string ExecString;

TMResultM ExecPat()
{
    if (ExecString.size() > 0)
        return DIGITAL.TestPattern(ExecString.c_str());
    return TM_FAIL;
}

static FloatM GetParamValue(const Parameter &param)
{
    if (param.Valid()) {
        Expression ee = param.GetExpression(PARAM_SELECTED);
        if (ee.Valid()) {
            return ee.GetFloatValue();
        }
    }
    return UTL_VOID;
}

static bool GetMinMax(const Parameter &param, double &min_spec, double &max_spec)
{
    if (param.Valid()) {
        Expression ee = param.GetExpression(PARAM_SELECTED);
        if (ee.Valid()) {
            FloatM val = ee.GetFloatValue();
            if (val != UTL_VOID) {
                min_spec = val[SITE_1] - 30e-9;
                max_spec = val[SITE_1] + 30e-9;
                return true;
            }
        }
    }
    min_spec = 0.0;
    max_spec = 1.0e-6;
    return false;
}

unsigned int getTotalCycleCountFunc(const PinML &pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int error_code;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tch = (*it1).GetInstance();
        int ret =tr_read_int(TPA_0, TSTCB, ~tch, &error_code); 
        if ((ret > 0) && (ret < TR_NO_INT))
            return ret;
    }
    return 0;
}

// ***************************************************************************** 

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

static bool DBDone = false;

TEST(Initialize)		// This test needs to be the second test
{
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if (bd.PartName == "TH_PECFX")
                    DB[6] = '1';
                else if (bd.PartName == "TH_PECFX2")
                    DB[7] = '2';
                else if (bd.PartName == "TH_PECHV")
                    DB[8] = 'V';
                else if (bd.PartName == "TH_PECHS")
                    DB[9] = 'S';
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)DB);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
            }
        }
    }
    CHECK(DBDone == true);
    PinML pins("PinFilter");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}

// ***************************************************************************** 
// evX1 Unidirectional Format Tests

TEST(FormatsUnX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtUnX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 Unidirectional tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupFmtUnX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Tests - Simple" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX1Simple"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Simple Test - TestPattern(\"FmtUnX1Simple\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Tests - Multiple Timesets" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX1Multi"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 30, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 96;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Multi Test - TestPattern(\"FmtUnX1Multi\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX1Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 40, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Fail Test - TestPattern(\"FmtUnX1Fail\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML bpins("HiPins*CHBPins");
        patSetup.SetActivePins(bpins);
        resultM = DIGITAL.TestPattern(StringS("FmtUnX1Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 50, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (bpins.Find(fPin) >= 0) ? 1 : 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional MaskFails Test - TestPattern(\"FmtUnX1Fail\")\n"));
        patSetup.SetActivePins(logPins);		// restore

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML searchPins("HiPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT1("HiPins - CHBPins");
        searchPinsT1 *= pins;
        utl_IPinML searchIPinsT1 = UTL_GetInternalPinML(searchPinsT1);
        searchIPinsT1.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT3("HiPins - CHDPins");
        searchPinsT3 *= pins;
        utl_IPinML searchIPinsT3 = UTL_GetInternalPinML(searchPinsT3);
        searchIPinsT3.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        ExecString = "FmtUnX1Multi";
        CallbackFunction CB(ExecPat);
        double min_spec, max_spec;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Drive Search Test - TestPattern(\"FmtUnX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;

            Search drT0DataSearch;
            drT0DataSearch.SetAxis("Axis010");
            GetMinMax("EdgeTime025", min_spec, max_spec);
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T0DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0DataSearch.Restore(false);

            Search drT0RetSearch;
            drT0RetSearch.SetAxis("Axis035");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0RetSearch.Execute(SEARCH_BINARY);
                value = drT0RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T0DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0RetSearch.Restore(false);

            Search drT1DataSearch;
            drT1DataSearch.SetAxis("Axis020");
            GetMinMax("EdgeTime050", min_spec, max_spec);
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T1DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1DataSearch.Restore(false);

            Search drT1RetSearch;
            drT1RetSearch.SetAxis("Axis070");
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1RetSearch.Execute(SEARCH_BINARY);
                value = drT1RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T1DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1RetSearch.Restore(false);

            Search drT3DataSearch;
            drT3DataSearch.SetAxis("Axis040");
            GetMinMax("EdgeTime100", min_spec, max_spec);
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3DataSearch.Execute(SEARCH_BINARY);
                value = drT3DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T3DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3DataSearch.Restore(false);

            Search drT3RetSearch;
            drT3RetSearch.SetAxis("Axis140");
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3RetSearch.Execute(SEARCH_BINARY);
                value = drT3RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX1 T3DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3RetSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Compare Search Test - TestPattern(\"FmtUnX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            GetMinMax("EdgeTime010", min_spec, max_spec);
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T0CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime035", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T0CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime020", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T1CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime070", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T1CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime040", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T3CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime140", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX1 T3CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Unidirectional Mode Tests - AdjustTiming and AdjustPeriod" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test PASS - TestPattern(\"FmtUnX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            PinML MSDCpins = "MSDPins*CHCPins";
            PinML MSDDpins = "MSDPins*CHDPins";
            PinML DIGCpins = "DIGPins*CHCPins";
            PinML DIGDpins = "DIGPins*CHDPins";
            FloatM ET005 = GetParamValue("EdgeTime005");
            FloatM ET010 = GetParamValue("EdgeTime010");
            FloatM ET020 = GetParamValue("EdgeTime020");
            FloatM ET025 = GetParamValue("EdgeTime025");
            FloatM ET030 = GetParamValue("EdgeTime030");
            FloatM ET050 = GetParamValue("EdgeTime050");
            FloatM ET060 = GetParamValue("EdgeTime060");
            FloatM PER1 = GetParamValue("Per1");
            FloatM PER2 = GetParamValue("Per2");
            DIGITAL.AdjustTiming(MSDCpins, "WFTFmtUn0.WTR2.Compare.Data", ET005);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test FAIL compare - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(MSDCpins, "WFTFmtUn0.WTR2.Compare.Data", ET025);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(MSDDpins, "WFTFmtUn0.WTR3.Drive.Data", ET030);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test FAIL drive - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(MSDDpins, "WFTFmtUn0.WTR3.Drive.Data", ET010);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(DIGCpins, "WFTFmtUn1.WTR5.Compare.Data", ET010);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test FAIL compare - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(DIGCpins, "WFTFmtUn1.WTR5.Compare.Data", ET050);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(DIGDpins, "WFTFmtUn1.WTR6.Drive.Data", ET060);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test FAIL drive - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(DIGDpins, "WFTFmtUn1.WTR6.Drive.Data", ET020);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustPeriod("WFTFmtUn1.T0", PER1);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Unidirectional Adjust Test FAIL period - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustPeriod("WFTFmtUn1.T0", PER2);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX2 Unidirectional Format Tests

TEST(FormatsUnX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtUnX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 Unidirectional tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtUnX2", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupFmtUnX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Tests - Simple" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX2Simple"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX2", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 12;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Simple Test - TestPattern(\"FmtUnX2Simple\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Tests - Multiple Timesets" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX2Multi"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX2", UTL_VOID, 30, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 48;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Multi Test - TestPattern(\"FmtUnX2Multi\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtUnX2Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX2", UTL_VOID, 40, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 12;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Fail Test - TestPattern(\"FmtUnX2Fail\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML bpins("HiPins*CHBPins");
        patSetup.SetActivePins(bpins);
        resultM = DIGITAL.TestPattern(StringS("FmtUnX2Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX2", UTL_VOID, 50, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 12;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (bpins.Find(fPin) >= 0) ? 1 : 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional MaskFails Test - TestPattern(\"FmtUnX2Fail\")\n"));
        patSetup.SetActivePins(logPins);		// restore

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML searchPins("HiPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT1("HiPins - CHBPins");
        searchPinsT1 *= pins;
        utl_IPinML searchIPinsT1 = UTL_GetInternalPinML(searchPinsT1);
        searchIPinsT1.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT3("HiPins - CHDPins");
        searchPinsT3 *= pins;
        utl_IPinML searchIPinsT3 = UTL_GetInternalPinML(searchPinsT3);
        searchIPinsT3.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        ExecString = "FmtUnX2Multi";
        CallbackFunction CB(ExecPat);
        double min_spec, max_spec;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Drive Search Test - TestPattern(\"FmtUnX2Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;

            Search drT0DataSearch;
            drT0DataSearch.SetAxis("Axis010");
            GetMinMax("EdgeTime025", min_spec, max_spec);
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T0DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0DataSearch.Restore(false);

            Search drT0RetSearch;
            drT0RetSearch.SetAxis("Axis035");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0RetSearch.Execute(SEARCH_BINARY);
                value = drT0RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T0DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0RetSearch.Restore(false);

            Search drT1DataSearch;
            drT1DataSearch.SetAxis("Axis020");
            GetMinMax("EdgeTime050", min_spec, max_spec);
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T1DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1DataSearch.Restore(false);

            Search drT1RetSearch;
            drT1RetSearch.SetAxis("Axis070");
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1RetSearch.Execute(SEARCH_BINARY);
                value = drT1RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T1DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1RetSearch.Restore(false);

            Search drT3DataSearch;
            drT3DataSearch.SetAxis("Axis040");
            GetMinMax("EdgeTime100", min_spec, max_spec);
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3DataSearch.Execute(SEARCH_BINARY);
                value = drT3DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T3DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3DataSearch.Restore(false);

            Search drT3RetSearch;
            drT3RetSearch.SetAxis("Axis140");
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3RetSearch.Execute(SEARCH_BINARY);
                value = drT3RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtUnX2 T3DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3RetSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Compare Search Test - TestPattern(\"FmtUnX2Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            GetMinMax("EdgeTime010", min_spec, max_spec);
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T0CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime035", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T0CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime020", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T1CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime070", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T1CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime040", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T3CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime140", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtUnX2 T3CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Unidirectional Mode Tests - AdjustTiming and AdjustPeriod" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test PASS - TestPattern(\"FmtUnX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            PinML MSDCpins = "MSDPins*CHCPins";
            PinML MSDDpins = "MSDPins*CHDPins";
            PinML DIGCpins = "DIGPins*CHCPins";
            PinML DIGDpins = "DIGPins*CHDPins";
            FloatM ET005 = GetParamValue("EdgeTime005");
            FloatM ET010 = GetParamValue("EdgeTime010");
            FloatM ET020 = GetParamValue("EdgeTime020");
            FloatM ET025 = GetParamValue("EdgeTime025");
            FloatM ET030 = GetParamValue("EdgeTime030");
            FloatM ET050 = GetParamValue("EdgeTime050");
            FloatM ET060 = GetParamValue("EdgeTime060");
            FloatM PER1 = GetParamValue("Per1");
            FloatM PER2 = GetParamValue("Per2");
            DIGITAL.AdjustTiming(MSDCpins, "WFTFmtUn0.WTR2.Compare.Data", ET005);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test FAIL compare - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(MSDCpins, "WFTFmtUn0.WTR2.Compare.Data", ET025);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(MSDDpins, "WFTFmtUn0.WTR3.Drive.Data", ET030);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test FAIL drive - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(MSDDpins, "WFTFmtUn0.WTR3.Drive.Data", ET010);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(DIGCpins, "WFTFmtUn1.WTR5.Compare.Data", ET010);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test FAIL compare - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(DIGCpins, "WFTFmtUn1.WTR5.Compare.Data", ET050);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustTiming(DIGDpins, "WFTFmtUn1.WTR6.Drive.Data", ET060);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test FAIL drive - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustTiming(DIGDpins, "WFTFmtUn1.WTR6.Drive.Data", ET020);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            DIGITAL.AdjustPeriod("WFTFmtUn1.T0", PER1);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX2 Unidirectional Adjust Test FAIL period - TestPattern(\"FmtUnX1Multi\")\n"));
            DIGITAL.AdjustPeriod("WFTFmtUn1.T0", PER2);
            resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
            CHECK(resultM == TM_PASS);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Bidirectional Format Tests

TEST(FormatsBiX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtBiX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler exX1 Bidirectional tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtBiX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtBiX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupFmtBiX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - Simple" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Simple"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 44;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Simple Test - TestPattern(\"FmtBiX1Simple\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - Multiple Timesets" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Multi"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 30, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 176;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Multi Test - TestPattern(\"FmtBiX1Multi\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 40, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 44;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Fail Test - TestPattern(\"FmtBiX1Fail\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML bpins("AllPins*CHBPins");
        patSetup.SetActivePins(bpins);
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 50, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 44;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (bpins.Find(fPin) >= 0) ? 1 : 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional MaskFails Test - TestPattern(\"FmtBiX1Fail\")\n"));
        patSetup.SetActivePins(logPins);		// restore

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - Test Dash" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash.Start"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 50, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 50;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Dash Test - TestPattern(\"FmtBiX1Dash.Start\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML searchPins("AllPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT1("AllPins - CHBPins");
        searchPinsT1 *= pins;
        utl_IPinML searchIPinsT1 = UTL_GetInternalPinML(searchPinsT1);
        searchIPinsT1.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT3("AllPins - CHDPins");
        searchPinsT3 *= pins;
        utl_IPinML searchIPinsT3 = UTL_GetInternalPinML(searchPinsT3);
        searchIPinsT3.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        ExecString = "FmtBiX1Multi";
        CallbackFunction CB(ExecPat);
        double min_spec, max_spec;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Drive Search Test - TestPattern(\"FmtBiX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;

            Search drT0DataSearch;
            drT0DataSearch.SetAxis("Axis010");
            GetMinMax("EdgeTime025", min_spec, max_spec);
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T0DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0DataSearch.Restore(false);

            Search drT0RetSearch;
            drT0RetSearch.SetAxis("Axis035");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0RetSearch.Execute(SEARCH_BINARY);
                value = drT0RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T0DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0RetSearch.Restore(false);

            Search drT1DataSearch;
            drT1DataSearch.SetAxis("Axis020");
            GetMinMax("EdgeTime050", min_spec, max_spec);
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T1DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1DataSearch.Restore(false);

            Search drT1RetSearch;
            drT1RetSearch.SetAxis("Axis070");
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1RetSearch.Execute(SEARCH_BINARY);
                value = drT1RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T1DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1RetSearch.Restore(false);

            Search drT3DataSearch;
            drT3DataSearch.SetAxis("Axis040");
            GetMinMax("EdgeTime100", min_spec, max_spec);
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3DataSearch.Execute(SEARCH_BINARY);
                value = drT3DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T3DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3DataSearch.Restore(false);

            Search drT3RetSearch;
            drT3RetSearch.SetAxis("Axis140");
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3RetSearch.Execute(SEARCH_BINARY);
                value = drT3RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX1 T3DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3RetSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Bidirectional Compare Search Test - TestPattern(\"FmtBiX1Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            GetMinMax("EdgeTime010", min_spec, max_spec);
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T0CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime035", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T0CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime020", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T1CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime070", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T1CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime040", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T3CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime140", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX1 T3CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Bidirectional Format MSD HWMode Tests

TEST(FormatsBiX1_MSD)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtBiX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 Bidirectional MSD Dash tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtBiX1_MSD", "DCMask", "ACMask", "FmtLevels", "MSD_PatternSetupX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MSD_PatternSetupX1");
        CHECK(patSetup.Valid());
        int expectedFails = 0, error_code;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Bidirectional MSD Tests - Test MSD Period and Marker Dash" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.Start"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 53, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
	    UnsignedM cycleCount;
	    UnsignedM patCycles = 86;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount, patCycles);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = 0;
                CHECK(nfails == expectedFails);
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX1 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX1Dash_MSD.Start\")\n"));
	
        // Test Dash Period T0 by adjusting srobes
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT0"), true, TM_PASS); // pass at period 100ns
        CHECK(resultM == TM_PASS);

        PinML MSDBpins = "MSDPins*CHBPins";
        FloatM ET075 = GetParamValue("EdgeTime075"); // 150ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi0_MSD.WTR1.Compare.Data", ET075); 
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT0"), true, TM_FAIL); // fail strobe at 150ns
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX1 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX1Dash_MSD.RunT0\")\n"));

        FloatM ET025 = GetParamValue("EdgeTime025"); // 50ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi0_MSD.WTR1.Compare.Data", ET025); // restore
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT0"), true, TM_PASS); // pass at period 100ns
        CHECK(resultM == TM_PASS);

        // Test Dash Period T1 by adjusting srobes
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT1"), true, TM_PASS); // pass at period 200ns
        CHECK(resultM == TM_PASS);

        FloatM ET175 = GetParamValue("EdgeTime175"); // 350ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi1_MSD.WTR1.Compare.Data", ET175); 
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT1"), true, TM_FAIL); // fail strobe at 350ns
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX1 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX1Dash_MSD.RunT1\")\n"));

        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi1_MSD.WTR1.Compare.Data", ET075); // restore
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.RunT1"), true, TM_PASS); // pass at period 200ns
        CHECK(resultM == TM_PASS);
        
	// Test failing pattern
        resultM = DIGITAL.TestPattern(StringS("FmtBiX1Dash_MSD.TestFail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX1", UTL_VOID, 54, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX1 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX1Dash_MSD.TestFail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX2 Bidirectional Format Tests

TEST(FormatsBiX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtBiX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 Bidirectional tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtBiX2", "DCMask", "ACMask", "FmtLevels", "SetupFmtBiX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupFmtBiX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - Simple" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Simple"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 22;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Simple Test - TestPattern(\"FmtBiX2Simple\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - Multiple Timesets" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Multi"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 30, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 88;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Multi Test - TestPattern(\"FmtBiX2Multi\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 40, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 22;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Fail Test - TestPattern(\"FmtBiX2Fail\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML bpins("AllPins*CHBPins");
        patSetup.SetActivePins(bpins);
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 50, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 22;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (bpins.Find(fPin) >= 0) ? 1 : 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional MaskFails Test - TestPattern(\"FmtBiX2Fail\")\n"));
        patSetup.SetActivePins(logPins);		// restore

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - Test Dash" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash.Start"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 50, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 26;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Dash Test - TestPattern(\"FmtBiX2Dash.Start\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML searchPins("AllPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT1("AllPins - CHBPins");
        searchPinsT1 *= pins;
        utl_IPinML searchIPinsT1 = UTL_GetInternalPinML(searchPinsT1);
        searchIPinsT1.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML searchPinsT3("AllPins - CHDPins");
        searchPinsT3 *= pins;
        utl_IPinML searchIPinsT3 = UTL_GetInternalPinML(searchPinsT3);
        searchIPinsT3.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        ExecString = "FmtBiX2Multi";
        CallbackFunction CB(ExecPat);
        double min_spec, max_spec;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Drive Search Test - TestPattern(\"FmtBiX2Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;

            Search drT0DataSearch;
            drT0DataSearch.SetAxis("Axis010");
            GetMinMax("EdgeTime025", min_spec, max_spec);
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T0DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0DataSearch.Restore(false);

            Search drT0RetSearch;
            drT0RetSearch.SetAxis("Axis035");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0RetSearch.Execute(SEARCH_BINARY);
                value = drT0RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T0DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT0RetSearch.Restore(false);

            Search drT1DataSearch;
            drT1DataSearch.SetAxis("Axis020");
            GetMinMax("EdgeTime050", min_spec, max_spec);
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T1DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1DataSearch.Restore(false);

            Search drT1RetSearch;
            drT1RetSearch.SetAxis("Axis070");
            for (it1 = searchIPinsT1.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1RetSearch.Execute(SEARCH_BINARY);
                value = drT1RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T1DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT1RetSearch.Restore(false);

            Search drT3DataSearch;
            drT3DataSearch.SetAxis("Axis040");
            GetMinMax("EdgeTime100", min_spec, max_spec);
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3DataSearch.Execute(SEARCH_BINARY);
                value = drT3DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T3DrData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3DataSearch.Restore(false);

            Search drT3RetSearch;
            drT3RetSearch.SetAxis("Axis140");
            for (it1 = searchIPinsT3.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT3RetSearch.Execute(SEARCH_BINARY);
                value = drT3RetSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    bool local_fail = false;
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        local_fail = true;
                    else {
                        CHECK((value[*s1] >= min_spec) && (value[*s1] <= max_spec));
                        if ((value[*s1] < min_spec) || (value[*s1] > max_spec))
                            local_fail = true;
                    }
                    if (ShowResults || local_fail)
                        fprintf(stdout, "FmtBiX2 T3DrRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9, min_spec * 1e9, max_spec * 1e9);
                    //if (local_fail)
                        //has_fail = true;
                }
            }
            drT3RetSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(ExecString.c_str(), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Bidirectional Compare Search Test - TestPattern(\"FmtBiX2Multi\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            GetMinMax("EdgeTime010", min_spec, max_spec);
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T0CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime035", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPins, "Axis025Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T0CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime020", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T1CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime070", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT1, "Axis050Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT1.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T1CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime040", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Data", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T3CpData: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            GetMinMax("EdgeTime140", min_spec, max_spec);
            stats = DIGITAL.ExecuteSearch(searchPinsT3, "Axis100Ret", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPinsT3.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                 else {
                    CHECK((value >= min_spec) && (value <= max_spec));
                    if ((value < min_spec) || (value > max_spec))
                        local_fail = true;
                }
                if (ShowResults || local_fail)
                    fprintf(stdout, "FmtBiX2 T3CpRet: Site %d, Pgid %3d, stat %d, value %fns (min %fns, max %fns)\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9, min_spec * 1e9, max_spec * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// evX2 Bidirectional Format Tests

TEST(FormatsBiX2_MSD)
{
    if (DBDone == false)
        return;
    OpVar var("EnaFmtBiX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 Bidirectional MSD Dash tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtBiX2_MSD", "DCMask", "ACMask", "FmtLevels", "MSD_PatternSetupX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MSD_PatternSetupX2");
        CHECK(patSetup.Valid());
        int expectedFails = 0, error_code;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Bidirectional Tests - Test MSD Period and Marker Dash" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.Start"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 55, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
	    UnsignedM cycleCount;
	    UnsignedM patCycles = 172;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount, patCycles);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = 0;
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX2 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX2Dash_MSD.Start\")\n"));

        // Test Dash Period T0 by adjusting srobes
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT0"), true, TM_PASS); // pass at period 100ns
        CHECK(resultM == TM_PASS);

        PinML MSDBpins = "MSDPins*CHBPins";
        FloatM ET075 = GetParamValue("EdgeTime075"); // 150ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi0_MSD.WTR1.Compare.Data", ET075); 
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT0"), true, TM_FAIL); // fail strobe at 150ns
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX2 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX2Dash_MSD.RunT0\")\n"));
        
        FloatM ET025 = GetParamValue("EdgeTime025"); // 50ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi0_MSD.WTR1.Compare.Data", ET025); // restore
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT0"), true, TM_PASS); // pass

        // Test Dash Period T1 by adjusting srobes
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT1"), true, TM_PASS); // pass at period 200ns
        CHECK(resultM == TM_PASS);

        FloatM ET175 = GetParamValue("EdgeTime175"); // 350ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi1_MSD.WTR1.Compare.Data", ET175); 
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT1"), true, TM_FAIL); // fail strobe at 350ns
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX2 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX2Dash_MSD.RunT1\")\n"));

        ET075 = GetParamValue("EdgeTime075"); // 150ns
        DIGITAL.AdjustTiming(MSDBpins, "WFTFmtBi1_MSD.WTR1.Compare.Data", ET075); 
        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.RunT1"), true, TM_PASS); // pass

        resultM = DIGITAL.TestPattern(StringS("FmtBiX2Dash_MSD.TestFail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBiX2", UTL_VOID, 56, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterMSDDash"))
            RunTime.Breakpoint("AfterMSDDash", StringS("evX2 Bidirectional MSD Dash Test - TestPattern(\"FmtBiX2Dash_MSD.TestFail\")\n"));

    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Clock Tests

TEST(ClocksX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaClkX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 Clock tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("ClkX1", "DCMask", "ACMask", "FmtLevels", "SetupClkX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupClkX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 Clock Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("ClkX1Pat"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailClkX1", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 58;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        ExecString = "ClkX1Pat";
        CallbackFunction CB(ExecPat);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 Clock Test - TestPattern(\"ClkX1Pat\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            PinML sSearchPins("SStbPins");
            sSearchPins *= pins;
            utl_IPinML sSearchIPins = UTL_GetInternalPinML(sSearchPins);
            sSearchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
            PinML aSearchPins("AStbPins");
            aSearchPins *= pins;
            utl_IPinML aSearchIPins = UTL_GetInternalPinML(aSearchPins);
            aSearchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX1 Clock Tests - Edge Search on T0 Sync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(sSearchPins, "Axis038Clk", ExecString.c_str(), DIGITAL_SEARCH_LINEAR);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = sSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX1 T0Sync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX1 Clock Tests - Edge Search on T0 ASync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(aSearchPins, "Axis025Clk", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = aSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX1 T0ASync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX1 Clock Tests - Edge Search on T1 Sync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(sSearchPins, "Axis017Clk", ExecString.c_str(), DIGITAL_SEARCH_LINEAR);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = sSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX1 T1Sync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX1 Clock Tests - Edge Search on T1 ASync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(aSearchPins, "Axis033Clk", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = aSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX1 T1ASync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
    }
}


// ***************************************************************************** 
// evX2 Clock Tests

TEST(ClocksX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaClkX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 Clock tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("ClkX2", "DCMask", "ACMask", "FmtLevels", "SetupClkX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupClkX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 Clock Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("ClkX2Pat"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailClkX2", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 29;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        ExecString = "ClkX2Pat";
        CallbackFunction CB(ExecPat);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 Clock Test - TestPattern(\"ClkX2Pat\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            PinML sSearchPins("SStbPins");
            sSearchPins *= pins;
            utl_IPinML sSearchIPins = UTL_GetInternalPinML(sSearchPins);
            sSearchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
            PinML aSearchPins("AStbPins");
            aSearchPins *= pins;
            utl_IPinML aSearchIPins = UTL_GetInternalPinML(aSearchPins);
            aSearchIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
            utl_IPinMLIter it1;
            FloatM1D edge_vals;

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX2 Clock Tests - Edge Search on T0 Sync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(sSearchPins, "Axis038Clk", ExecString.c_str(), DIGITAL_SEARCH_LINEAR);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = sSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX2 T0Sync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX2 Clock Tests - Edge Search on T0 ASync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(aSearchPins, "Axis025Clk", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = aSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX2 T0ASync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX2 Clock Tests - Edge Search on T1 Sync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(sSearchPins, "Axis017Clk", ExecString.c_str(), DIGITAL_SEARCH_LINEAR);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = sSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX2 T1Sync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing evX2 Clock Tests - Edge Search on T1 ASync" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
            stats = DIGITAL.ExecuteSearch(aSearchPins, "Axis033Clk", ExecString.c_str(), DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = aSearchIPins.Begin(); !it1.End(); ++it1) {
                bool local_fail = false;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    local_fail = true;
                if (ShowResults || local_fail)
                    fprintf(stdout, "ClkX2 T1ASync: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
                //if (local_fail)
                    //has_fail = true;
            }
        }
    }
}

// ***************************************************************************** 
// Static Tests

TEST(StaticTests)
{
    if (DBDone == false)
        return;
    OpVar var("EnaStatic");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler Static Mode Tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("Static1", "DCMask", "ACMask", "FmtLevels", "SetupStatic1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupStatic1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Static Mode Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Static1Pat"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailStatic", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }

        if (IsOnTester()) {
            patCycles = 19;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Static Test - TestPattern(\"Static1Pat\")\n"));
    }
}

// ***************************************************************************** 
// evX1 Differential Mode Tests

TEST(DiffInputX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 DiffInput tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffInputX1");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffInputX1", "DCMask", "ACMask", "FmtLevels", "SetupDiffInputX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffAPins*HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffInputX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffInput Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffInputX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffInput Test - TestPattern(\"DiffInputX1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffInput Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffInputX1_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 41;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffInput Fail Test - TestPattern(\"DiffInputX1-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(DiffOutputX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 DiffOutput tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffOutputX1");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffOutputX1", "DCMask", "ACMask", "FmtLevels", "SetupDiffOutputX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffBPins*HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffOutputX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 23;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - Change Levels to 0V to 2V" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-ChangeLevel\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - ForcedFail-1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffBPins-HiPins)*OddPins)", 5);
        DIGITAL.SetVil("((DiffBPins-HiPins)*OddPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-ForcedFail-1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("((DiffBPins-HiPins)*OddPins)", 0);
        DIGITAL.SetVih("((DiffBPins-HiPins)*OddPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - ForcedFail-2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffBPins-HiPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffBPins-HiPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-ForcedFail-2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil("((DiffBPins-HiPins)*EvenPins)", 0);
        DIGITAL.SetVih ("((DiffBPins-HiPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - Restore Levels to 0V to 3V" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Test - TestPattern(\"DiffOutputX1-RestoreLevel\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffOutput Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX1_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 44;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffOutput Fail Test - TestPattern(\"DiffOutputX1-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(DiffBidirectX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 DiffBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffBidirectX1");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffBidirectX1", "DCMask", "ACMask", "FmtLevels", "SetupDiffBidirectX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffCPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffBidirectX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 54;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - Change Levels to OV to 2V - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-ChangeLevels\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - ForcedFail-1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffCPins*LoPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffCPins*LoPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-ForcedFail-1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil("((DiffCPins*LoPins)*EvenPins)", 0);
        DIGITAL.SetVih ("((DiffCPins*LoPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - ForcedFail-2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffCPins*HiPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffCPins*HiPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-ForcedFail-2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil("((DiffCPins*HiPins)*EvenPins)", 0);
        DIGITAL.SetVih ("((DiffCPins*HiPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - Restore Levels to OV to 3V - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Test - TestPattern(\"DiffBidirectX1-RestoreLevels\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX1_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX1", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 98;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffBidirect Fail Test - TestPattern(\"DiffBidirectX1-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX2 Differential Mode Tests

TEST(DiffInputX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 DiffInput tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffInputX2");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffInputX2", "DCMask", "ACMask", "FmtLevels", "SetupDiffInputX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffAPins*HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffInputX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffInput Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffInputX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 12;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffInput Test - TestPattern(\"DiffInputX2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffInput Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffInputX2_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 29;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffInput Fail Test - TestPattern(\"DiffInputX2-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(DiffOutputX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 DiffOutput tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffOutputX2");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffOutputX2", "DCMask", "ACMask", "FmtLevels", "SetupDiffOutputX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffBPins*HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffOutputX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 12;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - Change Levels to 0V to 2V" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-ChangeLevel\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - ForcedFail-1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffBPins-HiPins)*OddPins)", 5);
        DIGITAL.SetVil("((DiffBPins-HiPins)*OddPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-ForcedFail-1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("((DiffBPins-HiPins)*OddPins)", 0);
        DIGITAL.SetVih("((DiffBPins-HiPins)*OddPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - ForcedFail-2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffBPins-HiPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffBPins-HiPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-ForcedFail-2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil("((DiffBPins-HiPins)*EvenPins)", 0);
        DIGITAL.SetVih ("((DiffBPins-HiPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - Restore Levels to 0V to 3V" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Test - TestPattern(\"DiffOutputX2-RestoreLevel\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffOutput Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffOutputX2_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 33;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffOutput Fail Test - TestPattern(\"DiffOutputX2-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(DiffBidirectX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 DiffBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffBidirectX2");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffBidirectX2", "DCMask", "ACMask", "FmtLevels", "SetupDiffBidirectX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("DiffCPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffBidirectX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 26;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - Change Levels to OV to 2V - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-ChangeLevels\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - ForcedFail-1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffCPins*LoPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffCPins*LoPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-ForcedFail-1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("((DiffCPins*LoPins)*EvenPins)", 0);
        DIGITAL.SetVih("((DiffCPins*LoPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - ForcedFail-2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("((DiffCPins*HiPins)*EvenPins)", 5);
        DIGITAL.SetVil("((DiffCPins*HiPins)*EvenPins)", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-ForcedFail-2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - Restore - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil("((DiffCPins*HiPins)*EvenPins)", 0);
        DIGITAL.SetVih ("((DiffCPins*HiPins)*EvenPins)", 2);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-RestorePass\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - Restore Levels to OV to 3V - Pass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVil ("AllPins", 0);
        DIGITAL.SetVih("AllPins", 3);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Test - TestPattern(\"DiffBidirectX2-RestoreLevels\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffBidirectX2_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffX2", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }

        if (IsOnTester()) {
            patCycles = 63;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffBidirect Fail Test - TestPattern(\"DiffBidirectX2-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Mux Mode Tests
//  commented out because burst resturns TM_FAIL

TEST(MuxBidirectX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaMuxX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 MuxBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupMuxBidirectX1");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Mux pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("MuxBidirectX1", "DCMask", "ACMask", "FmtLevels", "SetupMuxBidirectX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("(FX2Pins16+FX2Pins32+FXHSPins)*EvenPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupMuxBidirectX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 MuxBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_MuxBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMuxX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 48;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 MuxBidirect Test - TestPattern(\"MuxBidirectX1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 MuxBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_MuxBidirectX1_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMuxX1", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 86;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 MuxBidirect Fail Test - TestPattern(\"MuxBidirectX1-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX2 Mux Mode Tests

TEST(MuxBidirectX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaMuxX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 MuxBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupMuxBidirectX2");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("MuxBidirectX2", "DCMask", "ACMask", "FmtLevels", "SetupMuxBidirectX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("FX2Pins16+FX2Pins32+FXHSPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupMuxBidirectX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 MuxBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_MuxBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMuxX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 MuxBidirect Test - TestPattern(\"MuxBidirectX2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 MuxBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_MuxBidirectX2_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMuxX2", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 92;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 MuxBidirect Fail Test - TestPattern(\"MuxBidirectX2-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Differential & Mux Mode Tests

TEST(DiffMuxBidirectX1)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffMuxX1");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX1 DiffMuxBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffMuxBidirectX1");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffMuxBidirectX1", "DCMask", "ACMask", "FmtLevels", "SetupDiffMuxBidirectX1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("FX2Pins16+FX2Pins32+FXHSPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffMuxBidirectX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffMuxBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX1", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 48;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffMuxBidirect Test - TestPattern(\"DiffMuxBidirectX1\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffMuxBidirect Tests - ForcedFail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("DiffCPins*LoPins", 6.0);
        DIGITAL.SetVil("DiffCPins*LoPins", 3.0);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX1"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX1", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffMuxBidirect Test - TestPattern(\"DiffMuxBidirectX1-ForcedFail\")\n"));

        DIGITAL.SetVil ("DiffCPins*LoPins", 0.0);
        DIGITAL.SetVih("DiffCPins*LoPins", 3.0);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX1 DiffMuxBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX1_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX1", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 86;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX1 DiffMuxBidirect Fail Test - TestPattern(\"DiffMuxBidirectX1-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX2 Differential & Mux Mode Tests

TEST(DiffMuxBidirectX2)
{
    if (DBDone == false)
        return;
    OpVar var("EnaDiffMuxX2");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS WFCompiler evX2 DiffMuxBidirect tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PatternSetup patSetup("SetupDiffMuxBidirectX2");
    CHECK(patSetup.Valid());
    PinML pattern_pins = patSetup.GetPatternPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pattern_pins);
    ipins.DisableInvalidPins();
    int numPins = 0;
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End(); ++pIter) {
        numPins++;
    }
    if (numPins <=0) {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  No Diff pins available, exit" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        return;
    }

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("DiffMuxBidirectX2", "DCMask", "ACMask", "FmtLevels", "SetupDiffMuxBidirectX2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("FX2Pins16+FX2Pins32+FXHSPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupDiffMuxBidirectX2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffMuxBidirect Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX2"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX2", UTL_VOID, 20, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffMuxBidirect Test - TestPattern(\"DiffMuxBidirectX2\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffMuxBidirect Tests - ForcedFail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetVih ("DiffCPins*LoPins", 6.0);
        DIGITAL.SetVil("DiffCPins*LoPins", 3.0);

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX2"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX2", UTL_VOID, 20, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffMuxBidirect Test - TestPattern(\"DiffMuxBidirectX2-ForcedFail\")\n"));

        DIGITAL.SetVil ("DiffCPins*LoPins", 0.0);
        DIGITAL.SetVih("DiffCPins*LoPins", 3.0);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing evX2 DiffMuxBidirect Tests - Fail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Burst_DiffMuxBidirectX2_Fail"), true, TM_FAIL);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailDiffMuxX2", UTL_VOID, 40, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
        }
        if (IsOnTester()) {
            patCycles = 92;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 1;                  // failing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("evX2 DiffMuxBidirect Fail Test - TestPattern(\"DiffMuxBidirectX2-Fail\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}



