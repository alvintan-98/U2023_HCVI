Unison:SyntaxRevision1909.3;



__Flow DiagFlow {
    OnStart = superFlow;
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
            __PortPosition = 280;
        }
        __Port[2] {
            __PortPosition = 300;
        }
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = SubF_10MHz_OnStart;
    }
    __Node DiagFlow_OnStart_0_2 {
        __XCoord = (121,279);
        __InputPosition = 0;
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass_10MHz;
    }
    __Node DiagFlow_OnStart_0_3 {
        __XCoord = (360,160);
        __Port[0] {
            __PortPosition = 240;
        }
        __Port[1] {
            __PortPosition = 320;
        }
        __Port[2] {
            __PortPosition = 340;
        }
        __Port[3] {
            __PortPosition = 360;
        }
        __Port[4] {
            __PortPosition = 300;
        }
        __Port[5] {
            __PortPosition = 260;
        }
        __Port[6] {
            __PortPosition = 280;
        }
        __InputPosition = 0;
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = SubF_1MHz_OnStart;
    }
    __Node DiagFlow_OnStart_0_4 {
        __XCoord = (361,280);
        __InputPosition = 0;
        __TestID = "24";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass_1MHz;
    }
    __Node DiagFlow_OnStart_0_5 {
        __XCoord = (361,39);
        __InputPosition = 0;
        __TestID = "25";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Cpm;
    }
    __Node DiagFlow_OnStart_0_6 {
        __XCoord = (480,39);
        __InputPosition = 0;
        __TestID = "26";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Dpm;
    }
    __Node DiagFlow_OnStart_0_7 {
        __XCoord = (601,38);
        __InputPosition = 0;
        __TestID = "27";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Auto;
    }
    __Node DiagFlow_OnStart_0_8 {
        __XCoord = (600,158);
        __InputPosition = 0;
        __TestID = "28";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Mux;
    }
    __Node DiagFlow_OnStart_0_9 {
        __XCoord = (600,280);
        __InputPosition = 0;
        __TestID = "29";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Clk;
    }
    __Node DiagFlow_OnStart_0_10 {
        __XCoord = (242,38);
        __InputPosition = 0;
        __TestID = "30";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = ParamFail;
    }
    __StartNode = DiagFlow_OnStart_0_0;
    __PortConnections {
        DiagFlow_OnStart_0_0 __Port[0] = DiagFlow_OnStart_0_1;
        DiagFlow_OnStart_0_1 __Port[0] = DiagFlow_OnStart_0_2;
        DiagFlow_OnStart_0_1 __Port[1] = DiagFlow_OnStart_0_3;
        DiagFlow_OnStart_0_1 __Port[2] = DiagFlow_OnStart_0_10;
        DiagFlow_OnStart_0_3 __Port[0] = DiagFlow_OnStart_0_4;
        DiagFlow_OnStart_0_3 __Port[1] = DiagFlow_OnStart_0_5;
        DiagFlow_OnStart_0_3 __Port[2] = DiagFlow_OnStart_0_6;
        DiagFlow_OnStart_0_3 __Port[3] = DiagFlow_OnStart_0_7;
        DiagFlow_OnStart_0_3 __Port[4] = DiagFlow_OnStart_0_8;
        DiagFlow_OnStart_0_3 __Port[5] = DiagFlow_OnStart_0_9;
        DiagFlow_OnStart_0_3 __Port[6] = DiagFlow_OnStart_0_10;
    }
}
__SubFlow SubF_10MHz_OnStart {
    __Node SubF_10MHz_OnStart_0_0 {
        __XCoord = (120,39);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "3";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_1 {
        __XCoord = (121,159);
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
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "13";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_2 {
        __XCoord = (360,159);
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
        __TestID = "8";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_3 {
        __XCoord = (600,159);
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
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_4 {
        __XCoord = (840,159);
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
        __XCoord = (960,159);
        __InputPosition = 0;
        __TestID = "8";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_10MHz_OnStart_0_6 {
        __XCoord = (481,280);
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node SubF_10MHz_OnStart_0_7 {
        __XCoord = (480,38);
        __InputPosition = 0;
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 2;
    }
    __StartNode = SubF_10MHz_OnStart_0_0;
    __PortConnections {
        SubF_10MHz_OnStart_0_0 __Port[0] = SubF_10MHz_OnStart_0_1;
        SubF_10MHz_OnStart_0_1 __Port[0] = SubF_10MHz_OnStart_0_5;
        SubF_10MHz_OnStart_0_1 __Port[1] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_1 __Port[2] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_1 __Port[3] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_1 __Port[4] = SubF_10MHz_OnStart_0_7;
        SubF_10MHz_OnStart_0_2 __Port[0] = SubF_10MHz_OnStart_0_3;
        SubF_10MHz_OnStart_0_2 __Port[1] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_2 __Port[2] = SubF_10MHz_OnStart_0_7;
        SubF_10MHz_OnStart_0_3 __Port[0] = SubF_10MHz_OnStart_0_4;
        SubF_10MHz_OnStart_0_3 __Port[1] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_3 __Port[2] = SubF_10MHz_OnStart_0_7;
        SubF_10MHz_OnStart_0_4 __Port[0] = SubF_10MHz_OnStart_0_5;
        SubF_10MHz_OnStart_0_4 __Port[1] = SubF_10MHz_OnStart_0_6;
        SubF_10MHz_OnStart_0_4 __Port[2] = SubF_10MHz_OnStart_0_7;
    }
}
__Calibration FC1 {
}
__Bin Pass_10MHz {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow SubF_1MHz_OnStart {
    __Node SubF_1MHz_OnStart_0_0 {
        __XCoord = (120,40);
        __Port[0] {
        }
        __TestID = "13";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_1 {
        __XCoord = (118,160);
        __Port[0] {
        }
        __Port[1] {
        }
        __Port[2] {
        }
        __Port[3] {
        }
        __Port[4] {
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "15";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_2 {
        __XCoord = (361,160);
        __Port[0] {
        }
        __Port[1] {
        }
        __Port[2] {
        }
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
        }
        __Port[1] {
        }
        __Port[2] {
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
        }
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_4 {
        __XCoord = (720,160);
        __TestID = "17";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_1MHz_OnStart_0_5 {
        __XCoord = (601,280);
        __TestID = "18";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 5;
    }
    __Node SubF_1MHz_OnStart_0_6 {
        __XCoord = (359,40);
        __TestID = "19";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 6;
    }
    __Node SubF_1MHz_OnStart_0_7 {
        __XCoord = (400,277);
        __TestID = "20";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 4;
    }
    __Node SubF_1MHz_OnStart_0_8 {
        __XCoord = (40,276);
        __TestID = "21";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node SubF_1MHz_OnStart_0_9 {
        __XCoord = (160,278);
        __TestID = "22";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 2;
    }
    __Node SubF_1MHz_OnStart_0_10 {
        __XCoord = (280,279);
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
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Cpm {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Dpm {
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
    __Node evResetBin_41 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_41;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow DiagFlow_OnInitFlow {
    __Node DiagFlow_OnInitFlow_0_11 {
        __XCoord = (28,615);
        __Port[0] {
        }
        __TestID = "31";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node DiagFlow_OnInitFlow_0_12 {
        __XCoord = (167,615);
        __TestID = "6";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Setup;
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
    OnStart = SubF_1MHz_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__BinMap PWTDemo_BM {
    __Bin Pass_10MHz = 1;
    __Bin Pass_1MHz = 2;
    __Bin Fail_Cpm = 3;
    __Bin Fail_Dpm = 4;
    __Bin Fail_Auto = 5;
    __Bin Fail_Mux = 6;
    __Bin Fail_Clk = 7;
    __Bin ParamFail = 8;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__TestProg NeedToSpecifyActive {
    __ParamCheck = 0;
        __AdapterBoard = Adapterboard_Site_1;
        __Flow = DiagFlow;
        __BinMap = PWTDemo_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __LimitTable = LimitTable_1;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x000019fb;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}

__Spec Variables {
    __Comment = "General purpose table of variables.";
    __Category VARS {
        Board_Id = "Array(5305,7490, 1018)";
        TesterType = "GetTesterName()";
        BaseLine = "0";
        SelectedCat = "0";
        Static_test_steps = "2";
        Int_counter = "0";
        DPM_4M = "Seq:EnterExit";
        DPM_8M = "Seq:EnterExit";
        DPM_16M = "Seq:EnterExit";
        DPM_32M = "Seq:EnterExit";
        DPM_64M = "Seq:EnterExit";
        Using_ctmu = "FALSE";
        Using_tester = "FALSE";
        Using_adapterboard = "FALSE";
        Local_rslt = "tm_rslt:PASS";
        NumPins = "NumPins(Tester_pins)";
        NumPairsPins = "NumPins(Tester_pins_pairs)";
        MissingBoards = "(NumPins > NumPairsPins)";
    }
    __ParamGlobals {
            Board_Id { __Type = SCALAR[INTEGER]; __Comment = "Adapter board with pins 0-16, 1-17, etc."; }
            _ { __Type = NONE; }
            TesterType { __Type = STRING; }
            BaseLine { __Type = SCALAR; }
            SelectedCat { __Type = SCALAR; }
            Static_test_steps { __Type = SCALAR; }
            Int_counter { __Type = SCALAR; }
            DPM_4M { __Type = Seq:; }
            DPM_8M { __Type = Seq:; }
            DPM_16M { __Type = Seq:; }
            DPM_32M { __Type = Seq:; }
            DPM_64M { __Type = Seq:; }
            Using_ctmu { __Type = BOOLEAN; }
            Using_tester { __Type = BOOLEAN; }
            Using_adapterboard { __Type = BOOLEAN; }
            Local_rslt { __Type = tm_rslt:; }
            NumPins { __Type = INTEGER; }
            NumPairsPins { __Type = INTEGER; }
            MissingBoards { __Type = BOOLEAN; }
    }
}
__Mask Globals {
    __Comment = "Enable the measure column, thus allowing parameters to work as variables.";    Board_Id = Typ;
    TesterType = Meas;
    SelectedCat = Meas;
    Static_test_steps = Typ;
    Int_counter = Meas;
    DPM_4M = Meas;
    DPM_8M = Meas;
    DPM_16M = Meas;
    DPM_32M = Meas;
    DPM_64M = Meas;
    BaseLine = Meas;
    Using_ctmu = Meas;
    Using_tester = Meas;
    Using_adapterboard = Meas;
    Local_rslt = Meas;
    NumPins = Typ;
    NumPairsPins = Typ;
    MissingBoards = Typ;
}
__Levels Entry0 {
    __Comment = "Levels set to 50% comparator levels, used for pulse width tests.";
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "All_Pins"; }
        Vil = __Expression { __String = "VIL"; }
        Vih = __Expression { __String = "VIH"; }
        Vol = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Voh = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Iol = __Expression { __String = "(VIH-VIL)/400Ohm"; }
        Ioh = __Expression { __String = "-(VIH-VIL)/400Ohm"; }
        Vref = __Expression { __String = "(VIH - VIL) / 2"; }
        Delay = __Expression { __String = "0s"; }
    }
}
__Levels Entry1 {
    __Comment = "Levels set to 50% comparator levels, used for pulse width tests.";
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "All_Pins"; }
        Vil = __Expression { __String = "VIL"; }
        Vih = __Expression { __String = "VIH"; }
        Vol = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Voh = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Iol = __Expression { __String = "(VIH-VIL)/400Ohm"; }
        Ioh = __Expression { __String = "-(VIH-VIL)/400Ohm"; }
        Vref = __Expression { __String = "(VIH - VIL) / 2"; }
        Delay = __Expression { __String = "0s"; }
    }
}
__Levels Exit0 {
    __Comment = "Levels set to 50% comparator levels, used for pulse width tests.";
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "All_Pins"; }
        Vil = __Expression { __String = "VIL"; }
        Vih = __Expression { __String = "VIH"; }
        Vol = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Voh = __Expression { __String = "(VIH - VIL) * 50% + VIL"; }
        Iol = __Expression { __String = "(VIH-VIL)/400Ohm"; }
        Ioh = __Expression { __String = "-(VIH-VIL)/400Ohm"; }
        Vref = __Expression { __String = "(VIH - VIL) / 2"; }
        Delay = __Expression { __String = "0s"; }
    }
}

__FunctionCall MyArithFuncCall {
    __Function = MyArithFunc;
    arg1 = __Expression { __String = "50"; }
}

__SubFlow superFlow {
    __TestGroup UTestWithFuncCall {
        __XCoord = (200,77);
        __Port[0] {
            __PortPosition = 98;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = Globals;
            __Entry[0] = Entry0;
            __Entry[1] = Entry1;
            __Exit[0] = Exit0;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "ResetCounter(1)"; }
            __Block[0] = {
                __Title = testBlock1;
                __TestMethod {
                    __Name = FunctionCallUser;
                    myFuncCall = __Expression { __String = "&MyArithFuncCall"; }
                }
            }
            __Block[1] = {
                __Title = testBlock2;
                __TestMethod {
                    __Name = MyFunc2;
                    f1 = __Expression { __String = "5"; }
                    f2 = __Expression { __String = "6"; }
                    int1 = __Expression { __String = "7"; }
                    int2 = __Expression { __String = "8"; }
                }
            }
            __Block[2] = {
                __Title = aaa;
            }
            __Block[3] = {
                __Title = ArrayOfBlock;
                __TestMethod {
                    __Name = GetArrayOfIntS1DElem;
                    __ArrayOfGroup {
                        __ArrayOf = myArrayOf;
                        __Row bob {
                            myArrayOf = __Expression { __String = "IntArray(1,2,3)"; }
                        }
                        __Row fred {
                            myArrayOf = __Expression { __String = "IntArray(4,5,6)"; }
                        }
                        __Row frank {
                            myArrayOf = __Expression { __String = "IntArray(1)"; }
                        }
                    }
                    index = __Expression { __String = "2"; }
                }
            }
            __Block[4] = {
                __Title = ArrayOfBlock2;
                __TestMethod {
                    __Name = GetArrayOfIntS1DElem;
                    __ArrayOfGroup {
                        __ArrayOf = myArrayOf;
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(1,2,3)"; }
                        }
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(4,5,6)"; }
                        }
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(1)"; }
                        }
                    }
                    index = __Expression { __String = "2"; }
                }
            }
        }
    }
    __Node bin1_53 {
        __XCoord = (420,233);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin1;
    }
    __Node bin2_54 {
        __XCoord = (209,229);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin2;
    }
    __Node UTestTmWithFCall_55 {
        __XCoord = (413,80);
        __Port[0] {
            __PortPosition = 95;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 263;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = UTestTmWithFCall;
    }
    __Node bin3_56 {
        __XCoord = (625,136);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin3;
    }
    __StartNode = UTestWithFuncCall;
    __PortConnections {
        UTestWithFuncCall __Port[0] = UTestTmWithFCall_55;
        UTestWithFuncCall __Port[1] = bin2_54;
        UTestTmWithFCall_55 __Port[0] = bin3_56;
        UTestTmWithFCall_55 __Port[1] = bin1_53;
    }
}

__LimitTable LimitTable_1 {
    __GBSetting = __Off;
    __LimitStruct 10 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0.0"; }
            __HighLimit = __Expression { __String = "1.0"; }
        }
    }
}

__ExternalRef {
   __Path = "./";
   __File = "AdapterBoards.uno";
}

__TestGroup EmptyTG {
    __XCoord = (-1,-1);
    __TestID = "3000000";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
    }
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
