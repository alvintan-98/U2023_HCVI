Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}

__PinType ovi_pt {
    __Type = VI;
}

__PinType cbit_pt {
    __Type = CBit;
    __Direction = Bidirect;
}

/*
 * Changed channels to 4 and 5 because channels 1 and 2 don't work
 * There must be some special wiring for channels 1 and 2
 * This seems to be true for every slot, not just slot 2
 */
__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_38; __SlotChannel[2] = CBIT_64; }
	}
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; }
	}
	__Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; __SlotChannel[2] = Slot2.VI_6; }
	}
    __MaxSite = 2;
}

__PinGroup pinGroup1
{
    __Group = __Expression { __String = "pin1+pin2"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

