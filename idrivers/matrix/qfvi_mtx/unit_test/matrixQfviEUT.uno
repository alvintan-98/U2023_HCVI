Unison:U1.0:S3.6; /* 5.7 */

__PinType my_pt {
    __Type = VIPin;
}

__PinType my_pt_ovi {
    __Type = VIPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__PinType my_cbit {
    __Type = CBitPin;
}

__PinType my_cbit_type {
    __Type = CBitPin;
}

__AdapterBoard my_lb {
    __Pin { __Name = pin1H; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; __SlotChannel[2] = @Slot0.VI_5_B_HF; }
    }
    __Pin { __Name = pin1L; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_B_LF; __SlotChannel[2] = @Slot0.VI_5_C_LF; }
    }
    __Pin { __Name = pin1Lm; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_LF; __SlotChannel[2] = @Slot0.VI_5_B_LF; }
    }
    __Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_2_C_HF; __SlotChannel[2] = @Slot0.VI_6_A_HF; }
    }
    __Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_B_HF; __SlotChannel[2] = @Slot0.VI_7_D_HF; }
    }
    __Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_4_C_HF; __SlotChannel[2] = @Slot0.VI_8_D_HF; }
    }
    __Pin { __Name = alt1H; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltB_HF; __SlotChannel[2] = @Slot0.VI_5_AltA_HF; }
    }
    __Pin { __Name = alt1L; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltA_LF; __SlotChannel[2] = @Slot0.VI_5_AltB_LF; }
    }
    __Pin { __Name = alt2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_2_AltA_HF; __SlotChannel[2] = @Slot0.VI_6_AltB_HF; }
    }
    __Pin { __Name = alt3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_AltB_HF; __SlotChannel[2] = @Slot0.VI_7_AltA_HF; }
    }
    __Pin { __Name = alt4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_4_AltA_HF; __SlotChannel[2] = @Slot0.VI_8_AltB_HF; }
    }
    __Pin { __Name = pin13; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
    	__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_B_HF; __SlotChannel[2] = @Slot0.VI_4_B_HF; }
    }
    __Pin { __Name = pin23; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	      __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_D_HF; __SlotChannel[2] = @Slot0.VI_4_D_HF; }
    }
    __Pin { __Name = trigpin1; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; }
    }
	__Pin { __Name = trigpin2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_5; }
	}

    __Pin { __Name = mstr1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; __SlotChannel[2] = @Slot0.VI_5_B_HF; }
    }
    __Pin { __Name = slv1x; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; __SlotChannel[2] = @Slot0.VI_6_B_HF; }
    }
    __Pin { __Name = slv1y; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; __SlotChannel[2] = @Slot0.VI_7_B_HF; }
    }
    __Pin { __Name = slv1z; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; __SlotChannel[2] = @Slot0.VI_8_B_HF; }
    }
    __Pin { __Name = mstr2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_3_D_HF; __SlotChannel[2] = @Slot0.VI_7_C_HF; }
    }
    __Pin { __Name = slv2x; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = @Slot0.VI_4_D_HF; __SlotChannel[2] = @Slot0.VI_8_C_HF; }
    }

    __MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup qfviPins
{
    __Group = __Expression { __String = "pin1H+pin1L+pin2+pin3+pin4"; }
}

__PinGroup altPins
{
    __Group = __Expression { __String = "alt1H+alt1L+alt2+alt3+alt4"; }
}

__PinGroup qfviOddPins
{
    __Group = __Expression { __String = "pin1H+pin3"; }
}

__PinGroup qfviEvenPins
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
        __SourcePin = __Expression { __String = "trigpin1"; }
        __DestinationPins = __Expression { __String = "allqvfipins"; }
    }
    __SyncRow MySyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin2"; }
        __DestinationPins = __Expression { __String = "allqvfipins"; }
    }
}

