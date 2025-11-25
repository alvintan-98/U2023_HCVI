Unison:U1.0:S4.1;

__PinType cbit_pt {
  __Type = CBitPin;
  __Direction = Input;
}
__PinType power_pt {
  __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_1; __SlotChannel[2] = @Slot0.CBIT_31; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_2; __SlotChannel[2] = @Slot0.CBIT_32; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_3; __SlotChannel[2] = @Slot1.CBIT_1; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_4; __SlotChannel[2] = @Slot1.CBIT_2; }
	}
	__Pin { __Name = P15V; __XCoord = (0,0); __Shape = 0; __PinType = power_pt; 
		__Connection[0] { __Instrument { "SDUP15V" }; __Resource = shared; __SlotChannel[1] = @Slot0.P15V_1; }
	}
	__Pin { __Name = P5V; __XCoord = (0,0); __Shape = 0; __PinType = power_pt; 
		__Connection[0] { __Instrument { "SDUP5V" }; __Resource = shared; __SlotChannel[1] = @Slot0.P5V_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__PinGroup powerPins {
  __Group = __Expression { __String = "P15V+P5V"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
