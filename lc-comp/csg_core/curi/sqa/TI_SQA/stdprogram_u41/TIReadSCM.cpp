
// *************************************************************************************
//  Module      : TIReadSCM.cpp
//  Description : 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "TIReadSCM.h"

TMFAMILY_CLASS(TIReadSCM)

BoolM TIReadSCM::Initialize()
{
    BoolM init_status(true);
   
    return (init_status);
}

TM_RETURN TIReadSCM::Execute()
{
    bool tresult;
    TMResultM test_result  = TM_PASS;
    
    if (RunTime.ResetPressed()) {
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    if (RunTime.ConnectedToTester()) {
#if defined (UOP)
        BoardInfoStruct BoardInfo; // = SYS.ReadDutBoardInfo(DUT_BOARD_AUX1);
#else
        BoardInfoStruct BoardInfo = SYS.ReadSocketAdapterInfo(SOCKET_ADAPTER_SCM);
#endif
        if (BoardInfo.PartNumber = 1048)
            Board_Type = "BAPS";
        else if (BoardInfo.PartNumber = 1047)
            Board_Type = "RASP";
        else if (BoardInfo.PartNumber = 1055)
            Board_Type = "HPEX-HFi";
        else if (BoardInfo.PartNumber = 3230)
            Board_Type = "EX-HFi";
        else
            Board_Type = "UNSUPPORTED_ADAPTER";

        Part_Number = BoardInfo.PartNumber + "-" + BoardInfo.Variation + "\0";
        SCM_PartNumber = BoardInfo.PartNumber + "\0";
        SCM_Variation = BoardInfo.Variation + "\0";
        SCM_Revision = BoardInfo.Revision;
        SCM_SerialNumber = BoardInfo.SerialNumber;
 
        if ((FirstSCM != "") || (SecondSCM != "") || (ThirdSCM != "")) {
            if (Inclusive) {
                tresult = false;
                if (FirstSCM == Board_Type)
                    tresult = true;
                else if (SecondSCM == Board_Type)
                    tresult = true;
                else if (ThirdSCM == Board_Type)
                    tresult = true;
                if (!tresult) {
                    std::cout << " " << std::endl;
                    std::cout << " " << "SCM Warning : Tester SCM is " << Board_Type << " expected SCM " << FirstSCM << " " << SecondSCM << " " << ThirdSCM << std::endl;
                }
            } else {
                tresult = true;
                if (FirstSCM != Board_Type)
                    tresult = false;
                else if (SecondSCM != Board_Type)
                    tresult = false;
                else if (ThirdSCM != Board_Type)
                  tresult = false;
                if (!tresult) {
                    std::cout << " " << std::endl;
                    std::cout << "SCM Warning : Tester SCM is " << Board_Type << " expecting SCM other than " << FirstSCM << " " << SecondSCM << " " << ThirdSCM << std::endl;
                }
            }
        } else tresult = true;

        if (!tresult)
            test_result = TM_FAIL;
    }

    SetResult(test_result);
    return TM_HAS_RESULT;
}

BoolM TIReadSCM::ParamCheck()
{
    StringS error_message;
    BoolM param_check_status = true;

    return param_check_status;
}

TIReadSCM::TIReadSCM()
{
    StringS text_field;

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

    AddInputParameter(FirstSCM, "FirstSCM");

    AddInputParameter(SecondSCM, "SecondSCM");

    AddInputParameter(ThirdSCM, "ThirdSCM");

    AddInputParameter(Inclusive, "Inclusive", "true");

    AddOutputParameter(Board_Type, "Board_Type");

    AddOutputParameter(Part_Number, "Part_Number");

    AddOutputParameter(SCM_PartNumber, "SCM_PartNumber");

    AddOutputParameter(SCM_Variation, "SCM_Variation");

    AddOutputParameter(SCM_Revision, "SCM_Revision");

    AddOutputParameter(SCM_SerialNumber, "SCM_SerialNumber");

    AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
    text_field = "Displays additional method arguments when set to TRUE";
    SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
    text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
    text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
    SetParameterAttribute("ShowAdditionalArgs", "description", text_field);

    AddInputParameter(DisableDatalog, "DisableDatalog", "FALSE");
    SetParameterAttribute("DisableDatalog", "display-if", "..ShowAdditionalArgs");
    text_field = "Disables datalog output when set to TRUE";
    SetParameterAttribute("DisableDatalog", "tooltip", text_field);
    text_field = "DisableDatalog - Boolean expression that suppresses datalog generation ";
    text_field += "if set to TRUE. The default value for this parameter is FALSE.";
    SetParameterAttribute("DisableDatalog", "description", text_field);

    AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
    SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
    text_field = "Test result expression returned in simulation mode";
    SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
    text_field = "SimulatedTestResult - If SimulatedPerPinMeasurements is empty, the ";
    text_field += "the SimulatedTestResult value will be returned as the block test ";
    text_field += "result in simulation mode. The default value for this parameter is TM_PASS.";
    SetParameterAttribute("SimulatedTestResult", "description", text_field);
}



