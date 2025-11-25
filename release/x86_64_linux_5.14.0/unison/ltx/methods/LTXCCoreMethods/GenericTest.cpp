// *************************************************************************************
//  Module      : GenericTest.cpp
//  Description : Generic test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "GenericTest.h"

namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::GenericTest)

    TM_RETURN GenericTest::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        StringS error_message;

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
            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "GenericTest","",UTL_VOID));

            { //execution context
                SetParamPtr();

                run_time_characterization = false;
                local_result = GenericTest::ExecuteRows();
                test_result = DLOG.AccumulateResults(test_result, local_result);

                CallbackFunction callback(ExecuteRows);
                if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "GenericTest","",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }
            } // end of context

            // execute optional CallAtEnd function call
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

        // restore the sites you had when you were called to make sure all data gets back to Test Tool
        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        if (!RunTime.ConnectedToTester() && !SimulateRowResults)
            test_result = SimulatedTestResult;

        SetResult(test_result);

        return TM_HAS_RESULT;
    }

    GenericTest *GenericTest::ParamPtr;

    TMResultM GenericTest::ExecuteRows()
    {
        // Assume result execution of rows results in TM_PASS
        // unless one of the rows resolves to something else (other than TM_NOTEST)
        TMResultM block_result = TM_PASS;
        
        TMResultM local_result = TM_NOTEST;
        StringS error_message;

        // execute the rows in order if they are enabled
        IntS nrows = ParamPtr->RowEnable.GetSize();
        if (nrows > 0) {
          ParamPtr->RowResult.Resize(nrows);
          ParamPtr->RowResult = TM_NOTEST;
        }
        for (IntS row=0; row != ParamPtr->RowEnable.GetSize(); ++row)
        {
            // default result for the row of TM_NOTEST if it is not enabled
            TMResultM row_result  = TM_NOTEST;
            // execute Object if present
            if (ParamPtr->RowObject[row].Valid() && ParamPtr->RowEnable[row])
            {
                // assume enabled row result is TM_PASS unless row object returns otherwise
                row_result = TM_PASS;
                // need these next two lines if FunctionCall returns an Enum
                if (ParamPtr->RowObject[row].GetType() == SV_OBJECT)
                {
                    // get the Object for this row out of the ArrayOfObjectS and get it's type
                    Object current_row_object(ParamPtr->RowObject[row]);
                    OBJECT_TYPE current_row_object_type(current_row_object.GetType());

                    //Check what kind of Object we have and do the right thing
                    switch(current_row_object_type)
                    {
                        case OBJ_FUNCTION_CALL :
                            {
                                FunctionCall current_row_func_call(current_row_object);
                                // if it returns a TM_RESULT type then execute it and get the result
                                if(ParamPtr->CheckReturnType(current_row_func_call, SV_ENUM, UTL_VOID, "TM_RESULT"))
                                {
                                    local_result = TMResultM(current_row_func_call.Execute().GetEnumM());
                                    row_result   = DLOG.AccumulateResults(row_result, local_result);
                                }
                                else {
                                    // if function does not return a TM_RESULT just throw the result away
                                    current_row_func_call.Execute();
                                }
                            }
                            break;
                        case OBJ_LEVELS :
                            {
                                Levels current_row_levels(ParamPtr->RowObject[row]);
                                current_row_levels.Execute();
                            }
                            break;
                        default : 
                            {
                                IO.Print(error_message, "Object on row %d is not a valid object for this method.", row);
                                ERR.ReportError(ERR_INVALID_OBJECT, error_message, current_row_object, NO_SITES, UTL_VOID);
                            }
                    }
                }

                if (!ParamPtr->OverrideRowFails[row])
                {
                    block_result = DLOG.AccumulateResults(block_result, row_result);
                }

                RunTime.Breakpoint("AfterRow", "GenericTest: After row");
            }
            // save result of last execution into rows in Test Tool
            if (!ParamPtr->run_time_characterization)
                ParamPtr->RowResult[row] = row_result;
        }
        return block_result;
    }

    BoolM GenericTest::Initialize()
    {
        IntS nrows = RowEnable.GetSize();
        BoolM initialize_status = true;

        if (nrows != 0) {
            RowResult.Resize(nrows);
            RowResult = TM_NOTEST;
        }
        return initialize_status;
    }

    BoolM GenericTest::ParamCheck()
    {
        IntS nrows = RowEnable.GetSize();
        StringS error_message;
        BoolM param_check_status = true;

        StringS1D RowTags = RunTime.GetActiveTestBlockTagNames("RowEnable");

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

        // check the rows in order if they are enabled
        for (IntS row=0; row != nrows; ++row)
        {
            if (RowEnable[row])
            {
                // check Object if present and row is enabled
                if (RowObject[row].Valid())
                {
                    // need these next two lines if FunctionCall returns an Enum
                    if (RowObject[row].GetType() == SV_OBJECT)
                    {
                        // get the Object for this row out of the ArrayOfObjectS and get it's type
                        Object current_row_object(RowObject[row]);
                        OBJECT_TYPE current_row_object_type(current_row_object.GetType());

                        //Check what kind of Object we have and do the right thing
                        switch(current_row_object_type)
                        {
                            case OBJ_FUNCTION_CALL :
                                {
                                    FunctionCall current_row_func_call(RowObject[row]);
                                    // if it returns a TM_RESULT type then execute it and get the result
                                    IntS n_params = current_row_func_call.GetNumberOfParameters();
                                    if (!current_row_func_call.Valid())
                                    {
                                        if (RowTags[row].Valid() && (RowTags[row]!=""))
                                            IO.Print(error_message, "Object on row %s is not a valid FunctionCall object.", RowTags[row]);
                                        else
                                            IO.Print(error_message, "Object on row %d is not a valid FunctionCall object.", row);
                                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, RowObject, row, NO_SITES, UTL_VOID);
                                        param_check_status = false;
                                    }
                                }
                                break;
                            case OBJ_LEVELS :
                                {
                                    Levels current_row_levels(RowObject[row]);
                                    if (!current_row_levels.Valid())
                                    {
                                        if (RowTags[row].Valid() && (RowTags[row]!=""))
                                            IO.Print(error_message, "Object on row %s is not a valid Levels object.", RowTags[row]);
                                        else
                                            IO.Print(error_message, "Object on row %d is not a valid Levels object.", row);
                                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, RowObject, row, NO_SITES, UTL_VOID);
                                        param_check_status = false;
                                    }
                                }
                                break;
                            default : 
                                {
                                    if (RowTags[row].Valid() && (RowTags[row]!=""))
                                        IO.Print(error_message, "Object on row %s is not a valid object for this method.", RowTags[row]);
                                    else
                                        IO.Print(error_message, "Object on row %d is not a valid object for this method.", row);
                                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, RowObject, row, NO_SITES, UTL_VOID);
                                    param_check_status = false;
                                }
                        }
                    }
                }
                else {
                    if (RowTags[row].Valid() && (RowTags[row]!=""))
                        IO.Print(error_message, "RowObject on row %s is not a valid object or is empty. ", RowTags[row]);
                    else
                        IO.Print(error_message, "RowObject on row %d is not a valid object or is empty. ", row);
                    error_message += "This field is required when RowEnable is true.";
                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, RowObject, row, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
            }
        }

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAtEnd, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SimulateRowResults.Valid()) {
            error_message = "SimulateRowResults is not valid. A valid boolean value is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulateRowResults, NO_SITES, UTL_VOID);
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
    
    GenericTest::GenericTest()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

        AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially",  "FALSE");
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

        AddInputParameter(RowEnable,  "RowEnable",  "TRUE");
        SetParameterAttribute("RowEnable", "tooltip", "Enable execution of this row");
        text_field = "RowEnable - Set to TRUE to execute the object in this row. ";
        text_field += "A disabled row does not contribute to the result of the method. ";
        text_field += "The default value for this parameter is TRUE.";
        SetParameterAttribute("RowEnable", "description", text_field);
        SetParameterAttribute("RowEnable","parameter-group","Objects" );

        AddInputParameter(RowObject,  "RowObject");
        SetParameterAttribute("RowObject", "tooltip", "Object to be executed");
        text_field = "RowObject - Object reference specifying the Object to be executed on this row. ";
        text_field += "The Object must exist in the test program, and be executable. ";
        text_field += "The method currently supports FunctionCall and Levels objects.<br>";
        text_field += "If the RowObject routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the RowObject return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        SetParameterAttribute("RowObject", "description", text_field);
        SetParameterAttribute("RowObject", "restrict-type", "FunctionCall,Levels");
        SetParameterAttribute("RowObject","parameter-group","Objects" );

        AddInputParameter(OverrideRowFails,  "OverrideRowFails",  "FALSE");
        SetParameterAttribute("OverrideRowFails", "tooltip", "Ignores row Object failures when set to TRUE");
        text_field = "OverrideRowFails - Set to TRUE to ignore fails for this row. ";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("OverrideRowFails", "description", text_field);
        SetParameterAttribute("OverrideRowFails","parameter-group","Objects" );

        AddOutputParameter(RowResult,  "RowResult");
        SetParameterAttribute("RowResult", "tooltip", "Returned TM_RESULT from executed object");
        text_field = "RowResult - TM_RESULT returned from the executed Object. ";
        text_field += "If the executed object returns a TM_RESULT type it is placed here. ";
        text_field += "All other return types are ignored, and RowResult is set to TM_NOTEST.";
        SetParameterAttribute("RowResult", "description", text_field);
        SetParameterAttribute("RowResult","parameter-group","Objects" );

        AddInputParameter(SimulatedTestResult,  "SimulatedTestResult",  "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in ";
        text_field += "simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult","parameter-group","Simulation" );

        AddInputParameter(SimulateRowResults,  "SimulateRowResults",  "FALSE");
        SetParameterAttribute("SimulateRowResults", "display-if", "..ShowAdditionalArgs");
        text_field = "Use row results as method result in simulation mode";
        SetParameterAttribute("SimulateRowResults", "tooltip", text_field);
        text_field = "SimulateRowResults - Boolean value used to enable the use of row results ";
        text_field += "in simulation mode. The default value for this parameter is FALSE.";
        SetParameterAttribute("SimulateRowResults", "description", text_field);
        SetParameterAttribute("SimulateRowResults","parameter-group","Simulation" );

        AddInputParameter(CharacterizationEnable,  "CharacterizationEnable",  "FALSE");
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
        AddLocalBreakpoint("AfterRow");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;
    }

} // namespace LTXC
