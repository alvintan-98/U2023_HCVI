Unison:U1.0:S4.3;

__PinType DSP_PT {
    __Type = DSPPin;
}

__PinType RESOURCE_PT {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = awgnhBrick1; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGNH" }; __SlotChannel[1] = Slot216.AWG_1; __SlotChannel[2] = Slot216.AWG_2; }
	}
    __Pin { __Name = awgnhBrick2; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT;
        __Connection[0] { __Instrument { "AWGNH" }; __SlotChannel[1] = Slot217.AWG_1; __SlotChannel[2] = Slot217.AWG_2; }
    }	
    __MaxSite = 2;
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

