Unison:U1.0:S3.6; /* 5.7 */

__PinType my_pt {
    __Type = VIPin;
}

__PinType resourcePinType {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = pin1ah; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; __SlotChannel[2] = @Slot0.VI_5_B_HF; }
    }
    __Pin { __Name = pin1bl; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_1_B_LF; __SlotChannel[2] = @Slot0.VI_5_C_LF; }
    }
    __Pin { __Name = pin1al; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_1_A_LF; __SlotChannel[2] = @Slot0.VI_5_B_LF; }
    }
    __Pin { __Name = pin2ch; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_2_C_HF; __SlotChannel[2] = @Slot0.VI_6_A_HF; }
    }
    __Pin { __Name = pin3bh; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_3_B_HF; __SlotChannel[2] = @Slot0.VI_7_D_HF; }
    }
    __Pin { __Name = pin4ch; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_4_C_HF; __SlotChannel[2] = @Slot0.VI_8_D_HF; }
    }
    __Pin { __Name = pin1altbh; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_1_AltB_HF; __SlotChannel[2] = @Slot0.VI_5_AltA_HF; }
    }
    __Pin { __Name = pin1altal; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_1_AltA_LF; __SlotChannel[2] = @Slot0.VI_5_AltB_LF; }
    }
    __Pin { __Name = pin2altah; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_2_AltA_HF; __SlotChannel[2] = @Slot0.VI_6_AltB_HF; }
    }
    __Pin { __Name = pin3altbh; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_3_AltB_HF; __SlotChannel[2] = @Slot0.VI_7_AltA_HF; }
    }
    __Pin { __Name = pin4altah; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_4_AltA_HF; __SlotChannel[2] = @Slot0.VI_8_AltB_HF; }
    }
    __Pin { __Name = pin5al; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "FPVI" }; __SlotChannel[1] = @Slot0.VI_5_A_LF; __SlotChannel[2] = @Slot0.VI_5_B_LF; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = resourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}

__PinGroup viPins {
    __Group = __Expression { __String = "pin1ah+pin1bl+pin2ch+pin3bh+pin4ch"; }
}

__PinGroup altPins {
    __Group = __Expression { __String = "pin1altbh+pin1altal+pin2altah+pin3altbh+pin4altah"; }
}

__PinGroup allViPins {
    __Group = __Expression { __String = "viPins+altPins"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

