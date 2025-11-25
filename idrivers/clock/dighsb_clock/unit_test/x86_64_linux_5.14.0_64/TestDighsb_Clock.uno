Unison:U1.0:S4.2;

__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__PinType DspPT {
    __Type = DSPPin;
    }

__PinType ResPinType {
    __Type = ResourcePin;
}
__AdapterBoard EUT_Adapterboard {
	__Pin { __Name = MsrPins; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot13.DIG_1_BP; __SlotChannel[2] = Slot13.DIG_2_AP; }
	}
	__Pin { __Name = dighsb_clk; __XCoord = (0,0); __Shape = 0; __PinType = DspPT; 
		__Connection[0] { __Instrument { "DIGHSBCLK" }; __SlotChannel[1] = Slot13.CLK_1; __SlotChannel[2] = Slot12.CLK_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = EUT_Adapterboard;
}
