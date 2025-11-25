Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}
__PinType rf_pt {
    __Type = RFPin;
    __Direction = Input;
}
__AdapterBoard my_lb {
	__Pin { __Name = pinNh1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RFNHCLK" }; __SlotChannel[1] = Slot216.CLK_1; }
	}
	__MaxSite = 1;
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

