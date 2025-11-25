// *************************************************************************************
//  Module      : SearchTest.cpp
//  Description : Search test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "SearchTest.h"

using namespace std;

namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::SearchTest)

    class PinFilterContext {
    public:
         PinFilterContext(Axis &axis) : SaveSearchAxis(axis) { SaveSearchAxis.SavePinFilter(); }
         ~PinFilterContext() { SaveSearchAxis.RestorePinFilter(); }

    private:
         Axis &SaveSearchAxis;
    };

    TM_RETURN SearchTest::Execute()
    {
        TMResultM local_result(TM_NOTEST);
        TMResultM test_result (TM_NOTEST);
        FloatM search_value(0.0);

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();

        for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
 
            if (ExecuteSitesSerially)
                RunTime.SetActiveSites(site_iter.GetValue());

            if (LevelsSetup.Valid())
                LevelsSetup.Execute();

            // execute optional CallAfterSetup function call
            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterSetup.Execute();
            }

            {
                SetupContext cxt;
                // execute optional SearchSetupFunction function call
                if (SearchSetupFunction.Valid()) {
                    if (CheckReturnType(SearchSetupFunction, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                        local_result = SearchSetupFunction.Execute().GetEnumM();
                        test_result = DLOG.AccumulateResults(test_result, local_result);
                    }
                    else
                        SearchSetupFunction.Execute();
                }
            }

            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "SearchTest","",UTL_VOID));

            if (RunTime.ResetPressed()) {
                SetResult(test_result);
                return TM_HAS_RESULT;
            }

            local_search.SetAxis(SearchAxis);

            // execute search
            if (!TestPerPin) {
                { // Search context
                    SetParamPtr();
                    CallbackFunction callback(SearchStepFunction);
                    if (RunTime.ConnectedToTester()) {
                        SearchErrorsM search_result = local_search.Execute(SearchAlgorithm);
                        if (search_result == SEARCH_NO_ERRORS) {
                        search_value = local_search.GetValue();
                        }
                        else {
                            local_result = ProcessSearchErrors(OutputRunTimeErrors, search_result);
                            test_result = DLOG.AccumulateResults(test_result, local_result);
                            search_value = local_search.GetValue();
                            if (!ExecuteSitesSerially)
                                for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
                                    if (search_result[si1.GetValue()] != SEARCH_NO_ERRORS)
                                        search_value[si1.GetValue()] = UTL_VOID;
                                }
                            else if (search_result[site_iter.GetValue()] != SEARCH_NO_ERRORS)
                                search_value[site_iter.GetValue()] = UTL_VOID;
                        }
                    }
                    else if ((SimulatedPerPinMeasurements != UTL_VOID) && (SimulatedPerPinMeasurements.GetSize() > 0)) {
                        search_value = SimulatedPerPinMeasurements[0];
                    }
                    // process datalog
                    if (TestLimitSource != USE_LIMIT_STRUCT) {
                        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
                        if (SearchAxis.GetPinFilter().GetNumPins() > 0)
                            local_result = DLOG.Value(SearchAxis.GetPinFilter(), search_value, LowLimit, HighLimit, SearchAxis.GetUnits(), 
                                                      DatalogText, FailBinName, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
                        else 
                            local_result = DLOG.Value(search_value, LowLimit, HighLimit, SearchAxis.GetUnits(), UTL_VOID, UTL_VOID, UTL_VOID,
                                                      MinorID, ER_PASS, !DisableDatalog);
                    } else
                        if (SearchAxis.GetPinFilter().GetNumPins() > 0)
                            local_result = DLOG.ValueLS(SearchAxis.GetPinFilter(), search_value, LimitStructure, !DisableDatalog);
                        else
                            local_result = DLOG.ValueLS(search_value, LimitStructure, !DisableDatalog);
                }
                SetParamPtr();
                CallbackFunction callback(SearchStepFunction);
                if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "SearchTest","",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }

                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else {
                { // Per pin search context
                    int FailSearch = false;
                    SetParamPtr();
                    CallbackFunction callback(SearchStepFunction);
                    if (RunTime.ConnectedToTester()) {
                        PerPinMeasurements.Resize(SearchAxis.GetPinFilter().GetNumPins(), SV_CONTENT_KEEP);
                        PinMLIter pin_iter(SearchAxis.GetPinFilter().Begin());
                        PinFilterContext pcxt(SearchAxis); // save pin filter and restore at destruction
                        int index = 0;
                        for (; !pin_iter.End(); ++pin_iter, ++index)
                        {
                            SearchAxis.ChangePinFilter(*pin_iter);
                            SearchErrorsM search_result = local_search.Execute(SearchAlgorithm);
                            if (search_result == SEARCH_NO_ERRORS)
                                PerPinMeasurements.SetValue(index, local_search.GetValue());
                            else {
                                FailSearch = true;
                                // Search fail sets the value to UTL_FAIL_VALUE
                                local_result = ProcessSearchErrors(OutputRunTimeErrors, search_result);
                                test_result = DLOG.AccumulateResults(test_result, local_result);
                                PerPinMeasurements.SetValue(index, local_search.GetValue());
                            }
                        }
                    }
                    else {
                        int npins = SearchAxis.GetPinFilter().GetNumPins();
                        // set measurement results if in simulate mode
                        int sim_size = SimulatedPerPinMeasurements.GetSize();
                        if (SimulatedPerPinMeasurements != UTL_VOID) {
                            if (sim_size == npins)
                                PerPinMeasurements = SimulatedPerPinMeasurements;
                            else if (sim_size > 0)
                                PerPinMeasurements.Resize(npins, SimulatedPerPinMeasurements[0]);
                            else
                                PerPinMeasurements.Resize(npins, 0.0);
                        } 
                        else 			// default to zero time measurements
                            PerPinMeasurements.Resize(npins, 0.0);
                    }

                    // process datalog
                    if (TestLimitSource != USE_LIMIT_STRUCT) {
                        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
                        local_result = DLOG.Value(SearchAxis.GetPinFilter(), PerPinMeasurements, FloatM1D(SearchAxis.GetPinFilter().GetNumPins(), LowLimit), 
                                                  FloatM1D(SearchAxis.GetPinFilter().GetNumPins(), HighLimit), SearchAxis.GetUnits(), 
                                                  DatalogText, FailBinName, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
                    } else
                        local_result = DLOG.ValueLS(SearchAxis.GetPinFilter(), PerPinMeasurements, LimitStructure, !DisableDatalog);

                    // If the search failed to find a transistion, set the value to UTL_VOID_VALUE
                    if (FailSearch && RunTime.ConnectedToTester()) {
                        PinMLIter pin_iter(SearchAxis.GetPinFilter().Begin());
                        for (int index = 0; !pin_iter.End(); ++pin_iter, ++index) {
                            if (!ExecuteSitesSerially) {
                                for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
                                    if (PerPinMeasurements[si1.GetValue()][index] == UTL_FAIL_VALUE)
                                        PerPinMeasurements[si1.GetValue()][index] = UTL_VOID_VALUE;
                            }
                            else if (PerPinMeasurements[site_iter.GetValue()] == UTL_FAIL_VALUE)
                                PerPinMeasurements[site_iter.GetValue()][index] = UTL_VOID_VALUE;                                
                        }
                    }
                }
                SetParamPtr();
                CallbackFunction callback(SearchStepFunction);
                if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "SearchTest","PerPin",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }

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

            if (!ExecuteSitesSerially)
                break;
        }

        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID)
            test_result = SimulatedTestResult;

        search_value.SetUnits(SearchAxis.GetUnits());
        PerPinMeasurements.SetUnits(SearchAxis.GetUnits());

        SetResult(test_result);
        if (!TestPerPin) {
            SetValue(search_value);
            return TM_HAS_VALUE_AND_RESULT;
        }
        else
            return TM_HAS_RESULT;
    }

    SearchTest *SearchTest::ParamPtr;

    BoolM SearchTest::SearchStepFunction()
    {
        if (ParamPtr->StepSetupFunction.Valid())
            ParamPtr->StepSetupFunction.Execute();
        BoolM local_result(ParamPtr->StepResultFunction.Execute().GetBoolM());
        if (ParamPtr->StepPostProcessFunction.Valid())
            ParamPtr->StepPostProcessFunction.Execute();
        return local_result;
    }

    BoolM SearchTest::ParamCheck()
    {
        StringS error_message;
        ObjectSL axis_parameters;
        ObjectSL margin_parameters;
        BoolM param_check_status = true;
        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);

        if (TestLimitSource == USE_LOCAL_LIMITS) {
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

        if (StepSetupFunction != UTL_VOID && !StepSetupFunction.Valid()) {
            error_message = "StepSetupFunction is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, StepSetupFunction, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SearchAlgorithm.Valid()) {
            error_message = "SearchAlgorithm is not valid. A valid DIGITAL_SEARCH_ALGORITHM enum is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SearchAlgorithm, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!StepResultFunction.Valid()) {
            error_message = "StepResultFunction is not valid or is empty. a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, StepResultFunction, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else if (!(CheckReturnType(StepResultFunction, SV_BOOL, SV_SCALAR_M, ""))) {
            error_message = "StepResultFunction does not have a return type of BoolM.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, StepResultFunction, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (SearchAxis.Valid()) {
            int var_index, par_index;
            int number_of_vars = SearchAxis.GetNumberOfVariances();
            for (var_index = 0; var_index < number_of_vars; ++var_index) {
                int number_of_pars = SearchAxis.GetNumberOfExpressions(var_index);
                for (par_index = 0; par_index < number_of_pars; ++par_index)
                    axis_parameters.PushBack(SearchAxis.GetExpression(var_index, par_index));
                if (SearchAxis.GetPinFilter(var_index).GetNumPins() > 0) {
                    if (!LTXC::VerifyBasicTypes(SearchAxis.GetPinFilter(var_index), DIGITAL_PINS)
                    &&  !LTXC::VerifyBasicTypes(SearchAxis.GetPinFilter(var_index), POWER_PINS)
                    &&  !LTXC::VerifyBasicTypes(SearchAxis.GetPinFilter(var_index), VI_PINS)
                    &&  !LTXC::VerifyBasicTypes(SearchAxis.GetPinFilter(var_index), TMU_PINS)) {
                        error_message = "SearchAxis Pins must be ";
                        error_message += "DIGITAL_PINS, TMU_PINS, POWER_PINS or VI_PINS. ";
                        error_message += "All pins must be of the same type or NULL_PINS.";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, SearchAxis.GetPinFilter());
                        param_check_status = false;
                    }
                } else {
                    if (TestPerPin && SearchAxis.GetPinFilter().GetNumPins() <= 0) {
                        error_message = "The SearchAxis must contain a valid Pins filter when TestPerPin is selected.";
                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, SearchAxis, NO_SITES, SearchAxis.GetPinFilter());
                        param_check_status = false;
                    }
                }
            }
        } else {
            error_message = "SearchAxis does not contain a valid Axis object.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, SearchAxis, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!local_search.Valid()) {
            local_search = Search::Create();
            if (!local_search.Valid()) {
                param_check_status = false;
                error_message = "Unable to create Search object.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            }
        }

        if (!SimulatedTestResult.Valid()) {
            error_message = "SimulatedTestResult is not valid. A valid TM_RESULT is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulatedTestResult, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAtEnd, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CharacterizationEnable) {
            if (CharacterizationObject.Valid()) {
                int row_index, var_index, par_index;
                int number_of_rows = CharacterizationObject.GetNumberOfRows();
                for (row_index = 0; row_index < number_of_rows; ++row_index) {
                    Axis cur_axis = CharacterizationObject.GetAxis(row_index);
                    int number_of_vars = cur_axis.GetNumberOfVariances();
                    for (var_index = 0; var_index < number_of_vars; ++var_index) {
                        int number_of_pars = cur_axis.GetNumberOfExpressions(var_index);
                        for (par_index = 0; par_index < number_of_pars; ++par_index) {
                            margin_parameters.PushBack(cur_axis.GetExpression(var_index, par_index));
                        }
                    }
                }
                int number_of_pars = axis_parameters.GetSize();
                for (par_index = 0; par_index < number_of_pars; ++par_index) {
                    if (margin_parameters.AnyEqual(axis_parameters[par_index])) {
                        error_message = "Search and Margin Axis's must not contain the same Expressions.";
                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, SearchAxis.GetPinFilter());
                        param_check_status = false;
                    }
                }
            } else {
                error_message = "CharacterizationObject is not valid. When CharacterizationEnable is true, a valid CharacterizationObject is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, CharacterizationObject, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }

        return param_check_status;
    }

    TMResultM SearchTest::ProcessSearchErrors(BoolS output_errors, SearchErrorsM search_result) 
    {
        TMResultM local_result(TM_NOTEST);

        SiteIter site_iter = ActiveSites.Begin();

        for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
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
    StringS SearchTest::TranslateMethodArguments(const StringS &blockStr) const
    {
        return (UTL_VOID);
    }

    SearchTest::SearchTest()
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

        AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
        text_field = "Executes sites serially when set to TRUE";
        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
        text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
        text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
        SetParameterAttribute("ExecuteSitesSerially","parameter-group","Execution" );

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

        AddInputParameter(TestLimitSource, "TestLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Selects the limits from a local definition or limit structure";
        SetParameterAttribute("TestLimitSource", "tooltip", text_field);
        text_field = "TestLimitSource - Selects the test limits from a local definition or ";
        text_field = "limit structure.<br>";
        text_field += "Available TestLimitSources are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
        text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>Uses the local test limits</td></tr>";
        text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>Uses the limit structure for test</td></tr></table>";
        text_field += "The default value for this parameter is USE_LOCAL_LIMITS.";
        SetParameterAttribute("TestLimitSource", "description", text_field);
        SetParameterAttribute("TestLimitSource","parameter-group","Limits" );

        AddInputParameter(LimitStructure, "LimitStructure");
        SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
        SetParameterAttribute("LimitStructure", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        text_field = "LimitStructure - An optional limit structure that defines the test limits";
        SetParameterAttribute("LimitStructure", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("LimitStructure", "description", text_field);
        SetParameterAttribute("LimitStructure","parameter-group","Limits" );

        AddInputParameter(MinorID, "MinorID");
        SetParameterAttribute("MinorID", "display-if", "..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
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
        SetParameterAttribute("LowLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Low test limit";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression that specifies ";
        text_field += "the low limit to compare the measured value against.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
        SetParameterAttribute("HighLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High test limit";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression that specifies ";
        text_field += "the high limit to compare the measured value against.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        AddInputParameter(DatalogText, "DatalogText");
        SetParameterAttribute("DatalogText", "display-if", "..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        text_field = "Text to be used for datalogging.";
        SetParameterAttribute("DatalogText", "tooltip", text_field);
        text_field = "DatalogText - string used to determine the test name for the test. ";
        text_field += "If this is empty then the default text based on the current ";
        text_field += "TestGroup, Block and in some cases pins will be passed to the ";
        text_field += "datalog engine.";
        SetParameterAttribute("DatalogText", "description", text_field);
        SetParameterAttribute("DatalogText", "parameter-group","Limits" );

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin", "display-if", "..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        text_field = "Bin to be used for datalogging.";
        SetParameterAttribute("FailBin", "tooltip", text_field);
        text_field = "FailBin - Bin object used to determine the bin for the test. ";
        text_field += "If this is empty then no bin will be passed to the datalog engine and ";
        text_field += "the user should implement binning another way.";
        SetParameterAttribute("FailBin", "description", text_field);
        SetParameterAttribute("FailBin", "parameter-group","Limits" );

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

        AddInputParameter(TestPerPin, "TestPerPin", "FALSE");
        text_field = "Searches each pin in defined in the Axis individually when set to TRUE";
        SetParameterAttribute("TestPerPin", "tooltip", text_field);
        text_field = "TestPerPin - Boolean expression that causes the search to return an individual ";
        text_field += "measurement for each pin defined in the Axis pin field if set to TRUE.<br>";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Per Pin Values?</b></td><td><b>Result Destination</b></td></tr>";
        text_field += "<tr><td>FALSE</td><td>No</td><td>Value field<td></tr>";
        text_field += "<tr><td>TRUE</td><td>Yes</td><td>PerPinMeasurements field<td></tr></table>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("TestPerPin", "description", text_field);
        SetParameterAttribute("TestPerPin","parameter-group","Search Setup" );

        AddInputParameter(SearchAxis, "SearchAxis");
        text_field = "Required Axis object defining the values to be varied by during the search";
        SetParameterAttribute("SearchAxis", "tooltip", text_field);
        text_field = "SearchAxis - A required Axis object defining the values varied during execution ";
        text_field += "of the search. If TestPerPin is enabled the Pins field must contain a valid pinlist. ";
        SetParameterAttribute("SearchAxis", "description", text_field);
        SetParameterAttribute("SearchAxis","parameter-group","Search" );

        AddInputParameter(SearchAlgorithm, "SearchAlgorithm", "SEARCH_ALGORITHM:SEARCH_BINARY");
        text_field = "Selects search algorithm";
        SetParameterAttribute("SearchAlgorithm", "tooltip", text_field);
        text_field = "SearchAlgorithm - SEARCH_ALGORITHM expression selects search algorithm used.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>SEARCH_BINARY</td><td>Standard binary search</td></tr>";
        text_field += "<tr><td>SEARCH_LINEAR</td><td>Standard linear search</td></tr>";
        text_field += "<tr><td>SEARCH_BIN_LIN</td><td>Coarse binary, fine linear search</td></tr>";
        text_field += "<tr><td>SEARCH_LIN_LIN</td><td>Coarse linear, fine linear search</td></tr>";
        text_field += "<tr><td>SEARCH_PASS_TO_FAIL</td><td>Linear pass to fail search</td></tr>";
        text_field += "<tr><td>SEARCH_FAIL_TO_PASS</td><td>Linear fail to pass search</td></tr></table>";
        text_field += "The default value for this parameter is SEARCH_BINARY.";
        SetParameterAttribute("SearchAlgorithm", "description", text_field);
        SetParameterAttribute("SearchAlgorithm","parameter-group","Search" );

        AddInputParameter(StepSetupFunction, "StepSetupFunction");
        text_field = "Optional FunctionCall object executed after programming the axis step but before ";
        text_field += "executing the StepResultFunction function";
        SetParameterAttribute("StepSetupFunction", "tooltip", text_field);
        text_field = "StepSetupFunction - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after programming the ";
        text_field += "axis step value, but prior to performing the StepResultFunction.<br>";
        text_field += "The StepSetupFunction is allowed to have any return type, however the return ";
        text_field += "value will be ignored.";
        SetParameterAttribute("StepSetupFunction", "description", text_field);
        SetParameterAttribute("StepSetupFunction","parameter-group","Search" );

        AddInputParameter(StepResultFunction, "StepResultFunction");
        text_field = "Required FunctionCall object executed after programming the axis step to determine ";
        text_field += "the step pass/fail status";
        SetParameterAttribute("StepResultFunction", "tooltip", text_field);
        text_field = "StepResultFunction - A required FunctionCall object allowing execution of any ";
        text_field += "valid Unison function that has a BoolM return value. This routine will be executed ";
        text_field += "after programming the axis step value and its return value will be used to ";
        text_field += "determine the step pass/fail status.";
        SetParameterAttribute("StepResultFunction", "description", text_field);
        SetParameterAttribute("StepResultFunction","parameter-group","Search" );

        AddInputParameter(StepPostProcessFunction, "StepPostProcessFunction");
        text_field = "Optional FunctionCall object executed after programming the axis step and ";
        text_field += "executing the StepResultFunction, but before programming the next axis step ";
        SetParameterAttribute("StepPostProcessFunction", "tooltip", text_field);
        text_field = "StepPostProcessFunction - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after programming the ";
        text_field += "axis step value and executing the StepResultFunction, but before programming ";
        text_field += "the next axis step.<br>";
        text_field += "The StepPostProcessFunction is allowed to have any return type, however the return ";
        text_field += "value will be ignored.";
        SetParameterAttribute("StepPostProcessFunction", "description", text_field);
        SetParameterAttribute("StepPostProcessFunction","parameter-group","Search" );

        AddOutputParameter(PerPinMeasurements, "PerPinMeasurements");
        SetParameterAttribute("PerPinMeasurements", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing per pin measurement values";
        SetParameterAttribute("PerPinMeasurements", "tooltip", text_field);
        text_field = "PerPinMeasurements - Output multisite floating point array containing ";
        text_field += "per pin measurement values.";
        SetParameterAttribute("PerPinMeasurements", "description", text_field);
        SetParameterAttribute("PerPinMeasurements","parameter-group","Search" );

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

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;

        // create local copy of search object
        local_search = Search::Create(); 
    }

} // namespace LTXC

