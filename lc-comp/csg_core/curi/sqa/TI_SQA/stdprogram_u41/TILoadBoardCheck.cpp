
// *************************************************************************************
//  Module      : TILoadBoardCheck.cpp
//  Description : 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "TILoadBoardCheck.h"

TMFAMILY_CLASS(TILoadBoardCheck)

BoolM TILoadBoardCheck::Initialize()
{
    BoolM init_status(true);
   
    return (init_status);
}

TM_RETURN TILoadBoardCheck::Execute()
{
    char Temp1[10] = "", Temp2[10] = "";
    TMResultM test_result  = TM_PASS;
    
    if (RunTime.ResetPressed()) {
        SetResult(test_result);
        return TM_HAS_RESULT;
    }

    if (RunTime.ConnectedToTester()) {
        BoardInfoStruct BoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
	IO.Print(IO.Stdout,"---->Read of DUT Board EEPROM Information\n");
	IO.Print(IO.Stdout,"PartNumber:%3u-%4u\n Variation:%u\n Revision:%2s\n SerialNumber:%s\n Date:%s\n",BoardInfo.Prefix, BoardInfo.PartNumber, BoardInfo.Variation, BoardInfo.Revision, BoardInfo.SerialNumber, BoardInfo.Date);
        Part_Number = BoardInfo.PartNumber;
        Variation = BoardInfo.Variation;
        Revision = BoardInfo.Revision;
        Programmed_Date = BoardInfo.Date;
        strcpy (Temp1, BoardInfo.SerialNumber);
        int len = strlen(Temp1);
        int ctr = 0;
        for (int idx = 0; idx<len; idx++) {
            if (Temp1[idx] > 33) {
                if (ctr < 7) Temp2[ctr] = Temp1[idx];
                ctr = ctr + 1;
            }
        }
        Temp2[ctr] = '\0';
        Serial_Number = Temp2;
        if (Serial_Number_Spec != "")
             if (Serial_Number_Spec != Serial_Number)
                 test_result = TM_FAIL;
        if (Part_Number_Spec != UTL_VOID)
             if (Part_Number_Spec != Part_Number)
                 test_result = TM_FAIL;
        if (Revision_Spec != "")
            if (Revision_Spec != Revision)
                test_result = TM_FAIL;
        if (Variation_Spec != UTL_VOID)
             if (Variation_Spec != Variation)
                 test_result = TM_FAIL;
    }

    SetResult(test_result);
    return TM_HAS_RESULT;
}

BoolM TILoadBoardCheck::ParamCheck()
{
    StringS error_message;
    BoolM param_check_status = true;

    if (strlen(Serial_Number_Spec) > 7) {
        error_message = "Serial_Number_Spec must be 7 chars or less.";
        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Serial_Number_Spec, NO_SITES, UTL_VOID);
        param_check_status = false;
    }
    
    if (strlen(Revision_Spec) > 2) {
        error_message = "Serial_Number_Spec must be 2 chars or less.";
        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Revision_Spec, NO_SITES, UTL_VOID);
        param_check_status = false;
    }
    
    if (Variation_Spec != 2147483630) {
        if ((Variation_Spec < 0) or (Variation_Spec > 99)) {
            error_message = "Varaition_Spec must be positive and less than 99.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Variation_Spec, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
    }
    
    if (Part_Number_Spec != 2147483630) {
        if ((Part_Number_Spec < 0) or (Part_Number_Spec > 65535)) {
            error_message = "Part_Number_Spec must be positive and less than 99.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Part_Number_Spec, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
    }

    return param_check_status;
}

TILoadBoardCheck::TILoadBoardCheck()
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

    AddInputParameter(Serial_Number_Spec, "Serial_Number_Spec");
    text_field = "Serial_Number (string) checked against the value read from the EEPROM.";
    SetParameterAttribute("Serial_Number_Spec", "tooltip", text_field);
    text_field = "Serial_Number (string) checked against the value read from the EEPROM ";
    text_field += "if left blank, this check is not performed but the value is reported ";
    SetParameterAttribute("Serial_Number_Spec", "description", text_field);

    AddInputParameter(Revision_Spec, "Revision_Spec");
    text_field = "Revision (string) checked against the value read from the EEPROM.";
    SetParameterAttribute("Revision_Spec", "tooltip", text_field);
    text_field = "Revision (string) checked against the value read from the EEPROM ";
    text_field += "if left blank, this check is not performed but the value is reported ";
    SetParameterAttribute("Revision_Spec", "description", text_field);

    AddInputParameter(Part_Number_Spec, "Part_Number_Spec");
    text_field = "Part_Number (unsigned int) checked against the value read from the EEPROM.";
    SetParameterAttribute("Part_Number_Spec", "tooltip", text_field);
    text_field = "Part_Number (unsigned int) checked against the value read from the EEPROM ";
    text_field += "if left blank, this check is not performed but the value is reported ";
    SetParameterAttribute("Part_Number_Spec", "description", text_field);

    AddInputParameter(Variation_Spec, "Variation_Spec");
    text_field = "Part_Number (unsigned int) checked against the value read from the EEPROM.";
    SetParameterAttribute("Variation_Spec", "tooltip", text_field);
    text_field = "Part_Number (unsigned int) checked against the value read from the EEPROM ";
    text_field += "if left blank, this check is not performed but the value is reported ";
    SetParameterAttribute("Variation_Spec", "description", text_field);
     
    AddOutputParameter(Serial_Number, "Serial_Number");
    text_field = "Value of Serial_Number field read from the Load Board EEPROM.";
    SetParameterAttribute("Serial_Number", "tooltip", text_field);
    text_field = "Value of Serial_Number field read from the Load Board EEPROM ";
    SetParameterAttribute("Serial_Number", "description", text_field);

    AddOutputParameter(Revision, "Revision");
    text_field = "Value of Revision field read from the Load Board EEPROM.";
    SetParameterAttribute("Revision", "tooltip", text_field);
    text_field = "Value of Revision field read from the Load Board EEPROM ";
    SetParameterAttribute("Revision", "description", text_field);

    AddOutputParameter(Programmed_Date, "Programmed_Date");
    text_field = "Value of date when EEPROM was last modified in DD-MM-YYYY format.";
    SetParameterAttribute("Programmed_Date", "tooltip", text_field);
    text_field = "Value of date when EEPROM was last modified in DD-MM-YYYY format ";
    SetParameterAttribute("Programmed_Date", "description", text_field);

    AddOutputParameter(Part_Number, "Part_Number");
    text_field = "Value of Part_Number field read from the Load Board EEPROM.";
    SetParameterAttribute("Part_Number", "tooltip", text_field);
    text_field = "Value of Part_Number field read from the Load Board EEPROM ";
    SetParameterAttribute("Part_Number", "description", text_field);

    AddOutputParameter(Variation, "Variation");
    text_field = "Value of Variation field read from the Load Board EEPROM.";
    SetParameterAttribute("Variation", "tooltip", text_field);
    text_field = "Value of Variation field read from the Load Board EEPROM ";
    SetParameterAttribute("Variation", "description", text_field);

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



