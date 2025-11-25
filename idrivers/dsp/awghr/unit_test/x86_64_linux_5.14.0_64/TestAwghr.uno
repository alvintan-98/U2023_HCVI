Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__AdapterBoard my_lb {
	__Pin { __Name = pinmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot0.AWG_1_P; __SlotChannel[2] = @Slot2.AWG_1_P; }
    }
	__Pin { __Name = pinmh2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot1.AWG_1_N; __SlotChannel[2] = @Slot5.AWG_1_N; }
    }
	__Pin { __Name = pinmh3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot0.AWG_2_P; __SlotChannel[2] = @Slot1.AWG_2_N; }
    }
	__Pin { __Name = pinmh4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot3.AWG_1_P; __SlotChannel[2] = @Slot3.AWG_2_P; }
    }
	__Pin { __Name = pinmh5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot4.AWG_1_P; __SlotChannel[2] = @Slot4.AWG_2_P; }
    }
	__Pin { __Name = pinmh6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot5.AWG_1_P; __SlotChannel[2] = @Slot5.AWG_2_P; }
    }
	__Pin { __Name = pinmh7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot3.AWG_1_N; __SlotChannel[2] = @Slot3.AWG_2_N; }
    }
	__Pin { __Name = pinmh8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot4.AWG_1_N; __SlotChannel[2] = @Slot4.AWG_2_N; }
    }
	__Pin { __Name = pinmh9; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHR" }; __SlotChannel[1] = @Slot6.AWG_1_N; __SlotChannel[2] = @Slot5.AWG_2_N; }
    }
    __MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup PinsPos {
	__Group = __Expression { __String = "pinmh4+pinmh5+pinmh6"; }
}
__PinGroup PinsNeg {
	__Group = __Expression { __String = "pinmh7+pinmh8+pinmh9"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}
__SyncTable MySyncTable {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinmh1"; }
        __DestinationPins = __Expression { __String = "PinsPos"; }
    }
}

