Unison:U1.0b:S5.1;
                                    /* 5.7 */
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGlobal.evo
        VERSION NO.     : 1.104
        FILE CREATED    : 07/21/12 14:25:47
        PREVIOUS DELTA  : 06/24/12 09:39:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGlobal.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGlobal.evo                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Remove "C" SCCS string               ***/
/***  dvo   1.3     10/14/00    Move global spec to here, add new    ***/
/***                            specs to support Lot Information data***/
/***  dvo   1.4     10/15/00    Make all "ordinals" type SCALAR, will***/
/***                            use value function to set them       ***/
/***  dvo   1.5     10/15/00    Correct comment on WorkCenter        ***/
/***  dvo   1.6     10/16/00    Change TIGlobalVars back to          ***/
/***                            TIGlobalTypes for Comtest programs   ***/
/***  dvo   1.7     12/20/00    Provide default value for all TI vars***/
/***  dvo   1.8     02/05/01    Add global correction factors        ***/
/***  dvo   1.9     06/01/01    Add TICardType                       ***/
/***  dvo   1.10    08/24/01    Add TIFELot, TISMSLot, TIWaferID,    ***/
/***                            and TISMSDeviceName                  ***/
/***  dvo   1.11    08/29/01    Add variables for MiniDiags/ZSetup   ***/
/***  dvo   1.12    08/30/01    Add more variables for ZSetup        ***/
/***  dvo   1.13    09/12/01    Create separate spec for TIGlobalVars***/
/***                            and add TIZSetupInProgress           ***/
/***  dvo   1.14    10/02/01    Add additional TestWare/LotControl   ***/
/***                            variables                            ***/
/***  dvo   1.15    10/19/01    Add TIZSetupPins for AutoZ           ***/
/***  dvo   1.16    10/21/01    Fix Init value of TIZSetupInProgress ***/
/***  dvo   1.17    10/23/01    Change Mode125/250MHz to MHz values  ***/
/***  dvo   1.18    10/24/01    Change Mode125/250MHz type to Hz     ***/
/***  dvo   1.19    02/11/02    Add TIProberOvertravel               ***/
/***  dvo   1.20    04/09/02    Change TIscf to 10mv                 ***/
/***  dvo   1.21    04/28/02    Add TIOutlierLimit                   ***/
/***  dvo   1.22    05/06/02    Change TIZSetupFail/PassPins to PIN  ***/
/***  dvo   1.23    05/08/02    Change TIZSetupFail/PassPin to STRING***/
/***  dvo   1.24    05/13/02    Add TIZSetupCurrentPin               ***/
/***  dvo   1.25    06/15/02    Add TIBoardCheckResult, TIOpensResult***/
/***  wbb   1.26    06/17/02    Add TIZSetupPassTCPins,              ***/
/***                            TIZSetupTempTCPin, TIZSetupTempPin   ***/
/***                            TIZSetupFailTCPins                   ***/
/***  wbb   1.27    06/17/02    Fix missing curly brace              ***/
/***  wbb   1.28    06/18/02    Add TIZSetupPinName                  ***/
/***  dvo   1.29    09/10/02    Add TINoReinsertBinList              ***/
/***  wbb   1.30    10/10/02    add/fix autoZ variables              ***/
/***  wbb   1.31    10/11/02    fix brackett mismatch                ***/
/***  dvo   1.32    10/28/02    Add TIReinsertBinList                ***/
/***  dvo   1.33    04/15/03    TIZSetupPass/FailNumPins to .Meas    ***/
/***  wbb   1.34    11/14/03    Add TIProbeCard for AutoZ 3d log file***/
/***  dvo   1.35    12/22/03    Add TIStandardLoad                   ***/
/***  dvo   1.36    04/06/04    Add TITestAreaString for non-standard***/
/***                            TITestArea support                   ***/
/***  dvo   1.37    04/08/04    Add TWLOTDEF                         ***/
/***  dvo   1.38    04/09/04    Add TWLCMODE                         ***/
/***  dvo   1.39    04/09/04    Add OPER_QUERIED                     ***/
/***  dvo   1.40    04/25/04    Add RESCREEN_BINS                    ***/
/***  wbb   1.41    04/26/04    Add LCSCREENTYPE                     ***/
/***  dvo   1.42    04/26/04    Change LCSCREENTYPE to ordinal so it ***/
/***                            will be validated                    ***/
/***  dvo   1.43    04/27/04    Change LCSCREENTYPE to               ***/
/***                            TWLotControlScreenType               ***/
/***  wbb   1.44    05/02/04    Change TWLotControlScreenType to     ***/
/***                            TIScreenType                         ***/
/***  dvo   1.45    05/05/04    Add support for SPC_ENABLE           ***/
/***  dvo   1.46    05/05/04    Change SPC_ENABLE to TISPCEnable     ***/
/***  wbb   1.47    05/05/04    Fix syntax error in TISPCEnable      ***/
/***  dvo   1.48    05/08/04    Add TWPROG                           ***/
/***  dvo   1.49    05/08/04    Add SPC_STATUS                       ***/
/***  dvo   1.50    05/08/04    Add TIOperation                      ***/
/***  dvo   1.51    05/09/04    Fix syntax error in SPC_STATUS       ***/
/***  dvo   1.52    05/10/04    Set mask for TIStandardLoad          ***/
/***  dvo   1.53    05/16/04    Add TWFORCESPCFAIL and TWBURNINTYPE  ***/
/***  dvo   1.54    06/16/04    Add TINeedleSoakTime                 ***/
/***  dvo   1.55    06/17/04    Missing semicolon in TINeedleSoakTime***/
/***  dvo   1.56    07/01/04    Add LBID Variables                   ***/
/***  dvo   1.57    07/13/04    Move TILoadBoardID to TIVariables    ***/
/***  dvo   1.58    07/26/04    Change TIMiniDiagsResult to .Meas    ***/
/***  dvo   1.59    08/18/04    Select AC spec based on tester type  ***/
/***  dvo   1.60    09/14/04    Change name from TIProberOvertravel  ***/
/***                            to TIOvertravel                      ***/
/***  dvo   1.61    10/08/04    Add TWXcoordinate, TWYcoordinate     ***/
/***  dvo   1.62    10/12/04    Change TWX/TWYcoordinate to STPTWX/Y ***/
/***  dvo   1.63    10/18/04    Correct spelling of TWFORCESPCFAIL   ***/
/***  dvo   1.64    10/24/04    Change TWPROG to TWPROGNAME; Add     ***/
/***                            TIFlatOrientation; Correct name of   ***/
/***                            TIOvertravel                         ***/
/***  dvo   1.65    11/19/04    Add TIMaterialID                     ***/
/***  dvo   1.66    11/19/04    Add TIProberDeviceFile               ***/
/***  dvo   1.67    03/24/05    Mask TIBoardCheckResult as Meas      ***/
/***  dvo   1.68    07/07/05    Correct initialization of reinsert   ***/
/***                            control bin lists                    ***/
/***  rhq   1.69    07/27/05    Add MINIDIAGPINS, TICheckMiniDiagPins***/
/***  dvo   1.70    01/27/06    Add SPCFLG                           ***/
/***  rhq   1.71    07/04/06    Add support for different MiniDiags  ***/
/***                            limits at NewLot/EndLot              ***/
/***  lah   1.72    09/12/06    Added TIdtcf TIccf for EX=200ps      ***/
/***  dvo   1.73    11/03/06    Add AUTOGEN_REV to TestWare support  ***/
/***  dvo   1.74    02/01/07    Add support to read LoadBoardID in   ***/
/***                            a MiniDiags flow option              ***/
/***  dvo   1.75    06/03/07    Add ENTITY_GROUP                     ***/
/***  dvo   1.76    11/09/07    Add TestSPC Datalogs to TestWare     ***/
/***  rhq   1.77    01/15/08    Add support for Supply tests         ***/
/***  rhq   1.78    01/27/08    Prevent MiniDiag fails on GND supply ***/
/***  dvo   1.79    05/02/08    Add Rescreen AutoAdjust              ***/
/***  rhq   1.80    06/17/08    Add MINIDIAGALLINS, MINIDIAGALLOUTS, ***/
/***                            and MINIDIAGALLIOS                   ***/
/***  rhq   1.81    06/23/08    Initialize MINIDIAGALLxx lists; Add  ***/
/***                            TICheckMiniDiagPins                  ***/
/***  dvo   1.82    07/01/08    Add TICLOEnable and TICLOVerified    ***/
/***  dvo   1.83    07/02/08    Add CLOUnit                          ***/
/***  dvo   1.84    07/07/08    Change CLOUnit to CLOFileName        ***/
/***  dvo   1.85    07/09/08    Fix TICLOFileName bug                ***/
/***  dvo   1.86    07/17/08    Add single quotes to TICLOFileName   ***/
/***                            initialization                       ***/
/***  dvo   1.87    09/09/08    Add TIPINPKG                         ***/
/***  dvo   1.88    09/22/08    Add capability to read SCM type      ***/
/***  dvo   1.89    09/25/08    Put back in TIProberDeviceFile       ***/
/***  dvo   1.90    10/26/09    Add ONEMINIDIAGTCHAN                 ***/
/***  rhq   1.91    04/28/10    Add variables for DCL MiniDiags test ***/
/***  dvo   1.92    06/17/10    Add TICLOFunctionSelect              ***/
/***  dvo   1.93    06/28/10    Add CADENCEDLOGPINNAME               ***/
/***  dvo   1.94    06/29/10    Add FamilyBoard variables            ***/
/***  dvo   1.95    07/12/10    Change TICLOFunctionSelect to SCALAR ***/
/***  dvo   1.96    07/31/10    Change TICardType to STRING          ***/
/***  dvo   1.97    08/04/10    Add TdcodeWait to allow TIHandler EIM***/
/***                            to tell LoadFusion EVXA that it is   ***/
/***                            waiting on Tdcode                    ***/
/***  dvo   1.98    08/07/10    Remove extraneous TIWaitTdcode       ***/
/***  dvo   1.99    10/12/10    Add SMSALIAS, TWMATERIALTYPE,        ***/
/***                            TW_SHIPLOT, TWSAPBATGCHNO, FACILITY, ***/
/***                            TWNUMCARDSITES, TWLOTCONTROLEVENT,   ***/
/***                            TISWRFlag and HandlerSoakTime to S   ***/
/***                            message                              ***/
/***  dvo   1.100   06/14/11    Log NoTouchStatus and NoTouchFlag    ***/
/***  dvo   1.101   06/21/11    Sychronize EVXA to EIM at End Of Unit***/
/***                            using BinMsgDone                     ***/
/***  dvo   1.102   09/19/11    Passthrough ZInterfaceBd and FamilyBD***/
/***  dvo   1.103   10/16/11    Add StartOfLot override capability   ***/
/***                            for TestSPC Rule 23F                 ***/
/***  phb   1.104   06/18/12    Add TIExecCTCSStatus, CTCS_Enabled,  ***/
/***                            CTCS_Error and TIHandlerTempOffset   ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/



__Spec TIGlobals {
    __Category TIGlobalTypes {
        Mode125MHz            ="125MHz";
        Mode250MHz            ="250MHz";
        TIscf                 =  "10mV";
        TIdcf                 =  "15mV";
        TIccf                 =  "15mV";
        TIdtcf                = "if((strcmp(GetTesterName(), 'DNT')=0) OR (strcmp(GetTesterName(), 'VX500')=0) OR (strcmp(GetTesterName(), 'FX1')=0)
, 200ps, 150ps)";
        TIctcf                = "if((strcmp(GetTesterName(), 'DNT')=0) OR (strcmp(GetTesterName(), 'VX500')=0) OR (strcmp(GetTesterName(), 'FX1')=0)
, 200ps, 150ps)";
        TITestArea            =     "1";
        TITestAreaString      =    "''";
        TIWorkCenter          =     "0";
        TIFabSite             =     "1";
        TITestSite            =     "1";
        TILot                 =     "1";
        TIDeviceType          =     "1";
        TITestType            =     "1";
        TITestTemp            =     "1";
        TITestTempValue       =     "0";
        TIHandlerTempOffset   =     "0";
        TIHandlerType         =     "1";
        TIHandlerSoakTime     =     "0";
        TICardType            =     "''";
        TIProbeCard           =     "''";
        TIUTT                 =     "0";
        TICurrPassUTT         =     "0";
        TIFELot               =    "''";
        TISMS370Lot           =    "''";
        TISMSDeviceName       =    "''";
        TIHandlerID           =    "''";
        TIHandlerSWRev        =    "''";
        TITesterSWRev         =    "''";
        TITesterType          =    "''";
        TIROMCode             =    "''";
        TIROMCodeSet          = "FALSE";
        TIDieName             =    "''";
        TIDieNameSet          = "FALSE";
        TIDesignRev           =    "''";
        TIDesignRevSet        = "FALSE";
        TIZInterfaceBD        =    "''";
        TIFamilyBD            =    "''";
        TIXcoordinate         =     "0";
        TIYcoordinate         =     "0";
        STPTWX                =     "0";
        STPTWY                =     "0";
        TIWaferID             =    "''";
        TIProgramName         =    "''";
        TIDeviceProgram       =    "''";
        TIOutlierLimit        =     "0";
        TIOperation           =     "0";
        TINeedleSoakTime      =     "0";
        TWLOTDEF              =    "''";
        TWLCMODE              =    "''";
        TWMATERIALTYPE        =    "''";
        TW_SHIPLOT            =    "''";
        TWSAPBATCHNO          =    "''";
        TWNUMCARDSITES        =    "''";
        TWLOTCONTROLEVENT     =    "''";
        FACILITY              =    "''";
        TISMSAlias            =    "''";
        TISWRFlag             =    "''";
        ENTITY_GROUP          =    "''";
        TWPROGNAME            =    "''";
        OPER_QUERIED          =    "''";
        RESCREEN_BINS         =    "''";
        SPC_STATUS            =    "''";
        SPCFLG                =    "''";
        NoTouchStatus         =    "''";
        NoTouchFlag           =    "''";
        TdcodeWait            = "FALSE";
        BinMsgDone            = "FALSE";

        SPCRULE                    =    "''";
        SPC_R23_OVERRIDE           =    "''";
        SPC_DTTM                   =    "''";
        UTT_MATCH_FIRST_PASS       =    "''";
        RETEST_ATTEMPT             =    "''";
        RETEST_UTT                 =    "''";
        RETEST_AUTOADJUST          =    "''";
        FINAL_HANDLER_COUNT        =    "''";
        TOTAL_PARTS_TESTED         =    "''";
        HNDLR_CHUCKS_ENABLED_START =    "''";
        HNDLR_CHUCKS_ENABLED_STOP  =    "''";
        HNDLR_TIMEOUT_COUNT        =    "''";
        HNDLR_MENU_ENTERED         =    "''";
        HNDLR_DIAGNOSTICS_COUNT    =    "''";
        MOTOR_DIAGNOSTICS_COUNT    =    "''";
        HNDLR_JAM_CODE             =    "''";
        FIRST_GOOD_TESTER_COUNT    =    "''";
        RETEST_GOOD_TESTER_COUNT   =    "''";
        TESTER_GOOD_BIN1           =    "''";
        OPER_GOOD_BIN1             =    "''";
        TESTER_GOOD_BIN2           =    "''";
        OPER_GOOD_BIN2             =    "''";
        TESTER_GOOD_BIN3           =    "''";
        OPER_GOOD_BIN3             =    "''";
        TESTER_GOOD_BIN4           =    "''";
        OPER_GOOD_BIN4             =    "''";
        TESTER_GOOD_BIN5           =    "''";
        OPER_GOOD_BIN5             =    "''";
        TESTER_GOOD_BIN6           =    "''";
        OPER_GOOD_BIN6             =    "''";
        LBID_STOP                  =    "''";
        SPC_END_REASON             =    "''";

        TWFORCESPCFAIL        =    "''";
        TISPCEnable           =    "''";
        TIScreenType          =     "0";
        TWBURNINTYPE          =    "''";
        TIExecMiniDiags       = "FALSE";
        TIMiniDiagsResult     = "TRUE";
        TIExecZTest           = "FALSE";
        TIExecLoadBoardID     = "FALSE";
        TIOpensResult         = "TRUE";
        TIBoardCheckResult    = "TRUE";
        TICLOFileName         = "''";
        TICLOEnable           = "FALSE";
        TICLOVerified         = "FALSE";
        TICLOFunctionSelect   = "value(CLOFunctionType:CLO_NONE)";
        TIOvertravel          =     "0";
        TIFlatOrientation     =     "0";
        TIZSetupRes           = "FALSE";
        TIZSetupPassPin       = "''";
        TIZSetupFailPin       = "''";
        TIZSetupPassTCPin     = "''";
        TIZSetupFailTCPin     = "''";
        TIZSetupFailPinName   = "''";
        TIZSetupPassPinName   = "''";
        TIMaterialID          = "''";
        TIProberDeviceFile    = "''";
        TIPINPKG              = "''";
        TIALLSUPPLIES         = "";
        MINIDIAGPINS          = "ALLPINS";
        MINIDIAGALLINS        = "''";
        MINIDIAGALLIOS        = "''";
        MINIDIAGALLOUTS       = "''";
        MINIDIAGDCLINS        = "''";
        MINIDIAGDCLIOS        = "''";
        MINIDIAGDCLOUTS       = "''";
        MINIDIAGPINCTR        = "0";
        TICheckMiniDiagPins   = "TRUE";
        ONEMINIDIAGPIN        = "''";
        ONEMINIDIAGPINTYPE    = "''";
        ONEMINIDIAGPINNAME    = "''";
        ONEMINIDIAGTCHAN      = "''";
        MINIDIAGPOSITION      = "''";
        MINIDIAGSUPPLYCOMP    = "0.0V";
        MINIDIAGSUPPLYMAXV    = "0.0V";
        MINIDIAGSUPPLYMINV    = "0.0V";
        MINIDIAGSUPPLYMAXI    = "0.0A";
        MINIDIAGSUPPLYMINI    = "0.0A";
        MINIDIAGGND           = "FALSE";
        CADENCEDLOGPINNAME    = "''";
        TIExecCTCSStatus      = "FALSE";

    }
    __ParamGlobals {
            Mode125MHz { __Type = Hz; __Comment = "Used to select tester mode in Default WF Tables"; }
            Mode250MHz { __Type = Hz; __Comment = "Used to select tester mode in Default WF Tables"; }
            TIscf { __Type = V; __Comment = "Supply voltage correction factor"; }
            TIdcf { __Type = V; __Comment = "Driver voltage correction factor"; }
            TIccf { __Type = V; __Comment = "Comparator voltage correction factor"; }
            TIdtcf { __Type = s; __Comment = "Driver timing correction factor"; }
            TIctcf { __Type = s; __Comment = "Comparator timing correction factor"; }
            TITestArea { __Type = SCALAR; __Comment = "Test Area selected by the factory"; }
            TITestAreaString { __Type = STRING; __Comment = "TITestArea as STRING"; }
            TIWorkCenter { __Type = SCALAR; __Comment = "Process log point"; }
            TIFabSite { __Type = SCALAR; __Comment = "Fab in which wafers were processed"; }
            TITestSite { __Type = SCALAR; __Comment = "Test location for this test point"; }
            TILot { __Type = SCALAR; __Comment = "TestOEE LotType (Production, QA, Engineering)"; }
            TIDeviceType { __Type = SCALAR; __Comment = "From user list of devices"; }
            TITestType { __Type = SCALAR; __Comment = "From user list of Test types"; }
            TITestTemp { __Type = SCALAR; __Comment = "From user list of Test temperatures"; }
            TITestTempValue { __Type = SCALAR; __Comment = "Value parsed from TITestTemp string"; }
            TIHandlerTempOffset { __Type = SCALAR; __Comment = "Value parsed from TIHandlerTempOffest string"; }
            TIHandlerType { __Type = SCALAR; __Comment = "Type of handler or prober in use"; }
            TIHandlerSoakTime { __Type = SCALAR; __Comment = "HandlerSoakTime in seconds"; }
            TICardType { __Type = STRING; __Comment = "Type of Probe Card in use"; }
            TIProbeCard { __Type = STRING; __Comment = "Probe card ID from LotInfo File"; }
            TIUTT { __Type = SCALAR; __Comment = "Units to test"; }
            TICurrPassUTT { __Type = SCALAR; __Comment = "UTT of the current (initial or rescreen) pass"; }
            TIFELot { __Type = STRING; __Comment = "Wafer fab lot number"; }
            TISMS370Lot { __Type = STRING; __Comment = "SMS Lot number of lot in process"; }
            TISMSDeviceName { __Type = STRING; __Comment = "SMS Device Name string for lot in process"; }
            TIHandlerID { __Type = STRING; __Comment = "Handler ID read from handler at end of load"; }
            TIHandlerSWRev { __Type = STRING; __Comment = "Handler SW REV read from handler at end of load"; }
            TITesterSWRev { __Type = STRING; __Comment = "Tester SW revision"; }
            TITesterType { __Type = STRING; __Comment = "Tester __Type (ie, DNT, VX500, etc)"; }
            TIROMCode { __Type = STRING; __Comment = "Device-specific ROM code from lotinfo \/ operator"; }
            TIROMCodeSet { __Type = BOOLEAN; __Comment = "Indicates TIROMCode has a value"; }
            TIDieName { __Type = STRING; __Comment = "Device-specific Die name from lotinfo \/ operator"; }
            TIDieNameSet { __Type = BOOLEAN; __Comment = "Indicates TIDieName has a value"; }
            TIDesignRev { __Type = STRING; __Comment = "Device design rev from lotinfo \/ operator"; }
            TIDesignRevSet { __Type = BOOLEAN; __Comment = "Indicates TIDesignRev has a value"; }
            TIZInterfaceBD { __Type = STRING; __Comment = "ZInterface board from Lot Control"; }
            TIFamilyBD { __Type = STRING; __Comment = "FamilyBoard ID from Lot Control"; }
            TIXcoordinate { __Type = SCALAR; __Comment = "Prober X coordinate of die under test"; }
            TIYcoordinate { __Type = SCALAR; __Comment = "Prober Y coordinate of die under test"; }
            STPTWX { __Type = SCALAR; __Comment = "TW Normalized X coordinate of die under test"; }
            STPTWY { __Type = SCALAR; __Comment = "TW Normalized Y coordinate of die under test"; }
            TIWaferID { __Type = STRING; __Comment = "WaferID read from prober or TWAC"; }
            TIProgramName { __Type = STRING; __Comment = "Full path ProgramName of loaded program"; }
            TIDeviceProgram { __Type = STRING; __Comment = "ProgramName of loaded program"; }
            TIOutlierLimit { __Type = SCALAR; __Comment = "Outlier yield limit from Lot Information"; }
            TIOperation { __Type = SCALAR; __Comment = "Factory operation number"; }
            TINeedleSoakTime { __Type = SCALAR; __Comment = "Needle soak time from lotinfo file"; }
            TWLOTDEF { __Type = STRING; __Comment = "Lot Definition Sequence Number for TestWare"; }
            TWLCMODE { __Type = STRING; __Comment = "LotControl Test mode (Eng, Prod, etc)"; }
            TWMATERIALTYPE { __Type = STRING; __Comment = "LotControl Production\/Development Material Type"; }
            TW_SHIPLOT { __Type = STRING; __Comment = "Subcon 7-digit lot and 3 digit batch"; }
            TWSAPBATCHNO { __Type = STRING; __Comment = "SAP Batch Number passed in by Lot Control"; }
            TWNUMCARDSITES { __Type = STRING; __Comment = "Number of sites LoadBoard is built for "; }
            TWLOTCONTROLEVENT { __Type = STRING; __Comment = "From TWLC GUI to indicate what LC Event "; }
            FACILITY { __Type = STRING; __Comment = "LOTDEF SMS_FACILITY"; }
            TISMSAlias { __Type = STRING; __Comment = "LotControl SMS Alias ID matches SMS MATERIAL"; }
            TISWRFlag { __Type = STRING; __Comment = "Y\/N indicates lot is SWR lot"; }
            ENTITY_GROUP { __Type = STRING; __Comment = "LotControl MultiSite Entity Group"; }
            TWPROGNAME { __Type = STRING; __Comment = "LotControl PROGRAM"; }
            OPER_QUERIED { __Type = STRING; __Comment = "LotControl Operator Query status"; }
            RESCREEN_BINS { __Type = STRING; __Comment = "LotControl Rescreen Bins list"; }
            SPC_STATUS { __Type = STRING; __Comment = "Results of TestSPC run, sent to TW and EndLot"; }
            SPCFLG { __Type = STRING; __Comment = "Rule results of TestSPC run for TestWare EndLot"; }
            NoTouchStatus { __Type = STRING;  __Comment = "Status of NoTouchRules sent to TW EndLot";        }
            NoTouchFlag { __Type = STRING;  __Comment = "Results of NoTouchRules for TestWare EndLot";     }
            TdcodeWait { __Type = BOOLEAN; __Comment = "TIHandler EIM uses to notify waiting on Tdcode"; }
            BinMsgDone { __Type = BOOLEAN; __Comment = "TIHandler EIM uses to notify basic BINning done"; }
            SPCRULE { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            SPC_R23_OVERRIDE { __Type = STRING; __Comment = "TestSPC Rule 23 Override UserID"; }
            SPC_DTTM { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            UTT_MATCH_FIRST_PASS { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            RETEST_ATTEMPT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            RETEST_UTT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            RETEST_AUTOADJUST { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            FINAL_HANDLER_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TOTAL_PARTS_TESTED { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_CHUCKS_ENABLED_START { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_CHUCKS_ENABLED_STOP { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_TIMEOUT_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_MENU_ENTERED { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_DIAGNOSTICS_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            MOTOR_DIAGNOSTICS_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            HNDLR_JAM_CODE { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            FIRST_GOOD_TESTER_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            RETEST_GOOD_TESTER_COUNT { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN1 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN1 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN2 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN2 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN3 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN3 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN4 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN4 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN5 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN5 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TESTER_GOOD_BIN6 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            OPER_GOOD_BIN6 { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            LBID_STOP { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            SPC_END_REASON { __Type = STRING; __Comment = "TestSPC EndOfLot Data"; }
            TWFORCESPCFAIL { __Type = STRING; __Comment = "For lots with unknown SPC status"; }
            TISPCEnable { __Type = STRING; __Comment = "SPC Enable"; }
            TIScreenType { __Type = SCALAR; __Comment = "LotControl screen type"; }
            TWBURNINTYPE { __Type = STRING; __Comment = "Burnin type from lotinfo"; }
            TIExecMiniDiags { __Type = BOOLEAN; __Comment = "Controls execution of MiniDiags"; }
            TIMiniDiagsResult { __Type = BOOLEAN; __Comment = "Boolean Pass\/Fail result of MiniDiaigs"; }
            TIExecZTest { __Type = BOOLEAN; __Comment = "Controls execution of AutoZ OPENS test"; }
            TIExecLoadBoardID { __Type = BOOLEAN; __Comment = "Controls execution of ReadLoadBoardID"; }
            TIOpensResult { __Type = BOOLEAN; __Comment = "Boolean Pass\/Fail result of Opens test"; }
            TIBoardCheckResult { __Type = BOOLEAN; __Comment = "Boolean Pass\/Fail result of BoardCheck"; }
            TICLOFileName { __Type = STRING; __Comment = "File Name for Correlation Lockout Data"; }
            TICLOEnable { __Type = BOOLEAN; __Comment = "User controlled Correlation Lockout Enable"; }
            TICLOVerified { __Type = BOOLEAN; __Comment = "Boolean Pass\/Fail result of Correlation Verify"; }
            TICLOFunctionSelect { __Type = SCALAR; __Comment = "Use to choose whether Cadence routines to CLOGenerate, CLOVerify, or no CLO work"; }
            TIZSetupRes { __Type = BOOLEAN; __Comment = "Boolean Pass\/Fail result of Auto-Z OPENS test"; }
            TIZSetupPassNumPins { __Type = SCALAR; __Comment = "Number of pins that pass the ZSetup OPENS test"; }
            TIZSetupFailNumPins { __Type = SCALAR; __Comment = "Number of pins that pass the ZSetup OPENS test"; }
            TIZSetupCurrentPin { __Type = PIN; __Comment = "Pin being looped on in ZSetup OPENS test"; }
            TIOvertravel { __Type = SCALAR; __Comment = "Prober overtravel past ZSetup ALLPINS detect"; }
            TIFlatOrientation { __Type = SCALAR; __Comment = "Wafer flat orientation"; }
            TIMiniDiagsPassPins { __Type = PIN; __Comment = "Pins that pass the MiniDiags test"; }
            TIMiniDiagsFailPins { __Type = PIN; __Comment = "Pins that fail the MiniDiags test"; }
            TIZSetupPassTCPin { __Type = STRING; __Comment = "Tester Channel pins that pass"; }
            TIZSetupFailTCPin { __Type = STRING; __Comment = "Tester Channel pins that pass"; }
            TIZSetupPassPin { __Type = STRING; __Comment = "device pins that pass"; }
            TIZSetupFailPin { __Type = STRING; __Comment = "device pins that  fail"; }
            TIZSetupFailPinName { __Type = STRING; __Comment = "Fail Pin Name"; }
            TIZSetupPassPinName { __Type = STRING; __Comment = "pass Pin Name"; }
            TIMaterialID { __Type = STRING; __Comment = "Material ID from 2D bar code"; }
            TIProberDeviceFile { __Type = STRING; __Comment = "Prober setup file name"; }
            TIPINPKG { __Type = STRING; __Comment = "Spec Pin Package type"; }
            TIALLSUPPLIES { __Type = PIN; __Comment = "Supply Pins"; }
            MINIDIAGPINS { __Type = PIN; __Comment = "MiniDiags Pins"; }
            TICheckMiniDiagPins { __Type = BOOLEAN; __Comment = "Perform MiniDiags Pins checking"; }
            MINIDIAGALLINS { __Type = PIN; __Comment = "MiniDiag ALLIN Pins"; }
            MINIDIAGALLIOS { __Type = PIN; __Comment = "MiniDiag ALLIO Pins"; }
            MINIDIAGALLOUTS { __Type = PIN; __Comment = "MiniDiag ALLOUT Pins"; }
            MINIDIAGDCLINS { __Type = PIN; __Comment = "ALLINS Pins"; }
            MINIDIAGDCLIOS { __Type = PIN; __Comment = "ALLIOS Pins"; }
            MINIDIAGDCLOUTS { __Type = PIN; __Comment = "ALLOUTS Pins"; }
            MINIDIAGPINCTR { __Type = SCALAR; __Comment = "Pin Counter"; }
            ONEMINIDIAGPIN { __Type = PIN; __Comment = "One MiniDiag Pin"; }
            ONEMINIDIAGPINTYPE { __Type = STRING; __Comment = "One MiniDiag PinType"; }
            ONEMINIDIAGPINNAME { __Type = STRING; __Comment = "One MiniDiag PinName"; }
            ONEMINIDIAGTCHAN { __Type = STRING; __Comment = "One MiniDiag Chan"; }
            MINIDIAGVILMIN { __Type = V; __Comment = "min VIL "; }
            MINIDIAGVILMAX { __Type = V; __Comment = "max VIL "; }
            MINIDIAGVIHMIN { __Type = V; __Comment = "min VIH "; }
            MINIDIAGVIHMAX { __Type = V; __Comment = "max VIH "; }
            MINIDIAGIOLMIN { __Type = A; __Comment = "min IOL "; }
            MINIDIAGIOLMAX { __Type = A; __Comment = "max IOL "; }
            MINIDIAGIOHMIN { __Type = A; __Comment = "min IOH "; }
            MINIDIAGIOHMAX { __Type = A; __Comment = "max IOH "; }
            MINIDIAGVREFMIN { __Type = V; __Comment = "min VREF "; }
            MINIDIAGVREFMAX { __Type = V; __Comment = "max VREF "; }
            MINIDIAGPOSITION { __Type = STRING; __Comment = "Start\/Mid\/EndOfLot minidiag run"; }
            MINIDIAGSUPPLYCOMP { __Type = SCALAR; __Comment = "max Supply Compensation"; }
            MINIDIAGSUPPLYMINV { __Type = SCALAR; __Comment = "min Supply Voltage"; }
            MINIDIAGSUPPLYMAXV { __Type = SCALAR; __Comment = "max Supply Voltage"; }
            MINIDIAGSUPPLYMINI { __Type = SCALAR; __Comment = "min Supply Current"; }
            MINIDIAGSUPPLYMAXI { __Type = SCALAR; __Comment = "max Supply Current"; }
            MINIDIAGGND { __Type = BOOLEAN; __Comment = "Check for gnd pin"; }
            CADENCEDLOGPINNAME { __Type = STRING; __Comment = "PinName string for passing back to Cadence"; }
            TIExecCTCSStatus { __Type = BOOLEAN; __Comment = "Check CTCS Error Status"; }
            CTCS_Enabled { __Type = BOOLEAN; __Comment = "Set TRUE when CTCS Started"; }
            CTCS_Error { __Type = BOOLEAN; __Comment = "Error State when TRUE"; }
    }
}

__Mask TIGlobalsMask {
    __MaskDefault = Typ;
    __Spec = TIGlobals;
    TIBoardCheckResult = Meas;
    TIMiniDiagsResult = Meas;
    TICLOEnable = Meas;
    TICLOVerified = Meas;
    TIZSetupPassNumPins = Meas;
    TIZSetupFailNumPins = Meas;
    TIALLSUPPLIES = Meas;
    MINIDIAGPINS = Meas;
    TICheckMiniDiagPins = Meas;
    MINIDIAGALLINS = Meas;
    MINIDIAGALLIOS = Meas;
    MINIDIAGALLOUTS = Meas;
    MINIDIAGDCLINS = Meas;
    MINIDIAGDCLIOS = Meas;
    MINIDIAGDCLOUTS = Meas;
    MINIDIAGPINCTR = Meas;
    ONEMINIDIAGPIN = Meas;
    ONEMINIDIAGPINTYPE = Meas;
    ONEMINIDIAGPINNAME = Meas;
    ONEMINIDIAGTCHAN = Meas;
    MINIDIAGVILMIN = Meas;
    MINIDIAGVILMAX = Meas;
    MINIDIAGVIHMIN = Meas;
    MINIDIAGVIHMAX = Meas;
    MINIDIAGIOLMIN = Meas;
    MINIDIAGIOLMAX = Meas;
    MINIDIAGIOHMIN = Meas;
    MINIDIAGIOHMAX = Meas;
    MINIDIAGVREFMIN = Meas;
    MINIDIAGVREFMAX = Meas;
    MINIDIAGSUPPLYCOMP = Meas;
    MINIDIAGSUPPLYMINV = Meas;
    MINIDIAGSUPPLYMAXV = Meas;
    MINIDIAGSUPPLYMINI = Meas;
    MINIDIAGSUPPLYMAXI = Meas;
    MINIDIAGGND = Meas;
    CADENCEDLOGPINNAME = Meas;
    CTCS_Enabled = Meas;
    CTCS_Error = Meas;
}

__Spec TIGlobalVars {
    __Category TIVariables {
        TIScreenPrint         = "FALSE";
        TIDebug               = "FALSE";
        TIStandardLoad        = "FALSE";
        TIZSetupInProgress    = "FALSE";
        TIReinsertBinList     = "''";
        TINoReinsertBinList   = "''";
        TISCMType             = "''";
        TIFamilyBoardID       = "''";
        TIFBIDSerialNumber    = "''";
        TIFBIDRevision        = "''";
        TIFBIDPartNumber      = "''";
        TIFBIDVariation       = "''";
        TILoadBoardID         = "''";
        TILBIDSerialNumber    = "''";
        TILBIDRevision        = "''";
        TILBIDPartNumber      = "0";
        TILBIDVariation       = "0";
        TIAutogenRev          = "NoAutogenRev";
    }
    __ParamGlobals {
            TIScreenPrint { __Type = BOOLEAN; __Comment = "Used to select various screen logging modes"; }
            TIDebug { __Type = BOOLEAN; __Comment = "Used to select various screen logging modes"; }
            TIStandardLoad { __Type = BOOLEAN; __Comment = "Verifies standard load process used"; }
            TIZSetupInProgress { __Type = BOOLEAN; __Comment = "Controls operation of ZSetup routine"; }
            TIZSetupPins { __Type = PIN; __Comment = "Controls which pins used in ZSetup routine"; }
            TIReinsertBinList { __Type = STRING; __Comment = "List of Bins for which Reinsert is enabled"; }
            TINoReinsertBinList { __Type = STRING; __Comment = "List of Bins for which Reinsert is disallowed"; }
            TISCMType { __Type = STRING; __Comment = "SCM __Type read by TIReadSCM"; }
            TIFamilyBoardID { __Type = STRING; __Comment = "FamilyBoard ID read from the L\/B EEPROM"; }
            TIFBIDSerialNumber { __Type = STRING; __Comment = "Family Board EEPROM Serial Number"; }
            TIFBIDRevision { __Type = STRING; __Comment = "Family Board EEPROM Revision"; }
            TIFBIDPartNumber { __Type = STRING; __Comment = "Family Board EEPROM Part Number"; }
            TIFBIDVariation { __Type = STRING; __Comment = "Family Board EEPROM Variation"; }
            TILoadBoardID { __Type = STRING; __Comment = "LoadBoard ID read from the L\/B EEPROM"; }
            TILBIDSerialNumber { __Type = STRING; __Comment = "LBID EEPROM Serial Number"; }
            TILBIDRevision { __Type = STRING; __Comment = "LBID EEPROM Revision"; }
            TILBIDPartNumber { __Type = SCALAR; __Comment = "LBID EEPROM Part Number"; }
            TILBIDVariation { __Type = SCALAR; __Comment = "LBID EEPROM Variation"; }
            TIAutogenRev { __Type = STRING; __Comment = "Revision of AutoGen used to generate program"; }
    }
}

__Mask TIGlobalVarsMask {
    TIScreenPrint = Meas;
    TIDebug = Meas;
    TIStandardLoad = Meas;
    TIZSetupInProgress = Meas;
    TIZSetupPins = Meas;
    TIReinsertBinList = Meas;
    TINoReinsertBinList = Meas;
    TISCMType = Meas;
    TIFamilyBoardID = Meas;
    TIFBIDSerialNumber = Meas;
    TIFBIDRevision = Meas;
    TIFBIDPartNumber = Meas;
    TIFBIDVariation = Meas;
    TILoadBoardID = Meas;
    TILBIDSerialNumber = Meas;
    TILBIDRevision = Meas;
    TILBIDPartNumber = Meas;
    TILBIDVariation = Meas;
    TIAutogenRev = Meas;
}
