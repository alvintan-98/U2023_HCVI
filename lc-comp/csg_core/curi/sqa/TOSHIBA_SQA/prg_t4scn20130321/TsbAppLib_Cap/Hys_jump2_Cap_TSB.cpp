// *************************************************************************************
//  Module      : Hys_jump2_Cap.cpp
//  Description : Hys test method
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:Hys_v100_jump2_sanokou.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#include "Hys_jump2_Cap_TSB.h"

namespace TSB 
{
    TMFAMILY_CLASS(TSB::Hys_jump2_Cap)

    TM_RETURN Hys_jump2_Cap::Execute()
    {
        return (Hys_jump2_Cap::Execute(0));
    }

    TM_RETURN Hys_jump2_Cap::Execute(IntS phase)
    {
        StringS   error_message;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        Sites SavedSites   = ActiveSites;
        Sites curdut1      = SavedSites;
        SiteIter site_iter = curdut1.Begin();

//        for (site_iter.Begin(); !site_iter.End(); site_iter++) {
        int i;
        IntS        Loop;
        FloatM      Vp          = InputLow;
        FloatM      Vn          = InputHigh;
        FloatM      Vh;
        FloatS      InputDut;
        FloatS      InputLevel;
        FloatS      InputHalf;
        BoolM       Disdut1     = true;
        BoolM       Disdut2     = true;
        IntS        FailSiteCount;
        IntM        fail_test;

 
        if (LevelsSetup.Valid())  LevelsSetup.Execute();

        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT"))
            {
                  local_result = CallAfterSetup.Execute().GetEnumM();
                  test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else  CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","Hys_jump2_Cap","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
 
        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (pattern_setup.Valid())  pattern_setup.SetActivePins(TestPins);

//      TMResultM pattern_result = TM_PASS;
        TMResultM VoutRef = TM_NOTEST;
        TMResultM Vout    = TM_NOTEST;

        DIGITAL.ExecutePattern(TestPatterns);

      //
        if (CallAfterSetupHys.Valid()) CallAfterSetupHys.Execute();

        InputStep  = fabs(InputStep);
//      Loop = int(fabs(ceil((InputHigh - InputLow) / InputStep)));
        int wave_size = int(fabs((InputHigh - InputLow) / InputStep)) + 1;
        FloatS1D  wave_data(wave_size);

        SyncTable  sync_table = RunTime.GetActiveSyncTable();
        const SyncTableRowInfo  &sync_row0 = sync_table.GetRowInfo(0);

        StringS  wave_name = "HDVI_Wave";
        StringS  sync_ref_name = sync_row0.SyncRefName;
        PinM  dest_hdvi = sync_row0.DestinationPins[0];
        PinM  trig_src = sync_row0.SourcePin[0];



        if (by_waveform)
        {
            if (!sync_table.Valid())
            {
                ERR.ReportError(ERR_INVALID_SETUP, "No active SyncTable object.",
		                            UTL_VOID, ACTIVE_SITES, UTL_VOID);
            }

            if (sync_table.GetNumberOfRows() < 1)
            {
                ERR.ReportError(ERR_INVALID_SETUP, "Active SyncTable obejct is empty.",
		                            UTL_VOID, ACTIVE_SITES, UTL_VOID);
            }
        }
        
        VI.StopWaveform(dest_hdvi);
        DIGITAL.DisconnectSyncRefs();
        VI.DisconnectSourceTrigger(dest_hdvi, VI_TRIGGER_STEP);

        DIGITAL.ConnectSyncRefTrigger(sync_ref_name, trig_src, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(dest_hdvi, VI_TRIGGER_STEP, sync_ref_name);

        VI.DeleteAllWaveforms();

//      VoutChangeFlg = 0;
//        VoutRef = Vout;
//       for (int dutnum=0; dutnum<SS_DUT_SIZE; dutnum++) VoutChange[dutnum] = 0;

//     Force_Hyspin_Init();
        switch (InputSource)
        {
            case Input_Hys_VIH :
                for(i=0; i< InputPin.GetNumPins();i++) DIGITAL.SetDriveMode(InputPin[i],DIGITAL_DRV_MODE_HIGH);
                break; 
            case Input_Hys_VIL :
                for(i=0; i< InputPin.GetNumPins();i++) DIGITAL.SetDriveMode(InputPin[i],DIGITAL_DRV_MODE_LOW);
                break; 
        }

        switch(Slope) {
            case SLOPE_Hys_UpDown:
            case SLOPE_Hys_Up:
            {
                InputDut = InputLow;
		            if ( by_waveform )
		            {
                    wave_data[0] = InputDut;
                    for (int i = 1; i < wave_size; i++) wave_data[i] = wave_data[i - 1] + InputStep;

                    VI.StopWaveform(dest_hdvi);
                    //VI.DisconnectSourceTrigger(InputPin, VI_TRIGGER_STEP);
                    //DIGITAL.DisconnectSyncRef(sync_ref_name);
                    VI.DeleteAllWaveforms();

                    //VI.ConnectSourceTrigger(InputPin, VI_TRIGGER_STEP, sync_ref_name);
                    VI.DefineWaveform(wave_name, dest_hdvi, VI_FORCE_V);
                    VI.SetWaveformRange(wave_name, 7V);
                    VI.SetWaveformLoopCount(wave_name, 1);
                    VI.LoadWaveform(wave_name, wave_data);

                    VI.SelectWaveform(wave_name, dest_hdvi);
                    VI.PrepareWaveform();
                    VI.StartWaveform(dest_hdvi);

                    DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                    //DIGITAL.ConnectSyncRefTrigger(sync_ref_name, trig_src, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

                    TIME.Wait(1ms);
                    DEBUG.Breakpoint("BeforeRamp", "");
                }
                else
		            {
                    Force_Hyspin(InputDut);
		            }
                VoutRef = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
 cout << "InputDut =" << InputDut << " VoutRef:" <<  VoutRef << endl;

//              for (i = 1; i <= Loop; i++) {
                i = 0;
                while(curdut1.GetNumSites()>0)
                {
                    InputDut = InputLow + InputStep*i;
                    if (InputDut >= InputHigh)
                    {
                        for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                           Vp[*site_iter]      = 10000V;
                           Disdut1[*site_iter] = false;
                        }
                    }
                    else 
                    {
                        if ( by_waveform )
                        {
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_HIGH);
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                            TIME.Wait(1ms);
                        }
                        else
                        {
                            Force_Hyspin(InputDut);
                        }
//                      Get_Hyspin(InputDut,Vp);
                        Vout = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
 cout << "InputDut =" << InputDut << " Vout:" <<  Vout << endl;
                       for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                            Vp[*site_iter]           = InputDut;
                            if (VoutRef[*site_iter] != Vout[*site_iter]) Disdut1[*site_iter] = false;
                        }
                    }
                    FailSiteCount  = curdut1.DisableFailingSites(Disdut1);
                    RunTime.SetActiveSites(curdut1);
                    site_iter = curdut1.Begin();
                    i++;
                }
            } break;
            case SLOPE_Hys_DownUp:
            case SLOPE_Hys_Down:{
                InputDut = InputHigh;
                if ( by_waveform )
                {
                    wave_data[0] = InputDut;
                    for (int i = 1; i < wave_size; i++) wave_data[i] = wave_data[i - 1] - InputStep;

                    VI.StopWaveform(dest_hdvi);
                    //VI.DisconnectSourceTrigger(InputPin, VI_TRIGGER_STEP);
                    //DIGITAL.DisconnectSyncRef(sync_ref_name);
                    VI.DeleteAllWaveforms();

                    //VI.ConnectSourceTrigger(InputPin, VI_TRIGGER_STEP, sync_ref_name);
                    VI.DefineWaveform(wave_name, dest_hdvi, VI_FORCE_V);
                    VI.SetWaveformRange(wave_name, 7V);
                    VI.SetWaveformLoopCount(wave_name, 1);
                    VI.LoadWaveform(wave_name, wave_data);
                    VI.SelectWaveform(wave_name, dest_hdvi);
                    VI.PrepareWaveform();
                    VI.StartWaveform(dest_hdvi);

                    DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                    //DIGITAL.ConnectSyncRefTrigger(sync_ref_name, trig_src, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                    TIME.Wait(1ms);
                    DEBUG.Breakpoint("BeforeRamp", "");
                }
                else
                {
                    Force_Hyspin(InputDut);
                }

                VoutRef = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
 
 cout << "InputDut =" << InputDut << " VoutRef:" <<  VoutRef << endl;
                i = 0;
                while(curdut1.GetNumSites()>0)
                {
                    InputDut = InputHigh - InputStep*i;
                    if (InputDut <= InputLow)
                    {
                        for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                           Vn[*site_iter]      = -10000V;
                           Disdut1[*site_iter] = false;
                        }
                    }
                    else 
                    {
                        if ( by_waveform )
                        {
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_HIGH);
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                            TIME.Wait(1ms);
                            DEBUG.Breakpoint("BeforeRamp", "");
                        }
                        else
                        {
                            Force_Hyspin(InputDut);
                        }
//                      Get_Hyspin(InputDut,Vn);
                        Vout = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
        RunTime.Breakpoint("AfterDownSearchTest",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterDownSearchTest","Hys_jump2_Cap","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
  cout << "InputDut =" << InputDut << " Vout:" <<  Vout << endl;
                       for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                            Vn[*site_iter]           = InputDut;
                            //Disdut1[*site_iter] = true;
                            if (VoutRef[*site_iter] != Vout[*site_iter]) Disdut1[*site_iter] = false;
                       }
                    }
                    FailSiteCount  = curdut1.DisableFailingSites(Disdut1);
                    RunTime.SetActiveSites(curdut1);
                    site_iter = curdut1.Begin();
                    i++;
                }
            } break;
            default:{
            } break;
        }

        InputHalf = InputDut;

        StringS wave_name2 = "HDVI_Wave2";

        RunTime.SetActiveSites(SavedSites);
        Sites curdut2      = SavedSites;
        site_iter = curdut2.Begin();

        switch(Slope) {
            case SLOPE_Hys_UpDown:{
//              Clear_Vout();
                InputDut = InputHalf - JumpStep;
                if (InputEndLev > 0V) InputLevel = InputEndLev;
                else                  InputLevel = InputLow;

                if ( by_waveform )
                {
                    wave_size = int(fabs((InputDut - InputLevel) / InputStep)) + 1;
                    wave_data.Resize(wave_size);

                    wave_data[0] = InputDut;
                    for (int i = 1; i < wave_size; i++) wave_data[i] = wave_data[i - 1] - InputStep;

                    VI.StopWaveform(dest_hdvi);
                    //VI.DisconnectSourceTrigger(InputPin, VI_TRIGGER_STEP);
                    //DIGITAL.DisconnectSyncRef(sync_ref_name);
                    VI.DeleteWaveform(wave_name);

                    //VI.ConnectSourceTrigger(InputPin, VI_TRIGGER_STEP, sync_ref_name);
                    VI.DefineWaveform(wave_name2, dest_hdvi, VI_FORCE_V);
                    VI.SetWaveformRange(wave_name2, 7V);
                    VI.SetWaveformLoopCount(wave_name2, 1);
                    VI.LoadWaveform(wave_name2, wave_data);
                    VI.SelectWaveform(wave_name2, dest_hdvi);
                    VI.PrepareWaveform();
                    VI.StartWaveform(dest_hdvi);

                    DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                    //DIGITAL.ConnectSyncRefTrigger(sync_ref_name, trig_src, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                    TIME.Wait(1ms);
                    DEBUG.Breakpoint("BeforeRamp", "");
                }
                else
                {
                    Force_Hyspin(InputDut);
                }
                VoutRef = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
  cout << "InputDut2a =" << InputDut << " VoutRef:" <<  VoutRef << endl;
                i = 0;
                while(curdut2.GetNumSites()>0)
                {
                    InputDut = InputHalf - JumpStep - InputStep*i;
                    if (InputDut <= InputLevel)
                    {
                        for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                            Vn[*site_iter]      = -10000V;
                            Vh[*site_iter] = Vp[*site_iter] - Vn[*site_iter];
                            Disdut2[*site_iter] = false;
                       }
                    }
                    else 
                    {
                        if ( by_waveform )
                        {
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_HIGH);
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                            TIME.Wait(1ms);
                        }
                        else
                        {
                            Force_Hyspin(InputDut);
                        }
//                      Get_Hyspin(InputDut,Vn);
                        Vout = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
  cout << "InputDut2a =" << InputDut << " Vout:" <<  Vout << endl;
                       for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                             Vn[*site_iter]           = InputDut;
                             Vh[*site_iter]           = Vp[*site_iter] - Vn[*site_iter];
                             if (VoutRef[*site_iter] != Vout[*site_iter]) Disdut2[*site_iter] = false;
                        }
                    }
                    FailSiteCount  = curdut2.DisableFailingSites(Disdut2);
                    RunTime.SetActiveSites(curdut2);
                    site_iter = curdut2.Begin();
                    i++;
                }
            } break;
            case SLOPE_Hys_DownUp:{
                InputDut = InputHalf + JumpStep;
                if (InputEndLev > 0V) InputLevel = InputEndLev;
                else                  InputLevel = InputHigh;
                if ( by_waveform )
                {
                    wave_size = int(fabs((InputDut - InputLevel) / InputStep)) + 1;
                    wave_data.Resize(wave_size);

                    wave_data[0] = InputDut;
                    for (int i = 1; i < wave_size; i++) wave_data[i] = wave_data[i - 1] + InputStep;

                    VI.StopWaveform(dest_hdvi);
                    //VI.DisconnectSourceTrigger(InputPin, VI_TRIGGER_STEP);
                    VI.DeleteAllWaveforms();

                    //VI.ConnectSourceTrigger(InputPin, VI_TRIGGER_STEP, sync_ref_name);
                    VI.DefineWaveform(wave_name2, dest_hdvi, VI_FORCE_V);
                    VI.SetWaveformRange(wave_name2, 7V);
                    VI.SetWaveformLoopCount(wave_name2, 1);
                    VI.LoadWaveform(wave_name2, wave_data);
                    VI.SelectWaveform(wave_name2, dest_hdvi);
                    VI.PrepareWaveform();
                    VI.StartWaveform(dest_hdvi);

                    DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                    //DIGITAL.ConnectSyncRefTrigger(sync_ref_name, trig_src, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                    TIME.Wait(1ms);
                    DEBUG.Breakpoint("BeforeRamp", "");
                }
                else
                {
                    Force_Hyspin(InputDut);
                }
                VoutRef = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
 cout << "InputDut =" << InputDut << " VoutRef:" <<  VoutRef << endl;
               i = 0;
               while(curdut2.GetNumSites()>0)
                {
                    InputDut = InputHalf + JumpStep + InputStep*i;
                    if (InputDut >= InputHigh)
                    {
                        for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                            Vp[*site_iter]      = 10000V;
                            Vh[*site_iter]      = Vp[*site_iter] - Vn[*site_iter];
                            Disdut2[*site_iter] = false;
                        }
                    }
                    else 
                    {
                        if ( by_waveform )
                        {
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_HIGH);
                            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_LOW);
                            TIME.Wait(1ms);
                        }
                        else
                        {
                            Force_Hyspin(InputDut);
                        }
//                      Get_Hyspin(InputDut,Vp);
                        Vout = DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
        RunTime.Breakpoint("AfterUpSearchTest",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterUpSearchTest","Hys_jump2_Cap","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
  cout << "InputDut2 =" << InputDut << " Vout:" <<  Vout << endl;
                       for (site_iter.Begin(); !site_iter.End(); site_iter++)
                        {
                            Vp[*site_iter]           = InputDut;
                            Vh[*site_iter]           = Vp[*site_iter] - Vn[*site_iter];
                            if (VoutRef[*site_iter] != Vout[*site_iter]) Disdut2[*site_iter] = false;
                       }
                    }
                    FailSiteCount  = curdut2.DisableFailingSites(Disdut2);
                    RunTime.SetActiveSites(curdut2);
                    site_iter = curdut2.Begin();
                    i++;
                }
            } break;
            default:{
            } break;
        }

        RunTime.SetActiveSites(SavedSites);
        site_iter = SavedSites.Begin();

        if (by_waveform)
        {
            VI.StopWaveform(dest_hdvi);
            DIGITAL.DisconnectSyncRefs();
            VI.DisconnectSourceTrigger(dest_hdvi, VI_TRIGGER_STEP);
            VI.DeleteWaveform(wave_name2);

            DIGITAL.SetDriveMode(trig_src, DIGITAL_DRV_MODE_PATTERN);
        }

        if (Slope != SLOPE_Hys_Down)
        {
            local_result = DLOG.Value(Vp, Vp_Limit_Low, Vp_Limit_High,Vp_Limit_High.GetUnits(), UTL_VOID, 
                                      UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
            cout << "Vp: ";
            for (site_iter.Begin(); !site_iter.End(); site_iter++) {
                cout << site_iter;
                if (local_result[*site_iter] == TM_PASS )
                {
                    cout << ":PASS !"; 
                }
                else
                {
                    cout << ":FAIL !";
                    fail_test[*site_iter] |= 0x1;
                }  
            }
            cout << endl;
        }
        if (Slope != SLOPE_Hys_Up) {
            local_result = DLOG.Value(Vn, Vn_Limit_Low, Vn_Limit_High,Vn_Limit_High.GetUnits(), UTL_VOID, 
                                      UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
            cout << "Vn: ";
            for (site_iter.Begin(); !site_iter.End(); site_iter++) {
                cout << site_iter;
                if (local_result[*site_iter] == TM_PASS )
                {
                    cout << ":PASS !"; 
                }
                else
                {
                    cout << ":FAIL !";
                    fail_test[*site_iter] |= 0x2;
                }  
            }
            cout << endl;
        }

        if (Slope == SLOPE_Hys_UpDown || Slope == SLOPE_Hys_DownUp) {
            local_result = DLOG.Value(Vh, Vh_Limit_Low, Vh_Limit_High,Vh_Limit_High.GetUnits(), UTL_VOID, 
                                      UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
            cout << "Vh: ";
            for (site_iter.Begin(); !site_iter.End(); site_iter++) {
                cout << site_iter;
                if (local_result[*site_iter] == TM_PASS )
                {
                    cout << ":PASS !"; 
                }
                else
                {
                    cout << ":FAIL !";
                    fail_test[*site_iter] |= 0x4;
                }  
            }
            cout << endl;
        }

        local_result = DLOG.Value(fail_test, 0, 0,UTL_VOID, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID,
                                  UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
        test_result = DLOG.AccumulateResults(test_result, local_result);

        if (CallAtEnd.Valid()) {
            if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                  local_result = CallAtEnd.Execute().GetEnumM();
                  test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else  CallAtEnd.Execute();
        }

        PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
        if (restore_pattern_setup.Valid()) restore_pattern_setup.SetActivePins(UTL_VOID);
    
        SetResult(test_result);
        return TM_HAS_RESULT;
    }


    TMResultM Hys_jump2_Cap::TestPhase()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        test_result = DIGITAL.WaitForPatternResult(SimulatedTestResult);
        if (!DisablePatternDatalog) {
            DLOG.Functional(TestPins, test_result, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS);
        }
        SetParamPtr();
        CallbackFunction callback(Callback);
        if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"Hys_jump2_Cap","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        }
//      if (CharacterizationObject.Valid() && CharacterizationEnable) {
//          run_time_characterization = true;
//          CharacterizationObject.Execute();
//          run_time_characterization = false;
//      }
        // execute optional CallAtEnd function call
        if (CallAtEnd.Valid()) {
            if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                local_result = CallAtEnd.Execute().GetEnumM();
                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else
                CallAtEnd.Execute();
        }
        return (test_result);
    }

    BoolM Hys_jump2_Cap::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

//      if (TestMode != SETUP_AND_EXECUTE) {
//          error_message = "TestMode only supports SETUP_AND_EXECUTE at the present time.";
//          ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestMode, NO_SITES, UTL_VOID);
//          param_check_status = false;
//      }

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(TestPins, DIGITAL_PINS)) {
                error_message = "TestPins pin type must be DIGITAL_PINS or NULL_PINS. ";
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

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (!pattern_setup.Valid() && TestPatterns.Length()) {
            error_message = "PatternSetup is not valid. A valid PatternSetup object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else {
            pattern_setup.SetActivePins(TestPins);
            if (TestPatterns.Length() > 0) {
//              DIGITAL.TestPattern(TestPatterns, !DisablePatternDatalog, SimulatedTestResult);
            } else {
                error_message = "TestPatterns is not valid or is empty. A valid pattern is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
        }
            if (TestPatternsHys.Length() > 0){
//              DIGITAL.TestPattern(TestPatternsHys, !DisablePatternDatalog, SimulatedTestResult);
            } else {
                error_message = "TestPatternsHys is not valid or is empty. A valid pattern is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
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

//      if (CharacterizationEnable) {
//          if (CharacterizationObject != UTL_VOID && !CharacterizationObject.Valid()) {
//              error_message = "When CharacterizationEnable is true, a valid CharacterizationObject is required.";
//              ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//              param_check_status = false;
//           }
//      }

        return param_check_status;
    }

    void Hys_jump2_Cap::Force_Hyspin (FloatS input)
    {
//      if (DebugMode == ON) print "\nInput=",input,"\t: ";
        switch (InputSource)
        {
            case Input_Hys_VIH :
                DIGITAL.SetVihVil(InputPin,input,input-0.2V);
                break; 
            case Input_Hys_VIL :
                DIGITAL.SetVihVil(InputPin,input+0.2V,input);
                break; 
            case Input_Hys_DPS :
                VI.ForceV(InputPin, input ,7V );
                break; 
            case Input_Hys_PMU :
                VI.ForceV(InputPin, input);
                break; 
            default :
                break; 
        }
        if (!InputWait.Valid()) TIME.Wait(0msec);
        else                    TIME.Wait(InputWait); 
    }

    Hys_jump2_Cap *Hys_jump2_Cap::ParamPtr;

    TMResultM Hys_jump2_Cap::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            pattern_result = DIGITAL.TestPattern(ParamPtr->TestPatterns, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            if (!ParamPtr->run_time_characterization)
                DLOG.Functional(ParamPtr->TestPins, pattern_result, UTL_VOID, UTL_VOID, UTL_VOID, 
                                ParamPtr->MinorID, ER_PASS);
        }
        return pattern_result;
    }

    Hys_jump2_Cap::Hys_jump2_Cap()
    {
        StringS text_field;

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

        AddInputParameter(Slope, "Slope", "SLOPE_Hys:SLOPE_Hys_UpDown");
        SetParameterAttribute("Slope","parameter-group","Hys Setup" );

        AddInputParameter(InputSource, "InputSource", "Input_Hys:Input_Hys_VIH");
        SetParameterAttribute("InputSource","parameter-group","Hys Setup" );

        AddInputParameter(by_waveform, "by_waveform", "FALSE");
        SetParameterAttribute("by_waveform","parameter-group","Hys Setup" );

        AddInputParameter(InputPin, "InputPin");
        SetParameterAttribute("InputPin","parameter-group","Hys Setup" );

        AddInputParameter(InputLow, "InputLow");
        SetParameterAttribute("InputLow","parameter-group","Hys Setup" );

        AddInputParameter(InputHigh, "InputHigh");
        SetParameterAttribute("InputHigh","parameter-group","Hys Setup" );

        AddInputParameter(JumpStep, "JumpStep");
        SetParameterAttribute("JumpStep","parameter-group","Hys Setup" );

        AddInputParameter(InputEndLev, "InputEndLev");
        SetParameterAttribute("InputEndLev","parameter-group","Hys Setup" );

        AddInputParameter(InputStep, "InputStep");
        SetParameterAttribute("InputStep","parameter-group","Hys Setup" );

        AddInputParameter(InputWait, "InputWait");
        SetParameterAttribute("InputWait","parameter-group","Hys Setup" );

        AddInputParameter(CallAfterSetupHys, "CallAfterSetupHys");
        SetParameterAttribute("CallAfterSetupHys","parameter-group","Hys Setup" );

        AddInputParameter(Vp_Limit_Low, "Vp_Limit_Low");
        SetParameterAttribute("Vp_Limit_Low","parameter-group","Hys Limit" );

        AddInputParameter(Vp_Limit_High, "Vp_Limit_High");
        SetParameterAttribute("Vp_Limit_High","parameter-group","Hys Limit" );

        AddInputParameter(Vn_Limit_Low, "Vn_Limit_Low");
        SetParameterAttribute("Vn_Limit_Low","parameter-group","Hys Limit" );

        AddInputParameter(Vn_Limit_High, "Vn_Limit_High");
        SetParameterAttribute("Vn_Limit_High","parameter-group","Hys Limit" );

        AddInputParameter(Vh_Limit_Low, "Vh_Limit_Low");
        SetParameterAttribute("Vh_Limit_Low","parameter-group","Hys Limit" );

        AddInputParameter(Vh_Limit_High, "Vh_Limit_High");
        SetParameterAttribute("Vh_Limit_High","parameter-group","Hys Limit" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin type DIGITAL_PINS.";
        SetParameterAttribute("TestPins", "description", text_field);
        SetParameterAttribute("TestPins","parameter-group","Patterns" );

        AddInputParameter(TestPatterns, "TestPatterns");
        SetParameterAttribute("TestPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "TestPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("TestPatterns", "description", text_field);
        SetParameterAttribute("TestPatterns","parameter-group","Patterns" );

        AddInputParameter(TestPatternsHys, "TestPatternsHys");
        SetParameterAttribute("TestPatternsHys", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "TestPatternsHys - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("TestPatternsHys", "description", text_field);
        SetParameterAttribute("TestPatternsHys","parameter-group","Patterns" );

//      AddInputParameter(TestMode, "TestMode", "FUNC_MODE_ENUM:SETUP_AND_EXECUTE");
//      SetParameterAttribute("TestMode", "tooltip", "Selects test execution mode");
//      text_field = "TestMode - FUNC_MODE_ENUM expression selects test execution mode.<br>";
//      text_field += "Available modes are:";
//      text_field += "<table border=1><tr><td><b>Mode</b></td><td><b>Action</b></td></tr>";
//      text_field += "<tr><td>SETUP **</td><td>Prepares a functional pattern for execution</td></tr>"; 
//      text_field += "<tr><td>EXECUTE **</td><td>Executes a previously setup functional pattern</td></tr>";
//      text_field += "<tr><td>SETUP_AND_EXECUTE</td><td>Prepares the functional pattern and executes it</td></tr></table>";
//      text_field += "** - Mode not currently supported<br>";
//      text_field += "The default value for this parameter is SETUP_AND_EXECUTE.";
//      SetParameterAttribute("TestMode", "description", text_field);
//      SetParameterAttribute("TestMode","parameter-group","Patterns" );
//      SetParameterAttribute("TestMode", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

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
        SetParameterAttribute("MinorID","parameter-group","Patterns" );
        SetParameterAttribute("MinorID", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");
        text_field = "Disables datalog output when set to TRUE";
        SetParameterAttribute("DisablePatternDatalog", "tooltip", text_field);
        text_field = "DisablePatternDatalog - Boolean expression that suppresses datalog generation ";
        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("DisablePatternDatalog", "description", text_field);
        SetParameterAttribute("DisablePatternDatalog","parameter-group","Patterns" );

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in ";
        text_field += "simulation mode. The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult","parameter-group","Simulation" );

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

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin","parameter-group","SelectBin" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;

        // Concurrent test setup
        SetNumPhases (3);
    }

} // namespace TSB

