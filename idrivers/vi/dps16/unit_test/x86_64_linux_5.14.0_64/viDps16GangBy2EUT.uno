Unison:U1.0:S4.2;

__PinType my_gang_by2_pt {
__Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-4A"; }
    }
    Max {
        IccMax = __Expression { __String = "4A"; }
    }
}

__PinType my_pt {
    __Type = VIPin;
}

__PinType dp_pt {
    __Type = DigitalPin;
    __Mux = __False;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; __SlotChannel[3] = @Slot1.VI_1; __SlotChannel[4] = @Slot1.VI_9; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_11; __SlotChannel[3] = @Slot1.VI_3; __SlotChannel[4] = @Slot1.VI_11; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_13; __SlotChannel[3] = @Slot1.VI_5; __SlotChannel[4] = @Slot1.VI_13; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_15; __SlotChannel[3] = @Slot1.VI_7; __SlotChannel[4] = @Slot1.VI_15; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = dp_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __Resource = shared; __SlotChannel[1] = @Slot0.DP_23; }
	}
	__Pin { __Name = PwrPin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_4; __SlotChannel[3] = @Slot0.VI_5; __SlotChannel[4] = @Slot0.VI_6; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "mixPin"; }
        __DestinationPins = __Expression { __String = "PwrPin1"; }
    }
}
__OperatorVariable GangMultiplier {
    __Comment = "";
    __Expression = __Expression { __String = "2"; }
    __UserMode = Production;
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
