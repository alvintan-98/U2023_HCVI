// *************************************************************************************
//  Module      : BoardIDTest.cpp
//  Description : Board ID test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "BoardIDTest.h"
namespace LTXC
{
    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(LTXC::BoardIDTest)

    TM_RETURN BoardIDTest::Execute()
    {
        OwnershipContext oc(OwnershipResourceEEPROM);
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result  = TM_NOTEST;
        SITE IDSite;
        TMResultM IDSiteResult = TM_NOTEST;
        IntS dummy_result = 0;            // used when testing string values, pass is 0
        BoolS done_once = false;          // do the read and datalog of DUT board only once

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();

        for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
 
            if (ExecuteSitesSerially)
                RunTime.SetActiveSites(site_iter.GetValue());

            if (LevelsSetup.Valid())
                LevelsSetup.Execute();
                    
            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterSetup.Execute();
            }

            if (! done_once) {
                UnsignedS tested_value = UTL_VOID;
                StringS tested_str = UTL_VOID;

                IntS TestID = MinorID;

                if (!ExecuteSitesSerially)
                    RunTime.SetActiveSites(site_iter.GetValue());

                BoardInfoStruct dut_board_data = SYS.ReadDUTBoardInfo(IDSelect);
                
                // Enable for part number also enables prefix
                Fields[PREFIX].Enable = Fields[PART_NUMBER].Enable;
                
                // for each enabled field, check the values found
                for (RWEnumS1DIter<BOARD_ID_PARAMETER_ENUM> field = BoardIDFields.Begin(); !field.End(); ++field) {
                    if (Fields[*field].Enable) {
                        switch (*field) {
                            case PREFIX:        { tested_value = dut_board_data.Prefix; break; }
                            case PART_NUMBER:   { tested_value = dut_board_data.PartNumber; break; }
                            case VARIATION:     { tested_value = dut_board_data.Variation; break; }
                            case REVISION:      { tested_str = dut_board_data.Revision; break; }
                            case SERIAL_NUMBER: { tested_str = dut_board_data.SerialNumber; break; }
                            default:            { tested_str = UTL_VOID; break; }
                        }

                        switch (*field) {
                            case PREFIX: 
                            case PART_NUMBER: 
                            case VARIATION:   {
                                // these fields are numeric, can datalog directly
                                if (!RunTime.ConnectedToTester()) {
                                    if (TestLimitSource == USE_LOCAL_LIMITS) {
                                        if (Fields[*field].SimValue.Valid()) {
                                            tested_value = Fields[*field].SimValue;
                                        }
                                    }
                                    else {
                                        if (Fields[*field].LimitStructure.Valid() &&
                                            Fields[*field].LimitStructure.GetSimulateValue().Valid()) {
                                            if (Fields[*field].LimitStructure.GetSimulateValue().GetConfig() == SV_SCALAR_M) {
                                                UnsignedS tmp = Fields[*field].LimitStructure.GetSimulateValue().GetUnsignedM()[*site_iter];
                                                tested_value = tmp;
                                            }
                                            else {
                                                UnsignedS tmp = Fields[*field].LimitStructure.GetSimulateValue().GetUnsignedS();
                                                tested_value = tmp;
                                            }
                                        }
                                    }
                                }
                                Fields[*field].Found = tested_value;
                                if (TestLimitSource == USE_LIMIT_STRUCT) {
                                    UnsignedM TempValue(tested_value);
                                    local_result = DLOG.ValueLS(TempValue, Fields[*field].LimitStructure, !DisableDatalog);
                                }
                                else {
                                    StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
                                    local_result = DLOG.Value(tested_value, Fields[*field].LowLimit, Fields[*field].HighLimit, 
                                                          UTL_VOID, DUTBoardNames[IDSelect] + FieldNames[*field], 
                                                          FailBinName, UTL_VOID, TestID, ER_PASS, !DisableDatalog);
                                    TestID = UTL_VOID; // allow subsequent datalogs to auto-increment the minor id
                                }                 
                                break; 
                            }
                            case REVISION: 
                            case SERIAL_NUMBER:   { 
                                // These fields are strings, need to provide dummy value to datalog
                                dummy_result = 0; // start as passing value

                                if (!RunTime.ConnectedToTester() )
                                    tested_str = Fields[*field].SimValueStr;
                                
                                Fields[*field].FoundStr = tested_str;
                                StringS DlogComment = DUTBoardNames[IDSelect] + FieldNames[*field] ;
                                
                                // Check against limits
                                if (Fields[*field].DlogStrLowLimit.Valid()
                                    && (Fields[*field].LowLimitStr > tested_str))
                                        dummy_result = -2 ; // fail
                                        
                                if (Fields[*field].DlogStrHighLimit.Valid()
                                    && (Fields[*field].HighLimitStr < tested_str))
                                        ++dummy_result; // fail
                                StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);
                                local_result = DLOG.Value(dummy_result, Fields[*field].DlogStrLowLimit, Fields[*field].DlogStrHighLimit, UTL_VOID, DlogComment,
                                                    FailBinName, UTL_VOID, TestID, ER_PASS, !DisableDatalog);
                                TestID = UTL_VOID; // allow subsequent datalogs to auto-increment the minor id
                                break;
                            }
                            default:            { break; }
                        } // switch (*field)
                        // accumulate BoardID results for all enabled fields
                        IDSiteResult = DLOG.AccumulateResults(IDSiteResult, local_result);      
                    } // if field is enabled
                } // end for fields
                if (!ExecuteSitesSerially)
                    RunTime.SetActiveSites(SavedSites);
                IDSite = *site_iter;
                done_once = true;
            }// if done once
            // execute optional CallAtEnd function call
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAtEnd.Execute();
            }
            if (!ExecuteSitesSerially)
                break;
        } // end Site iteration
        
        if (ExecuteSitesSerially)
            RunTime.SetActiveSites(SavedSites);

        // Set BoardID result to be the same for all sites
        test_result = DLOG.AccumulateResults(test_result, IDSiteResult[IDSite]);
            
        if (!RunTime.ConnectedToTester() && ( ! GotValidSimMeas ))
            test_result = SimulatedTestResult;

        SetResult(test_result);
        return TM_HAS_RESULT;
    }


    BoolM BoardIDTest::ParamCheck()
    {
        StringS error_message;
        BoolM param_check_status(true);
        StringS FailBinName = (FailBin.Valid()) ? FailBin.GetName() : StringS(UTL_VOID);

        {
            OwnershipContext oc(OwnershipResourceEEPROM);
            BoardInfoStruct dut_board_data = SYS.ReadDUTBoardInfo(IDSelect);
        }
        
        if (TestLimitSource == USE_LIMIT_STRUCT) {
            for (RWEnumS1DIter<BOARD_ID_PARAMETER_ENUM> field = BoardIDFields.Begin(); !field.End(); ++field) {
                if (*field != REVISION && *field != SERIAL_NUMBER && Fields[*field].Enable) {
                    if ( !Fields[*field].LimitStructure.Valid()) {
                        error_message = "LimitStructure for" + FieldNames[*field];
                        error_message += " is not valid or is empty. A valid LimitStruct object is required when TestLimitSource = USE_LIMIT_STRUCT.";
                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, Fields[*field].LimitStructure, NO_SITES, UTL_VOID);
                        param_check_status = false;
                    }
                }
            }
        } else if (TestLimitSource == USE_LOCAL_LIMITS) {
            if ((FailBinName.Length()>0) && (!FailBin.Valid())) {
                error_message = "FailBin is not a valid Bin. " ;
                ERR.ReportError(ERR_INVALID_OBJECT,error_message,FailBin,NO_SITES,UTL_VOID);
            }
        } else {
            error_message = "TestLimitSource is not valid or is empty. A valid LIMITS_TYPE_ENUM is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TestLimitSource, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
       
        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterSetup, NO_SITES, UTL_VOID);
            param_check_status = false;
        }
 
        if (!IDSelect.Valid()) {
            error_message = "IDSelect is not valid or is empty. A valid DUTBoardIDPromS is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, IDSelect, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        for (RWEnumS1DIter<BOARD_ID_PARAMETER_ENUM> field = BoardIDFields.Begin(); !field.End(); ++field) {
            if (Fields[*field].Enable) {
                switch (*field) {
                    case REVISION: 
                    case SERIAL_NUMBER:   { 
                        // these fields are String
                        if (Fields[*field].LowLimitStr.Length() == 0) 
                            Fields[*field].DlogStrLowLimit = UTL_VOID;
                        else 
                            Fields[*field].DlogStrLowLimit = 0;
                       
                        if (Fields[*field].HighLimitStr.Length() == 0) 
                            Fields[*field].DlogStrHighLimit = UTL_VOID;
                        else 
                            Fields[*field].DlogStrHighLimit = 0;
                       
                        break; 
                    }
                    default:            { break; }
                } // switch (*field)
            } // if enabled
        } // end for

        if (!RunTime.ConnectedToTester()) {
            GotValidSimMeas = true; // stays true if all enabled fields have valid sim values
            for (RWEnumS1DIter<BOARD_ID_PARAMETER_ENUM> field = BoardIDFields.Begin(); !field.End(); ++field) {
                if (Fields[*field].Enable) {
                    switch (*field) {
                        case PREFIX: 
                        case PART_NUMBER: 
                        case VARIATION:   {
                            // these fields are numeric
                            if (TestLimitSource == USE_LOCAL_LIMITS) {
                                if (Fields[*field].SimValue == UTL_VOID) {
                                    GotValidSimMeas = false;
                                }
                            }
                            else {
                                if ( ! Fields[*field].LimitStructure.GetSimulateValue().Valid()) {
                                    GotValidSimMeas = false;
                                }
                            }
                            break; 
                        }
                        case REVISION: 
                        case SERIAL_NUMBER:   { 
                            // these fields are String
                            if (Fields[*field].SimValueStr.Length() == 0) 
                                GotValidSimMeas = false;
                            break; 
                        }
                        default:            { break; }
                    } // switch (*field)
                } // if enabled
            } // end for
        } // end if simulator

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAtEnd, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        if (!SimulatedTestResult.Valid()) {
            error_message = "SimulatedTestResult is not valid. A valid TM_RESULT is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulatedTestResult, NO_SITES, UTL_VOID);
            param_check_status = false;
        }

        return param_check_status;
    }

    BoardIDTest::BoardIDTest()
    : FieldNames(5),                                 // sizeof(BOARD_ID_PARAMETER_ENUM)
      BoardIDFields(5),                              // sizeof(BOARD_ID_PARAMETER_ENUM)
      DUTBoardNames(8)                               // sizeof(DUT_BOARD_IDPROM)
    {
        StringS text_field;

        BoardIDFields[0] = PREFIX;
        BoardIDFields[1] = PART_NUMBER;
        BoardIDFields[2] = VARIATION;
        BoardIDFields[3] = REVISION;
        BoardIDFields[4] = SERIAL_NUMBER;

        FieldNames[PREFIX] = " Part Number Prefix";
        FieldNames[PART_NUMBER] = " Part Number";
        FieldNames[VARIATION] = " Variation";
        FieldNames[REVISION] = " Revision";
        FieldNames[SERIAL_NUMBER] = " Serial Number";
        
        DUTBoardNames[DUT_BOARD_MAIN] = "MAIN DUT Board";
        DUTBoardNames[DUT_BOARD_AUX1] = "AUX1 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX2] = "AUX2 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX3] = "AUX3 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX4] = "AUX4 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX5] = "AUX5 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX6] = "AUX6 DUT Board";
        DUTBoardNames[DUT_BOARD_AUX7] = "AUX7 DUT Board";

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

        AddInputParameter(TestLimitSource, "TestLimitSource", "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
        text_field = "Selects the limits from a local definition or limit structure";
        SetParameterAttribute("TestLimitSource", "tooltip", text_field);
        text_field = "TestLimitSource - Selects the test limits from a local definition or ";
        text_field = "limit structure.<br>";
        text_field += "Available TestLimitSources are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>TestLimitSource</b></td></tr>";
        text_field += "<tr><td>USE_LOCAL_LIMITS</td><td>Uses the local test limits</td></tr>";
        text_field += "<tr><td>USE_LIMIT_STRUCT</td><td>Uses the limit structure for test</td></tr></table>";
        text_field += "The default value for this parameter is USE_LOCAL_LIMITS.";
        text_field += "<br><br>USE_LIMIT_STRUCT is not supported for the Revision nor Serial Number fields.";
        SetParameterAttribute("TestLimitSource", "description", text_field);
        SetParameterAttribute("TestLimitSource","parameter-group","Limits" );

        AddInputParameter(MinorID, "MinorID");
        SetParameterAttribute("MinorID", "display-if", "..SerialEnable OR ..RevisionEnable OR ..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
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

        AddInputParameter(FailBin, "FailBin");
        SetParameterAttribute("FailBin", "display-if", "..SerialEnable OR ..RevisionEnable OR ..TestLimitSource!=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
        text_field = "Bin to be used for datalogging.";
        SetParameterAttribute("FailBin", "tooltip", text_field);
        text_field = "FailBin - Bin object used to determine the bin for the test. ";
        text_field += "If this is empty then no bin will be passed to the datalog engine and ";
        text_field += "the user should implement binning another way.";
        SetParameterAttribute("FailBin", "description", text_field);
        SetParameterAttribute("FailBin", "parameter-group","Limits" );

        AddInputParameter(IDSelect, "IDSelect", "DUT_BOARD_IDPROM:DUT_BOARD_MAIN");
        text_field = "DUT Board IDProm selection.";
        SetParameterAttribute("IDSelect", "tooltip", text_field);
        text_field = "IDSelect - DUT_BOARD_IDPROM expression selecting the interface component ";
        text_field += "to be read from the EEPROM. Available components are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Component</b></td></tr>";
        text_field += "<tr><td>DUT_BOARD_MAIN</td><td>MAIN board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX1</td><td>AUX1 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX2</td><td>AUX2 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX3</td><td>AUX3 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX4</td><td>AUX4 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX5</td><td>AUX5 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX6</td><td>AUX6 board</td></tr>";
        text_field += "<tr><td>DUT_BOARD_AUX7</td><td>AUX7 board</td></tr></table>";
        SetParameterAttribute("IDSelect", "description", text_field);
        SetParameterAttribute("IDSelect","parameter-group","EEPROM" );

        AddInputParameter(Fields[PREFIX].Enable, "PartPrefixEnable", "TRUE");
        text_field = "Enable for check of part number";
        SetParameterAttribute("PartPrefixEnable", "tooltip", text_field);
        text_field = "PartPrefixEnable - An optional boolean expression to enable ";
        text_field += "check of the board part number prefix.";
        SetParameterAttribute("PartPrefixEnable", "description", text_field);
        SetParameterAttribute("PartPrefixEnable", "parameter-group", "Prefix");
 
        AddInputParameter(Fields[PREFIX].LowLimit, "PartPrefixLowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("PartPrefixLowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional UnsignedS  expression that specifies the low ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("PartPrefixLowLimit", "description", text_field);
        SetParameterAttribute("PartPrefixLowLimit", "parameter-group", "Prefix");
        SetParameterAttribute("PartPrefixLowLimit", "display-if", "..PartPrefixEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[PREFIX].HighLimit, "PartPrefixHighLimit");
        text_field = "High test limit";
        SetParameterAttribute("PartPrefixHighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional UnsignedS expression that specifies the high ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("PartPrefixHighLimit", "description", text_field);
        SetParameterAttribute("PartPrefixHighLimit", "parameter-group", "Prefix");
        SetParameterAttribute("PartPrefixHighLimit", "display-if", "..PartPrefixEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[PREFIX].LimitStructure, "PartPrefixLimitStruct");
        SetParameterAttribute("PartPrefixLimitStruct", "restrict-type", "LimitStruct");
        text_field = "LimitStructure - An optional limit structure that defines the test limits";
        SetParameterAttribute("PartPrefixLimitStruct", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("PartPrefixLimitStruct", "description", text_field);
        SetParameterAttribute("PartPrefixLimitStruct", "parameter-group", "Prefix");
        SetParameterAttribute("PartPrefixLimitStruct", "display-if", "..PartPrefixEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");

        AddOutputParameter(Fields[PREFIX].Found, "PartPrefixMeasurement");
        text_field = "Part Number Prefix found";
        SetParameterAttribute("PartPrefixMeasurement", "tooltip", text_field);
        text_field = "Measurement - value found from reading the hardware";
        SetParameterAttribute("PartPrefixMeasurement", "description", text_field);
        SetParameterAttribute("PartPrefixMeasurement", "parameter-group", "Prefix");
        SetParameterAttribute("PartPrefixMeasurement", "display-if", "..PartPrefixEnable AND ..ShowAdditionalArgs");

        AddInputParameter(Fields[PREFIX].SimValue, "PartPrefixSimulatedMeasurement");
        text_field = "Part Number Prefix simulated value";
        SetParameterAttribute("PartPrefixSimulatedMeasurement", "tooltip", text_field);
        text_field = "PartPrefixSimulatedMeasurement - An optional UnsignedS expression that specifies";
        text_field += " the value inserted when run in the simulator.";
        SetParameterAttribute("PartPrefixSimulatedMeasurement", "description", text_field);
        SetParameterAttribute("PartPrefixSimulatedMeasurement", "parameter-group", "Prefix");
        SetParameterAttribute("PartPrefixSimulatedMeasurement", "display-if", "..PartPrefixEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[PART_NUMBER].Enable, "PartNumberEnable", "TRUE");
        text_field = "Enable for check of part number";
        SetParameterAttribute("PartNumberEnable", "tooltip", text_field);
        text_field = "PartNumberEnable - An optional boolean expression to enable ";
        text_field += "check of the board part number.";
        SetParameterAttribute("PartNumberEnable", "description", text_field);
        SetParameterAttribute("PartNumberEnable", "parameter-group", "Part Number");
 
        AddInputParameter(Fields[PART_NUMBER].LowLimit, "PartNumberLowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("PartNumberLowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional UnsignedS  expression that specifies the low ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("PartNumberLowLimit", "description", text_field);
        SetParameterAttribute("PartNumberLowLimit", "parameter-group", "Part Number");
        SetParameterAttribute("PartNumberLowLimit", "display-if", "..PartNumberEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[PART_NUMBER].HighLimit, "PartNumberHighLimit");
        text_field = "High test limit";
        SetParameterAttribute("PartNumberHighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional UnsignedS expression that specifies the high ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("PartNumberHighLimit", "description", text_field);
        SetParameterAttribute("PartNumberHighLimit", "parameter-group", "Part Number");
        SetParameterAttribute("PartNumberHighLimit", "display-if", "..PartNumberEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[PART_NUMBER].LimitStructure, "PartNumberLimitStruct");
        SetParameterAttribute("PartNumberLimitStruct", "restrict-type", "LimitStruct");
        text_field = "LimitStructure - An optional limit structure that defines the test limits";
        SetParameterAttribute("PartNumberLimitStruct", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("PartNumberLimitStruct", "description", text_field);
        SetParameterAttribute("PartNumberLimitStruct", "parameter-group", "Part Number");
        SetParameterAttribute("PartNumberLimitStruct", "display-if", "..PartNumberEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");

        AddOutputParameter(Fields[PART_NUMBER].Found, "PartNumberMeasurement");
        text_field = "Part number found";
        SetParameterAttribute("PartNumberMeasurement", "tooltip", text_field);
        text_field = "Measurement - value found from reading the hardware";
        SetParameterAttribute("PartNumberMeasurement", "description", text_field);
        SetParameterAttribute("PartNumberMeasurement", "parameter-group", "Part Number");
        SetParameterAttribute("PartNumberMeasurement", "display-if", "..PartNumberEnable AND ..ShowAdditionalArgs");

        AddInputParameter(Fields[PART_NUMBER].SimValue, "PartNumberSimulatedMeasurement");
        text_field = "Part Number simulated value";
        SetParameterAttribute("PartNumberSimulatedMeasurement", "tooltip", text_field);
        text_field = "PartNumberSimulatedMeasurement - An optional UnsignedS expression that specifies";
        text_field += " the value inserted when run in the simulator.";
        SetParameterAttribute("PartNumberSimulatedMeasurement", "description", text_field);
        SetParameterAttribute("PartNumberSimulatedMeasurement", "parameter-group", "Part Number");
        SetParameterAttribute("PartNumberSimulatedMeasurement", "display-if", "..PartNumberEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[VARIATION].Enable, "VariationEnable", "FALSE");
        text_field = "Enable for check of variation number";
        SetParameterAttribute("VariationEnable", "tooltip", text_field);
        text_field = "VariationEnable - An optional boolean expression to enable ";
        text_field += "check of the board variation number.";
        SetParameterAttribute("VariationEnable", "description", text_field);
        SetParameterAttribute("VariationEnable", "parameter-group", "Variation");

        AddInputParameter(Fields[VARIATION].LowLimit, "VariationLowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("VariationLowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional UnsignedS expression that specifies the low ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("VariationLowLimit", "description", text_field);
        SetParameterAttribute("VariationLowLimit", "parameter-group", "Variation");
        SetParameterAttribute("VariationLowLimit", "display-if", "..VariationEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[VARIATION].HighLimit, "VariationHighLimit");
        text_field = "High test limit";
        SetParameterAttribute("VariationHighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional UnsignedS expression that specifies the high ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("VariationHighLimit", "description", text_field);
        SetParameterAttribute("VariationHighLimit", "parameter-group", "Variation");
        SetParameterAttribute("VariationHighLimit", "display-if", "..VariationEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[VARIATION].LimitStructure, "VariationLimitStruct");
        SetParameterAttribute("VariationLimitStruct", "restrict-type", "LimitStruct");
        text_field = "LimitStructure - An optional limit structure that defines the test limits. ";
        SetParameterAttribute("VariationLimitStruct", "tooltip", text_field);
        text_field = "LimitStructure - The limit structure defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the specified test. ";
        SetParameterAttribute("VariationLimitStruct", "description", text_field);
        SetParameterAttribute("VariationLimitStruct", "parameter-group", "Variation");
        SetParameterAttribute("VariationLimitStruct", "display-if", "..VariationEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");

        AddOutputParameter(Fields[VARIATION].Found, "VariationMeasurement");
        text_field = "Variation number found";
        SetParameterAttribute("VariationMeasurement", "tooltip", text_field);
        text_field = "Measurement - value found from reading the hardware";
        SetParameterAttribute("VariationMeasurement", "description", text_field);
        SetParameterAttribute("VariationMeasurement", "parameter-group", "Variation");
        SetParameterAttribute("VariationMeasurement", "display-if", "..VariationEnable AND ..ShowAdditionalArgs");

        AddInputParameter(Fields[VARIATION].SimValue, "VariationSimulatedMeasurement");
        text_field = "Variation simulated value";
        SetParameterAttribute("VariationSimulatedMeasurement", "tooltip", text_field);
        text_field = "VariationSimulatedMeasurement - An optional UnsignedS expression that specifies";
        text_field += " the value inserted when run in the simulator.";
        SetParameterAttribute("VariationSimulatedMeasurement", "description", text_field);
        SetParameterAttribute("VariationSimulatedMeasurement", "parameter-group", "Variation");
        SetParameterAttribute("VariationSimulatedMeasurement", "display-if", "..VariationEnable AND ..TestLimitSource=LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");

        AddInputParameter(Fields[REVISION].Enable, "RevisionEnable", "FALSE");
        text_field = "Enable for check of revision string";
        SetParameterAttribute("RevisionEnable", "tooltip", text_field);
        text_field = "RevisionEnable - An optional boolean expression to enable ";
        text_field += "check of the board revision string.";
        SetParameterAttribute("RevisionEnable", "description", text_field);
        SetParameterAttribute("RevisionEnable", "parameter-group", "Revision");

        AddInputParameter(Fields[REVISION].LowLimitStr, "RevisionLowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("RevisionLowLimit", "tooltip", text_field);
        text_field = "RevisionLowLimit - An optional StringS expression that specifies the low ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("RevisionLowLimit", "description", text_field);
        SetParameterAttribute("RevisionLowLimit", "parameter-group", "Revision");
        SetParameterAttribute("RevisionLowLimit", "display-if", "..RevisionEnable");

        AddInputParameter(Fields[REVISION].HighLimitStr, "RevisionHighLimit");
        text_field = "High test limit";
        SetParameterAttribute("RevisionHighLimit", "tooltip", text_field);
        text_field = "RevisionHighLimit - An optional StringS expression that specifies the high ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("RevisionHighLimit", "description", text_field);
        SetParameterAttribute("RevisionHighLimit", "parameter-group", "Revision");
        SetParameterAttribute("RevisionHighLimit", "display-if", "..RevisionEnable");

        AddOutputParameter(Fields[REVISION].FoundStr, "RevisionMeasurement");
        text_field = "Revision string found";
        SetParameterAttribute("RevisionMeasurement", "tooltip", text_field);
        text_field = "RevisionMeasurement - revision StringS found from reading the hardware";
        SetParameterAttribute("RevisionMeasurement", "description", text_field);
        SetParameterAttribute("RevisionMeasurement", "parameter-group", "Revision");
        SetParameterAttribute("RevisionMeasurement", "display-if", "..RevisionEnable AND ..ShowAdditionalArgs");

        AddInputParameter(Fields[REVISION].SimValueStr, "RevisionSimulatedMeasurement");
        text_field = "Revision string simulated value";
        SetParameterAttribute("RevisionSimulatedMeasurement", "tooltip", text_field);
        text_field = "RevisionSimulatedMeasurement - An optional StringS expression that specifies";
        text_field += " the value inserted when run in the simulator.";
        SetParameterAttribute("RevisionSimulatedMeasurement", "description", text_field);
        SetParameterAttribute("RevisionSimulatedMeasurement", "parameter-group", "Revision");
        SetParameterAttribute("RevisionSimulatedMeasurement", "display-if", "..RevisionEnable");

        AddInputParameter(Fields[SERIAL_NUMBER].Enable, "SerialEnable", "FALSE");
        text_field = "Enable for check of Serial string";
        SetParameterAttribute("SerialEnable", "tooltip", text_field);
        text_field = "SerialEnable - An optional boolean expression to enable ";
        text_field += "check of the board Serial string.";
        SetParameterAttribute("SerialEnable", "description", text_field);
        SetParameterAttribute("SerialEnable", "parameter-group", "Serial Number");

        AddInputParameter(Fields[SERIAL_NUMBER].LowLimitStr, "SerialLowLimit");
        text_field = "Low test limit";
        SetParameterAttribute("SerialLowLimit", "tooltip", text_field);
        text_field = "LowLimit - An optional StringS expression that specifies the low ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("SerialLowLimit", "description", text_field);
        SetParameterAttribute("SerialLowLimit", "parameter-group", "Serial Number");
        SetParameterAttribute("SerialLowLimit", "display-if", "..SerialEnable");

        AddInputParameter(Fields[SERIAL_NUMBER].HighLimitStr, "SerialHighLimit");
        text_field = "High test limit";
        SetParameterAttribute("SerialHighLimit", "tooltip", text_field);
        text_field = "HighLimit - An optional StringS expression that specifies the high ";
        text_field += "limit to compare the returned value against.";
        SetParameterAttribute("SerialHighLimit", "description", text_field);
        SetParameterAttribute("SerialHighLimit", "parameter-group", "Serial Number");
        SetParameterAttribute("SerialHighLimit", "display-if", "..SerialEnable");

        AddOutputParameter(Fields[SERIAL_NUMBER].FoundStr, "SerialMeasurement");
        text_field = "Serial number string found";
        SetParameterAttribute("SerialMeasurement", "tooltip", text_field);
        text_field = "SerialMeasurement - serial number StringS found from reading the hardware";
        SetParameterAttribute("SerialMeasurement", "description", text_field);
        SetParameterAttribute("SerialMeasurement", "parameter-group", "Serial Number");
        SetParameterAttribute("SerialMeasurement", "display-if", "..SerialEnable AND ..ShowAdditionalArgs");

        AddInputParameter(Fields[SERIAL_NUMBER].SimValueStr, "SerialSimulatedMeasurement");
        text_field = "Serial number string simulated value";
        SetParameterAttribute("SerialSimulatedMeasurement", "tooltip", text_field);
        text_field = "SerialSimulatedMeasurement - An optional StringS expression that specifies";
        text_field += " the value inserted when run in the simulator.";
        SetParameterAttribute("SerialSimulatedMeasurement", "description", text_field);
        SetParameterAttribute("SerialSimulatedMeasurement", "parameter-group", "Serial Number");
        SetParameterAttribute("SerialSimulatedMeasurement", "display-if", "..SerialEnable");

        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - If all of the enabled SimulatedMeasurement fields are empty, the SimulatedTestResult ";
        text_field += "value will be returned as the block test result in simulation mode. ";
        text_field += "If any of the enabled SimulatedMeasurement fields has a value, those values will be ";
        text_field += "used to determine the block test result in simulation mode, SimulatedTestResult is ignored. ";
        text_field += "The default value for this parameter is TM_PASS.";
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

    }
} // namespace LTXC
