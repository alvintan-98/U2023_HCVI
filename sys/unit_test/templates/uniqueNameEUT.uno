Unison:U1.0:S4.1;

__PinType cbit_pt {
  __Type = CBit;
  __Direction = Input;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_1; __SlotChannel[2] = Slot9.CBIT_7; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_2; __SlotChannel[2] = Slot9.CBIT_8; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_3; __SlotChannel[2] = Slot9.CBIT_9; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_4; __SlotChannel[2] = Slot9.CBIT_10; }
	}
	__MaxSite = 2;
}

__PinGroup pinGroup1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
