Unison:U1.0:S4.3;

// diana, 2/23/10
// I originally had a 5 site AdapterBoard that I copied out of C8086, but that caused 
// a warning at load time. I replacee the entire contents of this file with 
// an AdapterBoard I got from one of Mark's demo programs that I then modifed to reduce
// it to 5 sites.


__PinType null_pt {
    __Type = NullPin;
}
__PinType pwt_pt {
__Type = DigitalPin;
    __Mux = __False;
}

__PinType vi_pt {
__Type = DSPPin;
    __Direction = Bidirect;
}
__AdapterBoard Site5 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot16.DP_1; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot16.DP_9; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot18.DP_1; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot18.DP_9; }
	}
	__MaxSite = 5;
}

__PinGroup PinGroup1 
{
        __Group = __Expression { __String = "P01+P02+P03"
; }
}

