Unison:SyntaxRevision1909.12;

__PinType viGang2HighCurrentPinType {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinCurrent = __Expression { __String = "60.0A"; }
  }
}

__AdapterBoard adapterBoardHcvi {
  __Pin { __Name = pin1a; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_1_A; }
  }
  __Pin { __Name = pin1b; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot1.VI_1_B; }
  }  
  __Pin { __Name = pin1ab; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_AB; __SlotChannel[2] = @Slot1.VI_1_AB; }
  }
  __Pin { __Name = pin3a; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_A; __SlotChannel[2] = @Slot1.VI_3_A; }
  }
  __Pin { __Name = pin3b; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_B; __SlotChannel[2] = @Slot1.VI_3_B; }
  }  
  __Pin { __Name = pin3ab; __XCoord = (0,0); __Shape = 16; __PinType = viGang2HighCurrentPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_AB; __SlotChannel[2] = @Slot1.VI_3_AB; }
  }
  __MaxSite = 2;
  __SyncToConfig = __True;
}

__PinGroup allViA {
  __Group = __Expression { __String = "pin1a+pin3a"; }
}
__PinGroup allViB {
  __Group = __Expression { __String = "pin1b+pin3b"; }
}
__PinGroup allViAB {
  __Group = __Expression { __String = "pin1ab+pin3ab"; }
}
__PinGroup allVi {
  __Group = __Expression { __String = "allViA+allViB+allViAB"; }
}

__TestProg viHcviGang2HighCurrentEUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __OperatorVariable[1] = GangMultiplier;
    __OperatorVariable[2] = IsHighCurrent;
    __AdapterBoard = adapterBoardHcvi;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

__OperatorVariable GangMultiplier {
    __Comment = "Number of channels be ganged";
    __Expression = __Expression { __String = "2"; __Type = INTEGER; }
    __UserMode = Production;
}

__OperatorVariable IsHighCurrent {
    __Comment = "Is High Current Mode";
    __Expression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __UserMode = Production;
}

