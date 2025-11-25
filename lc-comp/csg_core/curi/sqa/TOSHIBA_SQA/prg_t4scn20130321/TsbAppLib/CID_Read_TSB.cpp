// *************************************************************************************
//  Module      : CID_Read_TSB.cpp
//  Description : Functional test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "CID_Read_TSB.h"

namespace TSB 
{
    TMFAMILY_CLASS(TSB::CID_Read_TSB)

    TM_RETURN CID_Read_TSB::Execute()
    {
        return (CID_Read_TSB::Execute(0));
    }

    TM_RETURN CID_Read_TSB::Execute(IntS phase)
    {
        StringS   error_message;
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;
        StringM   CID_rd_data;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        IntS Cap_Size; 
        if (( Device_Type == Type_96bitA) ||  ( Device_Type == Type_96bitB)) Cap_Size = 96;
        else                                                                 Cap_Size = 64;

 //     cout << Cap_Size << " / " << CID_Address.GetSize() << " / " << GetPins.GetNumPins() << endl;
        CidAddr_chk(Cap_Size, CID_Address.GetSize(), GetPins.GetNumPins());

        StringS  cap_name = "CAP";

DIGITAL.ClearAllCaptures();
        local_result = SetupPhase();
        test_result = DLOG.AccumulateResults(test_result, local_result);
        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        if (pattern_setup.Valid()) pattern_setup.SetActivePins(GetPins);

        DIGITAL.DefineParallelCapture(GetPins, cap_name, Cap_Size);
        DIGITAL.StartCapture(cap_name);
        DIGITAL.StartPattern(TestPatterns, DigitalBurstModes(DIGITAL_EXEC_TO_END));
        DIGITAL.WaitForCapture(cap_name);
  
        UnsignedM1D  cap_wave;
        UnsignedM1D  sim_wave(Cap_Size);
        sim_wave = 1;
        DIGITAL.ReadCapture(cap_name,cap_wave, sim_wave);
        if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"CID_Read_TSB","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        }


        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); site_iter++) {

            cout << "Site       : " << site_iter << endl;

            int  num_data = cap_wave[*site_iter].GetSize();
            for (int i = 0; i < num_data; i++) {
//              cout << cap_wave[*site_iter][CID_Address[i]];
                if ( cap_wave[*site_iter][CID_Address[i]] == 1) CID_rd_data[*site_iter] = "1" + CID_rd_data[*site_iter];
                else                                            CID_rd_data[*site_iter] = "0" + CID_rd_data[*site_iter];
            }
//          cout << endl ;

            printCID(CID_rd_data[*site_iter]);


////                    if (ExecuteSitesSerially)  RunTime.SetActiveSites(site_iter.GetValue());
//                    local_result = SetupPhase();
//                    test_result = DLOG.AccumulateResults(test_result, local_result);
//                    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
//                    if (pattern_setup.Valid()) pattern_setup.SetActivePins(GetPins);
//                    DIGITAL.StartPattern(TestPatterns, !DisablePatternDatalog);
//                    local_result = TestPhase();
//                    test_result = DLOG.AccumulateResults(test_result, local_result);
////                  if (!ExecuteSitesSerially)  break;
        }
//                    local_result = SetupPhase();
//                    test_result = DLOG.AccumulateResults(test_result, local_result);
                      local_result = TM_PASS;
                      test_result = TM_PASS;
//                    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
//                    if (pattern_setup.Valid()) pattern_setup.SetActivePins(GetPins);
//                    DIGITAL.StartPattern(TestPatterns, !DisablePatternDatalog);
//                    local_result = TestPhase();

//              if (ExecuteSitesSerially) RunTime.SetActiveSites(SavedSites);
        PatternSetup restore_pattern_setup = RunTime.GetActivePatternSetup();
        if (restore_pattern_setup.Valid()) restore_pattern_setup.SetActivePins(UTL_VOID);
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    TMResultM CID_Read_TSB::SetupPhase()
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
        RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup","CID_Read_TSB","",UTL_VOID)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        return (test_result);
    }

    TMResultM CID_Read_TSB::TestPhase()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;

        test_result = DIGITAL.WaitForPatternResult(SimulatedTestResult);
        if (!DisablePatternDatalog) {
            DLOG.Functional(GetPins, test_result, UTL_VOID, FailBin.Valid() ? FailBin.GetName() : UTL_VOID, UTL_VOID, MinorID, ER_PASS);
        }
        SetParamPtr();
        CallbackFunction callback(Callback);
        if ( (RunTime.BreakpointActive("OnFail") && test_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest") )  {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,"CID_Read_TSB","pattern",test_result)+RunTime.GetActivePatternSetup().GetName()+"/"+TestPatterns);
        }
        if (CharacterizationObject.Valid() && CharacterizationEnable) {
            run_time_characterization = true;
            CharacterizationObject.Execute();
            run_time_characterization = false;
        }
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

    BoolM CID_Read_TSB::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status = true;

//        if (TestMode != SETUP_AND_EXECUTE) {
//            error_message = "TestMode only supports SETUP_AND_EXECUTE at the present time.";
//            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestMode, NO_SITES, UTL_VOID);
//            param_check_status = false;
//        }

        if (GetPins.GetNumPins() <= 0) {
            error_message = "GetPins is not specified or is empty. A valid PinGroup is required.";
            ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, GetPins);
            param_check_status = false;
        }
        else {
            if (!VerifyBasicTypes(GetPins, DIGITAL_PINS)) {
                error_message = "GetPins pin type must be DIGITAL_PINS or NULL_PINS. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, GetPins);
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
            pattern_setup.SetActivePins(GetPins);
            if (TestPatterns.Length() > 0)
                DIGITAL.TestPattern(TestPatterns, !DisablePatternDatalog, SimulatedTestResult);
            else {
                error_message = "TestPatterns is not valid or is empty. A valid pattern is required.";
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

    void CID_Read_TSB::CidAddr_chk(IntS Cnum, IntS C_addr,IntS GPin)
    {
        StringS error_message;

        if ( Cnum != (C_addr*GPin) ) {
            error_message = "(GetPins<"+ GPin +"> x CID_Address<"+ C_addr +">) is NOT 96 bit.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
//          eFuseData_check_status = false;
        }

    }

    StringS CID_Read_TSB::decoderev(StringS val)
    {
        StringS ret   = "";
        StringS revid = val.Substring(95-2,2);
        ret = revid;
        return ret;
    }

    StringS CID_Read_TSB::decodeline(StringS val)
    {
        StringS ret = "";
        if ( val.Substring(95,1) == "1" ) ret = "300mm";
        else                              ret = "200mm";
        return ret;
    }

    StringS CID_Read_TSB::decodecr(StringS val)
    {
        StringS1D factory(10);
        factory[0] = "None, Error!";
        factory[1] = "Ooita";
        factory[2] = "Yokkaichi";
        factory[3] = "Iwashiba";
        factory[4] = "AMC";
        factory[5] = "ASPLA";
        factory[6] = "NSM";
        factory[7] = "SEC";
        factory[8] = "TSMC";
        factory[9] = "Toubu";
        IntS    i;
        IntS    id   = 0;
        StringS ret  = "";
        StringS crid = val.Substring(95-8,6);
        for ( i = 0; i < 6; i++ ) {
            if ( crid.Substring(i,1) == "1" ) id |= (1<<(5-i));
        }
        if      (id == 33)              ret = factory[9];
        else if ((id > 8) || (id == 0)) ret = factory[0];
        else                            ret = factory[id];
        return ret;
    }

    StringS CID_Read_TSB::decodelot(StringS val)
    {
        IntS i;
        IntS j;
        IntS LotChr;
        StringS ret="";
        StringS tmp="";
        StringS1D asc_code(64);

        asc_code[0]  = " ";  asc_code[1]  = "!"; asc_code[2]  = "\""; asc_code[3]  = "#";
        asc_code[4]  = "$";  asc_code[5]  = "%"; asc_code[6]  = "&"; asc_code[7]  = "'";
        asc_code[8]  = "(";  asc_code[9]  = ")"; asc_code[10] = "*"; asc_code[11] = "+";
        asc_code[12] = ",";  asc_code[13] = "-"; asc_code[14] = "."; asc_code[15] = "/";
        asc_code[16] = "0";  asc_code[17] = "1"; asc_code[18] = "2"; asc_code[19] = "3";
        asc_code[20] = "4";  asc_code[21] = "5"; asc_code[22] = "6"; asc_code[23] = "7";
        asc_code[24] = "8";  asc_code[25] = "9"; asc_code[26] = ":"; asc_code[27] = ";";
        asc_code[28] = "<";  asc_code[29] = "="; asc_code[30] = ">"; asc_code[31] = "?";
        asc_code[32] = "@";  asc_code[33] = "A"; asc_code[34] = "B"; asc_code[35] = "C";
        asc_code[36] = "D";  asc_code[37] = "E"; asc_code[38] = "F"; asc_code[39] = "G";
        asc_code[40] = "H";  asc_code[41] = "I"; asc_code[42] = "J"; asc_code[43] = "K";
        asc_code[44] = "L";  asc_code[45] = "M"; asc_code[46] = "N"; asc_code[47] = "O";
        asc_code[48] = "P";  asc_code[49] = "Q"; asc_code[50] = "R"; asc_code[51] = "S";
        asc_code[52] = "T";  asc_code[53] = "U"; asc_code[54] = "V"; asc_code[55] = "W";
        asc_code[56] = "X";  asc_code[57] = "Y"; asc_code[58] = "Z"; asc_code[59] = "[";
        asc_code[60] = "\\"; asc_code[61] = "]"; asc_code[62] = "^"; asc_code[63] = "~";

        for (j=LotNo_Chr-1; j>=0; j--) {
            IntS id       = 0;
            StringS lotid = val.Substring((95-62+6*j),6);

            for (i=0; i<6; i++) { if (lotid.Substring(i,1)=="1") id |= (1<<(5-i)); }
            if ( id < 64 ) tmp = asc_code[id];
            else tmp=asc_code[0];
            ret += tmp;
        }
        return ret;
    }

    IntS CID_Read_TSB::decodewaf(StringS val)
    {
        IntS    i;
        IntS    id    = 0;
        IntS    ret   = 0;
        StringS wafid = val.Substring(95-67,5);
        for ( i = 0; i < 5; i++ ) { if ( wafid.Substring(i,1) == "1" ) id |= (1<<(4-i)); }
        ret    = id;
        return ret;
    }

    IntS CID_Read_TSB::decodexax(StringS val)
    {
        IntS i;
        IntS id  = 0;
        IntS ret = 0;
        StringS xaxid = val.Substring(95-75,8);
        for ( i = 0; i < 8; i++ ) { if ( xaxid.Substring(i,1) == "1" ) id |= (1<<(7-i)); }
        ret = id;
        return ret;
    }

    IntS CID_Read_TSB::decodeyax(StringS val )
    {
        IntS    i;
        IntS    id  = 0;
        IntS    ret = 0;
        StringS yaxid=val.Substring(95-83,8);
        for ( i = 0; i < 8; i++ ) { if ( yaxid.Substring(i,1) == "1" ) id |= (1<<(7-i)); }
        ret = id;
        return ret;
    }

    StringS CID_Read_TSB::decodefree(StringS val)
    {
        StringS ret    = "";
        StringS freeid = val.Substring(95-87,4);
        ret            = freeid;
        return ret;
    }

    StringS CID_Read_TSB::decodecrc(StringS val )
    {
        StringS ret   = "";
        StringS crcid = val.Substring(95-95,8);
        ret           = crcid;
        return ret;
    }

    void CID_Read_TSB::printCID(StringS CidRDData)
    {
        if (( Device_Type == Type_96bitA) ||  ( Device_Type == Type_96bitB)) {

            cout << resetiosflags(ios::hex);
            cout << "TYPE       : 96bitA"                    << endl;
            cout << "REV_NO     : " << decoderev(CidRDData)  << endl;
            cout << "LINE       : " << decodeline(CidRDData) << endl;
            cout << "CR_FACTORY : " << decodecr(CidRDData)   << endl;
            cout << "LOT_NO     : " << decodelot(CidRDData)  << endl;
            cout << "WAF_NO     : " << decodewaf(CidRDData)  << endl;
            cout << "X-LOC      : " << decodexax(CidRDData)  << endl;
            cout << "Y-LOC      : " << decodeyax(CidRDData)  << endl;
            cout << "FREE       : " << decodefree(CidRDData) << endl;
            cout << "CRC        : " << decodecrc(CidRDData)  << endl;
            cout << "BIN CODE   : " << CidRDData             << endl;
        }

    }

    CID_Read_TSB *CID_Read_TSB::ParamPtr;

    TMResultM CID_Read_TSB::Callback()
    {
        TMResultM pattern_result = TM_NOTEST;
        PatternSetup setup = RunTime.GetActivePatternSetup();
        if (setup.Valid()) {
            pattern_result = DIGITAL.TestPattern(ParamPtr->TestPatterns, !ParamPtr->run_time_characterization, ParamPtr->SimulatedTestResult);
            if (!ParamPtr->run_time_characterization)
                DLOG.Functional(ParamPtr->GetPins, pattern_result, UTL_VOID, UTL_VOID, UTL_VOID, 
                                ParamPtr->MinorID, ER_PASS);
        }
        return pattern_result;
    }

    CID_Read_TSB::CID_Read_TSB()
    {
        StringS text_field;

        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
        text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs","parameter-group","Display" );

//      AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
//      SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
//      text_field = "Executes sites serially when set to TRUE";
//      SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
//      text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
//      text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
//      text_field += "for this parameter is FALSE.";
//      SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
//      SetParameterAttribute("ExecuteSitesSerially","parameter-group","Execution" );

        AddInputParameter(Device_Type, "Device_Type","ChipID_DeviceType:Type_96bitA");
        SetParameterAttribute("Device_Type","parameter-group","CID_Setup" );

        AddInputParameter(Test_Mode, "Test_Mode","ChipID_TestMode:Display_Only");
        SetParameterAttribute("Test_Mode","parameter-group","CID_Setup" );

        AddInputParameter(Line, "Line","ChipID_Line:Line_300mm");
        SetParameterAttribute("Line","parameter-group","CID_Setup" );

        AddInputParameter(Revision, "Revision","ChipID_Revision:Rev_00");
        SetParameterAttribute("Revision","parameter-group","CID_Setup" );

        AddInputParameter(CR_Factory, "CR_Factory","ChipID_CR:TSMC");
        SetParameterAttribute("CR_Factory","parameter-group","CID_Setup" );

        AddInputParameter(Free_Bit, "Free_Bit");
        SetParameterAttribute("Free_Bit","parameter-group","CID_Setup" );

        AddInputParameter(LotNo_Chr, "LotNo_Chr");
        SetParameterAttribute("LotNo_Chr","parameter-group","CID_Setup" );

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

        AddInputParameter(CID_Address, "CID_Address");
        SetParameterAttribute("CID_Address","parameter-group","Patterns" );


//        AddInputParameter(TestMode, "TestMode", "FUNC_MODE_ENUM:SETUP_AND_EXECUTE");
//        SetParameterAttribute("TestMode", "tooltip", "Selects test execution mode");
//        text_field = "TestMode - FUNC_MODE_ENUM expression selects test execution mode.<br>";
//        text_field += "Available modes are:";
//        text_field += "<table border=1><tr><td><b>Mode</b></td><td><b>Action</b></td></tr>";
//        text_field += "<tr><td>SETUP **</td><td>Prepares a functional pattern for execution</td></tr>"; 
//        text_field += "<tr><td>EXECUTE **</td><td>Executes a previously setup functional pattern</td></tr>";
//        text_field += "<tr><td>SETUP_AND_EXECUTE</td><td>Prepares the functional pattern and executes it</td></tr></table>";
//        text_field += "** - Mode not currently supported<br>";
//        text_field += "The default value for this parameter is SETUP_AND_EXECUTE.";
//        SetParameterAttribute("TestMode", "description", text_field);
//        SetParameterAttribute("TestMode","parameter-group","Patterns" );
//        SetParameterAttribute("TestMode", "display-if", "(NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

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
        SetParameterAttribute("MinorID", "display-if", "(NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");

        AddInputParameter(DisablePatternDatalog, "DisablePatternDatalog", "FALSE");
        SetParameterAttribute("DisablePatternDatalog", "display-if", "..ShowAdditionalArgs AND (NumPins(..GetPins)>0) AND (strcmp(..TestPatterns,'')!=0)");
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

