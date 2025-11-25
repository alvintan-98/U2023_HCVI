// *************************************************************************************
//  Module      : FreqTest.cpp
//  Description : Frequency test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "FreqTest.h"

namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::FreqTest)

    TM_RETURN FreqTest::Execute()
    {
        TMResultM pattern_result = TM_NOTEST;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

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

            if (PresetPatterns.Length()) {
                if (PresetTestPins.GetNumPins() > 0)
                    RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
            }

            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterSetup.Execute();
            }
            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "FreqTest","",UTL_VOID));
    
            if (PresetPatterns.Length()) {
                if (OverridePatternFails) {
                    DIGITAL.ExecutePattern(PresetPatterns);
                }
                else {
                    pattern_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
                    if (PresetLimitSource==USE_LOCAL_LIMITS) {
                        StringS PresetFailBinName = (PresetFailBin.Valid()) ? PresetFailBin.GetName() : StringS(UTL_VOID);
                        local_result = DLOG.Functional(PresetTestPins, pattern_result, PresetDatalogText, PresetFailBinName, UTL_VOID, 
                                                       PresetPatternMinorID, PresetExpectedResult,!DisablePatternDatalog);
                    } else
                        local_result = DLOG.FunctionalLS(pattern_result,PresetLimitStructure,PresetExpectedResult,!DisablePatternDatalog);
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) {
                        RunTime.Breakpoint("OnFail",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"OnFail", "FreqTest","PresetPatterns",local_result));
                    }
                }
            }

            {
                SetupContext cxt;            
                if (PresetPinsHigh.GetNumPins() > 0) 
                    DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);

                if (PresetPinsLow.GetNumPins() > 0) 
                    DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
            }

            if (CallAfterPreset.Valid()) {
                if (CheckReturnType(CallAfterPreset, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterPreset.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterPreset.Execute();
            }
            RunTime.Breakpoint("AfterPreset",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "FreqTest","",UTL_VOID)+PresetPatterns);

            { // start measure context block
                if (MethodOfTest == ASYNCHRONOUS)
                    TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,
                                                SimulatedPerPinMeasurements);
                else {
                    TMU.Connect(TestPins, TMU_DIGITAL_TO_DUT);
                    TMU.MeasureFrequencyByCount(TestPins, PresetPatterns, 
                                                SampleSize, MaxExpectedFrequency, TriggerLocation, PerPinMeasurements,
                                                SimulatedPerPinMeasurements);
                }

                // process datalog
                if (TestLimitSource != USE_LIMIT_STRUCT) {
                    StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
                    local_result = DLOG.Value(TestPins, PerPinMeasurements, FloatM1D(TestPins.GetNumPins(),LowLimit), 
                                              FloatM1D(TestPins.GetNumPins(),HighLimit), PerPinMeasurements.GetUnits(),
                                              DatalogText, FailBinName, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
                } else
                    local_result = DLOG.ValueLS(TestPins, PerPinMeasurements, LimitStructure, !DisableDatalog);

                // store per-pin measurements
                if (EnablePerPinMeasurements) {
                    TMU.ReadPulseCount(TestPins, NumberOfPulses, SimulatedNumberOfPulses);
                    TMU.ReadGateTime(TestPins, GateTime, SimulatedGateTime);
                    TMU.ReadResolution(TestPins, MeasureResolution, SimulatedMeasureResolution);
                }
                SetParamPtr();
                CallbackFunction callback(Callback);
                if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "FreqTest","",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }
            }

            test_result = DLOG.AccumulateResults(test_result, local_result);

            // execute optional CallAtEnd function call
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAtEnd.Execute();
            }

            if (MethodOfTest == SYNCHRONOUS)
                TMU.Disconnect(TestPins);

            if (!ExecuteSitesSerially)
                break;
        }

        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        if (PresetPatterns.Length())
            if (PresetTestPins.GetNumPins() > 0)
                RunTime.GetActivePatternSetup().SetActivePins(UTL_VOID);

        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID)
            test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM FreqTest::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;
        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
        StringS PresetFailBinName = (PresetFailBin.Valid()) ? PresetFailBin.GetName() : StringS(UTL_VOID);
        
        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        } else {
            if (!LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
                error_message = "TestPins pin type must be DIGITAL_PINS, VI_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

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

        if (PresetTestPins.GetNumPins() > 0) {
            if (!LTXC::VerifyBasicTypes(PresetTestPins, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(PresetTestPins, VI_PINS)) {
                error_message = "PresetTestPins pin type must be DIGITAL_PINS, VI_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, PresetTestPins, NO_SITES, PresetTestPins);
                param_check_status = false;
            }
            if (PresetPatterns.Length()) {
                RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
                if (OverridePatternFails) 
                    DIGITAL.ExecutePattern(PresetPatterns);
                else
                    TMResultM pattern_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
            } else if (MethodOfTest == SYNCHRONOUS) {
                error_message = "PresetPatterns is not specified or is empty.";
                error_message += "This field is required when MethodOfTest is SYNCHRONOUS.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, PresetPatterns, NO_SITES, TestPins);
                param_check_status = false;
            }
        } else if (PresetPatterns.Length()) {
            error_message = "PresetTestPins is not specified or is empty." ;
            error_message += "This field is required when PresetPatterns is specified.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, PresetTestPins, NO_SITES, PresetPatterns);
            param_check_status = false;
        }

        if (PresetLimitSource==USE_LOCAL_LIMITS) {
            if ((PresetFailBinName.Length()>0) && (!PresetFailBin.Valid())) {
                error_message = "PresetFailBin is not a valid Bin. " ;
                ERR.ReportError(ERR_INVALID_OBJECT,error_message,PresetFailBin,NO_SITES,UTL_VOID);
            }
        } else if (PresetLimitSource == USE_LIMIT_STRUCT) {
            if (!PresetLimitStructure.Valid()) {
                error_message = "PresetLimitStructure is not valid or is empty. A valid LimitStruct object is required when PresetLimitSource = USE_LIMIT_STRUCT.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, PresetLimitStructure, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        } else {
            error_message = "PresetLimitSource is not valid or is empty. A valid LIMITS_TYPE_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, PresetLimitSource, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        
        if (PresetPinsHigh.GetNumPins() > 0)  {
            if (!LTXC::VerifyBasicTypes(PresetPinsHigh, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(PresetPinsHigh, VI_PINS)) {
                error_message = "PresetPinsHigh pin type must be DIGITAL_PINS, VI_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, PresetPinsHigh, NO_SITES, PresetPinsHigh);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);
        }

        if (PresetPinsLow.GetNumPins() > 0)  {
            if (!LTXC::VerifyBasicTypes(PresetPinsLow, DIGITAL_PINS)
            &&  !LTXC::VerifyBasicTypes(PresetPinsLow, VI_PINS)) {
                error_message = "PresetPinsLow pin type must be DIGITAL_PINS, VI_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, PresetPinsLow, NO_SITES, PresetPinsLow);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
        }

        if (CallAfterPreset != UTL_VOID && !CallAfterPreset.Valid()) {
            error_message = "CallAfterPreset is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterPreset, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!MaxExpectedFrequency.Valid()) {
            error_message = "MaxExpectedFrequency is not valid or is empty. A valid MaxExpectedFrequency is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxExpectedFrequency, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (MethodOfTest == ASYNCHRONOUS)
            TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,
                                        SimulatedPerPinMeasurements);
        else if (MethodOfTest == SYNCHRONOUS) {
            Object obj = Object::Find(TriggerLocation);
            if (obj.GetType() != OBJ_PATTERN && obj.GetType() != OBJ_PATTERN_BURST) {
                if (TriggerLocation.Valid()) 
                    TMU.MeasureFrequencyByCount(TestPins, PresetPatterns, 
                                                SampleSize, MaxExpectedFrequency, TriggerLocation, PerPinMeasurements,
                                                SimulatedPerPinMeasurements);
                else {
                    error_message = "TriggerLocation is not valid or is empty. A valid TriggerLocation is required.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TriggerLocation, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
            }
            else {
                error_message = "TriggerLocation is not valid or is a pattern object. The TriggerLocation should be a valid pattern label.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TriggerLocation, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        } else {
            error_message = "MethodOfTest is not valid or is empty. A valid FREQ_TEST_METHOD_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MethodOfTest, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (EnablePerPinMeasurements) {
            TMU.ReadPulseCount(TestPins, NumberOfPulses, SimulatedNumberOfPulses);
            TMU.ReadGateTime(TestPins, GateTime, SimulatedGateTime);
            TMU.ReadResolution(TestPins, MeasureResolution, SimulatedMeasureResolution);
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

    FreqTest *FreqTest::ParamPtr;

    TMResultM FreqTest::Callback()
    {
        FloatM1D per_pin_measurements;
        if (ParamPtr->MethodOfTest == ASYNCHRONOUS)
            TMU.MeasureFrequencyByCount(ParamPtr->TestPins, ParamPtr->SampleSize, ParamPtr->MaxExpectedFrequency, per_pin_measurements,
                                        ParamPtr->SimulatedPerPinMeasurements);
        else
            TMU.MeasureFrequencyByCount(ParamPtr->TestPins, ParamPtr->PresetPatterns, 
                                        ParamPtr->SampleSize, ParamPtr->MaxExpectedFrequency, ParamPtr->TriggerLocation, per_pin_measurements,
                                        ParamPtr->SimulatedPerPinMeasurements);
        TMResultM local_result = TM_NOTEST;
        if (ParamPtr->TestLimitSource != USE_LIMIT_STRUCT) {
            StringS FailBinName = (ParamPtr->FailBin.Valid()) ? ParamPtr->FailBin.GetName() : StringS(UTL_VOID);
            local_result = DLOG.Value(ParamPtr->TestPins, per_pin_measurements, FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->LowLimit), 
                       FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->HighLimit), UTL_VOID, ParamPtr->DatalogText, FailBinName, UTL_VOID, 
                       ParamPtr->MinorID, ER_PASS, !ParamPtr->run_time_characterization);
        } else
            local_result = DLOG.ValueLS(ParamPtr->TestPins, ParamPtr->PerPinMeasurements, ParamPtr->LimitStructure, !ParamPtr->run_time_characterization);

       return local_result;
    }

    // To translate the block ascii string
    StringS FreqTest::TranslateMethodArguments(const StringS &blockStr) const
    {
        return (UTL_VOID);
    }

    FreqTest::FreqTest()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

        AddInputParameter(ShowPresetArgs, "ShowPresetArgs", "FALSE");
        text_field = "Displays Preset method arguments when set to TRUE";
        SetParameterAttribute("ShowPresetArgs", "tooltip", text_field);
        text_field = "ShowPresetArgs - Boolean expression that enables display of Preset ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowPresetArgs", "description", text_field);
        SetParameterAttribute("ShowPresetArgs","parameter-group","Display" );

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

        AddInputParameter(PresetPatterns, "PresetPatterns");
        SetParameterAttribute("PresetPatterns", "display-if", "..ShowPresetArgs");
        SetParameterAttribute("PresetPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "PresetPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed during device preset or during synchronous testing. The Pattern or ";
        text_field += "PatternBurst must exist in the PatternSetup or PatternSequence object specified ";
        text_field += "in the test object Entry Objects fields.";
        SetParameterAttribute("PresetPatterns", "description", text_field);
        SetParameterAttribute("PresetPatterns","parameter-group","Preset Patterns" );
        SetParameterAttribute("PresetPatterns","use-finders","Pattern, PatternBurst" );

        AddInputParameter(PresetTestPins, "PresetTestPins");
        SetParameterAttribute("PresetTestPins", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Pin expression listing pins to be tested during preset pattern execution";
        SetParameterAttribute("PresetTestPins", "tooltip", text_field);
        text_field = "PresetTestPins - A required pin expression that contains the list of pins ";
        text_field += "to be tested during preset pattern execution. ";
        text_field += "This parameter is required if PresetPatterns is specified.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        SetParameterAttribute("PresetTestPins", "description", text_field);
        SetParameterAttribute("PresetTestPins","parameter-group","Preset Patterns" );

        AddInputParameter(OverridePatternFails, "OverridePatternFails", "FALSE");
        SetParameterAttribute("OverridePatternFails", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        SetParameterAttribute("OverridePatternFails", "tooltip", "Ignores patterns failures when set to TRUE");
        text_field = "OverridePatternFails - Boolean expression that causes the pattern to be executed ";
        text_field += "ignoring failures if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("OverridePatternFails", "description", text_field);
        SetParameterAttribute("OverridePatternFails","parameter-group","Preset Patterns" );

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Disables datalog output when set to TRUE";
        SetParameterAttribute("DisablePatternDatalog", "tooltip", text_field);
        text_field = "DisablePatternDatalog - Boolean expression that suppresses datalog generation ";
        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("DisablePatternDatalog", "description", text_field);
        SetParameterAttribute("DisablePatternDatalog","parameter-group","Preset Patterns" );

        AddInputParameter(PresetLimitSource, "PresetLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        SetParameterAttribute("PresetLimitSource", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Enumerated type that selects the test setup and limits used for the preset pattern execution (if any).";
        SetParameterAttribute("PresetLimitSource", "tooltip", text_field);
        text_field = "PresetLimitSource - Selects one of two test setups and one of three test limits for this block.<br>";
        text_field += "Available PresetLimitSource are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
        text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>The test setup and limits are defined locally to the block. </td></tr>";
        text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>The test setup is defined in the Levels Object DCTest column and the test limits are defined in the associated LimitStructure. </td></tr></table>";
        text_field += "The default value is USE_LOCAL_LIMITS.";
        SetParameterAttribute("PresetLimitSource", "description", text_field);
        SetParameterAttribute("PresetLimitSource","parameter-group","Preset Limits" );

        AddInputParameter(PresetExpectedResult, "PresetExpectedResult", "EXPECTED_RESULT:ER_PASS");
        SetParameterAttribute("PresetExpectedResult", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Sets expected result for PresetPatterns execution";
        SetParameterAttribute("PresetExpectedResult", "tooltip", text_field);
        text_field = "PresetExpectedResult - EXPECTED_RESULT expression that defines expected result of PresetPatterns execution. ";
        text_field += "If set to ER_FAIL then a failing pattern results in a passing datalog. The default value for this parameter is ER_PASS.";
        SetParameterAttribute("PresetExpectedResult", "description", text_field);
        SetParameterAttribute("PresetExpectedResult","parameter-group","Preset Limits" );

        AddInputParameter(PresetPatternMinorID, "PresetPatternMinorID");
        SetParameterAttribute("PresetPatternMinorID", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE) AND (..PresetLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");
        text_field = "Minor ID used in preset pattern datalog test ID calculation.";
        SetParameterAttribute("PresetPatternMinorID", "tooltip", text_field);
        text_field = "PresetPatternMinorID - integer expression added to the test object major ID to calculate the ";
        text_field += "datalog test ID during preset pattern execution. The value specified has additional ";
        text_field += "functionality as shown in the following table:";
        text_field += "<table border=1><tr><td><b>MinorID</b></td><td><b>Effect</b></td></tr>";
        text_field += "<tr><td>(empty)</td><td>System algorithm used to set the minor ID for all pins datalogged</td></tr>";
        text_field += "<tr><td>integer</td><td>Value used as the minor ID for all pins datalogged</td></tr>";
        text_field += "<tr><td>-integer</td><td>Ones compliment of the value is used as the minor ID.</td></tr></table>";
        SetParameterAttribute("PresetPatternMinorID", "description", text_field);
        SetParameterAttribute("PresetPatternMinorID", "needs-minor-id-init", "");
        SetParameterAttribute("PresetPatternMinorID","parameter-group","Preset Limits" );

        AddInputParameter(PresetDatalogText, "PresetDatalogText");
        SetParameterAttribute("PresetDatalogText", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE) AND (..PresetLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");
        text_field = "Text to be used for datalogging.";
        SetParameterAttribute("PresetDatalogText", "tooltip", text_field);
        text_field = "PresetDatalogText - string used to determine the test name for the test. ";
        text_field += "If this is empty then the default text based on the current ";
        text_field += "TestGroup, Block and in some cases pins will be passed to the ";
        text_field += "datalog engine.";
        SetParameterAttribute("PresetDatalogText", "description", text_field);
        SetParameterAttribute("PresetDatalogText", "parameter-group","Preset Limits" );

        AddInputParameter(PresetFailBin, "PresetFailBin");
        SetParameterAttribute("PresetFailBin", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE) AND (..PresetLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");
        text_field = "Bin to be used for datalogging.";
        SetParameterAttribute("PresetFailBin", "tooltip", text_field);
        text_field = "PresetFailBin - Bin object used to determine the bin for the test. ";
        text_field += "If this is empty then no bin will be passed to the datalog engine and ";
        text_field += "the user should implement binning another way.";
        SetParameterAttribute("PresetFailBin", "description", text_field);
        SetParameterAttribute("PresetFailBin", "parameter-group","Preset Limits" );

        AddInputParameter(PresetLimitStructure, "PresetLimitStructure");
        SetParameterAttribute("PresetLimitStructure", "restrict-type", "LimitStruct");
        SetParameterAttribute("PresetLimitStructure", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE) AND (..PresetLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT)");
        text_field = "LimitStructure - An optional limit structure that defines the test limits";
        SetParameterAttribute("PresetLimitStructure", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("PresetLimitStructure", "description", text_field);
        SetParameterAttribute("PresetLimitStructure", "parameter-group","Preset Limits" );

        AddInputParameter(PresetPinsHigh, "PresetPinsHigh");
        SetParameterAttribute("PresetPinsHigh", "display-if", "..ShowPresetArgs");
        text_field = "Pins to force high during device preset";
        SetParameterAttribute("PresetPinsHigh", "tooltip", text_field);
        text_field = "PresetPinsHigh - An optional list of pins to force high during device preset. ";
        text_field += "This preset occurs after preset pattern execution but before PresetPinsLow.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        SetParameterAttribute("PresetPinsHigh", "description", text_field);
        SetParameterAttribute("PresetPinsHigh","parameter-group","Preset Pins" );

        AddInputParameter(PresetPinsLow, "PresetPinsLow");
        SetParameterAttribute("PresetPinsLow", "display-if", "..ShowPresetArgs");
        text_field = "Pins to force low during device preset";
        SetParameterAttribute("PresetPinsLow", "tooltip", text_field);
        text_field = "PresetPinsLow - An optional list of pins to force low during device preset. ";
        text_field += "This preset occurs after preset pattern execution and PresetPinsHigh.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        SetParameterAttribute("PresetPinsLow", "description", text_field);
        SetParameterAttribute("PresetPinsLow","parameter-group","Preset Pins" );

        AddInputParameter(CallAfterPreset, "CallAfterPreset");
        SetParameterAttribute("CallAfterPreset", "display-if", "..ShowPresetArgs");
        text_field = "Optional FunctionCall executed after the preset has been performed, but prior to performing the test";
        SetParameterAttribute("CallAfterPreset", "tooltip", text_field);
        text_field = "CallAfterPreset - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after preset activities ";
        text_field += "have been completed, but prior to performing the test.<br>";
        text_field += "If the CallAfterPreset routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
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
        SetParameterAttribute("CallAfterPreset", "description", text_field);
        SetParameterAttribute("CallAfterPreset","parameter-group","Preset" );

        AddInputParameter(EnablePerPinMeasurements, "EnablePerPinMeasurements", "FALSE");
        SetParameterAttribute("EnablePerPinMeasurements", "display-if", "..ShowAdditionalArgs");
        text_field = "Collects additional per pin information when set to TRUE";
        SetParameterAttribute("EnablePerPinMeasurements", "tooltip", text_field);
        text_field = "EnablePerPinMeasurements - Boolean expression that controls collection of additional ";
        text_field += "measurement details if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("EnablePerPinMeasurements", "description", text_field);
        SetParameterAttribute("EnablePerPinMeasurements","parameter-group","Execution" );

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
        text_field = "Low test limit (Hz)";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression of type Hertz that ";
        text_field += "specifies the low limit to compare the measured value against.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
        SetParameterAttribute("HighLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High test limit (Hz)";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression of type Hertz that ";
        text_field += "specifies the high limit to compare the measured value against.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        AddInputParameter(DatalogText, "DatalogText");
        SetParameterAttribute("DatalogText", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Text to be used for datalogging.";
        SetParameterAttribute("DatalogText", "tooltip", text_field);
        text_field = "DatalogText - string used to determine the test name for the test. ";
        text_field += "If this is empty then the default text based on the current ";
        text_field += "TestGroup, Block and in some cases pins will be passed to the ";
        text_field += "datalog engine.";
        SetParameterAttribute("DatalogText", "description", text_field);
        SetParameterAttribute("DatalogText", "parameter-group","Limits" );

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Bin to be used for datalogging.";
        SetParameterAttribute("FailBin", "tooltip", text_field);
        text_field = "FailBin - Bin object used to determine the bin for the test. ";
        text_field += "If this is empty then no bin will be passed to the datalog engine and ";
        text_field += "the user should implement binning another way.";
        SetParameterAttribute("FailBin", "description", text_field);
        SetParameterAttribute("FailBin", "parameter-group","Limits" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method. ";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Measurement" );

        AddInputParameter(MethodOfTest, "MethodOfTest", "FREQ_TEST_METHOD_ENUM:ASYNCHRONOUS");
        text_field = "Selects measurement type";
        SetParameterAttribute("MethodOfTest", "tooltip", text_field);
        text_field = "MethodOfTest - FREQ_TEST_METHOD_ENUM expression selects test measurement type. ";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>ASYNCHRONOUS</td><td>Performs an asynchronous measurement</td></tr>";
        text_field += "<tr><td>SYNCHRONOUS</td><td>Performs a measurement synchronous to a pattern exectution</td></tr></table>";
        text_field += "The default value for this parameter is ASYNCHRONOUS. The ASYNCHRONOUS selection requires user to ";
	text_field += "call TMU.Connect() before, and TMU.Disconnect() after the execution of the FreqTest method. ";
        text_field += "For both methods, the user is expected to make sure the pattern finishes and comes to IDLE ";
        text_field += "or Keep Alive state before TMU.Disconnect() gets called. This can be done in the CallAtEnd."; 
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest","parameter-group","Measurement" );

        AddInputParameter(TriggerLocation, "TriggerLocation", "");
        SetParameterAttribute("TriggerLocation", "display-if", "..MethodOfTest=FREQ_TEST_METHOD_ENUM:SYNCHRONOUS");
        text_field = "Pattern label within PresetPatterns which specifies the trigger location.";
        SetParameterAttribute("TriggerLocation", "tooltip", text_field);
        text_field = "The trigger location is used to trigger the measurement at a specific location "; 
        text_field += "within a pattern burst. This field needs to be a valid pattern label within PresetPatterns.";
        SetParameterAttribute("TriggerLocation", "description", text_field);
        SetParameterAttribute("TriggerLocation","parameter-group","Measurement" );

        MaxExpectedFrequency.SetUnits("Hz");
        AddInputParameter(MaxExpectedFrequency, "MaxExpectedFrequency", "0Hz");
        text_field = "Maximum expected frequency used to select measurement range";
        SetParameterAttribute("MaxExpectedFrequency", "tooltip", text_field);
        text_field = "MaxExpectedFrequency - A floating point expression of type Hertz that is used ";
        text_field += "to select the frequency measurement range. ";
        text_field += "The default for this parameter is 0Hz which results in automatic selection of the ";
        text_field += "measurement range. The user is highly encouraged to specify the expected measurement ";
        text_field += "value because automatic range selection may result in non-optimal measurement.";
        text_field += "If the default value for this parameter is selected, the user-specified PulseCount ";
        text_field += "will be ignored.";
        SetParameterAttribute("MaxExpectedFrequency", "description", text_field);
        SetParameterAttribute("MaxExpectedFrequency","parameter-group","Measurement" );

        AddInputParameter(SampleSize, "SampleSize", "0");
        text_field = "The number of pulses to be considered for frequency measurement";
        SetParameterAttribute("SampleSize", "tooltip", text_field);
        text_field = "SampleSize - An unsigned integer that specifies the number of pulses to be ";
        text_field += "considered when measuring the frequency. The default for this parameter is 0 ";
        text_field += "which results in automatic selection of the number of pulses.<br>";
        text_field += "If the MaxExpectedFrequency parameter is defaulted or otherwise set ";
        text_field += "to zero, this parameter will be ignored.";
        SetParameterAttribute("SampleSize", "description", text_field);
        SetParameterAttribute("SampleSize","parameter-group","Measurement" );

        PerPinMeasurements.SetUnits("Hz");
        AddOutputParameter(PerPinMeasurements, "PerPinMeasurements");
        SetParameterAttribute("PerPinMeasurements", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing per pin measurement values";
        SetParameterAttribute("PerPinMeasurements", "tooltip", text_field);
        text_field = "PerPinMeasurements - Output multisite floating point array containing ";
        text_field += "per pin measurement values.";
        SetParameterAttribute("PerPinMeasurements", "description", text_field);
        SetParameterAttribute("PerPinMeasurements","parameter-group","Measurement" );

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

        AddInputParameter(SimulatedNumberOfPulses, "SimulatedNumberOfPulses");
        text_field = "Value returned in NumberOfPulses in simulation mode";
        SetParameterAttribute("SimulatedNumberOfPulses", "display-if", "..ShowAdditionalArgs");
        SetParameterAttribute("SimulatedNumberOfPulses", "tooltip", text_field);
        text_field = "SimulatedNumberOfPulses - Multisite integer array of values ";
        text_field += "to be returned in NumberOfPulses when in simulation mode.";
        SetParameterAttribute("SimulatedNumberOfPulses", "description", text_field);
        SetParameterAttribute("SimulatedNumberOfPulses","parameter-group","Simulation" );

        SimulatedGateTime.SetUnits("S");
        AddInputParameter(SimulatedGateTime, "SimulatedGateTime");
        SetParameterAttribute("SimulatedGateTime", "display-if", "..ShowAdditionalArgs");
        text_field = "Value returned in GateTime in simulation mode";
        SetParameterAttribute("SimulatedGateTime", "tooltip", text_field);
        text_field = "SimulatedGateTime - Multisite floating point array of values ";
        text_field += "to be returned in GateTime when in simulation mode.";
        SetParameterAttribute("SimulatedGateTime", "description", text_field);
        SetParameterAttribute("SimulatedGateTime","parameter-group","Simulation" );

        SimulatedMeasureResolution.SetUnits("Hz");
        AddInputParameter(SimulatedMeasureResolution, "SimulatedMeasureResolution");
        SetParameterAttribute("SimulatedMeasureResolution", "display-if", "..ShowAdditionalArgs");
        text_field = "Value returned in MeasureResolution in simulation mode";
        SetParameterAttribute("SimulatedMeasureResolution", "tooltip", text_field);
        text_field = "SimulatedMeasureResolution - Multisite floating point array of values ";
        text_field += "to be returned in MeasureResolution when in simulation mode.";
        SetParameterAttribute("SimulatedMeasureResolution", "description", text_field);
        SetParameterAttribute("SimulatedMeasureResolution","parameter-group","Simulation" );

        AddOutputParameter(NumberOfPulses, "NumberOfPulses");
        SetParameterAttribute("NumberOfPulses", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing per pin pulse counts";
        SetParameterAttribute("NumberOfPulses", "tooltip", text_field);
        text_field = "NumberOfPulses - Output multisite integer array containing ";
        text_field += "per pin pulse counts.";
        SetParameterAttribute("NumberOfPulses", "description", text_field);
        SetParameterAttribute("NumberOfPulses","parameter-group","Information" );

        GateTime.SetUnits("S");
        AddOutputParameter(GateTime, "GateTime");
        SetParameterAttribute("GateTime", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing actual gate time used";
        SetParameterAttribute("GateTime", "tooltip", text_field);
        text_field = "GateTime - Output multisite floating point array containing ";
        text_field += "per pin gate times used.";
        SetParameterAttribute("GateTime", "description", text_field);
        SetParameterAttribute("GateTime","parameter-group","Information" );

        MeasureResolution.SetUnits("Hz");
        AddOutputParameter(MeasureResolution, "MeasureResolution");
        SetParameterAttribute("MeasureResolution", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing actual measurement resolution";
        SetParameterAttribute("MeasureResolution", "tooltip", text_field);
        text_field = "MeasureResolution - Output multisite floating point array containing ";
        text_field += "per pin measurement resolution.";
        SetParameterAttribute("MeasureResolution", "description", text_field);
        SetParameterAttribute("MeasureResolution","parameter-group","Information" );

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
        AddLocalBreakpoint("AfterPreset");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;
    }
} // namespace LTXC
