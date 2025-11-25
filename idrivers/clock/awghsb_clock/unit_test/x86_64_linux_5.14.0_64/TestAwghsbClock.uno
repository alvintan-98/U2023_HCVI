Unison:U1.0:S4.3;

__PinType DSP_PT {
    __Type = DSPPin;
}

__PinType RESOURCE_PT {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = awghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot10.AWG_1_AP; __SlotChannel[2] = Slot10.AWG_2_AP; }
	}
	__Pin { __Name = awghsb_clk; __XCoord = (0,0); __Shape = 0; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSBCLK" }; __SlotChannel[1] = Slot10.CLK_1; __SlotChannel[2] = Slot11.CLK_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

