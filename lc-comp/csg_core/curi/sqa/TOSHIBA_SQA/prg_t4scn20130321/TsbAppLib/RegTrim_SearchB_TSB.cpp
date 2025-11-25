// *************************************************************************************
//  Module      : RegTrim_SearchB.cpp
//  Description : DC test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
#include "RegTrim_SearchB_TSB.h"

namespace TSB
{
    TMFAMILY_CLASS(TSB::RegTrim_SearchB)

    TM_RETURN RegTrim_SearchB::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        IntS     i;
        IntS     j;
        IntS     StartBit_Num   = -1;
        IntM     V_Trim_Value0  = StartCode_Num;
        IntM     t_flg          = 0;
        FloatM   V_get_Value;
        FloatM   V_get_Value0;
        FloatM   V_del_Value0;
        IntM     V_Trim_Value2;
        IntM     t_val0         = 0; 
        BoolM    Disdut1        = true;
        BoolM    Disdut2        = true;
        BoolM    Calc_Pass_dut  = true;
        BoolM    Calc_Fail_dut  = true;

        Sites SavedSites = ActiveSites;
        Sites ResetSites = SavedSites;
        SiteIter site_i  = SavedSites.Begin();

//      for (site_i.Begin(); !site_i.End(); site_i++) {
 
//          if (ExecuteSitesSerially) RunTime.SetActiveSites(site_i.GetValue());

        if (LevelsSetup.Valid())  LevelsSetup.Execute();

        DCTEST.Setup(TestPins, VI_FORCE_I, ForceValue, ForceRange, VI_MEASURE_V, MeasureRange, HighClamp, LowClamp, HighLimit, LowLimit);

        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                local_result = CallAfterSetup.Execute().GetEnumM();
                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else  CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "RegTrim_SearchB","",UTL_VOID));

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        if (Char_Data) {
            for ( j =0;j<TrimCode_Num.GetSize();j++ ) {

                 for(i=0; i< TrimmingPin_LSB_to_MSB.GetNumPins();i++){
                     if (TrimCode_Num[j] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                     else                          DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                 }

                 DIGITAL.ExecutePattern(PresetPatterns);

                 if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                 else                               TIME.Wait(WaitAfterVectorStart); 

                 DCTEST.Measure(TestPins, MethodOfTest, OptimizationMethod, MakeBeforeBreakRelays,MeasurementDelay,
                               InterSampleDelay, MeasurementAverages, V_get_Value,SimulatedPerPinMeasurements);

                for (site_i.Begin(); !site_i.End(); site_i++) {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << " Trimming_Data=";
                    cout << hex << showbase << TrimCode_Num[j] ;
                    cout << resetiosflags(ios::hex);
                    cout << " /" << V_get_Value[*site_i];
                }
//              cout << endl;
            }

        }
        else {

            for (i=0;i< TrimCode_Num.GetSize();i++) {
                if ( StartCode_Num == TrimCode_Num[i]) {
                    StartBit_Num = i;
                    break;
                } 
            }

            if (StartBit_Num == -1) {
                StringS error_message = "Start Trimming BIT NG.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            }

            for (site_i.Begin(); !site_i.End(); site_i++) {
                RunTime.SetActiveSites(site_i.GetValue());
                for(i=0; i< TrimmingPin_LSB_to_MSB.GetNumPins();i++){
                    if (V_Trim_Value0[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                    else                                 DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                }
            }
            RunTime.SetActiveSites(SavedSites);

            site_i = SavedSites.Begin();

            // execute optional PresetPatterns
            DIGITAL.ExecutePattern(PresetPatterns);

            if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
            else                               TIME.Wait(WaitAfterVectorStart); 

            RunTime.Breakpoint("AfterPreset",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "RegTrim_SearchB","",UTL_VOID)+PresetPatterns);

            // start measure context block
            DCTEST.Measure(TestPins, MethodOfTest, OptimizationMethod, MakeBeforeBreakRelays,MeasurementDelay,
                           InterSampleDelay, MeasurementAverages, V_get_Value,SimulatedPerPinMeasurements);

//          FloatM1D V_get_Value0 = V_get_Value;
            for (site_i.Begin(); !site_i.End(); site_i++) V_get_Value0[*site_i]  = V_get_Value[*site_i];

            if (Display_Val_Data) {
                for (site_i.Begin(); !site_i.End(); site_i++) {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << " Trimming_Data=";
                    cout << hex << showbase << V_Trim_Value0[*site_i];
                    cout << resetiosflags(ios::hex);
                    cout << " /" << V_get_Value[*site_i];
                }
//              cout << endl;
            }

            // process datalog
            local_result = DLOG.Value(TestPins, V_get_Value, DCTEST.GetLowLimits(TestPins), DCTEST.GetHighLimits(TestPins),
                                      PerPinMeasurements.GetUnits(), UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID,
                                      MinorID, ER_PASS, !DisableDatalog);

            SetParamPtr();
            CallbackFunction callback(Callback);
            if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
                StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "RegTrim_SearchB","",local_result));
            }
            test_result = DLOG.AccumulateResults(test_result, local_result);

            for (site_i.Begin(); !site_i.End(); site_i++) {
                if (test_result[*site_i] == TM_PASS ) Disdut1[*site_i] = true; 
                else                                  Disdut1[*site_i] = false;
            }

//          Sites ExcludeSites = ActiveSites;
            int FailSiteCount  = SavedSites.DisableFailingSites(Disdut1);
            RunTime.SetActiveSites(SavedSites);

            Sites curdut1 = SavedSites;
            site_i        = curdut1.Begin();

            //  *** Calc Check ***
            if (curdut1.GetNumSites()>0) {
                for (site_i.Begin(); !site_i.End(); site_i++) {

                    if (V_get_Value[*site_i] >= Target_Voltage) {
                        V_del_Value0[*site_i]  = V_get_Value[*site_i] - Target_Voltage;
                        V_Trim_Value2[*site_i] = int(MATH.Round(V_del_Value0[*site_i]/Delta_V));

                        if (V_Trim_Value2[*site_i] < 1) {
                            t_val0[*site_i]        = StartBit_Num;
                            Calc_Pass_dut[*site_i] = false;
                        }
                        else {
                            t_val0[*site_i] = StartBit_Num - V_Trim_Value2[*site_i];
                            if ((t_val0[*site_i]) < 0) {
                                t_val0[*site_i]        = StartBit_Num;
                                t_flg[*site_i]         = 1;
                                Calc_Fail_dut[*site_i] = false;
                            }
                            V_Trim_Value0[*site_i]     = TrimCode_Num[t_val0[*site_i]];
                        }
                    }
                    else {
                        V_del_Value0[*site_i]  = Target_Voltage - V_get_Value[*site_i];
                        V_Trim_Value2[*site_i] = int(MATH.Round(V_del_Value0[*site_i]/Delta_V));

                        if (V_Trim_Value2[*site_i] < 1) {
                            t_val0[*site_i]        = StartBit_Num;
                            Calc_Pass_dut[*site_i] = false;
                        }
                        else {
                            t_val0[*site_i]=StartBit_Num + V_Trim_Value2[*site_i];
                           if ((t_val0[*site_i]) >= TrimCode_Num.GetSize()) {
                                t_val0[*site_i]    = StartBit_Num;
                                t_flg[*site_i]     = 1;
                                Calc_Fail_dut[*site_i] = false;
                            }
                            V_Trim_Value0[*site_i] = TrimCode_Num[t_val0[*site_i]];
                        }
                    }
//cout << endl;
//cout << "t_val0 " << t_val0[*site_i] <<  " " <<  TrimCode_Num[t_val0[*site_i]]  << endl;

                    if (Display_Val_Data) {
                        if (t_flg[*site_i] == 0){
 //                           for (site_i.Begin(); !site_i.End(); site_i++) {
                                cout << endl;
                                cout << resetiosflags(ios::hex);
                                cout << site_i << " Trimming_Data=";
                                cout << hex << showbase << V_Trim_Value0[*site_i];
                                cout << resetiosflags(ios::hex);
                                cout << " /" << V_get_Value[*site_i];
//                            }
                        }
                        else {
                                cout << endl;
                                cout << resetiosflags(ios::hex);
                                cout << site_i << " Trimming_Data=<Calc NG>";
                        }
//                      cout << endl;
                   }
                }
            }
            IntM Calc_Judge = 0;

            local_result = DLOG.Value(t_flg, Calc_Judge, Calc_Judge,UTL_VOID, UTL_VOID, 
                                      FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);

            test_result = DLOG.AccumulateResults(test_result, local_result);

//          for (site_i.Begin(); !site_i.End(); site_i++) {
//              if (test_result[*site_i] == TM_PASS ) Disdut2[*site_i] = true; 
//              else                                  Disdut2[*site_i] = false;
//          }

            FailSiteCount  = curdut1.DisableFailingSites(Calc_Fail_dut);
            RunTime.SetActiveSites(curdut1);

            Sites curdut3 = curdut1;
            site_i        = curdut3.Begin();

            for (site_i.Begin(); !site_i.End(); site_i++) {
              if ( Calc_Pass_dut[*site_i] == false) Calc_Fail_dut[*site_i] == false; 
            }
            FailSiteCount  = curdut3.DisableFailingSites(Calc_Fail_dut);
            RunTime.SetActiveSites(curdut3);
            Sites curdut4 = curdut3;
            site_i        = curdut4.Begin();

            if (curdut4.GetNumSites()>0) {

                for (site_i.Begin(); !site_i.End(); site_i++) {
                    RunTime.SetActiveSites(site_i.GetValue());
                    for(i=0; i< TrimmingPin_LSB_to_MSB.GetNumPins();i++){
                        if (V_Trim_Value0[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                        else                                 DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                    }
                }
                RunTime.SetActiveSites(curdut4);

                // execute optional PresetPatterns
                DIGITAL.ExecutePattern(PresetPatterns);

                if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                else                               TIME.Wait(WaitAfterVectorStart); 

                // start measure context block
                DCTEST.Measure(TestPins, MethodOfTest, OptimizationMethod, MakeBeforeBreakRelays,MeasurementDelay,
                               InterSampleDelay, MeasurementAverages, V_get_Value,SimulatedPerPinMeasurements);
      
                for (site_i.Begin(); !site_i.End(); site_i++) {
//                  V_get_Value[dut]  = Measure.Get_PinVal(dut+1,MeasurePin);
                    if (Display_Val_Data) {
//                        for (site_i.Begin(); !site_i.End(); site_i++) {
                            cout << endl;
                            cout << resetiosflags(ios::hex);
                            cout << site_i << " Trimming_Data=";
                            cout << hex << showbase << V_Trim_Value0[*site_i];
                            cout << resetiosflags(ios::hex);
                            cout << " /" << V_get_Value[*site_i];
//                        }
//                          cout << endl;
                    }

                    if (V_get_Value[*site_i] >= Target_Voltage) {
                       if (V_del_Value0[*site_i] <= (V_get_Value[*site_i] - Target_Voltage)) {
                           t_val0[*site_i] = StartBit_Num;
                        }
                        else {
                            V_get_Value0[*site_i] = V_get_Value[*site_i];
                        }
                    }
                    else {
                       if (V_del_Value0[*site_i] <= (Target_Voltage - V_get_Value[*site_i])) {
                            t_val0[*site_i] = StartBit_Num;
                        }
                        else {
                           V_get_Value0[*site_i] = V_get_Value[*site_i];
                        }
                    }
                }
            }

            if (Rev_Bit.Valid()) Rev_Bit = 0;

            IntM V_Trim_Value1 = 0;

            for (site_i.Begin(); !site_i.End(); site_i++) {
                if (t_flg[*site_i] == 1) V_Trim_Value1[*site_i] = 0 ^ Rev_Bit;
                else                     V_Trim_Value1[*site_i] = TrimCode_Num[t_val0[*site_i]] ^ Rev_Bit;

                for (i=0;i< TrimmingPin_LSB_to_MSB.GetNumPins();i++) {
                   if (V_Trim_Value1[*site_i] & 1 <<i ) Trimming_Data[*site_i] = "1" + Trimming_Data[*site_i];
                   else                                 Trimming_Data[*site_i] = "0" + Trimming_Data[*site_i];
                }
            }

            site_i        = curdut1.Begin();

            for (site_i.Begin(); !site_i.End(); site_i++) {
                if (Display_Val_Data) {
                    for (site_i.Begin(); !site_i.End(); site_i++) {
                        cout << endl;
                        cout << resetiosflags(ios::hex);
                        cout << site_i <<  V_get_Value0[*site_i] << " Trim Bit : ";
                        cout << hex << showbase << V_Trim_Value1[*site_i];
                        cout << resetiosflags(ios::hex);
                        cout << "(" << Trimming_Data[*site_i] << ") ";
                    }
//                  cout << endl;
                }
            }

            RunTime.SetActiveSites(curdut3);

            local_result = DLOG.Value(TestPins, V_get_Value, DCTEST.GetLowLimits(TestPins), DCTEST.GetHighLimits(TestPins),
                                      PerPinMeasurements.GetUnits(), UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID,
                                      MinorID, ER_PASS, !DisableDatalog);

            test_result = DLOG.AccumulateResults(test_result, local_result);

            RunTime.SetActiveSites(ResetSites);

           // execute optional CallAtEnd function call
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else  CallAtEnd.Execute();
            }
    
            if (PresetPatterns.Length())
                if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(UTL_VOID);

            if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID) test_result = SimulatedTestResult;

            PerPinMeasurements.SetUnits(MeasureRange.GetUnits());

        } //if_end(Char_Data)
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM RegTrim_SearchB::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (!TestPins.Valid()) {
            error_message = "TestPins is not specified or is empty.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(TestPins, DIGITAL_PINS)
            &&  !VerifyBasicTypes(TestPins, DSP_PINS)
            &&  !VerifyBasicTypes(TestPins, SERDES_PINS)
            &&  !VerifyBasicTypes(TestPins, VI_PINS)) {
                error_message = "TestPins pin type must be ";
                error_message += "DIGITAL_PINS, DSP_PINS, SERDES_PINS or VI_PINS. ";
                error_message += "All pins must be of the same type.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

        if (PresetTestPins.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetTestPins, DIGITAL_PINS)) {
                error_message = "PresetTestPins pin type must be DIGITAL_PINS. ";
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

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        // check force value and range
        if (!ForceValue.Valid()) {
            error_message = "A valid ForceValue is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else if (ForceValue.GetUnits() != "A") {
        //else if (ForceValue.GetUnits() != "V" && ForceValue.GetUnits() != "A") {
            error_message = "ForceValue must be of type Amps.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceValue, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else if (ForceRange.Valid() && (ForceRange.GetUnits() != ForceValue.GetUnits())) {
            error_message = "ForceRange units must match ForceValue units.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceRange, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        // check clamp setup
        if (HighClamp.Valid() && (HighClamp.GetUnits() == ForceValue.GetUnits())) {
            error_message = "HighClamp units must not be the same as ForceValue units.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, HighClamp, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        if (LowClamp.Valid() && (LowClamp.GetUnits() == ForceValue.GetUnits())) {
            error_message = "LowClamp units must not be the same as ForceValue units.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LowClamp, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        // check measure setup
        if (!MeasureRange.Valid()) {
            error_message = "A valid MeasureRange is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else {
            if (MeasureRange.GetUnits() != "V") {
                error_message = "MeasureRange must be of type Volts.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
            if (HighLimit.Valid() && (HighLimit.GetUnits() != MeasureRange.GetUnits())) {
                error_message = "HighLimit units must match MeasureRange units.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, HighLimit, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
            if (LowLimit.Valid() && (LowLimit.GetUnits() != MeasureRange.GetUnits())) {
                error_message = "LowLimit units must match MeasureRange units.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LowLimit, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }
        DCTEST.Setup(TestPins, VI_FORCE_I, ForceValue, ForceRange, VI_MEASURE_V, MeasureRange, HighClamp, LowClamp, HighLimit, LowLimit);

        if (PresetPatterns.Length() && PresetTestPins.GetNumPins() > 0) {
            RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
            if (OverridePatternFails) 
                DIGITAL.ExecutePattern(PresetPatterns);
            else
                TMResultM pattern_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, SimulatedTestResult);
        }
        else if (PresetPatterns.Length() && PresetTestPins.GetNumPins() <= 0) {
            error_message = "PresetTestPins is not specified or is empty. " ;
            error_message += "This field is required when PresetPatterns is specified.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetTestPins);
            param_check_status = false;
        }

        if (PresetPinsHigh.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetPinsHigh, DIGITAL_PINS)) {
                error_message = "PresetPinsHigh pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetPinsHigh);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);
        }

        if (PresetPinsLow.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetPinsLow, DIGITAL_PINS)) {
                error_message = "PresetPinsLow pin type must be DIGITAL_PINS or NULL_PINS.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetPinsLow);
                param_check_status = false;
            }
            DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
        }

        if (CallAfterPreset != UTL_VOID && !CallAfterPreset.Valid()) {
            error_message = "CallAfterPreset is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!MethodOfTest.Valid()) {
            error_message = "MethodOfTest is not valid or is empty. A valid MEASURE_METHOD is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MethodOfTest, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!MakeBeforeBreakRelays.Valid()) {
            error_message = "MakeBeforeBreakRelays is not valid or is empty. A valid VI_CONNECT_SEQUENCE is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MakeBeforeBreakRelays, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!OptimizationMethod.Valid()) {
            error_message = "OptimizationMethod is not valid or is empty. A valid OPTIMIZATION_METHOD is required..";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, OptimizationMethod, NO_SITES, UTL_VOID);
            param_check_status = false;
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

        return param_check_status;
    }

    RegTrim_SearchB *RegTrim_SearchB::ParamPtr;

    TMResultM RegTrim_SearchB::Callback()
    {
//      if (ParamPtr->TestLimitSource == USE_LOCAL_LIMITS) {
            DCTEST.Setup( ParamPtr->TestPins, ParamPtr->ForceValue.GetUnits() == "V" ? VI_FORCE_V : VI_FORCE_I, 
                          ParamPtr->ForceValue, ParamPtr->ForceRange, 
                          ParamPtr->MeasureRange.GetUnits() == "V" ? VI_MEASURE_V : VI_MEASURE_I, 
                          ParamPtr->MeasureRange, ParamPtr->HighClamp, ParamPtr->LowClamp, 
                          ParamPtr->HighLimit, ParamPtr->LowLimit);
//      }
        FloatM per_pin_measurements;
        DCTEST.Measure(ParamPtr->TestPins, ParamPtr->MethodOfTest, ParamPtr->OptimizationMethod, 
                       ParamPtr->MakeBeforeBreakRelays, ParamPtr->MeasurementDelay, ParamPtr->InterSampleDelay, 
                       ParamPtr->MeasurementAverages, per_pin_measurements, ParamPtr->SimulatedPerPinMeasurements);

        TMResultM local_result = TM_NOTEST;

        local_result = DLOG.Value(ParamPtr->TestPins, per_pin_measurements, DCTEST.GetLowLimits(ParamPtr->TestPins), 
                                  DCTEST.GetHighLimits(ParamPtr->TestPins), per_pin_measurements.GetUnits(),
                                  UTL_VOID, UTL_VOID, UTL_VOID, ParamPtr->MinorID, ER_PASS, !ParamPtr->run_time_characterization);

        return local_result;
    }

    // To translate the block ascii string
    StringS RegTrim_SearchB::TranslateMethodArguments(const StringS &blockString) const
    {
//      bool translated = false;
//      StringS newBlock = blockString;
//      IntS stringStart = newBlock.Find ("LocalTestSetup");
//      if (stringStart >= 0) {
//          IntS stringEnd = newBlock.Find ("}", stringStart);
//          if (stringEnd > 0) {
//              StringS blockLine = newBlock.Substring (stringStart, stringEnd - stringStart + 1);
//              IntS expressionStart = blockLine.Find ("\"") + 1;
//              if (expressionStart >= 0) {
//                  IntS expressionEnd = blockLine.Find ("\"", expressionStart) -1;
//                  if (expressionEnd > 0) {
//                      StringS expression = blockLine.Substring (expressionStart, expressionEnd - expressionStart + 1);
//                      if (expression == "TRUE")
//                          newBlock.Replace (stringStart, stringEnd - stringStart + 1, "TestLimitSource = __Expression { __String = \"DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS\"; }");
//                      else if (expression == "FALSE")
//                          newBlock.Replace (stringStart, stringEnd - stringStart + 1, "TestLimitSource = __Expression { __String = \"DC_LIMITS_TYPE_ENUM:USE_LEVELS_SETUP\"; }");
//                      else {
//                          StringS newExpression = "TestLimitSource = __Expression { __String = \"if(" +  expression +
//                                           ", DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS, DC_LIMITS_TYPE_ENUM:USE_LEVELS_SETUP)\"; }";
//                          newBlock.Replace (stringStart, stringEnd - stringStart + 1, newExpression);
//                      }
//                      translated = true;
//                  }
//              }
//          }
//      }

//      return (translated ? newBlock : UTL_VOID);
        return (UTL_VOID);
   }

    RegTrim_SearchB::RegTrim_SearchB()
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

        AddInputParameter(WaitAfterVectorStart, "WaitAfterVectorStart");
        SetParameterAttribute("WaitAfterVectorStart","parameter-group","Setup" );

        AddOutputParameter(Trimming_Data, "Trimming_Data");
        SetParameterAttribute("Trimming_Data","parameter-group","Setup Trim" );

        AddInputParameter(TrimmingPin_LSB_to_MSB, "TrimmingPin_LSB_to_MSB");
        SetParameterAttribute("TrimmingPin_LSB_to_MSB","parameter-group","Setup Trim" );

        AddInputParameter(TrimCode_Num, "TrimCode_Num");
        SetParameterAttribute("TrimCode_Num","parameter-group","Setup Trim" );

        AddInputParameter(StartCode_Num, "StartCode_Num");
        SetParameterAttribute("StartCode_Num","parameter-group","Setup Trim" );

        AddInputParameter(Target_Voltage, "Target_Voltage");
        SetParameterAttribute("Target_Voltage","parameter-group","Setup Trim" );

        AddInputParameter(Delta_V, "Delta_V");
        SetParameterAttribute("Delta_V","parameter-group","Setup Trim" );

        AddInputParameter(Rev_Bit, "Rev_Bit");
        SetParameterAttribute("Rev_Bit","parameter-group","Setup Trim" );

        AddInputParameter(PresetPatterns, "PresetPatterns");
        SetParameterAttribute("PresetPatterns", "display-if", "..ShowPresetArgs");
        SetParameterAttribute("PresetPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "PresetPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed during device preset or during synchronous testing. The Pattern ";
        text_field += "must exist in the PatternSetup or PatternSequence object specified ";
        text_field += "in the test object Entry Objects field.";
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
        text_field += "This preset occurs after preset pattern execution but before PresetPinsLow. ";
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

//      AddInputParameter(TestLimitSource, "TestLimitSource", "DC_LIMITS_TYPE_ENUM:USE_LEVELS_SETUP");
//      text_field = "Enumerated type that selects the test setup and limits used for this block.";
//      SetParameterAttribute("TestLimitSource", "tooltip", text_field);
//      text_field = "TestLimitSource - Selects one of two test setups and one of three test limits for this block.<br>";
//      text_field += "Available TestLimitSources are:";
//      text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
//      text_field += "<tr><td>USE_LEVELS_SETUP</td><td>The test setup and limits are defined in the Levels Object RegTrim_SearchB column. <td></td></tr>";
//      text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>The test setup and limits are defined locally to the block. </td></tr>";
//      text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>The test setup is defined in the Levels Object RegTrim_SearchB column and the test limits are defined in the associated LimitStructure. </td></tr></table>";
//      text_field += "The default value is USE_LEVELS_SETUP.";
//      SetParameterAttribute("TestLimitSource", "description", text_field);
//      SetParameterAttribute("TestLimitSource","parameter-group","Limits" );

//      AddInputParameter(LimitStructure, "LimitStructure");
//      SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
//      SetParameterAttribute("LimitStructure", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
//      text_field = "LimitStructure - An optional limit structure that defines the test limits";
//      SetParameterAttribute("LimitStructure", "tooltip", text_field);
//      text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
//      text_field += "for the pass/fail result of the specified test. ";
//      SetParameterAttribute("LimitStructure", "description", text_field);
//      SetParameterAttribute("LimitStructure","parameter-group","Limits" );

        AddInputParameter(MinorID, "MinorID");
//      SetParameterAttribute("MinorID", "display-if", "..TestLimitSource!=DC_LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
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
//      SetParameterAttribute("LowLimit", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Low test limit (Units must match MeasureRange)";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the low limit for the locally defined test setup. If specified, ";
        text_field += "the units for LowLimit must be the same as those of MeasureRange.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
//      SetParameterAttribute("HighLimit", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High test limit (Units must match MeasureRange)";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the high limit for the locally defined test setup. If specified, ";
        text_field += "the units for HighLimit must be the same as those of MeasureRange.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        MeasurementDelay.SetUnits("S");
        AddInputParameter(MeasurementDelay, "MeasurementDelay");
        text_field = "Delay applied after setup but before measurement (seconds)";
        SetParameterAttribute("MeasurementDelay", "tooltip", text_field);
        text_field = "MeasurementDelay - An optional floating point expression of type seconds that ";
        text_field += "specifies the user delay forced after completion of the test setup, but before ";
        text_field += "the measurement is performed. If omitted, the minimum instrument delay will be ";
        text_field += "asserted.";
        SetParameterAttribute("MeasurementDelay", "description", text_field);
        SetParameterAttribute("MeasurementDelay","parameter-group","Measure Setup" );

        AddInputParameter(MethodOfTest, "MethodOfTest", "MEASURE_METHOD:MEASURE_PARALLEL");
        text_field = "Selects parallel or serial test sequencing";
        SetParameterAttribute("MethodOfTest", "tooltip", text_field);
        text_field = "MethodOfTest - MEASURE_METHOD_ENUM expression selects test sequencing methodology.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>MEASURE_PARALLEL</td><td>Performs tests in parallel if supported by the instrument</td></tr>";
        text_field += "<tr><td>MEASURE_SERIAL</td><td>Performs tests serially</td></tr></table>";
        text_field += "The default value for this parameter is MEASURE_PARALLEL.";
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest","parameter-group","Measure Setup" );

        AddInputParameter(MakeBeforeBreakRelays, "MakeBeforeBreakRelays", "VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK");
        text_field = "Selects instrument connection sequencing (if applicable)";
        SetParameterAttribute("MakeBeforeBreakRelays", "tooltip", text_field);
        text_field = "MakeBeforeBreakRelays - VI_CONNECT_SEQUENCE expression selects relay connection sequencing (as applicable). ";
        text_field += "Available sequences are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Sequencing</b></td></tr>";
        text_field += "<tr><td>VI_MAKE_BEFORE_BREAK</td><td>Connects the VI before disconnecting the DCL</td></tr>";
        text_field += "<tr><td>VI_BREAK_BEFORE_MAKE</td><td>Disconnects the DCL before connecting the VI</td></tr>";
        text_field += "<tr><td>VI_NO_BREAK</td><td>Does not change the VI connection before making the measurement</td></tr></table>";
        text_field += "The default value for this parameter is VI_MAKE_BEFORE_BREAK.";
        SetParameterAttribute("MakeBeforeBreakRelays", "description", text_field);
        SetParameterAttribute("MakeBeforeBreakRelays","parameter-group","Measure Setup" );

        AddInputParameter(OptimizationMethod, "OptimizationMethod", "OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED");
        SetParameterAttribute("OptimizationMethod", "display-if", "..ShowAdditionalArgs");
        text_field = "Select optimization method (if applicable)";
        SetParameterAttribute("OptimizationMethod", "tooltip", text_field);
        text_field = "OptimizationMethod - OPTIMIZATION_METHOD expression selects optimization methodology.<br>";
        text_field += "Available methods are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
        text_field += "<tr><td>OPTIMIZE_FOR_SPEED</td><td>Performs tests using the fastest instrument available</td></tr>";
        text_field += "<tr><td>OPTIMIZE_FOR_ACCURACY</td><td>Performs tests using the most accurate instrument available</td></tr></table>";
        text_field += "The default value for this parameter is OPTIMIZE_FOR_SPEED.";
        SetParameterAttribute("OptimizationMethod", "description", text_field);
        SetParameterAttribute("OptimizationMethod","parameter-group","Measure Setup" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin types are ";
        text_field += "DIGITAL_PINS, DSP_PINS, SERDES_PINS and VI_PINS. ";
        text_field += "All pins must be of the same type.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Measurement" );

        AddInputParameter(ForceValue, "ForceValue");
//      SetParameterAttribute("ForceValue", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Forced value (Volts or Amps)";
        SetParameterAttribute("ForceValue", "tooltip", text_field);
        text_field = "ForceValue - A required floating point expression of type Volts or Amps that ";
        text_field += "specifies the forcing function and magnitude for the locally defined test setup.";
        SetParameterAttribute("ForceValue", "description", text_field);
        SetParameterAttribute("ForceValue","parameter-group","Measurement" );

        AddInputParameter(ForceRange, "ForceRange");
//      SetParameterAttribute("ForceRange", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Forcing range (same units as ForceValue)";
        SetParameterAttribute("ForceRange", "tooltip", text_field);
        text_field = "ForceRange - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the forcing range for the locally defined test setup. If specified, ";
        text_field += "the units for ForceRange must be the same as those of ForceValue. Omission of ";
        text_field += "ForceRange will result in automatic range selection.";
        SetParameterAttribute("ForceRange", "description", text_field);
        SetParameterAttribute("ForceRange","parameter-group","Measurement" );

        AddInputParameter(MeasureRange, "MeasureRange");
//      SetParameterAttribute("MeasureRange", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Measure range (Volts or Amps)";
        SetParameterAttribute("MeasureRange", "tooltip", text_field);
        text_field = "MeasureRange - A required floating point expression of type Volts or Amps that ";
        text_field += "specifies the measurement range for the locally defined test setup. The closest ";
        text_field += "instrument measurement range will be selected. In the case where the specified ";
        text_field += "value exceeds the maximum instrument measurement range, the closest measurement ";
        text_field += "will be selected and no fault will be set.";
        SetParameterAttribute("MeasureRange", "description", text_field);
        SetParameterAttribute("MeasureRange","parameter-group","Measurement" );

        AddInputParameter(LowClamp, "LowClamp");
//      SetParameterAttribute("LowClamp", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Low clamp (Units must be opposite ForceValue)";
        SetParameterAttribute("LowClamp", "tooltip", text_field);
        text_field = "LowClamp - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the low clamp for the locally defined test setup. If specified, ";
        text_field += "the units for LowClamp must be opposite those of ForceValue.";
        SetParameterAttribute("LowClamp", "description", text_field);
        SetParameterAttribute("LowClamp","parameter-group","Measurement" );

        AddInputParameter(HighClamp, "HighClamp");
//      SetParameterAttribute("HighClamp", "display-if", "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High clamp (Units must be opposite ForceValue)";
        SetParameterAttribute("HighClamp", "tooltip", text_field);
        text_field = "HighClamp - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the high clamp for the locally defined test setup. If specified, ";
        text_field += "the units for HighClamp must be opposite those of ForceValue.";
        SetParameterAttribute("HighClamp", "description", text_field);
        SetParameterAttribute("HighClamp","parameter-group","Measurement" );

        InterSampleDelay.SetUnits("S");
        AddInputParameter(InterSampleDelay, "InterSampleDelay");
        SetParameterAttribute("InterSampleDelay", "display-if", "..ShowAdditionalArgs");
        text_field = "Delay applied between measurements when multiple samples are performed (seconds)";
        SetParameterAttribute("InterSampleDelay", "tooltip", text_field);
        text_field = "InterSampleDelay - An optional floating point expression of type seconds that ";
        text_field += "specifies the user delay forced between measurements when multiple samples are ";
        text_field += "taken. If omitted, the minimum instrument delay will be asserted.";
        SetParameterAttribute("InterSampleDelay", "description", text_field);
        SetParameterAttribute("InterSampleDelay","parameter-group","Measurement" );

        AddInputParameter(MeasurementAverages, "MeasurementAverages", "1");
        SetParameterAttribute("MeasurementAverages", "display-if", "..ShowAdditionalArgs");
        text_field = "Number of samples to be averaged";
        SetParameterAttribute("MeasurementAverages", "tooltip", text_field);
        text_field = "MeasurementAverages - An optional unsigned integer that specifies the number ";
        text_field += "of samples to average to calculate the measurement. If omitted, the default of ";
        text_field += "1 sample will be asserted.";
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

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - If SimulatedPerPinMeasurements is empty, the ";
        text_field += "the SimulatedTestResult value will be returned as the block test ";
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

//      AddInputParameter(CharacterizationEnable,  "CharacterizationEnable", "FALSE");
//      SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
//      text_field = "Enables execution of the CharacterizationObject when set to TRUE";
//      SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
//      text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
//      text_field += "optional CharacterizationObject when set to TRUE. The default value for ";
//      text_field += "this parameter is FALSE.";
//      SetParameterAttribute("CharacterizationEnable", "description", text_field);
//      SetParameterAttribute("CharacterizationEnable","parameter-group","Characterization" );

//      AddInputParameter(CharacterizationObject,  "CharacterizationObject", "");
//      SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
//      text_field = "Optional Margin object executed when CharacterizationEnable is TRUE";
//      SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
//      text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
//      text_field += "is set to TRUE.";
//      SetParameterAttribute("CharacterizationObject", "description", text_field);
//      SetParameterAttribute("CharacterizationObject","parameter-group","Characterization" );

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

        AddInputParameter(Display_Val_Data,  "Display_Val_Data", "FALSE");
        SetParameterAttribute("Display_Val_Data","parameter-group","Display Log" );

        AddInputParameter(Char_Data,  "Char_Data", "FALSE");
        SetParameterAttribute("Char_Data","parameter-group","Display Log" );

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin","parameter-group","SelectBin" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterPreset");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;
    }

} // namespace LTXC
