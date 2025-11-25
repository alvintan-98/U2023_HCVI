// *************************************************************************************
//  Module      : PowerTest.cpp
//  Description : Power test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "PowerTest_TSB.h"

namespace TSB
{
    TMFAMILY_CLASS(TSB::PowerTest)

    void PowerTest::RestoreConditions()
    {
        if (PresetSupplyPins.GetNumPins() > 0) {
            FloatS1D min_constraints(PresetSupplyPins.GetNumPins(), 0.0);
            FloatS1D max_constraints(PresetSupplyPins.GetNumPins(), 0.0);
            VI.GetConstraints(PresetSupplyPins, VI_CONSTR_IMEASURE, max_constraints, min_constraints);
            VI.SetMeasureIRange(PresetSupplyPins, MaxExpectedCurrent);
            VI.Disconnect(TestPins);
        }
        else {

            FloatS1D min_constraints(TestPins.GetNumPins());
            FloatS1D max_constraints(TestPins.GetNumPins());
            VI.GetConstraints(TestPins, VI_CONSTR_IMEASURE, max_constraints, min_constraints);
            VI.SetMeasureIRange(TestPins, MaxExpectedCurrent);
        }
    }

    TM_RETURN PowerTest::Execute()
    {
        TMResultM local_result(TM_NOTEST);
        TMResultM test_result(TM_NOTEST);

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();

        for (site_iter.Begin(); !site_iter.End(); site_iter++) {
 
            if (ExecuteSitesSerially)
                RunTime.SetActiveSites(site_iter.GetValue());

            if (LevelsSetup.Valid())
                LevelsSetup.Execute();

            // set the selected power pins to the forced voltage
            if (PresetSupplyPins.GetNumPins() > 0) {
                VI.ForceV(PresetSupplyPins, ForcedVoltage);
                VI.SetClampsI(PresetSupplyPins, MaxAllowedCurrent, MinAllowedCurrent);
                if (!SetupRangeAfterPreset)
                    VI.SetMeasureIRange(PresetSupplyPins, MaxExpectedCurrent);
                VI.Connect(PresetSupplyPins, VI_TO_DUT, VI_MODE_REMOTE);
            }
            else {
                VI.ForceV(TestPins, ForcedVoltage);
                VI.SetClampsI(TestPins, MaxAllowedCurrent, MinAllowedCurrent);
                if (!SetupRangeAfterPreset)
                    VI.SetMeasureIRange(TestPins, MaxExpectedCurrent);
            }
            if (SetupDelay != UTL_VOID) 
                TIME.Wait(SetupDelay);
            // execute optional CallAfterSetup function call
            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterSetup.Execute();
            }
            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "PowerTest","",UTL_VOID));

            if (MethodOfTest == STATIC || MethodOfTest == ASYNCHRONOUS_DYNAMIC) {
                VI.DisconnectMeasureTrigger(TestPins, VI_TRIGGER_START);
                if (PresetPatterns.Length()) {
                    if (OverridePatternFails) {
                        DIGITAL.ExecutePattern(PresetPatterns);
                    }
                    else {
                        if (PresetTestPins.GetNumPins() > 0)
                            RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
                        local_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
                        test_result = DLOG.AccumulateResults(test_result, local_result);
                        if (!DisablePatternDatalog) {
                            DLOG.Functional(PresetTestPins, local_result, UTL_VOID, UTL_VOID, UTL_VOID, 
                                            PresetPatternMinorID, ER_PASS);
                        }
                        if (RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) {
                            RunTime.Breakpoint("OnFail",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"OnFail", "PowerTest","PresetPatterns",local_result));
                        }
                    }
                }
            } 
            else { // MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER or SYNCHRONOUS_DYNAMIC_PIN_TRIGGER
                if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER)
                    DIGITAL.ConnectSyncRefs(PresetPatterns);
                else // SYNCHRONOUS_DYNAMIC_PIN_TRIGGER
                    DIGITAL.ConnectSyncRefTrigger(SyncReferenceName, TriggerPin, ComparePath, EdgeType, TriggerMode);
                VI.ConnectMeasureTrigger(TestPins, VI_TRIGGER_START, SyncReferenceName);
            }

            if (PresetPinsHigh.GetNumPins() > 0) 
                DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);

            if (PresetPinsLow.GetNumPins() > 0) 
                DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);

            // setup the measurement unit, after preset, if required
            if (PresetSupplyPins.GetNumPins() > 0) {
                VI.ForceV(TestPins, ForcedVoltage);
                VI.SetClampsI(TestPins, MaxAllowedCurrent, MinAllowedCurrent);
                if (SetupRangeAfterPreset)
                    VI.SetMeasureIRange(TestPins, MaxExpectedCurrent);
                VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Disconnect(PresetSupplyPins);
            }
            else if (SetupRangeAfterPreset)
                VI.SetMeasureIRange(TestPins, MaxExpectedCurrent);
            if (PresetDelay != UTL_VOID) 
                TIME.Wait(PresetDelay);
            // execute optional CallAfterPreset function call
            if (CallAfterPreset.Valid()) {
                if (CheckReturnType(CallAfterPreset, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterPreset.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterPreset.Execute();
            }
            RunTime.Breakpoint("AfterPreset",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "PowerTest","",UTL_VOID)+PresetPatterns);
            if (MeasurementDelay != UTL_VOID) 
                TIME.Wait(MeasurementDelay);
            if (MethodOfTest == STATIC ||  MethodOfTest == ASYNCHRONOUS_DYNAMIC) {
                if (MethodOfTest == ASYNCHRONOUS_DYNAMIC) {
                    DigitalPatternStatusM status;
                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
                    if (status != DIGITAL_PATTERN_RUNNING) {
                        RestoreConditions();
                        StringS error_message;
                        error_message = "Test pattern is not looping.";
                        error_message += "This is required when MethodOfTest is ASYNCHRONOUS_DYNAMIC.";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, NO_SITES, TestPins);
                        local_result = TM_PARAM_FAIL;
                        SetResult(local_result);
                        return TM_HAS_RESULT;
                    }
                }
                VI.SetMeasureSamples(TestPins, MeasurementAverages);
                VI.MeasureIAverage(TestPins, PerPinMeasurements, SimulatedPerPinMeasurements);
//              if (TestLimitSource != USE_LIMIT_STRUCT)
                    local_result = DLOG.Value(TestPins, PerPinMeasurements, FloatM1D(TestPins.GetNumPins(), LowLimit), 
                                              FloatM1D(TestPins.GetNumPins(), HighLimit), "A", UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, 
                                              MinorID, ER_PASS, !DisableDatalog);
//              else
//                  local_result = DLOG.ValueLS(TestPins, PerPinMeasurements, LimitStructure, !DisableDatalog);
                test_result = DLOG.AccumulateResults(test_result, local_result);
                SetParamPtr();
                CallbackFunction callback(AsynchronousCallback);
                if ( (RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"PowerTest",(MethodOfTest==0)?"STATIC":"ASYNCHRONOUS_DYNAMIC",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }
            }
            else { // MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER or SYNCHRONOUS_DYNAMIC_PIN_TRIGGER
                VI.ClearMeasurements(TestPins);
                VI.StartMeasure(TestPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, MaxExpectedCurrent, MeasurementAverages, UTL_VOID);
                if (OverridePatternFails) {
                    DIGITAL.ExecutePattern(PresetPatterns);
                }
                else {
                    if (PresetTestPins.GetNumPins() > 0)
                        RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
                    local_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
                    if (!DisablePatternDatalog) {
                        DLOG.Functional(PresetTestPins, local_result, UTL_VOID, UTL_VOID, UTL_VOID, PresetPatternMinorID, ER_PASS);
                    }
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "PowerTest","SYNCHRONOUS_DYNAMIC",UTL_VOID)+PresetPatterns);
                VI.ReadMeasureAverage(TestPins, PerPinMeasurements, SimulatedPerPinMeasurements);
//              if (TestLimitSource != USE_LIMIT_STRUCT)
                    local_result = DLOG.Value(TestPins, PerPinMeasurements, FloatM1D(TestPins.GetNumPins(), LowLimit), FloatM1D(TestPins.GetNumPins(), HighLimit), 
                                              "A", UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
//              else
//                  local_result = DLOG.ValueLS(TestPins, PerPinMeasurements, LimitStructure, !DisableDatalog);
                test_result = DLOG.AccumulateResults(test_result, local_result);
                SetParamPtr();
                CallbackFunction callback(SynchronousCallback);
                if ( (RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") ) {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"PowerTest","SYNCHRONOUS_DYNAMIC",local_result));
                }
                if (CharacterizationObject.Valid() && CharacterizationEnable) {
                    run_time_characterization = true;
                    CharacterizationObject.Execute();
                    run_time_characterization = false;
                }
            }
            RestoreConditions();

            // execute optional CallAtEnd function call
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAtEnd.Execute();
            }

            if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER || MethodOfTest == SYNCHRONOUS_DYNAMIC_PIN_TRIGGER)
                DIGITAL.DisconnectSyncRefs ();

            if (!ExecuteSitesSerially)
                break;
        }

        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        if (!OverridePatternFails && PresetTestPins.GetNumPins() > 0)
            RunTime.GetActivePatternSetup().SetActivePins(UTL_VOID);

        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID)
            test_result = SimulatedTestResult;

        PerPinMeasurements.SetUnits("A");
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM PowerTest::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not valid or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        } else {
            if (!VerifyBasicTypes(TestPins, POWER_PINS)
            &&  !VerifyBasicTypes(TestPins, VI_PINS)) {
                error_message = "The only allowed pin types are POWER_PINS and VI_PINS. ";
                error_message += "All pins must be of the same type or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!ForcedVoltage.Valid()) {
             error_message = "ForcedVoltage is not valid or is empty. This field is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForcedVoltage, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        VI.ForceV(TestPins, ForcedVoltage);

        if (!MaxAllowedCurrent.Valid()) {
            error_message = "MaxAllowedCurrent is not valid or is empty. This field is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowedCurrent, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        if (!MinAllowedCurrent.Valid()) {
            error_message = "MinAllowedCurrent is not valid or is empty. This field is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MinAllowedCurrent, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        VI.SetClampsI(TestPins, MaxAllowedCurrent, MinAllowedCurrent);

        if (!MaxExpectedCurrent.Valid()) {
            error_message = "MaxExpectedCurrent is not valid or is empty. This field is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxExpectedCurrent, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        VI.SetMeasureIRange(TestPins, MaxExpectedCurrent);

//      if (TestLimitSource == USE_LOCAL_LIMITS) {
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
//      } else if (TestLimitSource == USE_LIMIT_STRUCT) {
//          if (!LimitStructure.Valid()) {
//              error_message = "Limit structure is not valid or is empty. A valid LimitStruct object is required when TestLimitSource = USE_LIMIT_STRUCT.";
//              ERR.ReportError(ERR_INVALID_OBJECT, error_message, TestLimitSource, NO_SITES, UTL_VOID);
//              param_check_status = false;
//          }
//      } else {
//          error_message = "TestLimitSource is not valid. A valid LIMITS_TYPE_ENUM is required.";
//          ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestLimitSource, NO_SITES, UTL_VOID);
//          param_check_status = false;
//      }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (MethodOfTest == STATIC || MethodOfTest == ASYNCHRONOUS_DYNAMIC) {
            VI.DisconnectMeasureTrigger(TestPins, VI_TRIGGER_START);
        } else if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER || MethodOfTest == SYNCHRONOUS_DYNAMIC_PIN_TRIGGER) {
            SyncTableRowInfo row_information;
            SyncTable current_sync_table = RunTime.GetActiveSyncTable();
            if (MeasurementAverages != 1) {
                error_message = "MeasurementAverages must be set to a value of 1 with SYNCHRONOUS_DYNAMIC MethodOfTest selected.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasurementAverages, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
            int row_index;
            bool sync_valid = false;
            if (current_sync_table.Valid()) {
                IntS number_of_rows = current_sync_table.GetNumberOfRows();
                for (row_index = 0; row_index < number_of_rows; ++row_index) {
                    row_information = current_sync_table.GetRowInfo(row_index);
                    if (SyncReferenceName == row_information.SyncRefName) {
                        sync_valid = true;
                        break;
                    }
                }
                if (sync_valid) {
                    VI.ConnectMeasureTrigger(TestPins, VI_TRIGGER_START, SyncReferenceName);
                    if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PIN_TRIGGER) {
                        if (row_information.Type != SYNC_REF_PIN) {
                            error_message = "SyncTable.Type is not valid. SYNC_REF_PIN must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, row_information.SourcePin, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                        if (row_information.SourcePin.Valid()) {
                            PinMLIter pinIter (row_information.SourcePin.Begin());
                            TriggerPin = *pinIter; //SourcePin should be a PinM not PinML
                        } else {
                            error_message = "SyncTable.SourcePin is not valid. A valid sync reference source pin must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, row_information.SourcePin, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                        if (!ComparePath.Valid()) {
                            error_message = "ComparePath is not valid. A valid compare path must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ComparePath, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                        if (!EdgeType.Valid()) {
                            error_message = "EdgeType is not valid. A valid edge type must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, EdgeType, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                        if (!TriggerMode.Valid()) {
                            error_message = "TriggerMode is not valid. A valid trigger mode must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TriggerMode, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                    } else { // SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER
                        if (row_information.Type != SYNC_REF_PATTERN) {
                            error_message = "SyncTable.Type is not valid. SYNC_REF_PATTERN must be specified ";
                            error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, row_information.SourcePin, NO_SITES, UTL_VOID);
                            param_check_status = false;
                        }
                    }
                } else {
                    error_message = "SyncReferenceName is not valid. A valid sync reference name must be ";
                    error_message += "specified when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER or ";
                    error_message += "SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SyncReferenceName, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
            } else {
                error_message = "SyncTable is not valid. A valid sync table must be specified ";
                error_message += "when MethodOfTest is SYNCHRONOUS_DYNAMIC_PIN_TRIGGER or ";
                error_message += "SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SyncReferenceName, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
            if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER)
                DIGITAL.ConnectSyncRefs(PresetPatterns);
            else //SYNCHRONOUS_DYNAMIC_PIN_TRIGGER
                DIGITAL.ConnectSyncRefTrigger(SyncReferenceName, TriggerPin, ComparePath, EdgeType, TriggerMode);
        } else {
            error_message = "MethodOfTest is not valid or is empty. A valid POWER_TEST_METHOD_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MethodOfTest, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        if (PresetTestPins.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetTestPins, DIGITAL_PINS)) {
                error_message = "PresetTestPins pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetTestPins);
                param_check_status = false;
            }
            if (PresetPatterns.Length()) {
                PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
                if (!pattern_setup.Valid()) {
                    error_message = "A valid PatternSequence is not specified. ";
                    error_message += "This entry object is required when PresetPatterns is specified.";
                    ERR.ReportError(ERR_INVALID_SETUP, error_message, UTL_VOID, NO_SITES, UTL_VOID);
                    param_check_status = false;
                }
                else {
                    pattern_setup.SetActivePins(PresetTestPins);
                    if (OverridePatternFails)
                        DIGITAL.ExecutePattern(PresetPatterns);
                    else
                        DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
                }
            }
        }
        if (PresetPinsHigh.GetNumPins() > 0)  {
            if (!VerifyBasicTypes(PresetPinsHigh, DIGITAL_PINS)) {
                error_message = "PresetPinsHigh pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetPinsHigh);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);
        }

        if (PresetPinsLow.GetNumPins() > 0)  {
            if (!VerifyBasicTypes(PresetPinsLow, DIGITAL_PINS)) {
                error_message = "PresetPinsLow pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetPinsLow);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
        }

        if (PresetSupplyPins.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetSupplyPins, POWER_PINS)
            &&  !VerifyBasicTypes(PresetSupplyPins, VI_PINS)) {
                error_message = "The only allowed pin types are POWER_PINS and VI_PINS. ";
                error_message += "All pins must be of the same type or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetSupplyPins);
                param_check_status = false;
            }
            VI.ForceV(PresetSupplyPins, ForcedVoltage);
            VI.SetClampsI(PresetSupplyPins, MaxAllowedCurrent, MinAllowedCurrent);
            VI.SetMeasureIRange(PresetSupplyPins, MaxExpectedCurrent);
        }

        if (CallAfterPreset != UTL_VOID && !CallAfterPreset.Valid()) {
            error_message = "CallAfterPreset is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (MethodOfTest == STATIC ||  MethodOfTest == ASYNCHRONOUS_DYNAMIC) {
            VI.SetMeasureSamples(TestPins, MeasurementAverages);
            VI.MeasureIAverage(TestPins, PerPinMeasurements, SimulatedPerPinMeasurements);
        }
        else { // SYNCHRONOUS_DYNAMIC
            VI.ClearMeasurements(TestPins);
            VI.StartMeasure(TestPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, MaxExpectedCurrent, MeasurementAverages, UTL_VOID);
            VI.ReadMeasureAverage(TestPins, PerPinMeasurements, SimulatedPerPinMeasurements);
        }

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
        if (FailBin != UTL_VOID && !FailBin.Valid()) {
            error_message = "FailBin is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }


        return param_check_status;
    }

    PowerTest *PowerTest::ParamPtr;

    TMResultM PowerTest::AsynchronousCallback()
    {
        FloatM1D per_pin_measurements;
        VI.SetMeasureSamples(ParamPtr->TestPins, ParamPtr->MeasurementAverages);
        VI.MeasureIAverage(ParamPtr->TestPins, per_pin_measurements, ParamPtr->SimulatedPerPinMeasurements);
//      if (ParamPtr->TestLimitSource != USE_LIMIT_STRUCT)
            return DLOG.Value(ParamPtr->TestPins, per_pin_measurements, 
                              FloatM1D(ParamPtr->TestPins.GetNumPins(), ParamPtr->LowLimit), 
                              FloatM1D(ParamPtr->TestPins.GetNumPins(), ParamPtr->HighLimit),
                              "A", UTL_VOID, UTL_VOID, UTL_VOID, ParamPtr->MinorID, ER_PASS, 
                              !ParamPtr->run_time_characterization);
//      else
//          return DLOG.ValueLS(ParamPtr->TestPins, per_pin_measurements, ParamPtr->LimitStructure, !ParamPtr->run_time_characterization);
    }

    TMResultM PowerTest::SynchronousCallback()
    {
        TMResultM local_result(TM_NOTEST);
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            VI.ClearMeasurements(ParamPtr->TestPins);
            VI.StartMeasure(ParamPtr->TestPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            DIGITAL.ExecutePattern(ParamPtr->PresetPatterns);
            FloatM1D per_pin_measurements;
            VI.ReadMeasureAverage(ParamPtr->TestPins, per_pin_measurements, ParamPtr->SimulatedPerPinMeasurements);
//          if (ParamPtr->TestLimitSource != USE_LIMIT_STRUCT)
                local_result = DLOG.Value(ParamPtr->TestPins, per_pin_measurements, 
                                          FloatM1D(ParamPtr->TestPins.GetNumPins(), ParamPtr->LowLimit), 
                                          FloatM1D(ParamPtr->TestPins.GetNumPins(), ParamPtr->HighLimit),
                                          "A", UTL_VOID, UTL_VOID, UTL_VOID, ParamPtr->MinorID, ER_PASS, 
                                          !ParamPtr->run_time_characterization);
//          else
//              local_result = DLOG.ValueLS(ParamPtr->TestPins, per_pin_measurements, ParamPtr->LimitStructure, !ParamPtr->run_time_characterization);
        }
        return local_result;
    }

    // To translate the block ascii string
    StringS PowerTest::TranslateMethodArguments(const StringS &blockString) const
    {
//        bool translated = false;
//        StringS newBlock = blockString;
//        IntS stringStart = newBlock.Find ("MethodOfTest");
//        if (stringStart >= 0) {
//            IntS stringEnd = newBlock.Find ("}", stringStart);
//            if (stringEnd > 0) {
//                StringS blockLine = newBlock.Substring (stringStart, stringEnd - stringStart + 1);
//                IntS expressionStart = blockLine.Find ("\"") + 1;
//                if (expressionStart >= 0) {
//                    IntS expressionEnd = blockLine.Find ("\"", expressionStart) -1;
//                    if (expressionEnd > 0) {
//                        StringS expression = blockLine.Substring (expressionStart, expressionEnd - expressionStart + 1);
//                        if (expression == "POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC") {
//                            newBlock.Replace (stringStart, stringEnd - stringStart + 1, "MethodOfTest = __Expression { __String = \"POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER\"; }");
//                            translated = true;
//                        }
//                    }
//                }
//            }
//        }

//        return (translated ? newBlock : UTL_VOID);
        return 0;
   }

    PowerTest::PowerTest()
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
        text_field += "specified in the test object Entry Objects fields.";
        SetParameterAttribute("PresetPatterns", "description", text_field);
        SetParameterAttribute("PresetPatterns","parameter-group","Preset Patterns" );

        AddInputParameter(PresetTestPins, "PresetTestPins");
        SetParameterAttribute("PresetTestPins", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Pin expression listing pins to be tested during preset pattern execution";
        SetParameterAttribute("PresetTestPins", "tooltip", text_field);
        text_field = "PresetTestPins - A required pin expression that contains the list of pins ";
        text_field += "to be tested during preset pattern execution. ";
        text_field += "This parameter is required if PresetPatterns is specified.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        text_field += "All pins must be of the same type.";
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

        AddInputParameter(PresetPatternMinorID, "PresetPatternMinorID");
        SetParameterAttribute("PresetPatternMinorID", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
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
        SetParameterAttribute("PresetPatternMinorID","parameter-group","Preset Patterns" );

        AddInputParameter(PresetPinsHigh, "PresetPinsHigh");
        SetParameterAttribute("PresetPinsHigh", "display-if", "..ShowPresetArgs");
        text_field = "Pins to force high during device preset";
        SetParameterAttribute("PresetPinsHigh", "tooltip", text_field);
        text_field = "PresetPinsHigh - An optional list of pins to force high during device preset. ";
        text_field += "This preset occurs after preset pattern execution but before PresetPinsLow.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("PresetPinsHigh", "description", text_field);
        SetParameterAttribute("PresetPinsHigh","parameter-group","Preset Pins" );

        AddInputParameter(PresetPinsLow, "PresetPinsLow");
        SetParameterAttribute("PresetPinsLow", "display-if", "..ShowPresetArgs");
        text_field = "Pins to force low during device preset";
        SetParameterAttribute("PresetPinsLow", "tooltip", text_field);
        text_field = "PresetPinsLow - An optional list of pins to force low during device preset. ";
        text_field += "This preset occurs after preset pattern execution and PresetPinsHigh.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("PresetPinsLow", "description", text_field);
        SetParameterAttribute("PresetPinsLow","parameter-group","Preset Pins" );

        AddInputParameter(PresetSupplyPins, "PresetSupplyPins");
        SetParameterAttribute("PresetSupplyPins", "display-if", "..ShowPresetArgs");
        text_field = "Pins used to provide additional current during preset";
        SetParameterAttribute("PresetSupplyPins", "tooltip", text_field);
        text_field = "PresetSupplyPins - A pin expression listing pins that are connected in ";
        text_field += "parallel to the device power supply pins. These pins are used to supply ";
        text_field += "additional current capability to the device during preset activities ";
        text_field += "and are disconnected prior to the current measurement.";
        SetParameterAttribute("PresetSupplyPins", "description", text_field);
        SetParameterAttribute("PresetSupplyPins","parameter-group","Preset Pins" );

        AddInputParameter(SetupRangeAfterPreset, "SetupRangeAfterPreset", "FALSE");
        SetParameterAttribute("SetupRangeAfterPreset", "display-if", "..ShowPresetArgs");
        text_field = "Sets up measurement range after preset execution if TRUE";
        SetParameterAttribute("SetupRangeAfterPreset", "tooltip", text_field);
        text_field = "SetupRangeAfterPreset - A boolean expression that causes the measurement ";
        text_field += "range to be programmed after preset pattern and pinstates have been ";
        text_field += "executed if TRUE. If this parameter is FALSE, the range is programmed ";
        text_field += "prior to the preset activities. The default for this parameter is FALSE.";
        SetParameterAttribute("SetupRangeAfterPreset", "description", text_field);
        SetParameterAttribute("SetupRangeAfterPreset","parameter-group","Preset" );

        PresetDelay.SetUnits("s");
        AddInputParameter(PresetDelay, "PresetDelay");
        SetParameterAttribute("PresetDelay", "display-if", "..ShowPresetArgs");
        text_field = "Delay applied after preset (seconds)";
        SetParameterAttribute("PresetDelay", "tooltip", text_field);
        text_field = "PresetDelay - An optional floating point expression of type seconds that ";
        text_field += "specifies the user delay forced after completion of the test preset. If omitted, ";
        text_field += "no delay will be asserted.";
        SetParameterAttribute("PresetDelay", "description", text_field);
        SetParameterAttribute("PresetDelay","parameter-group","Preset" );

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

//      AddInputParameter(TestLimitSource, "TestLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
//      text_field = "Selects the limits from a local definition or limit structure";
//      SetParameterAttribute("TestLimitSource", "tooltip", text_field);
//      text_field = "TestLimitSource - Selects the test limits from a local definition or ";
//      text_field = "limit structure.<br>";
//      text_field += "Available TestLimitSources are:";
//      text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
//      text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>Uses the local test limits</td></tr>";
//      text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>Uses the limit structure for test</td></tr></table>";
//      text_field += "The default value for this parameter is USE_LOCAL_LIMITS.";
//      SetParameterAttribute("TestLimitSource", "description", text_field);
//      SetParameterAttribute("TestLimitSource","parameter-group","Limits" );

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

        LowLimit.SetUnits("A");
        AddInputParameter(LowLimit, "LowLimit");
        //SetParameterAttribute("LowLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Low test limit (Amps)";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression of type Amps that ";
        text_field += "specifies the low limit to compare the measured value against.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        HighLimit.SetUnits("A");
        AddInputParameter(HighLimit, "HighLimit");
        //SetParameterAttribute("HighLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High test limit (Amps)";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression of type Amps that ";
        text_field += "specifies the high limit to compare the measured value against.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        //AddInputParameter(LimitStructure, "LimitStructure");
        //SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
        //SetParameterAttribute("LimitStructure", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        //text_field = "LimitStructure - An optional limit structure that defines the test limits";
        //SetParameterAttribute("LimitStructure", "tooltip", text_field);
        //text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        //text_field += "for the pass/fail result of the specified test. ";
        //SetParameterAttribute("LimitStructure", "description", text_field);
        //SetParameterAttribute("LimitStructure","parameter-group","Limits" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method. ";
        text_field += "The only allowed pin types are POWER_PINS and VI_PINS.";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Measure Setup" );

        AddInputParameter(MethodOfTest, "MethodOfTest", "POWER_TEST_METHOD_ENUM:STATIC");
        text_field = "Selects test methodology";
        SetParameterAttribute("MethodOfTest", "tooltip", text_field);
        text_field = "MethodOfTest - POWER_TEST_METHOD_ENUM expression selects test methodology.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>STATIC</td><td>Performs tests in parallel if supported by the instrument</td></tr>";
        text_field += "<tr><td>ASYNCHRONOUS_DYNAMIC</td><td>Performs a dynamic measurement asynchronous to the looping pattern execution</td></tr>";
        text_field += "<tr><td>SYNCHRONOUS_DYNAMIC</td><td>Performs a dynamic measurement synchronous to the pattern execution</td></tr></table>";
        text_field += "The default value for this parameter is STATIC.";
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest","parameter-group","Measure Setup" );

        MaxExpectedCurrent.SetUnits("A");
        AddInputParameter(MaxExpectedCurrent, "MaxExpectedCurrent");
        text_field = "Maximum expected current used to select measurement range";
        SetParameterAttribute("MaxExpectedCurrent", "tooltip", text_field);
        text_field = "MaxExpectedCurrent - A required floating point expression of type Amps that is used ";
        text_field += "to select the power supply current measurement range. ";
        SetParameterAttribute("MaxExpectedCurrent", "description", text_field);
        SetParameterAttribute("MaxExpectedCurrent","parameter-group","Measure Setup" );

        MinAllowedCurrent.SetUnits("A");
        AddInputParameter(MinAllowedCurrent, "MinAllowedCurrent");
        text_field = "Minimum allowed current";
        SetParameterAttribute("MinAllowedCurrent", "tooltip", text_field);
        text_field = "MinAllowedCurrent - A required floating point expression of type Amps that is used ";
        text_field += "to select the power supply low current clamp.";
        SetParameterAttribute("MinAllowedCurrent", "description", text_field);
        SetParameterAttribute("MinAllowedCurrent","parameter-group","Measure Setup" );

        MaxAllowedCurrent.SetUnits("A");
        AddInputParameter(MaxAllowedCurrent, "MaxAllowedCurrent");
        text_field = "Maximum allowed current";
        SetParameterAttribute("MaxAllowedCurrent", "tooltip", text_field);
        text_field = "MaxAllowedCurrent - A required floating point expression of type Amps that is used ";
        text_field += "to select the power supply high current clamp.";
        SetParameterAttribute("MaxAllowedCurrent", "description", text_field);
        SetParameterAttribute("MaxAllowedCurrent","parameter-group","Measure Setup" );

        SetupDelay.SetUnits("s");
        AddInputParameter(SetupDelay, "SetupDelay");
        text_field = "Delay applied after setup (seconds)";
        SetParameterAttribute("SetupDelay", "tooltip", text_field);
        text_field = "SetupDelay - An optional floating point expression of type seconds that ";
        text_field += "specifies the user delay forced after completion of the instrument setup. If omitted, ";
        text_field += "no delay will be asserted.";
        SetParameterAttribute("SetupDelay", "description", text_field);
        SetParameterAttribute("SetupDelay","parameter-group","Measure Setup" );

        ForcedVoltage.SetUnits("V");
        AddInputParameter(ForcedVoltage, "ForcedVoltage");
        text_field = "Forced power supply voltage";
        SetParameterAttribute("ForcedVoltage", "tooltip", text_field);
        text_field = "ForcedVoltage - A required floating point expression of type Volts that ";
        text_field += "specifies the power supply voltage to be forced when measuring the current.";
        SetParameterAttribute("ForcedVoltage", "description", text_field);
        SetParameterAttribute("ForcedVoltage","parameter-group","Measurement" );

        MeasurementDelay.SetUnits("s");
        AddInputParameter(MeasurementDelay, "MeasurementDelay");
        text_field = "Delay applied before the measurement (seconds)";
        SetParameterAttribute("MeasurementDelay", "tooltip", text_field);
        text_field = "MeasurementDelay - An optional floating point expression of type seconds that ";
        text_field += "specifies the user delay forced after the test setup and preset but before ";
        text_field += "the measurement is performed. If omitted, only the default driver delay will be asserted. ";
        SetParameterAttribute("MeasurementDelay", "description", text_field);
        SetParameterAttribute("MeasurementDelay","parameter-group","Measurement" );

        AddInputParameter(MeasurementAverages,  "MeasurementAverages", "5");
        SetParameterAttribute("MeasurementAverages", "display-if", "..ShowAdditionalArgs");
        text_field = "Number of samples to be averaged";
        SetParameterAttribute("MeasurementAverages", "tooltip", text_field);
        text_field = "MeasurementAverages - An optional unsigned expression that specifies the number ";
        text_field += "of samples to average to calculate the measurement. If omitted, the default of ";
        text_field += "5 samples will be asserted.";
        SetParameterAttribute("MeasurementAverages", "description", text_field);
        SetParameterAttribute("MeasurementAverages","parameter-group","Measurement" );

        AddOutputParameter(PerPinMeasurements, "PerPinMeasurements");
        SetParameterAttribute("PerPinMeasurements", "display-if", "..ShowAdditionalArgs");
        text_field = "Output parameter containing per pin measurement values";
        SetParameterAttribute("PerPinMeasurements", "tooltip", text_field);
        text_field = "PerPinMeasurements - Output multisite floating point array containing ";
        text_field += "per pin measurement values.";
        SetParameterAttribute("PerPinMeasurements", "description", text_field);
        SetParameterAttribute("PerPinMeasurements","parameter-group","Measurement" );

        AddInputParameter(SyncReferenceName, "SyncReferenceName");
        SetParameterAttribute("SyncReferenceName", "display-if", "..MethodOfTest=POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER OR ..MethodOfTest=POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PIN_TRIGGER");
        SetParameterAttribute("SyncReferenceName", "tooltip", "Name of the synchronous reference trigger.");
        text_field = "SyncReferenceName - String expression specifying the reference trigger ";
        text_field += "name, in the active SyncTable, to be connected to the measurement instrument.";
        SetParameterAttribute("SyncReferenceName", "description", text_field);
        SetParameterAttribute("SyncReferenceName","parameter-group","Trigger" );

        AddInputParameter(ComparePath, "ComparePath", "DIGITAL_CMP_PATH:DIGITAL_CMP_VOH");
        SetParameterAttribute("ComparePath", "display-if", "..MethodOfTest=POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PIN_TRIGGER");
        SetParameterAttribute("ComparePath", "tooltip", "Name of the synchronous reference compare path.");
        text_field = "ComparePath - Digital compare path ENUM.<br>";
        text_field += "Choices are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>DIGITAL_CMP_VOL</td><td>Low comparator path</td></tr>";
        text_field += "<tr><td>DIGITAL_CMP_VOH</td><td>High comparator path</td></tr></table>";
        text_field += "The default value for this parameter is DIGITAL_CMP_VOH.";
        SetParameterAttribute("ComparePath", "description", text_field);
        SetParameterAttribute("ComparePath","parameter-group","Trigger" );

        AddInputParameter(EdgeType, "EdgeType", "EDGE_TYPE:EDGE_RISING");
        SetParameterAttribute("EdgeType", "display-if", "..MethodOfTest=POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PIN_TRIGGER");
        SetParameterAttribute("EdgeType", "tooltip", "Name of the synchronous reference edge type.");
        text_field = "EdgeType - Digital edge type ENUM.<br>";
        text_field += "Choices are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>EDGE_RISING</td><td>Rising edge</td></tr>";
        text_field += "<tr><td>EDGE_FALLING</td><td>Falling edge</td></tr></table>";
        text_field += "The default value for this parameter is EDGE_RISING.";
        SetParameterAttribute("EdgeType", "description", text_field);
        SetParameterAttribute("EdgeType","parameter-group","Trigger" );

        AddInputParameter(TriggerMode, "TriggerMode", "DIGITAL_TRIGGER_MODE:DIGITAL_TRIGGER_PULSE");
        SetParameterAttribute("TriggerMode", "display-if", "..MethodOfTest=POWER_TEST_METHOD_ENUM:SYNCHRONOUS_DYNAMIC_PIN_TRIGGER");
        SetParameterAttribute("TriggerMode", "tooltip", "Name of the synchronous reference trigger mode.");
        text_field = "TriggerMode - Digital trigger mode ENUM.<br>";
        text_field += "Choices are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>DIGITAL_TRIGGER_EDGE</td><td>Generate a fixed-duration trigger pulse per input edge</td></tr>";
        text_field += "<tr><td>DIGITAL_TRIGGER_PULSE</td><td>Let the input go on the Sync Bus unchanged</td></tr>";
        text_field += "<tr><td>DIGITAL_TRIGGER_LATCH</td><td>Generate a fixed-duration trigger pulse upon the first input edge only</td></tr></table>";
        text_field += "The default value for this parameter is DIGITAL_TRIGGER_PULSE.";
        SetParameterAttribute("TriggerMode", "description", text_field);
        SetParameterAttribute("TriggerMode","parameter-group","Trigger" );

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

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin","parameter-group","SelectBin" );

        // register breakpoints
        AddLocalBreakpoint("AfterPreset");
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");
        // initialize class variables
        run_time_characterization = false;
    }
} // namespace LTXC
