// *************************************************************************************
//  Module      : FreqTrim_Search_OSCSEL.cpp
//  Description : Frequency test method
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(Base:FreqTrim_Search_OSCSEL_VREW_v100.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#include "FreqTrim_Search_OSCSEL_VREW_TSB.h"

namespace TSB
{
    TMFAMILY_CLASS(TSB::FreqTrim_Search_OSCSEL_VREW)

    TM_RETURN FreqTrim_Search_OSCSEL_VREW::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;
        StringML  efuse_wr_data(TrimBit_Num_OSCSEL*TrimDataCnt_OSCSEL);
        StringML  efuse_wr_dataR(TrimSetBit_Num*TrimSetDataCnt);
        IntM      Set_Trim_Value;
        IntS      DefaultBit_Num_OSCSEL;

        BoolM    Disdut1        = true;
        BoolM    Calc_End_dut   = true;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        Sites SavedSites = ActiveSites;
        Sites ResetSites = SavedSites;
        SiteIter site_no = SavedSites.Begin();
        int i;

        for (i=0;i< TrimCode_Num_OSCSEL.GetSize();i++) {
            if ( DefaultBit_Num_OSCSEL == TrimCode_Num_OSCSEL[i]) {
                DefaultBit_Num_OSCSEL = i;
                break;
            } 
        }

        StringS   Def_Trm_Data_OSCSEL   = "";
        for (i=0; i<TrimBit_Num_OSCSEL; i++) {
            Def_Trm_Data_OSCSEL += "0";
        }


        IntM      F_Trim_Value0_OSC = Default_TrimBit_Num_OSCSEL;
        IntM      F_Trim_Value1_OSC = 0;
        IntM      t_val_OSC         = DefaultBit_Num_OSCSEL;
        IntM      t_val0_OSC        = DefaultBit_Num_OSCSEL;
        IntM      t_val1_OSC        = 0;
        IntM      t_val_OSC_next    = DefaultBit_Num_OSCSEL;
        FloatM1D  F_get_Value_OSC(TrimCode_Num_OSCSEL.GetSize()); // = 0Hz;
        FloatM1D  F_del_Value_OSC(TrimCode_Num_OSCSEL.GetSize()); // = 999MHz;
        IntM      Test_flg_OSC      = 0;
        IntM      t_flg             = 0;
//      StringM   Trimming_Data_OSCSEL   = "";
        StringM   Trimming_Data_OSCSEL   = Def_Trm_Data_OSCSEL;
//      StringM   Trimming_Data_OSCSEL_o = "";
        StringM   Trimming_Data_OSCSEL_o = Def_Trm_Data_OSCSEL;
        int       k = 0;



//k0    for (site_no.Begin(); !site_no.End(); site_no++) {
 
//k0        if (ExecuteSitesSerially) RunTime.SetActiveSites(site_no.GetValue());

            if (LevelsSetup.Valid()) LevelsSetup.Execute();

            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else CallAfterSetup.Execute();
            }
            RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "FreqTrim_Search_OSCSEL_VREW","",UTL_VOID));

//          Exec_PrintAlgInfo();

            if (Set_Trimming_Data.Valid()) {
                for (site_no.Begin(); !site_no.End(); site_no++)
                {
                    Set_Trim_Value[*site_no] = 0;
                    if (Set_Trimming_Data[*site_no].Length()>0)
                    {
                        for ( i=0;i<Set_Trimming_Data[*site_no].Length();i++)
                        {
                            if (Set_Trimming_Data[*site_no].Substring(Set_Trimming_Data[*site_no].Length()-1-i,1) == "1")
                            {
                                Set_Trim_Value[*site_no] += (1 << i);
                            }
                        }
                    }
                }
                
                Exec_Trim_wr_S(Set_Trim_Value, WRStartLabelR, TrimSetBit_Num, TrimSetDataCnt, SavedSites);
            }

            Exec_Trim_wr_S(F_Trim_Value0_OSC, WRStartLabel, TrimBit_Num_OSCSEL, TrimDataCnt_OSCSEL, SavedSites);

            if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS) {
                if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);

                TMResultM pattern_result = TM_PASS;

                DIGITAL.ExecutePattern(PresetPatterns);
                if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                else                               TIME.Wait(WaitAfterVectorStart); 
            }

            if (CallAfterPreset.Valid()) {
                if (CheckReturnType(CallAfterPreset, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterPreset.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else  CallAfterPreset.Execute();
            }
            RunTime.Breakpoint("AfterPreset",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "FreqTrim_Search_OSCSEL_VREW","",UTL_VOID)+PresetPatterns);

          //     *** OSCSEL Meas 
          // start measure context block
//k0        if (MethodOfTest == ASYNCHRONOUS)
                TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);
//k0        else
//k0            TMU.MeasureFrequencyByCount(TestPins, PresetPatterns, DIGITAL_EXEC_BURST_DEFINED,SampleSize, MaxExpectedFrequency, TMU_TRIGGER_START, PerPinMeasurements,
//k0                                        SimulatedPerPinMeasurements);


            for (site_no.Begin(); !site_no.End(); site_no++) {
                F_get_Value_OSC[*site_no] [t_val0_OSC[*site_no]] = PerPinMeasurements[*site_no][0];
            }  

            if (Display_Val_Data) {
                cout << endl;
                cout << "**** Triming Meas Val(OSCSEL=" << Default_TrimBit_Num_OSCSEL << ") ****" << endl;
                for (site_no.Begin(); !site_no.End(); site_no++) {
                    Print_Trim_OSC(site_no,F_Trim_Value0_OSC[*site_no],F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]]);
                    cout << endl;
                }
            }

          // process datalog
            local_result = DLOG.Value(TestPins, PerPinMeasurements, FloatM1D(TestPins.GetNumPins(),LowLimit),FloatM1D(TestPins.GetNumPins(), HighLimit),
                                      PerPinMeasurements.GetUnits(), UTL_VOID,FailBin.Valid() ? FailBin.GetName() :  UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);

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
                RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "FreqTrim_Search_OSCSEL_VREW","",local_result));
            }
            if (CharacterizationObject.Valid() && CharacterizationEnable) {
                run_time_characterization = true;
                CharacterizationObject.Execute();
                run_time_characterization = false;
            }

            test_result = DLOG.AccumulateResults(test_result, local_result);

            for (site_no.Begin(); !site_no.End(); site_no++) {
                if (test_result[*site_no] == TM_PASS ) Disdut1[*site_no] = true; 
                else                                   Disdut1[*site_no] = false;
            }

            int FailSiteCount  = SavedSites.DisableFailingSites(Disdut1);
            RunTime.SetActiveSites(SavedSites);

            Sites curdut1 = SavedSites;
            site_no       = curdut1.Begin();

            if (curdut1.GetNumSites()>0) {

                for (site_no.Begin(); !site_no.End(); site_no++) {
                    if (F_get_Value_OSC[*site_no, t_val0_OSC[*site_no]] >= Target_Freq) {
                        if (t_val0_OSC[*site_no] != 0) {
                            t_val1_OSC[*site_no]                           = 0;
                            F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] = F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] - Target_Freq;
                            F_Trim_Value0_OSC[*site_no]                    = TrimCode_Num_OSCSEL[t_val1_OSC[*site_no]];
                            Test_flg_OSC[*site_no]                         = 0;
                        }
                        else Calc_End_dut[*site_no] = false;
                    }
                    else {
                        if (t_val0_OSC[*site_no] != TrimCode_Num_OSCSEL.GetSize()-1) {
                            t_val1_OSC[*site_no]                           = TrimCode_Num_OSCSEL.GetSize()-1;
                            F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] = Target_Freq - F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]];
                            F_Trim_Value0_OSC[*site_no]                    = TrimCode_Num_OSCSEL[t_val1_OSC[*site_no]];
                            Test_flg_OSC[*site_no]                         = 1;
                        }
                        else Calc_End_dut[*site_no] = false;
                    }
                    t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                }

                FailSiteCount  = curdut1.DisableFailingSites(Calc_End_dut);
                RunTime.SetActiveSites(curdut1);

                Sites curdut3 = curdut1;
                site_no       = curdut3.Begin();

                Exec_Trim_wr_S(F_Trim_Value0_OSC, WRStartLabel, TrimBit_Num_OSCSEL, TrimDataCnt_OSCSEL, curdut3);

                if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS) {
                    if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);

                    DIGITAL.ExecutePattern(PresetPatterns);
                    if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                    else                               TIME.Wait(WaitAfterVectorStart); 
                }
                RunTime.Breakpoint("AfterPreset2",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "FreqTrim_Search_OSCSEL_VREW","",UTL_VOID)+PresetPatterns);

                TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);

                for (site_no.Begin(); !site_no.End(); site_no++) {
                    F_get_Value_OSC[*site_no] [t_val0_OSC[*site_no]] = PerPinMeasurements[*site_no][0];
                    t_val_OSC_next[*site_no] = int(MATH.Round((t_val0_OSC[*site_no]+t_val1_OSC[*site_no])/2));

                    if (Display_Val_Data) {
                        Print_Trim_OSC(site_no,F_Trim_Value0_OSC[*site_no],F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]]);
                    }

                   if ( Test_flg_OSC[*site_no] == 0 )
                   {
                       if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] >= Target_Freq)
                       {
                           if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                           {
                               t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                           }
                           Calc_End_dut[*site_no] = false;
                       }
                       else {
                           F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]] = Target_Freq - F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]];
                           if ((t_val0_OSC[*site_no] == t_val_OSC_next[*site_no]) || (t_val1_OSC[*site_no] == t_val_OSC_next[*site_no]))
                           {
                               if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                               {
                                   t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                               }
                               else
                               {
                                   t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                               }
                               Calc_End_dut[*site_no] = false;
                           }
                           else {
                               if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                               {
                                   t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                               }
                               else
                               {
                                   t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                               }
                               F_Trim_Value0_OSC[*site_no] = TrimCode_Num_OSCSEL[t_val_OSC_next[*site_no]];
                           }
                       }
                   }
                   else {
                       if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] <= Target_Freq){
                           if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] < F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]]) {
                               t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                           }
                           Calc_End_dut[*site_no] = false;
                       }
                       else {
                           F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]] =  F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] - Target_Freq;
                           if ((t_val0_OSC[*site_no] == t_val_OSC_next[*site_no]) || (t_val1_OSC[*site_no] == t_val_OSC_next[*site_no]))
                           {
                               if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                               {
                                   t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                               }
                               else {
                                   t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                               }
                               Calc_End_dut[*site_no] = false;
                           }
                           else {
                               if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                               {
                                   t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                               }
                               else {
                                   t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                               }
                               F_Trim_Value0_OSC[*site_no] = TrimCode_Num_OSCSEL[t_val_OSC_next[*site_no]];
                           }
                       }
                   } //if_end(Test_flg_OSC)
                } //for_end(curdut3)

                FailSiteCount  = curdut3.DisableFailingSites(Calc_End_dut);
                RunTime.SetActiveSites(curdut3);

                Sites curdut4 = curdut3;
                site_no       = curdut4.Begin();

                while (curdut4.GetNumSites()>0) {

                    Exec_Trim_wr_S(F_Trim_Value0_OSC, WRStartLabel, TrimBit_Num_OSCSEL, TrimDataCnt_OSCSEL, curdut4);

                    if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS)
                    {
                        if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);

                        DIGITAL.ExecutePattern(PresetPatterns);
                        if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                        else                               TIME.Wait(WaitAfterVectorStart); 
                    }
                    RunTime.Breakpoint("AfterPreset3",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "FreqTrim_Search_OSCSEL_VREW","",UTL_VOID)+PresetPatterns);

                    TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);


                    for (site_no.Begin(); !site_no.End(); site_no++) {
                        F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]  = PerPinMeasurements[*site_no][0];
                        if (Display_Val_Data) {
                            Print_Trim_OSC(site_no,F_Trim_Value0_OSC[*site_no],F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]);
                        }

                        if ( Test_flg_OSC[*site_no] == 0 )
                        {
                            if (F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]] >= Target_Freq)
                            {
                                F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]] = F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]] - Target_Freq;
                                if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) {
                                    t_val0_OSC[*site_no] = t_val_OSC_next[*site_no];
                                    if (F_del_Value_OSC[*site_no][t_val_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) {
                                        t_val_OSC[*site_no]=t_val_OSC_next[*site_no];
                                    }
                                }
                                else if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] == F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) {
                                }
                                else {
                                     cout << endl;
                                     cout << resetiosflags(ios::hex);
                                     cout << site_no << " Triming_OSCSEL=<Calc NG>";
                                     Calc_End_dut[*site_no] = false;
                                }
                            }
                            else {
                                F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]] = Target_Freq - F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]];
                                if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] < F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                {
                                    t_val1_OSC[*site_no] = t_val_OSC_next[*site_no];
                                    if (F_del_Value_OSC[*site_no][t_val_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                    {
                                        t_val_OSC[*site_no]=t_val_OSC_next[*site_no];
                                    }
                                }
                                else if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] == F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) { }
                                else {
                                     cout << endl;
                                     cout << resetiosflags(ios::hex);
                                     cout << site_no << " Triming_OSCSEL=<Calc NG>";
                                     Calc_End_dut[*site_no] = false;
                                }
                            }

                            t_val_OSC_next[*site_no] = int(MATH.Round((t_val0_OSC[*site_no]+t_val1_OSC[*site_no])/2));
                            if ((t_val0_OSC[*site_no] == t_val_OSC_next[*site_no]) || (t_val1_OSC[*site_no] == t_val_OSC_next[*site_no]))
                            {
                                if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                                {
                                    t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                                }
                                else {
                                    t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                                }
                                Calc_End_dut[*site_no] = false;
                            }
                            else {
                                F_Trim_Value0_OSC[*site_no] = TrimCode_Num_OSCSEL[t_val_OSC_next[*site_no]];
                            }
                        }
                        else {
                            if (F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]] <= Target_Freq)
                            {
                                F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]] = Target_Freq - F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]];
                                if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] < F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                {
                                    t_val0_OSC[*site_no] = t_val_OSC_next[*site_no];
                                    if (F_del_Value_OSC[*site_no][t_val_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                    {
                                        t_val_OSC[*site_no]=t_val_OSC_next[*site_no];
                                    }
                                }
                                else if (F_get_Value_OSC[*site_no][t_val0_OSC[*site_no]] == F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) { }
                                else {
                                     cout << endl;
                                     cout << resetiosflags(ios::hex);
                                     cout << site_no << " Triming_OSCSEL=<Calc NG>";
                                     Calc_End_dut[*site_no] = false;
                                }
                            }
                            else {
                                F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]] = F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]] - Target_Freq;
                                if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] > F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                {
                                    t_val1_OSC[*site_no] = t_val_OSC_next[*site_no];
                                    if (F_del_Value_OSC[*site_no][t_val_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val_OSC_next[*site_no]])
                                    {
                                        t_val_OSC[*site_no]=t_val_OSC_next[*site_no];
                                    }
                                }
                                else if (F_get_Value_OSC[*site_no][t_val1_OSC[*site_no]] == F_get_Value_OSC[*site_no][t_val_OSC_next[*site_no]]) {  }
                                else {
                                     cout << endl;
                                     cout << resetiosflags(ios::hex);
                                     cout << site_no << " Triming_OSCSEL=<Calc NG>";
                                     Calc_End_dut[*site_no] = false;
                                }
                            }
                            t_val_OSC_next[*site_no] = int(MATH.Round((t_val0_OSC[*site_no]+t_val1_OSC[*site_no])/2));
                            if ((t_val0_OSC[*site_no] == t_val_OSC_next[*site_no]) || (t_val1_OSC[*site_no] == t_val_OSC_next[*site_no]))
                            {
                                if (F_del_Value_OSC[*site_no][t_val0_OSC[*site_no]] > F_del_Value_OSC[*site_no][t_val1_OSC[*site_no]])
                                {
                                    t_val_OSC[*site_no]=t_val1_OSC[*site_no];
                                }
                                else {
                                    t_val_OSC[*site_no]=t_val0_OSC[*site_no];
                                }
                                Calc_End_dut[*site_no] = false;
                            }
                            else {
                                F_Trim_Value0_OSC[*site_no] = TrimCode_Num_OSCSEL[t_val_OSC_next[*site_no]];
                            }
                        } //if_end(Test_flg_OSC)

                        FailSiteCount  = curdut4.DisableFailingSites(Calc_End_dut);
                        RunTime.SetActiveSites(curdut4);

                        site_no       = curdut4.Begin();
                    } //for_end(dut)
                } //while_end

                RunTime.SetActiveSites(SavedSites);
            }
            site_no       = SavedSites.Begin();

            for (site_no.Begin(); !site_no.End(); site_no++) {
                F_Trim_Value1_OSC[*site_no] = TrimCode_Num_OSCSEL[t_val_OSC[*site_no]];
                IntS F_Trim_Value3_OSC  = TrimCode_Num_OSCSEL[t_val_OSC[*site_no]] ^ Rev_Bit_OSC;
                for (i=0;i< TrimBit_Num_OSCSEL;i++) {
                    if (F_Trim_Value3_OSC & 1 <<i ) Trimming_Data_OSCSEL[*site_no] = "1" + Trimming_Data_OSCSEL[*site_no];
                    else                            Trimming_Data_OSCSEL[*site_no] = "0" + Trimming_Data_OSCSEL[*site_no];
                    if (F_Trim_Value1_OSC[*site_no] & 1 <<i ) Trimming_Data_OSCSEL_o[*site_no] = "1" + Trimming_Data_OSCSEL_o[*site_no];
                    else                                      Trimming_Data_OSCSEL_o[*site_no] = "0" + Trimming_Data_OSCSEL_o[*site_no];
                }
            }

            if ((Log_Disp_SW) || (Display_Val_Data)) {
                int x_cnt = 0;
                cout << endl;
                for (site_no.Begin(); !site_no.End(); site_no++) {
                    if (x_cnt == 0)
                    {
                        cout << endl;
                        cout << "          \t" << "OSCSEL[" << TrimBit_Num_OSCSEL << ":0]";
                    }
                    x_cnt++;
//                  if ( curdut2 & (1<<dut) )
//                  {
//                      print "\n[Default_osc]:\t",F_Trim_Value1_OSC[dut],"(",Trimming_Data_OSCSEL_o[dut],")\t DUT",dut+1;
                        cout << endl;
                        cout << "[Default_osc]:\t" << F_Trim_Value1_OSC[*site_no] << "(" << Trimming_Data_OSCSEL_o[*site_no] << ")\t" << site_no;
//                      print "\n[EXOR_osc]   :\t"," (",Trimming_Data_OSCSEL[dut],")";
                        cout << "\n[EXOR_osc]   :\t" << " (" << Trimming_Data_OSCSEL[*site_no] << ")";
//                  }
//                  else {
//                     if (FKEY.num()&Fkey_Alltest){
//                          print "\n[Default_osc]:\t",F_Trim_Value1_OSC[dut],"(",Trimming_Data_OSCSEL_o[dut],")\t DUT",dut+1;
//                          print "\n[EXOR_osc]   :\t"," (",Trimming_Data_OSCSEL[dut],")";
//                     }
//                  }
                }
                cout << endl;
            }

            if (Set_Trimming_Data.Valid()) {
                IntM      Reset_Trim_Value = 0;
                Exec_Trim_wr_S(Reset_Trim_Value, WRStartLabelR, TrimSetBit_Num, TrimSetDataCnt, ResetSites);
            }

            IntM      Reset_F_Trim_Value0_OSC = 0;
            Exec_Trim_wr_S(Reset_F_Trim_Value0_OSC, WRStartLabel, TrimBit_Num_OSCSEL, TrimDataCnt_OSCSEL, ResetSites);


          // execute optional CallAtEnd function call
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else CallAtEnd.Execute();
            }

//k0        if (!ExecuteSitesSerially) break;
//k0    }

        if (ExecuteSitesSerially) RunTime.SetActiveSites(SavedSites);

        if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS)
            if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(UTL_VOID);

        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID) test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    void FreqTrim_Search_OSCSEL_VREW::Exec_Trim_wr_S(IntM TTBData, StringS TrimStaAddrX, IntS TrimBit_NumX, IntS TrimDataCntX, Sites WrSites)
    {
        StringML  efuse_wr_data(TrimBit_NumX*TrimDataCntX);
        StringSL  efuse_wr_label(1);

        SiteIter SiteNo = WrSites.Begin();

        StringML  efuse_wr_dataX(TrimBit_NumX*TrimDataCntX);

        for (SiteNo.Begin(); !SiteNo.End(); SiteNo++) {
            int k = 0;
            int i,j;
            for (int i = TrimBit_NumX-1; i >=0; i--) {
                if (TTBData[*SiteNo] & (1<<i)) {
                    for(j=0; j<TrimDataCntX; j++) {
                        efuse_wr_dataX[*SiteNo][k]= "1";
                        k++;  
                    }
                } else {
                    for(j=0; j<TrimDataCntX; j++) {
                        efuse_wr_dataX[*SiteNo][k]= "0";
                        k++;
                    }
                } 
            }
        }

        PatternBurst patBurst(PresetPatterns);
        int patIndex = 0;
        Pattern testPat = patBurst.GetPattern(patIndex).GetName();

        efuse_wr_label[0] = testPat.GetName() + "." + TrimStaAddrX;
        DIGITAL.ModifyVectors(TrimSetPin_OSCSEL, patBurst.GetName(), efuse_wr_label[0], efuse_wr_dataX); 

    }

    void FreqTrim_Search_OSCSEL_VREW::Print_Trim_OSC(SiteIter dut0, IntS F_Trim_Value_O, FloatS F_get_Value_O)
    {
        cout << resetiosflags(ios::hex);
        cout << dut0 << " Trimming_Data_OSCSEL=";
        cout << hex << showbase << F_Trim_Value_O;
        cout << resetiosflags(ios::hex);
        cout << "(OSCSEL:" << F_Trim_Value_O << ") /" << F_get_Value_O;
    }

//    void FreqTrim_Search_OSCSEL_VREW::Exec_PrintAlgInfo()
//    {
//        if (Log_Disp_SW) {
//            string pname=VectorFile.lpat();
//            cout << endl;
//            cout << " ---< " << TEST.id() << ":" << TEST.desc() << " (" << algoname << "/" << algover << ")";
//            cout << " Pat(grp)= " << pname << " Vdd= " << DPS[0].SVal() << " Freq= " << 1/TestRate.rate(1) << " >--- " << endl;
//        }
//    }

    BoolM FreqTrim_Search_OSCSEL_VREW::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (TestPins.GetNumPins() <= 0) {
            error_message = "TestPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        } else {
            if (!VerifyBasicTypes(TestPins, DIGITAL_PINS)) {
                error_message = "TestPins pin type must be DIGITAL_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
                param_check_status = false;
            }
        }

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
//              error_message = "LimitStructure is not valid or is empty. A valid LimitStruct object is required when TestLimitSource = USE_LIMIT_STRUCT.";
//              ERR.ReportError(ERR_INVALID_OBJECT, error_message, TestLimitSource, NO_SITES, UTL_VOID);
//              param_check_status = false;
//          }
//      } else {
//          error_message = "TestLimitSource is not valid or is empty. A valid LIMITS_TYPE_ENUM is required.";
//          ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestLimitSource, NO_SITES, UTL_VOID);
//          param_check_status = false;
//      }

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

        if (PresetTestPins.GetNumPins() > 0) {
            if (!VerifyBasicTypes(PresetTestPins, DIGITAL_PINS)) {
                error_message = "PresetTestPins pin type must be DIGITAL_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, PresetTestPins);
                param_check_status = false;
            }
            if (PresetPatterns.Length()) {
                RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);
//              if (OverridePatternFails) 
                    DIGITAL.ExecutePattern(PresetPatterns);
//              else
//                  TMResultM pattern_result = DIGITAL.TestPattern(PresetPatterns, !DisablePatternDatalog, TM_PASS);
            } else if (MethodOfTest == SYNCHRONOUS) {
                error_message = "PresetPatterns is not specified or is empty.";
                error_message += "This field is required when MethodOfTest is SYNCHRONOUS.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, TestPins);
                param_check_status = false;
            }
        } else if (PresetPatterns.Length()) {
            error_message = "PresetTestPins is not specified or is empty." ;
            error_message += "This field is required when PresetPatterns is specified.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins);
            param_check_status = false;
        }

        if (CallAfterPreset != UTL_VOID && !CallAfterPreset.Valid()) {
            error_message = "CallAfterPreset is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!MaxExpectedFrequency.Valid()) {
            error_message = "MaxExpectedFrequency is not valid or is empty. A valid MaxExpectedFrequency is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, MaxExpectedFrequency, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (MethodOfTest == ASYNCHRONOUS)
            TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,
                                        SimulatedPerPinMeasurements);
        else if (MethodOfTest == SYNCHRONOUS)
            TMU.MeasureFrequencyByCount(TestPins, PresetPatterns, DIGITAL_EXEC_BURST_DEFINED,
                                        SampleSize, MaxExpectedFrequency, TMU_TRIGGER_START, PerPinMeasurements,
                                        SimulatedPerPinMeasurements);
        else {
            error_message = "MethodOfTest is not valid or is empty. A valid FREQ_TEST_METHOD_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, MethodOfTest, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (EnablePerPinMeasurements) {
            TMU.ReadPulseCount(TestPins, NumberOfPulses, SimulatedNumberOfPulses);
            TMU.ReadGateTime(TestPins, GateTime, SimulatedGateTime);
            TMU.ReadResolution(TestPins, MeasureResolution, SimulatedMeasureResolution);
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

    FreqTrim_Search_OSCSEL_VREW *FreqTrim_Search_OSCSEL_VREW::ParamPtr;

    TMResultM FreqTrim_Search_OSCSEL_VREW::Callback()
    {
        FloatM1D per_pin_measurements;
        if (ParamPtr->MethodOfTest == ASYNCHRONOUS)
            TMU.MeasureFrequencyByCount(ParamPtr->TestPins, ParamPtr->SampleSize, ParamPtr->MaxExpectedFrequency, per_pin_measurements,
                                        ParamPtr->SimulatedPerPinMeasurements);
        else
            TMU.MeasureFrequencyByCount(ParamPtr->TestPins, ParamPtr->PresetPatterns, DIGITAL_EXEC_BURST_DEFINED,
                                        ParamPtr->SampleSize, ParamPtr->MaxExpectedFrequency, TMU_TRIGGER_START, per_pin_measurements,
                                        ParamPtr->SimulatedPerPinMeasurements);
        TMResultM local_result = TM_NOTEST;
//      if (ParamPtr->TestLimitSource != USE_LIMIT_STRUCT)
            local_result = DLOG.Value(ParamPtr->TestPins, per_pin_measurements, FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->LowLimit), 
                       FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->HighLimit), UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                       ParamPtr->MinorID, ER_PASS, !ParamPtr->run_time_characterization);
//      else
//          local_result = DLOG.ValueLS(ParamPtr->TestPins, ParamPtr->PerPinMeasurements, ParamPtr->LimitStructure, !ParamPtr->run_time_characterization);

       return local_result;
    }

    // To translate the block ascii string
    StringS FreqTrim_Search_OSCSEL_VREW::TranslateMethodArguments(const StringS &blockStr) const
    {
        return (UTL_VOID);
    }

    FreqTrim_Search_OSCSEL_VREW::FreqTrim_Search_OSCSEL_VREW()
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

        AddOutputParameter(Trimming_Data_OSCSEL, "Trimming_Data_OSCSEL");
        SetParameterAttribute("Trimming_Data_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimSetPin_OSCSEL, "TrimSetPin_OSCSEL");
        SetParameterAttribute("TrimSetPin_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimBit_Num_OSCSEL, "TrimBit_Num_OSCSEL");
        SetParameterAttribute("TrimBit_Num_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimDataCnt_OSCSEL, "TrimDataCnt_OSCSEL");
        SetParameterAttribute("TrimDataCnt_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimStaAddr_OSCSEL, "TrimStaAddr_OSCSEL");
        SetParameterAttribute("TrimStaAddr_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(WRStartLabel, "WRStartLabel");
        SetParameterAttribute("WRStartLabel","parameter-group","Setup Trim" );

        AddInputParameter(TrimCode_Num_OSCSEL, "TrimCode_Num_OSCSEL");
        SetParameterAttribute("TrimCode_Num_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(Default_TrimBit_Num_OSCSEL, "Default_TrimBit_Num_OSCSEL");
        SetParameterAttribute("Default_TrimBit_Num_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(Target_Freq, "Target_Freq");
        SetParameterAttribute("Target_Freq","parameter-group","Setup Trim" );

        AddInputParameter(Rev_Bit_OSC, "Rev_Bit_OSC");
        SetParameterAttribute("Rev_Bit_OSC","parameter-group","Setup Trim" );

        AddOutputParameter(Set_Trimming_Data, "Set_Trimming_Data");
        SetParameterAttribute("Set_Trimming_Data","parameter-group","Setup Trim2" );

        AddInputParameter(TrimSetBit_Num, "TrimSetBit_Num");
        SetParameterAttribute("TrimSetBit_Num","parameter-group","Setup Trim2" );

        AddInputParameter(TrimSetDataCnt, "TrimSetDataCnt");
        SetParameterAttribute("TrimSetDataCnt","parameter-group","Setup Trim2" );

        AddInputParameter(TrimSetStaAddr, "TrimSetStaAddr");
        SetParameterAttribute("TrimSetStaAddr","parameter-group","Setup Trim2" );

        AddInputParameter(WRStartLabelR, "WRStartLabelR");
        SetParameterAttribute("WRStartLabelR","parameter-group","Setup Trim2" );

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
        SetParameterAttribute("PresetTestPins", "description", text_field);
        SetParameterAttribute("PresetTestPins","parameter-group","Preset Patterns" );

//      AddInputParameter(OverridePatternFails, "OverridePatternFails", "FALSE");
//      SetParameterAttribute("OverridePatternFails", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
//      SetParameterAttribute("OverridePatternFails", "tooltip", "Ignores patterns failures when set to TRUE");
//      text_field = "OverridePatternFails - Boolean expression that causes the pattern to be executed ";
//      text_field += "ignoring failures if set to TRUE. The default value for this parameter is FALSE.";
//      SetParameterAttribute("OverridePatternFails", "description", text_field);
//      SetParameterAttribute("OverridePatternFails","parameter-group","Preset Patterns" );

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

//      AddInputParameter(TestLimitSource, "TestLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
//      text_field = "Selects the limits from a local definition or limit structure";
//        SetParameterAttribute("TestLimitSource", "tooltip", text_field);
//        text_field = "TestLimitSource - Selects the test limits from a local definition or ";
//        text_field = "limit structure.<br>";
//        text_field += "Available TestLimitSources are:";
//        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
//        text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>Uses the local test limits</td></tr>";
//        text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>Uses the limit structure for test</td></tr></table>";
//        text_field += "The default value for this parameter is USE_LOCAL_LIMITS.";
//        SetParameterAttribute("TestLimitSource", "description", text_field);
//        SetParameterAttribute("TestLimitSource","parameter-group","Limits" );

        AddInputParameter(MinorID, "MinorID");
//      SetParameterAttribute("MinorID", "display-if", "..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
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
//      SetParameterAttribute("LowLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Low test limit (Hz)";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression of type Hertz that ";
        text_field += "specifies the low limit to compare the measured value against.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
//      SetParameterAttribute("HighLimit", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "High test limit (Hz)";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression of type Hertz that ";
        text_field += "specifies the high limit to compare the measured value against.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

//      AddInputParameter(LimitStructure, "LimitStructure");
//      SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
//      SetParameterAttribute("LimitStructure", "display-if", "..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
//      text_field = "LimitStructure - An optional limit structure that defines the test limits";
//      SetParameterAttribute("LimitStructure", "tooltip", text_field);
//      text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
//      text_field += "for the pass/fail result of the specified test. ";
//      SetParameterAttribute("LimitStructure", "description", text_field);
//      SetParameterAttribute("LimitStructure","parameter-group","Limits" );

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
        text_field += "The default value for this parameter is ASYNCHRONOUS.";
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest","parameter-group","Measurement" );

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

        AddInputParameter(Display_Val_Data,  "Display_Val_Data", "FALSE");
        SetParameterAttribute("Display_Val_Data","parameter-group","Display Log" );

        AddInputParameter(Log_Disp_SW, "Log_Disp_SW", "FALSE");
        SetParameterAttribute("Log_Disp_SW","parameter-group","Log Mode" );

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin","parameter-group","SelectBin" );

        // register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterPreset");
        AddLocalBreakpoint("AfterTest");

        // initialize class variables
        run_time_characterization = false;
    }
} // namespace TSB
