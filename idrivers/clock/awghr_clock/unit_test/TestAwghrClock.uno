Unison:SyntaxRevision6.310000;

__PinType null_pt {
    __Type = NullPin;
}

__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__AdapterBoard my_lb {
	__Pin { __Name = awghrP; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = Slot9.AWG_1_P; __SlotChannel[2] = Slot9.AWG_2_P; }
	}
	__Pin { __Name = awghrN; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = Slot9.AWG_1_N; __SlotChannel[2] = Slot9.AWG_2_N; }
	}
	__Pin { __Name = pinmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGHRCLK" }; __SlotChannel[1] = Slot9.CLK_1; __SlotChannel[2] = Slot10.CLK_1; }
	}
	__MaxSite = 2;
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

