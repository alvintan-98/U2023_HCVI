Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}

__PinType cpmu_pt {
    __Type = Norm;
    __Direction = Bidirect;
    __Mux = __False;
}

__AdapterBoard my_lb {
	__Pin { __Name = dig1_194; __XCoord = (480,0); __Shape = 16; __PinType = cpmu_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot46.DP_2; }
	}
	__Pin { __Name = dig3_195; __XCoord = (480,0); __Shape = 16; __PinType = cpmu_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot46.DP_3; }
    }	
    __MaxSite = 2;
}

__PinGroup digPinGroup
{
    __Group = __Expression { __String = "dig1_194+dig3_195"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

