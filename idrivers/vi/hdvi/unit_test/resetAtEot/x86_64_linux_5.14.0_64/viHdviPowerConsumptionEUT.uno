Unison:U1.0:S4.1;

__PinType my_pt {
    __Type = VIPin;
}
__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-512mA"; }
    }
    Max {
        IccMax = __Expression { __String = "512mA"; }
    }
}
__PinType my_gang_by4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-1.024A"; }
    }
    Max {
        IccMax = __Expression { __String = "1.024A"; }
    }
}
__PinType my_gang_by8_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-2.048A"; }
    }
    Max {
        IccMax = __Expression { __String = "2.048A"; }
    }
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; }
        }
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_17; __SlotChannel[2] = @Slot0.VI_25; }
        }
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_33; __SlotChannel[2] = @Slot0.VI_41; }
        }
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_49; __SlotChannel[2] = @Slot0.VI_51; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_53; __SlotChannel[2] = @Slot0.VI_55; }
	}
	__Pin { __Name = pin6; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_57; __SlotChannel[2] = @Slot0.VI_59; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup pgGangBy8 {
	__Group = __Expression { __String = "pin1+pin2+pin3"; }
}

__PinGroup pgGangBy2 {
	__Group = __Expression { __String = "pin4+pin5+pin6"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
