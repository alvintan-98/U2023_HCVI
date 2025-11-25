Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}

__PinType ovi_pt {
    __Type = VIPin;
}

__PinType cbit_pt {
    __Type = CBitPin;
}

/*
 * Changed channels to 4 and 5 because channels 1 and 2 don't work
 * There must be some special wiring for channels 1 and 2
 * This seems to be true for every slot, not just slot 2
 */
__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "HCOVICBIT" }; __SlotChannel[1] = Slot3.CBIT_3; __SlotChannel[2] = Slot3.CBIT_4; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "HCOVICBIT" }; __SlotChannel[1] = Slot3.CBIT_5; __SlotChannel[2] = Slot3.CBIT_6; }
	}
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_4; }
	}
	__Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot3.VI_6; }
	}
    __MaxSite = 2;
}

__PinGroup CBitPinGroup
{
    __Group = __Expression { __String = "pin1+pin2"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

