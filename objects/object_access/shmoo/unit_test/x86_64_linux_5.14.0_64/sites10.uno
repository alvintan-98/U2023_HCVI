Unison:U1.0b:S5.1;

__TestProg testProg {
        __AdapterBoard = Site10;
}

__PinType pwt_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard Site10 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot0.DP_1;
        __SlotChannel[6] = Slot0.DP_0; __SlotChannel[7] = Slot0.DP_32; __SlotChannel[8] = Slot0.DP_64; __SlotChannel[9] = Slot1.DP_0; __SlotChannel[10] = Slot0.DP_1;
        }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot0.DP_9;
        __SlotChannel[6] = Slot0.DP_8; __SlotChannel[7] = Slot0.DP_40; __SlotChannel[8] = Slot0.DP_72; __SlotChannel[9] = Slot1.DP_8; __SlotChannel[10] = Slot0.DP_9;
        }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot0.DP_17;
        __SlotChannel[6] = Slot0.DP_16; __SlotChannel[7] = Slot0.DP_48; __SlotChannel[8] = Slot0.DP_80; __SlotChannel[9] = Slot1.DP_16; __SlotChannel[10] = Slot0.DP_17;
        }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot0.DP_25;
        __SlotChannel[6] = Slot0.DP_24; __SlotChannel[7] = Slot0.DP_56; __SlotChannel[8] = Slot0.DP_88; __SlotChannel[9] = Slot1.DP_24; __SlotChannel[10] = Slot0.DP_25;
        }
	}
	__MaxSite = 10;
}
