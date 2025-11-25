Unison:SyntaxRevision1909.12;

__PinType viPinType {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
}
__PinType resourcePinType {
  __Type = ResourcePin;
}
__PinType vi1APinType {
  __Type = VIPin;
  Max {
    PinCurrent = __Expression { __String = "1.0A"; }
  }
}
__PinType badMaxConstraintsPinType {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinVoltage = __Expression { __String = "60.0V+1e-12V"; }
    PinCurrent = __Expression { __String = "120.0A+1e-12A"; }
  }
  Min {
    PinVoltage = __Expression { __String = "0.0V+1e-12V"; }
    PinCurrent = __Expression { __String = "0.0A+1e-12A"; }
  }
}
__PinType badMinConstraintsPinType {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinVoltage = __Expression { __String = "0.0V-1e-12V"; }
    PinCurrent = __Expression { __String = "0.0A-1e-12A"; }
  }
  Min {
    PinVoltage = __Expression { __String = "-60.0V-1e-12V"; }
    PinCurrent = __Expression { __String = "-120.0A-1e-12A"; }
  }
}
__PinType bad30AConstraintsWithoutEnableGangingFlag {
  __Type = VIPin;
  __ControlFlags EnableGanging = __False;
  Max {
    PinCurrent = __Expression { __String = "30.0A+1e-12A"; }
  }
}
__PinType bad5AConstraintsWithoutEnableGangingFlag {
  __Type = VIPin;
  __ControlFlags EnableGanging = __False;
  Max {
    PinCurrent = __Expression { __String = "5.0A+1e-12A"; }
  }
}
__PinType goodGangBy4 {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinCurrent = __Expression { __String = "20.0A"; }
  }
}
__PinType goodGangBy3 {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinCurrent = __Expression { __String = "90.0A"; }
  }
}
__PinType goodGangBy2 {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinCurrent = __Expression { __String = "60.0A"; }
  }
}

__AdapterBoard adapterBoardHcvi {
  __Pin { __Name = pin1a; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_1_A; }
  }
  __Pin { __Name = pin1b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot1.VI_1_B; }
  }  
  __Pin { __Name = pin1ab; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_AB; __SlotChannel[2] = @Slot1.VI_1_AB; }
  }
  __Pin { __Name = pin2a; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_2_A; __SlotChannel[2] = @Slot1.VI_2_A; }
  }
  __Pin { __Name = pin2b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_2_B; __SlotChannel[2] = @Slot1.VI_2_B; }
  }  
  __Pin { __Name = pin2ab; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_2_AB; __SlotChannel[2] = @Slot1.VI_2_AB; }
  }
  __Pin { __Name = pin3a; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_A; __SlotChannel[2] = @Slot1.VI_3_A; }
  }
  __Pin { __Name = pin3b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_B; __SlotChannel[2] = @Slot1.VI_3_B; }
  }  
  __Pin { __Name = pin3ab; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_AB; __SlotChannel[2] = @Slot1.VI_3_AB; }
  }
  __Pin { __Name = pin4a; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_4_A; __SlotChannel[2] = @Slot1.VI_4_A; }
  }
  __Pin { __Name = pin4b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_4_B; __SlotChannel[2] = @Slot1.VI_4_B; }
  }  
  __Pin { __Name = pin4ab; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_4_AB; __SlotChannel[2] = @Slot1.VI_4_AB; }
  }
  __Pin { __Name = pin1a_shared; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __Resource = shared; __SlotChannel[1] = @Slot2.VI_1_A;}
  }
  __Pin { __Name = trigOutShared1; __XCoord = (0,0); __Shape = 0; __PinType = resourcePinType; 
  	__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1;}
  }
  __Pin { __Name = trigOutShared5; __XCoord = (0,0); __Shape = 0; __PinType = resourcePinType; 
  	__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_5;}
  }  
  __Pin { __Name = dmm_pin1; __XCoord = (480,0); __Shape = 16; __PinType = resourcePinType;
		__Connection[0] { __Instrument { "DMM34401A,DMM34461A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
  }  
  __MaxSite = 2;
  __SyncToConfig = __True;
}

__AdapterBoard badAdapterBoard {
  __Pin { __Name = pinBadMax; __XCoord = (0,0); __Shape = 16; __PinType = badMaxConstraintsPinType; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; }
  }
  __Pin { __Name = pinBadMin; __XCoord = (0,0); __Shape = 16; __PinType = badMinConstraintsPinType; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; }
  }
  __Pin { __Name = pin30AWithoutEnableGanging; __XCoord = (0,0); __Shape = 16; __PinType = bad30AConstraintsWithoutEnableGangingFlag; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; }
  }
  __Pin { __Name = pin5AWithoutEnableGanging; __XCoord = (0,0); __Shape = 16; __PinType = bad5AConstraintsWithoutEnableGangingFlag; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_A; }
  }
  __Pin { __Name = pin2bGang4; __XCoord = (0,0); __Shape = 16; __PinType = goodGangBy4; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_2_B; }
  }
  __Pin { __Name = pin3bGang3; __XCoord = (0,0); __Shape = 16; __PinType = goodGangBy3; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_B; }
  }
  __Pin { __Name = pin4bGang2; __XCoord = (0,0); __Shape = 16; __PinType = goodGangBy2; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_4_B; }
  }
  __MaxSite = 2;
  __SyncToConfig = __True;
}

__AdapterBoard badSharedPinsAdapterBoard {
  __Pin { __Name = pin1abPinType1; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_AB; }
  }
  __Pin { __Name = pin1abPinType2; __XCoord = (0,0); __Shape = 16; __PinType = vi1APinType; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_AB; }
  }
  __Pin { __Name = pin2a1ab; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
  	__Connection[0] { __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_2_A; __SlotChannel[2] = @Slot0.VI_1_AB; }
  }
  __Pin { __Name = pin1bGang4; __XCoord = (0,0); __Shape = 16; __PinType = goodGangBy4; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_1_B; }
  }
  __Pin { __Name = pin3bGang2; __XCoord = (0,0); __Shape = 16; __PinType = goodGangBy2; 
  	__Connection[0] { __Resource = shared; __Instrument { "HCVI" }; __SlotChannel[1] = @Slot0.VI_3_B; }
  }
  __MaxSite = 2;
  __SyncToConfig = __True;
}

__PinGroup vi1 {
  __Group = __Expression { __String = "pin1a+pin1b"; }
}
__PinGroup vi2 {
  __Group = __Expression { __String = "pin2a+pin2b"; }
}
__PinGroup vi3 {
  __Group = __Expression { __String = "pin3a+pin3b"; }
}
__PinGroup vi4 {
  __Group = __Expression { __String = "pin4a+pin4b"; }
}
__PinGroup allViA {
  __Group = __Expression { __String = "pin1a+pin2a+pin3a+pin4a"; }
}
__PinGroup allViB {
  __Group = __Expression { __String = "pin1b+pin2b+pin3b+pin4b"; }
}
__PinGroup allViAB {
  __Group = __Expression { __String = "pin1ab+pin2ab+pin3ab+pin4ab"; }
}
__PinGroup allVi {
  __Group = __Expression { __String = "allViA+allViB+allViAB"; }
}

__TestProg viHcviEUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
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

__SyncTable SyncTableBasic {
    __SyncRow SyncRefTrigOutShared1ToallVi {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigOutShared1"; }
        __DestinationPins = __Expression { __String = "allVi"; }
    }
    __SyncRow SyncRefTrigOutShared5ToallVi {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigOutShared5"; }
        __DestinationPins = __Expression { __String = "allVi"; }
    }
}

