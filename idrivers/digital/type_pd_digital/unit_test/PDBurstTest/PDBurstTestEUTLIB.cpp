////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      PDBurstTestEUTLIB.cpp
//
// Description:
//      Engineering unit test for testing PD PatternBurst operations
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                
#include "dev/UTLDriverManager.h" 
#include <UTLErrorHandlerSA.hxx>
#include "core/testerbus/manager/TesterBusIf.h"
#include <unit_test/LtxUtso.h>
#include <UTL_ModelInterface.h>


#define TEST_FAIL_FLAG                      1  
#define TEST_NEGATIVE                       1
#define TEST_BURST                          1
#define TEST_FLAGS                          1
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE   1
#define TEST_FAIL_LOG                       1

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

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

bool isGcov()
{
    static const char *do_gcov = getenv("DO_GCOV");
    return do_gcov != 0;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}



#if TEST_BURST
#include "support_lib/pd_digital/burst/PD_PatternExec.h"

TEST(PDBurstTest)
{
    cout << endl << endl << "Start of PD Burst tests" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        PinML pins("AllPins");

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

         // Simple TestPattern of a pattern burst
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Th1)" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1"));
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, (TMResultM)UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1)\n"));


        // Simple TestPattern of a pattern
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1e)" << endl;
        cout << "-------------------------------" << endl;
	
        resultM = DIGITAL.TestPattern(StringS("Pat1e"));
        resultM = DIGITAL.TestPattern(StringS("Pat1e"), true, UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Pat1e"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1e)\n"));

        // Simple TestPattern of a pattern with starting label
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1e.Label1)" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Pat1e.Label_1"));
        resultM = DIGITAL.TestPattern(StringS("Pat1e.Label_1"), true, UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Pat1e.Label_1"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1e.Label1)\n"));

        // TestPattern of a pattern burst with PatternRow 0 & StopOnCount 30k
        cout << "-------------------------------------------------------------"  << endl;
        cout << "  Performing TestPattern(Th2) with PatternRow & StopOnCount"    << endl;
        cout << "-------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2)\n"));

 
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
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }


        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th4) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th4"), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, IgnoreCount)"   << endl;
        cout << "--------------------------------------------" << endl;

        int ignoreCount = 40; 
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(ignoreCount), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }


        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3e, IgnoreCount)"  << endl;
        cout << "--------------------------------------------" << endl;

        ignoreCount = 40;
        resultM = DIGITAL.TestPattern(StringS("Pat3e"), DigitalBurstModes(ignoreCount), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }


        // Simple ExecutePattern of a pattern burst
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
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // Simple ExecutePattern of a pattern
        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1e)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1e"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // Simple ExecutePattern of a pattern label
        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1e.Label_1)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1e.Label_1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // ExecutePattern of a pattern burst with PatternRow 0 & StopOnCount 30k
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
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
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
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), Abort Pattern()"   << endl;
        cout << "-------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat2e), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Pat2e"));
        DIGITAL.WaitForPattern(); 
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);


        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat2e.Pat2e), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Pat2e.Pat2e"));
        DIGITAL.WaitForPattern(); 
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
	
        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3, IgnoreCount)"   << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3e, IgnoreCount)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 33;
        DIGITAL.StartPattern(StringS("Pat3e"), DigitalBurstModes(ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3e.Pat3e, IgnoreCount)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 33;
        DIGITAL.StartPattern(StringS("Pat3e.Pat3e"), DigitalBurstModes(ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("DIGPat400");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
	
        FILE *fp;

        fp = fopen("DIGPat400.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing PD_PatternExecMgr::getInstance()->getPatternExec(DIGPat400).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        unsigned int burstID = UTLBurstExecSupport::GetActiveBurstId();
        PD_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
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
	
        StringM jsrLabel;
        jsrLabel[SITE_1] = "PatCheckErr_7.site1";
        jsrLabel[SITE_2] = "PatCheckErr_7.site2";
        jsrLabel[SITE_3] = "PatCheckErr_7.site3";
        jsrLabel[SITE_4] = "PatCheckErr_7.site4";
        
        DIGITAL.SetJSRIAddress(jsrLabel); // Expect error different labels per site
        DIGITAL.TestPattern("PatCheckErr_7"); // Expect extended validation error message


        // Restore Extended Validation mode
        EV_CURTP->SetExtendedValidationMode(savedExtendedValidationMode);
        UTL_DRIVER_MANAGER::SetExtendedValidation(savedExtendedValidationMode);

#endif // TEST_NEGATIVE

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CheckJmpCacheBurst) with same JMP instruction from different pattern burst  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckJmpCacheBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CeheckJmpOutOfBurst) JMP out of burst  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckJmpOutOfBurst");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CeheckJmpOutOfPat) JMP out of pattern  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckJmpOutOfPat");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CheckInvalidLastVector)  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckInvalidLastVector");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);


        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CheckInvalidLastVectorJSR)  " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern("CheckInvalidLastVectorJSR");
        TIME.Wait(1.0);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);


        fp = fopen("CheckJmpCacheBurst.txt", "w");
        cout << "-------------------------------" << endl;
        cout << "  Performing PD_PatternExecMgr::getInstance()->getPatternExec(CheckJmpCacheBurst).debugDump()" << endl;
        cout << "-------------------------------" << endl;
        burstID = UTLBurstExecSupport::GetActiveBurstId();
        PD_PatternExecMgr::getInstance()->getPatternExec(burstID).debugDump(fp, 0);
        fclose(fp);

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): test for valid label" << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetJSRIAddress(StringS("DIGPat400.JsrLabel1")); // Expect no error message
        DIGITAL.TestPattern("DIGPat400"); // Expect no error message


#if TEST_NEGATIVE 
        cout << "-------------------------------" << endl;
        cout << "  Performing Invalid JumpBurst TestPattern(LacakCyclesBurst)  with invalid JMP instruction " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("LackCyclesBurst");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(LacakCyclesRow) row 2 has only 8 cycles " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("LackCyclesRow");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(LacakVecsRow) row 2 has only 6 vectors " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("LackVecsRow");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(PatCheckErr_3) lack cycles 1 row " << endl;
        cout << "-------------------------------" << endl;
        TIME.Wait(1.0);
        DIGITAL.TestPattern("PatCheckErr_4");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);        
#endif    


        if (isGcov()) {
            EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("DIGSetup1");
            CHECK(patsetup != NULL);
            EV_Pgid patPins = patsetup-> GetPatSetupPatternPgid();
            // execute the tester resource report
            
            boolean trStatus = patsetup->GetCompileInfo(patPins);
            CHECK(trStatus == TRUE);
            
            UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -1, 0);
            UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, 0, 0);
        }


   }
    ev_RunTime.Zap();
    cout << "End of PD Burst tests" << endl;
}

#endif


#if TEST_FLAGS
TEST(PDFlagsCountersTest)
{
    cout << endl << "Start of PD Flags and Counters tests" << endl;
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
 
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, flags); // illegal to set CPU flag true on any site 
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_FAIL, false); // invalid flag type - FAIL flag is read-only
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, true); // illegal to set CPU flag true
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_FAIL, true); // invalid flag type        
        DIGITAL.ReadFlag(pins[0], DIGITAL_FLAG_F1, flags, UTL_VOID); // invalid flag type - only FAIL Flag supported for this API
        DIGITAL.ReadFlag(DIGITAL_FLAG_TA0, flags, UTL_VOID); // invalid flag type
        UnsignedM cycs;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, cycs, UTL_VOID);  // invalid counter type
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, UnsignedM(0));   // invalid counter type returns sim value
        DIGITAL.ReadCounter(pins, DIGITAL_COUNTER_CA, counts, UnsignedM(0));   // invalid counter type returns sim value
        DIGITAL.ReadCounter(pins, DIGITAL_COUNTER_CA, counts, UTL_VOID);  // invalid counter type
 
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
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, 2);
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
    cout << "End of PD Flags tests" << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE

TEST(PDNonContiguousBurstWithKeepAliveTest)
{
    cout << endl << endl << "Start of PD Non Contiguous Burst tests" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(1);

        TMResultM resultM;

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th16) Non-contiguous Burst with KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKape"));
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

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th16) Non-contiguous Burst with invalid KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapErr"));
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

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(PatStopKa) with no active KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.ExecutePattern(StringS("PatStopKa"));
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

        ev_RunTime.Zap();

        cout << endl << "End of PD Non Contiguous Burst tests."
                << endl;
    }
}

#endif

#if TEST_FAIL_LOG

TEST(PDFailLogTest)
{
    cout << endl << endl << "Start of PD Fail Log tests"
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

        // testing unsupported APIs for error handling
        cout << "-------------------------------------" << endl;
        cout << "  Testing invalid CaptureFailCycles() calls with invalid Pattern name"     << endl;
        cout << "-------------------------------------" << endl;
        StringS pat("Pat4.Pat4Bad");
        DIGITAL.CaptureFailCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);

        cout << "-------------------------------------" << endl;
        cout << "  Testing invalid CaptureFailCycles() calls with invalid pins"     << endl;
        cout << "-------------------------------------" << endl;
        StringS pat1("Pat1e");
        DigitalPackedFailsStruct dataByCycle = DIGITAL.CaptureFailCycles(logPins, pat1, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DigitalPackedFailsStruct dataByPin = DIGITAL.CaptureAllCycles(logPins, pat1, 1, DIGITAL_PACK_BY_PINS, 1, 8);

        // testing unsupported APIs for error handling
        cout << "-------------------------------------" << endl;
        cout << "  Testing invalid CaptureDomainFailCycles() calls with invalid Pattern name"     << endl;
        cout << "-------------------------------------" << endl;
        DIGITAL.CaptureDomainFailCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllDomainCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);

        cout << "-------------------------------------" << endl;
        cout << "  Testing invalid CaptureDomainFailCycles() calls with invalid pins"     << endl;
        cout << "-------------------------------------" << endl;
        DigitalPackedFailsStructArray dataByCycleArr = DIGITAL.CaptureDomainFailCycles(logPins, pat1, 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DigitalPackedFailsStructArray dataByPinArr = DIGITAL.CaptureAllDomainCycles(logPins, pat1, 1, DIGITAL_PACK_BY_PINS, 1, 8);


         // validate single pattern with legal start label and stop label with offset
        StringS b1 = "Th1";
        CHECK(b1.Valid());
        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1), CaptureFailCycles(), CaptureAllCycles()" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(b1);
        PinML outPins ("OutPins1");
        dataByCycle = DIGITAL.CaptureFailCycles(outPins, pat1, 10, DIGITAL_PACK_BY_CYCLE, 1, 6000);
        dataByPin = DIGITAL.CaptureFailCycles(outPins, pat1, 10, DIGITAL_PACK_BY_PINS, 1, 6000);

        dataByCycle = DIGITAL.CaptureAllCycles(outPins, pat1, 10, DIGITAL_PACK_BY_CYCLE, 100, 8000);
        dataByPin = DIGITAL.CaptureAllCycles(outPins, pat1, 10, DIGITAL_PACK_BY_PINS, 100, 8000);

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureDomainFailCycles(), CaptureDomainAllCycles()" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(b1);
        dataByCycleArr = DIGITAL.CaptureDomainFailCycles(outPins, pat1, 10, DIGITAL_PACK_BY_CYCLE, 1, 6000);
        dataByPinArr = DIGITAL.CaptureDomainFailCycles(outPins, pat1, 10, DIGITAL_PACK_BY_PINS, 1, 6000);

        dataByCycleArr = DIGITAL.CaptureAllDomainCycles(outPins, pat1, 10, DIGITAL_PACK_BY_CYCLE, 100, 8000);
        dataByPinArr = DIGITAL.CaptureAllDomainCycles(outPins, pat1, 10, DIGITAL_PACK_BY_PINS, 100, 8000);

    }
    ev_RunTime.Zap();
    cout << "End of PD Fail Log tests" << endl << endl;
}

#endif













