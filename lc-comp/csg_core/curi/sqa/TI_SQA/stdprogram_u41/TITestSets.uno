Unison:U1.0b:S5.1;

                            /* 5.7 */

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TITestSets.evo                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     10/07/00    First release of TITestSets          ***/
/***  dvo   1.2     10/15/00    Add TIGlobals spec to LoadOpInputs   ***/
/***  dvo   1.3     10/15/00    Add support for TIEnums and enums.evo***/
/***  dvo   1.4     10/15/00    Change Enums.evo to enums.evo        ***/
/***  dvo   1.5     10/15/00    Add placeholder MiniDiags test       ***/
/***  dvo   1.6     10/16/00    Point to /u/TI_apps directory        ***/
/***  dvo   1.7     10/16/00    Add SelectUpdatedSpecs to try to get ***/
/***                            all objects updated before pat load  ***/
/***  dvo   1.8     08/29/01    Add tests for ZSetup, placeholder for***/
/***                            MiniDiags tests                      ***/
/***  dvo   1.9     08/30/01    Add ZSetupTestMain                   ***/
/***  dvo   1.10    08/30/01    Add Entry Mask to ZSetupTestMain     ***/
/***  dvo   1.11    08/30/01    Add MiniDiagsFinish to disconnect    ***/
/***  dvo   1.12    08/30/01    ZSetupTest debug                     ***/
/***  dvo   1.13    08/30/01    Finish debug of ZSetupTest on tester ***/
/***  dvo   1.14    09/12/01    Add TIZSetupInProgress so progress   ***/
/***                            can be monitored from TIHandler EIM  ***/
/***  dvo   1.15    09/12/01    Complete debug of TIZSetupTest       ***/
/***  dvo   1.16    09/13/01    Select new TIGlobalVars in test      ***/
/***                            SelectUpdatedSpecs                   ***/
/***  dvo   1.17    09/14/01    Add TIInitializeVariables            ***/
/***  dvo   1.18    09/15/01    Add TIReadLoadBoardID                ***/
/***  dvo   1.19    10/12/01    Fix ZSetupOpens, the APPLY was       ***/
/***                            causing too high current             ***/
/***  dvo   1.20    10/12/01    More debug of ZSetupOpens.           ***/
/***  dvo   1.21    10/19/01    Turn off LoadBoardID for now         ***/
/***  dvo   1.22    10/19/01    Update ZSetupTest to use new         ***/
/***                            TIZSetupPins PinList                 ***/
/***  dvo   1.23    02/15/02    Inhibit last Print statement in ZTest***/
/***  dvo   1.24    05/13/02    Update ZSetupTest to use PinList     ***/
/***                            TIZSetupCurrentPin                   ***/
/***  wbb   1.25    06/14/02    Add PinGet to get real pins for autoZ***/
/***  dvo   1.26    06/15/02    Initialize TIBoardCheckResult and    ***/
/***                            TIMiniDiagsResult                    ***/
/***  wbb   1.27    06/17/02    Initialize TIZSetupPassTCPins        ***/
/***  wbb   1.28    06/17/02    Remove wbenitez in path              ***/
/***  wbb   1.29    06/18/02    Add Pin Name call                    ***/
/***  dvo   1.30    07/01/02    Move AddEnums calls to ProcessStart  ***/
/***  dvo   1.31    08/04/02    Move TIClearRestartFlow to MicroFlow ***/
/***                            TIInitializeVariables                ***/
/***  wbb   1.32    10/10/02    Add PinMakeArray for autoZ           ***/
/***  dvo   1.33    03/12/03    Serialize ZSetupTest for multisite   ***/
/***  dvo   1.34    03/15/03    Finish multisite ZSetupTest debug    ***/
/***  dvo   1.35    04/15/03    Speed up AutoZ by doing parallel pin ***/
/***                            test before first touch              ***/
/***  wbb   1.36    07/09/03    Add PinMakeInit call                 ***/
/***  dvo   1.37    05/28/04    Add MiniDiagsTest                    ***/
/***  dvo   1.38    07/01/04    Update with new TIReadLoadBoardID    ***/
/***  dvo   1.39    07/09/04    Load LBIDs into TILoadBoardID        ***/
/***  dvo   1.40    07/13/04    Fix TILoadBoardID assignment         ***/
/***  dvo   1.41    07/13/04    Remove leading blank in TILoadBoardID***/
/***  dvo   1.42    07/26/04    Initialize TIMiniDiagsResults to TRUE***/
/***                            in MiniDiagsSetup                    ***/
/***  dvo   1.43    08/10/04    Initialize TILoadBoardID with the    ***/
/***                            subvariables only.                   ***/
/***  dvo   1.44    08/12/04    Add TIZSetupDC to TIZSetupTestMain   ***/
/***                            to ensure loads are off              ***/
/***  dvo   1.45    08/20/04    Change TILoadBoardID for R11 issue   ***/
/***  dvo   1.46    08/20/04    Change TILoadBoardID for R12         ***/
/***  dvo   1.47    09/03/04    Use full path of TILoadBoardID.tmod  ***/
/***  dvo   1.48    09/13/04    Change TILoadBoardID for R11 issue   ***/
/***  dvo   1.49    08/20/04    Change TILoadBoardID for R12         ***/
/***  dvo   1.50    09/30/04    Change range and limits in TIZSetup  ***/
/***                            for VX4                              ***/
/***  dvo   1.51    09/30/04    Change TILoadBoardID for R11 issue   ***/
/***  dvo   1.52    09/30/04    Change TILoadBoardID for R12         ***/
/***  dvo   1.53    03/29/05    Complete initial integration of M/S  ***/
/***                            MiniDiags tests                      ***/
/***  dvo   1.54    06/28/05    Correct error introduced in 1.53 in  ***/
/***                            MiniDiagsSetup port expression 0 back***/
/***                            to TIExecMiniDiags                   ***/
/***  dvo   1.55    01/02/06    MiniDiags stbility and text datalog  ***/
/***                            addition                             ***/
/***  dvo   1.56    01/19/06    Change '_' to '-' in LBID            ***/
/***  dvo   1.57    04/12/06    Add ALLPINS "Voltage REMOVE" function***/
/***                            to TIZSetupTest routine to release   ***/
/***                            PPMU                                 ***/
/***  dvo   1.58    02/01/07    Add support to read LoadBoardID in   ***/
/***                            a MiniDiags flow option              ***/
/***  lah   1.59    02/01/08    Added TResourceMF to TILoadBoardID   ***/
/***                            exit object                          ***/
/***                            Added TResourceMF MicroFlow          ***/
/***  dvo   1.60    02/20/08    Change max_expected_current to 1mA   ***/
/***                            in TIZSetupTest to avoid hotswitch   ***/
/***                            of range relays                      ***/
/***  lah   1.61    05/27/08    Removed TResourceMF from TIReadLoad- ***/
/***                            BoardID exit object                  ***/
/***  rhq   1.62    06/17/08    Initialize MINIDIAGALLINS,           ***/
/***                            MINIDIAGALLOUTS, MINIDIAGALLIOS      ***/
/***                            and MINIDIAGPINCTR                   ***/
/***  dvo   1.63    07/01/08    Initialize TICLOEnable to FALSE      ***/
/***  dvo   1.64    09/22/08    Add capability to read SCM type      ***/
/***  dvo   1.65    09/24/08    Only read SCM type on HF/HFi testers ***/
/***  dvo   1.66    09/26/08    Fully qualify TIReadSCM.tmod pathname***/
/***  dvo   1.67    06/28/10    Add TILoadSupportModules to pull in  ***/
/***                            various Cadence ".mod" files         ***/
/***  dvo   1.68    06/29/10    Save SCM/Adapter ID info to TIFBID   ***/
/***  dvo   1.69    06/30/10    Fix TICadenceSupport pathname        ***/
/***  dvo   1.70    07/08/10    Fix TIFBSerialNumber assignment      ***/
/***  cac  U1.0     03/10/11    Translated the evo file to Unison    ***/
/***                                                                 ***/
/***********************************************************************/



__Test LoadOperatorInputs {
    __Mask[0] = TIGlobalsMask;
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Block1;
        __TestMethod {
            __Name = ReadOperatorInputs;
        }
    }
}

__Test SelectUpdatedSpecs {
    __Mask[0] = TIGlobalsMask;
    __Mask[1] = TIGlobalVarsMask;
    __Entry[0] = InitializeVariables;
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}


__Test MiniDiagsSetup {
    __PortExpression[0] = __Expression { __String = "TIExecMiniDiags"; }
    __PortExpression[1] = __Expression { __String = "TIExecZTest"; }
    __PortExpression[2] = __Expression { __String = "TIExecLoadBoardID"; }
    __PortExpression[3] = __Expression { __String = "TRUE"; }
    __PortAction[0] = __Expression { __String = "TRUE->TIMiniDiagsResult"; }
    __Block[0] = {
        __Title = MyBlock0;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = LTXC::Connections;
            TestPins = __Expression { __String = "ALLPINS"; }
            PinControl = __Expression { __String = "CONNECTION_ENUM:DISCONNECT_FROM_DUT"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            ExecuteSitesSerially = __Expression { __String = "FALSE"; }
        }
    }
}


__Test MiniDiagsFinish {
    __Mask[0] = TIGlobalsMask;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = ".Result = TM_RESULT:TM_FAIL"; }
    __Block[0] = {
        __Title = MyBlock0;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = LTXC::Connections;
            TestPins = __Expression { __String = "ALLPINS"; }
            PinControl = __Expression { __String = "CONNECTION_ENUM:DISCONNECT_FROM_DUT"; }
        }
    }
}

__Test TIZSetupTestMain {
    __Mask[0] = TIGlobalsMask;
    __Entry[0] = PinMakeInitFunc;
    __Entry[1] = TIZSetupDC;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Block0;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = LTXC::GenericTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            SimulateRowResults = __Expression { __String = "FALSE"; }
            ExecuteSitesSerially = __Expression { __String = "FALSE"; }
            __ArrayOfGroup {
                __ArrayOf = RowEnable;
                __ArrayOf = RowObject;
                __ArrayOf = OverrideRowFails;
                __ArrayOf = RowResult;
                __Row  {
                    RowEnable = __Expression { __String = "true"; }
                    RowObject = __Expression { __String = "&TIZSetupTestFunc"; }
                    OverrideRowFails = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
}


__FunctionCall TIZSetupTestFunc {
    __WrapCells = __True;
    __Function = TIZSetupTest;
    AutoZPins =  __Expression { __String = "ALLPINS"; }
}


__FunctionCall InitializeVariables {
    __WrapCells = __True;
    __Function = TIInitializeVariables;
}


__FunctionCall PinMakeInitFunc {
    __WrapCells = __True;
    __Function = PinMakeArrayInit;
    PinName = __Expression { __String = "'p1'"; }
    TCNum = __Expression { __String = "'p2'"; }
    PinNum = __Expression { __String = "'p3'"; }
    PFflag = __Expression { __String = "'p4'"; }
}

__Test TIReadLoadBoardID {
    __Mask[0] = TIGlobalsMask;
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[0] = __Expression { __String = "strcat(TILBIDSerialNumber, '-',TIitoa(TILBIDPartNumber), '-', TILBIDRevision)->TILoadBoardID"; }
    __Block[0] = {
        __Title = Block1;
        __WrapCells = __True;
        __TestMethod {
            __Name = TILoadBoardCheck;
            MinorID = __Expression { __String = "0"; }
            Serial_Number = __Expression { __String = "skip(strtok(#, ' ')->TILBIDSerialNumber)"; __Mode = Output; }
            Revision = __Expression { __String = "strtok(#, ' ')->TILBIDRevision"; __Mode = Output; }
            Part_Number = __Expression { __String = "#->TILBIDPartNumber"; __Mode = Output; }
            Variation = __Expression { __String = "#->TILBIDVariation"; __Mode = Output; }
        }
    }
}


__Test TIReadSCMType {
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Block1;
        __WrapCells = __True;
    }
}


__Test TILoadSupportModules {
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}


__FunctionCall TResourceMF {
    __WrapCells = __True;
}
