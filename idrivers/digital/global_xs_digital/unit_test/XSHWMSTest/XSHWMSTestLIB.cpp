// ***************************************************************************** 
// File:     XSHWMStestLIB.cpp
// ***************************************************************************** 

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "rtts_stubs.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLDriverManager.h"

#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "XS_WFCompiler.h"
#include "TIPattern.hxx"

#include "unit_test/LtxUtso.h"

using namespace std;
using namespace XS;
using namespace UTL;

// ***************************************************************************** 

#define xCHECK(f1) if (!(f1)) has_fail = true

inline bool IsOnTester() {
    static bool onTester = (evc_RunTime::ConnectedToTester() || (!!::getenv("ConnectToTesterInSim")));
    return onTester;
}

static std::string ExecString;

TMResultM ExecPat()
{
    if (ExecString.size() > 0)
        return DIGITAL.TestPattern(ExecString.c_str());
    return TM_FAIL;
}

unsigned int getTotalCycleCountFunc(const PinML &pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int error_code;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tch = (*it1).GetInstance();
        int ret = tr_read_int(TPA_0, TSTCB, ~tch, &error_code); 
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

static int NumDigTypes = 0;
static bool DBDone = false;
static bool BasicFuncGood = false;

TEST(Initialize)        // This test needs to be the second test
{
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site2_____";
        int nFX1 = 0, nFX2 = 0, nFXHV = 0, nFXHS = 0;
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if (bd.PartName == "TH_PECFX") {
                    if (nFX1 > 0)
                        DB[6] = '1';
                    nFX1++;
                }
                else if (bd.PartName == "TH_PECFX2") {
                    if (nFX2 > 0)
                        DB[7] = '2';
                    nFX2++;
                }
                else if (bd.PartName == "TH_PECHV") {
                    if (nFXHV > 0)
                        DB[8] = 'V';
                    nFXHV++;
                }
                else if (bd.PartName == "TH_PECHS") {
                    if (nFXHS > 0)
                        DB[9] = 'S';
                    nFXHS++;
                }
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)DB);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
                NumDigTypes = 0;
                if (nFX1 > 1)
                    NumDigTypes++;
                if (nFX2 > 1)
                    NumDigTypes++;
                if (nFXHV > 1)
                    NumDigTypes++;
                if (nFXHS > 1)
                    NumDigTypes++;
            }
        }
    }
    PinML pins("PinFilter");
    CHECK(DBDone == true);
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
    DLOG.Value(pins, IntM(DBDone), IntM(true), IntM(true), UTL_VOID, UTL_VOID, "FailBasicFunc", UTL_VOID, 12);
}

// ***************************************************************************** 
// Basic Functional Test

TEST(BasicFuncTest)
{
    if (DBDone == false)
        return;
    OpVar var("EnaBasicFunc");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS HWMS Basic Functionality tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("BasicFuncTest", "DCMask", "ACMask", "FmtLevels", "SetupBasicFunc");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupBasicFunc");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Basic Functional Tests - BasicFunc" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("BasicFunc"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBasicFunc", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        xCHECK(resultM == TM_PASS);
        else
            BasicFuncGood = true;

        if (IsOnTester()) {
            patCycles = 24;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            xCHECK(cycleCount == patCycles);
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailBasicFunc", UTL_VOID, 60);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Basic Functional Test - TestPattern(\"BasicFunc\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// HSMW Tests

TEST(HWMSTest)
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    cout << endl << "Start of HWMS tests" << endl;
    PinML pins("PinFilter");

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest", "DCMask", "ACMask", "FmtLevels", "SetupHWMS");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupHWMS");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0;
        UnsignedM cycleCounts;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        Sites SaveSites = ActiveSites;

        OpVar varFunc("EnaHWMSFunc");
        if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == true)) {

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS On Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("PatHWMSOn"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailHWMS", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        xCHECK(resultM == TM_PASS);

        if (IsOnTester()) {
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            unsigned int CCSite1 = cycleCounts[SITE_1];
            unsigned int CCSite2 = cycleCounts[SITE_2];
            CHECK(CCSite1 != CCSite2);
            xCHECK(CCSite1 != CCSite2);
        }
        ExecString = "PatHWMSOn";
        CallbackFunction CB(ExecPat);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS On Test - TestPattern(\"PatHWMSOn\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS Off Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("PatHWMSOff"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailHWMS", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        xCHECK(resultM == TM_PASS);

        if (IsOnTester()) {
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            unsigned int CCSite1 = cycleCounts[SITE_1];
            unsigned int CCSite2 = cycleCounts[SITE_2];
            CHECK(CCSite1 == CCSite2);
            xCHECK(CCSite1 == CCSite2);
        }
        ExecString = "PatHWMSOff";
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Off Test - TestPattern(\"PatHWMSOff\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS On Flag and Counter Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        RunTime.SetActiveSites(SaveSites);
        DIGITAL.StartPattern("PatFlgCtrHWMSOn", false);
        if (IsOnTester()) {
            BoolM flags;
            UnsignedM counters1, counters2;

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 both running in LOOPA - Validate ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters1, 0);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters2, 0);
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CA loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CA loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);

            //--------------------------------------------------------------------------------
            // SITE_1 in LOOPA and SITE_2 in LOOPB - Validate Setflag, ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            RunTime.SetActiveSites(SITE_2);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);         // advance SITE_2 to next loop
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
            CHECK(flags[SITE_1] == false);              // SITE_1 should still be in first loop
            xCHECK(flags[SITE_1] == false);
            CHECK(flags[SITE_2] == true);               // SITE_2 should be in second loop
            xCHECK(flags[SITE_2] == true);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters2, 0);
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CA loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CA loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters2, 0);
            CHECK(counters1[SITE_1] == 0);
            xCHECK(counters1[SITE_1] == 0);
            CHECK(counters1[SITE_1] == counters2[SITE_1]);      // prove we are not rolling in a CB loop
            xCHECK(counters1[SITE_1] == counters2[SITE_1]);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CB loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);

            //--------------------------------------------------------------------------------
            // SITE_1 in LOOPB and SITE_2 in LOOPC - Validate Setflag, ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            RunTime.SetActiveSites(SITE_2);
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);         // advance SITE_2 to next loop
            RunTime.SetActiveSites(SITE_1);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);         // advance SITE_1 to next loop
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
            CHECK(flags == true);                   // prove both are out of 1st loop
            xCHECK(flags == true);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters2, 0);
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CB loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CB loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters2, 0);
            CHECK(counters1[SITE_1] == 0); // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_1] == 0);
            CHECK(counters2[SITE_1] == 0);
            xCHECK(counters2[SITE_1] == 0);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CC loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);

            //--------------------------------------------------------------------------------
            // SITE_1 in LOOPC and SITE_2 done - Validate Setflag, WaitForFlag, ReadCounter, ReadPatternStatus
            //--------------------------------------------------------------------------------
            flags[SITE_1] = true;
            flags[SITE_2] = false;
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags);            // advance each to the next
            RunTime.SetActiveSites(SITE_2);
            BoolM time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);    // prove wait for flag isolation per site
            CHECK(time_out == false);
            xCHECK(time_out == false);
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters2, 0);
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CC loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DigitalPatternStatusM patstat;
            DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
            CHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);      // prove we are still running
            xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);
            CHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);     // prove we are done
            xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 done - Validate SetFlag, ReadCounter, WaitForFlag, ReadPatternStatus
            //--------------------------------------------------------------------------------
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
            TIME.Wait(0.01);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters1, 0);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters2, 0);
            CHECK(counters1[SITE_1] == counters2[SITE_1]);      // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_1] == counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            RunTime.SetActiveSites(SITE_1);
            time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(time_out == false);
            xCHECK(time_out == false);
            RunTime.SetActiveSites(SaveSites);
            TIME.Wait(0.01);
            DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
            CHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);     // prove we are done
            xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
            CHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);     // prove we are done
            xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
        }
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
        ExecString = "PatFlgCtrHWMSOn";
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS On Flag and Counter Tests (\"PatFlgCtrHWMSOn\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS Off Flag and Counter Tests - Functional" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        RunTime.SetActiveSites(SaveSites);
        DIGITAL.StartPattern("PatFlgCtrHWMSOff", false);
        if (IsOnTester()) {

            BoolM flags;
            UnsignedM counters1, counters2;
            int ii;

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 both running in LOOPA - Validate ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters1, 0);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
            CHECK(flags == false);                  // by default flag should be reset
            xCHECK(flags == false);                 // by default flag should be reset
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters2, 0);
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CA loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CA loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 in LOOPB - Validate Setflag, ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            RunTime.SetActiveSites(SITE_2); // should have no effect since HWMS is not enabled
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);         // advance SITE_1 and SITE_2 to next loop
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
            CHECK(flags[SITE_1] == true);               // SITE_1 should be in second loop
            xCHECK(flags[SITE_1] == true);
            CHECK(flags[SITE_2] == true);               // SITE_2 should be in second loop
            xCHECK(flags[SITE_2] == true);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters1, 0);
            for (ii = 0; ii < 5; ii++)
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, counters2, 0);	// CPU and software can be faster than pattern
            CHECK(counters1[SITE_1] == counters2[SITE_1]);      // prove we are not rolling in a CA loop
            xCHECK(counters1[SITE_1] == counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters1, 0);
            TIME.Wait(0.001);
            for (ii = 0; ii < 5; ii++)
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters2, 0);	// CPU and software can be faster than pattern
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CB loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CB loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);
            // PrintCounters("DIGITAL_COUNTER_CB, counters1", counters1, __LINE__);
            // PrintCounters("DIGITAL_COUNTER_CB, counters2", counters2, __LINE__);

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 in LOOPC - Validate Setflag, ReadCounter and ReadFlag
            //--------------------------------------------------------------------------------
            RunTime.SetActiveSites(SITE_2); // should have no effect since HWMS is not enabled
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, true); // advance SITE_1 and SITE_2 to next loop
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
            CHECK(flags == true);                   // prove both are out of 1st loop
            xCHECK(flags == true);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters1, 0);
            for (ii = 0; ii < 5; ii++)
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counters2, 0);	// CPU and software can be faster than hardware
            CHECK(counters1[SITE_1] == counters2[SITE_1]);      // prove we are not rolling in a CB loop
            xCHECK(counters1[SITE_1] == counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CB loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters1, 0);
            for (ii = 0; ii < 50; ii++)
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters2, 0);	// CPU and software can be faster than hardware
            CHECK(counters1[SITE_1] != counters2[SITE_1]);      // prove we are rolling in a CC loop
            xCHECK(counters1[SITE_1] != counters2[SITE_1]);
            CHECK(counters1[SITE_2] != counters2[SITE_2]);      // prove we are rolling in a CC loop
            xCHECK(counters1[SITE_2] != counters2[SITE_2]);
            // PrintCounters("DIGITAL_COUNTER_CC, counters1", counters1, __LINE__);
            // PrintCounters("DIGITAL_COUNTER_CC, counters2", counters2, __LINE__);

            //--------------------------------------------------------------------------------
            // SITE_1 and SITE_2 done - Validate Setflag, WaitForFlag, ReadCounter, ReadPatternStatus
            //--------------------------------------------------------------------------------
            flags = false; // only SITE_1 value will be used since HWMS is not enabled
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags);            // advance both to the next
            RunTime.SetActiveSites(SITE_2); // should have no effect since HWMS is not enabled
            BoolM time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true); // prove wait for flag is not isolated per site
            CHECK(time_out == false);
            xCHECK(time_out == false);
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters1, 0);
            for (int ii = 0; ii < 5; ii++)
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, counters2, 0);	// CPU and software can be faster than hardware
            CHECK(counters1[SITE_1] == counters2[SITE_1]);      // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_1] == counters2[SITE_1]);
            CHECK(counters1[SITE_2] == counters2[SITE_2]);      // prove we are not rolling in a CC loop
            xCHECK(counters1[SITE_2] == counters2[SITE_2]);
            DigitalPatternStatusM patstat;
            DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
            CHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);     // prove we are done
            xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
            CHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);     // prove we are done
            xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
        }
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
        ExecString = "PatFlgCtrHWMSOff";
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Off Flag and Counter Tests (\"PatFlgCtrHWMSOff\")\n"));
        }

        OpVar varAbortPattern("EnaHWMSAbortPattern");
        bool checkAbortPattern(true);
        if (varAbortPattern.Valid() && (varAbortPattern.GetContent().GetBoolValue() == false))
            checkAbortPattern = false; 

        for(unsigned int testNum(1); testNum <= 3 && checkAbortPattern; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS On AbortPattern test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOn", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }
               
                DIGITAL.AbortPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                switch (testNum) {
                case 1:
                    CHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
                    CHECK(patstat[SITE_2] == DIGITAL_PATTERN_RUNNING);
                    xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_RUNNING);
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 2:
                    CHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);
                    xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);
                    CHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 3:
                    CHECK(patstat == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat == DIGITAL_PATTERN_IDLE);
                    break;
                }

                DIGITAL.AbortPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                CHECK(patstat == DIGITAL_PATTERN_IDLE);
                xCHECK(patstat == DIGITAL_PATTERN_IDLE);

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOn";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS On AbortPattern tests(\"PatInfLoopHWMSOn\")\n"));
            }
        }

        for(unsigned int testNum(1); testNum <= 3 && checkAbortPattern; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS Off AbortPattern test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOff", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }
               
                DIGITAL.AbortPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                CHECK(patstat == DIGITAL_PATTERN_IDLE); // should be idle for all sites
                xCHECK(patstat == DIGITAL_PATTERN_IDLE); // should be idle for all sites

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOff";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS Off AbortPattern tests(\"PatInfLoopHWMSOff\")\n"));
            }
        }

        OpVar varWaitForPattern("EnaHWMSWaitForPattern");
        bool checkWaitForPattern(true);
        if (varWaitForPattern.Valid() && (varWaitForPattern.GetContent().GetBoolValue() == false))
            checkWaitForPattern = false; 

        for(unsigned int testNum(1); testNum <= 3 && checkWaitForPattern; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS On WaitForPattern test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOn", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }
               
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                DIGITAL.WaitForPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                switch (testNum) {
                case 1:
                    CHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_IDLE);
                    CHECK(patstat[SITE_2] == DIGITAL_PATTERN_RUNNING);
                    xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_RUNNING);
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 2:
                    CHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);
                    xCHECK(patstat[SITE_1] == DIGITAL_PATTERN_RUNNING);
                    CHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat[SITE_2] == DIGITAL_PATTERN_IDLE);
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 3:
                    CHECK(patstat == DIGITAL_PATTERN_IDLE);
                    xCHECK(patstat == DIGITAL_PATTERN_IDLE);
                    break;
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                DIGITAL.WaitForPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                CHECK(patstat == DIGITAL_PATTERN_IDLE);
                xCHECK(patstat == DIGITAL_PATTERN_IDLE);

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOn";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS On WaitForPattern tests(\"PatInfLoopHWMSOn\")\n"));
            }
        }

        for(unsigned int testNum(1); testNum <= 3 && checkWaitForPattern; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS Off WaitForPattern test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOff", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                DIGITAL.WaitForPattern();
                RunTime.SetActiveSites(SaveSites);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);

                CHECK(patstat == DIGITAL_PATTERN_IDLE); // should be idle for all sites
                xCHECK(patstat == DIGITAL_PATTERN_IDLE); // should be idle for all sites

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOff";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS Off WaitForPattern tests(\"PatInfLoopHWMSOff\")\n"));
            }
        }

        OpVar varWaitForPatternResult("EnaHWMSWaitForPatternResult");
        bool checkWaitForPatternResult(true);
        if (varWaitForPatternResult.Valid() && (varWaitForPatternResult.GetContent().GetBoolValue() == false))
            checkWaitForPatternResult = false; 

        for(unsigned int testNum(1); testNum <= 3 && checkWaitForPatternResult; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS On WaitForPatternResult test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOn", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }
               
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                
                switch (testNum) {
                case 1:
                    CHECK(result[SITE_1] == TM_PASS);
                    xCHECK(result[SITE_1] == TM_PASS);
                    CHECK(result[SITE_2] == TM_NOTEST);
                    xCHECK(result[SITE_2] == TM_NOTEST);
                    // PrintTMResultM(result, __LINE__);
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 2:
                    CHECK(result[SITE_1] == TM_NOTEST);
                    xCHECK(result[SITE_1] == TM_NOTEST);
                    CHECK(result[SITE_2] == TM_PASS); 
                    xCHECK(result[SITE_2] == TM_PASS); 
                    // PrintTMResultM(result, __LINE__);
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 3:
                    CHECK(result == TM_PASS);
                    xCHECK(result == TM_PASS);
                    break;
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                result = DIGITAL.WaitForPatternResult(TM_PASS);

                switch (testNum) {
                case 1:
                    CHECK(result[SITE_2] == TM_PASS);
                    xCHECK(result[SITE_2] == TM_PASS);
                    // PrintTMResultM(result, __LINE__);
                case 2:
                    CHECK(result[SITE_1] == TM_PASS);
                    xCHECK(result[SITE_1] == TM_PASS);
                    // PrintTMResultM(result, __LINE__);
                }

                result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(result == TM_PASS);
                xCHECK(result == TM_PASS);
                // PrintTMResultM(result, __LINE__);

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOn";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS On WaitForPatternResult tests(\"PatInfLoopHWMSOn\")\n"));
            }
        }

        for(unsigned int testNum(1); testNum <= 3 && checkWaitForPatternResult; ++testNum) {

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing HWMS Off WaitForPatternResult test " << testNum << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            has_fail = false;
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern("PatInfLoopHWMSOff", false);
            if (IsOnTester()) {
                DigitalPatternStatusM patstat;
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                xCHECK(patstat == DIGITAL_PATTERN_RUNNING);

                switch (testNum) {
                case 1:
                    RunTime.SetActiveSites(SITE_1);
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_2);
                    break;
                case 3:
                    RunTime.SetActiveSites(SaveSites);
                    break;
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                RunTime.SetActiveSites(SaveSites);

                CHECK(result == TM_PASS); // should be pass for all sites
                xCHECK(result == TM_PASS); // should be idle for all sites

                DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
                ExecString = "PatInfLoopHWMSOff";
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("HWMS Off WaitForPatternResult tests(\"PatInfLoopHWMSOff\")\n"));
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

//------------------------------------------------------------------------------
TEST(HWMS_TriggerTest)
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    OpVar var("EnaHWMSTrig");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of HWMS trigger tests" << endl;

    UnitTestSetupObjects setupObjects("TestGroupTrigger", "DCMask", "ACMask", "FmtLevels", "PatternSetupTrigger", "SyncTable1");
    CHECK(setupObjects.Valid());

    const StringS PatTrigHWMSOff("PatTrigHWMSOff");
    const StringS PatTrigHWMSOn("PatTrigHWMSOn");
    const StringS SyncRefPat = "SyncRefPat";
    const PinML SysTrigIn = "SysTrigIn";
    const BoolM1D simTBoolM1D(SysTrigIn.GetNumPins(), true);
    const BoolM1D simFBoolM1D(SysTrigIn.GetNumPins(), false);
    BoolM flags;
    Sites SaveSites = ActiveSites;       
    DigitalPatternStatusM status;
    BoolM1D triggerState;

    for(unsigned int testNum(1); testNum <= 3; ++testNum) {

        DIGITAL.ConnectSyncRefs(PatTrigHWMSOn);
        SYS.ConnectSyncRef(SysTrigIn, SyncRefPat);

        SYS.ClearTrigger(SysTrigIn);
        CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn, simFBoolM1D));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS On Trigger Test " << testNum << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        RunTime.SetActiveSites(SaveSites);
        DIGITAL.StartPattern(PatTrigHWMSOn);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status); 

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false); // by default flag should be reset
        CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn, simFBoolM1D));

        switch (testNum) {
        case 1:
            RunTime.SetActiveSites(SITE_1);
            break;
        case 2:
            RunTime.SetActiveSites(SITE_2);
            break;
        case 3:
            RunTime.SetActiveSites(SaveSites);
            break;
        }

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.WaitForPattern();
        RunTime.SetActiveSites(SaveSites);

        triggerState = SYS.ReadTriggerState(SysTrigIn, simFBoolM1D);

        if(IsOnTester()) {
            switch (testNum) {
            case 1:
                CHECK_EQUAL(true,  triggerState[SITE_1]);
                CHECK_EQUAL(false, triggerState[SITE_2]);
                RunTime.SetActiveSites(SITE_2);
                break;
            case 2:
                CHECK_EQUAL(false, triggerState[SITE_1]);
                CHECK_EQUAL(true,  triggerState[SITE_2]);
                RunTime.SetActiveSites(SITE_1);
                break;
            case 3:
                CHECK_EQUAL(true,  triggerState[SITE_1]);
                CHECK_EQUAL(true,  triggerState[SITE_2]);
                break;
            }
        }

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.WaitForPattern();
        RunTime.SetActiveSites(SaveSites);

        triggerState = SYS.ReadTriggerState(SysTrigIn, simFBoolM1D);

        if(IsOnTester()) {
            CHECK_EQUAL(true, triggerState[SITE_1]);
            CHECK_EQUAL(true, triggerState[SITE_2]);
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status); 

        DIGITAL.AbortPattern(); // in case it did not stop

        ExecString = "PatTrigHWMSOn";
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS On Trigger Test (\"PatTrigHWMSOn\")\n"));

        DIGITAL.DisconnectSyncRefs();
        SYS.DisconnectSyncRef(SysTrigIn);
    }

    for(unsigned int testNum(1); testNum <= 3; ++testNum) {

        DIGITAL.ConnectSyncRefs(PatTrigHWMSOff);
        SYS.ConnectSyncRef(SysTrigIn, SyncRefPat);

        SYS.ClearTrigger(SysTrigIn);
        CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn, simFBoolM1D));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS Off Trigger Test " << testNum << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        RunTime.SetActiveSites(SaveSites);
        DIGITAL.StartPattern(PatTrigHWMSOff);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, status); 

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false); // by default flag should be reset
        CHECK_EQUAL(false, SYS.ReadTriggerState(SysTrigIn, simFBoolM1D));

        switch (testNum) {
        case 1:
            RunTime.SetActiveSites(SITE_1);
            break;
        case 2:
            RunTime.SetActiveSites(SITE_2);
            break;
        case 3:
            RunTime.SetActiveSites(SaveSites);
            break;
        }

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.WaitForPattern();
        RunTime.SetActiveSites(SaveSites);

        triggerState = SYS.ReadTriggerState(SysTrigIn, simFBoolM1D);

        if(IsOnTester()) {
            CHECK_EQUAL(true,  triggerState[SITE_1]);
            CHECK_EQUAL(true,  triggerState[SITE_2]);
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status); 

        DIGITAL.AbortPattern(); // in case it did not stop

        ExecString = "PatTrigHWMSOff";
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Off Trigger Test (\"PatTrigHWMSOff\")\n"));

        DIGITAL.DisconnectSyncRefs();
        SYS.DisconnectSyncRef(SysTrigIn);
    }
}

TEST(SiteControl)
{
    if (DBDone == false)
        return;
    OpVar var("EnaSiteControl");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS Site Control Tests" << endl;
    PinML pins("PinFilter");

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("BasicFuncTest", "DCMask", "ACMask", "FmtLevels", "SetupBasicFunc");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(1);
        TMResultM resultM;
        PinML maskPins("LoPins");
        maskPins *= pins;
        utl_IPinML maskIPins = UTL_GetInternalPinML(maskPins);
        maskIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PinML carePins("HiPins");
        carePins *= pins;
        utl_IPinML careIPins = UTL_GetInternalPinML(carePins);
        careIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        utl_IPinMLIter it1;
        PatternSetup patSetup("SetupBasicFunc");
        CHECK(patSetup.Valid());

        Sites save_sites = ActiveSites;
        int fafmtmd_expect = 0, fapfm_expect = 0;
        std::set<int> active_pgids, hipins_pgids, reduced_pgids;
        int ii;
        for (ii = 8; ii < 16; ii++) {
            hipins_pgids.insert(ii);
            hipins_pgids.insert(ii + 16);
            hipins_pgids.insert(ii + 32);
            hipins_pgids.insert(ii + 48);
            if (((ii & 3) == 0) || ((ii & 3) == 2)) {
                reduced_pgids.insert(ii);
                reduced_pgids.insert(ii + 16);
                reduced_pgids.insert(ii + 32);
                reduced_pgids.insert(ii + 48);
            }
        }
      
        for (int si = 0; si < 3; si++) {
            cout << "----------------------------------------------------------------------------"  << endl;
            switch(si) {
            case 0:
                cout << "  Performing Tests - SiteControl After Setup Execute" << endl;
                active_pgids = hipins_pgids;
                break;
            case 1:
                cout << "  Performing Tests - SiteControl After SetActivePins" << endl;
                patSetup.SetActivePins("CHAPins+CHCPins");  
                active_pgids = reduced_pgids;
                break;
            case 2:
                cout << "  Performing Tests - SiteControl After Reset of ActivePins" << endl;
                patSetup.SetActivePins(UTL_VOID);  
                active_pgids = hipins_pgids;
                break;
            }
            cout << "----------------------------------------------------------------------------"  << endl;

            for (int pass = 0; pass < 4; pass++) {
                int sites_set = 6;
                switch(pass) {
                case 1:
                    RunTime.SetActiveSites(SITE_2);
                    sites_set = 4;
                    break;
                case 2:
                    RunTime.SetActiveSites(SITE_1);
                    sites_set = 2;
                    break;
                case 3:
                    RunTime.SetActiveSites(save_sites);
                    break;
                case 0:
                default:
                    break;
                }
                resultM = DIGITAL.TestPattern(StringS("BasicFunc"), true, TM_PASS);
                if (IsOnTester()) {
                    for (it1 = maskIPins.Begin(); !it1.End(); ++it1) {		// Check the input only pins are masked
                        int error_code;
                        int tch = (*it1).GetInstance();
                        int fafmtmd = tr_read_int(TPA_0, FAFMTMD, ~tch, &error_code) & 0x30000;
                        CHECK(fafmtmd == 0x30000);
                    }
                    for (it1 = careIPins.Begin(); !it1.End(); ++it1) {		// Check the active pins
                        int error_code;
                        int tch = (*it1).GetInstance();
                        int smask = 1 << (*it1).GetSite();
                        fafmtmd_expect = 0x00000;
                        fapfm_expect = (sites_set & smask) ? (active_pgids.find((*it1).GetPgid()) == active_pgids.end()) ? 0x1 : 0 : 0x1;
                        int fafmtmd = tr_read_int(TPA_0, FAFMTMD, ~tch, &error_code) & 0x30000;
                        int fapfmsk = tr_read_int(TPA_0, FAPFMSK, ~tch, &error_code) & 1;
                        CHECK(fafmtmd == fafmtmd_expect);
                        if (fafmtmd != fafmtmd_expect)
                            fprintf(stdout, "Pgid %2d, Site %d, tpin %4d: FAFMTMD = 0x%08X, expect 0x%08X\n", (*it1).GetPgid(), (*it1).GetSite(), tch, fafmtmd, fafmtmd_expect);
                        CHECK(fapfmsk == fapfm_expect);
                        if (fapfmsk != fapfm_expect)
                            fprintf(stdout, "Pgid %2d, Site %d, tpin %4d: FAPFMSK = 0x%08X, expect 0x%08X\n", (*it1).GetPgid(), (*it1).GetSite(), tch, fapfmsk, fapfm_expect);
                    }
                }
            }
        }
    }
}

//***************************************************************************** 
// HSMW Match Tests

TEST(HWMSMatchTest_evX1)
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    OpVar varFunc("EnaHWMSMatch");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    cout << endl << "Start of HWMS Match tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    UnitTestSetupObjects setupObjects("MatchTest", "DCMask", "ACMask", "FmtLevels", "SetupMatchHWMS");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM, expectedResultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupMatchHWMS");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0;
        UnsignedM cycleCounts;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        Sites SavedSites = ActiveSites;

        const char *DspSendName = "MatchDrivePinsDspSend";
        const char *sendRefName = "MatchDrivePins";
        int iterVal[4] = {0, 49, 96, 98};
        // expected cycle for cycle count for SITE_1, for SITE_2 will be this + 207 cycles 
        unsigned int expectedCycleCount[5] = { 600, 600 + 207*49, 600 + 207*96, 21074 };
        // in nonHWMS, expected cycle for allSITE will be at iteration nth + 3
        unsigned int expectedCycleCount_nonHWMS[5] = { 600 + (207*3), 600 + (207 * 52), 600 + (207*99), 21074 };

        DIGITAL.SetTimeout(2);
        Sites SaveSites = ActiveSites;
        // Match Loop Test
        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 100;
        UnsignedM1D sendData(maxWords);
        PinML sendPins("P19+P18+P17+P16+P03+P02+P01+P00");

        DIGITAL.DefineParallelSend(sendPins, DspSendName, sendRefName, maxWords);

        cout << "--------------------------------------"  << endl;
        cout << "        Performing HWMS MatchLoop  " << endl;
        //cout << " For each test: 1. set individual data for each site with site 2 match one iteration after site 1" << endl;
        //cout << "                2. Call DIGITAL.LoadSend(), StartSend(), StartPattern() and collect cycle counts" << endl;                              
        //cout << " if site match ==> pass, it bailed out individually with correct cycle count, else continue til end of loop and fail timeout " << endl;
        //cout << " Note that each loop iteration contains 207 cycles count, so for every run, SITE_2 cycle count will be 207 more than SITE_1" << endl;
        cout << "--------------------------------------"  << endl;
        // Testing HWMS Match Loop 
        for (int itest = 0; itest < 4; itest++)
        {
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

            if (itest < 3) {
                // match pass
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMSOn) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Pass Match on iteration " << iterVal[itest]+1 << " for SITE_1 and on iteration " << iterVal[itest]+2 << " for SITE_2 " << " test" << endl;
                cout << "--------------------------------------"  << endl;
                // expected that each site will bail out as it match pass
                sendData[SITE_1][iterVal[itest]] = 0x00000055;
                sendData[SITE_2][iterVal[itest]+1] = 0x00000055;
                expectedResultM = TM_PASS;
            } else {
                // no match pass, timeout
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMSOn) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Fail Match on timeout test" << endl;
                cout << "--------------------------------------"  << endl;
                expectedResultM = TM_FAIL;
            }
            DIGITAL.LoadSend(DspSendName,  sendData);
            DIGITAL.StartSend(DspSendName);

            resultM = DIGITAL.TestPattern(StringS("PatMatchHWMSOn"), true, expectedResultM);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            CHECK(resultM == expectedResultM);
            if (resultM != expectedResultM) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                           << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                   : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                           : "TM_TIMEOUT"))
                           << ".  Expected = " << expectedResultM[*siteItr] << endl;
                }
            }

            if (IsOnTester()) {
                UnsignedM expectedCycle(expectedCycleCount[itest]);
                if (itest < 3)
                    expectedCycle[SITE_2] += 207;   // site_2 stop one iteration later
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, expectedCycle);
                if (cycleCounts != expectedCycle) {
                    cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << expectedCycle << endl;
                }

                //PrintCounters("DIGITAL_CYCLE_COUNTER: MatchLoop HWMS On", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterMatchTest")) {
                char breakpointstr[100];
                sprintf(breakpointstr, "After MatchTest: %d iteration", iterVal[itest]+1 );
                RunTime.Breakpoint("AfterMatchTest", StringS(breakpointstr));
            }
        }
    
        cout << "--------------------------------------"  << endl;
        cout << "       Performing Non HWMS MatchLoop  " << endl;
        //cout << " For each test: 1. set pass match data for SITE_1 on nth iteration and SITE_2 on (n+1) iteration, and both site match at the same iteration (n+3)" << endl;
        //cout << "                2. Call DIGITAL.LoadSend(), StartSend(), StartPattern() and collect cycle counts" << endl;                              
        //cout << " The test will bailed out when all sites do match.  So it will pass at iteration n+3, else continue til end of loop and fail timeout " << endl;
        cout << "--------------------------------------"  << endl;

        for (int itest = 0; itest < 4; itest++)
        {
            int iteration = iterVal[itest];
                
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }
            // force pass SITE_1 on nth iteration
            sendData[SITE_1][iteration] = 0x00000055;
            // force pass SITE_2 on (n+1)iteration
            sendData[SITE_2][iteration+1] = 0x00000055;

            if (itest < 3) {
                // match pass
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMSOff) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                //cout << "  At " << iteration+1 << " iteration SITE_1 pass, SITE_2 fail ==> still FAIL " << endl;
                //cout << "  At " << iteration+2 << " iteration SITE_2 pass, SITE_1 fail ==> still FAIL" << endl;
                cout << "  At " << iteration+4 << " iteration SITE_1 pass. SITE_2 pass ==> PASS, bail out" << endl;
                cout << "--------------------------------------"  << endl;
                // force pass both site on iteration+3
                sendData.SetValue(iteration+3, 0x00000055);
                expectedResultM = TM_PASS;
            } else {
                // no match pass, timeout
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMSOff) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Fail Match on timeout test" << endl;
                cout << "--------------------------------------"  << endl;
                expectedResultM = TM_FAIL;
            }
            DIGITAL.LoadSend(DspSendName,  sendData);
            DIGITAL.StartSend(DspSendName);

            resultM = DIGITAL.TestPattern(StringS("PatMatchHWMSOff"), true, expectedResultM);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        
            CHECK(resultM == expectedResultM);
            if (resultM != expectedResultM) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : "TM_TIMEOUT"))
                         << ".  Expected = " << expectedResultM[*siteItr] << endl;
                }
            }

            if (IsOnTester()) {
                // cycle count will be the same as both came out the same time
                UnsignedM expectedCycle(expectedCycleCount_nonHWMS[itest]);
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, expectedCycle);
                if (cycleCounts != expectedCycle) {
                    cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << expectedCycle << endl;
                }
                //PrintCounters("DIGITAL_CYCLE_COUNTER: MatchLoop HWMS Off", cycleCounts, __LINE__);
            }

            if (RunTime.BreakpointActive("AfterMatchTest")) {
                char breakpointstr[100];
                sprintf(breakpointstr, "After MatchTest: %d iteration", iterVal[itest]+1 );
                RunTime.Breakpoint("AfterMatchTest", StringS(breakpointstr));
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

//***************************************************************************** 
// HSMW_X2 Match Tests
TEST(HWMSMatchTest_evX2)
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;

    OpVar varFunc("EnaHWMSMatch_evX2");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 
    cout << endl << "Start of HWMS Match evX2 tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    UnitTestSetupObjects setupObjects("MatchTest_X2", "DCMask", "ACMask", "FmtLevels", "SetupMatchHWMS_X2");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM, expectedResultM;
        PinML logPins("AllPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupMatchHWMS_X2");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0;
        UnsignedM cycleCounts;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        Sites SavedSites = ActiveSites;

        const char *DspSendName = "MatchDrivePinsDspSend_X2";
        const char *sendRefName = "MatchDrivePins_X2";
        int iterVal[4] = {0, 49, 96, 98};
        // expected cycle for cycle count for SITE_1, for SITE_2 will be this + 207 cycles 
        unsigned int expectedCycleCount[4] = { 600*2, (600 + 207*49)*2, (600 + 207*96)*2, 21074*2 };
        // in nonHWMS, expected cycle for allSITE will be at iteration nth + 3
        unsigned int expectedCycleCount_nonHWMS[4] = { (600 + (207*3))*2, (600 + (207 * 52))*2, (600 + (207*99))*2, 21074*2 };
        DIGITAL.SetTimeout(2);
        Sites SaveSites = ActiveSites;
        // Match Loop Test
        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 200;
        UnsignedM1D sendData(maxWords);
        PinML sendPins("P17+P16+P01+P00"); // ("P07+P06+P05+P04+P03+P02+P01+P00");

        DIGITAL.DefineParallelSend(sendPins, DspSendName, sendRefName, maxWords);

        cout << "--------------------------------------"  << endl;
        cout << "     Performing HWMS MatchLoop_evX2  " << endl;
        cout << "--------------------------------------"  << endl;
        // Testing HWMS Match Loop 
        int itest = 0;
        for (int itest = 0; itest < 4; itest++)
        {
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

            int iteration = iterVal[itest];
            if (itest < 3) {
                // match pass
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMS_X2_On) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Pass Match on iteration " << iteration*2<< " for SITE_1 and on iteration " << iteration*2+2<< " for SITE_2 " << " test" << endl;
                cout << "--------------------------------------"  << endl;
                // expected that each site will bail out as it match pass
                sendData[SITE_1][iteration*2] = 0x0000000F;
                sendData[SITE_1][iteration*2+1] = 0x0000000F;

                sendData[SITE_2][iteration*2+2] = 0x0000000F;
                sendData[SITE_2][iteration*2+3] = 0x0000000F;
                expectedResultM = TM_PASS;
            } else {
                // no match pass, timeout
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMS_X2_On) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Fail Match on timeout test" << endl;
                cout << "--------------------------------------"  << endl;
                expectedResultM = TM_FAIL;
            }
            DIGITAL.LoadSend(DspSendName,  sendData);
            DIGITAL.StartSend(DspSendName);

            resultM = DIGITAL.TestPattern(StringS("PatMatchHWMS_X2_On"), true, expectedResultM);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            CHECK(resultM == expectedResultM);
            if (resultM != expectedResultM) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                           << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                   : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                           : "TM_TIMEOUT"))
                           << ".  Expected = " << expectedResultM[*siteItr] << endl;
                }
            }

            if (IsOnTester()) {
                UnsignedM expectedCycle(expectedCycleCount[itest]);
                if (itest < 3)
                    expectedCycle[SITE_2] += 207*2;   // site_2 stop one iteration later
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, expectedCycle);
                if (cycleCounts != expectedCycle) {
                    cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << expectedCycle << endl;
                }
                // PrintCounters("DIGITAL_CYCLE_COUNTER: MatchLoop HWMS On evX2", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterMatchTest")) {
                char breakpointstr[100];
                sprintf(breakpointstr, "After MatchTest: %d iteration", iterVal[itest]+1 );
                RunTime.Breakpoint("AfterMatchTest", StringS(breakpointstr));
            }
        }
    
        cout << "--------------------------------------"  << endl;
        cout << "     Performing Non-HWMS MatchLoop evX2  " << endl;
        cout << "--------------------------------------"  << endl;
        // Testing Non HWMS Match Loop
        for (int itest = 0; itest < 4; itest++)
        {
            int iteration = iterVal[itest];
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }
            // force pass SITE_1 on nth iteration
            sendData[SITE_1][iteration*2] = 0x0000000F;
            sendData[SITE_1][iteration*2+1] = 0x0000000F;
            // force pass SITE_2 on (n+2)iteration
            sendData[SITE_2][iteration*2+2] = 0x0000000F;
            sendData[SITE_2][iteration*2+3] = 0x0000000F;

            if (itest < 3) {
                // match pass
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMSOff) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                //cout << "  At " << iteration+1 << " iteration SITE_1 pass, SITE_2 fail ==> still FAIL " << endl;
                //cout << "  At " << iteration+3 << " iteration SITE_2 pass, SITE_1 fail ==> still FAIL" << endl;
                cout << "  At " << iteration*2+6 << " iteration SITE_1 pass. SITE_2 pass ==> PASS, bail out" << endl;
                cout << "--------------------------------------"  << endl;
                // force pass both site on (iteration*2)+6
                sendData.SetValue(iteration*2+6, 0x0000000F);
                sendData.SetValue(iteration*2+7, 0x0000000F);
            
                expectedResultM = TM_PASS;
            } else {
                // no match pass, timeout
                cout << "--------------------------------------"  << endl;
                cout << "Performing MatchLoop TestPattern(PatMatchHWMS_X2_Off) using DspSend on DrivePins -- Test # " << itest+1 << endl;
                cout << "  Fail Match on timeout test" << endl;
                cout << "--------------------------------------"  << endl;
                expectedResultM = TM_FAIL;
            }
            DIGITAL.LoadSend(DspSendName,  sendData);
            DIGITAL.StartSend(DspSendName);

            resultM = DIGITAL.TestPattern(StringS("PatMatchHWMS_X2_Off"), true, expectedResultM);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            CHECK(resultM == expectedResultM);

            if (resultM != expectedResultM) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                           << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                   : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                           : "TM_TIMEOUT"))
                           << ".  Expected = " << expectedResultM[*siteItr] << endl;
                }
            }

            if (IsOnTester()) {
                UnsignedM expectedCycle = expectedCycleCount_nonHWMS[itest];
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, expectedCycle);
                if (cycleCounts != expectedCycle) {
                    cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << expectedCycle << endl;
                }
                //PrintCounters("DIGITAL_CYCLE_COUNTER: MatchLoop HWMS Off evX2", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterMatchTest")) {
                char breakpointstr[100];
                sprintf(breakpointstr, "After MatchTest: %d iteration", iterVal[itest]+1 );
                RunTime.Breakpoint("AfterMatchTest", StringS(breakpointstr));
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(HWMSJSRITest_evX1_ext_val) 
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    OpVar varFunc("EnaHWMSJSRI");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    cout << endl << "Start of HWMS JSRI extended validation tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("JSRITest", "DCMask", "ACMask", "FmtLevels", "SetupJSRIHWMS");
    CHECK(setupObjects.Valid());
    {
        DIGITAL.SetTimeout(0.1);
        bool savedExtendedValidationMode(EV_CURTP->GetExtendedValidationMode());

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI HWMSOn without calling SetJSRIAddress with SetExtendedValidation(false)." << endl;
        cout << "-------------------------------" << endl;

        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseA"), false, TM_NOTEST); // Has JSRI. Expect no error message
        DIGITAL.AbortPattern();

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI HWMSOn without calling SetJSRIAddress with SetExtendedValidation(true)." << endl;
        cout << "-------------------------------" << endl;

        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseA"), false, TM_NOTEST); // Has JSRI. Expect extended validation error message
        DIGITAL.AbortPattern();

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI HWMSOff without calling SetJSRIAddress with SetExtendedValidation(false)." << endl;
        cout << "-------------------------------" << endl;

        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOff_CaseA"), false, TM_NOTEST); // Has JSRI. Expect no error message
        DIGITAL.AbortPattern();

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern() with JSRI HWMSOff without calling SetJSRIAddress with SetExtendedValidation(true)." << endl;
        cout << "-------------------------------" << endl;

        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOff_CaseA"), false, TM_NOTEST); // Has JSRI. Expect extended validation error message
        DIGITAL.AbortPattern();

        // Restore Extended Validation
        EV_CURTP->SetExtendedValidationMode(savedExtendedValidationMode);
        UTL_DRIVER_MANAGER::SetExtendedValidation(savedExtendedValidationMode);
    }

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS JMP/JSRI evX1 tests." << endl;
}

TEST(HWMSJSRITest_evX1) 
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    OpVar varFunc("EnaHWMSJSRI");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    cout << endl << "Start of HWMS JSRI tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("JSRITest", "DCMask", "ACMask", "FmtLevels", "SetupJSRIHWMS");
    CHECK(setupObjects.Valid());
    {
        utl_IPinML logIPins = UTL_GetInternalPinML(pins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        UTL::PatternSetup setup1("SetupJSRIHWMS");
        int patsetup_id = setup1.GetIdentifier();
        cout << endl << endl;
        if (IsOnTester())
            cout << "- Start of HWMS JSRI Tests evX1- " << endl;
        else
            cout << "- Start of HWMS JSRI Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;

        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM ResultsM;
        int32 JSRICycles;
        const unsigned int maxLabel = 13;  
        const unsigned int maxLoop = 4;
        StringM jsriLabelHWMSOff[maxLabel] = {"PatJSRIOff.Sub3", 
                                 "PatJSRIOff.Sub2", 
                                 "PatJSRIOff.Sub5", 
                                 "PatJSRIOff.Sub6",
                                 "PatJSRIOff.Sub4", 
                                 "PatJMPJSROff.Sub1_1", 
                                 "PatJSRIOff.Sub1",
                                 "PatJSRIOff.Sub7", 
                                 "PatJSRIOff.Sub2", 
                                 "PatJSRIOff.Sub9",
                                 "PatJMPJSROff.Sub2_1", 
                                 "PatJSRIOff.Sub10",
                                 "PatJMPJSROff.Sub1_1"};

        StringM jsriLabelHWMSOn[maxLabel] = {"PatJSRIOn.Sub3", 
                                 "PatJSRIOn.Sub2", 
                                 "PatJSRIOn.Sub5", 
                                 "PatJSRIOn.Sub6",
                                 "PatJSRIOn.Sub4", 
                                 "PatJMPJSROn.Sub1_1", 
                                 "PatJSRIOn.Sub1",
                                 "PatJSRIOn.Sub7", 
                                 "PatJSRIOn.Sub2", 
                                 "PatJSRIOn.Sub9",
                                 "PatJMPJSROn.Sub2_1", 
                                 "PatJSRIOn.Sub10",
                                 "PatJMPJSROn.Sub1_1"};
        unsigned int expectedCounts[maxLabel] = {186, 164, 127, 558, 456, 506, 144, 551, 164, 7062, 608, 139, 506};        
        Sites SavedSites = ActiveSites;
        StringM local_jsriLabel;
        cout << "-----------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOn_CaseA) with Loop  Pattern on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        StringM jsriLabel1("");
        jsriLabel1[SITE_1] = "PatJSRIOn.Sub3";
        jsriLabel1[SITE_2]  = "PatJSRIOn.Sub2";
        StringM jsriLabel2("");
        jsriLabel2[SITE_1] = "PatJSRIOn.Sub6";
        jsriLabel2[SITE_2] = "PatJSRIOn.Sub4";
        StringM jsriLabel3("");
        jsriLabel3[SITE_1] = "PatJSRIOn.Sub1";
        jsriLabel3[SITE_2] = "PatJSRIOn.Sub7";
        StringM jsriLabel4("");
        jsriLabel4[SITE_1] = "PatJSRIOn.Sub9";
        jsriLabel4[SITE_2] = "PatJMPJSROn.Sub2_1";
        IntM expectedCount1;
        expectedCount1[SITE_1] = 186;  
        expectedCount1[SITE_2] = 164;
        IntM expectedCount2;
        expectedCount2[SITE_1] = 558;
        expectedCount2[SITE_2] = 456;
        IntM expectedCount3;
        expectedCount3[SITE_1] = 144;
        expectedCount3[SITE_2] = 551;
        IntM expectedCount4;
        expectedCount4[SITE_1] = 7062;
        expectedCount4[SITE_2] = 608;

        ResultsM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseA"), false, TM_NOTEST);
        CHECK(ResultsM == TM_NOTEST);
        if (ResultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        IntM JSRIPatCycle = 7;
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, JSRIPatCycle);
            if (cycleCounts != JSRIPatCycle) {
                cout << "JSRI Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << JSRIPatCycle << endl;
            }
        }
        
        if (RunTime.BreakpointActive("AfterJSRITest"))
            RunTime.Breakpoint("AfterJSRITest", StringS(
                    "After TestPattern(CPULoop CaseA HWMSON) prior to SetJSRIAddress()\n"));

        for (int i = 0; i < maxLoop; i++)
        {            
            IntM    expectedCycleCount;
            if (i == 0) {
                local_jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                local_jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                local_jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                local_jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(local_jsriLabel); 
            if (RunTime.BreakpointActive("AfterJSRITest"))
                 RunTime.Breakpoint("AfterJSRITest", StringS(
                           "After SetJSRIAddress() HWMSOn_CaseA)()\n"));


            // advance back LOOP_CPU pattern loop so JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TIME.Wait(0.1);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester()) CHECK(status == false);  

            if (IsOnTester()) {
                JSRIPatCycle += expectedCycleCount;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, JSRIPatCycle);
                if (cycleCounts != JSRIPatCycle) {
                    cout << "JSRI Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }

                // PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(CPULoop, HWMS On", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterJSRITest"))       
                RunTime.Breakpoint("AfterJSRITest", StringS(
                        "After SetJSRIAddress(), ReadCounter() burstJSRICaseA HWMSOn\n"));
        }

        // Abort the CPU_LOOP pattern to make sure, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << " Testing StartPattern(PatSimpleOn) for transition"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(StringS("PatSimpleOn"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
               ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
               RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(ResultsM == TM_PASS);
        if (ResultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                       << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : "TM_TIMEOUT"))
                       << ".  Expected = " << TM_PASS << endl;
            }
        }

        if (IsOnTester()) {
            int expectedCycle = 139;
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, expectedCycle);
            if (cycleCounts != expectedCycle) {
                cout << "PatSimple Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << expectedCycle << endl;
            }
        }


        cout << "------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOn_CaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------" << endl;

        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            IntM    expectedCycleCount;
            if (i == 0) {
                local_jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                local_jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                local_jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                local_jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(local_jsriLabel);     
            DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseB"));
            ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(ResultsM == TM_PASS);
            if (ResultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                         << ".  Expected = TM_PASS Loopi = " << i << endl;
                }
            }

            if (IsOnTester()) {
                JSRIPatCycle = expectedCycleCount + 101;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, JSRIPatCycle);
                if (cycleCounts != JSRIPatCycle) {
                    cout << "JSRI Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }

                //PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(defer burst, HWMS On", cycleCounts, __LINE__);
            }

            if (RunTime.BreakpointActive("AfterJSRITest"))
                RunTime.Breakpoint("AfterJSRITest", StringS(
                        "After SetJSRIAddress() StartPattern(JSRIBurst_HWMSOn_CaseB)()\n"));
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << " Testing StartPattern(PatSimpleOn) for transition"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(StringS("PatSimpleOn"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
               ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
               RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(ResultsM == TM_PASS);
        if (ResultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                       << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : "TM_TIMEOUT"))
                       << ".  Expected = " << TM_PASS << endl;
            }
        }

        if (IsOnTester()) {
            int expectedCycle = 139;
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, expectedCycle);
            if (cycleCounts != expectedCycle) {
                cout << "PatSimple Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << expectedCycle << endl;
            }
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOff_CaseA) with Loop Pattern on CPU flag"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOff_CaseA"), false, TM_NOTEST);
        CHECK(ResultsM == TM_NOTEST);
        if (ResultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                               : ((ResultsM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                    : "TM_TIMEOUT")))
                    << ".  Expected = " << "TM_NOTEST" << endl;
            }
        }
        TIME.Wait(0.1);
        // ensure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  // in CPU loop
        if (IsOnTester()) CHECK(status == false);
        JSRICycles = 7;
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, JSRICycles);
            if (cycleCounts != JSRICycles) {
                cout << "JSRI_CaseA Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << JSRICycles << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterJSRITest"))       
            RunTime.Breakpoint("AfterJSRITest", StringS(
                       "After TestPattern(JSRIBurst_HWMSOff_CaseA) prior to SetJSRIAddress()\n"));
        for (int i = 0; i < maxLoop; i++)
        {
            // Set JSRI address
            DIGITAL.SetJSRIAddress(jsriLabelHWMSOff[i]);     

            // advance past LOOP_CPU pattern loop so JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);   // clear CPU flag                 
            // Ensure we are back in CPU loop again
            TIME.Wait(0.1);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester())  CHECK(status == false);
            if (IsOnTester()) {
                JSRICycles += expectedCounts[i];
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(JSRICycles, cycleCounts);
                if (cycleCounts != JSRICycles) {
                    cout << "JSRI_CaseA Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRICycles << endl;
                }

                //PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(CPULoop, HWMS Off", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterJSRITest"))
                 RunTime.Breakpoint("AfterJSRITest", StringS(
                           "After SetJSRIAddress() StartPattern(JSRIBurst_HWMSOff_CaseA)()\n"));
        }

        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOff_CaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabelHWMSOff[i]);                     

            DIGITAL.StartPattern(StringS("JSRIBurst_HWMSOff_CaseB"));
            ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);

            CHECK(ResultsM == TM_PASS);
            if (ResultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "loop = " << i << " Site " << *siteItr << " Pass/Fail status = "
                        << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                        : "TM_TIMEOUT")))
                        << ".  Expected = " << "TM_PASS" << endl;
                }
            }

            if (IsOnTester()) {
                JSRICycles = expectedCounts[i] + 101;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(JSRICycles, cycleCounts);
                if (cycleCounts != JSRICycles) {
                    cout << "JSRI_CaseB HWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRICycles << endl;
                }

                //PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(defer burst, HWMS Off", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterJSRITest"))
                RunTime.Breakpoint("AfterJSRITest", StringS("After SetJSRIAddress(), StartPattern(JSRIBurst_HWMSOff_CaseB)()\n"));
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS JMP/JSRI evX1 tests." << endl;
}


TEST(HWMSJSRITest_evX2) 
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;
    OpVar varFunc("EnaHWMSJSRI_evX2");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    cout << endl << "Start of HWMS JSRI tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("JSRITest_X2", "DCMask", "ACMask", "FmtLevels", "SetupJSRIHWMS_X2");
    CHECK(setupObjects.Valid());
    {
        utl_IPinML logIPins = UTL_GetInternalPinML(pins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        UTL::PatternSetup setup1("SetupJSRIHWMS_X2");
        int patsetup_id = setup1.GetIdentifier();
        cout << endl << endl;
        if (IsOnTester())
            cout << "- Start of HWMS JSRI Tests evX2- " << endl;
        else
            cout << "- Start of HWMS JSRI Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;          

        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM ResultsM;
        int32 JSRICycles;
        const unsigned int maxLabel = 13;  
        const unsigned int maxLoop = 4;
        StringM jsriLabelHWMSOn[maxLabel] = {"PatJSRIOnx2.Sub3x2",
                                 "PatJSRIOnx2.Sub2x2", 
                                 "PatJSRIOnx2.Sub5x2", 
                                 "PatJSRIOnx2.Sub6x2",
                                 "PatJSRIOnx2.Sub4x2", 
                                 "PatJMPJSROnx2.Sub1_1x2", 
                                 "PatJSRIOnx2.Sub1x2",
                                 "PatJSRIOnx2.Sub7x2", 
                                 "PatJSRIOnx2.Sub2x2", 
                                 "PatJSRIOnx2.Sub9x2",
                                 "PatJMPJSROnx2.Sub2_1x2", 
                                 "PatJSRIOnx2.Sub10x2",
                                 "PatJMPJSROnx2.Sub1_1x2"};

        StringM jsriLabelHWMSOff[maxLabel] = {"PatJSRIOffx2.Sub3x2",
                                 "PatJSRIOffx2.Sub2x2", 
                                 "PatJSRIOffx2.Sub5x2", 
                                 "PatJSRIOffx2.Sub6x2",
                                 "PatJSRIOffx2.Sub4x2", 
                                 "PatJMPJSROffx2.Sub1_1x2", 
                                 "PatJSRIOffx2.Sub1x2",
                                 "PatJSRIOffx2.Sub7x2", 
                                 "PatJSRIOffx2.Sub2x2", 
                                 "PatJSRIOffx2.Sub9x2",
                                 "PatJMPJSROffx2.Sub2_1x2", 
                                 "PatJSRIOffx2.Sub10x2",
                                 "PatJMPJSROffx2.Sub1_1x2"};

        unsigned int expectedCounts[maxLabel] = {186*2, 164*2, 127*2, 558*2, 456*2, 506*2, 144*2, 551*2, 164*2, 7062*2, 608*2, 139*2, 506*2};        
        Sites SavedSites = ActiveSites;
        StringM local_jsriLabel;
        cout << "-----------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOn_CaseAx2) with Loop  Pattern on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        StringM jsriLabel1("");
        jsriLabel1[SITE_1] = "PatJSRIOnx2.Sub3x2";
        jsriLabel1[SITE_2]  = "PatJSRIOnx2.Sub2x2";
        StringM jsriLabel2("");
        jsriLabel2[SITE_1] = "PatJSRIOnx2.Sub6x2";
        jsriLabel2[SITE_2] = "PatJSRIOnx2.Sub4x2";
        StringM jsriLabel3("");
        jsriLabel3[SITE_1] = "PatJSRIOnx2.Sub1x2";
        jsriLabel3[SITE_2] = "PatJSRIOnx2.Sub7x2";
        StringM jsriLabel4("");
        jsriLabel4[SITE_1] = "PatJSRIOnx2.Sub9x2";
        jsriLabel4[SITE_2] = "PatJMPJSROnx2.Sub2_1x2";
        IntM expectedCount1;
        expectedCount1[SITE_1] = 186*2;  
        expectedCount1[SITE_2] = 164*2;
        IntM expectedCount2;
        expectedCount2[SITE_1] = 558*2;
        expectedCount2[SITE_2] = 456*2;
        IntM expectedCount3;
        expectedCount3[SITE_1] = 144*2;
        expectedCount3[SITE_2] = 551*2;
        IntM expectedCount4;
        expectedCount4[SITE_1] = 7062*2;
        expectedCount4[SITE_2] = 608*2;

        ResultsM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseAx2"), false, TM_NOTEST);
        CHECK(ResultsM == TM_NOTEST);
        if (ResultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        TIME.Wait(0.1);
        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        IntM JSRIPatCycle = 7*2;
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, JSRIPatCycle);
            if (cycleCounts != JSRIPatCycle) {
                cout << "JSRI Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << JSRIPatCycle << endl;
            }
        }
        
        if (RunTime.BreakpointActive("AfterJSRITest"))
            RunTime.Breakpoint("AfterJSRITest", StringS(
                    "After TestPattern(CPULoop CaseA HWMSONx2) prior to SetJSRIAddress()\n"));

        for (int i = 0; i < maxLoop; i++)
        {            
            IntM    expectedCycleCount;
            if (i == 0) {
                local_jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                local_jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                local_jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                local_jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(local_jsriLabel);     

            // advance back LOOP_CPU pattern loop sp JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TIME.Wait(0.1);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester()) CHECK(status == false);  

            if (IsOnTester()) {
                JSRIPatCycle += expectedCycleCount;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, JSRIPatCycle);
                if (cycleCounts != JSRIPatCycle) {
                    cout << "JSRI Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }

                // PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(CPULoop, HWMS On", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterJSRITest"))       
                RunTime.Breakpoint("AfterJSRITest", StringS(
                        "After SetJSRIAddress(), ReadCounter() burstJSRICaseAx2 HWMSOn\n"));
        }

        // Abort the CPU_LOOP pattern to make sure, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << " Testing StartPattern(PatSimpleOnx2) for transition"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(StringS("PatSimpleOnx2"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
               ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
               RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(ResultsM == TM_PASS);
        if (ResultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                       << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : "TM_TIMEOUT"))
                       << ".  Expected = " << TM_PASS << endl;
            }
        }

        if (IsOnTester()) {
            int expectedCycle = 139*2;
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, expectedCycle);
            if (cycleCounts != expectedCycle) {
                cout << "PatSimple Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << expectedCycle << endl;
            }
        }
        cout << "------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOn_CaseBx2) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------" << endl;
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            IntM    expectedCycleCount;
            if (i == 0) {
                local_jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                local_jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                local_jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                local_jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(local_jsriLabel);     
            ResultsM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOn_CaseBx2"), false, TM_PASS);
            CHECK(ResultsM == TM_PASS);
            if (ResultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                         << ".  Expected = TM_PASS Loopi = " << i << endl;
                }
            }

            if (IsOnTester()) {
                JSRIPatCycle = expectedCycleCount + 101*2;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, JSRIPatCycle);
                if (cycleCounts != JSRIPatCycle) {
                    cout << "JSRI Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }

                // PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(defer burst, HWMS On", cycleCounts, __LINE__);
            }

            if (RunTime.BreakpointActive("AfterJSRITest"))
                RunTime.Breakpoint("AfterJSRITest", StringS(
                        "After SetJSRIAddress() StartPattern(JSRIBurst_HWMSOn_CaseBx2)()\n"));
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << " Testing StartPattern(PatSimpleOnx2) for transition"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(StringS("PatSimpleOnx2"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
               ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
               RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(ResultsM == TM_PASS);
        if (ResultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                       << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : "TM_TIMEOUT"))
                       << ".  Expected = " << TM_PASS << endl;
            }
        }

        if (IsOnTester()) {
            int expectedCycle = 139*2;
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, expectedCycle);
            if (cycleCounts != expectedCycle) {
                cout << "PatSimple Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << expectedCycle << endl;
            }
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOff_CaseAx2) with Loop Pattern on CPU flag"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOff_CaseAx2"), false, TM_NOTEST);
        CHECK(ResultsM == TM_NOTEST);
        if (ResultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                               : ((ResultsM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                    : "TM_TIMEOUT")))
                    << ".  Expected = " << "TM_NOTEST" << endl;
            }
        }
        TIME.Wait(0.1);
        // ensure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  // in CPU loop
        if (IsOnTester()) CHECK(status == false);
        JSRICycles = 7*2;
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, JSRICycles);
            if (cycleCounts != JSRICycles) {
                cout << "JSRI_CaseA Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " << JSRICycles << endl;
            }
        }


        if (RunTime.BreakpointActive("AfterJSRITest"))       
            RunTime.Breakpoint("AfterJSRITest", StringS(
                       "After TestPattern(JSRIBurst_HWMSOff_CaseAx2) prior to SetJSRIAddress()\n"));
        for (int i = 0; i < maxLoop; i++)
        {
            // Set JSRI address
            DIGITAL.SetJSRIAddress(jsriLabelHWMSOff[i]);     

            // advance past LOOP_CPU pattern loop so JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);   // clear CPU flag                 
            TIME.Wait(0.1);
            // Ensure we are back in CPU loop again
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester())  CHECK(status == false);
            if (IsOnTester()) {
                JSRICycles += expectedCounts[i];
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(JSRICycles, cycleCounts);
                if (cycleCounts != JSRICycles) {
                    cout << "JSRI_CaseA Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRICycles << endl;
                }

                // PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(CPULoop, HWMS Off", cycleCounts, __LINE__);
            }

            if (RunTime.BreakpointActive("AfterJSRITest"))
                RunTime.Breakpoint("AfterJSRITest", StringS(
                           "After SetJSRIAddress() StartPattern(JSRIBurst_HWMSOff_CaseAx2)()\n"));
        }

        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << "Performing SetJSRI(JSRIBurst_HWMSOff_CaseBx2) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabelHWMSOff[i]);                     

            ResultsM = DIGITAL.TestPattern("JSRIBurst_HWMSOff_CaseBx2", false, TM_PASS);
            CHECK(ResultsM == TM_PASS);
            if (ResultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "loop = " << i << " Site " << *siteItr << " Pass/Fail status = "
                        << ((ResultsM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((ResultsM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((ResultsM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                        : "TM_TIMEOUT")))
                        << ".  Expected = " << "TM_PASS" << endl;
                }
            }

            if (IsOnTester()) {
                CHECK(status == false);
                JSRICycles = expectedCounts[i] + 101*2;
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(JSRICycles, cycleCounts);
                if (cycleCounts != JSRICycles) {
                    cout << "JSRI_CaseB HWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << JSRICycles << endl;
                }

                // PrintCounters("DIGITAL_CYCLE_COUNTER: SetJSRI(defer burst, HWMS Off", cycleCounts, __LINE__);
            }
            if (RunTime.BreakpointActive("AfterJSRITest"))
                RunTime.Breakpoint("AfterJSRITest", StringS("After SetJSRIAddress(), StartPattern(JSRIBurst_HWMSOff_CaseBx2)()\n"));
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS JMP/JSRI evX2 tests." << endl;
}

TEST(HWMSModLoopRPTTest) 
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;

    OpVar varFunc("EnaHWMSModLoopRPTCounter");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of HWMS Modify Loop/RPT Count tests" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("ModLoopRPTTest", "DCMask", "ACMask", "FmtLevels", "ModLoopRPTHWMS");
    CHECK(setupObjects.Valid());
    {
        utl_IPinML logIPins = UTL_GetInternalPinML(pins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        UTL::PatternSetup setup1("ModLoopRPTHWMS");
        CHECK(setup1.Valid());
        int patsetup_id = setup1.GetIdentifier();
        cout << endl << endl;
        if (IsOnTester())
            cout << "- Start of HWMS Modify LOOP/RPT Count Tests evX1- " << endl;
        else
            cout << "- Start of HWMS Modify LOOP/RPT Count Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;          

        DIGITAL.SetTimeout(2);
        BoolM flags;
        DigitalPatternStatusM status;
        TMResultM ResultsM;

        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() and ReadCounter() for PatLoopHWMSOn " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        Sites SaveSites = ActiveSites;
        // std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;
        const int orgCount = 101;
        const int loopCycles = 15;
        const int constPatLoopCycles = 8;
        const int constPatRptCycles = 22;
        const unsigned int patLoopCount = 1523; // loopCycles * orgCount + constPatLoopCycles;
        const unsigned int patRptCount  = 123;  // orgCount + constPatRptCycles;                       
        // Run original pattern and verify count


	EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol("PatLoopHWMSOn", EV_TI_PATTERN);
	PatternLV* genPatLVLoopOn = tipat->GetGenericPatternLVI();


        DIGITAL.StartPattern(StringS("PatLoopHWMSOn"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

  	 // check the segment lookup after modifying loop counts, same value all sites.
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLoopOn->GetPatternCount();
	     CHECK_EQUAL(patSimCount, patLoopCount);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);


        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopCount);
            if (cycleCounts != patLoopCount) {
                cout << "PatLoopHWMSOn Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        UnsignedM modCycleCount1(patLoopCount);
        for (int site=1; site <= 2; site++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopCounter(), WaitForPattern() in HWMS Mode for SITE_" << site << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

            RunTime.SetActiveSites((SITE)site);
            unsigned int modCount = orgCount + site * 100;
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOn.LOOP_LABEL", modCount);
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
            if (IsOnTester()) {
                UnsignedM cycleCounts;                
                modCycleCount1[(SITE)site] = loopCycles * modCount + constPatLoopCycles;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCycleCount1);
                if (cycleCounts != modCycleCount1) {
                    cout << "PatLoopHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCycleCount1 << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter() persite\n"));
            }
        }

	// The sgement lookup does not currently work if the counts are differnt per site and
	// and single value API is used to modify the values.  This test is commented out until
	// this issue is fixed or an error is given for calling ModifyLoopCount with a single value
	// for an HWMS pattern.

	/*
 	// check the segment lookup after modifying loop counts, different value per site. 
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLoopOn->GetPatternCount();
	     CHECK_EQUAL(patSimCount, modCycleCount1[(SITE)site]);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);
	*/



        // Update new count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopCounter(newCount), WaitForPattern() in HWMS Mode for AllSites with different count each site" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

            UnsignedM modCount(orgCount + test*100);
            modCount[SITE_2] = orgCount + test*100 + 100;
            UnsignedM modCyclesCount(loopCycles * modCount + constPatLoopCycles);
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOn.LOOP_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
	    
	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
		
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(newCount)\n"));
            }

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopCounter(origCount), WaitForPattern() in HWMS Mode for AllSites with different count each site for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOn.LOOP_LABEL", orgCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLoopCount );
                if (cycleCounts != patLoopCount) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLoopCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLoopCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
	    
        }
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern(), ReadCounter() for PatRPTHWMSOn" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	EVO_TIPattern *tipat3 = (EVO_TIPattern *)TR_FindSymbol("PatRPTHWMSOn", EV_TI_PATTERN);
	PatternLV* genPatLVRptOn = tipat3->GetGenericPatternLVI();

        // std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;
        // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatRPTHWMSOn"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patRptCount);
            if (cycleCounts != patRptCount) {
                cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count for each active site and run to verify
        UnsignedM modCyclesCount2(patRptCount);
        for (int site=1; site <= 2; site++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyRepeatCounter(), WaitForPattern() in HWMS Mode for SITE_" << site << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

            RunTime.SetActiveSites((SITE)site);
            unsigned int modCount = orgCount + site * 100;
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOn.RPT_LABEL", modCount);
            RunTime.SetActiveSites(SaveSites);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                modCyclesCount2[(SITE)site] = modCount + constPatRptCycles;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount2 );
                if (cycleCounts != modCyclesCount2) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << modCyclesCount2 << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter() per site\n"));
            } 
        }

	// The sgement lookup does not currently work if the counts are differnt per site and
	// and single value API is used to modify the values.  This test is commented out until
	// this issue is fixed or an error is given for calling ModifyRepeatCount with a single value
	// for an HWMS pattern.

	/*
 	// check the segment lookup after modifying loop counts, different value per site. 
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVRptOn->GetPatternCount();
	     CHECK_EQUAL(patSimCount, modCyclesCount2[(SITE)site]);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);
	*/



        // Update new count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyRepeatCounter(newCount), WaitForPattern() in HWMS Mode for AllSites with different count each site for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            UnsignedM modCount(orgCount + test*100);
            modCount[SITE_2] = orgCount + test*100 + 100;
            UnsignedM modCyclesCount(modCount + constPatRptCycles);
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOn.RPT_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount );
                if (cycleCounts != modCyclesCount) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter(newVal) for allSites\n"));
            }         

            // Restore back

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyRepeatCounter(orgCount), WaitForPattern() in HWMS Mode for AllSites with different count each site for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOn.RPT_LABEL", orgCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, patRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patRptCount );
                if (cycleCounts != patRptCount) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter(orgVal) for allSites\n"));
            }         

        }
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern(), ReadCounter() in for PatLoopHWMSOff" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("PatLoopHWMSOff", EV_TI_PATTERN);
	PatternLV* genPatLVLoopOff = tipat2->GetGenericPatternLVI();

        // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatLoopHWMSOff"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopCount);
            if (cycleCounts != patLoopCount) {
                cout << "PatLoopHWMSOff Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count and then run again to verify: note that for non HWMS, value need to be the same for all sites
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopCounter(), WaitForPattern() in Non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            UnsignedM modCount(orgCount + test*100);
            UnsignedM modCyclesCount(modCount * loopCycles + constPatLoopCycles);
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOff.LOOP_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter()\n"));
            }


            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopCounter(origCount), WaitForPattern() in non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOff.LOOP_LABEL", orgCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLoopCount );
                if (cycleCounts != patLoopCount) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLoopCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLoopCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);

        }



        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() ReadCounter() for PatRPTHWMSOff" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	EVO_TIPattern *tipat4 = (EVO_TIPattern *)TR_FindSymbol("PatRPTHWMSOff", EV_TI_PATTERN);
	PatternLV* genPatLVRptOff = tipat4->GetGenericPatternLVI();

       // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatRPTHWMSOff"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patRptCount);
            if (cycleCounts != patRptCount) {
                cout << "PatRPTHWMSOff Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }

        for (int test=0; test < 3; test++) {
            // Update new count and then run again to verify
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyRepeatCounter(), WaitForPattern() in Non-HWMS Mode for AllSites with same repeat count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

            UnsignedM modCount(orgCount + test*100);
            UnsignedM modCyclesCount(modCount + constPatRptCycles);
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOff.RPT_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount );
                if (cycleCounts != modCyclesCount) {
                    cout << "PatRPTHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter()\n"));
            }         


            // Restore back

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyRepeatCounter(orgCount), WaitForPattern() in Non-HWMS Mode for AllSites with same repeat count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOff.RPT_LABEL", orgCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, patRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patRptCount );
                if (cycleCounts != patRptCount) {
                    cout << "PatRPTHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter(orgVal) for allSites\n"));
            }         

        }


	// =================================================================================================================================
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() and ReadCounter() for PatLoopRptHWMSOn " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        SaveSites = ActiveSites;
        // std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;
        const int origLoopCount = 101;
	const int origRptCount = 40;
        const int origLoopCycles = 15 + origRptCount -1;
        const int constPatLoopRptCycles = 8;
        const unsigned int patLoopRptCount = constPatLoopRptCycles + origLoopCycles*origLoopCount;
        // Run original pattern and verify count


	EVO_TIPattern *tipat5 = (EVO_TIPattern *)TR_FindSymbol("PatLoopRptHWMSOn", EV_TI_PATTERN);
	PatternLV* genPatLVLoopRptOn = tipat5->GetGenericPatternLVI();


        DIGITAL.StartPattern(StringS("PatLoopRptHWMSOn"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

  	 // check the segment lookup after modifying loop counts, same value all sites.
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLoopRptOn->GetPatternCount();
	     CHECK_EQUAL(patSimCount, patLoopRptCount);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);


        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopRptCount);
            if (cycleCounts != patLoopRptCount) {
                cout << "PatLoopRptHWMSOn Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }


        // Update new loop and rpt count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopRptCounter(newCount), WaitForPattern() in HWMS Mode for AllSites with different count each site" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	    unsigned int loopCountValue = origLoopCount + test*40;
            UnsignedM modLoopCount(loopCountValue);
            modLoopCount[SITE_2] = origLoopCount + test*50 + 100;

	    unsigned int loopRptValue = origRptCount + test*60;
            UnsignedM modRptCount(loopRptValue);
            modRptCount[SITE_2] = origRptCount + test*70 + 100;

            UnsignedM modCyclesCount((15 + modRptCount -1) * modLoopCount + constPatLoopCycles);

            DIGITAL.ModifyLoopCounter("PatLoopRptHWMSOn.LOOP_LABEL", modLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLoopRptHWMSOn.RPT_LABEL", modRptCount);
            DIGITAL.StartPattern(StringS("PatLoopRptHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    
	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
		
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopRptHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(newCount)\n"));
            }

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopRptCounter(origCount), WaitForPattern() in HWMS Mode for AllSites with different count each site for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLoopRptHWMSOn.LOOP_LABEL", origLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLoopRptHWMSOn.RPT_LABEL", origRptCount);
            DIGITAL.StartPattern(StringS("PatLoopRptHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLoopRptCount );
                if (cycleCounts != patLoopRptCount) {
                    cout << "PatRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLoopRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLoopRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
	    
        }



	// =================================================================================================================================
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() and ReadCounter() for PatLoopRptHWMSOff " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        SaveSites = ActiveSites;
        // std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

	EVO_TIPattern *tipat6 = (EVO_TIPattern *)TR_FindSymbol("PatLoopRptHWMSOff", EV_TI_PATTERN);
	PatternLV* genPatLVLoopRptOff = tipat6->GetGenericPatternLVI();


        DIGITAL.StartPattern(StringS("PatLoopRptHWMSOff"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

  	 // check the segment lookup after modifying loop counts, same value all sites.
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLoopRptOff->GetPatternCount();
	     CHECK_EQUAL(patSimCount, patLoopRptCount);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);


        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopRptCount);
            if (cycleCounts != patLoopRptCount) {
                cout << "PatLoopRptHWMSOff Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }


        // Update new loop and rpt count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopRptCounter(newCount), WaitForPattern() in Non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	    unsigned int loopCountValue = origLoopCount + test*70;
            UnsignedM modLoopCount(loopCountValue);

	    unsigned int loopRptValue = origRptCount + test*80;
            UnsignedM modRptCount(loopRptValue);

            UnsignedM modCyclesCount((15 + modRptCount -1) * modLoopCount + constPatLoopCycles);

            DIGITAL.ModifyLoopCounter("PatLoopRptHWMSOff.LOOP_LABEL", modLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLoopRptHWMSOff.RPT_LABEL", modRptCount);
            DIGITAL.StartPattern(StringS("PatLoopRptHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    
	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
		
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopRptHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(newCount)\n"));
            }

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLoopRptCounter(origCount), WaitForPattern() in non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLoopRptHWMSOff.LOOP_LABEL", origLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLoopRptHWMSOff.RPT_LABEL", origRptCount);
            DIGITAL.StartPattern(StringS("PatLoopRptHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLoopRptCount );
                if (cycleCounts != patLoopRptCount) {
                    cout << "PatRPTHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLoopRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLoopRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLoopRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
	    
        }




	// =================================================================================================================================
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() and ReadCounter() for PatLCLoopRptHWMSOn " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        SaveSites = ActiveSites;
        // Run original pattern and verify count

        const int origLCValue = 100;
	const int origLCRptCount = 40;
        const int origLCLoopCycles = 15 + origLCRptCount -1;
        const int constLCPatCycles = 8;
        const unsigned int patLCLoopRptCount = constLCPatCycles + origLCLoopCycles*(origLCValue+1);


	EVO_TIPattern *tipat7 = (EVO_TIPattern *)TR_FindSymbol("PatLCLoopRptHWMSOn", EV_TI_PATTERN);
	PatternLV* genPatLVLCLoopRptOn = tipat7->GetGenericPatternLVI();


        DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOn"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

  	 // check the segment lookup after modifying loop counts, same value all sites.
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLCLoopRptOn->GetPatternCount();
	     CHECK_EQUAL(patSimCount, patLCLoopRptCount);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);


        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLCLoopRptCount);
            if (cycleCounts != patLCLoopRptCount) {
                cout << "PatLCLoopRptHWMSOn Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLCLoopRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After StartPattern()\n"));
        }


        // Update new loop and rpt count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLCLoopRptCounter(newCount), WaitForPattern() in HWMS Mode for AllSites with different count each site" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	    unsigned int loopCountValue = origLCValue + test*40;
            UnsignedM modLoopCount(loopCountValue);
            modLoopCount[SITE_2] = origLCValue + test*50 + 100;

	    unsigned int loopRptValue = origLCRptCount + test*60;
            UnsignedM modRptCount(loopRptValue);
            modRptCount[SITE_2] = origLCRptCount + test*70 + 100;

            UnsignedM modCyclesCount((15 + modRptCount -1) * (modLoopCount+1) + constLCPatCycles);

            DIGITAL.ModifyLoopCounter("PatLCLoopRptHWMSOn.LC_LABEL", modLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLCLoopRptHWMSOn.RPT_LABEL", modRptCount);
            DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    
	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLCLoopRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
		
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLCLoopRptHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After ModifyLCLoopCounter(newCount)\n"));
            }

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLCLoopRptCounter(origCount), WaitForPattern() in HWMS Mode for AllSites with different count each site for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLCLoopRptHWMSOn.LC_LABEL", origLCValue);
	    DIGITAL.ModifyRepeatCounter("PatLCLoopRptHWMSOn.RPT_LABEL", origLCRptCount);
            DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOn"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLCLoopRptCount );
                if (cycleCounts != patLCLoopRptCount) {
                    cout << "PatLCLoopRPTHWMSOn Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLCLoopRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After ModifyLCLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLCLoopRptOn->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLCLoopRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
	    
        }



	// =================================================================================================================================
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing StartPattern() and ReadCounter() for PatLCLoopRptHWMSOff " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        SaveSites = ActiveSites;
        // std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

	EVO_TIPattern *tipat8 = (EVO_TIPattern *)TR_FindSymbol("PatLCLoopRptHWMSOff", EV_TI_PATTERN);
	PatternLV* genPatLVLCLoopRptOff = tipat8->GetGenericPatternLVI();


        DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOff"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

  	 // check the segment lookup after modifying loop counts, same value all sites.
	 for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	     int site = *si;
	     EV_CURTP->SetDisplayableSite(site);
	     int patSimCount = genPatLVLCLoopRptOff->GetPatternCount();
	     CHECK_EQUAL(patSimCount, patLCLoopRptCount);
	 }
	 EV_CURTP->SetDisplayableSite(SITE_1);


        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLCLoopRptCount);
            if (cycleCounts != patLCLoopRptCount) {
                cout << "PatLCLoopRptHWMSOff Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLCLoopRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After StartPattern()\n"));
        }


        // Update new loop and rpt count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLCLoopRptCounter(newCount), WaitForPattern() in Non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

	    unsigned int loopCountValue = origLCValue + test*70;
            UnsignedM modLoopCount(loopCountValue);

	    unsigned int loopRptValue = origLCRptCount + test*80;
            UnsignedM modRptCount(loopRptValue);

            UnsignedM modCyclesCount((15 + modRptCount -1) * (modLoopCount +1) + constLCPatCycles);

            DIGITAL.ModifyLoopCounter("PatLCLoopRptHWMSOff.LC_LABEL", modLoopCount);
	    DIGITAL.ModifyRepeatCounter("PatLCLoopRptHWMSOff.RPT_LABEL", modRptCount);
            DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

	    
	    // check the segment lookup after modifying loop counts, different value per site.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLCLoopRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, modCyclesCount[(SITE)site]);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
		
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLCLoopRptHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After ModifyLCLoopCounter(newCount)\n"));
            }

            std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "Performing ModifyLCLoopRptCounter(origCount), WaitForPattern() in non-HWMS Mode for AllSites with same loop count for Test#" << test << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            DIGITAL.ModifyLoopCounter("PatLCLoopRptHWMSOff.LC_LABEL", origLCValue);
	    DIGITAL.ModifyRepeatCounter("PatLCLoopRptHWMSOff.RPT_LABEL", origLCRptCount);
            DIGITAL.StartPattern(StringS("PatLCLoopRptHWMSOff"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, patLCLoopRptCount );
                if (cycleCounts != patLCLoopRptCount) {
                    cout << "PatLCLoopRPTHWMSOff Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << patLCLoopRptCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLCLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLCLoopRptCountTest", StringS("After ModifyLCLoopCounter(oregCount)\n"));
            }

	    // check the segment lookup after modifying loop counts, same value all sites.
	    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
		int site = *si;
		EV_CURTP->SetDisplayableSite(site);
		int patSimCount = genPatLVLCLoopRptOff->GetPatternCount();
		CHECK_EQUAL(patSimCount, patLCLoopRptCount);
	    }
	    EV_CURTP->SetDisplayableSite(SITE_1);
	    
        }


        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap(TRUE);
    cout << endl << "End of XS ModifyLoopRPTCounter evX1 tests." << endl;
}



TEST(HWMSModLoopRPTTest_X2) 
{
    if ((DBDone == false) || (BasicFuncGood == false))
        return;

    OpVar varFunc("EnaHWMSModLoopRPTCounter_evX2");
    if (varFunc.Valid() && (varFunc.GetContent().GetBoolValue() == false))
        return; 

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of HWMS Modify Loop/RPT Count Tests in evX2 Mode" << endl;
    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("ModLoopRPTTest_X2", "DCMask", "ACMask", "FmtLevels", "ModLoopRPTHWMS_X2");
    CHECK(setupObjects.Valid());
    {
        utl_IPinML logIPins = UTL_GetInternalPinML(pins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        UTL::PatternSetup setup1("ModLoopRPTHWMS_X2");
        CHECK(setup1.Valid());
        int patsetup_id = setup1.GetIdentifier();
        cout << endl << endl;
        if (IsOnTester())
            cout << "- Start of HWMS Modify LOOP/RPT Count Tests evX2- " << endl;
        else
            cout << "- Start of HWMS Modify LOOP/RPT Count Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;          

        DIGITAL.SetTimeout(2);
        BoolM flags;
        DigitalPatternStatusM status;
        TMResultM ResultsM;

        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing ModifyLoopCounter(), WaitForPattern() in evX2 HWMS Mode " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

        //std::cout << "Number of Sites = " << ActiveSites.GetNumSites() << std::endl;
        const int orgCount = 101;
        const int loopCycles = 15;
        const int constPatLoopCycles = 8;
        const int constPatRptCycles = 22;
        const unsigned int patLoopCount = 3046; // (loopCycles * orgCount + constPatLoopCycles)*2;
        const unsigned int patRptCount  = 246;  // (orgCount + constPatRptCycles)*2;                       
        // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatLoopHWMSOnx2"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopCount);
            if (cycleCounts != patLoopCount) {
                cout << "PatLoopHWMSOnx2 Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            UnsignedM modCount(orgCount + test*100);
            modCount[SITE_2] = orgCount + test*100 + 100;
            UnsignedM modCyclesCount((loopCycles * modCount + constPatLoopCycles)*2);
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOnx2.LOOP_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOnx2"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
            if (IsOnTester()) {
                UnsignedM cycleCounts;

                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopHWMSOnx2 Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter()\n"));
            }
        }


        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing ModifyRepeatCounter(), WaitForPattern() in evX2 HWMS Mode" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

        // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatRPTHWMSOnx2"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patRptCount);
            if (cycleCounts != patRptCount) {
                cout << "PatRPTHWMSOnx2 Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            UnsignedM modCount(orgCount + test*100);
            modCount[SITE_2] = orgCount + test*100 + 100;
            UnsignedM modCyclesCount((modCount + constPatRptCycles)*2);
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOnx2.RPT_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOnx2"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount );
                if (cycleCounts != modCyclesCount) {
                    cout << "PatRPTHWMSOnx2 Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter()\n"));
            }         
        }
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing ModifyLoopCounter(), WaitForPattern() in evX2 Non-HWMS Mode" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

        // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatLoopHWMSOffx2"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patLoopCount);
            if (cycleCounts != patLoopCount) {
                cout << "PatLoopHWMSOffx2 Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patLoopCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count and then run again to verify
        for (int test=1; test <= 3; test++) {
            UnsignedM modCount(orgCount + test*100);
            UnsignedM modCyclesCount((modCount * loopCycles + constPatLoopCycles)*2);
            DIGITAL.ModifyLoopCounter("PatLoopHWMSOffx2.LOOP_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatLoopHWMSOffx2"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount);
                if (cycleCounts != modCyclesCount) {
                    cout << "PatLoopHWMSOffx2 Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " <<  modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyLoopCounter()\n"));
            }
        }


        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "Performing ModifyRepeatCounter(), WaitForPattern() in evX2 Non-HWMS Mode" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

       // Run original pattern and verify count
        DIGITAL.StartPattern(StringS("PatRPTHWMSOffx2"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            UnsignedM cycleCounts;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
            CHECK_EQUAL(cycleCounts, patRptCount);
            if (cycleCounts != patRptCount) {
                cout << "PatRPTHWMSOffx2 Burst (TestPattern) cycle count = "
                       << cycleCounts;
                cout << ".  Expected = " <<  patRptCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
            RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After StartPattern()\n"));
        }
        // Update new count and then run again to verify
        for (int test = 1; test <= 3; test++) {
            UnsignedM modCount(orgCount + test*100);
            UnsignedM modCyclesCount((modCount + constPatRptCycles)*2);
            DIGITAL.ModifyRepeatCounter("PatRPTHWMSOffx2.RPT_LABEL", modCount);
            DIGITAL.StartPattern(StringS("PatRPTHWMSOffx2"));
            DIGITAL.WaitForPattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);
            if (IsOnTester()) {
                UnsignedM cycleCounts;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounts, 1);
                CHECK_EQUAL(cycleCounts, modCyclesCount );
                if (cycleCounts != modCyclesCount) {
                    cout << "PatRPTHWMSOffx2 Burst (TestPattern) cycle count = "
                           << cycleCounts;
                    cout << ".  Expected = " << modCyclesCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterModifyLoopRptCountTest")) {
                RunTime.Breakpoint("AfterModifyLoopRptCountTest", StringS("After ModifyRepeatCounter()\n"));
            }         
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap(TRUE);
    cout << endl << "End of XS ModifyLoopRPTCounter evX2 tests." << endl;
}

