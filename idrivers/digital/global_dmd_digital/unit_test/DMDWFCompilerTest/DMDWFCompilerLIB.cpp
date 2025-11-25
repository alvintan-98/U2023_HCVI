////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank D Nguyen
// Module:      DMDWFCompilerLIB.cpp
//
// Description:
//      Hardware unit test for testing Diamond waveform compiler operations.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <unit_test/LtxUtso.h>

static StringS ActiveBurst;

// ***************************************************************************** 

TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern(ActiveBurst);
}


// ***************************************************************************** 

TMResultM SearchPat (const PinML             test_pins,               // pins to be searched
                     const StringS           burst_name,              // name of the pattern burst, used during the search
                     DigitalSearchStatusM    expected_search_status,  // expected status of the search
                     const Parameter         search_param,            // the param to be searched
                     const Parameter         target_param,            // the target search value
		     DigitalSearchAlgorithmS search_algorith)         // the search algorith

{
    TMResultM test_result = TM_PASS;
    TMResultM search_result = TM_PASS;
    
    ActiveBurst = burst_name;
    CallbackFunction CB (ExecBurst);

    Axis axis_obj = CreateAxis ("search_pat_search_obj");
    if (axis_obj != UTL_VOID) {

        axis_obj.SetNumberOfSteps (50);
        axis_obj.SetParameter (search_param);
        Expression target_expr = target_param.GetExpression (PARAM_SELECTED);
        Expression search_window_expr ("tswin");
        FloatM start = (target_expr.GetFloatValue ()) - (search_window_expr.GetFloatValue ());
        FloatM stop  = (target_expr.GetFloatValue ()) + (search_window_expr.GetFloatValue ());
        axis_obj.SetStartValue (start);
        axis_obj.SetStopValue (stop);

        DigitalSearchStatusM search_status = DIGITAL.ExecuteSearch (test_pins, axis_obj, burst_name, search_algorith);
        
        if (!(SYS.TesterSimulated())) {
            search_result = DLOG.Value (search_status, expected_search_status, expected_search_status, UTL_VOID, "Expected Search Status");
            test_result = DLOG.AccumulateResults(test_result, search_result);
        }

        if (expected_search_status == DIGITAL_SEARCH_SUCCESSFUL) {
            FloatM1D search_result_value (test_pins.GetNumPins(), UTL_VOID);
            FloatM1D search_sim_value (test_pins.GetNumPins(), target_expr.GetFloatValue ());
            DIGITAL.ReadSearchResult (search_result_value, search_sim_value);
            Expression ts_guard_band_expr ("tsguardband");
            FloatM1D min_limit (test_pins.GetNumPins(), (target_expr.GetFloatValue ()) - (ts_guard_band_expr.GetFloatValue ()));
            FloatM1D max_limit (test_pins.GetNumPins(), (target_expr.GetFloatValue ()) + (ts_guard_band_expr.GetFloatValue ()));
            search_result = DLOG.Value (test_pins, search_result_value, min_limit, max_limit, "s");
            test_result = DLOG.AccumulateResults(test_result, search_result);
        }
    }
    else {
        DLOG.Text ("Can not create Axis object.");
        test_result = TM_FAIL;
    }

    return test_result;
}

// ***************************************************************************** 

void CallBreakpoint (const StringS BreakName, const StringS Message, TMResultM Results)
{
    if (RunTime.BreakpointActive (BreakName)) {
        StringS BreakString = BreakName;
        BreakString += ", ";
        BreakString += Message;
        BreakString += ", Results: \n";
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff2[8192];
            sprintf (buff2, "Site[%d]: = %s\n", *s1, (Results[*s1] == TM_PASS) ? "TM_PASS" : (Results[*s1] == TM_FAIL) ? "TM_FAIL" : "Unknown ??");
            BreakString += buff2;
        }
        RunTime.Breakpoint (BreakName, BreakString);
    }
}

// ***************************************************************************** 

TEST (Test01_Compress_Direction_01LHX) 
{
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq01_Compress_Direction");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

    DIGITAL.SetInvalidFloatValue (-1.0);

    StringS pat_name ("Thr01_Compress_Direction");

    DLOG.Text ("Func01_Compress_Direction");
    TMResultM test_result = DIGITAL.TestPattern (pat_name, true);
    DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), test_result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS); 
    CallBreakpoint ("BreakPoint1", "Func01_Compress_Direction", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    // Begin of modified search pin list
    //   For tests 15, and 16 there are non-toggling pins in the pattern.
    //   Those pin are removed from the search, as they are the drive only pins
    //   on the vectors using "WFT04". Hence they do not contain a strobe which
    //   can be varied to find the edge.
    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids - P24 - P25 - P26", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids - P24 - P25 - P26", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    // End of modified search pin list

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
    // eot
}


// ***************************************************************************** 

TEST (Test02_Compress_Direction_01LHX) 
{
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq02_Compress_Direction");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

    StringS pat_name ("Thr02_Compress_Direction");

    DLOG.Text ("Func02_Compress_Direction");
    TMResultM test_result = DIGITAL.TestPattern (pat_name);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
}


// ***************************************************************************** 

TEST (Test03_Compress_Data_01_LHX) 
{
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq01_Compress_Data");
    if (setupObjects.Valid()) {

    StringS pat_name ("Thr01_Compress_Data");

    DLOG.Text ("Func01_Compress_Data");
    TMResultM test_result = DIGITAL.TestPattern (pat_name);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    // Begin of modified search pin list
    //   For tests 15, and 16 there are non-toggling pins in the pattern.
    //   Those pin are removed from the search, as they are the drive only pins
    //   on the vectors using "WFT04". Hence they do not contain a strobe which
    //   can be varied to find the edge.
    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids - P24 - P25 - P26", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids - P24 - P25 - P26", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    // End of modified search pin list

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
}


// ***************************************************************************** 

TEST (Test04_Compress_Data_01_LHX) 
{
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq02_Compress_Data");
    CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

    StringS pat_name ("Thr02_Compress_Data");

    DLOG.Text ("Func02_Compress_Data");
    TMResultM test_result = DIGITAL.TestPattern (pat_name);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
}


// ***************************************************************************** 

TEST (Test05_Compress_Mix_01LHX_01_LHX) 
{
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq01_Compress_Mix");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

    StringS pat_name ("Thr01_Compress_Mix");

    DLOG.Text ("Func01_Compress_Mix");
    TMResultM test_result = DIGITAL.TestPattern (pat_name);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
}


// ***************************************************************************** 

TEST (Test06_Compress_Mix_01LHX_01_LHX) 
{
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0","ACMask","DCMask","FuncLevels","Seq02_Compress_Mix");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

    StringS pat_name ("Thr02_Compress_Mix");

    DLOG.Text ("Func02_Compress_Mix");
    TMResultM test_result = DIGITAL.TestPattern (pat_name);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("01 - WFT01_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t10"), Parameter("t05"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "01 - WFT01_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("02 - WFT01_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t10"), Parameter("t15"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "02 - WFT01_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("03 - WFT01_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t35"), Parameter("t30"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "03 - WFT01_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("04 - WFT01_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t35"), Parameter("t40"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "04 - WFT01_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("05 - WFT02_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t60"), Parameter("t55"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "05 - WFT02_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("06 - WFT02_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t60"), Parameter("t65"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "06 - WFT02_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("07 - WFT02_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, Parameter("t85"), Parameter("t80"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "07 - WFT02_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("08 - WFT02_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, Parameter("t85"), Parameter("t90"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "08 - WFT02_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("09 - WFT03_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t105"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "09 - WFT03_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("10 - WFT03_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t110"), Parameter("t115"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "10 - WFT03_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("11 - WFT03_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t130"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "11 - WFT03_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("12 - WFT03_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t135"), Parameter("t140"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "12 - WFT03_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("13 - WFT04_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t155"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "13 - WFT04_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("14 - WFT04_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t160"), Parameter("t165"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "14 - WFT04_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("15 - WFT04_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t180"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "15 - WFT04_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("16 - WFT04_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t185"), Parameter("t190"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "16 - WFT04_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("17 - WFT05_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t205"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "17 - WFT05_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("18 - WFT05_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t210"), Parameter("t215"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "18 - WFT05_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("19 - WFT05_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t230"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "19 - WFT05_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("20 - WFT05_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t235"), Parameter("t240"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "20 - WFT05_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("21 - WFT06_Outs_Leading");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t255"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "21 - WFT06_Outs_Leading", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("22 - WFT06_Outs_Trailing");
    test_result = SearchPat ("AllOuts", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t260"), Parameter("t265"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "22 - WFT06_Outs_Trailing", test_result);
    CHECK (test_result == TM_PASS);

    DLOG.Text ("23 - WFT06_Bids_Leading");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t280"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CallBreakpoint ("BreakPoint1", "23 - WFT06_Bids_Leading", test_result);
    CHECK (test_result == TM_PASS);
    
    DLOG.Text ("24 - WFT06_Bids_Trailing");
    test_result = SearchPat ("AllBids", pat_name, DIGITAL_SEARCH_SUCCESSFUL, Parameter("t285"), Parameter("t290"), DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CallBreakpoint ("BreakPoint1", "24 - WFT06_Bids_Trailing", test_result);
    CHECK (test_result == TM_PASS);
    }
}

