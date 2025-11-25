////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      HSIBurstTestEUTLIB.cpp
//
// Description:
//      Engineering unit test for testing HSI PatternBurst operations
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                
#include <UTLErrorHandlerSA.hxx>
#include <unit_test/LtxUtso.h>

#define TEST_BURST 1
#define TEST_NEGATIVE 1
#define TEST_KEEPALIVE 1
#define TEST_DATALOG 1

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}


#if TEST_BURST

TEST(HSITestBurst)
{
    cout << endl << "Start of HSI Burst tests" << endl << endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML AllSerdesPins("AllSerdesPins");
	PinML AllGXPins("AllGXPins");                               

	SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
	DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);
	TMResultM resultM;
#ifdef  TEST_NEGATIVE
        cout << "-------------------------------" << endl;
        cout << "  Performing Negative Test for TestPattern(), StartPattern() and ExecutePattern() with invalid parameters" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1a"));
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
        cout << "  Performing TestPattern(Pat1)" << endl;
        cout << "-------------------------------" << endl;
	
        resultM = DIGITAL.TestPattern(StringS("Pat1"));
        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1)\n"));

        // Simple TestPattern of a pattern with starting label 
	// Pattern Label is not supported yet. - Mahesh revisit
        /*cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1.Label)" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Pat1.Start"));
        resultM = DIGITAL.TestPattern(StringS("Pat1.Start"), true, UTL_VOID);
        resultM = DIGITAL.TestPattern(StringS("Pat1.Start"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1.Label1)\n"));*/ 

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3)\n")); 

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

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5) with PatternRow"   << endl;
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th5)\n")); 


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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th1)\n")); 


        // Simple ExecutePattern of a pattern
        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1)"   << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1"));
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1)\n")); 


        // Simple ExecutePattern of a pattern label
	// Pattern Label is not supported yet. - Mahesh revisit
        /*cout << "---------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1.label)"   << endl;
        cout << "---------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1.Start"));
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1.Start)\n")); */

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th2)\n")); 


        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.WaitForPattern(); 
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2)/WaitForPattern\n")); 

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2)/WaitForPatternResult\n")); 


        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), Abort Pattern()"   << endl;
        cout << "-------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2)/AbortPattern\n")); 


        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat2), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Pat2"));
        DIGITAL.WaitForPattern(); 
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat2)/WaitForPattern\n")); 

	// Pattern Label is not supported yet. - Mahesh revisit
        /*cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat2.Start), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Pat2.Start"));
        DIGITAL.WaitForPattern(); 
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat2.Start)/WaitForPattern\n")); */

	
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3, IgnoreCount)\n")); 

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3, IgnoreCount)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat3, IgnoreCount)\n")); 
	    
	    
	// Pattern Label is not supported yet. - Mahesh revisit

        /*cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3.Start, IgnoreCount)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Pat3.Start"), DigitalBurstModes(ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat3.Start, IgnoreCount)\n")); */


        cout << "---------------------------------------------" << endl;
        cout << "  Performing Set/GetJSRIAddress test"          << endl;
        cout << "---------------------------------------------" << endl;
	StringM LabelSet("Pat3.Start");
	DIGITAL.SetJSRIAddress("Pat3.Start");    // No action 
	DIGITAL.GetJSRIAddress();
	
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After Set/GetJSRIAddress test\n")); 

        SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT);
        DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap();
    cout << endl << "End of HSI Burst tests" << endl;
}
#endif
#if TEST_KEEPALIVE

TEST(HSIKeepAliveTest)
{
    cout << endl << endl << "Start of HSI Keep Alive Test" << endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup2");
    CHECK(setupObjects.Valid());
    {
        PinML AllSerdesPins("AllSerdesPins");
	PinML AllGXPins("AllGXPins");                               

	SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
	DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);
	TMResultM resultM;

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing KeepAlive Test" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
	Pattern KAPat = DIGITAL.GetActiveKeepAlivePattern();
	//CHECK(KAPat.GetName() == "PatKap"); // Mahesh revisit
	DigitalPatternStatusM status;
	DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
	CHECK(status == DIGITAL_PATTERN_KAP);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After Keep Alive)\n")); 	
	
	DIGITAL.ClearActiveKeepAlivePattern();
	SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT);
	DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap();
    cout << endl << "End of HSI Keep Alive Test" << endl;
}
#endif

#if TEST_DATALOG

TEST(HSITestDatalog)
{
    cout << endl << "Start of HSI Datalog tests" << endl << endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML AllSerdesPins("AllSerdesPins");
	PinML AllGXPins("AllGXPins");                               

	SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
	DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);
	TMResultM resultM;

        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "--------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 100), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
	CHECK_EQUAL(1, numPatInfoRecs);
	
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    CHECK(patternInfo.Result[*siteItr] == TM_PASS);
	    CHECK(patternInfo.NumRecords[*siteItr] == 1);
	    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
	    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat1");
	    CHECK_EQUAL(539, patternInfo.SourceLine[*siteItr][0]);
	}
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN\n")); 

        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "--------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th1"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 100), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    CHECK_EQUAL(1, patternPinInfo.NumRecords[*siteItr]);
	}
   }
}
#endif
