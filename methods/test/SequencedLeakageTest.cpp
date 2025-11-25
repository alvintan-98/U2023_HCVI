// *************************************************************************************
//  Module      : SequencedLeakageTest.cpp
//  Description : Sequenced Leakage test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2018.  All rights reserved.
// *************************************************************************************

#include "SequencedLeakageTest.h"
#include <math.h>

namespace AUTO
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(AUTO::SequencedLeakageTest)

    BoolM SequencedLeakageTest::Initialize()
    {
        SequenceName = RunTime.GetActiveTest().GetName() + StringS("__") + RunTime.GetActiveTestBlockName();
        VI.DeleteSequence(SequenceName);
        CreateSequence();
        return true;
    }

    void SequencedLeakageTest::CreateSequence()
    {
        if (VI.GetWaveletCount(SequenceName) == 0) {

            SitesContext cxt(LOADED_SITES_TYPE);  // sequence creation needs to be on loaded sites

            NumRowsInSequence = Voltage.GetSize();
            NumSamplesInSequence = 0;

            VI.DefineSequence(SequenceName, TestPins);

            FloatS ChangeRailsModeSettleTime = 5e-3;
            int NumExtraRows = 0;
            WaveletNo.clear();
            FloatS FirstNonZeroVoltage = 0;
            FloatS PreviousNonZeroVoltage = 0;

            for (int RowNo = 0; RowNo < NumRowsInSequence; ++RowNo) {

                FloatS voltage = Voltage[RowNo];
                FloatS duration = Duration[RowNo];
                FloatS currentLimit = CurrentLimit[RowNo];
                UnsignedS numSamplesInRow = NumSamples[RowNo];

                if (currentLimit == UTL_VOID)
                    currentLimit = DefaultCurrentLimit;

                if (numSamplesInRow == UTL_VOID) {
                    if (DefaultNumSamples != UTL_VOID)
                        numSamplesInRow = DefaultNumSamples;
                    else
                        numSamplesInRow = 0;
                }

                NumSamplesInSequence += numSamplesInRow;

                if (voltage != 0) {
                    if (FirstNonZeroVoltage == 0)
                        FirstNonZeroVoltage = voltage;
                    if (PreviousNonZeroVoltage * voltage < 0 and ChangeRailsModeSettleTime > 0) {
                        NumExtraRows += 1;
                        VI.AddWavelet(SequenceName, VILeakageWavelet(0, ChangeRailsModeSettleTime, UTL_VOID, false, 0));
                    }
                    PreviousNonZeroVoltage = voltage;
                    ChangeRailsModeSettleTime = 5e-3;
                }
                else
                    ChangeRailsModeSettleTime -= duration;

                VI.AddWavelet(SequenceName, VILeakageWavelet(voltage, duration, currentLimit, false, numSamplesInRow));
                WaveletNo.push_back(RowNo + NumExtraRows);
            }
            VI.EndSequence(SequenceName);

            if (FirstNonZeroVoltage > 0)
                RailsMode = VI_RAILS_POSITIVE;
            else
                RailsMode = VI_RAILS_NEGATIVE;

        }
    }

    TMResultM SequencedLeakageTest::Callback()
    {
        int numPins = ParamPtr->TestPins.GetNumPins();
        int numRowsInSequence = ParamPtr->NumRowsInSequence;
        ArrayOfFloatM1D average(numRowsInSequence, FloatM1D(numPins, 0));
        ArrayOfFloatM1D peak(numRowsInSequence, FloatM1D(numPins, 0));
        ArrayOfEnumM<TM_RESULT> rowResults(numRowsInSequence, TM_NOTEST);
        return ParamPtr->DoExecute(average, peak, rowResults);
    }

    TMResultM SequencedLeakageTest::DoExecute(ArrayOfFloatM1D & average, ArrayOfFloatM1D & peak, ArrayOfEnumM<TM_RESULT>& rowResults)
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        int NumPins = TestPins.GetNumPins();

        FloatM2D Samples;

        if (VI.GetRailsMode(TestPins) != RailsMode) {
            VI.ForceV(TestPins, 0.0);
            VI.SetRailsV(TestPins, UTL_VOID, UTL_VOID, RailsMode);
        }

        VI.StartSequence(SequenceName, TestPins);
        VI.Wait(TestPins);
        VI.ReadMeasureSamples(TestPins, Samples, Samples);

        int FirstSampleNo = 0;

        for (int RowNo = 0; RowNo < NumRowsInSequence; ++RowNo) {
            VILeakageWavelet Wavelet;
            VI.GetWaveletSettings(SequenceName, WaveletNo[RowNo], Wavelet);

            peak[RowNo].SetUnits("A");
            average[RowNo].SetUnits("A");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                SITE SiteNo = it.GetValue();

                double *pPeak;
                double *pAverage;
                double* pSamples;
                double *pEnd;

                peak[RowNo][SiteNo].GetPointers(pPeak, pEnd);
                average[RowNo][SiteNo].GetPointers(pAverage, pEnd);

                for (int PinNo = 0; PinNo < NumPins; ++PinNo) {
                    double InvalidValue = VI.GetInvalidMeasureValue(TestPins)[PinNo][SiteNo];

                    if (Wavelet.NumSamples) {

                        double AverageValue = 0;
                        double PeakValue = 0;

                        Samples[SiteNo][PinNo].GetPointers(pSamples, pEnd);

                        bool InvalidValueDetected = false;

                        for (int SampleNo = 0; SampleNo < Wavelet.NumSamples; ++SampleNo) {
                            double SampleValue = pSamples[FirstSampleNo + SampleNo];

                            if (SampleValue == InvalidValue) {
                                InvalidValueDetected = true;
                                break;
                            }

                            AverageValue += SampleValue;
                            if (fabs(SampleValue) > fabs(PeakValue))
                                PeakValue = SampleValue;
                        }

                        if (InvalidValueDetected) {
                            pAverage[PinNo] = pPeak[PinNo] = InvalidValue;
                        }
                        else {
                            pAverage[PinNo] = AverageValue / Wavelet.NumSamples;
                            pPeak[PinNo] = PeakValue;
                        }
                    }
                    else {
                        pAverage[PinNo] = pPeak[PinNo] = InvalidValue;
                    }
                }
            }

            FirstSampleNo += Wavelet.NumSamples;
        }

        for (int RowNo = 0; RowNo < NumRowsInSequence; ++RowNo) {
            VILeakageWavelet wavelet;
            VI.GetWaveletSettings(SequenceName, WaveletNo[RowNo], wavelet);

            if (wavelet.NumSamples) {
                if (AverageCurrentLimit[RowNo] != UTL_VOID) {
                    LimitStruct limitStruct = LimitStruct(AverageCurrentLimit[RowNo]);
                    if (limitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) {
                        local_result = DLOG.ArrayLS(TestPins, average[RowNo], limitStruct, !DisableDatalog and !run_time_characterization);
                    }
                    else {
                        local_result = DLOG.ValueLS(TestPins, average[RowNo], limitStruct, !DisableDatalog and !run_time_characterization);
                    }
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (!run_time_characterization) {
                        rowResults[RowNo] = DLOG.AccumulateResults(rowResults[RowNo], local_result);
                    }
                }
                if (PeakCurrentLimit[RowNo] != UTL_VOID) {
                    LimitStruct limitStruct = LimitStruct(PeakCurrentLimit[RowNo]);
                    if (limitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) {
                        local_result = DLOG.ArrayLS(TestPins, peak[RowNo], limitStruct, !DisableDatalog and !run_time_characterization);
                    }
                    else {
                        local_result = DLOG.ValueLS(TestPins, peak[RowNo], limitStruct, !DisableDatalog and !run_time_characterization);
                    }
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                    if (!run_time_characterization) {
                        rowResults[RowNo] = DLOG.AccumulateResults(rowResults[RowNo], local_result);
                    }
                }
            }
        }

        if (!RunTime.ConnectedToTester()) {
            if (!SimulateRowResults)
                test_result = SimulatedTestResult;

            for (int RowNo = 0; RowNo < NumRowsInSequence; ++RowNo) {

                VILeakageWavelet wavelet;
                VI.GetWaveletSettings(SequenceName, WaveletNo[RowNo], wavelet);

                if (wavelet.NumSamples) {
                    if (AverageCurrentLimit[RowNo] != UTL_VOID) {
                        average[RowNo] = LimitStruct(AverageCurrentLimit[RowNo]).GetSimulateValue().GetFloatM();
                    }

                    if (PeakCurrentLimit[RowNo] != UTL_VOID) {
                        peak[RowNo] = LimitStruct(PeakCurrentLimit[RowNo]).GetSimulateValue().GetFloatM();
                    }
                }
            }
        }

        return test_result;
    }

    TM_RETURN SequencedLeakageTest::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        CreateSequence();
        int NumPins = TestPins.GetNumPins();

        Sites SavedSites = ActiveSites;

        AverageResult = ArrayOfFloatM1D(NumRowsInSequence, FloatM1D(NumPins, 0));
        PeakResult = ArrayOfFloatM1D(NumRowsInSequence, FloatM1D(NumPins, 0));
        RowResult = ArrayOfEnumM<TM_RESULT>(NumRowsInSequence, TM_NOTEST);

        for (SiteIter site_iter = SavedSites.Begin(); !site_iter.End(); ++site_iter) {

            if (ExecuteSitesSerially)
                RunTime.SetActiveSites(site_iter.GetValue());

            if (Connection == AUTOMATIC)
                VI.Connect(TestPins, VI_TO_DUT, VI_MODE_LOCAL);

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
            RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "SequencedLeakageTest", "", UTL_VOID));

            SetParamPtr();
            run_time_characterization = false;
            local_result = DoExecute(AverageResult, PeakResult, RowResult);
            test_result = DLOG.AccumulateResults(test_result, local_result);

            CallbackFunction callback(Callback);
            if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
                StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "SequencedLeakageTest","",local_result));
            }
            if (CharacterizationObject.Valid() && CharacterizationEnable) {
                run_time_characterization = true;
                CharacterizationObject.Execute();
                run_time_characterization = false;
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

            if (Connection == AUTOMATIC)
                VI.Disconnect(TestPins, true);

            if (!ExecuteSitesSerially)
                break;
        }

        // restore the sites you had when you were called to make sure all data gets back to Test Tool
        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        SetResult(test_result);

        return TM_HAS_RESULT;
    }

    BoolM SequencedLeakageTest::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        for (IntS RowNo = 0; RowNo != Voltage.GetSize(); ++RowNo) {
            if (Voltage.Valid()) {
                if (Voltage[RowNo] == UTL_VOID) {
                    IO.Print(error_message, "Voltage on RowNo %d is not a valid.", RowNo);
                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, Voltage, RowNo, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
                else if (Voltage[RowNo].GetUnits() != "V") {
                    error_message = "Voltage must be of type Volts.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Voltage, RowNo, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }

            }
            if (Duration.Valid()) {
                if (Duration[RowNo] == UTL_VOID) {
                    IO.Print(error_message, "Duration on RowNo %d is not a valid.", RowNo);
                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, Duration, RowNo, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
                else if (Duration[RowNo].GetUnits() != "s") {
                    error_message = "Duration must be of type Seconds.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Duration, RowNo , NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
            }
            if (CurrentLimit.Valid()) {
                if (CurrentLimit[RowNo] != UTL_VOID) {
                    if (CurrentLimit[RowNo].GetUnits() != "A") {
                        error_message = "CurrentLimit must be of type Amps.";
                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, CurrentLimit, RowNo, NO_SITES, UTL_VOID);
                        param_check_status = false;
                    }
                }
            }
        }

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not valid or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        }
        else if (!LTXC::VerifyBasicTypes(TestPins, DIGITAL_PINS) && 
                 !LTXC::VerifyBasicTypes(TestPins, VI_PINS)) {
            error_message = "TestPins pin type must be ";
            error_message += "DIGITAL_PINS or VI_PINS. ";
            error_message += "All pins must be of the same type.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            BoolS pinValid = true;
            for (int pinNo = 0; pinNo < TestPins.GetNumPins() && pinValid; ++pinNo) {
                IntM slotNo = TestPins[pinNo].GetSlotNumber();
                BoolS slotValid;
                for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                    SITE SiteNo = site_iter.GetValue();
                    StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                    if (slotValid) {
                        pinValid = (hwType[0] == "AT1x");
                        if (!pinValid) {
                            error_message = "The only allowed pins are PHX_AT1x pins. ";
                            error_message += "All pins must be of the same type or NULL_PINS.";
                            ERR.ReportError(ERR_INVALID_PIN, error_message, TestPins, NO_SITES, TestPins);
                            param_check_status = false;
                        }
                    }
                }
            }
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterSetup, NO_SITES, UTL_VOID);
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

        if (!SimulateRowResults.Valid()) {
            error_message = "SimulateRowResults is not valid. A valid boolean value is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulateRowResults, NO_SITES, UTL_VOID);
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

    SequencedLeakageTest *SequencedLeakageTest::ParamPtr;

    SequencedLeakageTest::SequencedLeakageTest()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs", "parameter-group", "Display");

        AddInputParameter(ShowMeasurementResult, "ShowMeasurementResult", "FALSE");
        text_field = "Displays wavelet measurement results when set to TRUE";
        SetParameterAttribute("ShowMeasurementResult", "tooltip", text_field);
        text_field = "ShowMeasurementResult - Boolean expression that enables display of wavelet ";
        text_field += " measurement results if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowMeasurementResult", "description", text_field);
        SetParameterAttribute("ShowMeasurementResult", "parameter-group", "Display");

        AddInputParameter(DisableDatalog, "DisableDatalog", "FALSE");
        SetParameterAttribute("DisableDatalog", "display-if", "..ShowAdditionalArgs");
        text_field = "Disables datalog output when set to TRUE";
        SetParameterAttribute("DisableDatalog", "tooltip", text_field);
        text_field = "DisableDatalog - Boolean expression that suppresses datalog generation ";
        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("DisableDatalog", "description", text_field);
        SetParameterAttribute("DisableDatalog", "parameter-group", "Execution");

        AddInputParameter(ExecuteSitesSerially, "ExecuteSitesSerially", "FALSE");
        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
        text_field = "Executes sites serially when set to TRUE";
        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
        text_field = "ExecuteSitesSerially - Boolean expression that causes the test to execute the ";
        text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
        text_field += "for this parameter is FALSE.";
        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
        SetParameterAttribute("ExecuteSitesSerially", "parameter-group", "Execution");

        AddInputParameter(Connection, "Connection", "CONNECTION_CTRL:AUTOMATIC");
        SetParameterAttribute("Connection", "display-if", "..ShowAdditionalArgs");
        text_field = "Connection - Control of connection and disconnection of TestPins";
        SetParameterAttribute("Connection", "tooltip", text_field);
        text_field = "Connection - CONNECTION_CTRL expression that defines the connection and disconnection of TestPins by the test method.<br>";
        text_field += "Available connection control selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>NO_CHANGE</td><td>Test method makes no changes to connection state of the pins for measurements</td></tr>";
        text_field += "<tr><td>AUTOMATIC</td><td>Test method makes connection of pins before the measurements and disconnection of pins after the measurements</td></tr></table>";
        text_field += "The default value for this parameter is AUTOMATIC.";
        SetParameterAttribute("Connection", "description", text_field);
        SetParameterAttribute("Connection", "parameter-group", "Execution");

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and VI_PINS. ";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins", "parameter-group", "Setup");

        AddInputParameter(LevelsSetup, "LevelsSetup");
        text_field = "Optional Levels object executed prior to performing the test";
        SetParameterAttribute("LevelsSetup", "tooltip", text_field);
        text_field = "LevelsObject - An optional Levels object to be executed prior to performing ";
        text_field += "the test.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the Levels object will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("LevelsSetup", "description", text_field);
        SetParameterAttribute("LevelsSetup", "parameter-group", "Setup");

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
        SetParameterAttribute("CallAfterSetup", "parameter-group", "Setup");

        AddInputParameter(DefaultNumSamples, "DefaultNumSamples", "1");
        text_field = "Optional Default number of samples to use per wavelet";
        SetParameterAttribute("DefaultNumSamples", "tooltip", text_field);
        text_field = "DefaultNumSamples - An optional unsigned integer that specifies the default number of samples to use for wavelets whose number of samples ";
        text_field += "is not defined. This default value can be overwritten by per wavelet NumSamples parameter. ";
        text_field += "If omitted, the default value of 0 samples will be asserted.";
        SetParameterAttribute("DefaultNumSamples", "description", text_field);
        SetParameterAttribute("DefaultNumSamples", "parameter-group", "Setup");

        AddInputParameter(DefaultCurrentLimit, "DefaultCurrentLimit", "1mA");
        text_field = "Optional Default current limit to use per wavelet";
        SetParameterAttribute("DefaultCurrentLimit", "tooltip", text_field);
        text_field = "DefaultCurrentLimit - An optional floating point expression of type Amps that defined the default current limit to use for wavelets whose current limit ";
        text_field += "is not defined. This default value can be overwritten by per wavelet CurrentLimit parameter. ";
        text_field += "If omitted, the instrument default current limit will be asserted.";
        SetParameterAttribute("DefaultCurrentLimit", "description", text_field);
        SetParameterAttribute("DefaultCurrentLimit", "parameter-group", "Setup");

        AddInputParameter(Voltage, "Voltage");
        text_field = "Forced value (Volts) per wavelet";
        SetParameterAttribute("Voltage", "tooltip", text_field);
        text_field = "Voltage - A required floating point expression of type Volts that ";
        text_field += "specifies the forcing function and magnitude for the locally defined wavelet setup.";
        SetParameterAttribute("Voltage", "description", text_field);
        SetParameterAttribute("Voltage", "parameter-group", "Wavelets");

        AddInputParameter(Duration, "Duration");
        text_field = "Duration for the forced value per wavelet";
        SetParameterAttribute("Duration", "tooltip", text_field);
        text_field = "Duration - A required floating point expression of type seconds that ";
        text_field += "specifies the duration of the forcing function for the locally defined wavelet setup.";
        SetParameterAttribute("Duration", "description", text_field);
        SetParameterAttribute("Duration", "parameter-group", "Wavelets");

        AddInputParameter(NumSamples, "NumSamples");
        SetParameterAttribute("NumSamples", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional Number of samples to measure per wavelet";
        SetParameterAttribute("NumSamples", "tooltip", text_field);
        text_field = "NumSamples - An optional unsigned integer that specifies the number ";
        text_field += "of samples to measure for the test. If omitted, the DefaultNumSamples ";
        text_field += "will be asserted. A zero value, will result in zero samples to be collected during ";
        text_field += "the Duration period (useful for charging to the Voltage without making any measurements).";
        SetParameterAttribute("NumSamples", "description", text_field);
        SetParameterAttribute("NumSamples", "parameter-group", "Wavelets");

        AddInputParameter(CurrentLimit, "CurrentLimit");
        SetParameterAttribute("CurrentLimit", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional current clamp limit per wavelet";
        SetParameterAttribute("CurrentLimit", "tooltip", text_field);
        text_field = "CurrentLimit - An optional floating point expression of type Amps that ";
        text_field += "specifies the absolute current clamp limit for the locally defined wavelet. ";
        text_field += "If omitted, the DefaultCurrentLimit will be asserted.";
        SetParameterAttribute("CurrentLimit", "description", text_field);
        SetParameterAttribute("CurrentLimit", "parameter-group", "Wavelets");

        AddOutputParameter(AverageResult, "AverageResult");
        SetParameterAttribute("AverageResult", "display-if", "..ShowMeasurementResult");
        text_field = "Output parameter containing per pin average measurement values per wavelet";
        SetParameterAttribute("AverageResult", "tooltip", text_field);
        text_field = "AverageResult - Output multisite floating point array containing ";
        text_field += "per pin average current measurement values. ";
        text_field += "Use View -> \"Tag Names\" in TestTool to display the \"Tag Name\" column to have access to AverageResult as a named expression.";
        SetParameterAttribute("AverageResult", "description", text_field);
        SetParameterAttribute("AverageResult", "parameter-group", "Wavelets");

        AddInputParameter(AverageCurrentLimit, "AverageCurrentLimit");
        SetParameterAttribute("AverageCurrentLimit", "restrict-type", "LimitStruct");
        text_field = "Optional limit structure that defines the average current test limits per wavelet";
        SetParameterAttribute("AverageCurrentLimit", "tooltip", text_field);
        text_field = "AverageCurrentLimit - An optional limit structure which defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of an average current measurement of the specified wavelet.";
        SetParameterAttribute("AverageCurrentLimit", "description", text_field);
        SetParameterAttribute("AverageCurrentLimit", "parameter-group", "Wavelets");

        AddOutputParameter(PeakResult, "PeakResult");
        SetParameterAttribute("PeakResult", "display-if", "..ShowMeasurementResult AND ..ShowAdditionalArgs");
        text_field = "Output parameter containing per pin peak measurement values per wavelet";
        SetParameterAttribute("PeakResult", "tooltip", text_field);
        text_field = "PeakResult - Output multisite floating point array containing ";
        text_field += "per pin peak current measurement values. ";
        text_field += "Use View -> \"Tag Names\" in TestTool to display the \"Tag Name\" column to have access to PeakResult as a named expression.";
        SetParameterAttribute("PeakResult", "description", text_field);
        SetParameterAttribute("PeakResult", "parameter-group", "Wavelets");

        AddInputParameter(PeakCurrentLimit, "PeakCurrentLimit");
        SetParameterAttribute("PeakCurrentLimit", "restrict-type", "LimitStruct");
        SetParameterAttribute("PeakCurrentLimit", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional limit structure that defines the peak current test limits per wavelet";
        SetParameterAttribute("PeakCurrentLimit", "tooltip", text_field);
        text_field = "PeakCurrentLimit - An optional limit structure which defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of an peak current measurement of the specified wavelet.";
        SetParameterAttribute("PeakCurrentLimit", "description", text_field);
        SetParameterAttribute("PeakCurrentLimit", "parameter-group", "Wavelets");

        AddOutputParameter(RowResult, "RowResult");
        text_field = "Output parameter of TM_RESULT type containing accumulated AverageCurrentLimit and PeakCurrentLimit result per wavelet";
        SetParameterAttribute("RowResult", "tooltip", text_field);
        text_field += "RowResult - Accumulated output result of TM_RESULT type returned by AverageCurrentLimit and PeakCurrentLimit test. ";
        text_field += "If AverageCurrentLimit and PeakCurrentLimit are not defined, it will be set to TM_NOTEST.";
        SetParameterAttribute("RowResult", "description", text_field);
        SetParameterAttribute("RowResult", "parameter-group", "Wavelets");

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in ";
        text_field += "simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult", "parameter-group", "Simulation");

        AddInputParameter(SimulateRowResults, "SimulateRowResults", "FALSE");
        SetParameterAttribute("SimulateRowResults", "display-if", "..ShowAdditionalArgs");
        text_field = "Use row results as method result in simulation mode";
        SetParameterAttribute("SimulateRowResults", "tooltip", text_field);
        text_field = "SimulateRowResults - Boolean value used to enable the use of wavelet row results ";
        text_field += "in simulation mode. The default value for this parameter is FALSE.";
        SetParameterAttribute("SimulateRowResults", "description", text_field);
        SetParameterAttribute("SimulateRowResults", "parameter-group", "Simulation");

        AddInputParameter(CharacterizationEnable, "CharacterizationEnable", "FALSE");
        SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
        text_field = "Enables execution of the CharacterizationObject when set to TRUE";
        SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
        text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
        text_field += "optional CharacterizationObject when set to TRUE. The default value for ";
        text_field += "this parameter is FALSE.";
        SetParameterAttribute("CharacterizationEnable", "description", text_field);
        SetParameterAttribute("CharacterizationEnable", "parameter-group", "Characterization");

        AddInputParameter(CharacterizationObject, "CharacterizationObject");
        SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
        text_field = "Optional Margin object executed when CharacterizationEnable is TRUE";
        SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
        text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
        text_field += "is set to TRUE.";
        SetParameterAttribute("CharacterizationObject", "description", text_field);
        SetParameterAttribute("CharacterizationObject", "parameter-group", "Characterization");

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
        SetParameterAttribute("CallAtEnd", "parameter-group", "Cleanup");

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");
        AddLocalBreakpoint("OnFail");

        // initialize class variables
        run_time_characterization = false;
    }
}  // namespace AUTO
