Unison:U1.0:S4.1;

__PinType my_pt {
  __Type = CBitPin;
  __Direction = Input;
}


__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "PMVIxCBIT" }; __SlotChannel[1] = Slot3.CBIT_1; __SlotChannel[2] = Slot3.CBIT_12; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "PMVIxCBIT" }; __SlotChannel[1] = Slot3.CBIT_2; __SlotChannel[2] = Slot3.CBIT_13; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "PMVIxCBIT" }; __SlotChannel[1] = Slot3.CBIT_3; __SlotChannel[2] = Slot3.CBIT_14; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "PMVIxCBIT" }; __SlotChannel[1] = Slot3.CBIT_4; __SlotChannel[2] = Slot3.CBIT_72; }
	}
	
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupOdd1 {
  __Group = __Expression { __String = "pin1+pin3"; }
}
__PinGroup pinGroupEven1 {
  __Group = __Expression { __String = "pin2+pin4"; }
}
__PinGroup pinGroupAll1 {
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}


__PinGroup pinGroupOdd4 {
	__Group = __Expression { __String = "pin1"; }
}
__PinGroup pinGroupEven4 {
	__Group = __Expression { __String = "pin2"; }
}
__PinGroup pinGroupAll4 {
	__Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup pinGroupOdd5 {
	__Group = __Expression { __String = "pin3"; }
}
__PinGroup pinGroupEven5 {
	__Group = __Expression { __String = "pin4"; }
}
__PinGroup pinGroupAll5 {
	__Group = __Expression { __String = "pin3+pin4"; }
}


__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
