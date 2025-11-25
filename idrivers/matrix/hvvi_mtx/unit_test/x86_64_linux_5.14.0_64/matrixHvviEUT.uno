Unison:U1.0:S3.6; 

__PinType null_pt {
    __Type = NullPin;
}

__PinType my_pt {
    __Type = VIPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb_Empty {
}

__AdapterBoard my_lb {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; }
    }
    __Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; __SlotChannel[2] = @Slot1.VI_7_A_HF; }
    }
    __Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; __SlotChannel[2] = @Slot1.VI_8_A_HF; }
    }
    __Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; __SlotChannel[2] = @Slot0.VI_4_A_HF; }
    }
    __Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_5_A_HF; __SlotChannel[2] = @Slot0.VI_6_A_HF; }
    }
    __Pin { __Name = alt1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_1_AltB_HF; __SlotChannel[2] = @Slot1.VI_7_AltA_HF; }
    }
    __Pin { __Name = alt2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_2_AltA_HF; __SlotChannel[2] = @Slot1.VI_8_AltB_HF; }
    }
    __Pin { __Name = alt3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_3_AltB_HF; __SlotChannel[2] = @Slot0.VI_4_AltA_HF; }
    }
    __Pin { __Name = alt4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_5_AltA_HF; __SlotChannel[2] = @Slot0.VI_6_AltB_HF; }
    }
    __Pin { __Name = pin13; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_3_B_HF; __SlotChannel[2] = @Slot0.VI_4_B_HF; }
    }
    __Pin { __Name = pin23; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = @Slot0.VI_3_C_HF; __SlotChannel[2] = @Slot0.VI_4_C_HF; }
    }
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A" }; __Resource = shared; __SlotChannel[1] = DMM34401A_1; }
    }
    __MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup hvviPins
{
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__PinGroup altPins
{
    __Group = __Expression { __String = "alt1+alt2+alt3+alt4"; }
}

__PinGroup hvviAPins
{
    __Group = __Expression { __String = "pin1"; }
}

__PinGroup hvviBPins
{
    __Group = __Expression { __String = "pin3"; }
}

__PinGroup hvviOddPins
{
    __Group = __Expression { __String = "pin1+pin3"; }
}

__PinGroup hvviEvenPins
{
    __Group = __Expression { __String = "pin2+pin4"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin"; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin3+pin4"; }
    }
}
