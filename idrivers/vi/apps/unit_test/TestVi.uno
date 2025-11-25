Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = VIPin;
}
__PinType digital_pt {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType ResourcePinType {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinb1c12; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_2; }
    }
	__Pin { __Name = pinb1c34; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; }
    }
	__Pin { __Name = pinb12c1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot6.VI_1; }
    }
	__Pin { __Name = pinb12c2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_2; __SlotChannel[2] = Slot6.VI_2; }
    }
	__Pin { __Name = pinb2c12; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot6.VI_2; }
    }
	__Pin { __Name = fx1pin0; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX1" }; __SlotChannel[1] = Slot20.DP_11; __SlotChannel[2] = Slot20.DP_29; }
    }
	__Pin { __Name = fx1pin1; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX1" }; __SlotChannel[1] = Slot20.DP_13; __SlotChannel[2] = Slot20.DP_30; }
    }
	__Pin { __Name = fx1pin2; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX1" }; __SlotChannel[1] = Slot20.DP_15; __SlotChannel[2] = Slot20.DP_31; }
    }
	__Pin { __Name = fx2pin0; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = Slot21.DP_6; __SlotChannel[2] = Slot21.DP_11; }
    }
	__Pin { __Name = fx2pin1; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = Slot21.DP_8; __SlotChannel[2] = Slot21.DP_12; }
    }
	__Pin { __Name = fx2pin2; __XCoord = (0,0); __Shape = 0; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = Slot21.DP_10; __SlotChannel[2] = Slot21.DP_13; }
    }
	__Pin { __Name = dmmPin1; __XCoord = (480,0); __Shape = 16; __PinType = ResourcePinType;
		__Connection[0] { __Instrument { "DMM34401A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __MaxSite = 2;
}
__PinGroup pinsb12c12
{
        __Group = __Expression { __String = "pinb1c12+pinb2c12"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

