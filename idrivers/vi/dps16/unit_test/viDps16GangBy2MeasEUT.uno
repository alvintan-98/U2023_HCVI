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
__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin1"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
