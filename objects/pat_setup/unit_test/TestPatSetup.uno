Unison:SyntaxRevision6.0;
__TestProg FlowTest {
    __ParamCheck = 0;
        __AdapterBoard = SimpleAdapter;
        __Flow = MainFlow;
        __BinMap = SimpleBins;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}

__AdapterBoard SimpleAdapter {
	__Pin { __Name = Data0; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_10; __SlotChannel[3] = @Slot1.DP_4; __SlotChannel[4] = @Slot1.DP_14; }
	}
	__Pin { __Name = Data1; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_11; __SlotChannel[3] = @Slot1.DP_5; __SlotChannel[4] = @Slot1.DP_15; }
	}
	__Pin { __Name = Data2; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_12; __SlotChannel[3] = @Slot1.DP_6; __SlotChannel[4] = @Slot2.DP_0; }
	}
	__Pin { __Name = Data3; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_13; __SlotChannel[3] = @Slot1.DP_7; __SlotChannel[4] = @Slot2.DP_1; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup All_Pins {
	__Group = __Expression { __String = "Data0+Data1+Data2+Data3"; }
}
__PinType DigitalPin {
    __Type = DigitalPin;
}
__Flow MainFlow {
    OnStart = StartFlow;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow StartFlow {
    __TestGroup FirstTest {
        __XCoord = (117,71);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 274;
        __TestID = "1000000";
        __Exec = __Test {
            __Entry[0] = PatSetup1;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __Node Pass_Node {
        __XCoord = (473,240);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_Node {
        __XCoord = (235,241);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __TestGroup SecondTest {
        __XCoord = (238,72);
        __Port[0] {
            __PortPosition = 87;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 277;
        __TestID = "2000000";
        __Exec = __Test {
            __Entry[0] = PatSetup2;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup ThirdTest {
        __XCoord = (359,76);
        __Port[0] {
            __PortPosition = 88;
        }
        __Port[1] {
            __PortPosition = 181;
        }
        __InputPosition = 278;
        __TestID = "3000000";
        __Exec = __Test {
            __Entry[0] = PatSetup3;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = FirstTest;
    __PortConnections {
        FirstTest __Port[0] = SecondTest;
        FirstTest __Port[1] = Fail_Node;
        SecondTest __Port[0] = ThirdTest;
        SecondTest __Port[1] = Fail_Node;
        ThirdTest __Port[0] = Pass_Node;
        ThirdTest __Port[1] = Fail_Node;
    }
}
__BinMap SimpleBins {
    __Bin Pass = 1;
    __Bin Fail = 2;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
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
__PatternSetup PatSetup1 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "All_Pins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:Normal"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:DriveLow"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __False;
        __DisplayPeriod = __True;
        __Row TS01 {
            VLSI_TS01; 
	}
        __Row TS01_Scan {
	    VLSI_SCAN_TS01; 
        }
    }
}
__PatternSetup PatSetup2 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "All_Pins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:Normal"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:DriveLow"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __False;
        __DisplayPeriod = __True;
        __Row TS01 {
	    __PrimaryPeriod __T0;
            VLSI_TS01; 
	}
        __Row TS01_Scan {
	    __PrimaryPeriod __T0;
	    VLSI_SCAN_TS01; 
        }
    }
}
__PatternSetup PatSetup3 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "All_Pins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:Normal"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:DriveLow"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row TS01 {
            VLSI_TS01; 
	}
        __Row TS01_Scan {
	    VLSI_SCAN_TS01; 
        }
    }
}

__WaveformTable VLSI_TS01 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "tper"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "tper*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOInput;
        __Drive RO {
            __Expression { __String = "t10"; __Type = s; },
            __Expression { __String = "t80"; __Type = s; }
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare Edge {
            __Expression { __String = "t50"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "t00"; __Type = s; },
            __Expression { __String = "t10"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "t00"; __Type = s; },
            __Expression { __String = "t70"; __Type = s; }
        }
    }
}

__WaveformTable VLSI_SCAN_TS01 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "tper*2"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "tper*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOInput;
        __Drive RO {
            __Expression { __String = "t10*2"; __Type = s; },
            __Expression { __String = "t80*2"; __Type = s; }
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare Edge {
            __Expression { __String = "t50*2"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "t00*2"; __Type = s; },
            __Expression { __String = "t10*2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "t00*2"; __Type = s; },
            __Expression { __String = "t70*2"; __Type = s; }
        }
    }
}
