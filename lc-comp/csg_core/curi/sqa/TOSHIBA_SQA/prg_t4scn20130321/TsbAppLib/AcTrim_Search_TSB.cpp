// *************************************************************************************
//  Module      : AcTrim_Search.cpp
//  Description : Search test method
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(AcTrim_Search_v200.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

// *************************************************************************************
//  Module      : AcTrim_Search.cpp
//  Description : Search test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "AcTrim_Search_TSB.h"

//using namespace std;

namespace TSB
{
    TMFAMILY_CLASS(TSB::AcTrim_Search)

    TM_RETURN AcTrim_Search::Execute()
    {
        TMResultM local_result(TM_NOTEST);
        TMResultM test_result (TM_NOTEST);
        FloatM    TransitionValue(0.0); 

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        BoolM    Disdut1   = true;
        IntM     t_jdg_flg;
        IntM     t_val0;

        Sites SavedSites   = ActiveSites;
        Sites curdut1      = SavedSites;
        SiteIter site_iter = SavedSites.Begin();

//      for (site_iter.Begin(); !site_iter.End(); site_iter++) {
 
//            if (ExecuteSitesSerially)
//                RunTime.SetActiveSites(site_iter.GetValue());

            if (LevelsSetup.Valid()) LevelsSetup.Execute();

            // execute optional CallAfterSetup function call
            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else CallAfterSetup.Execute();
            }

            // execute optional SearchSetupFunction function call
            if (SearchSetupFunction.Valid()) {
                if (CheckReturnType(SearchSetupFunction, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = SearchSetupFunction.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else SearchSetupFunction.Execute();
            }

            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "AcTrim_Search","",UTL_VOID));

            if (RunTime.ResetPressed()) {
                SetResult(test_result);
                return TM_HAS_RESULT;
            }

            { // Search context
                DIGITAL.ExecuteSearch(TestPins, SearchAxis, SearchPattern, SearchAlgorithm);

                // process datalog
                    if (!RunTime.ConnectedToTester()) {
                        if (SimulatedPerPinMeasurements != UTL_VOID)
                            TransitionValue = SimulatedPerPinMeasurements[0];
                    }
                    else {
                        if (SimulatedPerPinMeasurements == UTL_VOID)
                            SimulatedPerPinMeasurements.Resize (1, 0.0);
                        DIGITAL.ReadSearchLastPass(TransitionValue, SimulatedPerPinMeasurements[0]);
                    }
                        local_result = DLOG.Value(TransitionValue, LowLimit, HighLimit, SearchAxis.GetUnits(), UTL_VOID,
                                                  FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);

                SetParamPtr();
                CallbackFunction callback(Callback);
                if ( (RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "OutputSearchTest","",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }
            }
            test_result = DLOG.AccumulateResults(test_result, local_result);
           

            for (site_iter.Begin(); !site_iter.End(); site_iter++) {
                if (test_result[*site_iter] == TM_PASS ) Disdut1[*site_iter] = true; 
                else                                     Disdut1[*site_iter] = false;
            }
            int FailSiteCount  = curdut1.DisableFailingSites(Disdut1);
            RunTime.SetActiveSites(curdut1);

            Sites curdut2 = curdut1;
            site_iter     = curdut2.Begin();

            if (curdut2.GetNumSites()>0)
            {
                for (site_iter.Begin(); !site_iter.End(); site_iter++)
                {
                    Trimming_Data[*site_iter] ="";
                    t_jdg_flg[*site_iter] = 0;
 
                    for (int j=0;j< IterEnable.GetSize();j++)
                    {
                        if (AC_Val_min[j]<= TransitionValue[*site_iter] && AC_Val_max[j] > TransitionValue[*site_iter] )
                        {
                            Trimming_Data[*site_iter] = Trim_Val[j];
                            t_jdg_flg[*site_iter] = 1;
                            t_val0[*site_iter] = 0;
                            for(int k=0; k< Trim_Val[j].Length();k++) 
                               if (Trimming_Data[*site_iter].Substring(k,1) == "1" ) t_val0[*site_iter] += 1 << (Trim_Val[j].Length()-k-1);
                        }
                    }
                    
                } //for (site_iter) end

                if ((Log_Disp_SW) || (Log_sw)) {
                    cout << endl;
                    for (site_iter.Begin(); !site_iter.End(); site_iter++) {
                        if (t_jdg_flg[*site_iter] == 1)
                        {
                            cout << endl;
                            cout << site_iter << ":" << TransitionValue[*site_iter] << " Trim Bit:";
                            cout << hex << showbase << t_val0[*site_iter] << "(";
                            cout << resetiosflags(ios::hex);
                            cout << Trimming_Data[*site_iter] << ")" << endl;
                        }
                        else
                        {
                            cout << endl;
                            cout << site_iter << ":" << TransitionValue[*site_iter] << " Trim NG!";
                        }
                    }
                    cout << endl;
                }

                IntM Calc_Judge = 1;

                local_result = DLOG.Value(t_jdg_flg, Calc_Judge, Calc_Judge,UTL_VOID, UTL_VOID, 
                                          FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
                test_result = DLOG.AccumulateResults(test_result, local_result);

            }
            // execute optional CallAtEnd function
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAtEnd.Execute();
            }


        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID)
            test_result = SimulatedTestResult;

        TransitionValue.SetUnits(SearchAxis.GetUnits());
//      PerPinMeasurements.SetUnits(SearchAxis.GetUnits());

        SetResult(test_result);
            SetValue(TransitionValue);
            return TM_HAS_VALUE_AND_RESULT;
    }

    AcTrim_Search *AcTrim_Search::ParamPtr;

    TMResultM AcTrim_Search::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            pattern_result = DIGITAL.TestPattern(ParamPtr->SearchPattern, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            if (!ParamPtr->run_time_characterization)
                DLOG.Functional(ParamPtr->TestPins, pattern_result, UTL_VOID, UTL_VOID, UTL_VOID, 
                                ParamPtr->MinorID, ER_PASS);
        }
        return pattern_result;
    }

    BoolM AcTrim_Search::ParamCheck()
    {
        StringS error_message;
        FloatM TransitionValue(0.0);
        BoolM param_check_status(true);

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not valid or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(TestPins, DIGITAL_PINS)) {
                error_message = "TestPins pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
                param_check_status = false;
            }
        }
            if (HighLimit != UTL_VOID && !HighLimit.Valid()) {
                error_message = "HighLimit is not valid. When specified, a valid HighLimit is required.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, HighLimit, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
             if (LowLimit != UTL_VOID && !LowLimit.Valid()) {
                error_message = "LowLimit is not valid. When specified, a valid LowLimit is required.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LowLimit, NO_SITES, UTL_VOID);
                param_check_status = false;
            }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SearchPattern.Valid()) {
            error_message = "SearchPattern is not valid or is empty. A valid pattern is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SearchAlgorithm.Valid()) {
            error_message = "SearchAlgorithm is not valid or is empty. A valid DIGITAL_SEARCH_ALGORITHM enum is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SearchAxis.Valid()) {
            error_message = "SearchAxis is not valid or is empty. A valid SearchAxis is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        DIGITAL.ExecuteSearch(TestPins, SearchAxis, SearchPattern, SearchAlgorithm);
//        DIGITAL.ReadSearchLastPass(TransitionValue, SimulatedPerPinMeasurements[0]);

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SimulatedTestResult.Valid()) {
            error_message = "SimulatedTestResult is not valid. A valid TM_RESULT is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulatedTestResult, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CharacterizationEnable) {
            if (CharacterizationObject != UTL_VOID && !CharacterizationObject.Valid()) {
                error_message = "When CharacterizationEnable is true, a valid CharacterizationObject is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }

        return param_check_status;
    }

    TMResultM AcTrim_Search::ProcessSearchErrors(BoolS output_errors, SearchErrorsM search_result) 
    {
        TMResultM local_result(TM_NOTEST);

        SiteIter site_iter = ActiveSites.Begin();

        for (site_iter.Begin(); !site_iter.End(); site_iter++) {
            if (output_errors) {
                cout << RunTime.GetActiveTest().GetName();
                cout << "/" << RunTime.GetActiveTestBlockName();
                cout << "/" << RunTime.GetMajorIdString();
                cout << "/Site" << site_iter.GetValue();
                cout << " " << local_search.GetErrorString(search_result[site_iter.GetValue()]) << endl;
            }
            switch (search_result[site_iter.GetValue()]) {
                      case SEARCH_NO_ERRORS:   { local_result[site_iter.GetValue()] = TM_NOTEST; break; }
                      case SEARCH_BAD_INPUT: 
                      case SEARCH_BAD_AXIS: 
                      case SEARCH_BAD_MEASURE:
                      case SEARCH_NO_HARDWARE: { local_result[site_iter.GetValue()] = TM_PARAM_FAIL; break; }
                      case SEARCH_NO_EXEC:
                      case SEARCH_NO_FAIL:
                      case SEARCH_NO_PASS:
                      case SEARCH_MULTIPLE:
                      default:                 { local_result[site_iter.GetValue()] = TM_FAIL; break; }
            }
        }
        return local_result;
    }

    // To translate the block ascii string
    StringS AcTrim_Search::TranslateMethodArguments(const StringS &blockStr) const
    {
        return (UTL_VOID);
    }

    AcTrim_Search::AcTrim_Search()
    {
        StringS text_field;

        SetValueType(FloatM());

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

        AddInputParameter(DisableDatalog, "DisableDatalog", "FALSE");
        SetParameterAttribute("DisableDatalog", "display-if", "..ShowAdditionalArgs");
        text_field = "Disables datalog output when set to TRUE";
        SetParameterAttribute("DisableDatalog", "tooltip", text_field);
        text_field = "DisableDatalog - Boolean expression that suppresses datalog generation ";
        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("DisableDatalog", "description", text_field);
        SetParameterAttribute("DisableDatalog","parameter-group","Execution" );

//        AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
//        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
//        text_field = "Executes sites serially when set to TRUE";
//        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
//        text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
//        text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
//        text_field += "for this parameter is FALSE.";
//        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
//        SetParameterAttribute("ExecuteSitesSerially","parameter-group","Execution" );

        AddInputParameter(LevelsSetup, "LevelsSetup");
        text_field = "Optional Levels object executed prior to performing the test";
        SetParameterAttribute("LevelsSetup", "tooltip", text_field);
        text_field = "LevelsObject - An optional Levels object to be executed prior to performing ";
        text_field += "the test.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the Levels object will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("LevelsSetup", "description", text_field);
        SetParameterAttribute("LevelsSetup","parameter-group","Setup" );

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
        SetParameterAttribute("CallAfterSetup","parameter-group","Setup" );

        AddOutputParameter(Trimming_Data, "Trimming_Data");
        SetParameterAttribute("Trimming_Data","parameter-group","Setup Trim" );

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
        SetParameterAttribute("MinorID","parameter-group","Limits" );

        AddInputParameter(LowLimit, "LowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression that specifies ";
        text_field += "the low limit to compare the measured value against.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
        text_field = "High test limit";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression that specifies ";
        text_field += "the high limit to compare the measured value against.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        AddInputParameter(SearchSetupFunction, "SearchSetupFunction");
        text_field = "Optional FunctionCall object executed prior to performing the search";
        SetParameterAttribute("SearchSetupFunction", "tooltip", text_field);
        text_field = "SearchSetupFunction - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after execution of ";
        text_field += "the optional LevelsObject, but prior to performing the test.<br>";
        text_field += "If the SearchSetupFunction routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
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
        SetParameterAttribute("SearchSetupFunction", "description", text_field);
        SetParameterAttribute("SearchSetupFunction","parameter-group","Search Setup" );

        AddInputParameter(OutputRunTimeErrors, "OutputRunTimeErrors", "FALSE");
        SetParameterAttribute("OutputRunTimeErrors", "display-if", "..ShowAdditionalArgs");
        text_field = "Outputs search runtime errors when set to TRUE";
        SetParameterAttribute("OutputRunTimeErrors", "tooltip", text_field);
        text_field = "OutputRunTimeErrors - Boolean expression that causes search runtime errors ";
        text_field += "to be written to the DataViewer if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("OutputRunTimeErrors", "description", text_field);
        SetParameterAttribute("OutputRunTimeErrors","parameter-group","Search Setup" );

        AddInputParameter(OutputRunTimeErrors, "OutputRunTimeErrors", "FALSE");
        SetParameterAttribute("OutputRunTimeErrors", "display-if", "..ShowAdditionalArgs");
        text_field = "Outputs search runtime errors when set to TRUE";
        SetParameterAttribute("OutputRunTimeErrors", "tooltip", text_field);
        text_field = "OutputRunTimeErrors - Boolean expression that causes search runtime errors ";
        text_field += "to be written to the DataViewer if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("OutputRunTimeErrors", "description", text_field);
        SetParameterAttribute("OutputRunTimeErrors","parameter-group","Search Setup" );

//        AddInputParameter(TestPerPin, "TestPerPin", "FALSE");
//        text_field = "Searches each pin in defined in the Axis individually when set to TRUE";
//        SetParameterAttribute("TestPerPin", "tooltip", text_field);
//        text_field = "TestPerPin - Boolean expression that causes the search to return an individual ";
//        text_field += "measurement for each pin defined in the Axis pin field if set to TRUE.<br>";
//        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Per Pin Values?</b></td><td><b>Result Destination</b></td></tr>";
//        text_field += "<tr><td>FALSE</td><td>No</td><td>Value field<td></tr>";
//        text_field += "<tr><td>TRUE</td><td>Yes</td><td>PerPinMeasurements field<td></tr></table>";
//        text_field += "The default value for this parameter is FALSE.";
//        SetParameterAttribute("TestPerPin", "description", text_field);
//        SetParameterAttribute("TestPerPin","parameter-group","Search Setup" );

        AddInputParameter(IterEnable,  "IterEnable",  "TRUE");
        SetParameterAttribute("IterEnable", "tooltip", "Enable execution of this row");
        text_field = "IterEnable - Set to TRUE to execute the object in this row. ";
        text_field += "A disabled row does not contribute to the result of the method. ";
        text_field += "The default value for this parameter is TRUE.";
        SetParameterAttribute("IterEnable", "description", text_field);
        SetParameterAttribute("IterEnable","parameter-group","Trim Setup" );

        AddInputParameter(AC_Val_min,  "AC_Val_min");
        SetParameterAttribute("AC_Val_min","parameter-group","Trim Setup" );

        AddInputParameter(AC_Val_max,  "AC_Val_max");
        SetParameterAttribute("AC_Val_max","parameter-group","Trim Setup" );

        AddInputParameter(Trim_Val,  "Trim_Val");
        SetParameterAttribute("Trim_Val","parameter-group","Trim Setup" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be searched");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin type is DIGITAL_PINS. ";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Search" );

        AddInputParameter(SearchAxis, "SearchAxis");
        text_field = "Required Axis object defining the values to be varied by during the search";
        SetParameterAttribute("SearchAxis", "tooltip", text_field);
        text_field = "SearchAxis - A required Axis object defining the values varied during execution ";
        text_field += "of the search.";
        SetParameterAttribute("SearchAxis", "description", text_field);
        SetParameterAttribute("SearchAxis","parameter-group","Search" );

        AddInputParameter(SearchAlgorithm, "SearchAlgorithm", "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY");
        text_field = "Selects search algorithm";
        SetParameterAttribute("SearchAlgorithm", "tooltip", text_field);
        text_field = "SearchAlgorithm - DIGITAL_SEARCH_ALGORITHM expression selects search algorithm used.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_BINARY</td><td>Standard binary search</td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_LINEAR</td><td>Standard linear search</td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_BINARY_LINEAR</td><td>Coarse binary, fine linear search</td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_LINEAR_LINEAR</td><td>Coarse linear, fine linear search</td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL</td><td>Linear pass to fail search</td></tr>";
        text_field += "<tr><td>DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS</td><td>Linear fail to pass search</td></tr></table>";
        text_field += "The default value for this parameter is DIGITAL_SEARCH_BINARY.";
        SetParameterAttribute("SearchAlgorithm", "description", text_field);
        SetParameterAttribute("SearchAlgorithm","parameter-group","Search" );

        AddInputParameter(SearchPattern, "SearchPattern");
        SetParameterAttribute("SearchPattern", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "SearchPattern - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Test Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("SearchPattern", "description", text_field);
        SetParameterAttribute("SearchPattern","parameter-group","Search" );

//        AddOutputParameter(PerPinMeasurements, "PerPinMeasurements");
//        SetParameterAttribute("PerPinMeasurements", "display-if", "..ShowAdditionalArgs");
//        text_field = "Output parameter containing per pin measurement values";
//        SetParameterAttribute("PerPinMeasurements", "tooltip", text_field);
//        text_field = "PerPinMeasurements - Output multisite floating point array containing ";
//        text_field += "per pin measurement values.";
//        SetParameterAttribute("PerPinMeasurements", "description", text_field);
//        SetParameterAttribute("PerPinMeasurements","parameter-group","Search" );

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - If SimulatedPerPinMeasurements is empty, the ";
        text_field += "SimulatedTestResult value will be returned as the block test ";
        text_field += "result in simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult","parameter-group","Simulation" );

        AddInputParameter(SimulatedPerPinMeasurements, "SimulatedPerPinMeasurements");
        SetParameterAttribute("SimulatedPerPinMeasurements", "display-if", "..ShowAdditionalArgs");
        text_field = "Value returned in PerPinMeasurements in simulation mode";
        SetParameterAttribute("SimulatedPerPinMeasurements", "tooltip", text_field);
        text_field = "SimulatedPerPinMeasurements - Multisite floating point array of values ";
        text_field += "to be returned in PerPinMeasurements when in simulation mode.";
        SetParameterAttribute("SimulatedPerPinMeasurements", "description", text_field);
        SetParameterAttribute("SimulatedPerPinMeasurements","parameter-group","Simulation" );

        AddInputParameter(CharacterizationEnable,  "CharacterizationEnable", "FALSE");
        SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
        text_field = "Enables execution of the CharacterizationObject when set to TRUE";
        SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
        text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
        text_field += "optional CharacterizationObject when set to TRUE. The default value for ";
        text_field += "this parameter is FALSE.";
        SetParameterAttribute("CharacterizationEnable", "description", text_field);
        SetParameterAttribute("CharacterizationEnable","parameter-group","Characterization" );

        AddInputParameter(CharacterizationObject,  "CharacterizationObject", "");
        SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional Margin object executed when CharacterizationEnable is TRUE";
        SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
        text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
        text_field += "is set to TRUE.";
        SetParameterAttribute("CharacterizationObject", "description", text_field);
        SetParameterAttribute("CharacterizationObject","parameter-group","Characterization" );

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
        SetParameterAttribute("CallAtEnd","parameter-group","Cleanup" );

        AddInputParameter(Log_sw,  "Log_sw", "FALSE");
        SetParameterAttribute("Log_sw","parameter-group","Display Log" );

        AddInputParameter(Log_Disp_SW, "Log_Disp_SW", "FALSE");
        SetParameterAttribute("Log_Disp_SW","parameter-group","Log Mode" );

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin","parameter-group","SelectBin" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;

        // create local copy of search object
        local_search = Search::Create(); 
    }

} // namespace TSB

