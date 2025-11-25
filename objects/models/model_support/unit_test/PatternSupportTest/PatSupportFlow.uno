Unison:SyntaxRevision1909.3;

/*
__Test Test_0 {
    __Mask[0] = DCMask;
    __Mask[1] = ACMask;
    __Entry[0] = MPSA;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Block1;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = LTXC::FuncTest;
            TestPins = __Expression { __String = "AllPins"; }
            TestPatterns = __Expression { __String = "'MPatA'"; }
        }
    }
    __Block[1] = {
        __Title = Block2;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MPatA'"; }
        }
    }
}

*/

__Flow DiagFlow {
    OnStart = DiagFlow_OnStart;
    OnReset = evDefaultReset;
    OnInitFlow = DiagFlow_OnInitFlow;
    UsrCal = CalFlow;
    __LoopNotify = __False;
}
__SubFlow DiagFlow_OnStart {
    __Node DiagFlow_OnStart_0_0 {
        __XCoord = (121,39);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "1";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node DiagFlow_OnStart_0_1 {
        __XCoord = (121,160);
        __Port[0] {
            __PortPosition = 260;
        }
        __Port[1] {
            __PortPosition = 104;
        }
        __Port[2] {
            __PortPosition = 78;
        }
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = SubF_10MHz_OnStart;
    }
    __Node DiagFlow_OnStart_0_2 {
        __XCoord = (107,332);
        __InputPosition = 0;
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass_10MHz;
    }
    __Node DiagFlow_OnStart_0_4 {
        __XCoord = (361,280);
        __InputPosition = 0;
        __TestID = "24";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass_1MHz;
    }
    __Node DiagFlow_OnStart_0_5 {
        __XCoord = (432,130);
        __InputPosition = 0;
        __TestID = "25";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Pat1;
    }
    __StartNode = DiagFlow_OnStart_0_0;
    __PortConnections {
        DiagFlow_OnStart_0_0 __Port[0] = DiagFlow_OnStart_0_1;
        DiagFlow_OnStart_0_1 __Port[0] = DiagFlow_OnStart_0_2;
        DiagFlow_OnStart_0_1 __Port[1] = DiagFlow_OnStart_0_4;
        DiagFlow_OnStart_0_1 __Port[2] = DiagFlow_OnStart_0_5;
    }
}
__SubFlow SubF_10MHz_OnStart {
    __Node SubF_10MHz_OnStart_0_1 {
        __XCoord = (102,68);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "13";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_2 {
        __XCoord = (400,73);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "8";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_3 {
        __XCoord = (250,76);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_4 {
        __XCoord = (559,73);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_5 {
        __XCoord = (733,88);
        __InputPosition = 0;
        __TestID = "8";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_10MHz_OnStart_0_6 {
        __XCoord = (730,274);
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node FlowNode_32 {
        __XCoord = (102,240);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_33 {
        __XCoord = (141,438);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 2;
    }
    __Node FlowNode_34 {
        __XCoord = (241,245);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_35 {
        __XCoord = (402,252);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "3000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_36 {
        __XCoord = (562,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = SubF_10MHz_OnStart_0_1;
    __PortConnections {
        SubF_10MHz_OnStart_0_1 __Port[0] = SubF_10MHz_OnStart_0_3;
        SubF_10MHz_OnStart_0_1 __Port[1] = FlowNode_32;
        SubF_10MHz_OnStart_0_2 __Port[0] = SubF_10MHz_OnStart_0_4;
        SubF_10MHz_OnStart_0_2 __Port[1] = FlowNode_35;
        SubF_10MHz_OnStart_0_3 __Port[0] = SubF_10MHz_OnStart_0_2;
        SubF_10MHz_OnStart_0_3 __Port[1] = FlowNode_34;
        SubF_10MHz_OnStart_0_4 __Port[0] = SubF_10MHz_OnStart_0_5;
        SubF_10MHz_OnStart_0_4 __Port[1] = FlowNode_36;
        FlowNode_32 __Port[0] = FlowNode_34;
        FlowNode_32 __Port[1] = FlowNode_33;
        FlowNode_34 __Port[0] = FlowNode_35;
        FlowNode_34 __Port[1] = FlowNode_33;
        FlowNode_35 __Port[0] = FlowNode_36;
        FlowNode_35 __Port[1] = FlowNode_33;
        FlowNode_36 __Port[0] = SubF_10MHz_OnStart_0_6;
        FlowNode_36 __Port[1] = FlowNode_33;
    }
}
__Calibration FC1 {
}
__Bin Pass_10MHz {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow SubF_1MHz_OnStart {
    __Node SubF_1MHz_OnStart_0_0 {
        __XCoord = (154,26);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "13";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_1 {
        __XCoord = (118,140);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __Port[3] {
            __PortPosition = 220;
        }
        __Port[4] {
            __PortPosition = 240;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "15";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_2 {
        __XCoord = (315,165);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_3 {
        __XCoord = (600,160);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_4 {
        __XCoord = (720,160);
        __InputPosition = 0;
        __TestID = "17";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_1MHz_OnStart_0_5 {
        __XCoord = (601,280);
        __InputPosition = 0;
        __TestID = "18";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 5;
    }
    __Node SubF_1MHz_OnStart_0_6 {
        __XCoord = (359,40);
        __InputPosition = 0;
        __TestID = "19";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 6;
    }
    __Node SubF_1MHz_OnStart_0_7 {
        __XCoord = (400,277);
        __InputPosition = 0;
        __TestID = "20";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 4;
    }
    __Node SubF_1MHz_OnStart_0_8 {
        __XCoord = (40,276);
        __InputPosition = 0;
        __TestID = "21";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node SubF_1MHz_OnStart_0_9 {
        __XCoord = (160,278);
        __InputPosition = 0;
        __TestID = "22";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 2;
    }
    __Node SubF_1MHz_OnStart_0_10 {
        __XCoord = (280,279);
        __InputPosition = 0;
        __TestID = "23";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 3;
    }
    __StartNode = SubF_1MHz_OnStart_0_0;
    __PortConnections {
        SubF_1MHz_OnStart_0_0 __Port[0] = SubF_1MHz_OnStart_0_1;
        SubF_1MHz_OnStart_0_1 __Port[0] = SubF_1MHz_OnStart_0_2;
        SubF_1MHz_OnStart_0_1 __Port[1] = SubF_1MHz_OnStart_0_8;
        SubF_1MHz_OnStart_0_1 __Port[2] = SubF_1MHz_OnStart_0_9;
        SubF_1MHz_OnStart_0_1 __Port[3] = SubF_1MHz_OnStart_0_10;
        SubF_1MHz_OnStart_0_1 __Port[4] = SubF_1MHz_OnStart_0_6;
        SubF_1MHz_OnStart_0_2 __Port[0] = SubF_1MHz_OnStart_0_3;
        SubF_1MHz_OnStart_0_2 __Port[1] = SubF_1MHz_OnStart_0_7;
        SubF_1MHz_OnStart_0_2 __Port[2] = SubF_1MHz_OnStart_0_6;
        SubF_1MHz_OnStart_0_3 __Port[0] = SubF_1MHz_OnStart_0_4;
        SubF_1MHz_OnStart_0_3 __Port[1] = SubF_1MHz_OnStart_0_5;
        SubF_1MHz_OnStart_0_3 __Port[2] = SubF_1MHz_OnStart_0_6;
    }
}
__Bin Pass_1MHz {
    __Number = 2;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Pat1 {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Pat2 {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Auto {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Mux {
    __Number = 6;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Clk {
    __Number = 7;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin ParamFail {
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__SubFlow evDefaultReset {
    __Node evResetBin_53 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_53;
}
__Bin evResetBin {
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow DiagFlow_OnInitFlow {
    __Node DiagFlow_OnInitFlow_0_11 {
        __XCoord = (43,47);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "31";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node DiagFlow_OnInitFlow_0_12 {
        __XCoord = (234,56);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = DiagFlow_OnInitFlow_0_11;
    __PortConnections {
        DiagFlow_OnInitFlow_0_11 __Port[0] = DiagFlow_OnInitFlow_0_12;
    }
}
__SubFlow CalFlow {
}
__Flow SubF_10MHz {
    OnStart = SubF_10MHz_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__Flow SubF_1MHz {
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}


__BinMap FailsTest_BM {
    __Bin Pass_10MHz = 1;
    __Bin Pass_1MHz = 2;
    __Bin Fail_Pat1 = 3;
    __Bin Fail_Pat2 = 4;
    __Bin Fail_Auto = 5;
    __Bin Fail_Mux = 6;
    __Bin Fail_Clk = 7;
    __Bin ParamFail = 8;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
