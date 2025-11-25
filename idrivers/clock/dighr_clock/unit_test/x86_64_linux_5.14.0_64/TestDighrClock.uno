Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}

__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinmh1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGHRCLK" }; __SlotChannel[1] = Slot12.CLK_1; __SlotChannel[2] = Slot11.CLK_1; }
	}
	__Pin { __Name = pinmh3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGHR" }; __SlotChannel[1] = Slot12.DIG_1_P; __SlotChannel[2] = Slot21.DIG_1_P; }
	}
	__Pin { __Name = pinmh4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGHR" }; __SlotChannel[1] = Slot12.DIG_2_P; __SlotChannel[2] = Slot21.DIG_2_P; }
	}
	__MaxSite = 2;
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

