// *************************************************************************************
//  Module      : BIRA_A_TSB.cpp
//  Description : BIRA_A test method
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:BIRA_A_v451.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#include "BIRA_A_TSB_v100.h"

namespace TSB 
{
    TMFAMILY_CLASS(TSB::BIRA_A)

    TM_RETURN BIRA_A::Execute()
    {
        return (BIRA_A::Execute(0));
    }

    TM_RETURN BIRA_A::Execute(IntS phase)
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        StringS      error_message;

        Sites    SavedSites      = ActiveSites;
        Sites    ResetSites      = SavedSites;
        SiteIter site_no         = SavedSites.Begin();

        IntS         i,j ;
        IntS         flg_num     = 1;
        if (rd_Spare_SW) flg_num = 2;
        IntS         Cap_Size    = 0; 
        IntM         xaxis = TestProg.GetWaferXCoord();
        IntM         yaxis = TestProg.GetWaferYCoord();
        IntM1D       rd_d(rd_SoftMacro_Bit.GetSize());
        IntM1D       rd_i(rd_SoftMacro_Bit.GetSize());
             rd_data = rd_d;
              rd_info = rd_i;
        for(i=0; i< rd_SoftMacro_Bit.GetSize();i++)
        {
              Cap_Size += (rd_SoftMacro_Bit[i] + flg_num);
        }
      for (site_no.Begin(); !site_no.End(); site_no++)
        {
            Disdut1[*site_no] = true;
            Disdut2[*site_no] = true;
         for(i=0; i< rd_SoftMacro_Bit.GetSize();i++)
        {
             rd_data[*site_no][i] = 0;
             rd_info[*site_no][i] = -3;
        }
 
       }
       StringS      cap_name    = "CAP";
        UnsignedM1D  cap_wave;
        UnsignedM1D  sim_wave(Cap_Size);
        IntS         data10_max;

        if (Log_Disp_SW)
        {
           StringS methodname = "BIRA_A";
           StringS methodver  = "v1.00";
            cout << "\n ---< " <<  MinorID << ":" << RunTime.GetActiveTest().GetName() << " (" << methodname << "/" << methodver << ")";
            cout << " Pat1= " << bistflg_VectorFile << " Pat2= " << judgeflg_VectorFile << " Pat3= " << rd_VectorFile << endl; 
//          cout << " Vdd= " << DPS[0].SVal() << " Freq= " << 1/TestRate.rate(1) << " >---";
        }

        if (LevelsSetup.Valid())  LevelsSetup.Execute();

        local_result = SetupPhase();
        test_result = DLOG.AccumulateResults(test_result, local_result);
        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (pattern_setup.Valid()) pattern_setup.SetActivePins(TestPins_bist);

        local_result = DIGITAL.TestPattern(bistflg_VectorFile, !DisablePatternDatalog, SimulatedTestResult);
        if (!DisablePatternDatalog)
        {
            DLOG.Functional(TestPins_bist, local_result, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS);
        }
        SetParamPtr();
        CallbackFunction callback(Callback_B);
        if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest_bist") )
        {
            StringS eventStr = RunTime.BreakpointActive("AfterTest_bist")?"AfterTest_bist":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"BIRA_A","bistflg_VectorFile",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+bistflg_VectorFile);
        }
        if (CharacterizationObject.Valid() && CharacterizationEnable)
        {
            run_time_characterization = true;
            CharacterizationObject.Execute();
            run_time_characterization = false;
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);

        for (site_no.Begin(); !site_no.End(); site_no++)
        {
            if (test_result[*site_no] == TM_PASS ) Disdut1[*site_no] = true; 
            else                                   Disdut1[*site_no] = false;
        }
        
        int FailSiteCount  = SavedSites.DisableFailingSites(Disdut1);
        RunTime.SetActiveSites(SavedSites);

        Sites curdut1 = SavedSites;
        Sites curdut2 = curdut1;
        site_no       = curdut2.Begin();

        if (curdut1.GetNumSites()>0)
        {
            if (pattern_setup.Valid()) pattern_setup.SetActivePins(TestPins_judge);

            local_result = DIGITAL.TestPattern(judgeflg_VectorFile, !DisablePatternDatalog, SimulatedTestResult);
//          if (!DisablePatternDatalog) {
//              DLOG.Functional(TestPins_judge, local_result, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS);
//          }
            if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest_judge") )
            {
                StringS eventStr = RunTime.BreakpointActive("AfterTest_judge")?"AfterTest_judge":"OnFail";
                RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"BIRA_A","judgeflg_VectorFile",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+judgeflg_VectorFile);
            }

            for (site_no.Begin(); !site_no.End(); site_no++)
            {
                if (test_result[*site_no] == TM_PASS ) Disdut2[*site_no] = true;   // ALL Bit Pass
                else                                   Disdut2[*site_no] = false;  // RD
            }

//          FailSiteCount  = curdut2.DisableFailingSites(Disdut1);
//          RunTime.SetActiveSites(curdut2);
            
            if (curdut2.GetNumSites()>0)
            {

                DIGITAL.ClearAllCaptures();
                DIGITAL.DefineParallelCapture(TestPins_rd, cap_name, Cap_Size);
                DIGITAL.StartCapture(cap_name);
                DIGITAL.StartPattern(rd_VectorFile, DigitalBurstModes(DIGITAL_EXEC_TO_END));
                DIGITAL.WaitForCapture(cap_name);
             
                sim_wave  = 1;

                DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
                if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest_rd") )
                {
                    StringS eventStr = RunTime.BreakpointActive("AfterTest_rd")?"AfterTest_rd":"OnFail";
                    RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"BIRA_A","rd_VectorFile",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+rd_VectorFile);
                }

                IntS rd_data_start = 0;
                IntS rd_data_flg   = 0;
                IntS rd_data_sflg  = 0;
                IntS rd_data_total = 0;
                for (site_no.Begin(); !site_no.End(); site_no++) result3[*site_no] = 0;

                for(i=0; i< rd_SoftMacro_Bit.GetSize();i++)
                {
//                    if (rd_Spare_SW) 
//                    {
//cout << "check00 " << i << " mac:" << rd_SoftMacro_Bit.GetSize() << " cap:" << Cap_Size << endl;
                       rd_data_start = rd_data_total;
                        rd_data_flg   = rd_data_total + rd_SoftMacro_Bit[i];
                        rd_data_sflg  = rd_data_total + rd_SoftMacro_Bit[i] + 1;
                        rd_data_total = rd_data_total + rd_SoftMacro_Bit[i] + 2;
// cout << "check01 " <<  endl;
// cout << "rd_data_start=" << rd_data_start << " rd_data_flg=" << rd_data_flg << " rd_data_sflg=" << rd_data_sflg << " rd_data_total=" << rd_data_total << endl;

                        for (site_no.Begin(); !site_no.End(); site_no++)
                        {
                            if ( cap_wave[*site_no][rd_data_flg] == 1)
                            {
                               if   (Disdut2[*site_no]) rdflg[*site_no] = 2;     // unrepairble
                               else                     rdflg[*site_no] = 1;     // BIRA Fail
                            }
                            else
                            {
                                for(j=rd_data_start; j< rd_data_flg;j++)
                                {
//  cout << "check011 " << endl;
                                   if ( cap_wave[*site_no][j] == 1)
                                    {
                                        if   (Disdut2[*site_no])
                                        {  
                                            rdflg[*site_no] = 2;     // BIRA Fail
                                            data[*site_no]  = 0;
                                            break; 
                                        }
                                        else
                                        {
                                            data[*site_no] |= (0x1 << (rd_data_flg-j-1));
                                        }
                                    }
//   cout << "check012 " << endl;
                               } // for(j=rd_data_star) end
                                if (rd_Spare_SW)
                                {
                                    if ( cap_wave[*site_no][rd_data_sflg] == 1) Spflg[*site_no] = 1;
                                }
                            }
                        } // for (site_no) end
// cout << "check02 " << i << endl;

                      
//                    } //if (rd_Spare_SW) 
//                    else
//                    {
//                        
//                        
//                    } //if (!rd_Spare_SW) end 

                    data10_max = int(MATH.Pow(2,rd_SoftMacro_Bit[i]));
//cout << "check0 " << i << endl;

                    for (site_no.Begin(); !site_no.End(); site_no++)
                    {
                        ftest_data = rd_data[*site_no][i];
                        ftest_info = rd_info[*site_no][i];
// cout << "check1 " << endl;
                   
                        if ( rdflg[*site_no] )
                        {
                          // unrepairble
                            data[*site_no]  = 0;
                            if (rdflg[*site_no] == 2) result[*site_no] = -4;
                            else                      result[*site_no] = -1;
                        }
                        else
                        {
                            if      ( data[*site_no]==0 )                                      result[*site_no] = 0; // pass
                            else if ( (0x0 <= data[*site_no]) && (data[*site_no]<=data10_max)) result[*site_no] = 1; // RD pass
                            else { // unrepairble
                                data[*site_no]   = 0x0;
                                result[*site_no] = -1;
                            }
                        }
                        result[*site_no] = rd_judge(site_no);
//cout << "check2 " << endl;

                        rd_data[*site_no][i] = ftest_data;
                        rd_info[*site_no][i] = ftest_info;
//cout << "check3 " << endl;

                        if (result[*site_no] < 0) result3[*site_no] = -1;
//cout << "check4 " << endl;

                        if ( LogMode )
                        {
                            if ( IsStartedByProber() )
                            {
                                cout << "\nBIRA " << xaxis[*site_no] << " " << yaxis[*site_no] << " "; //change after debug
                            }
                            else   cout << "\nBIRA " << site_no << " ";
                            cout << i+1 << " ";
                            switch (result[*site_no])
                            {
                                case 0:
                                    cout << ".";
//                                    if (result2[*site_no] == 0) cout << ".";
//                                    else                        cout << "Z";
                                    break;
                                case 1:
                                    cout << "R";
//                                    if (result2[*site_no] == 0) cout << "R";
//                                    else                        cout << "Q";
                                    break;
                                case 2:
                                    cout << "S";
//                                    if (result2[*site_no] == 0) cout << "S";
//                                    else                        cout << "T";
                                    break;
                                case -1:
                                    cout << "F";
                                    break;
                                case -2:
                                    cout << "X";
                                    break;
                                case -4:
                                    cout << "B";
                                    break;
                            }
                            cout << " " << hex << showbase << data[*site_no];
                            cout << resetiosflags(ios::hex);
                        }
                    } // for (site_no) end
                } // for(rd_SoftMacro_Bit) end
//cout << "check5 " << endl;

                local_result = DLOG.Value(result3, 0,UTL_VOID ,UTL_VOID, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID,
                                           UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
                test_result = DLOG.AccumulateResults(test_result, local_result);
            } // if(curdut2) end
        }
        RunTime.SetActiveSites(ResetSites);

        if (Log_Disp_SW)
        {
            IntS birardfail_flg  = 0;  //unrepairble(rd_VectorFile)
            IntS birardpass1_flg = 0;  //no repair(rd_VectorFile)
            IntS birardpass2_flg = 0;	//repairble(rd_VectorFile)
            for (site_no.Begin(); !site_no.End(); site_no++)
            {
                if (!Disdut1[*site_no]) cout <<  site_no << ":FAIL";
                else 
                {
                    if (!Disdut2[*site_no])
                    {
                        for (i = 0; i <= rd_SoftMacro_Bit.GetSize(); i++)
                        {
                            if      (rd_info[*site_no][i] < 0 )  birardfail_flg  = 1;
                            else if (rd_info[*site_no][i] == 0 ) birardpass1_flg = 1;
                            else if (rd_info[*site_no][i] == 1 ) birardpass2_flg = 1;
                            else if (rd_info[*site_no][i] == 2 ) birardpass1_flg = 1;
                        }
                        if      ( birardfail_flg == 1 )  cout << site_no << ":FAIL"; // unrepairble (rd_VectorFile)
                        else if ( birardpass2_flg == 1 ) cout << site_no << ":RD-P"; //  repairble (rd_VectorFile)
                        else if ( birardpass1_flg == 1 )
                        {  // no repaire (rd_VectorFile)
                            cout << endl;
                            cout << "Warning!! The judgeflg_VectorFile failed,and all of the rd_VectorFile passed." << endl;
                            cout << "          " << site_no;
                            if ( IsStartedByProber() ) cout  << "(" << xaxis[*site_no] << "," << yaxis[*site_no] << ")" << endl;
                        }
                    }
                    else cout <<  site_no << ":PASS";
                }
            }
        }

        PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
        if (restore_pattern_setup.Valid()) restore_pattern_setup.SetActivePins(UTL_VOID);
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    TMResultM BIRA_A::SetupPhase()
    {
        TMResultM test_result  = TM_NOTEST;

        if (LevelsSetup.Valid())
            LevelsSetup.Execute();
        // execute optional CallAfterSetup function call
        if (CallAfterSetup.Valid()) {
            if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                test_result = CallAfterSetup.Execute().GetEnumM();
            }
            else
                CallAfterSetup.Execute();
        }
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","BIRA_A","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+bistflg_VectorFile);
        return (test_result);
    }

    IntS BIRA_A::rd_judge( SiteIter Dnum )
    {
        if (result[*Dnum] == 0)
        { // pass
            if (ftest_info == 0 || ftest_info == -3)
            { // former-test pass
                if (Spflg[*Dnum] == 0)
                {
                    ftest_data = 0x0;
                    ftest_info = 0;
                }
                else
                {
                    ftest_data = 0x0;
                    ftest_info = 2; // Spare fail
                }
            }
            else if (ftest_info == 1)
            {  // former-test repairble
                if (Spflg[*Dnum] == 0)
                {
                    ftest_data = ftest_data;
                    ftest_info = 1;
                }
                else
                {
                    ftest_data    = 0x0;
                    ftest_info    = -1;     // former-test unrepairble
                    Disdut2[*Dnum] = false;  // bira fail
                }
            }
            else if (ftest_info == -1)
            {  // former-test unrepairble
                ftest_data    = 0x0;
                ftest_info    = -1;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == -2)
            {   // former-test unrepairble (unmatch)
                ftest_data    = 0x0;
                ftest_info    = -2;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == 2)
            {  // Spare fail
                ftest_data = 0x0;
                ftest_info = 2;
            }
        }
        if (result[*Dnum] == -1)
        {  // unrepairble
            if (ftest_info == 0 || ftest_info == -3)
            {  // former-test pass
                ftest_data    = 0x0;
                ftest_info    = -1;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == 1)
            {   // former-test repairble
                ftest_data    = 0x0;
                ftest_info    = -2;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == -1 || ftest_info == 2)
            { // former-test unrepairble
                ftest_data    = 0x0;
                ftest_info    = -1;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == -2)
            {  // former-test unrepairble (unmatch)
                ftest_data    = 0x0;
                ftest_info    = -2;
                Disdut2[*Dnum] = false;  // bira fail
            }
        }
        if (result[*Dnum] == 1)
        {  // repairble
            if (ftest_info == 2 || Spflg[*Dnum] == 1)
            {  // former-test unrepairble
                ftest_data    = 0x0;
                ftest_info    = -1;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else
            {
                if (ftest_info == 0 || ftest_info == -3)
                {  // former-test pass
                    ftest_data = data[*Dnum];
                    ftest_info = 1;
                }
                else if (ftest_info == 1)
                {  // former-test repairble
                    IntS rcmpdat = data[*Dnum];
                    IntS fcmpdat = ftest_data;
                    if (rcmpdat == 0x0 || fcmpdat == 0x0)
                    {
                        ftest_data = ftest_data | rcmpdat;
                        ftest_info = 1;
                    }
                    else
                    {
                        if (rcmpdat == fcmpdat)
                        {
                            ftest_data = ftest_data;
                            ftest_info = 1;
                        }
                        else
                        {
                            ftest_data    = 0x0;
                            ftest_info    = -2;
                            Disdut2[*Dnum] = false;  // bira fail
                        }
                    }
                }
                else if (ftest_info == -1)
                {  // former-test unrepairble
                    ftest_data    = 0x0;
                    ftest_info    = -2;
                    Disdut2[*Dnum] = false;  // bira fail
                }
                else if (ftest_info == -2 )
                {  // former-test unrepairble (unmatch)
                    ftest_data    = 0x0;
                    ftest_info    = -2;
                    Disdut2[*Dnum] = false;  // bira fail
                }
            }
        }
        if (result[*Dnum] == -4)
        {  // BIRA Fail
            if (ftest_info == 0 || ftest_info == -3)
            {  // former-test pass
                ftest_data    = 0x0;
                ftest_info    = -4;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == 1)
            {  // former-test repairble
                ftest_data    = 0x0;
                ftest_info    = -2;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == -1 || ftest_info == 2)
            { // former-test unrepairble
                ftest_data    = 0x0;
                ftest_info    = -4;
                Disdut2[*Dnum] = false;  // bira fail
            }
            else if (ftest_info == -2)
            { // former-test unrepairble (unmatch)
                ftest_data    = 0x0;
                ftest_info    = -2;
                Disdut2[*Dnum] = false;  // bira fail
            }
        }
        return ftest_info;
    }

    BoolS BIRA_A::IsStartedByProber() 
    { 
        OpVar  StartedByProber = OpVar::Find("StartedByProber"); 
        if (StartedByProber != UTL_VOID) 
        { 
            const Expression expr = StartedByProber.GetContent(); 
            if (expr.GetType() == SV_BOOL) 
            { 
                return expr.GetBoolValue().AllNotEqual(false); 
            } 
        } 
        return false; 
    } 

    BoolM BIRA_A::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

//        if (TestMode != SETUP_AND_EXECUTE) {
//            error_message = "TestMode only supports SETUP_AND_EXECUTE at the present time.";
//            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestMode, NO_SITES, UTL_VOID);
//            param_check_status = false;
//        }

        if (TestPins_bist.GetNumPins() <= 0) {
            error_message = "TestPins_bist is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins_bist);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(TestPins_bist, DIGITAL_PINS)) {
                error_message = "TestPins_bist pin type must be DIGITAL_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, TestPins_bist);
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
        if (!pattern_setup.Valid() && bistflg_VectorFile.Length()) {
            error_message = "PatternSetup is not valid. A valid PatternSetup object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
        else {
            pattern_setup.SetActivePins(TestPins_bist);
            if (bistflg_VectorFile.Length() > 0)
                DIGITAL.TestPattern(bistflg_VectorFile, !DisablePatternDatalog, SimulatedTestResult);
            else {
                error_message = "bistflg_VectorFile is not valid or is empty. A valid pattern is required.";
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

        return param_check_status;
    }

    BIRA_A *BIRA_A::ParamPtr;

    TMResultM BIRA_A::Callback_B()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            pattern_result = DIGITAL.TestPattern(ParamPtr->bistflg_VectorFile, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            if (!ParamPtr->run_time_characterization)
                DLOG.Functional(ParamPtr->TestPins_bist, pattern_result, UTL_VOID, UTL_VOID, UTL_VOID, ParamPtr->MinorID, ER_PASS);
        }
        return pattern_result;
    }

    BIRA_A::BIRA_A()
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

        AddInputParameter(BIRA_Test_Init, "BIRA_Test_Init","BIRA_INIT_SWITCH:BIRA_TEST_INIT_ON");
        SetParameterAttribute("BIRA_Test_Init","parameter-group","Bira Setup1" );

        AddInputParameter(LogMode, "LogMode", "FALSE");
        SetParameterAttribute("LogMode","parameter-group","Bira Setup1" );

        AddInputParameter(rd_SoftMacro_Bit, "rd_SoftMacro_Bit");
        SetParameterAttribute("rd_SoftMacro_Bit","parameter-group","Bira Setup2" );

        AddInputParameter(rd_Spare_SW, "rd_Spare_SW", "FALSE");
        SetParameterAttribute("rd_Spare_SW","parameter-group","Bira Setup3" );

        AddOutputParameter(rd_data, "rd_data");
        SetParameterAttribute("rd_data","parameter-group","Output Data" );

        AddOutputParameter(rd_info, "rd_info");
        SetParameterAttribute("rd_info","parameter-group","Output Data" );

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

        AddInputParameter(bistflg_VectorFile, "bistflg_VectorFile");
        SetParameterAttribute("bistflg_VectorFile", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "bistflg_VectorFile - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("bistflg_VectorFile", "description", text_field);
        SetParameterAttribute("bistflg_VectorFile","parameter-group","Patterns" );

        AddInputParameter(TestPins_bist, "TestPins_bist");
        SetParameterAttribute("TestPins_bist", "tooltip", "Pin expression listing pins to be tested");
        text_field = "TestPins_bist - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin type DIGITAL_PINS.";
        SetParameterAttribute("TestPins_bist", "description", text_field);
        SetParameterAttribute("TestPins_bist","parameter-group","Patterns" );

        AddInputParameter(judgeflg_VectorFile, "judgeflg_VectorFile");
        SetParameterAttribute("judgeflg_VectorFile","parameter-group","Patterns" );

        AddInputParameter(TestPins_judge, "TestPins_judge");
        SetParameterAttribute("TestPins_judge","parameter-group","Patterns" );

        AddInputParameter(rd_VectorFile, "rd_VectorFile");
        SetParameterAttribute("rd_VectorFile","parameter-group","Patterns" );

        AddInputParameter(TestPins_rd, "TestPins_rd");
        SetParameterAttribute("TestPins_rd","parameter-group","Patterns" );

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
//        SetParameterAttribute("MinorID", "needs-minor-id-init", "");
//        SetParameterAttribute("MinorID","parameter-group","Patterns" );
//        SetParameterAttribute("MinorID", "display-if", "(NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
//        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");
//        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs)");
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

