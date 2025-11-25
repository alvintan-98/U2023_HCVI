// *************************************************************************************
//  Module      : EFUSE_T.cpp
//  Description : Functional test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "EFUSE_T_TSB.h"

namespace TSB 
{
    TMFAMILY_CLASS(TSB::EFUSE_T)

    TM_RETURN EFUSE_T::Execute()
    {
        return (EFUSE_T::Execute(0));
    }

    TM_RETURN EFUSE_T::Execute(IntS phase)
    {
//  cout << "check1 " << endl;
       StringS      error_message;
        TMResultM    local_result = TM_NOTEST;
        TMResultM    test_result  = TM_NOTEST;
        //StringML     efuse_wr_data(efsue_Bit_Num*3);
        //StringML     efuse_wr_data_Def(efsue_Bit_Num*3);
        StringML     efuse_wr_data(3072);
        StringML     efuse_wr_data_Def(3072);
        StringM      efuse_wr_data_t;
        StringM      efuse_wr_data_t2;
        StringSL     efuse_wr_label(1);
        StringS      cap_name = "CAP";
        IntS         Cap_Size = efsue_Bit_Num/Capture_Bit_Num; 
        IntS         i  = 0;
        IntS         j  = 0;
        IntS         jj = 0;
        IntS         printDate;
        UnsignedM1D  cap_wave;
        UnsignedM1D  sim_wave(Cap_Size);
        PatternSetup pattern_setup;
        UnsignedM1D  efuse_wr_data_Ref(Cap_Size);
        IntM         result    = -3;
        BoolM        Disdut1   = true;
        PatternBurst patBurst(VectorFileProgramming);
        int          patIndex = 0;
        Pattern      testPat = patBurst.GetPattern(patIndex).GetName();

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }


                Sites SavedSites = ActiveSites;
                Sites curdut1    = SavedSites;
                SiteIter site_no = SavedSites.Begin();

                for (site_no.Begin(); !site_no.End(); ++site_no) {

                    efuse_wr_data_t[*site_no] ="";

                    if ( WriteStartOffset.Valid())  {
                        if ( WriteStartOffset > 0 )  {
                            for(int ii=0; ii< WriteStartOffset; ii++ ) efuse_wr_data_t[*site_no] += "0";
                        }
                    }

                    if ( rd_data_f0.Valid())  {
                        if ( rd_data_f0[*site_no].Length() > 0 )  {
                            FuseData_chk(0,rd_data_f0[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f0[*site_no],(Reverse_rd_data >> 0) & 0x01);
// cout << "site_" << *site_no << " "<< efuse_wr_data_t[*site_no] << endl;
                        }
                    }
                    if ( rd_data_f1.Valid())  {
                        if ( rd_data_f1[*site_no].Length() > 0 )  {
                            FuseData_chk(1,rd_data_f1[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f1[*site_no],(Reverse_rd_data >> 1) & 0x01);
                        }
                    }
                    if ( rd_data_f2.Valid())  {
                        if ( rd_data_f2[*site_no].Length() > 0 )  {
                            FuseData_chk(2,rd_data_f2[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f2[*site_no],(Reverse_rd_data >> 2) & 0x01);
                        }
                    }
                    if ( rd_data_f3.Valid())  {
                        if ( rd_data_f3[*site_no].Length() > 0 )  {
                            FuseData_chk(3,rd_data_f3[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f3[*site_no],(Reverse_rd_data >> 3) & 0x01);
                        }
                    }
                    if ( rd_data_f4.Valid())  {
                        if ( rd_data_f4[*site_no].Length() > 0 )  {
                            FuseData_chk(4,rd_data_f4[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f4[*site_no],(Reverse_rd_data >> 4) & 0x01);
                        }
                    }
                    if ( rd_data_f5.Valid())  {
                        if ( rd_data_f5[*site_no].Length() > 0 )  {
                            FuseData_chk(5,rd_data_f5[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f5[*site_no],(Reverse_rd_data >> 5) & 0x01);
                        }
                    }
                    if ( rd_data_f6.Valid())  {
                        if ( rd_data_f6[*site_no].Length() > 0 )  {
                            FuseData_chk(6,rd_data_f6[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f6[*site_no],(Reverse_rd_data >> 6) & 0x01);
                        }
                    }
                    if ( rd_data_f7.Valid())  {
                        if ( rd_data_f7[*site_no].Length() > 0 )  {
                            FuseData_chk(7,rd_data_f7[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f7[*site_no],(Reverse_rd_data >> 7) & 0x01);
                        }
                    }
                    if ( rd_data_f8.Valid())  {
                        if ( rd_data_f8[*site_no].Length() > 0 )  {
                            FuseData_chk(8,rd_data_f8[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f8[*site_no],(Reverse_rd_data >> 8) & 0x01);
                        }
                    }
                    if ( rd_data_f9.Valid())  {
                        if ( rd_data_f9[*site_no].Length() > 0 )  {
                            FuseData_chk(9,rd_data_f9[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f9[*site_no],(Reverse_rd_data >> 9) & 0x01);
                        }
                    }
                    if ( rd_data_f10.Valid())  {
                        if ( rd_data_f10[*site_no].Length() > 0 ) {
                            FuseData_chk(10,rd_data_f10[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f10[*site_no],(Reverse_rd_data >> 10) & 0x01);
                        }
                    }
                    if ( rd_data_f11.Valid())  {
                        if ( rd_data_f11[*site_no].Length() > 0 ) {
                            FuseData_chk(11,rd_data_f11[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f11[*site_no],(Reverse_rd_data >> 11) & 0x01);
                        }
                    }
                    if ( rd_data_f12.Valid())  {
                        if ( rd_data_f12[*site_no].Length() > 0 ) {
                            FuseData_chk(12,rd_data_f12[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f12[*site_no],(Reverse_rd_data >> 12) & 0x01);
                        }
                    }
                    if ( rd_data_f13.Valid())  {
                        if ( rd_data_f13[*site_no].Length() > 0 ) {
                            FuseData_chk(13,rd_data_f13[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f13[*site_no],(Reverse_rd_data >> 13) & 0x01);
                        }
                    }
                    if ( rd_data_f14.Valid())  {
                        if ( rd_data_f14[*site_no].Length() > 0 ) {
                            FuseData_chk(14,rd_data_f14[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f14[*site_no],(Reverse_rd_data >> 14) & 0x01);
                        }
                    }
                    if ( rd_data_f15.Valid())  {
                        if ( rd_data_f15[*site_no].Length() > 0 ) {
                            FuseData_chk(15,rd_data_f15[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f15[*site_no],(Reverse_rd_data >> 15) & 0x01);
                        }
                    }
                    if ( rd_data_f16.Valid())  {
                        if ( rd_data_f16[*site_no].Length() > 0 ) {
                            FuseData_chk(16,rd_data_f16[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f16[*site_no],(Reverse_rd_data >> 16) & 0x01);
                        }
                    }
                    if ( rd_data_f17.Valid())  {
                        if ( rd_data_f17[*site_no].Length() > 0 ) {
                            FuseData_chk(17,rd_data_f17[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f17[*site_no],(Reverse_rd_data >> 17) & 0x01);
                        }
                    }
                    if ( rd_data_f18.Valid())  {
                        if ( rd_data_f18[*site_no].Length() > 0 ) {
                            FuseData_chk(18,rd_data_f18[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f18[*site_no],(Reverse_rd_data >> 18) & 0x01);
                        }
                    }
                    if ( rd_data_f19.Valid())  {
                        if ( rd_data_f19[*site_no].Length() > 0 ) {
                            FuseData_chk(19,rd_data_f19[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f19[*site_no],(Reverse_rd_data >> 19) & 0x01);
                        }
                    }
                    if ( rd_data_f20.Valid())  {
                        if ( rd_data_f20[*site_no].Length() > 0 ) {
                            FuseData_chk(20,rd_data_f20[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f20[*site_no],(Reverse_rd_data >> 20) & 0x01);
                        }
                    }
                    if ( rd_data_f21.Valid())  {
                        if ( rd_data_f21[*site_no].Length() > 0 ) {
                            FuseData_chk(21,rd_data_f21[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f21[*site_no],(Reverse_rd_data >> 21) & 0x01);
                        }
                    }
                    if ( rd_data_f22.Valid())  {
                        if ( rd_data_f22[*site_no].Length() > 0 ) {
                            FuseData_chk(22,rd_data_f22[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f22[*site_no],(Reverse_rd_data >> 22) & 0x01);
                        }
                    }
                    if ( rd_data_f23.Valid())  {
                        if ( rd_data_f23[*site_no].Length() > 0 ) {
                            FuseData_chk(23,rd_data_f23[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f23[*site_no],(Reverse_rd_data >> 23) & 0x01);
                        }
                    }
                    if ( rd_data_f24.Valid())  {
                        if ( rd_data_f24[*site_no].Length() > 0 ) {
                            FuseData_chk(24,rd_data_f24[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f24[*site_no],(Reverse_rd_data >> 24) & 0x01);
                        }
                    }
                    if ( rd_data_f25.Valid())  {
                        if ( rd_data_f25[*site_no].Length() > 0 ) {
                            FuseData_chk(25,rd_data_f25[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f25[*site_no],(Reverse_rd_data >> 25) & 0x01);
                        }
                    }
                    if ( rd_data_f26.Valid())  {
                        if ( rd_data_f26[*site_no].Length() > 0 ) {
                            FuseData_chk(26,rd_data_f26[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f26[*site_no],(Reverse_rd_data >> 26) & 0x01);
                        }
                    }
                    if ( rd_data_f27.Valid())  {
                        if ( rd_data_f27[*site_no].Length() > 0 ) {
                            FuseData_chk(27,rd_data_f27[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f27[*site_no],(Reverse_rd_data >> 27) & 0x01);
                        }
                    }
                    if ( rd_data_f28.Valid())  {
                        if ( rd_data_f28[*site_no].Length() > 0 ) {
                            FuseData_chk(28,rd_data_f28[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f28[*site_no],(Reverse_rd_data >> 28) & 0x01);
                        }
                    }
                    if ( rd_data_f29.Valid())  {
                        if ( rd_data_f29[*site_no].Length() > 0 ) {
                            FuseData_chk(29,rd_data_f29[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f29[*site_no],(Reverse_rd_data >> 29) & 0x01);
                        }
                    }
                    if ( rd_data_f30.Valid())  {
                        if ( rd_data_f30[*site_no].Length() > 0 ) {
                            FuseData_chk(30,rd_data_f30[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f30[*site_no],(Reverse_rd_data >> 30) & 0x01);
                        }
                    }
                    if ( rd_data_f31.Valid())  {
                        if ( rd_data_f31[*site_no].Length() > 0 ) {
                            FuseData_chk(31,rd_data_f31[*site_no].Length());
                            efuse_wr_data_t[*site_no] += FuseDataString2Array(rd_data_f31[*site_no],(Reverse_rd_data >> 31) & 0x01);
                        }
                    }

                    j = 0;
//                  efuse_wr_data(efuse_wr_data_t[*site_no].Length()*3) = "";
                    for (i = 0; i < Cap_Size; i++)
                    {
                        if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "1" ))
                        {
                            efuse_wr_data[*site_no][j]  = "0";
                            efuse_wr_data[*site_no][j+1]= "1";
                            efuse_wr_data[*site_no][j+2]= "0";
                        } else {
                            efuse_wr_data[*site_no][j]  = "0";
                            efuse_wr_data[*site_no][j+1]= "0";
                            efuse_wr_data[*site_no][j+2]= "0";
                        } 
                        efuse_wr_data_Def[*site_no][j]  = "0";
                        efuse_wr_data_Def[*site_no][j+1]= "0";
                        efuse_wr_data_Def[*site_no][j+2]= "0";
                        j = j + 3;
                    } 
    cout << "p_" << WritePin << " " << site_no << " =";
    for (j=1020; j< 1090; j++) cout << efuse_wr_data[*site_no][j] ;
    cout << endl;
//  cout << "p_" << WritePin << " " << efuse_wr_data[*site_no].GetSize() << " " << efuse_wr_data[*site_no] << endl;
//  cout << "p_" << WritePin << " " << efuse_wr_data_Def[*site_no].GetSize() << " " << efuse_wr_data_Def[*site_no] << endl;

                    j = 0;
                    jj= 0;
                    if (Capture_Bit_Num > 1) 
                    {
                        for (i = 0; i < Cap_Size; i++) {
                            if ( j == 0 ) efuse_wr_data_Ref[*site_no][jj] = 0;
                            if (efuse_wr_data_t[*site_no].Length() > i)
                            {
                                if (efuse_wr_data_t[*site_no].Substring(i,1) == "1" ) efuse_wr_data_Ref[*site_no][jj]  += 1 << (Capture_Bit_Num-j-1);
                            }
                            j++;
                            if ( j >= Capture_Bit_Num )
                            {
                                j = 0;
                                jj++;
                            }
                        }
                    }
                    else
                    {
                        for (i = 0; i < Cap_Size; i++) {
                            if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "1" ))
                                         efuse_wr_data_Ref[*site_no][jj]  = 1;
                                else     efuse_wr_data_Ref[*site_no][jj]  = 0;
                            jj++;
                        }
                    } 
                } // for(site_no) end

                BoolS executeblow;
                if(ExecBlowCondition==BLOW_ALL_CONDITION_T) 
                {
                    executeblow = true;
                }
                else if(ExecBlowCondition==BLOW_PROBER_START_ONLY_T)
                {
//                  if(SRQ_STARTER.Get_StartStatus()) executeblow = true;
//                  else executeblow=false;
                    if(TestProg.GetLotInfo("TestMode")) executeblow = true;
                    else executeblow = false;
                }
                else if(ExecBlowCondition == NOT_BLOW_T)
                {
                    executeblow = false;
                }
                else
                {
                    executeblow = true;
                }

                if (Read_Only_SW)
                {
                    local_result = SetupPhase();
                    test_result = DLOG.AccumulateResults(test_result, local_result);

                    pattern_setup = RunTime.GetActivePatternSetup();
                    if (pattern_setup.Valid()) pattern_setup.SetActivePins(ReadPin);

                    DIGITAL.DefineParallelCapture(ReadPin, cap_name, Cap_Size);
                    DIGITAL.StartCapture(cap_name);
                    DIGITAL.StartPattern(VectorFileRead, DigitalBurstModes(DIGITAL_EXEC_TO_END));
                    DIGITAL.WaitForCapture(cap_name);
  
                    sim_wave = 1;
                    DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
                    if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("Read_only_AfterTest") )  {
                        StringS eventStr = RunTime.BreakpointActive("Read_only_AfterTest")?"AfterTest":"OnFail";
                        RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"EFUSE_T","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileRead);
                    }
                    if (Log_Disp_SW) {
                        for (site_no.Begin(); !site_no.End(); site_no++)
                        {
                            cout << endl;
                            cout << site_no << endl;
                            cout << "RD_DATA : ";
                            jj = 0;
                            printDate = 0;
                            if (Capture_Bit_Num == 1) 
                            {
                                for (i = 0; i < Cap_Size; i++)
                                {
// cout << "cap_bit" << i <<" : " << cap_wave[*site_no][i] << endl;
                                   if (cap_wave[*site_no][i] == 1) printDate |= 1 << (4-jj-1);
                                    jj++;
                                    if ( jj >= 4 )
                                    {
                                        cout << hex << printDate;
                                        jj = 0;
                                        printDate = 0;
                                    }
                                }
                                if (jj > 0 ) cout << hex << printDate;
                            }
                            else
                            {
                                for (i = 0; i < Cap_Size; i++)
                                {
                                    for (jj=(Capture_Bit_Num/4-1); jj>=0; jj--) {
                                        printDate = (cap_wave[*site_no][i] >> 4*jj) & 0xf;
                                        cout << hex << noshowbase << printDate;
                 
                 } 
                                }
                            } 
                        } // for(site_no) end
                    } // if (Log_Disp_SW)
                } //Read_Only_SW if end
                else
                {

                //Sites WritePatternSites = ActiveSites;
                //cout << "ActiveSites:" << WritePatternSites << endl;

                for (site_no.Begin(); !site_no.End(); site_no++) {
                        RunTime.SetActiveSites(site_no.GetValue());
                     efuse_wr_label[0] = testPat.GetName() + "." + WRStartLabel;

                //    UnsignedM Count = DIGITAL.ModifyVectors(WritePin, patBurst.GetName(), efuse_wr_label[0], efuse_wr_data); 
                    UnsignedM Count = DIGITAL.ModifyVectors(WritePin, patBurst.GetName(), efuse_wr_label[0], efuse_wr_data[*site_no]); 
                }
                    RunTime.SetActiveSites(SavedSites);

                //cout << "Successed ModifyVectorSites:" << Count << endl;

                    TMResultM test_result  = TM_NOTEST;

                    if (LevelsSetup.Valid())    LevelsSetup.Execute();

                   // execute optional CallAfterSetup function call
                    if (CallAfterSetup.Valid())
                    {
                        if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT"))
                        {
                            test_result = CallAfterSetup.Execute().GetEnumM();
                        }
                        else CallAfterSetup.Execute();
                    }
//                    RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","EFUSE_T","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileProgramming);

                    TMResultM pattern_result = TM_PASS;

                    if( executeblow )
                    {
                        for ( int retry = 0; retry< MaxRetryCount; retry++ )
                        {
                            if ( retry == 0 )
                            {	// first programming
                                DIGITAL.ExecutePattern(VectorFileProgramming);
                    RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","EFUSE_T","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileProgramming);

//                              if (LevelsSetup_rise.Valid())    LevelsSetup_rise.Execute();
//                              TIME.Wait(1mS); 

//                              DIGITAL.ExecutePattern(VectorFileProgramming_W);

//                              if (LevelsSetup_down.Valid())    LevelsSetup_down.Execute();

                                local_result = SetupPhase();
                                test_result = DLOG.AccumulateResults(test_result, local_result);

                                PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
                                if (pattern_setup.Valid()) pattern_setup.SetActivePins(ReadPin);

                                DIGITAL.DefineParallelCapture(ReadPin, cap_name, Cap_Size);
                                DIGITAL.StartCapture(cap_name);
                                DIGITAL.StartPattern(VectorFileRead, DigitalBurstModes(DIGITAL_EXEC_TO_END));
                                DIGITAL.WaitForCapture(cap_name);
  
                                sim_wave = 1;
                                DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
                                if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )
                                {
                                    StringS eventStr = RunTime.BreakpointActive("Read_ AfterTest0")?"AfterTest":"OnFail";
                                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"EFUSE_T","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileRead);
                                }

                                for (site_no.Begin(); !site_no.End(); site_no++)
                                {
                                    efuse_wr_data_t2[*site_no] = "";
                                    jj = 0; 
                                    for (i = 0; i < Cap_Size; i++)
                                    {
                                        if (Capture_Bit_Num == 1)
                                        {
                                            if ( cap_wave[*site_no][i] == 1)
                                            {
                                               // H read
                                                if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "0" ))
                                                                               result[*site_no] = 1;
                                                if (result[*site_no] == -3)    result[*site_no] = 0;
                                                efuse_wr_data_t2[*site_no] += "0";
                                            } else {
                                              // L read 
                                                if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "1" ))
                                                {
                                                         result[*site_no] = 1;
                                                         efuse_wr_data_t2[*site_no] += "1";
                                                }   
                                                else     efuse_wr_data_t2[*site_no] += "0";
                                                if (result[*site_no] == -3) result[*site_no] = 0;
                                            }
                                        }
                                        else
                                        {
                                            if ((efuse_wr_data_t[*site_no].Length() > i) && ( cap_wave[*site_no][i] != efuse_wr_data_Ref[*site_no][i]))
                                            {
                                                result[*site_no] = 1;
                                                for(j=0; j<Capture_Bit_Num; j++)
                                                {
                                                    if (((cap_wave[*site_no][i]^efuse_wr_data_Ref[*site_no][i]) >> (Capture_Bit_Num-j-1)) & 1) 
                                                    {
                                                        if (efuse_wr_data_t[*site_no].Substring(jj,1) == "1" ) efuse_wr_data_t2[*site_no] += "1";
                                                        else                                                   efuse_wr_data_t2[*site_no] += "0";
                                                    }
                                                    else                                                       efuse_wr_data_t2[*site_no] += "0";
                                                }
                                            } else {
                                                for(j=0; j<Capture_Bit_Num; j++)  efuse_wr_data_t2[*site_no] += "0";
                                            }
                                            if (result[*site_no] == -3) result[*site_no] = 0;
                                            jj++;
                                        }
                                    } // for(Cap_Size) end
                                } // for(site_no) end
                            } // if ( retry == 0 ) end
                            else 
                            {  //retry
                                for (site_no = ActiveSites.Begin(); !site_no.End(); ++site_no) {
                                    j=0;
                                    for (i = 0; i < Cap_Size; i++) {
                                        if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t2[*site_no].Substring(i,1) == "1" )) {
                                            efuse_wr_data[*site_no][j]  = "0";
                                            efuse_wr_data[*site_no][j+1]= "1";
                                            efuse_wr_data[*site_no][j+2]= "0";
                                        } else {
                                            efuse_wr_data[*site_no][j]  = "0";
                                            efuse_wr_data[*site_no][j+1]= "0";
                                            efuse_wr_data[*site_no][j+2]= "0";
                                        } 
                                        j = j + 3;
                                    }
                                }

                                DIGITAL.ModifyVectors(WritePin, patBurst.GetName(), efuse_wr_label[0], efuse_wr_data); 

                                DIGITAL.ExecutePattern(VectorFileProgramming);

//                              if (LevelsSetup_rise.Valid())    LevelsSetup_rise.Execute();
//                              TIME.Wait(1mS); 

//                              DIGITAL.ExecutePattern(VectorFileProgramming_W);

//                              if (LevelsSetup_down.Valid())    LevelsSetup_down.Execute();

                                local_result = SetupPhase();
                                test_result = DLOG.AccumulateResults(test_result, local_result);

                                PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
                                if (pattern_setup.Valid()) pattern_setup.SetActivePins(ReadPin);

                                DIGITAL.DefineParallelCapture(ReadPin, cap_name, Cap_Size);
                                DIGITAL.StartCapture(cap_name);
                                DIGITAL.StartPattern(VectorFileRead, DigitalBurstModes(DIGITAL_EXEC_TO_END));
                                DIGITAL.WaitForCapture(cap_name);
  
                                sim_wave = 1;
                                DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
                                if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )
                                {
                                    StringS eventStr = RunTime.BreakpointActive("Read_ AfterTest1")?"AfterTest":"OnFail";
                                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"EFUSE_T","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileRead);
                                }

                                for (site_no.Begin(); !site_no.End(); site_no++)
                                {
                                    efuse_wr_data_t2[*site_no] = "";
                                    jj = 0; 
                                    for (i = 0; i < Cap_Size; i++)
                                    {
                                        if (Capture_Bit_Num == 1)
                                        {
                                            if ( cap_wave[*site_no][i] == 1)
                                            {
                                               // H read
                                                if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "0" ))
                                                   result[*site_no] = 1;
                                                if (result[*site_no] == -3)    result[*site_no] = 0;
                                                efuse_wr_data_t2[*site_no] += "0";
                                            } else {
                                              // L read 
                                                if ((efuse_wr_data_t[*site_no].Length() > i) && (efuse_wr_data_t[*site_no].Substring(i,1) == "1" ))
                                                {
                                                     result[*site_no] = 1;
                                                     efuse_wr_data_t2[*site_no] += "1";
                                                }
                                                else efuse_wr_data_t2[*site_no] += "0";
                                                if (result[*site_no] == -3) result[*site_no] = 0;
                                            }
                                        }
                                        else
                                        {
                                            if ((efuse_wr_data_t[*site_no].Length() > i) && ( cap_wave[*site_no][i] != efuse_wr_data_Ref[*site_no][i]))
                                            {
                                                result[*site_no] = 1;
                                                for(j=0; j<Capture_Bit_Num; j++)
                                                {
                                                    if (((cap_wave[*site_no][i]^efuse_wr_data_Ref[*site_no][i]) >> (Capture_Bit_Num-j-1)) & 1) 
                                                    {
                                                        if (efuse_wr_data_t[*site_no].Substring(jj,1) == "1" ) efuse_wr_data_t2[*site_no] += "1";
                                                        else                                                   efuse_wr_data_t2[*site_no] += "0";
                                                    }
                                                    else                                                       efuse_wr_data_t2[*site_no] += "0";
                                                }
                                            } else {
                                                for(j=0; j<Capture_Bit_Num; j++)  efuse_wr_data_t2[*site_no] += "0";
                                            }
                                            if (result[*site_no] == -3) result[*site_no] = 0;
                                            jj++;
                                        }
                                    } // for(Cap_Size) end
                                } // for(site_no) end
                            }
                            
                            if (Log_Disp_SW) {
                                for (site_no.Begin(); !site_no.End(); site_no++)
                                {
                                    cout << endl;
                                    cout << " ==> " << site_no << ":Verify(" << retry+1 << "):";
                                    if ( result[*site_no] == 0 )       cout << "PASS" << endl; 
                                    else if ( result[*site_no] == -3 ) cout << "Not Test" << endl;
                                    else                               cout << "FAIL" << endl;
//                                  cout << endl;
                                    cout << "WR_DATA : ";
                                    if (Capture_Bit_Num == 1)
                                    {
                                        jj = 0;   
                                        printDate = 0;
                                        for ( i = 0; i < Cap_Size; i++ ) {
                                            if (efuse_wr_data_Ref[*site_no][i] == 1) printDate |= 1 << (4-jj-1);
                                            jj++;
                                            if ( jj >= 4 )
                                            {
                                                cout << hex << noshowbase <<printDate;
                                                jj = 0;
                                                printDate = 0;
                                            }
                                        }
                                        if (jj > 0 ) cout << hex << noshowbase << printDate;
                                    }
                                    else
                                    {
                                        for (i = 0; i < Cap_Size; i++)
                                        {
                                            for (jj=(Capture_Bit_Num/4-1); jj>=0; jj--) {
                                                printDate = (efuse_wr_data_Ref[*site_no][i] >> 4*jj) & 0xf;
                                                cout << hex << noshowbase << printDate;
                                            } 
                                        }
                                    }
                                    cout << endl;
                                    cout << "RD_DATA : ";
                                    if (Capture_Bit_Num == 1)
                                    {
                                        jj = 0;   
                                        printDate = 0;
                                        for ( i = 0; i < Cap_Size; i++ ) {
                                            if (cap_wave[*site_no][i] == 1) printDate |= 1 << (4-jj-1);
                                            jj++;
                                            if ( jj >= 4 )
                                            {
                                                cout << hex << noshowbase << printDate;
                                                jj = 0;
                                                printDate = 0;
                                            }
                                        }
                                        if (jj > 0 ) cout << hex << noshowbase << printDate;
                                    }
                                    else
                                    {
                                        for (i = 0; i < Cap_Size; i++)
                                        {
                                            for (jj=(Capture_Bit_Num/4-1); jj>=0; jj--)
                                            {
                                                printDate = (cap_wave[*site_no][i] >> 4*jj) & 0xf;
                                                cout << hex << noshowbase << printDate;
                                            } 
                                        }
                                    }
                                } // for (site_no) end
                            } // if (Log_Disp_SW) end
                             
                         // judge programming & retry
                            if (retry != MaxRetryCount-1)
                            {
                                for (site_no.Begin(); !site_no.End(); site_no++)
                                {
                                    if (result[*site_no] = 1)
                                    {
                                        Disdut1[*site_no] = true;
                                        result[*site_no] = -3;
                                    }
                                    else                      Disdut1[*site_no] = false;
                                }

                                int FailSiteCount  = curdut1.DisableFailingSites(Disdut1);
                                RunTime.SetActiveSites(curdut1);
                            
                                if (curdut1.GetNumSites() == 0 )  break;
                            }
                        } // for(retry) end
 
                      //reset pattern
                        DIGITAL.ModifyVectors(WritePin, patBurst.GetName(), efuse_wr_label[0], efuse_wr_data_Def); 

                    } // if( executeblow ) end
                }  // write end

                RunTime.SetActiveSites(SavedSites);

                IntM Calc_Judge = 0;
                local_result = DLOG.Value(result, Calc_Judge, Calc_Judge,UTL_VOID, UTL_VOID, 
                                      FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS);
                test_result = DLOG.AccumulateResults(test_result, local_result);

                if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"EFUSE_T","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileProgramming);
                }

                if (CallAtEnd.Valid()) {
                    if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                        local_result = CallAtEnd.Execute().GetEnumM();
                        test_result = DLOG.AccumulateResults(test_result, local_result);
                    }
                    else
                        CallAtEnd.Execute();
                }

//              for (site_no = ActiveSites.Begin(); !site_no.End(); ++site_no) {
//                  j=0;
//                  for (i = 0; i < Cap_Size; i++) {
//                      efuse_wr_data[*site_no][j]  = "0";
//                      efuse_wr_data[*site_no][j+1]= "0";
//                      efuse_wr_data[*site_no][j+2]= "0";
//                      j = j + 3;
//                  }
//              }

                PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
                if (restore_pattern_setup.Valid()) restore_pattern_setup.SetActivePins(UTL_VOID);
                SetResult(test_result);

                return TM_HAS_RESULT;
    }

    TMResultM EFUSE_T::SetupPhase()
    {
        TMResultM test_result  = TM_NOTEST;

        if (LevelsSetup.Valid())    LevelsSetup.Execute();

        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                test_result = CallAfterSetup.Execute().GetEnumM();
            }
            else CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","EFUSE_T","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+VectorFileProgramming);
        return (test_result);
    }

    BoolM EFUSE_T::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

        if (TestMode != SETUP_AND_EXECUTE) {
            error_message = "TestMode only supports SETUP_AND_EXECUTE at the present time.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestMode, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (WritePin.GetNumPins() <= 0) {
            error_message = "WritePin is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, WritePin);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(WritePin, DIGITAL_PINS)) {
                error_message = "WritePin pin type must be DIGITAL_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, WritePin);
                param_check_status = false;
            }
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

//        if (LevelsSetup_rise != UTL_VOID && !LevelsSetup_rise.Valid()) {
//            error_message = "LevelsSetup_rise is not valid. When specified, a valid Levels object is required.";
//            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//            param_check_status = false;
//        }

//        if (LevelsSetup_down != UTL_VOID && !LevelsSetup_down.Valid()) {
//            error_message = "LevelsSetup_down is not valid. When specified, a valid Levels object is required.";
//            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//            param_check_status = false;
//        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (!pattern_setup.Valid() && VectorFileProgramming.Length()) {
            error_message = "PatternSetup is not valid. A valid PatternSetup object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else {
            pattern_setup.SetActivePins(WritePin);
            if (VectorFileProgramming.Length() > 0)
                DIGITAL.TestPattern(VectorFileProgramming, !DisablePatternDatalog, SimulatedTestResult);
            else {
                error_message = "VectorFileProgramming is not valid or is empty. A valid pattern is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
                param_check_status = false;
            }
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

        if (!MaxRetryCount.Valid())    MaxRetryCount     = 0;
        if (!WriteStartOffset.Valid()) WriteStartOffset  = 0;
        if (!Reverse_rd_data.Valid())  Reverse_rd_data   = 0;
        if (!efsue_Bit_Num.Valid())    efsue_Bit_Num     = 1024;
        if (!Capture_Bit_Num.Valid())   Capture_Bit_Num  = 1;

        return param_check_status;
    }

    void EFUSE_T::FuseData_chk(IntS dnum, IntS f_data)
    {
        StringS error_message;
        BoolM eFuseData_check_status = true;

        if ( FData_Chk_Bit[dnum] != f_data ) {
            error_message = "fuse length of rd_data_f" + dnum + " does not accord.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//          eFuseData_check_status = false;
        }

    }

    StringS EFUSE_T::FuseDataString2Array(StringS rd_data_f,IntS reverse)
    {
        StringS ret  = "";
        IntS    i;

        if ( reverse == 1 ) {
            for(i=0;i<rd_data_f.Length();i++) ret += rd_data_f.Substring(rd_data_f.Length()-1-i,1);
        }
        else {
            for(i=0;i<rd_data_f.Length();i++) ret += rd_data_f.Substring(i,1);
        }
        
        return ret;
    }

    EFUSE_T *EFUSE_T::ParamPtr;

    TMResultM EFUSE_T::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            pattern_result = DIGITAL.TestPattern(ParamPtr->VectorFileProgramming, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            if (!ParamPtr->run_time_characterization)
                DLOG.Functional(ParamPtr->WritePin, pattern_result, UTL_VOID, UTL_VOID, UTL_VOID, 
                                ParamPtr->MinorID, ER_PASS);
        }
        return pattern_result;
    }

    EFUSE_T::EFUSE_T()
    {
        StringS text_field;

        AddInputParameter(rd_data_f0, "rd_data_f0");
        SetParameterAttribute("rd_data_f0","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f1, "rd_data_f1");
        SetParameterAttribute("rd_data_f1","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f2, "rd_data_f2");
        SetParameterAttribute("rd_data_f2","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f3, "rd_data_f3");
        SetParameterAttribute("rd_data_f3","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f4, "rd_data_f4");
        SetParameterAttribute("rd_data_f4","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f5, "rd_data_f5");
        SetParameterAttribute("rd_data_f5","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f6, "rd_data_f6");
        SetParameterAttribute("rd_data_f6","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f7, "rd_data_f7");
        SetParameterAttribute("rd_data_f7","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f8, "rd_data_f8");
        SetParameterAttribute("rd_data_f8","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f9, "rd_data_f9");
        SetParameterAttribute("rd_data_f9","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f10, "rd_data_f10");
        SetParameterAttribute("rd_data_f10","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f11, "rd_data_f11");
        SetParameterAttribute("rd_data_f11","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f12, "rd_data_f12");
        SetParameterAttribute("rd_data_f12","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f13, "rd_data_f13");
        SetParameterAttribute("rd_data_f13","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f14, "rd_data_f14");
        SetParameterAttribute("rd_data_f14","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f15, "rd_data_f15");
        SetParameterAttribute("rd_data_f15","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f16, "rd_data_f16");
        SetParameterAttribute("rd_data_f16","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f17, "rd_data_f17");
        SetParameterAttribute("rd_data_f17","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f18, "rd_data_f18");
        SetParameterAttribute("rd_data_f18","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f19, "rd_data_f19");
        SetParameterAttribute("rd_data_f19","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f20, "rd_data_f20");
        SetParameterAttribute("rd_data_f20","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f21, "rd_data_f21");
        SetParameterAttribute("rd_data_f21","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f22, "rd_data_f22");
        SetParameterAttribute("rd_data_f22","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f23, "rd_data_f23");
        SetParameterAttribute("rd_data_f23","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f24, "rd_data_f24");
        SetParameterAttribute("rd_data_f24","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f25, "rd_data_f25");
        SetParameterAttribute("rd_data_f25","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f26, "rd_data_f26");
        SetParameterAttribute("rd_data_f26","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f27, "rd_data_f27");
        SetParameterAttribute("rd_data_f27","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f28, "rd_data_f28");
        SetParameterAttribute("rd_data_f28","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f29, "rd_data_f29");
        SetParameterAttribute("rd_data_f29","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f30, "rd_data_f30");
        SetParameterAttribute("rd_data_f30","parameter-group","EFUSE_DATA" );

        AddInputParameter(rd_data_f31, "rd_data_f31");
        SetParameterAttribute("rd_data_f31","parameter-group","EFUSE_DATA" );

        AddInputParameter(FData_Chk_Bit, "FData_Chk_Bit");
        SetParameterAttribute("FData_Chk_Bit","parameter-group","EFUSE_DATA_CHECK" );

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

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

//        AddInputParameter(LevelsSetup_rise, "LevelsSetup_rise");
//        SetParameterAttribute("LevelsSetup_rise","parameter-group","Setup" );

//        AddInputParameter(LevelsSetup_down, "LevelsSetup_down");
//        SetParameterAttribute("LevelsSetup_down","parameter-group","Setup" );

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

        AddInputParameter(ExecBlowCondition, "ExecBlowCondition", "EFUSE_BLOW_CONDITION_T:BLOW_ALL_CONDITION_T");
        SetParameterAttribute("ExecBlowCondition","parameter-group","Test_Condition" );

        AddInputParameter(Read_Only_SW, "Read_Only_SW", "FALSE");
        SetParameterAttribute("Read_Only_SW","parameter-group","Test_Condition" );

        AddInputParameter(Capture_Bit_Num, "Capture_Bit_Num");
        SetParameterAttribute("Capture_Bit_Num","parameter-group","Test_Condition" );

        AddInputParameter(efsue_Bit_Num, "efsue_Bit_Num");
        SetParameterAttribute("efsue_Bit_Num","parameter-group","Test_Condition" );

        AddInputParameter(WritePin, "WritePin");
        SetParameterAttribute("WritePin","parameter-group","EFUSE_WR" );

        AddInputParameter(VectorFileProgramming, "VectorFileProgramming");
        SetParameterAttribute("VectorFileProgramming","parameter-group","EFUSE_WR" );

//        AddInputParameter(VectorFileProgramming_W, "VectorFileProgramming_W");
//        SetParameterAttribute("VectorFileProgramming_W","parameter-group","EFUSE_WR" );

        AddInputParameter(WRStartLabel, "WRStartLabel");
        SetParameterAttribute("WRStartLabel","parameter-group","EFUSE_WR" );

        AddInputParameter(WriteStartOffset, "WriteStartOffset");
        SetParameterAttribute("WriteStartOffset","parameter-group","EFUSE_WR" );

        AddInputParameter(MaxRetryCount, "MaxRetryCount");
        SetParameterAttribute("MaxRetryCount","parameter-group","EFUSE_WR" );

        AddInputParameter(Reverse_rd_data, "Reverse_rd_data");
        SetParameterAttribute("Reverse_rd_data","parameter-group","EFUSE_WR" );

        AddInputParameter(ReadPin, "ReadPin");
        SetParameterAttribute("ReadPin","parameter-group","EFUSE_RD" );

        AddInputParameter(VectorFileRead, "VectorFileRead");
        SetParameterAttribute("VectorFileRead","parameter-group","EFUSE_RD" );

//      AddInputParameter(TestPins, "TestPins");
//      SetParameterAttribute("TestPins", "tooltip", "Pin expression listing pins to be tested");
//      text_field = "TestPins - A required pin expression that contains the list of pins ";
//      text_field += "to be measured or tested by this test method.<br>";
//      text_field += "The only allowed pin type DIGITAL_PINS.";
//      SetParameterAttribute("TestPins", "description", text_field);
//      SetParameterAttribute("TestPins","parameter-group","Patterns" );

//      AddInputParameter(TestPatterns, "TestPatterns");
//      SetParameterAttribute("TestPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
//      text_field = "TestPatterns - String expression specifying the Test Pattern or PatternBurst to ";
//      text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
//      text_field += "PatternSequence object specified in the test object Entry Objects fields.";
//      SetParameterAttribute("TestPatterns", "description", text_field);
//      SetParameterAttribute("TestPatterns","parameter-group","Patterns" );

        AddInputParameter(TestMode, "TestMode", "FUNC_MODE_ENUM:SETUP_AND_EXECUTE");
        SetParameterAttribute("TestMode", "tooltip", "Selects test execution mode");
        text_field = "TestMode - FUNC_MODE_ENUM expression selects test execution mode.<br>";
        text_field += "Available modes are:";
        text_field += "<table border=1><tr><td><b>Mode</b></td><td><b>Action</b></td></tr>";
        text_field += "<tr><td>SETUP **</td><td>Prepares a functional pattern for execution</td></tr>"; 
        text_field += "<tr><td>EXECUTE **</td><td>Executes a previously setup functional pattern</td></tr>";
        text_field += "<tr><td>SETUP_AND_EXECUTE</td><td>Prepares the functional pattern and executes it</td></tr></table>";
        text_field += "** - Mode not currently supported<br>";
        text_field += "The default value for this parameter is SETUP_AND_EXECUTE.";
        SetParameterAttribute("TestMode", "description", text_field);
        SetParameterAttribute("TestMode","parameter-group","Patterns" );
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
//      SetParameterAttribute("MinorID", "display-if", "(NumPins(..TestPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..WritePin)>0) AND (strcmp(..VectorFileProgramming,'')!=0)");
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

        AddInputParameter(Log_Disp_SW, "Log_Disp_SW", "FALSE");
        SetParameterAttribute("Log_Disp_SW","parameter-group","Log Mode" );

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

