// *************************************************************************************
//  Module      : FuncTest.cpp
//  Description : Functional test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "FuncTest.h"

namespace LTXC 
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::FuncTest)

    TM_RETURN FuncTest::Execute()
    {
        return (FuncTest::Execute(0));
    }

    TM_RETURN FuncTest::Execute(IntS phase)
    {
        StringS   error_message;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (ExecuteSitesSerially || phase == 0) { // If phase = 0 or ExecuteSitesSerially execute as non concurrent
            if (phase == 0 || phase == 3) {       // Only execute phase 3 if in a concurrent test 
                Sites SavedSites = ActiveSites;
                SiteIter site_iter = SavedSites.Begin();
                for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                    if (ExecuteSitesSerially)
                        RunTime.SetActiveSites(site_iter.GetValue());
                    if (pattern_setup.Valid())
                        pattern_setup.SetActivePins(TestPins);
                    local_result = SetupPhase();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    DIGITAL.StartPattern(TestPatterns, !DisablePatternDatalog);
                    local_result = TestPhase();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (!ExecuteSitesSerially)
                        break;
                }

                if (ExecuteSitesSerially)
                    RunTime.SetActiveSites(SavedSites);
                PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
                if (restore_pattern_setup.Valid())
                    restore_pattern_setup.SetActivePins(UTL_VOID);
                SetResult(test_result);
                return TM_HAS_RESULT;
            } else {
                SetResult(test_result);
                return TM_HAS_RESULT;
            }
        } else {  // Concurrent test and ExecuteSitesSerially is not true.
            switch (phase) {
                case 1: // Initial test method execution phase.		
                    local_result = SetupPhase();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (pattern_setup.Valid())
                        pattern_setup.SetActivePins(TestPins);		    
                    DIGITAL.StartPattern(TestPatterns, !DisablePatternDatalog);
                    break;
                case 3: // Last test method execution phase.		
                    local_result = TestPhase();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (pattern_setup.Valid())
                        pattern_setup.SetActivePins(UTL_VOID);		    		    
                    break;
                default: // Unsupported test method execution phase has occurred.
                    error_message = "FuncTest test method execution phase is not supported\n";
                    error_message += "The only phases supported are 1 and 3.\n";
                    ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, error_message, phase, NO_SITES, UTL_VOID);
            }
            SetResult(test_result);
            return TM_HAS_RESULT;
        }
    }

    TMResultM FuncTest::SetupPhase()
    {
        TMResultM test_result  = TM_NOTEST;

        if (LevelsSetup.Valid())
            LevelsSetup.Execute();
	    
        if ((ConnectSyncRefs == CONNECT_ONLY) || (ConnectSyncRefs == CONNECT_AND_DISCONNECT))
             DIGITAL.ConnectSyncRefs (TestPatterns);         
	    
        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                test_result = CallAfterSetup.Execute().GetEnumM();
            }
            else
                CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","FuncTest","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        return (test_result);
    }

    TMResultM FuncTest::TestPhase()
    {
        TMResultM pattern_result = TM_NOTEST;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        pattern_result = DIGITAL.WaitForPatternResult(SimulatedTestResult);
        if (TestLimitSource != USE_LIMIT_STRUCT) {
            StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
            local_result = DLOG.Functional(TestPins, pattern_result, DatalogText, FailBinName, UTL_VOID, MinorID, ExpectedResult, !DisablePatternDatalog);
        } else
            local_result = DLOG.FunctionalLS(pattern_result, LimitStructure, ExpectedResult,!DisablePatternDatalog);
        test_result = DLOG.AccumulateResults(test_result, local_result);
        SetParamPtr();
        CallbackFunction callback(Callback);
        if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"FuncTest","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        }
        if (CharacterizationObject.Valid() && CharacterizationEnable) {
            run_time_characterization = true;
            CharacterizationObject.Execute();
            run_time_characterization = false;
        }
        // execute optional CallAtEnd function call
        if (CallAtEnd.Valid()) {
            if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                local_result = CallAtEnd.Execute().GetEnumM();
                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else
                CallAtEnd.Execute();
        }
        if ((ConnectSyncRefs == DISCONNECT_ONLY) || (ConnectSyncRefs == CONNECT_AND_DISCONNECT))
             DIGITAL.DisconnectSyncRefs();         
	
        return (test_result);
    }

    BoolM FuncTest::Initialize()
    {
        BoolM initialize_status = true;
        RunTime.RegisterCharacterizationResult("Fail Cycle Count", false);
        RunTime.RegisterCharacterizationResult("Fail Pin Count", false);
        return initialize_status;
    }

    BoolM FuncTest::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;
        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
        
        if (TestMode != SETUP_AND_EXECUTE) {
            error_message = "TestMode only supports SETUP_AND_EXECUTE at the present time.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestMode, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            if (!LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, SERDES_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                error_message = "TestPins pin type must be DIGITAL_PINS, SERDES_PINS, VI_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

        if (TestLimitSource == USE_LOCAL_LIMITS) {
            if ((FailBinName.Length()>0) && (!FailBin.Valid())) {
                error_message = "FailBin is not a valid Bin. " ;
                ERR.ReportError(ERR_INVALID_OBJECT,error_message,FailBin,NO_SITES,UTL_VOID);
            }
        } else if (TestLimitSource == USE_LIMIT_STRUCT) {
            if (!LimitStructure.Valid()) {
                error_message = "LimitStructure is not valid or is empty. A valid LimitStruct object is required when TestLimitSource = USE_LIMIT_STRUCT.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, LimitStructure, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        } else {
            error_message = "TestLimitSource is not valid or is empty. A valid LIMITS_TYPE_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestLimitSource, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (!pattern_setup.Valid() && TestPatterns.Length()) {
            error_message = "PatternSetup is not valid. A valid PatternSetup object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else {
            pattern_setup.SetActivePins(TestPins);
            if (TestPatterns.Length() > 0)
                DIGITAL.TestPattern(TestPatterns, !DisablePatternDatalog, SimulatedTestResult);
            else {
                error_message = "TestPatterns is not valid or is empty. A valid pattern is required.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestPatterns, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAtEnd, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SimulatedTestResult.Valid()) {
            error_message = "SimulatedTestResult is not valid. A valid TM_RESULT is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulatedTestResult, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CharacterizationEnable) {
            if (CharacterizationObject != UTL_VOID && !CharacterizationObject.Valid()) {
                error_message = "CharacterizationObject is not valid. When CharacterizationEnable is true, a valid CharacterizationObject is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, CharacterizationObject, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }

        return param_check_status;
    }

    FuncTest *FuncTest::ParamPtr;

    TMResultM FuncTest::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
	    if (!ParamPtr->run_time_characterization && (RunTime.GetCharacterizationResultEnable("Fail Pin Count") ||
			   RunTime.GetCharacterizationResultEnable("Fail Cycle Count"))) {
		pattern_result = DIGITAL.TestPattern(ParamPtr->TestPatterns, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1), !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
	    }	
	    else {
		pattern_result = DIGITAL.TestPattern(ParamPtr->TestPatterns, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            }
	    if (!ParamPtr->run_time_characterization) {
                if (ParamPtr->TestLimitSource != USE_LIMIT_STRUCT) {
                    StringS FailBinName = (ParamPtr->FailBin.Valid()) ? ParamPtr->FailBin.GetName() : StringS(UTL_VOID);
                    DLOG.Functional(ParamPtr->TestPins, pattern_result, ParamPtr->DatalogText, FailBinName, UTL_VOID, 
                                    ParamPtr->MinorID, ParamPtr->ExpectedResult);
                } else
                    DLOG.FunctionalLS(pattern_result,ParamPtr->LimitStructure, ParamPtr->ExpectedResult);
            }
        }

        if (RunTime.GetCharacterizationResultEnable("Fail Pin Count")) {
	    DigitalPatternPinStruct info = DIGITAL.GetPatternPinInfo();
            DLOG.CharacterizationValue(UTL_VOID, info.FailingPinsCount[0], "Fail Pin Count");
        }

        if (RunTime.GetCharacterizationResultEnable("Fail Cycle Count")) {
	    DigitalPatternInfoStruct info = DIGITAL.GetPatternInfo();
            DLOG.CharacterizationValue(UTL_VOID, info.Count[0], "Fail Cycle Count");
        }

        return pattern_result;
    }

    FuncTest::FuncTest()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs", "parameter-group","Display" );

        AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
        text_field = "Executes sites serially when set to TRUE";
        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
        text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
        text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
        SetParameterAttribute("ExecuteSitesSerially", "parameter-group","Execution" );

        AddInputParameter(LevelsSetup, "LevelsSetup");
        text_field = "Optional Levels object executed prior to performing the test";
        SetParameterAttribute("LevelsSetup", "tooltip", text_field);
        text_field = "LevelsObject - An optional Levels object to be executed prior to performing ";
        text_field += "the test.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the Levels object will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("LevelsSetup", "description", text_field);
        SetParameterAttribute("LevelsSetup", "parameter-group","Setup" );

        AddInputParameter(CallAfterSetup, "CallAfterSetup");
        text_field = "Optional FunctionCall executed prior to performing the test";
        SetParameterAttribute("CallAfterSetup", "tooltip", text_field);
        text_field = "CallAfterSetup - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after execution of ";
        text_field += "the optional LevelsObject, but prior to performing any preset activities or ";
        text_field += "performing the test.<br>";
        text_field += "If the CallAfterSetup routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("CallAfterSetup", "description", text_field);
        SetParameterAttribute("CallAfterSetup", "parameter-group","Setup" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin type DIGITAL_PINS.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins", "parameter-group","Patterns" );

        AddInputParameter(TestPatterns, "TestPatterns");
        SetParameterAttribute("TestPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "TestPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("TestPatterns", "description", text_field);
        SetParameterAttribute("TestPatterns", "parameter-group","Patterns" );
        SetParameterAttribute("TestPatterns","use-finders","Pattern, PatternBurst" );

        AddInputParameter(TestMode, "TestMode", "FUNC_MODE_ENUM:SETUP_AND_EXECUTE");
        SetParameterAttribute("TestMode", "tooltip", "Selects test execution mode");
        text_field = "TestMode - FUNC_MODE_ENUM expression selects test execution mode.<br>";
        text_field += "Available modes are:";
        text_field += "<table border=1><tr><td><b>Mode</b></td><td><b>Action</b></td></tr>";
        text_field += "<tr><td>SETUP **</td><td>Prepares a functional pattern for execution</td></tr>"; 
        text_field += "<tr><td>EXECUTE **</td><td>Executes a previously setup functional pattern</td></tr>";
        text_field += "<tr><td>SETUP_AND_EXECUTE</td><td>Prepares the functional pattern and executes it</td></tr></table>";
        text_field += "** - Mode not currently supported<br>";
        text_field += "The default value for this parameter is SETUP_AND_EXECUTE.";
        SetParameterAttribute("TestMode", "description", text_field);
        SetParameterAttribute("TestMode", "parameter-group","Patterns" );
        SetParameterAttribute("TestMode", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(ConnectSyncRefs, "ConnectSyncRefs", "SYNCREFS_CONNECT_ENUM:DEFAULT_NOCONNECT");
        SetParameterAttribute("ConnectSyncRefs", "tooltip", "Optional SyncRefs connect and/or disconnect");
        text_field = "ConnectSyncRefs - SYNCREFS_CONNECT_ENUM allows users to connect and/or disconnect syncrefs on per test block basis.<br>";
        text_field += "Available values are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Action</b></td></tr>";
        text_field += "<tr><td>CONNECT_ONLY</td><td>Connect SyncRefs</td></tr>"; 
        text_field += "<tr><td>DISCONNECT_ONLY</td><td>Disconnect SyncRefs</td></tr>";
        text_field += "<tr><td>CONNECT_AND_DISCONNECT</td><td>Connect and Disconnect SyncRefs</td></tr>";
	text_field += "<tr><td>DEFAULT_NOCONNECT</td><td>Default Mode - No Change to SyncRefs Connections</td></tr></table>";       
        text_field += "The default value for this parameter is DEFAULT_NOCONNECT.";
        SetParameterAttribute("ConnectSyncRefs", "description", text_field);
        SetParameterAttribute("ConnectSyncRefs", "parameter-group","Patterns" );
        SetParameterAttribute("ConnectSyncRefs", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(TestLimitSource, "TestLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Enumerated type that selects the test setup and limits used for this block.";
        SetParameterAttribute("TestLimitSource", "tooltip", text_field);
        text_field = "TestLimitSource - Selects one of two test setups and one of three test limits for this block.<br>";
        text_field += "Available TestLimitSources are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
        text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>The test setup and limits are defined locally to the block. </td></tr>";
        text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>The test setup is defined in the Levels Object DCTest column and the test limits are defined in the associated LimitStructure. </td></tr></table>";
        text_field += "The default value is USE_LOCAL_LIMITS.";
        SetParameterAttribute("TestLimitSource", "description", text_field);
        SetParameterAttribute("TestLimitSource", "parameter-group","Limits" );

        AddInputParameter(ExpectedResult, "ExpectedResult", "EXPECTED_RESULT:ER_PASS");
        text_field = "Sets expected result for TestPatterns execution";
        SetParameterAttribute("ExpectedResult", "tooltip", text_field);
        text_field = "ExpectedResult - EXPECTED_RESULT expression that defines expected result of TestPatterns execution. ";
        text_field += "If set to ER_FAIL then a failing pattern results in a passing datalog. The default value for this parameter is ER_PASS.";
        SetParameterAttribute("ExpectedResult", "description", text_field);
        SetParameterAttribute("ExpectedResult","parameter-group","Limits" );
        SetParameterAttribute("ExpectedResult", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(LimitStructure, "LimitStructure");
        SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
        SetParameterAttribute("LimitStructure", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        text_field = "LimitStructure - An optional limit structure that defines the test limits";
        SetParameterAttribute("LimitStructure", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("LimitStructure", "description", text_field);
        SetParameterAttribute("LimitStructure", "parameter-group","Limits" );

        AddInputParameter(MinorID, "MinorID");
        text_field = "Minor ID used in datalog test ID calculation.";
        SetParameterAttribute("MinorID", "tooltip", text_field);
        text_field = "MinorID - integer expression added to the test object major ID to calculate the ";
        text_field += "datalog test ID. The value specified has additional functionality as shown ";
        text_field += "in the following table:";
        text_field += "<table border=1><tr><td><b>MinorID</b></td><td><b>Effect</b></td></tr>";
        text_field += "<tr><td>(empty)</td><td>System algorithm used to set the minor ID for all pins datalogged</td></tr>";
        text_field += "<tr><td>integer</td><td>Value used as the minor ID for all pins datalogged</td></tr>";
        text_field += "<tr><td>-integer</td><td>Ones compliment of the value is used as the starting minor ID, ";
        text_field += "with each pin's datalogged minor ID incremented by one from the previous pin</td></tr></table>";
        SetParameterAttribute("MinorID", "description", text_field);
        SetParameterAttribute("MinorID", "needs-minor-id-init", "");
        SetParameterAttribute("MinorID", "parameter-group","Limits" );
        SetParameterAttribute("MinorID", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0) AND (..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");

        AddInputParameter(DatalogText, "DatalogText");
        text_field = "Text to be used for datalogging.";
        SetParameterAttribute("DatalogText", "tooltip", text_field);
        text_field = "DatalogText - string used to determine the test name for the test. ";
        text_field += "If this is empty then the default text based on the current ";
        text_field += "TestGroup, Block and in some cases pins will be passed to the ";
        text_field += "datalog engine.";
        SetParameterAttribute("DatalogText", "description", text_field);
        SetParameterAttribute("DatalogText", "parameter-group","Limits" );
        SetParameterAttribute("DatalogText", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0) AND (..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");

        AddInputParameter(FailBin, "FailBin");
        text_field = "Bin to be used for datalogging.";
        SetParameterAttribute("FailBin", "tooltip", text_field);
        text_field = "FailBin - Bin object used to determine the bin for the test. ";
        text_field += "If this is empty then no bin will be passed to the datalog engine and ";
        text_field += "the user should implement binning another way.";
        SetParameterAttribute("FailBin", "description", text_field);
        SetParameterAttribute("FailBin", "parameter-group","Limits" );
        SetParameterAttribute("FailBin", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0) AND (..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");
        text_field = "Disables datalog output when set to TRUE";
        SetParameterAttribute("DisablePatternDatalog", "tooltip", text_field);
        text_field = "DisablePatternDatalog - Boolean expression that suppresses datalog generation ";
        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("DisablePatternDatalog", "description", text_field);
        SetParameterAttribute("DisablePatternDatalog", "parameter-group","Patterns" );

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in ";
        text_field += "simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult", "parameter-group","Simulation" );

        AddInputParameter(CharacterizationEnable,  "CharacterizationEnable", "FALSE");
        SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
        text_field = "Enables execution of the CharacterizationObject when set to TRUE";
        SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
        text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
        text_field += "optional CharacterizationObject when set to TRUE. The default value for ";
        text_field += "this parameter is FALSE.";
        SetParameterAttribute("CharacterizationEnable", "description", text_field);
        SetParameterAttribute("CharacterizationEnable", "parameter-group","Characterization" );

        AddInputParameter(CharacterizationObject,  "CharacterizationObject", "");
        SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional Margin object executed when CharacterizationEnable is TRUE";
        SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
        text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
        text_field += "is set to TRUE.";
        SetParameterAttribute("CharacterizationObject", "description", text_field);
        SetParameterAttribute("CharacterizationObject", "parameter-group","Characterization" );

        AddInputParameter(CallAtEnd, "CallAtEnd");
        text_field = "Optional FunctionCall object executed after performing the test";
        SetParameterAttribute("CallAtEnd", "tooltip", text_field);
        text_field = "CallAtEnd - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after completion of ";
        text_field += "the test execution and datalog activities.<br>";
        text_field += "If the CallAtEnd routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site after completion of the test.";
        SetParameterAttribute("CallAtEnd", "description", text_field);
        SetParameterAttribute("CallAtEnd", "parameter-group","Cleanup" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;

        // Concurrent test setup
        SetNumPhases (3);
    }

} // namespace LTXC

