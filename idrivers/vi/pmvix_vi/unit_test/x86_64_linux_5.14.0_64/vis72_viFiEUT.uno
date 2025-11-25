Unison:SyntaxRevision1909.12;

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
__TestProg my_test {
    __ParamCheck = 0;
    __OperatorVariable[0] = Test_Category;
    __AdapterBoard = my_lb;
    __Flow = main;
    __BinMap = Simple_BM;
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x00001bff;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}

__PinType my_pt {
    __Type = VIPin;
}
__PinType my_pcl_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8V"; }
    }
}
__PinType my_pcl2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8V"; }
    }
}
__PinType my_dps4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4A"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}
__PinType my_pcl4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-4A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8V"; }
    }
}

__AdapterBoard my_lb {
    __Pin { __Name = pcl1; __XCoord = (0,0); __Shape = 16; __PinType = my_pcl_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_41; __SlotChannel[2] = @Slot0.VI_44; }
    }
    __Pin { __Name = dps1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_42; __SlotChannel[2] = @Slot0.VI_43; }
    }
    __Pin { __Name = pcl2; __XCoord = (0,0); __Shape = 16; __PinType = my_pcl2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_69; __SlotChannel[2] = @Slot0.VI_61; }
    }
    __Pin { __Name = dps2; __XCoord = (0,0); __Shape = 16; __PinType = my_dps4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_65; __SlotChannel[2] = @Slot0.VI_57; }
    }
    __Pin { __Name = pcl4; __XCoord = (0,0); __Shape = 16; __PinType = my_pcl4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_29; }
    }
    __Pin { __Name = dps4; __XCoord = (0,0); __Shape = 16; __PinType = my_dps4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_25; }
    }
    __Pin { __Name = dpsVm; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_17; __SlotChannel[2] = @Slot0.VI_21; }
    }
    __Pin { __Name = dpsTest; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_18; __SlotChannel[2] = @Slot0.VI_22; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}
__BinMap Simple_BM {
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__OperatorVariable Test_Category {
    __Comment = "";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
