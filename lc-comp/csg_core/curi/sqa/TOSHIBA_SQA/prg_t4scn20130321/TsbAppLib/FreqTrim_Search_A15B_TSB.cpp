// *************************************************************************************
//  Module      : FreqTrim_Search_A15B.cpp
//  Description : DC test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
#include "FreqTrim_Search_A15B_TSB.h"

namespace TSB
{
    TMFAMILY_CLASS(TSB::FreqTrim_Search_A15B)

    TM_RETURN FreqTrim_Search_A15B::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        if (!TrimmingPin_SearchBit.Valid())       TrimmingPin_SearchBit       = 0;
        if (!TrimSetPin_OSCSEL_SearchBit.Valid()) TrimSetPin_OSCSEL_SearchBit = 0;
        if (!Rev_Bit.Valid())     Rev_Bit     = 0;
        if (!Rev_Bit_OSC.Valid()) Rev_Bit_OSC = 0;
        if (!Init_TrimBit_Num.Valid()) Init_TrimBit_Num = -1;

        FloatS TrimCnt;
        FloatS TrimCnt_OSC;
        IntS TrimPinCnt;
        IntS TrimPinCnt_OSC;
        if (TrimmingPin_SearchBit == 0) {
            TrimCnt=MATH.Pow(2,FloatS(TrimmingPin_LSB_to_MSB.GetNumPins()));
            TrimPinCnt = TrimmingPin_LSB_to_MSB.GetNumPins()+1;
        }
        else {
            TrimCnt=MATH.Pow(2,TrimmingPin_SearchBit);
            TrimPinCnt = TrimmingPin_SearchBit+1;
        }
       if (TrimSetPin_OSCSEL_SearchBit == 0) {
            TrimCnt_OSC=MATH.Pow(2,FloatS(TrimSetPin_OSCSEL.GetNumPins()));
            TrimPinCnt_OSC = TrimSetPin_OSCSEL.GetNumPins()+1;
        }
        else {
            TrimCnt_OSC=MATH.Pow(2,TrimSetPin_OSCSEL_SearchBit);
            TrimPinCnt_OSC = TrimSetPin_OSCSEL_SearchBit+1;
        }

        IntS     i,j,zz;
        IntS     samp_num       = 0;
        IntS     StartBit_Num   = -1;
        IntM     F_Trim_Value0  = Init_TrimBit_Num;
        IntM1D   F_Trim_Value1(TrimPinCnt);
        IntM     F_Trim_flg     = 0;
        FloatM1D F_get_Value(TrimPinCnt);
        FloatM   F_get_Value0;
        FloatM   F_del_Value0;
        IntM     F_Trim_Value2  = 0;
        IntM     t_val0         = 0; 
        BoolM    Disdut1        = true;
        BoolM    Disdut2        = true;
        IntM     trim_wr_data_s;
        IntM     trim_wr_data_s2;

        Sites SavedSites = ActiveSites;
        Sites ResetSites = SavedSites;
        SiteIter site_i  = SavedSites.Begin();

//      for (site_i.Begin(); !site_i.End(); site_i++) {
 
//          if (ExecuteSitesSerially) RunTime.SetActiveSites(site_i.GetValue());

        if (LevelsSetup.Valid())  LevelsSetup.Execute();

        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                local_result = CallAfterSetup.Execute().GetEnumM();
                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else  CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "FreqTrim_Search_A15B","",UTL_VOID));

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        if ((MinTrimP_Bit ==  MaxTrimP_Bit) || (MinTrimM_Bit == MaxTrimM_Bit) ){
            StringS error_message = "Triming BIT NG. (Max = Min)";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
        }
        if (TrimSetPin.Valid())
        {
            for (i=0;i< TrimSetPin.GetNumPins();i++)
            {
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    RunTime.SetActiveSites(site_i.GetValue());
                   if (Set_Trimming_Data[*site_i] != "")
                    {
                        if (Set_Trimming_Data[*site_i].Substring((TrimSetPin.GetNumPins()-i-1),1) == "1")
                        {
                            DIGITAL.SetDriveMode(TrimSetPin[i],DIGITAL_DRV_MODE_HIGH);
                            trim_wr_data_s[*site_i] += 1 << i;
                       }
                        else  DIGITAL.SetDriveMode(TrimSetPin[i],DIGITAL_DRV_MODE_LOW);
                   }
                   else  DIGITAL.SetDriveMode(TrimSetPin[i],DIGITAL_DRV_MODE_LOW);
                }
            }
            RunTime.SetActiveSites(SavedSites);
       
            if (Display_Val_Data)
            {
                cout << endl;
                cout << " ** Trim_Write DATA(Reg Trim Data) **" << endl;
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << "(";
                    cout << hex << showbase << trim_wr_data_s[*site_i];
                    cout << resetiosflags(ios::hex) << ")";
                }
                cout << endl;
            }
        }

       if (TrimSetPin_OSCSEL.Valid()) {
            for (i=0;i< TrimSetPin_OSCSEL.GetNumPins();i++)
            {
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    if (Set_Trimming_Data_OSCSEL[*site_i] != "")
                    {
                        if (Set_Trimming_Data_OSCSEL[*site_i].Substring((TrimSetPin_OSCSEL.GetNumPins()-i-1),1) =="1") {
                            trim_wr_data_s2[*site_i] += 1 << i;
                        }
                    }
                }
            }
            for (site_i.Begin(); !site_i.End(); site_i++) trim_wr_data_s2[*site_i] = trim_wr_data_s2[*site_i] ^ Rev_Bit_OSC;
            for (i=0;i< TrimSetPin_OSCSEL.GetNumPins();i++)
            {
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    RunTime.SetActiveSites(site_i.GetValue());
                    if (trim_wr_data_s2[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimSetPin_OSCSEL[i],DIGITAL_DRV_MODE_HIGH);
                    else                                   DIGITAL.SetDriveMode(TrimSetPin_OSCSEL[i],DIGITAL_DRV_MODE_LOW);
                }
            }
            RunTime.SetActiveSites(SavedSites);

            if (Display_Val_Data)
            {
                cout << endl;
                cout << " ** Trim_Write DATA(OSCSEL Trim Data) **";
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << "(";
                    cout << hex << showbase << trim_wr_data_s2[*site_i];
                    cout << resetiosflags(ios::hex) << ")";
                }
                cout << endl;
            }
        }

        for (site_i.Begin(); !site_i.End(); site_i++) {
            if (Init_TrimBit_Num >= 0) F_Trim_Value0[*site_i] = Init_TrimBit_Num;
            else                       F_Trim_Value0[*site_i] = Rev_Bit;
        }

        if (TrimmingPin_LSB_to_MSB.Valid()) {
            for (i=0;i< TrimmingPin_LSB_to_MSB.GetNumPins();i++)
            {
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    RunTime.SetActiveSites(site_i.GetValue());
                    if (F_Trim_Value0[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                    else                                 DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                }
            }
            RunTime.SetActiveSites(SavedSites);

            if (Display_Val_Data)
            {
                cout << endl;
                cout << " ** Trim_Write DATA(Trim Data) **";
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << "(";
                    cout << hex << showbase << F_Trim_Value0[*site_i];
                    cout << resetiosflags(ios::hex) << ")";
                }
                cout << endl;
            }
        }

//     *** Default Meas    ono2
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
        RunTime.Breakpoint("AfterPreset",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterPreset", "FreqTrim_Search_OSC_VREW","",UTL_VOID)+PresetPatterns);

        TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);

//     *** OSCSEL Meas 

        if (Display_Val_Data)
        {
            cout << endl;
            cout << " **** Triming Meas Val ****" << endl;
            for (site_i.Begin(); !site_i.End(); site_i++)
            {
                F_get_Value[*site_i][samp_num] = PerPinMeasurements[*site_i][0];
                cout << resetiosflags(ios::hex);
                cout << site_i << " Trimming_Data=";
                if (F_Trim_Value0[*site_i] == 0) cout << "0x";
                cout << hex << showbase << F_Trim_Value0[*site_i];
                cout << resetiosflags(ios::hex);
                cout << "(OSCSEL:" << trim_wr_data_s2[*site_i];
                cout << "/OSCTRI:" << F_Trim_Value0[*site_i];
                cout << ") /" << F_get_Value[*site_i][samp_num];
            }
            cout << endl;
        }

       // process datalog
        local_result = DLOG.Value(TestPins, PerPinMeasurements, FloatM1D(TestPins.GetNumPins(),LowLimit),FloatM1D(TestPins.GetNumPins(),HighLimit),
                                  PerPinMeasurements.GetUnits(),UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);

        SetParamPtr();
        CallbackFunction callback(Callback);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL))  || RunTime.BreakpointActive("AfterTest") ) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr, "FreqTrim_Search_A15B","",local_result));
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

        for (site_i.Begin(); !site_i.End(); site_i++) F_Trim_Value0[*site_i] = Start_TrimBit_Num;

//     *** OSCTRI Meas 

//k       zz=0;
        zz=1;
        samp_num=0;

//       int curdut3=TESTDUT.Get_Dut(CURRENT);

        while (samp_num<TrimPinCnt-1)
        {
           if (zz != 0)
           {
               for (i=0;i< TrimmingPin_LSB_to_MSB.GetNumPins();i++)
               {
                   for (site_i.Begin(); !site_i.End(); site_i++)
                   {
                       RunTime.SetActiveSites(site_i.GetValue());
                       if (F_Trim_Value0[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                       else                                 DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                   }
               }
               RunTime.SetActiveSites(curdut1);

               if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS) {
                   if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);

                   DIGITAL.ExecutePattern(PresetPatterns);
                   if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                   else                               TIME.Wait(WaitAfterVectorStart); 
               }
               TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);
            }
            else zz = 1;

            for (site_i.Begin(); !site_i.End(); site_i++)
            {
                F_get_Value[*site_i][samp_num] = PerPinMeasurements[*site_i][0];
                if (Display_Val_Data)
                {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << " Triming_Data_OSCTRI=";
                    if (F_Trim_Value0[*site_i] == 0) cout << "0x";
                    cout << hex << showbase << F_Trim_Value0[*site_i];
                    cout << resetiosflags(ios::hex);
                    cout << "(OSCSEL:" << trim_wr_data_s2[*site_i];
                    cout << "/OSCTRI:" << F_Trim_Value0[*site_i];
                    cout << ") /" << F_get_Value[*site_i][samp_num];
                }

                F_Trim_Value1[*site_i][samp_num] = F_Trim_Value0[*site_i]; 
                FloatS xx=MATH.Pow(2,samp_num);

                if (F_get_Value[*site_i][samp_num] >= Target_Freq)
                {
                    if (samp_num==0)
                    {
                        t_val0[*site_i]=samp_num;
                        F_del_Value0[*site_i] = F_get_Value[*site_i][samp_num] - Target_Freq;
                        if (MinTrimM_Bit > MaxTrimM_Bit )
                        {
                            F_Trim_flg[*site_i]    = 1;
                            F_Trim_Value0[*site_i] = MinTrimM_Bit+1;
                        }
                        else
                        {
                            F_Trim_flg[*site_i] = -1;
                            F_Trim_Value0[*site_i] = MinTrimM_Bit-1;
                        }
                    }
                    else
                    {
                        if ( (F_get_Value[*site_i][samp_num] - Target_Freq) < F_del_Value0[*site_i])
                        {
                            t_val0[*site_i]       = samp_num;
                            F_del_Value0[*site_i] = F_get_Value[*site_i][samp_num] - Target_Freq;
                        }
                        if ( (F_get_Value[*site_i][samp_num] - Target_Freq) == F_del_Value0[*site_i])
                        {
                           if (F_get_Value[*site_i][samp_num] < F_get_Value[*site_i][t_val0[*site_i]])
                           {
                              t_val0[*site_i]       = samp_num;
                              F_del_Value0[*site_i] = F_get_Value[*site_i][samp_num] - Target_Freq;
                           }
                        }
                    }
                    F_Trim_Value0[*site_i] -= ((int(TrimCnt)/4)/int(xx))*F_Trim_flg[*site_i];
                }
                else
                {
                    if (samp_num==0)
                    {
                        t_val0[*site_i]=samp_num;
                        F_del_Value0[*site_i] = Target_Freq - F_get_Value[*site_i][samp_num];
                        if (MinTrimP_Bit > MaxTrimP_Bit )
                        {
                            F_Trim_flg[*site_i]    = -1;
                            F_Trim_Value0[*site_i] = MinTrimP_Bit+1;
                        }
                        else 
                        {
                            F_Trim_flg[*site_i]    = 1;
                            F_Trim_Value0[*site_i] = Start_TrimBit_Num;
                        }
                    }
                    else {
                        if ( (Target_Freq - F_get_Value[*site_i][samp_num]) < F_del_Value0[*site_i])
                        {
                            t_val0[*site_i] =samp_num;
                            F_del_Value0[*site_i] = Target_Freq - F_get_Value[*site_i][samp_num];
                        }
                        if ( (Target_Freq - F_get_Value[*site_i][samp_num]) == F_del_Value0[*site_i])
                        {
                            if (F_get_Value[*site_i][samp_num] < F_get_Value[*site_i][t_val0[*site_i]])
                            {
                                t_val0[*site_i] =samp_num;
                                F_del_Value0[*site_i] = Target_Freq - F_get_Value[*site_i][samp_num];
                            }
                        }
                    }
                    F_Trim_Value0[*site_i] += ((int(TrimCnt)/4)/int(xx))*F_Trim_flg[*site_i];
                }
            } // for (site_i) end
            samp_num++;
        } // while end

        for (site_i.Begin(); !site_i.End(); site_i++)
        {
            if (((MaxTrimM_Bit-MinTrimM_Bit)*F_Trim_flg[*site_i]) & 0x1 )
            {
                if      ((MinTrimM_Bit > MaxTrimM_Bit) && (F_Trim_Value1[*site_i][samp_num-1] == MaxTrimM_Bit+1) ) F_Trim_Value0[*site_i] = MaxTrimM_Bit;
                else if ((MinTrimM_Bit < MaxTrimM_Bit) && (F_Trim_Value1[*site_i][samp_num-1] == MaxTrimM_Bit-1) ) F_Trim_Value0[*site_i] = MaxTrimM_Bit;
                else                                                                                               continue;
            }
            else if (((MaxTrimP_Bit-MinTrimP_Bit)*F_Trim_flg[*site_i]) & 0x1 )
            {
                if      ((MinTrimP_Bit > MaxTrimP_Bit) && (F_Trim_Value1[*site_i][samp_num-1] == MaxTrimP_Bit+1) ) F_Trim_Value0[*site_i] = MaxTrimP_Bit;
                else if ((MinTrimP_Bit < MaxTrimP_Bit) && (F_Trim_Value1[*site_i][samp_num-1] == MaxTrimP_Bit-1) ) F_Trim_Value0[*site_i] = MaxTrimP_Bit;
                else                                                                                               continue;
            }
            else continue;
            Disdut2[*site_i] = false;
        }

        FailSiteCount  = SavedSites.DisableFailingSites(Disdut2);
        RunTime.SetActiveSites(SavedSites);

        Sites curdut2 = SavedSites;
        site_i        = curdut2.Begin();

        if (curdut2.GetNumSites()>0)
        {
            for (i=0;i< TrimmingPin_LSB_to_MSB.GetNumPins();i++)
            {
                for (site_i.Begin(); !site_i.End(); site_i++)
                {
                    RunTime.SetActiveSites(site_i.GetValue());
                    if (F_Trim_Value0[*site_i] & (1<<i)) DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_HIGH);
                    else                                 DIGITAL.SetDriveMode(TrimmingPin_LSB_to_MSB[i],DIGITAL_DRV_MODE_LOW);
                }
            }
            RunTime.SetActiveSites(curdut2);

            if (PresetPatterns.Length() && MethodOfTest == ASYNCHRONOUS) {
                if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(PresetTestPins);

                DIGITAL.ExecutePattern(PresetPatterns);
                if (!WaitAfterVectorStart.Valid()) TIME.Wait(0msec);
                else                               TIME.Wait(WaitAfterVectorStart); 
            }
            TMU.MeasureFrequencyByCount(TestPins, SampleSize, MaxExpectedFrequency, PerPinMeasurements,SimulatedPerPinMeasurements);

            for (site_i.Begin(); !site_i.End(); site_i++)
            {
                F_get_Value[*site_i][samp_num] = PerPinMeasurements[*site_i][0];

                if (Display_Val_Data)
                {
                    cout << endl;
                    cout << resetiosflags(ios::hex);
                    cout << site_i << " Triming_Data_OSCTRI=";
                    if (F_Trim_Value0[*site_i] == 0) cout << "0x";
                    cout << hex << showbase << F_Trim_Value0[*site_i];
                    cout << resetiosflags(ios::hex);
                    cout << "(OSCSEL:" << trim_wr_data_s2[*site_i];
                    cout << "/OSCTRI:" << F_Trim_Value0[*site_i];
                    cout << ") /" << F_get_Value[*site_i][samp_num];
                }

                F_Trim_Value1[*site_i][samp_num] = F_Trim_Value0[*site_i]; 
                if (F_get_Value[*site_i][samp_num] >= Target_Freq)
                {
                    if ( (F_get_Value[*site_i][samp_num] - Target_Freq) < F_del_Value0[*site_i])
                    {
                        t_val0[*site_i]       = samp_num;
                        F_del_Value0[*site_i] = F_get_Value[*site_i][samp_num] - Target_Freq;
                    }
                    if ( (F_get_Value[*site_i][samp_num] - Target_Freq) == F_del_Value0[*site_i])
                    {
                        if (F_get_Value[*site_i][samp_num] < F_get_Value[*site_i][t_val0[*site_i]])
                        {
                            t_val0[*site_i]       = samp_num;
                            F_del_Value0[*site_i] = F_get_Value[*site_i][samp_num] - Target_Freq;
                       }
                    }
                }
                else
                {
                    if ( (Target_Freq - F_get_Value[*site_i][samp_num]) < F_del_Value0[*site_i])
                    {
                        t_val0[*site_i]       = samp_num;
                        F_del_Value0[*site_i] = Target_Freq - F_get_Value[*site_i][samp_num];
                    }
                    if ( (Target_Freq - F_get_Value[*site_i][samp_num]) == F_del_Value0[*site_i])
                    {
                        if (F_get_Value[*site_i][samp_num] < F_get_Value[*site_i][t_val0[*site_i]])
                        {
                            t_val0[*site_i]       = samp_num;
                            F_del_Value0[*site_i] = Target_Freq - F_get_Value[*site_i][samp_num];
                        }
                    }
                }
            }
        }

        RunTime.SetActiveSites(curdut1);
        Sites curdut3 = curdut1;
        site_i        = curdut3.Begin();
        StringM Trimming_Data_o = "";

        for (site_i.Begin(); !site_i.End(); site_i++)
        {
            F_Trim_Value2[*site_i] = F_Trim_Value1[*site_i][t_val0[*site_i]];
            int F_Trim_Value3      = F_Trim_Value1[*site_i][t_val0[*site_i]] ^ Rev_Bit;

            Trimming_Data[*site_i]   = "";

            for (i=0;i< TrimmingPin_LSB_to_MSB.GetNumPins();i++) {
                if (F_Trim_Value3 & 1 <<i )          Trimming_Data[*site_i]  = "1" + Trimming_Data[*site_i];
                else                                 Trimming_Data[*site_i]   = "0" + Trimming_Data[*site_i];
                if (F_Trim_Value2[*site_i] & 1 <<i ) Trimming_Data_o[*site_i] = "1" + Trimming_Data_o[*site_i];
                else                                 Trimming_Data_o[*site_i] = "0" + Trimming_Data_o[*site_i];
            }
        }

        if ((Log_Disp_SW) || (Display_Val_Data)) {
            int x_cnt = 0;
            cout << endl;
            for (site_i.Begin(); !site_i.End(); site_i++)
            {
                if (x_cnt == 0)
                {
                    cout << endl;
                    cout << "          \t" << "OSCSEL[2:0]  OSCTRI[";
                    cout << resetiosflags(ios::hex) << TrimPinCnt << ":0]";
                }
                cout << endl;
                cout << "[Default_osc]:\t" << "-(---)        "  << F_Trim_Value2[*site_i] << "(" << Trimming_Data_o[*site_i];
                cout << ")        " << F_get_Value[*site_i][t_val0[*site_i]] << " " << site_i;
                cout << endl;
                cout << "[EXOR_osc]   :\t" << " (---)        " << " (" << Trimming_Data[*site_i] << ")";
                x_cnt++;
            }
            cout << endl;
        }

        local_result = DLOG.Value(F_Trim_Value2, Trim_LowLimit, Trim_HighLimit,UTL_VOID, UTL_VOID, 
                                   FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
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

        TMU.Initialize(TestPins);

        if (PresetPatterns.Length())
            if (PresetTestPins.GetNumPins() > 0) RunTime.GetActivePatternSetup().SetActivePins(UTL_VOID);

        if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID) test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    BoolM FreqTrim_Search_A15B::ParamCheck()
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
                DIGITAL.ExecutePattern(PresetPatterns);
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

//      if (CharacterizationEnable) {
//          if (CharacterizationObject != UTL_VOID && !CharacterizationObject.Valid()) {
//              error_message = "When CharacterizationEnable is true, a valid CharacterizationObject is required.";
//              ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//              param_check_status = false;
//          }
//      }

        if (FailBin != UTL_VOID && !FailBin.Valid()) {
            error_message = "FailBin is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        return param_check_status;
    }

    FreqTrim_Search_A15B *FreqTrim_Search_A15B::ParamPtr;

    TMResultM FreqTrim_Search_A15B::Callback()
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
            local_result = DLOG.Value(ParamPtr->TestPins, per_pin_measurements, FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->LowLimit), 
                       FloatM1D(ParamPtr->TestPins.GetNumPins(),ParamPtr->HighLimit), UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                       ParamPtr->MinorID, ER_PASS, !ParamPtr->run_time_characterization);

       return local_result;
    }

    // To translate the block ascii string
    StringS FreqTrim_Search_A15B::TranslateMethodArguments(const StringS &blockString) const
    {
        return (UTL_VOID);
   }

    FreqTrim_Search_A15B::FreqTrim_Search_A15B()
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

//      AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
//      SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
//      text_field = "Executes sites serially when set to TRUE";
//      SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
//      text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
//      text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
//      text_field += "for this parameter is FALSE.";
//      SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
//      SetParameterAttribute("ExecuteSitesSerially","parameter-group","Execution" );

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

        AddInputParameter(MinTrimP_Bit, "MinTrimP_Bit");
        SetParameterAttribute("MinTrimP_Bit","parameter-group","Setup Trim" );

        AddInputParameter(MaxTrimP_Bit, "MaxTrimP_Bit");
        SetParameterAttribute("MaxTrimP_Bit","parameter-group","Setup Trim" );

        AddInputParameter(MinTrimM_Bit, "MinTrimM_Bit");
        SetParameterAttribute("MinTrimM_Bit","parameter-group","Setup Trim" );

        AddInputParameter(MaxTrimM_Bit, "MaxTrimM_Bit");
        SetParameterAttribute("MaxTrimM_Bit","parameter-group","Setup Trim" );

        AddInputParameter(TrimmingPin_SearchBit, "TrimmingPin_SearchBit");
        SetParameterAttribute("TrimmingPin_SearchBit","parameter-group","Setup Trim" );

        AddInputParameter(Set_Trimming_Data_OSCSEL, "Set_Trimming_Data_OSCSEL");
        SetParameterAttribute("Set_Trimming_Data_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimSetPin_OSCSEL, "TrimSetPin_OSCSEL");
        SetParameterAttribute("TrimSetPin_OSCSEL","parameter-group","Setup Trim" );

        AddInputParameter(TrimSetPin_OSCSEL_SearchBit, "TrimSetPin_OSCSEL_SearchBit");
        SetParameterAttribute("TrimSetPin_OSCSEL_SearchBit","parameter-group","Setup Trim" );

        AddInputParameter(Set_Trimming_Data, "Set_Trimming_Data");
        SetParameterAttribute("Set_Trimming_Data","parameter-group","Setup Trim" );

        AddInputParameter(TrimSetPin, "TrimSetPin");
        SetParameterAttribute("TrimSetPin","parameter-group","Setup Trim" );

        AddInputParameter(Start_TrimBit_Num, "Start_TrimBit_Num");
        SetParameterAttribute("Start_TrimBit_Num","parameter-group","Setup Trim" );

        AddInputParameter(Init_TrimBit_Num, "Init_TrimBit_Num");
        SetParameterAttribute("Init_TrimBit_Num","parameter-group","Setup Trim" );

        AddInputParameter(Trim_LowLimit, "Trim_LowLimit");
        SetParameterAttribute("Trim_LowLimit","parameter-group","Setup Trim" );

        AddInputParameter(Trim_HighLimit, "Trim_HighLimit");
        SetParameterAttribute("Trim_HighLimit","parameter-group","Setup Trim" );


//        AddInputParameter(TrimCode_Num, "TrimCode_Num");
//        SetParameterAttribute("TrimCode_Num","parameter-group","Setup Trim" );

//        AddInputParameter(StartCode_Num, "StartCode_Num");
//        SetParameterAttribute("StartCode_Num","parameter-group","Setup Trim" );

//        AddInputParameter(Target_Voltage, "Target_Voltage");
//        SetParameterAttribute("Target_Voltage","parameter-group","Setup Trim" );

//        AddInputParameter(Delta_V, "Delta_V");
//        SetParameterAttribute("Delta_V","parameter-group","Setup Trim" );

        AddInputParameter(Target_Freq, "Target_Freq");
        SetParameterAttribute("Target_Freq","parameter-group","Setup Trim" );

        AddInputParameter(Rev_Bit, "Rev_Bit");
        SetParameterAttribute("Rev_Bit","parameter-group","Setup Trim" );

        AddInputParameter(Rev_Bit_OSC, "Rev_Bit_OSC");
        SetParameterAttribute("Rev_Bit_OSC","parameter-group","Setup Trim" );

        AddInputParameter(PresetPatterns, "PresetPatterns");
//      SetParameterAttribute("PresetPatterns", "display-if", "..ShowPresetArgs");
        SetParameterAttribute("PresetPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "PresetPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed during device preset or during synchronous testing. The Pattern ";
        text_field += "must exist in the PatternSetup or PatternSequence object specified ";
        text_field += "in the test object Entry Objects field.";
        SetParameterAttribute("PresetPatterns", "description", text_field);
        SetParameterAttribute("PresetPatterns","parameter-group","Preset Patterns" );

        AddInputParameter(PresetTestPins, "PresetTestPins");
//      SetParameterAttribute("PresetTestPins", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
        text_field = "Pin expression listing pins to be tested during preset pattern execution";
        SetParameterAttribute("PresetTestPins", "tooltip", text_field);
        text_field = "PresetTestPins - A required pin expression that contains the list of pins ";
        text_field += "to be tested during preset pattern execution. ";
        text_field += "This parameter is required if PresetPatterns is specified.";
        text_field += "The only allowed pin type is DIGITAL_PINS.";
        SetParameterAttribute("PresetTestPins", "description", text_field);
        SetParameterAttribute("PresetTestPins","parameter-group","Preset Patterns" );

//        AddInputParameter(OverridePatternFails, "OverridePatternFails", "FALSE");
//        SetParameterAttribute("OverridePatternFails", "display-if", "..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
//        SetParameterAttribute("OverridePatternFails", "tooltip", "Ignores patterns failures when set to TRUE");
//        text_field = "OverridePatternFails - Boolean expression that causes the pattern to be executed ";
//        text_field += "ignoring failures if set to TRUE. The default value for this parameter is FALSE.";
//        SetParameterAttribute("OverridePatternFails", "description", text_field);
//        SetParameterAttribute("OverridePatternFails","parameter-group","Preset Patterns" );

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

//        AddInputParameter(PresetPinsHigh, "PresetPinsHigh");
//        SetParameterAttribute("PresetPinsHigh", "display-if", "..ShowPresetArgs");
//        text_field = "Pins to force high during device preset";
//        SetParameterAttribute("PresetPinsHigh", "tooltip", text_field);
//        text_field = "PresetPinsHigh - An optional list of pins to force high during device preset. ";
//        text_field += "This preset occurs after preset pattern execution but before PresetPinsLow. ";
//        text_field += "The only allowed pin type is DIGITAL_PINS.";
//        SetParameterAttribute("PresetPinsHigh", "description", text_field);
//        SetParameterAttribute("PresetPinsHigh","parameter-group","Preset Pins" );

//        AddInputParameter(PresetPinsLow, "PresetPinsLow");
//        SetParameterAttribute("PresetPinsLow", "display-if", "..ShowPresetArgs");
//        text_field = "Pins to force low during device preset";
//        SetParameterAttribute("PresetPinsLow", "tooltip", text_field);
//        text_field = "PresetPinsLow - An optional list of pins to force low during device preset. ";
//        text_field += "This preset occurs after preset pattern execution and PresetPinsHigh.";
//        text_field += "The only allowed pin type is DIGITAL_PINS.";
//        SetParameterAttribute("PresetPinsLow", "description", text_field);
//        SetParameterAttribute("PresetPinsLow","parameter-group","Preset Pins" );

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

        AddInputParameter(LowLimit, "LowLimit");
        text_field = "Low test limit (Units must match MeasureRange)";
        SetParameterAttribute("LowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the low limit for the locally defined test setup. If specified, ";
        text_field += "the units for LowLimit must be the same as those of MeasureRange.";
        SetParameterAttribute("LowLimit", "description", text_field);
        SetParameterAttribute("LowLimit","parameter-group","Limits" );

        AddInputParameter(HighLimit, "HighLimit");
        text_field = "High test limit (Units must match MeasureRange)";
        SetParameterAttribute("HighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional floating point expression of type Volts or Amps that ";
        text_field += "specifies the high limit for the locally defined test setup. If specified, ";
        text_field += "the units for HighLimit must be the same as those of MeasureRange.";
        SetParameterAttribute("HighLimit", "description", text_field);
        SetParameterAttribute("HighLimit","parameter-group","Limits" );

        AddInputParameter(TestPins, "TestPins");
        SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin types are ";
        text_field += "DIGITAL_PINS, DSP_PINS, SERDES_PINS and VI_PINS. ";
        text_field += "All pins must be of the same type.";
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

} // namespace LTXC
