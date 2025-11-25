Unison:U1.0b:S5.1;
                            
                            /* 5.7 */

/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFlows.evo                
        VERSION NO.     : U1.0
        FILE CREATED    : 02/18/11 14:03:48
        PREVIOUS DELTA  : 06/28/10 19:49:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFlows.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFlows.evo                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     10/07/00    First release of TIFlows to standard ***/
/***  dvo   1.2     10/15/00    Add support for TIEnums and enums.evo***/
/***  dvo   1.3     10/19/00    Add UserOnReset to TIOnReset flow    ***/
/***  dvo   1.4     11/28/00    Add TIOnRunTimeError                 ***/
/***  dvo   1.5     01/16/01    Add SelectUpdatedSpecs to OnLoad     ***/
/***  dvo   1.6     08/29/01    Add basic MiniDiags/ZSetup flows     ***/
/***  dvo   1.7     08/30/01    Add call to ZSetupTestMain           ***/
/***  dvo   1.8     08/30/01    Add MiniDiagsFlow                    ***/
/***  dvo   1.9     08/30/01    Add MiniDiagsFinish to flow          ***/
/***  dvo   1.10    09/14/01    Remove _0 from PortSelect (R10.8 fix)***/
/***  dvo   1.11    09/15/01    Add TIReadLoadBoardID in OnLoad      ***/
/***  dvo   1.12    07/01/02    Move AddEnums calls to ProcessStart  ***/
/***  dvo   1.13    08/03/02    Add TIClearRestartFlow to OnLoad     ***/
/***  dvo   1.14    08/04/02    Move TIClearRestartFlow to MicroFlow ***/
/***                            TIInitializeVariables                ***/
/***  dvo   1.15    04/03/03    Remove all TestIds                   ***/
/***  dvo   1.16    05/28/04    Add DigitalPinMiniDiags              ***/
/***  dvo   1.17    05/28/04    Add TILoadBoardID.tmod to OnLoad     ***/
/***  dvo   1.18    05/28/04    Change path to TILoadBoardID to std  ***/
/***  dvo   1.19    07/01/04    Update with new TIReadLoadBoardID    ***/
/***  dvo   1.20    03/29/05    Complete initial integration of M/S  ***/
/***                            MiniDiags tests                      ***/
/***  dvo   1.21    05/07/05    Add TISMSInitTest to TIOnLoad        ***/
/***  dvo   1.22    05/07/05    Add TIOnUnload flow                  ***/
/***  dvo   1.23    06/24/05    Disconnect CPS/SMS flows for now     ***/
/***  dvo   1.24    09/09/05    Remove SMSInit from OnLoad; Add SMS  ***/
/***                            test to MiniDiagFlow; Remove all     ***/
/***                            TestIds                              ***/
/***  dvo   1.25    09/15/05    Disconnect SMSMiniDiags from flow    ***/
/***  lah   1.26    10/04/05	Added TIOnReset back into flow       ***/
/***  dvo   1.27    02/01/07    Add support to read LoadBoardID in   ***/
/***                            a MiniDiags flow option; Change fail ***/
/***                            exit expression on ZSetupTest to TRUE***/
/***                            to ensure a fully qualified exit path***/
/***  dvo   1.28    01/15/08    Add CPS MiniDiags                    ***/
/***  dvo   1.29    01/08/08    Remove all TestIds                   ***/
/***  lah   1.30    05/27/08    Added TIResourceMF 2 TIOnUnload      ***/
/***  dvo   1.31    09/22/08    Add capability to read SCM type      ***/
/***  dvo   1.32    06/28/10    Add TILoadSupportModules to pull in  ***/
/***  cac  U1.0     03/10/11    Translated the evo file to Unison    ***/
/***                            various Cadence ".mod" files         ***/
/***                                                                 ***/
/***********************************************************************/


__SubFlow MiniDiags {
    __Node MiniDiagsSetup_232 {
        __XCoord = (43,41);
        __Port[0] {
            __PortPosition = 92;
        }
        __Port[1] {
            __PortPosition = 130;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __Port[3] {
            __PortPosition = 52;
        }
        __InputPosition = 0;
        __TestID = "7000000";
        __Exec = MiniDiagsSetup;
    }
    __Node MiniDiagsFlow_233 {
        __XCoord = (223,68);
        __Port[0] {
            __PortPosition = 93;
        }
        __Port[1] {
            __PortPosition = 93;
        }
        __InputPosition = 272;
        __TestID = "";
        __PortSelect = "TRUE";
        __PortNumber = 0;
        __Exec = MiniDiagsFlow;
    }
    __Node TIZSetupTestMain_234 {
        __XCoord = (178,171);
        __Port[0] {
            __PortPosition = 74;
        }
        __Port[1] {
            __PortPosition = 74;
        }
        __InputPosition = 0;
        __TestID = "19000000";
        __Exec = TIZSetupTestMain;
    }
    __Node MiniDiagsFinish_235 {
        __XCoord = (687,29);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 254;
        __TestID = "20000000";
        __Exec = MiniDiagsFinish;
    }
    __Node TIReadLoadBoardID_236 {
        __XCoord = (109,250);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "21000000";
        __Exec = TIReadLoadBoardID;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = MiniDiagsSetup_232;
    __PortConnections {
        MiniDiagsSetup_232 __Port[0] = MiniDiagsFlow_233;
        MiniDiagsSetup_232 __Port[1] = TIZSetupTestMain_234;
        MiniDiagsSetup_232 __Port[2] = TIReadLoadBoardID_236;
        MiniDiagsSetup_232 __Port[3] = MiniDiagsFinish_235;
        MiniDiagsFlow_233 __Port[0] = MiniDiagsFinish_235;
        MiniDiagsFlow_233 __Port[1] = MiniDiagsFinish_235;
        TIZSetupTestMain_234 __Port[0] = MiniDiagsFinish_235;
        TIZSetupTestMain_234 __Port[1] = MiniDiagsFinish_235;
        TIReadLoadBoardID_236 __Port[0] = MiniDiagsFinish_235;
        TIReadLoadBoardID_236 __Port[1] = MiniDiagsFinish_235;
    }
}

/*** New MiniDiags Flow  ***/
__SubFlow MiniDiagsFlow {
    __Node DigitalPinMiniDiags_237 {
        __XCoord = (80,40);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 111;
        }
        __InputPosition = 0;
        __TestID = "";
        __Exec = DigitalPinMiniDiags;
    }
    __Node FlowNode_238 {
        __XCoord = (589,56);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 258;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node TICPSMiniDiagTest_239 {
        __XCoord = (297,118);
        __Port[0] {
            __PortPosition = 74;
        }
        __Port[1] {
            __PortPosition = 101;
        }
        __InputPosition = 278;
        __TestID = "17000000";
        __Exec = TICPSMiniDiagTest;
    }
    __Node TISMSMiniDiagTest_240 {
        __XCoord = (440,113);
        __Port[0] {
            __PortPosition = 74;
        }
        __Port[1] {
            __PortPosition = 107;
        }
        __InputPosition = 271;
        __TestID = "18000000";
        __Exec = TISMSMiniDiagTest;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = DigitalPinMiniDiags_237;
    __PortConnections {
        DigitalPinMiniDiags_237 __Port[0] = TICPSMiniDiagTest_239;
        DigitalPinMiniDiags_237 __Port[1] = FlowNode_238;
        TICPSMiniDiagTest_239 __Port[0] = FlowNode_238;
        TICPSMiniDiagTest_239 __Port[1] = FlowNode_238;
        TISMSMiniDiagTest_240 __Port[0] = FlowNode_238;
        TISMSMiniDiagTest_240 __Port[1] = FlowNode_238;
    }
}


__SubFlow TIOnReset {
    __Node UserOnReset_241 {
        __XCoord = (30,41);
        __InputPosition = 0;
        __TestID = "";
        __Exec = UserOnReset;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = UserOnReset_241;
}

__SubFlow TIOnLoad {
    __Node UserOnLoad_242 {
        __XCoord = (824,33);
        __InputPosition = 265;
        __TestID = "";
        __Exec = UserOnLoad;
    }
    __Node LoadOperatorInputs_243 {
        __XCoord = (43,34);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 281;
        __TestID = "1000000";
        __Exec = LoadOperatorInputs;
    }
    __Node SelectUpdatedSpecs_244 {
        __XCoord = (173,34);
        __Port[0] {
            __PortPosition = 97;
        }
        __InputPosition = 268;
        __TestID = "2000000";
        __Exec = SelectUpdatedSpecs;
    }
    __Node TIReadLoadBoardID_245 {
        __XCoord = (461,38);
        __Port[0] {
            __PortPosition = 94;
        }
        __InputPosition = 271;
        __TestID = "3000000";
        __Exec = TIReadLoadBoardID;
    }
    __Node TIReadSCMType_246 {
        __XCoord = (632,35);
        __Port[0] {
            __PortPosition = 94;
        }
        __InputPosition = 265;
        __TestID = "4000000";
        __Exec = TIReadSCMType;
    }
    __Node TILoadSupportModules_247 {
        __XCoord = (303,37);
        __Port[0] {
            __PortPosition = 91;
        }
        __InputPosition = 270;
        __TestID = "5000000";
        __Exec = TILoadSupportModules;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = LoadOperatorInputs_243;
    __PortConnections {
        LoadOperatorInputs_243 __Port[0] = SelectUpdatedSpecs_244;
        SelectUpdatedSpecs_244 __Port[0] = TILoadSupportModules_247;
        TIReadLoadBoardID_245 __Port[0] = TIReadSCMType_246;
        TIReadSCMType_246 __Port[0] = UserOnLoad_242;
        TILoadSupportModules_247 __Port[0] = TIReadLoadBoardID_245;
    }
}

__SubFlow TIOnRestart {
    __Node UserOnRestart_248 {
        __XCoord = (13,45);
        __InputPosition = 0;
        __TestID = "";
        __Exec = UserOnRestart;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = UserOnRestart_248;
}

__SubFlow TIOnInitFlow {
    __Node UserOnInitFlow_249 {
        __XCoord = (17,42);
        __InputPosition = 0;
        __TestID = "";
        __Exec = UserOnInitFlow;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = UserOnInitFlow_249;
}

__SubFlow TIOnPowerDown {
    __Node UserOnPowerDown_250 {
        __XCoord = (27,32);
        __InputPosition = 0;
        __TestID = "";
        __Exec = UserOnPowerDown;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = UserOnPowerDown_250;
}

__SubFlow TIOnUnload {
    __TestGroup NULL_TEST_252 {
        __XCoord = (144,54);
        __Port[0] {
            __PortPosition = 81;
        }
        __Port[1] {
            __PortPosition = 114;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = MyBlock0;
                __TestMethod {
                    __Name = LTXC::GenericTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    SimulateRowResults = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __Node UserOnUnload_257 {
        __XCoord = (413,64);
        __Port[0] {
        }
        __InputPosition = 271;
        __TestID = "";
        __Exec = UserOnUnload;
    }
    __StartNode = NULL_TEST_252;
    __PortConnections {
        NULL_TEST_252 __Port[0] = UserOnUnload_257;
        NULL_TEST_252 __Port[1] = UserOnUnload_257;
    }
}
