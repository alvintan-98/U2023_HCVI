// *************************************************************************************
//  Module      : FocusCalibration.cpp
//  Description : Focus calibration test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "FocusCalibration.h"
extern UTL::TMResultM UTL_CalibrateFixture(const UTL::PinML& pins, const UTL::StringS& FileName, const UTL::BoolS& LoadFromFile);

namespace UTLTestProgSupport {
    extern  bool hasUserControlEnabled( const std::string &user_control );
}
    

namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::FocusCalibration)

    TM_RETURN FocusCalibration::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        if (LevelsSetup.Valid())
            LevelsSetup.Execute();

        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "FocusCalibration","",UTL_VOID));

	bool disablePhasedCal = UTLTestProgSupport::hasUserControlEnabled("Disable Phased Fixture Calibration");
        if (CalibrationType == CALIBRATE_TIMING)
            test_result = DIGITAL.CalibrateTiming(TestPins, CalibrationObject, LoadFromFile, TimingCalFileName);
        else {
	    if (disablePhasedCal) {
		//		std::cout << "###### Executing DIGITAL.CalibrateFixture" << std::endl;
		test_result = DIGITAL.CalibrateFixture(TestPins, FixtureCalFileName, LoadFromFile);
	    }
	    else {
		//		std::cout << "###### Executing UTL_CalibrateFixture" << std::endl;
		test_result = UTL_CalibrateFixture(TestPins, FixtureCalFileName, LoadFromFile);
	    }
        }

        if ((RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") ) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "FocusCalibration","",test_result));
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
 
        if (!RunTime.ConnectedToTester())
            test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM FocusCalibration::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status(true);

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        } else {
	    //            if (!(LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS) || LTXC::VerifyBasicTypes(TestPins, SERDES_PINS))) {
	    //                error_message = "TestPins pin type must be DIGITAL_PINS or SERDES_PINS. All pins must be of the same type or NULL_PINS.";
	    //                ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
	    //                param_check_status = false;
            //}
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CalibrationType == CALIBRATE_TIMING) {
            if (!CalibrationObject.Valid()) {
                error_message = "CalibrationObject is not valid or is empty. A valid CalibrationObject is required. ";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, CalibrationObject, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
            DIGITAL.CalibrateTiming(TestPins, CalibrationObject, LoadFromFile, TimingCalFileName);
        } else if (CalibrationType == CALIBRATE_FIXTURE) {
            if (FixtureCalFileName == UTL_VOID) {
                error_message = "CalibrationFile is not valid or is empty. A valid FixtureCalFileName is required. ";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FixtureCalFileName, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
	    bool disablePhasedCal = UTLTestProgSupport::hasUserControlEnabled("Disable Phased Fixture Calibration");
	    if (disablePhasedCal) {
		//		std::cout << "###### Executing DIGITAL.CalibrateFixture" << std::endl;
		DIGITAL.CalibrateFixture(TestPins, FixtureCalFileName, LoadFromFile);
	    }
	    else {
		//		std::cout << "###### Executing UTL_CalibrateFixture" << std::endl;
		UTL_CalibrateFixture(TestPins, FixtureCalFileName, LoadFromFile);
	    }
        } else {
            error_message = "CalibrationType is not valid or is empty. A valid FOCUS_CAL_TYPE_ENUM is required. ";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, CalibrationType, NO_SITES, UTL_VOID);
            param_check_status = false;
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

        return param_check_status;
    }

    FocusCalibration::FocusCalibration()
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

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be calibrated");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be calibrated by this test method.<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and SERDES_PINS. All pins must be of the same type.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Calibration" );

        AddInputParameter(CalibrationType, "CalibrationType", "FOCUS_CAL_TYPE_ENUM:CALIBRATE_TIMING");
        text_field = "Select calibration type";
        SetParameterAttribute("CalibrationType", "tooltip", text_field);
        text_field = "CalibrationType - FOCUS_CAL_TYPE_ENUM expression selects type of calibration to be performed.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Type</b></td></tr>";
        text_field += "<tr><td>CALIBRATE_TIMING</td><td>Calibrates timing with current timing and levels setup</td></tr>";
        text_field += "<tr><td>CALIBRATE_FIXTURE</td><td>Performs length calibration of Adapterboard</td></tr></table>";
        text_field += "The default value for this parameter is CALIBRATE_TIMING.";
        SetParameterAttribute("CalibrationType", "description", text_field);
        SetParameterAttribute("CalibrationType","parameter-group","Calibration" );

        AddInputParameter(CalibrationObject, "CalibrationObject");
        SetParameterAttribute("CalibrationObject", "display-if", "..CalibrationType = FOCUS_CAL_TYPE_ENUM:CALIBRATE_TIMING");
        text_field = "Timing calibration object name";
        SetParameterAttribute("CalibrationObject", "tooltip", text_field);
        text_field = "CalibrationObject - String parameter containing name of calibration object to store or load timing ";
        text_field += "calibration values to/from. ";
        text_field += "This field is only used for timing calibration.";
        SetParameterAttribute("CalibrationObject", "description", text_field);
        SetParameterAttribute("CalibrationObject","parameter-group","Calibration" );
        SetParameterAttribute("CalibrationObject","use-finders","Calibration" );

        AddInputParameter(TimingCalFileName, "TimingCalFileName");
        SetParameterAttribute("TimingCalFileName", "display-if", "..CalibrationType = FOCUS_CAL_TYPE_ENUM:CALIBRATE_TIMING");
        text_field = "Timing calibration file name";
        SetParameterAttribute("TimingCalFileName", "tooltip", text_field);
        text_field = "TimingCalFileName - Optional string parameter containing the name of the timing calibration file name to store ";
        text_field += "or load lengthcalibration values to/from. If specified, this name overrides the CalibrationObject naming.";
        SetParameterAttribute("TimingCalFileName", "description", text_field);
        SetParameterAttribute("TimingCalFileName","parameter-group","Calibration" );
        SetParameterAttribute("TimingCalFileName","use-finders","Calibration" );

        AddInputParameter(FixtureCalFileName, "FixtureCalFileName");
        SetParameterAttribute("FixtureCalFileName", "display-if", "..CalibrationType = FOCUS_CAL_TYPE_ENUM:CALIBRATE_FIXTURE");
        text_field = "Fixture calibration file name";
        SetParameterAttribute("FixtureCalFileName", "tooltip", text_field);
        text_field = "FixtureCalFileName - String parameter containing the name of the fixture calibration file to store ";
        text_field += "or load lengthcalibration values to/from. ";
        SetParameterAttribute("FixtureCalFileName", "description", text_field);
        SetParameterAttribute("FixtureCalFileName","parameter-group","Calibration" );
        SetParameterAttribute("FixtureCalFileName","use-finders","Calibration" );

        AddInputParameter(LoadFromFile, "LoadFromFile", "FALSE");
        text_field = "Selects load from file mode when set to TRUE";
        SetParameterAttribute("LoadFromFile", "tooltip", text_field);
        text_field = "LoadFromFile - Boolean expression that causes calibration values to be loaded from ";
        text_field += "file if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("LoadFromFile", "description", text_field);
        SetParameterAttribute("LoadFromFile","parameter-group","Calibration" );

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
    }
} // namespace LTXC
