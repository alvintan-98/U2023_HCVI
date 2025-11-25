Unison:U1.0:S4.2;

__PinType vi_pt {
    __Type = VIPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lbTMU {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_51; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot3.VI_52; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_53; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot3.VI_54; }
	}
    __Pin { __Name = pin5; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_41; __SlotChannel[2] = Slot3.VI_55; }
	}
    __Pin { __Name = pin6; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_42; __SlotChannel[2] = Slot3.VI_56; }
	}
    __Pin { __Name = pin7; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_52; }
	}
    __Pin { __Name = sysTrigOut12; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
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

__PinGroup pinGroup3 {
	__Group = __Expression { __String = "pin3+pin4+pin5"; }
}

__PinGroup allPins {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin1+pin2"; __Type = PIN; }
    }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lbTMU;
}
