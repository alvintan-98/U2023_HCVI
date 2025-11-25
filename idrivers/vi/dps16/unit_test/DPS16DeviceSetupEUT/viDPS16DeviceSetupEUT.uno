Unison:SyntaxRevisionU1909.12;

__PinType VIPinType {
    __Type = VIPin;
     Min {
        PinCurrent = __Expression { __String = "-2A"; }
        PinVoltage = __Expression { __String = "-6V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "2A"; }
        PinVoltage = __Expression { __String = "6V"; }
    }
}

__AdapterBoard my_lb {
    __Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; __SlotChannel[3] = @Slot1.VI_1; __SlotChannel[4] = @Slot1.VI_9;  }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_10; __SlotChannel[3] = @Slot1.VI_2; __SlotChannel[4] = @Slot1.VI_10;  }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_11; __SlotChannel[3] = @Slot1.VI_3; __SlotChannel[4] = @Slot1.VI_11; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_12; __SlotChannel[3] = @Slot1.VI_4; __SlotChannel[4] = @Slot1.VI_12; }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}

__PinGroup pgOdd {
    __Group = __Expression { __String = "pin1+pin3"; }
}

__PinGroup pgEven {
    __Group = __Expression { __String = "pin2+pin4"; }
}

__PinGroup pinGroup1 {
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__OperatorVariable GangMultiplier {
    __Comment = "";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}

__TestProg my_test {
    __ParamCheck = 1;
    __OperatorVariable[0] = GangMultiplier;
    __AdapterBoard = my_lb;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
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
