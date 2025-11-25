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

__PinType DspPT {
    __Type = DSPPin;
}

__AdapterBoard my_lb_Empty {
}

__AdapterBoard my_lb_phx{
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_A_HF; __SlotChannel[2] = Slot8.VI_3_A_HF; }
	}
	__Pin { __Name = pin22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_B_HF; }
	}
	__Pin { __Name = pin33; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_3_C_HF; }
	}
	__Pin { __Name = pin44; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_4_D_HF; }
	}

	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_A_HF; __SlotChannel[2] = Slot4.VI_5_A_HF; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_A_HF; __SlotChannel[2] = Slot4.VI_6_A_HF; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_3_A_HF; __SlotChannel[2] = Slot4.VI_7_A_HF; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_4_A_HF; __SlotChannel[2] = Slot4.VI_8_A_HF; }
	}
	
	__Pin { __Name = pin1a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_1_A_HF; __SlotChannel[2] = Slot3.VI_3_A_HF; }
	}
	__Pin { __Name = pin2a; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_5_A_HF; __SlotChannel[2] = Slot3.VI_7_A_HF; }
	}
	
	__Pin { __Name = pin1d; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_D_HF; __SlotChannel[2] = Slot4.VI_5_D_HF; }
	}
	__Pin { __Name = pin2d; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_D_HF; __SlotChannel[2] = Slot4.VI_6_D_HF; }
	}
	__Pin { __Name = pin3d; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_3_D_HF; __SlotChannel[2] = Slot4.VI_7_D_HF; }
	}
	__Pin { __Name = pin4d; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_4_D_HF; __SlotChannel[2] = Slot4.VI_8_D_HF; }
	}

	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_B_HF; __SlotChannel[2] = Slot4.VI_3_B_HF; }
	}
	__Pin { __Name = pin6; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_C_HF; __SlotChannel[2] = Slot4.VI_4_C_HF; }
	}
	__Pin { __Name = pin7; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_D_HF; __SlotChannel[2] = Slot4.VI_3_D_HF; }
	}
	__Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_D_HF; __SlotChannel[2] = Slot4.VI_4_D_HF; }
	}
	__Pin { __Name = pin9; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_1_AltA_HF; __SlotChannel[2] = Slot4.VI_5_AltA_HF; }
	}
	__Pin { __Name = pin10; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot4.VI_2_AltB_HF; __SlotChannel[2] = Slot4.VI_6_AltB_HF; }
	}

	__Pin { __Name = dspRipple; __XCoord = (100,0); __Shape = 16; __PinType = DspPT;
		__Connection[0] { __Resource = shared; __Instrument { "AWGHSB,SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_BP;}
	}
	__Pin { __Name = dspRipple1; __XCoord = (100,0); __Shape = 16; __PinType = DspPT;
		__Connection[0] { __Resource = shared; __Instrument { "AWGHSB,SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP;}
	}

	__Pin { __Name = trigpin1; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = trigpin2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_5; __SlotChannel[2] = @SYSTRIGOUT_5; }
	}

	__Pin { __Name = pinmthf1; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot10.VI_1_A_HF; __SlotChannel[2] = Slot3.VI_1_A_HF; }
	}
	__Pin { __Name = pinmthf2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_2_A_HF; __SlotChannel[2] = Slot10.VI_2_A_HF; }
	}
	__Pin { __Name = pinmthf3; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot10.VI_3_A_HF; __SlotChannel[2] = Slot3.VI_3_A_HF; }
	}
	__Pin { __Name = pinmthf4; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_4_A_HF; __SlotChannel[2] = Slot10.VI_4_A_HF; }
	}

	__Pin { __Name = pinmtlf1; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot10.VI_1_A_LF; __SlotChannel[2] = Slot3.VI_1_A_LF; }
	}
	__Pin { __Name = pinmtlf2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_2_A_LF; __SlotChannel[2] = Slot10.VI_2_A_LF; }
	}
	__Pin { __Name = pinmtlf3; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot10.VI_3_A_LF; __SlotChannel[2] = Slot3.VI_3_A_LF; }
	}
	__Pin { __Name = pinmtlf4; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_4_A_LF; __SlotChannel[2] = Slot10.VI_4_A_LF; }
	}
	__Pin { __Name = pin_path_1_A_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_A_HF; }
	}
	__Pin { __Name = pin_path_1_B_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_B_HF; }
	}
	__Pin { __Name = pin_path_1_C_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_C_HF; }
	}
	__Pin { __Name = pin_path_1_D_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_D_HF; }
	}
	__Pin { __Name = pin_path_1_AltA_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltA_HF; }
	}
	__Pin { __Name = pin_path_1_AltB_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltB_HF; }
	}
	__Pin { __Name = pin_path_1_A_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_A_LF; }
	}
	__Pin { __Name = pin_path_1_B_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_B_LF; }
	}
	__Pin { __Name = pin_path_1_C_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_C_LF; }
	}
	__Pin { __Name = pin_path_1_D_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_D_LF; }
	}
	__Pin { __Name = pin_path_1_AltA_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltA_LF; }
	}
	__Pin { __Name = pin_path_1_AltB_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_1_AltB_LF; }
	}
	__Pin { __Name = pin_path_3_A_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_A_HF; }
	}
	__Pin { __Name = pin_path_3_B_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_B_HF; }
	}
	__Pin { __Name = pin_path_3_C_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_C_HF; }
	}
	__Pin { __Name = pin_path_3_D_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_D_HF; }
	}
	__Pin { __Name = pin_path_3_AltA_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltA_HF; }
	}
	__Pin { __Name = pin_path_3_AltB_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltB_HF; }
	}
	__Pin { __Name = pin_path_3_A_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_A_LF; }
	}
	__Pin { __Name = pin_path_3_B_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_B_LF; }
	}
	__Pin { __Name = pin_path_3_C_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_C_LF; }
	}
	__Pin { __Name = pin_path_3_D_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_D_LF; }
	}
	__Pin { __Name = pin_path_3_AltA_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltA_LF; }
	}
	__Pin { __Name = pin_path_3_AltB_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __Resource = shared; __SlotChannel[1] = Slot3.VI_3_AltB_LF; }
	}
	__Pin { __Name = pin_path_1C3D_L; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_1_C_LF; __SlotChannel[2] = Slot3.VI_3_D_LF; }
	}
	__Pin { __Name = pin_path_1C3D_H; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot3.VI_1_C_HF; __SlotChannel[2] = Slot3.VI_3_D_HF; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_xs{
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot7.VI_1; }
	}
	__Pin { __Name = pin22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_2; }
	}
	__Pin { __Name = pin33; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_3; }
	}
	__Pin { __Name = pin44; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_4; }
	}
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_3; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_2; __SlotChannel[2] = Slot8.VI_4; }
	}
	__Pin { __Name = oviPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt_ovi;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_5; }
    }
	__Pin { __Name = oviRipple; __XCoord = (480,0); __Shape = 16; __PinType = my_pt_ovi;
		__Connection[0] { __Resource = shared; __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; }
    }
	__Pin { __Name = cbit1; __XCoord = (0,0); __Shape = 16; __PinType = my_cbit; 
		__Connection[0] { __Instrument { "HCOVICBIT" }; __SlotChannel[1] = Slot3.CBIT_6; __SlotChannel[2] = Slot3.CBIT_6; }
	}
	__Pin { __Name = cbit2; __XCoord = (0,0); __Shape = 16; __PinType = my_cbit; 
		__Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_6; __SlotChannel[2] = Slot2.CBIT_6; }
	}
	__Pin { __Name = trigpin1; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = trigpin2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_5; __SlotChannel[2] = @SYSTRIGOUT_5; }
	}
	__Pin { __Name = hcovicbit9; __XCoord = (0,0); __Shape = 0; __PinType = my_cbit_type; 
		__Connection[0] { __Resource = shared; __Instrument { "HCOVICBIT" }; __SlotChannel[1] = Slot3.CBIT_1; }
	}
	__Pin { __Name = dvmPin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt;
		__Connection[0] { __Instrument { "DMM34401A" }; __Resource = shared; __SlotChannel[1] = DMM34401A_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup allpathpins1 {
	__Group = __Expression { __String = "pin_path_1_A_H+pin_path_1_B_H+pin_path_1_C_H+pin_path_1_D_H+pin_path_1_AltA_H+pin_path_1_AltB_H+pin_path_1_A_L+pin_path_1_B_L+pin_path_1_C_L+pin_path_1_D_L+pin_path_1_AltA_L+pin_path_1_AltB_L"; }
}

__PinGroup allpathpins3 {
	__Group = __Expression { __String = "pin_path_3_A_H+pin_path_3_B_H+pin_path_3_C_H+pin_path_3_D_H+pin_path_3_AltA_H+pin_path_3_AltB_H+pin_path_3_A_L+pin_path_3_B_L+pin_path_3_C_L+pin_path_3_D_L+pin_path_3_AltA_L+pin_path_3_AltB_L"; }
}

__PinGroup qfvi_group_A {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__PinGroup qfvi_group_D {
	__Group = __Expression { __String = "pin1d+pin2d+pin3d+pin4d"; }
}

__PinGroup allqvfipins {
	__Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup group1 {
	__Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup group2 {
	__Group = __Expression { __String = "pin1d+pin2d"; }
}

__PinGroup group3 {
	__Group = __Expression { __String = "pin3d+pin4d"; }
}

__PinGroup qvfipins {
	__Group = __Expression { __String = "pin1"; }
}

__PinGroup ovipins {
	__Group = __Expression { __String = "oviPin1"; }
}

__PinGroup hcovicbitpins {
	__Group = __Expression { __String = "cbit1"; }
}

__PinGroup qfviMtAllPins
{
    __Group = __Expression { __String = "pinmthf1+pinmthf2+pinmthf3+pinmthf4+pinmtlf1+pinmtlf2+pinmtlf3+pinmtlf4"; }
}

__PinGroup ovicbitpins {
	__Group = __Expression { __String = "cbit2"; }
}

__PinGroup qfviMtHFPins
{
    __Group = __Expression { __String = "pinmthf1+pinmthf2+pinmthf3+pinmthf4"; }
}

__PinGroup qfviMtLFPins
{
    __Group = __Expression { __String = "pinmtlf1+pinmtlf2+pinmtlf3+pinmtlf4"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb_Empty;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin1"; }
        __DestinationPins = __Expression { __String = "qfvi_group_A+qfvi_group_D"; }
    }
    __SyncRow MySyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin2"; }
        __DestinationPins = __Expression { __String = "qfvi_group_A+qfvi_group_D"; }
    }
}

__SyncTable MySyncTable_X {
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
