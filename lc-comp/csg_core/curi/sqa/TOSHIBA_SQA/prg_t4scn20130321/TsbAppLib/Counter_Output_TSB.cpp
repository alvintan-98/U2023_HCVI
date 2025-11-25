// *************************************************************************************
//  Module      : Counter_Output_TSB.cpp
//  Description : Counter Output test method
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(Base:CID_v126.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#include "Counter_Output_TSB.h"

namespace TSB 
{
    TMFAMILY_CLASS(TSB::Counter_Output)

    TM_RETURN Counter_Output::Execute()
    {
        return (Counter_Output::Execute(0));
    }

    TM_RETURN Counter_Output::Execute(IntS phase)
    {
        StringS   error_message;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        IntM      Judge_Counter_Data;
        IntM      Res_diff_Data;
        BoolM     Disdut1        = true;
        BoolM     Disdut2        = true;
        int i,j;
        int FailSiteCount;

        if (RunTime.ResetPressed())
        {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

//      IntM1D Get_Counter_Data(GetPins.GetNumPins());
        IntM1D Get_Counter_Data(IterEnablePatt.GetSize());

        Sites SavedSites = ActiveSites;
        Sites ResetSites = SavedSites;
        SiteIter site_iter = SavedSites.Begin();

        StringS  cap_name;

        local_result = SetupPhase();
        test_result = DLOG.AccumulateResults(test_result, local_result);


        for (j = 0; j < IterEnablePatt.GetSize(); j++)
        {
            PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
            if (pattern_setup.Valid()) pattern_setup.SetActivePins(GetPins[j]);

            cap_name = "CAP_" + GetPins[j].GetName();
// cout << "cap_name =" << cap_name << endl;
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineParallelCapture(GetPins[j], cap_name, Cap_Size);
            DIGITAL.StartCapture(cap_name);
            DIGITAL.StartPattern(TestPatterns[j], DigitalBurstModes(DIGITAL_EXEC_TO_END));
            DIGITAL.WaitForCapture(cap_name);
  
            UnsignedM1D  cap_wave;
            UnsignedM1D  sim_wave(Cap_Size);
            sim_wave = 1;
            DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
            if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )
            {
                StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
                RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"Counter_Output","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns[j]);
            }


            if (Log_Disp_SW)
            {
                cout << endl;
                cout << "*** Pat = " << TestPatterns[j] << " GetData:" << GetPins[j] << " ***" << endl;
            }

            site_iter       = SavedSites.Begin();

            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                Get_Counter_Data[*site_iter][j] = 0;
                int  num_data = cap_wave[*site_iter].GetSize();
                for (i = 0; i < num_data; i++)
                {
                    if ( cap_wave[*site_iter][i] == 0x1) Get_Counter_Data[*site_iter][j] += 1 << i;
                }
                Judge_Counter_Data[*site_iter] =  Get_Counter_Data[*site_iter][j];
            }

            local_result = DLOG.Value(Judge_Counter_Data,Counter_LowLimit, Counter_HighLimit,UTL_VOID, UTL_VOID, 
                                   FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
            test_result = DLOG.AccumulateResults(test_result, local_result);
            
            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                if (test_result[*site_iter] == TM_PASS )
                {
                    Disdut1[*site_iter] = true; 
                    if (Log_Disp_SW)
                    {
                        cout << endl;
                        cout << resetiosflags(ios::hex);
                        cout << site_iter << ":PASS !(";
                        if (Judge_Counter_Data[*site_iter] == 0) cout << "0x";
                        cout << hex << showbase << Judge_Counter_Data[*site_iter] << ")";
                    }
                }
                else
                {
                    Disdut1[*site_iter] = false;
                    if (Log_Disp_SW)
                    {
                        cout << endl;
                        cout << resetiosflags(ios::hex);
                        cout << site_iter << ":FAIL !(";
                        if (Judge_Counter_Data[*site_iter] == 0) cout << "0x";
                        cout << hex << showbase << Judge_Counter_Data[*site_iter] << ")";
                    }
                } 
            }

            FailSiteCount  = SavedSites.DisableFailingSites(Disdut1);
            RunTime.SetActiveSites(SavedSites);

        }

        for (j=0;j< IterEnable.GetSize();j++)
        {
            if (Log_Disp_SW)
            {
                cout << endl;
                cout << resetiosflags(ios::hex);
                cout << "*** Pat = " << TestPatterns[j] << " Diff : " << Diff_Judge_Ex1[j] << "-" << Diff_Judge_Ex2[j] << " ***" << endl;
            }

            site_iter       = SavedSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                Res_diff_Data[*site_iter] = Get_Counter_Data[*site_iter][Diff_Judge_Ex1[j]-1] - Get_Counter_Data[*site_iter][Diff_Judge_Ex2[j]-1];
            }

            local_result = DLOG.Value(Res_diff_Data, Diff_Judge_LowLimit[j], Diff_Judge_HighLimit[j],UTL_VOID, UTL_VOID, 
                                       FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS, !DisableDatalog);
            test_result = DLOG.AccumulateResults(test_result, local_result);

            for (site_iter.Begin(); !site_iter.End(); site_iter++)
            {
                if (test_result[*site_iter] == TM_PASS )
                {
                    Disdut2[*site_iter] = true; 
                    if (Log_Disp_SW)
                    {
                        cout << endl;
                        cout << resetiosflags(ios::hex);
                        cout << site_iter << ":PASS !(";
                        if (Res_diff_Data[*site_iter] == 0) cout << "0x";
                        cout << hex << showbase << Res_diff_Data[*site_iter] << ")";
                    }
                }
                else
                {
                    Disdut2[*site_iter] = false;
                    if (Log_Disp_SW)
                    {
                        cout << endl;
                        cout << resetiosflags(ios::hex);
                        cout << site_iter << ":FAIL !(";
                        if (Res_diff_Data[*site_iter] == 0) cout << "0x";
                        cout << hex << showbase << Res_diff_Data[*site_iter] << ")";
                    }
                } 
            }
            FailSiteCount  = SavedSites.DisableFailingSites(Disdut2);
            RunTime.SetActiveSites(SavedSites);
        }

        RunTime.SetActiveSites(ResetSites);

        if (CallAtEnd.Valid()) {
            if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                local_result = CallAtEnd.Execute().GetEnumM();
                test_result = DLOG.AccumulateResults(test_result, local_result);
            }
            else
                CallAtEnd.Execute();
        }

        PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
        if (restore_pattern_setup.Valid()) restore_pattern_setup.SetActivePins(UTL_VOID);

        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    TMResultM Counter_Output::SetupPhase()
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
//        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","Counter_Output","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","Counter_Output","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/");
        return (test_result);
    }

    BoolM Counter_Output::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

//      if (GetPins.GetNumPins() <= 0) {
//          error_message = "GetPins is not specified or is empty. A valid PinGroup is required.";
//          ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, GetPins);
//          param_check_status = false;
//      }
//      else {
//          if (!VerifyBasicTypes(GetPins, DIGITAL_PINS)) {
//              error_message = "GetPins pin type must be DIGITAL_PINS or NULL_PINS. ";
//              ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, GetPins);
//              param_check_status = false;
//          }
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

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
//      if (!pattern_setup.Valid() && TestPatterns.Length()) {
//          error_message = "PatternSetup is not valid. A valid PatternSetup object is required.";
//          ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//          param_check_status = false;
//      }
//      else {
//          pattern_setup.SetActivePins(GetPins);
//          if (TestPatterns.Length() > 0)
//              DIGITAL.TestPattern(TestPatterns, !DisablePatternDatalog, SimulatedTestResult);
//          else {
//              error_message = "TestPatterns is not valid or is empty. A valid pattern is required.";
//              ERR.ReportError(ERR_INVALID_OBJECT, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//              param_check_status = false;
//          }
//      }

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

        return param_check_status;
    }

    Counter_Output *Counter_Output::ParamPtr;

    TMResultM Counter_Output::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        return pattern_result;
    }

    Counter_Output::Counter_Output()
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

        AddInputParameter(Cap_Size, "Cap_Size");
        SetParameterAttribute("Cap_Size","parameter-group","Setup" );

        AddInputParameter(Counter_LowLimit, "Counter_LowLimit");
        SetParameterAttribute("Counter_LowLimit","parameter-group","Limit" );

        AddInputParameter(Counter_HighLimit, "Counter_HighLimit");
        SetParameterAttribute("Counter_HighLimit","parameter-group","Limit" );

        AddInputParameter(IterEnable,  "IterEnable",  "TRUE");
        SetParameterAttribute("IterEnable", "tooltip", "Enable execution of this row");
        text_field = "IterEnable - Set to TRUE to execute the object in this row. ";
        text_field += "A disabled row does not contribute to the result of the method. ";
        text_field += "The default value for this parameter is TRUE.";
        SetParameterAttribute("IterEnable", "description", text_field);
        SetParameterAttribute("IterEnable","parameter-group","Limit2" );

        AddInputParameter(Diff_Judge_Ex1, "Diff_Judge_Ex1");
        SetParameterAttribute("Diff_Judge_Ex1","parameter-group","Limit2" );

        AddInputParameter(Diff_Judge_Ex2, "Diff_Judge_Ex2");
        SetParameterAttribute("Diff_Judge_Ex2","parameter-group","Limit2" );

        AddInputParameter(Diff_Judge_LowLimit, "Diff_Judge_LowLimit");
        SetParameterAttribute("Diff_Judge_LowLimit","parameter-group","Limit2" );

        AddInputParameter(Diff_Judge_HighLimit, "Diff_Judge_HighLimit");
        SetParameterAttribute("Diff_Judge_HighLimit","parameter-group","Limit2" );

        AddInputParameter(IterEnablePatt,  "IterEnablePatt",  "TRUE");
        SetParameterAttribute("IterEnable", "tooltip", "Enable execution of this row");
        text_field = "IterEnable - Set to TRUE to execute the object in this row. ";
        text_field += "A disabled row does not contribute to the result of the method. ";
        text_field += "The default value for this parameter is TRUE.";
        SetParameterAttribute("IterEnablePatt", "description", text_field);
        SetParameterAttribute("IterEnablePatt","parameter-group","Patterns" );

        AddInputParameter(TestPatterns, "TestPatterns");
        SetParameterAttribute("TestPatterns", "tooltip", "Test Pattern or PatternBurst to be executed");
        text_field = "TestPatterns - String expression specifying the Test Pattern or PatternBurst to ";
        text_field += "be executed. The Pattern or PatternBurst must exist in the PatternSetup or ";
        text_field += "PatternSequence object specified in the test object Entry Objects fields.";
        SetParameterAttribute("TestPatterns", "description", text_field);
        SetParameterAttribute("TestPatterns","parameter-group","Patterns" );

        AddInputParameter(GetPins, "GetPins");
        SetParameterAttribute("GetPins", "tooltip", "Pin expression listing pins to be tested");
        text_field = "GetPins - A required pin expression that contains the list of pins ";
        text_field += "to be measured or tested by this test method.<br>";
        text_field += "The only allowed pin type DIGITAL_PINS.";
        SetParameterAttribute("GetPins", "description", text_field);
        SetParameterAttribute("GetPins","parameter-group","Patterns" );

//        AddInputParameter(MinorID, "MinorID");
//        text_field = "Minor ID used in datalog test ID calculation.";
//        SetParameterAttribute("MinorID", "tooltip", text_field);
//        text_field = "MinorID - integer expression added to the test object major ID to calculate the ";
//        text_field += "datalog test ID. The value specified has additional functionality as shown ";
//        text_field += "in the following table:";
//        text_field += "<table border=1><tr><td><b>MinorID</b></td><td><b>Effect</b></td></tr>";
//        text_field += "<tr><td>(empty)</td><td>System algorithm used to set the minor ID for all pins datalogged</td></tr>";
//        text_field += "<tr><td>integer</td><td>Value used as the minor ID for all pins datalogged</td></tr>";
//        text_field += "<tr><td>-integer</td><td>Ones compliment of the value is used as the starting minor ID, ";
//        text_field += "with each pin's datalogged minor ID incremented by one from the previous pin</td></tr></table>";
//        SetParameterAttribute("MinorID", "description", text_field);
//        SetParameterAttribute("MinorID", "needs-minor-id-init", "");
//        SetParameterAttribute("MinorID","parameter-group","Patterns" );
//        SetParameterAttribute("MinorID", "display-if", "(NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

//        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
//        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");
//        text_field = "Disables datalog output when set to TRUE";
//        SetParameterAttribute("DisablePatternDatalog", "tooltip", text_field);
//        text_field = "DisablePatternDatalog - Boolean expression that suppresses datalog generation ";
//        text_field += "if set to TRUE. The default value for this parameter is FALSE.";
//        SetParameterAttribute("DisablePatternDatalog", "description", text_field);
//        SetParameterAttribute("DisablePatternDatalog","parameter-group","Patterns" );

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

