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

__AdapterBoard my_lb_phx {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_1_A_HF; __SlotChannel[2] = Slot2.VI_1_A_HF; }
    }
    __Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_2_A_HF; __SlotChannel[2] = Slot2.VI_2_A_HF; }
    }
    __Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_3_A_HF; __SlotChannel[2] = Slot3.VI_4_A_HF; }
    }
    __Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_5_A_HF; __SlotChannel[2] = Slot3.VI_6_A_HF; }
    }
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }

    __Pin { __Name = pinmt1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot2.VI_7_A_HF; __SlotChannel[2] = Slot3.VI_8_A_HF; }
    }
    __Pin { __Name = pinmt2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_7_A_HF; __SlotChannel[2] = Slot4.VI_8_A_HF; }
    }
    __Pin { __Name = pinmt3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot4.VI_7_A_HF; __SlotChannel[2] = Slot5.VI_8_A_HF; }
    }
    __Pin { __Name = pinmt4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
	    __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot5.VI_7_A_HF; __SlotChannel[2] = Slot2.VI_8_A_HF; }
    }

    __Pin { __Name = pin1a; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_A_HF; }
    }
    __Pin { __Name = pin1b; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_B_HF; }
    }
    __Pin { __Name = pin1c; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_C_HF; }
    }
    __Pin { __Name = pin1d; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_D_HF; }
    }
    __Pin { __Name = pin1alta; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltA_HF; }
    }
    __Pin { __Name = pin1altb; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltB_HF; }
    }

    __Pin { __Name = pin3a; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_A_HF; }
    }
    __Pin { __Name = pin3b; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_B_HF; }
    }
    __Pin { __Name = pin3c; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_C_HF; }
    }
    __Pin { __Name = pin3d; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_D_HF; }
    }
    __Pin { __Name = pin3alta; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltA_HF; }
    }
    __Pin { __Name = pin3altb; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltB_HF; }
    }

    __Pin { __Name = pin1c3d; __XCoord = (0,0); __Shape = 0; __PinType = my_pt;
            __Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_1_C_HF; __SlotChannel[2] = Slot4.VI_3_D_HF; }
    }

    __MaxSite = 2;
}

__AdapterBoard my_lb_xs {
	__Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot4.VI_1; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_4; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot3.VI_6; }
	}
	__Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__MaxSite = 2;
}

__PinGroup hvviPins
{
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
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

__PinGroup hvviMtPins
{
    __Group = __Expression { __String = "pinmt1+pinmt2+pinmt3+pinmt4"; }
}

__PinGroup hvviCh1Pins
{
    __Group = __Expression { __String = "pin1a+pin1b+pin1c+pin1d+pin1alta+pin1altb"; }
}

__PinGroup hvviCh3Pins
{
    __Group = __Expression { __String = "pin3a+pin3b+pin3c+pin3d+pin3alta+pin3altb"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb_Empty;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin"; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin3+pin4"; }
    }
}
