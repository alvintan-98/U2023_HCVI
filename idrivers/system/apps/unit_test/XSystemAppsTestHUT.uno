Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = Norm;
    __Direction = Bidirect;
    __Mux = __False;
}
__AdapterBoard EX_my_loadboard_FX1_PPMU {
	__Pin { __Name = myFx1Ppmu1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot18.DP_4; __SlotChannel[3] = Slot18.DP_14; __SlotChannel[4] = Slot15.DP_8; }
	}
	__Pin { __Name = myFx1Ppmu2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot18.DP_5; __SlotChannel[3] = Slot18.DP_15; __SlotChannel[4] = Slot15.DP_9; }
	}
	__Pin { __Name = myFx1Ppmu3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot18.DP_6; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_10; }
	}
	__Pin { __Name = myFx1Ppmu4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot18.DP_7; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_11; }
	}
	__MaxSite = 4;
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = EX_my_loadboard_FX1_PPMU;
}

