Unison:U1.0c:S5.3;

__PinType my_pt {
    __Type = TMUPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_1_AltA_A; __SlotChannel[2] = Slot1.TMU_3_AltB_A; }
	}
	__Pin { __Name = pin22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_2_AltB_A; __SlotChannel[2] = Slot1.TMU_4_AltA_A; }
	}
	__Pin { __Name = pin33; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_3_A_A; }
	}
	__Pin { __Name = pin44; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_3_AltA_A; }
	}
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_1_A_A; __SlotChannel[2] = Slot1.TMU_3_C_A; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot1.TMU_2_B_A; __SlotChannel[2] = Slot1.TMU_4_D_A; }
	}
	__Pin { __Name = trigpin1; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__Pin { __Name = trigpin2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_5; __SlotChannel[2] = SYSTRIGOUT_5; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup allqtmupins {
	__Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup qtmupins {
	__Group = __Expression { __String = "pin1"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}


__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin1"; }
        __DestinationPins = __Expression { __String = "allqtmupins"; }
    }
    __SyncRow MySyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin2"; }
        __DestinationPins = __Expression { __String = "allqtmupins"; }
    }
}
