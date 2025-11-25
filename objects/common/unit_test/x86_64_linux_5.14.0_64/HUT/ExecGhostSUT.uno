Unison:SyntaxRevision6.430000;
__TestProg ExecGhost {
    __ParamCheck = 0;
        __AdapterBoard = AdapterBoard1;
        __Flow = ILQAFlow1;
        __BinMap = BinMap;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __LimitTable = ILQALimitTable1;
        __DatalogObject[0] {
            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __Type = __Production;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __DatalogObject[1] {
            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __Type = __ILQA;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __DatalogObject[2] {
            __Method = LTXC_Datalog;
            __Format = STDF;
            __Mode = __Immediate;
            __Type = __Production;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __DatalogObject[3] {
            __Method = LTXC_Datalog;
            __Format = STDF;
            __Mode = __Immediate;
            __Type = __ILQA;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __DatalogObject[4] {
            __Method = LTXC_Datalog;
            __Format = STDF;
            __Mode = __Immediate;
            __Type = __Production;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __DatalogObject[5] {
            __Method = LTXC_Datalog;
            __Format = STDF;
            __Mode = __Immediate;
            __Type = __ILQA;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/ltx/code_templates";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
          "$CUSTOMER_DIR/unison/site/code_templates";
          "./";
        }
}
__Bin Pass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__BinMap BinMap {
    __Bin evResetBin = 55;
    __Bin evDefaultBin = 0;
    __Bin Pass = 1;
    __Bin Fail = 2;
    __Bin QADefaultBin = 3;
    __Bin QASampleBin = 4;
    __Bin evRunTimeErrorBin = 66;
}
__PinGroup AllPins {
    __Group = __Expression { __String = "Pin1+Pin2"; }
}
__PinType NullType {
    __Type = NullPin;
}
__AdapterBoard AdapterBoard1 {
	__Pin { __Name = Pin1; __XCoord = (0,0); __Shape = 0; __PinType = NullType; 
		__Connection[0] { }
	}
	__Pin { __Name = Pin2; __XCoord = (0,0); __Shape = 0; __PinType = NullType; 
		__Connection[0] { }
	}
	__MaxSite = 4;
}
__Flow ILQAFlow1 {
    OnStart = ILQASubFlow1;
    __LoopNotify = __False;
}
__SubFlow ILQASubFlow1 {
    __TestGroup ILQATestGroup1 {
        __XCoord = (59,54);
        __Port[0] {
            __PortPosition = 148;
        }
        __Port[1] {
            __PortPosition = 194;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = ILQAFunc1;
                }
            }
        }
    }
    __Node Pass_54 {
        __XCoord = (146,224);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_55 {
        __XCoord = (20,223);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = ILQATestGroup1;
    __PortConnections {
        ILQATestGroup1 __Port[0] = Pass_54;
        ILQATestGroup1 __Port[1] = Fail_55;
    }
}
__LimitTable ILQALimitTable1 {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __SoftBin;
        __QAEnable = __True;
        __QASubFlow = ILQASubFlow2;
        __QADefaultBin = QADefaultBin;
        __QAStartAfter = 5;
        __QAInterval = 4;
        __QAStopAfter = 5;
        __QARetestCount = 2;
        __QAKeepProductionPassBin = __False;
    }
}
__SubFlow ILQASubFlow2 {
    __TestGroup ILQATestGroup2 {
        __XCoord = (132,79);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "2000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = ILQAFunc2;
                }
            }
        }
    }
    __Node Fail_63 {
        __XCoord = (75,231);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __Node Pass_64 {
        __XCoord = (195,230);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __StartNode = ILQATestGroup2;
    __PortConnections {
        ILQATestGroup2 __Port[0] = Pass_64;
        ILQATestGroup2 __Port[1] = Fail_63;
    }
}
__Bin QADefaultBin {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 9;
}

__Bin QASampleBin {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Flow ILQASampleBinFlow1 {
    OnStart = ILQASampleBinSubFlow1;
    __LoopNotify = __False;
}
__SubFlow ILQASampleBinSubFlow1 {
    __TestGroup ILQASampleBinTestGroup1 {
        __XCoord = (59,54);
        __Port[0] {
            __PortPosition = 148;
        }
        __Port[1] {
            __PortPosition = 194;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = ILQAFunc1;
                }
            }
        }
    }
    __Node QASamplePass {
        __XCoord = (146,224);
        __InputPosition = 328;
        __TestID = "";
        __Exec = QASampleBin;
    }
    __Node QASampleFail {
        __XCoord = (20,223);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Pass;
    }
    __StartNode = ILQASampleBinTestGroup1;
    __PortConnections {
        ILQASampleBinTestGroup1 __Port[0] = QASamplePass;
        ILQASampleBinTestGroup1 __Port[1] = QASampleFail;
    }
}
__LimitTable ILQASampleBinLimitTable1 {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __SoftBin;
        __QAEnable = __True;
        __QASubFlow = ILQASubFlow2;
        __QADefaultBin = QADefaultBin;
        __QASampleBin = QASampleBin;
        __QAStartAfter = 5;
        __QAInterval = 4;
        __QAStopAfter = 5;
        __QARetestCount = 2;
        __QAKeepProductionPassBin = __False;
    }
}


__LimitTable SamplingLimitTable1 {
    __GBSetting = __Off;
    __FileHeader {
        __Name = "Sampling";
        __BinPriority = __SoftBin;
        __SamplingEnable = __True;
        __QAKeepProductionPassBin = __False;
    }
    __LimitStruct 3000000 {
        __Name = SamplingStruct1;
        __SamplingEnable = __True;
        __SamplingStartAfter = 16;
        __SamplingInterval = 32;
    }
}
__Flow SamplingFlow1 {
    OnStart = SamplingSubFlow1;
    __LoopNotify = __False;
}
__SubFlow SamplingSubFlow1 {
    __TestGroup SamplingTestGroup1 {
        __XCoord = (59,54);
        __Port[0] {
            __PortPosition = 148;
        }
        __Port[1] {
            __PortPosition = 194;
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = SamplingFunc1;
                    myGroup = __Expression { __String = "&SamplingTestGroup1"; }
                    myStruct = __Expression { __String = "&SamplingStruct1"; }
                }
            }
        }
    }
    __Node Pass_74 {
        __XCoord = (146,224);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_75 {
        __XCoord = (20,223);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = SamplingTestGroup1;
    __PortConnections {
        SamplingTestGroup1 __Port[0] = Pass_74;
        SamplingTestGroup1 __Port[1] = Fail_75;
    }
}

__Flow OnEndSite1 {
    OnStart = StartOnEndSite;
    OnEndSite = SiteEndSubFlow;
    __LoopNotify = __False;
}
__SubFlow StartOnEndSite {
    __TestGroup StartOnEndSiteTestGroup1 {
        __XCoord = (65,50);
        __Port[0] {
            __PortPosition = 150;
        }
        __Port[1] {
            __PortPosition = 196;
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = EndOfSiteTestFunc1;
                }
            }
            __Block[1] = {
                __Title = Block2;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = EndOfSiteTestFunc2;
                }
            }
        }
    }
    __Node Pass_76 {
        __XCoord = (155,300);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_77 {
        __XCoord = (23,220);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = StartOnEndSiteTestGroup1;
    __PortConnections {
        StartOnEndSiteTestGroup1 __Port[0] = Pass_76;
        StartOnEndSiteTestGroup1 __Port[1] = Fail_77;
    }
}

__SubFlow SiteEndSubFlow {
    __TestGroup SiteEndTestGroup1 {
        __XCoord = (70,52);
        __Port[0] {
            __PortPosition = 155;
        }
        __Port[1] {
            __PortPosition = 198;
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "TM_RESULT:TM_FAIL"; }
                __TestMethod {
                    __Name = HandleEndOfSite1;
                }
            }
        }
    }
    __Node Pass_78 {
        __XCoord = (160,300);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_79 {
        __XCoord = (25,226);
        __InputPosition = 15;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = SiteEndTestGroup1;
    __PortConnections {
        SiteEndTestGroup1 __Port[0] = Pass_78;
        SiteEndTestGroup1 __Port[1] = Fail_79;
    }
}

__Spec DCSpec {
    __Category Cat_1 {
        vil = "0V";
    }
    __ParamGlobals {
        vil { __Type = V; }
    }
}
__Mask DCMask {
    vil = Typ;
}
__PatternSetup PatSetup_1 {
}
__SyncTable SyncTable_1 {
}
__Flow OnEndSiteValidate {
    OnStart = StartSubFlow;
    OnEndSite = OnEndSiteSubFlow;
    __LoopNotify = __False;
}
__SubFlow StartSubFlow {
    __TestGroup TestGroup_1 {
        __XCoord = (65,50);
        __Port[0] {
            __PortPosition = 150;
        }
        __Port[1] {
            __PortPosition = 196;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __Exec = __Test {
            __Entry[0] = PatSetup_1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = TestFunc_1;
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = TestFunc_2;
                }
            }
            __Block[2] = {
                __Title = Block3;
                __TestMethod {
                    __Name = TestFunc_1;
                }
            }
        }
    }
    __Node Pass_176 {
        __XCoord = (155,300);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_177 {
        __XCoord = (23,220);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = TestGroup_1;
    __PortConnections {
        TestGroup_1 __Port[0] = Pass_176;
        TestGroup_1 __Port[1] = Fail_177;
    }
}
__SubFlow OnEndSiteSubFlow {
    __TestGroup TestGroup_2 {
        __XCoord = (70,52);
        __Port[0] {
            __PortPosition = 155;
        }
        __Port[1] {
            __PortPosition = 198;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat_1"; __Type = INTEGER; }
        }
        __TestID = "5000000";
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Entry[0] = PatSetup_1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = EndSiteFunc_1;
                }
            }
        }
    }
    __Node Pass_178 {
        __XCoord = (160,300);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_179 {
        __XCoord = (25,226);
        __InputPosition = 15;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = TestGroup_2;
    __PortConnections {
        TestGroup_2 __Port[0] = Pass_178;
        TestGroup_2 __Port[1] = Fail_179;
    }
}

__Bin evResetBin {
    __Number = 55;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin evRunTimeErrorBin {
    __Number = 66;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_12 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_12;
}
__SubFlow evDefaultRunTimeErrorFlow {
    __Node FlowNode_13 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evRunTimeErrorBin;
    }
    __StartNode = FlowNode_13;
}
__Flow ILQAResetFlow {
    OnStart = ILQAResetSubFlow;
    OnReset = evDefaultReset;
    OnRunTimeError = evDefaultRunTimeErrorFlow;
    __LoopNotify = __False;
}
__SubFlow ILQAResetSubFlow {
    __TestGroup ILQAResetTestGroup {
        __XCoord = (59,54);
        __Port[0] {
            __PortPosition = 148;
        }
        __Port[1] {
            __PortPosition = 194;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = ILQAFunc3;
                }
            }
        }
    }
    __Node QAPass {
        __XCoord = (146,224);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node QAFail {
        __XCoord = (20,223);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = ILQAResetTestGroup;
    __PortConnections {
        ILQAResetTestGroup __Port[0] = QAPass;
        ILQAResetTestGroup __Port[1] = QAFail;
    }
}
__LimitTable ILQAResetLimitTable {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __SoftBin;
        __QAEnable = __True;
        __QASubFlow = ILQAResetSubFlow;
        __QADefaultBin = QADefaultBin;
        __QASampleBin = Pass;
        __QAStartAfter = 4;
        __QAInterval = 1;
        __QAStopAfter = 5;
        __QAKeepProductionPassBin = __True;
        __QASampleAllSites = __True;
    }
}
__Flow WaferIncFlow {
    OnStart = WaferIncSubFlow;
    __LoopNotify = __False;
}
__SubFlow WaferIncSubFlow {
    __TestGroup WaferIncTestGroup {
        __XCoord = (59,54);
        __Port[0] {
            __PortPosition = 148;
        }
        __Port[1] {
            __PortPosition = 194;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = TestFunc;
                }
            }
        }
    }
    __Node WPass {
        __XCoord = (146,224);
        __InputPosition = 328;
        __TestID = "";
        __Exec = Pass;
    }
    __Node WFail {
        __XCoord = (20,223);
        __InputPosition = 14;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = WaferIncTestGroup;
    __PortConnections {
        WaferIncTestGroup __Port[0] = WPass;
        WaferIncTestGroup __Port[1] = WFail;
    }
}
__LimitTable SPR182040LimitTable {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __SoftBin;
        __QAEnable = __True;
        __QASubFlow = SPR182040SubF_OnStart;
        __QADefaultBin = QADefaultBin;
        __QASampleBin = Pass;
        __QAStartAfter = 4;
        __QAInterval = 1;
        __QAStopAfter = 5;
        __QAKeepProductionPassBin = __True;
        __QASampleAllSites = __True;
    }
}
__Flow SPR182040Flow {
    OnStart = SPR182040SubF_OnStart;
    OnReset = SPR182040SubF_OnReset;
    OnRunTimeError = SPR182040SubF_OnFault;
    __LoopNotify = __False;
}
__SubFlow SPR182040SubF_OnStart {
    __TestGroup SPR182040_TG {
        __XCoord = (209,160);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "..Value"; __Mode = Output; }
                __TestMethod {
                    __Name = SPR182040_Exec;
                }
            }
        }
    }
    __Node FlowNode_65 {
        __XCoord = (106,56);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __StartNode = FlowNode_65;
    __PortConnections {
        FlowNode_65 __Port[0] = SPR182040_TG;
    }
}
__SubFlow SPR182040SubF_OnReset {
    __Node FlowNode_103 {
        __XCoord = (80,37);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    }
}
__SubFlow SPR182040SubF_OnFault {
    __Node FlowNode_104 {
        __XCoord = (80,37);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    }
}
