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
	__Pin { __Name = cbit1; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_1; __SlotChannel[2] = Slot17.CBIT_2; }
	}
	__Pin { __Name = cbit2; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_3; __SlotChannel[2] = Slot17.CBIT_4; }
	}
	__Pin { __Name = cbit3; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_5; __SlotChannel[2] = Slot17.CBIT_6; }
	}
	__Pin { __Name = cbit4; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_7; __SlotChannel[2] = Slot17.CBIT_8; }
	}
	__Pin { __Name = cbit5; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_9; __SlotChannel[2] = Slot17.CBIT_10; }
	}
	__Pin { __Name = cbit6; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_11; __SlotChannel[2] = Slot17.CBIT_12; }
	}
	__Pin { __Name = cbit7; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_13; __SlotChannel[2] = Slot17.CBIT_14; }
	}
	__Pin { __Name = cbit8; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_15; __SlotChannel[2] = Slot17.CBIT_16; }
	}
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "OVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot3.VI_4; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = ovi_pt; 
		__Connection[0] { __Instrument { "OVI" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_1; }
	}
    __MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup CBitPinGroup
{
    __Group = __Expression { __String = "cbit1+cbit2"; }
}

__PinGroup BigCBitPinGroup
{
    __Group = __Expression { __String = "cbit1+cbit2+cbit3+cbit4+cbit5+cbit6+cbit7+cbit8"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

