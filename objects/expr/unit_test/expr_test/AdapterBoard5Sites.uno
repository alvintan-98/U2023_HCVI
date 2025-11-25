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
}
__AdapterBoard Site5 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot0.DP_1; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot0.DP_9; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot0.DP_17; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot0.DP_25; }
	}
	__MaxSite = 5;
}

__TestProg NeedToSpecifyActive {
        __AdapterBoard = Site5;
}


//SPR131238
__Spec SendCaptSpec {
    __Category Cat_Main {
        Parallel_1pin_AllSites_Array = "IntArray(0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1)";
        Parallel_2pins_AllSites_Array = "IntArray(0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3)";
        Parallel_4pins_AllSites_Array = "int(Ramp(16,0,15,1))";
        Parallel_8pins_AllSites_Array = "int(Ramp(256,0,255,1))";
        Parallel_16pins_AllSites_Array = "int(Ramp(1024,0,65535,64))";
        Parallel_1pin_PerSite_Array = "Site(IntArray(0,1,0,1),IntArray(0,0,1,1),IntArray(0,1,0,1),IntArray(0,0,1,1),IntArray(0,1,0,1))";
        Parallel_8pins_PerSite_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)))";
        Parallel_8pins_Interleaved_Array = "int(Ramp(256,0,255,1))";
        Parallel_8pins_DataNotStuck_Array = "SimpleIntArray(256,fmod(rand(),255))";
        Serial_8bits_AllSites_MSB_Array = "int(Ramp(256,0,255,1))";
        Serial_8bits_AllSites_LSB_Array = "int(Ramp(256,0,255,1))";
        Serial_32bits_AllSites_MSB_Array = "int(Ramp(64,0,2E32-1,64*65536))";
        Serial_8bits_PerSite_MSB_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)))";
        Serial_8bits_PerSite_by4_MSB_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)))";
        Serial_8bits_DataNotStuck_MSB_Array = "SimpleIntArray(256,fmod(rand(),255))";
    }
    __ParamGlobals {
            Parallel_1pin_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_2pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_4pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_16pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_1pin_PerSite_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_PerSite_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_Interleaved_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_DataNotStuck_Array { __Type = INTEGER[INTEGER]; }
            Serial_8bits_AllSites_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_AllSites_LSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_32bits_AllSites_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_PerSite_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_PerSite_by4_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_DataNotStuck_MSB_Array { __Type = SCALAR[INTEGER]; }
    }
}

__Spec SpecGlobal {
    __Category defaults {
        EfuseCode = "''";
    }
    __ParamGlobals {
            EfuseCode { __Type = STRING; }
    }
}


__Mask SpecSelectorGlobal {
    EfuseCode = Meas;
}
