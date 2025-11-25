// *************************************************************************************
//  Module      : Connections.cpp
//  Description : Connections test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "Connections.h"

namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::Connections)

    TM_RETURN Connections::Execute()
    {
        TMResultM local_result(TM_PASS);
        TMResultM test_result (TM_PASS);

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
            RunTime.Breakpoint("AfterSetup", "Connections: After setup");

            switch (PinControl) {
                case CONNECT_TO_DUT: {
                    if (LTXC::VerifyBasicTypes(TestPins, POWER_PINS)
                    ||  LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                        VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
                        VI.Gate(TestPins, VI_GATE_ON);
                    }
                    else if (LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS))
                        DIGITAL.Connect(TestPins, DIGITAL_DCL_TO_DUT);
                    else if (LTXC::VerifyBasicTypes(TestPins, SERDES_PINS))
                        SERDES.Connect(TestPins, SERDES_DCL_TO_DUT);
                    break;
                }
                case DISCONNECT_FROM_DUT: {
                    if (LTXC::VerifyBasicTypes(TestPins, POWER_PINS)
                    ||  LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                        VI.Gate(TestPins, VI_GATE_OFF_LOZ);
                        VI.Disconnect(TestPins);
                    }
                    else if (LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS))
                        DIGITAL.Disconnect(TestPins, DIGITAL_ALL_PATHS);
                    else if (LTXC::VerifyBasicTypes(TestPins, SERDES_PINS))
                        SERDES.Disconnect(TestPins, SERDES_DCL_TO_DUT);
                    break;
                }
                case ENABLE_HIGH: {
                    if (LTXC::VerifyBasicTypes(TestPins, CBIT_PINS))
                        CBIT.Open(TestPins);
                    break;
                }
                case ENABLE_LOW: {
                    if (LTXC::VerifyBasicTypes(TestPins, CBIT_PINS))
                        CBIT.Close(TestPins);
                    break;
                }
                case ENABLE_DUT_POWER: {
                    if (LTXC::VerifyBasicTypes(TestPins, RESOURCE_PINS)) {
                        OwnershipContext oc(OwnershipResourceSDUPower);
                        SYS.EnableDUTPower(TestPins);
                    }
                    break;
                }
                case DISABLE_DUT_POWER: {
                    if (LTXC::VerifyBasicTypes(TestPins, RESOURCE_PINS)) {
                        OwnershipContext oc(OwnershipResourceSDUPower); 
                       SYS.DisableDUTPower(TestPins);
                    }
                    break;
                }
                case NO_ACTION:
                default: {
                    break;
                }
            }
            RunTime.Breakpoint("AfterTest", "Connections: After pin action");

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

        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        if (!RunTime.ConnectedToTester())
            test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM Connections::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status(true);

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            if (!LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, POWER_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, VI_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, CBIT_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, SERDES_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, RESOURCE_PINS)) {
                error_message = "TestPins pin type must be ";
                error_message += "DIGITAL_PINS, POWER_PINS, VI_PINS, CBIT_PINS, SERDES_PINS or RESOURCE_PINS. ";
                error_message += "All pins must be of the same type or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall objectCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (PinControl != UTL_VOID) {
            switch (PinControl) {
                case CONNECT_TO_DUT: {
                    if (LTXC::VerifyBasicTypes(TestPins, POWER_PINS)
                    ||  LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                        VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
                        VI.Gate(TestPins, VI_GATE_ON);
                    }
                    else if (LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS))
                        DIGITAL.Connect(TestPins, DIGITAL_DCL_TO_DUT);
                    else if (LTXC::VerifyBasicTypes(TestPins, SERDES_PINS))
                        SERDES.Connect(TestPins, SERDES_DCL_TO_DUT);
                    else {
                        error_message = "The only CONNECT_TO_DUT pin types allowed are ";
                        error_message += "DIGITAL_PINS, POWER_PINS, SERDES_PINS and VI_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case DISCONNECT_FROM_DUT: {
                    if (LTXC::VerifyBasicTypes(TestPins, POWER_PINS)
                    ||  LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                        VI.Gate(TestPins, VI_GATE_OFF_LOZ);
                        VI.Disconnect(TestPins);
                    }
                    else if (LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS))
                        DIGITAL.Disconnect(TestPins, DIGITAL_ALL_PATHS);
                    else if (LTXC::VerifyBasicTypes(TestPins, SERDES_PINS))
                        SERDES.Disconnect(TestPins, SERDES_DCL_TO_DUT);
                    else {
                        error_message = "The only DISCONNECT_FROM_DUT pin types allowed are ";
                        error_message += "DIGITAL_PINS, POWER_PINS, SERDES_PINS and VI_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case ENABLE_HIGH: {
                    if (LTXC::VerifyBasicTypes(TestPins, CBIT_PINS))
                         CBIT.Open(TestPins);
                    else {
                        error_message = "The only ENABLE_HIGH pin type allowed is CBIT_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case ENABLE_LOW: {
                    if (LTXC::VerifyBasicTypes(TestPins, CBIT_PINS))
                        CBIT.Close(TestPins);
                    else {
                        error_message = "The only ENABLE_LOW pin type allowed is CBIT_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case ENABLE_DUT_POWER: {
                    if (LTXC::VerifyBasicTypes(TestPins, RESOURCE_PINS)) {
			OwnershipContext oc(OwnershipResourceSDUPower);
                        SYS.EnableDUTPower(TestPins);
		    }
                    else {
                        error_message = "The only ENABLE_DUT_POWER pin type allowed is RESOURCE_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case DISABLE_DUT_POWER: {
                    if (LTXC::VerifyBasicTypes(TestPins, RESOURCE_PINS)) {
			OwnershipContext oc(OwnershipResourceSDUPower);
                        SYS.DisableDUTPower(TestPins);
		    }
                    else {
                        error_message = "The only DISABLE_DUT_POWER pin type allowed is RESOURCE_PINS. ";
                        ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                        param_check_status = false;
                    }
                    break;
                }
                case NO_ACTION: break;
                default: {
                    error_message = "PinControl is not valid or is empty. A valid CONNECTION_ENUM is required.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, PinControl, NO_SITES, UTL_VOID);
                    param_check_status = false;
                    break;
                }
            }
        }
        else {
            error_message = "PinControl is not valid or is empty. A valid CONNECTION_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, PinControl, NO_SITES, UTL_VOID);
            param_check_status = false;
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

        return param_check_status;
    }

    Connections::Connections()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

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

        AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
        text_field = "Executes sites serially when set to TRUE";
        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
        text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
        text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
        SetParameterAttribute("ExecuteSitesSerially","parameter-group","Execution" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be connected or disconnected");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be connected or disconnected.<br>";
        text_field += "The only allowed pin types are ";
        text_field += "DIGITAL_PINS, POWER_PINS, VI_PINS, CBIT_PINS, SERDES_PINS and RESOURCE_PINS. ";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Connection" );

        AddInputParameter(PinControl, "PinControl", "CONNECTION_ENUM:NO_ACTION");
        text_field = "Selects pin action to be taken";
        SetParameterAttribute("PinControl", "tooltip", text_field);
        text_field = "PinControl - CONNECTION_ENUM expression selects pin action.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Action</b></td><td><b>Allowed Pin Types</td></tr>";
        text_field += "<tr><td>NO_ACTION</td><td>No action taken</td><td>All</td></tr>";
        text_field += "<tr><td>CONNECT_TO_DUT</td><td>Connect pin to DUT</td><td>Normal</td></tr>";
        text_field += "<tr><td>DISCONNECT_FROM_DUT</td><td>Disconnect pin from DUT</td><td>Normal</td></tr>";
        text_field += "<tr><td>ENABLE_HIGH</td><td>Open control relay driver</td><td>CBIT</td></tr>";
        text_field += "<tr><td>ENABLE_LOW</td><td>Close control relay driver</td><td>CBIT</td></tr>";
        text_field += "<tr><td>ENABLE_DUT_POWER</td><td>Enables DUT power supply</td><td>Resource</td></tr>";
        text_field += "<tr><td>DISABLE_DUT_POWER</td><td>Disables DUT power supply</td><td>Resource</td></tr></table>";
        text_field += "The default value for this parameter is NO_ACTION.";
        SetParameterAttribute("PinControl", "description", text_field);
        SetParameterAttribute("PinControl","parameter-group","Connection" );

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in ";
        text_field += "simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult","parameter-group","Simulation" );

        AddInputParameter(CallAtEnd, "CallAtEnd");
        text_field = "Optional FunctionCall object executed after performing the test";
        SetParameterAttribute("CallAtEnd", "tooltip", text_field);
        text_field = "CallAtEnd - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after completion of ";
        text_field += "the test execution and datalog activities.";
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
        AddLocalBreakpoint("AfterTest");
    }
} // namespace LTXC
