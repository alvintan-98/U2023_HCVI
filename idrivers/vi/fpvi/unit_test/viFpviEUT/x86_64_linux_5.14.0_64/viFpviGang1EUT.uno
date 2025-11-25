Unison:SyntaxRevision1909.18;

__PinType viNonGangPT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-5.0A"; }
        PinVoltage = __Expression { __String = "-60V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "5.0A"; }
        PinVoltage = __Expression { __String = "60V"; }
    }
}

__AdapterBoard AdapterBoardNonGang {
    __Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viNonGangPT; 
        __Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viNonGangPT; 
        __Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; }
    }
    __Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viNonGangPT; 
        __Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; }
    }
    __Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viNonGangPT; 
        __Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; }
    }
    __SyncToConfig = __True;
}

__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow main_OnStart {
}
__SubFlow evDefaultReset {
    __Node evResetBin_37 {
        __XCoord = (-1,-1);
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_37;
}

__TestProg StaticGanging {
    __ParamCheck = 0;
    __OperatorVariable[0] = GangMultiplier;
    __OperatorVariable[1] = StackMultiplier;
    __AdapterBoard = AdapterBoardNonGang;
    __Flow = main;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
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

__OperatorVariable GangMultiplier {
    __Comment = "Number of channels be ganged";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

__OperatorVariable StackMultiplier {
    __Comment = "Number of channels be stacked";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

__PinGroup allPins {
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
