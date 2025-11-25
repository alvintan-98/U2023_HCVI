Unison:SyntaxRevision1909.3;
__PinType Input_Pin {
    __Type = DigitalPin;
}
__AdapterBoard Adapt {
    __Pin { __Name = Lonely; __Ppid = "1"; __XCoord = (360,240); __Shape = 16; __PinType = Input_Pin; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_1; __SlotChannel[3] = Slot16.DP_2; __SlotChannel[4] = Slot16.DP_3; __SlotChannel[5] = Slot16.DP_4; }
    }
    __Background {
        __Data = (3,0,460,208,146,170,15,3,1,0,281,237,0,0,1,1);
    }
    __MaxSite = 5;
    __SyncToConfig = __True;
}
__PinGroup in_pins {
    __Group = __Expression { __String = " Lonely"; }
}
__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    OnWaferStart = main_OnWaferStart;
    OnWaferEnd = main_OnWaferEnd;
    __LoopNotify = __False;
}
__Bin PassAll {
    __Number = 0;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__TestProg Simple {
    __ParamCheck = 0;
        __AdapterBoard = Adapt;
        __Flow = main;
        __BinMap = Simple_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__Bin FailShorts {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}


__SubFlow main_OnStart {
    __Node main_OnStart_0_0 {
        __XCoord = (74,52);
        __Port[0] {
            __PortPosition = 3;
        }
        __InputPosition = 0;
        __TestID = "1";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_11 {
        __XCoord = (340,53);
        __Port[0] {
            __PortPosition = 3;
        }
        __Port[1] {
            __PortPosition = 7;
        }
        __InputPosition = 0;
        __TestID = "6";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node PassAll_12 {
        __XCoord = (490,105);
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassAll;
    }
    __Node FailShorts_13 {
        __XCoord = (256,239);
        __InputPosition = 0;
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailShorts;
    }
    __StartNode = main_OnStart_0_0;
    __PortConnections {
        main_OnStart_0_0 __Port[0] = FlowNode_11;
        FlowNode_11 __Port[0] = PassAll_12;
        FlowNode_11 __Port[1] = FailShorts_13;
    }
}
__SubFlow main_OnWaferStart {
    __Node main_OnWaferStart_0_1 {
        __XCoord = (395,72);
        __InputPosition = 0;
        __TestID = "3";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferStart_0_1;
}
__SubFlow main_OnWaferEnd {
    __Node main_OnWaferEnd_0_2 {
        __XCoord = (561,126);
        __TestID = "4";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferEnd_0_2;
}


__BinMap Simple_BM {
    __Bin PassAll = 1;
    __Bin FailShorts = 10;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_19 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_19;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
