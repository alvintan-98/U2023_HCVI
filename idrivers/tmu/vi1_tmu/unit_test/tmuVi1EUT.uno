Unison:SyntaxRevision1709.1;

__PinType my_pt {
    __Type = DigitalPin;
}

__PinType vi_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-600mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "600mA"; }
    }
}
__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_9; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_6; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_10; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_1site {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; }
	}
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_full {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_13_B; __SlotChannel[2] = @Slot0.VI_5_D; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_11_C; __SlotChannel[2] = @Slot0.VI_9_A; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4_C; __SlotChannel[2] = @Slot0.VI_6_B; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_7_A; __SlotChannel[2] = @Slot0.VI_10_B; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot0.VI_15_C; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_vis16 {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_9; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_6; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_10; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup pinGroup2 {
	__Group = __Expression { __String = "pin3+pin4"; }
}

__PinGroup pinGroupGangBy2 {
	__Group = __Expression { __String = "pin5"; }
}
__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "mixPin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin4"; __Type = PIN; }
    }
}

__SyncTable SyncTable2 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "mixPin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinGroup1+pinGroupGangBy2"; __Type = PIN; }
    }
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb_full;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x80000000;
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
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
