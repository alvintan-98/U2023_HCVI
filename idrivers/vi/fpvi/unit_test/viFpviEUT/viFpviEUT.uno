Unison:SyntaxRevision1909.12;

__PinType viPinType {
  __Type = VIPin;
}
__PinType resourcePinType {
  __Type = ResourcePin;
}

__PinType viNonGangPT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-5.0A"; }
    PinVoltage = __Expression { __String = "-60V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "5.0A"; }
    PinVoltage = __Expression { __String = "60V"; }
  }
}

__PinType viGang2PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-10.0A"; }
    PinVoltage = __Expression { __String = "-60V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "10.0A"; }
    PinVoltage = __Expression { __String = "60V"; }
  }
}

__PinType viGang3PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-15.0A"; }
    PinVoltage = __Expression { __String = "-60V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "15.0A"; }
    PinVoltage = __Expression { __String = "60V"; }
  }
}

__PinType viGang4PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-20.0A"; }
    PinVoltage = __Expression { __String = "-60V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "20.0A"; }
    PinVoltage = __Expression { __String = "60V"; }
  }
}

__PinType viIllegalGangValuePT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-20A"; }
    PinVoltage = __Expression { __String = "-2V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "25A"; }
    PinVoltage = __Expression { __String = "16V"; }
  }
}

__PinType viIllegalStackValuePT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-4.9A"; }
    PinVoltage = __Expression { __String = "-250V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "4.9A"; }
    PinVoltage = __Expression { __String = "16V"; }
  }
}

__AdapterBoard adapterBoardFpvi {
	__Pin { __Name = pin1ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; __SlotChannel[2] = @Slot1.VI_1_A_HF; }
	}
	__Pin { __Name = pin1bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_B_HF; __SlotChannel[2] = @Slot1.VI_1_B_HF; }
	}
	__Pin { __Name = pin1ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_C_HF; __SlotChannel[2] = @Slot1.VI_1_C_HF; }
	}
	__Pin { __Name = pin1dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_D_HF; __SlotChannel[2] = @Slot1.VI_1_D_HF; }
	}
	__Pin { __Name = pin1Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltA_HF; __SlotChannel[2] = @Slot1.VI_1_AltA_HF; }
	}
	__Pin { __Name = pin1Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltB_HF; __SlotChannel[2] = @Slot1.VI_1_AltB_HF; }
	}
	__Pin { __Name = pin1al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_LF; __SlotChannel[2] = @Slot1.VI_1_A_LF; }
	}
	__Pin { __Name = pin1bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_B_LF; __SlotChannel[2] = @Slot1.VI_1_B_LF; }
	}
	__Pin { __Name = pin1cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_C_LF; __SlotChannel[2] = @Slot1.VI_1_C_LF; }
	}
	__Pin { __Name = pin1dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_D_LF; __SlotChannel[2] = @Slot1.VI_1_D_LF; }
	}
	__Pin { __Name = pin1Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltA_LF; __SlotChannel[2] = @Slot1.VI_1_AltA_LF; }
	}
	__Pin { __Name = pin1Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_AltB_LF; __SlotChannel[2] = @Slot1.VI_1_AltB_LF; }
	}

	__Pin { __Name = pin2ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; __SlotChannel[2] = @Slot1.VI_2_A_HF; }
	}
	__Pin { __Name = pin2bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_B_HF; __SlotChannel[2] = @Slot1.VI_2_B_HF; }
	}
	__Pin { __Name = pin2ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_C_HF; __SlotChannel[2] = @Slot1.VI_2_C_HF; }
	}
	__Pin { __Name = pin2dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_D_HF; __SlotChannel[2] = @Slot1.VI_2_D_HF; }
	}
	__Pin { __Name = pin2Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_AltA_HF; __SlotChannel[2] = @Slot1.VI_2_AltA_HF; }
	}
	__Pin { __Name = pin2Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_AltB_HF; __SlotChannel[2] = @Slot1.VI_2_AltB_HF; }
	}
	__Pin { __Name = pin2al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_LF; __SlotChannel[2] = @Slot1.VI_2_A_LF; }
	}
	__Pin { __Name = pin2bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_B_LF; __SlotChannel[2] = @Slot1.VI_2_B_LF; }
	}
	__Pin { __Name = pin2cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_C_LF; __SlotChannel[2] = @Slot1.VI_2_C_LF; }
	}
	__Pin { __Name = pin2dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_D_LF; __SlotChannel[2] = @Slot1.VI_2_D_LF; }
	}
	__Pin { __Name = pin2Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_AltA_LF; __SlotChannel[2] = @Slot1.VI_2_AltA_LF; }
	}
	__Pin { __Name = pin2Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_AltB_LF; __SlotChannel[2] = @Slot1.VI_2_AltB_LF; }
	}

	__Pin { __Name = pin3ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; __SlotChannel[2] = @Slot1.VI_3_A_HF; }
	}
	__Pin { __Name = pin3bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_B_HF; __SlotChannel[2] = @Slot1.VI_3_B_HF; }
	}
	__Pin { __Name = pin3ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_C_HF; __SlotChannel[2] = @Slot1.VI_3_C_HF; }
	}
	__Pin { __Name = pin3dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_D_HF; __SlotChannel[2] = @Slot1.VI_3_D_HF; }
	}
	__Pin { __Name = pin3Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_AltA_HF; __SlotChannel[2] = @Slot1.VI_3_AltA_HF; }
	}
	__Pin { __Name = pin3Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_AltB_HF; __SlotChannel[2] = @Slot1.VI_3_AltB_HF; }
	}
	__Pin { __Name = pin3al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_LF; __SlotChannel[2] = @Slot1.VI_3_A_LF; }
	}
	__Pin { __Name = pin3bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_B_LF; __SlotChannel[2] = @Slot1.VI_3_B_LF; }
	}
	__Pin { __Name = pin3cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_C_LF; __SlotChannel[2] = @Slot1.VI_3_C_LF; }
	}
	__Pin { __Name = pin3dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_D_LF; __SlotChannel[2] = @Slot1.VI_3_D_LF; }
	}
	__Pin { __Name = pin3Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_AltA_LF; __SlotChannel[2] = @Slot1.VI_3_AltA_LF; }
	}
	__Pin { __Name = pin3Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_AltB_LF; __SlotChannel[2] = @Slot1.VI_3_AltB_LF; }
	}

	__Pin { __Name = pin4ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; __SlotChannel[2] = @Slot1.VI_4_A_HF; }
	}
	__Pin { __Name = pin4bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_B_HF; __SlotChannel[2] = @Slot1.VI_4_B_HF; }
	}
	__Pin { __Name = pin4ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_C_HF; __SlotChannel[2] = @Slot1.VI_4_C_HF; }
	}
	__Pin { __Name = pin4dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_D_HF; __SlotChannel[2] = @Slot1.VI_4_D_HF; }
	}
	__Pin { __Name = pin4Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_AltA_HF; __SlotChannel[2] = @Slot1.VI_4_AltA_HF; }
	}
	__Pin { __Name = pin4Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_AltB_HF; __SlotChannel[2] = @Slot1.VI_4_AltB_HF; }
	}
	__Pin { __Name = pin4al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_LF; __SlotChannel[2] = @Slot1.VI_4_A_LF; }
	}
	__Pin { __Name = pin4bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_B_LF; __SlotChannel[2] = @Slot1.VI_4_B_LF; }
	}
	__Pin { __Name = pin4cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_C_LF; __SlotChannel[2] = @Slot1.VI_4_C_LF; }
	}
	__Pin { __Name = pin4dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_D_LF; __SlotChannel[2] = @Slot1.VI_4_D_LF; }
	}
	__Pin { __Name = pin4Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_AltA_LF; __SlotChannel[2] = @Slot1.VI_4_AltA_LF; }
	}
	__Pin { __Name = pin4Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_AltB_LF; __SlotChannel[2] = @Slot1.VI_4_AltB_LF; }
	}

	__Pin { __Name = pin5ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_A_HF; __SlotChannel[2] = @Slot1.VI_5_A_HF; }
	}
	__Pin { __Name = pin5bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_B_HF; __SlotChannel[2] = @Slot1.VI_5_B_HF; }
	}
	__Pin { __Name = pin5ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_C_HF; __SlotChannel[2] = @Slot1.VI_5_C_HF; }
	}
	__Pin { __Name = pin5dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_D_HF; __SlotChannel[2] = @Slot1.VI_5_D_HF; }
	}
	__Pin { __Name = pin5Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_AltA_HF; __SlotChannel[2] = @Slot1.VI_5_AltA_HF; }
	}
	__Pin { __Name = pin5Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_AltB_HF; __SlotChannel[2] = @Slot1.VI_5_AltB_HF; }
	}
	__Pin { __Name = pin5al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_A_LF; __SlotChannel[2] = @Slot1.VI_5_A_LF; }
	}
	__Pin { __Name = pin5bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_B_LF; __SlotChannel[2] = @Slot1.VI_5_B_LF; }
	}
	__Pin { __Name = pin5cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_C_LF; __SlotChannel[2] = @Slot1.VI_5_C_LF; }
	}
	__Pin { __Name = pin5dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_D_LF; __SlotChannel[2] = @Slot1.VI_5_D_LF; }
	}
	__Pin { __Name = pin5Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_AltA_LF; __SlotChannel[2] = @Slot1.VI_5_AltA_LF; }
	}
	__Pin { __Name = pin5Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_AltB_LF; __SlotChannel[2] = @Slot1.VI_5_AltB_LF; }
	}

	__Pin { __Name = pin6ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_A_HF; __SlotChannel[2] = @Slot1.VI_6_A_HF; }
	}
	__Pin { __Name = pin6bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_B_HF; __SlotChannel[2] = @Slot1.VI_6_B_HF; }
	}
	__Pin { __Name = pin6ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_C_HF; __SlotChannel[2] = @Slot1.VI_6_C_HF; }
	}
	__Pin { __Name = pin6dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_D_HF; __SlotChannel[2] = @Slot1.VI_6_D_HF; }
	}
	__Pin { __Name = pin6Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_AltA_HF; __SlotChannel[2] = @Slot1.VI_6_AltA_HF; }
	}
	__Pin { __Name = pin6Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_AltB_HF; __SlotChannel[2] = @Slot1.VI_6_AltB_HF; }
	}
	__Pin { __Name = pin6al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_A_LF; __SlotChannel[2] = @Slot1.VI_6_A_LF; }
	}
	__Pin { __Name = pin6bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_B_LF; __SlotChannel[2] = @Slot1.VI_6_B_LF; }
	}
	__Pin { __Name = pin6cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_C_LF; __SlotChannel[2] = @Slot1.VI_6_C_LF; }
	}
	__Pin { __Name = pin6dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_D_LF; __SlotChannel[2] = @Slot1.VI_6_D_LF; }
	}
	__Pin { __Name = pin6Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_AltA_LF; __SlotChannel[2] = @Slot1.VI_6_AltA_LF; }
	}
	__Pin { __Name = pin6Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_AltB_LF; __SlotChannel[2] = @Slot1.VI_6_AltB_LF; }
	}

	__Pin { __Name = pin7ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_A_HF; __SlotChannel[2] = @Slot1.VI_7_A_HF; }
	}
	__Pin { __Name = pin7bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_B_HF; __SlotChannel[2] = @Slot1.VI_7_B_HF; }
	}
	__Pin { __Name = pin7ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_C_HF; __SlotChannel[2] = @Slot1.VI_7_C_HF; }
	}
	__Pin { __Name = pin7dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_D_HF; __SlotChannel[2] = @Slot1.VI_7_D_HF; }
	}
	__Pin { __Name = pin7Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_AltA_HF; __SlotChannel[2] = @Slot1.VI_7_AltA_HF; }
	}
	__Pin { __Name = pin7Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_AltB_HF; __SlotChannel[2] = @Slot1.VI_7_AltB_HF; }
	}
	__Pin { __Name = pin7al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_A_LF; __SlotChannel[2] = @Slot1.VI_7_A_LF; }
	}
	__Pin { __Name = pin7bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_B_LF; __SlotChannel[2] = @Slot1.VI_7_B_LF; }
	}
	__Pin { __Name = pin7cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_C_LF; __SlotChannel[2] = @Slot1.VI_7_C_LF; }
	}
	__Pin { __Name = pin7dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_D_LF; __SlotChannel[2] = @Slot1.VI_7_D_LF; }
	}
	__Pin { __Name = pin7Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_AltA_LF; __SlotChannel[2] = @Slot1.VI_7_AltA_LF; }
	}
	__Pin { __Name = pin7Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_AltB_LF; __SlotChannel[2] = @Slot1.VI_7_AltB_LF; }
	}

	__Pin { __Name = pin8ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_A_HF; __SlotChannel[2] = @Slot1.VI_8_A_HF; }
	}
	__Pin { __Name = pin8bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_B_HF; __SlotChannel[2] = @Slot1.VI_8_B_HF; }
	}
	__Pin { __Name = pin8ch; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_C_HF; __SlotChannel[2] = @Slot1.VI_8_C_HF; }
	}
	__Pin { __Name = pin8dh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_D_HF; __SlotChannel[2] = @Slot1.VI_8_D_HF; }
	}
	__Pin { __Name = pin8Ah; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_AltA_HF; __SlotChannel[2] = @Slot1.VI_8_AltA_HF; }
	}
	__Pin { __Name = pin8Bh; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_AltB_HF; __SlotChannel[2] = @Slot1.VI_8_AltB_HF; }
	}
	__Pin { __Name = pin8al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_A_LF; __SlotChannel[2] = @Slot1.VI_8_A_LF; }
	}
	__Pin { __Name = pin8bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_B_LF; __SlotChannel[2] = @Slot1.VI_8_B_LF; }
	}
	__Pin { __Name = pin8cl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_C_LF; __SlotChannel[2] = @Slot1.VI_8_C_LF; }
	}
	__Pin { __Name = pin8dl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_D_LF; __SlotChannel[2] = @Slot1.VI_8_D_LF; }
	}
	__Pin { __Name = pin8Al; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_AltA_LF; __SlotChannel[2] = @Slot1.VI_8_AltA_LF; }
	}
	__Pin { __Name = pin8Bl; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_AltB_LF; __SlotChannel[2] = @Slot1.VI_8_AltB_LF; }
	}
	__Pin { __Name = trigOutShared1; __XCoord = (0,0); __Shape = 0; __PinType = resourcePinType; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1;}
	}
	__Pin { __Name = trigOutShared5; __XCoord = (0,0); __Shape = 0; __PinType = resourcePinType; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_5;}
	}

	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoardNonFirstRsrcOfChannel {
	__Pin { __Name = pin5b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_B_HF; __SlotChannel[2] = @Slot1.VI_5_B_HF; }
	}
	__Pin { __Name = pin6b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_6_B_HF; __SlotChannel[2] = @Slot1.VI_6_B_HF; }
	}
	__Pin { __Name = pin7b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_7_B_HF; __SlotChannel[2] = @Slot1.VI_7_B_HF; }
	}
	__Pin { __Name = pin8b; __XCoord = (0,0); __Shape = 16; __PinType = viPinType; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_8_B_HF; __SlotChannel[2] = @Slot1.VI_8_B_HF; }
	}
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoardNegativeIllegalMaster {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viNonGangPT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; }
	}
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoardNegativeIllegalConstraint {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viIllegalGangValuePT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viIllegalStackValuePT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viNonGangPT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viNonGangPT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; }
	}
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoardNegativeIllegalUsage {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viNonGangPT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_2_A_HF; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_3_A_HF; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viNonGangPT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_4_A_HF; }
	}
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoardNegativeSameChannelDifferentPortUsage {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_A_HF; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_1_B_HF; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_C_HF; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "FPVI,QFVI" }; __SlotChannel[1] = @Slot0.VI_5_A_HF; }
	}
	__SyncToConfig = __True;
}

__PinGroup vi1h {
	__Group = __Expression { __String = "pin1ah+pin1bh+pin1ch+pin1dh+pin1Ah+pin1Bh"; }
}
__PinGroup vi1l {
	__Group = __Expression { __String = "pin1al+pin1bl+pin1cl+pin1dl+pin1Al+pin1Bl"; }
}
__PinGroup vi1 {
	__Group = __Expression { __String = "vi1h+vi1l"; }
}
__PinGroup vi2h {
	__Group = __Expression { __String = "pin2ah+pin2bh+pin2ch+pin2dh+pin2Ah+pin2Bh"; }
}
__PinGroup vi2l {
	__Group = __Expression { __String = "pin2al+pin2bl+pin2cl+pin2dl+pin2Al+pin2Bl"; }
}
__PinGroup vi2 {
	__Group = __Expression { __String = "vi2h+vi2l"; }
}
__PinGroup vi3h {
	__Group = __Expression { __String = "pin3ah+pin3bh+pin3ch+pin3dh+pin3Ah+pin3Bh"; }
}
__PinGroup vi3l {
	__Group = __Expression { __String = "pin3al+pin3bl+pin3cl+pin3dl+pin3Al+pin3Bl"; }
}
__PinGroup vi3 {
	__Group = __Expression { __String = "vi3h+vi3l"; }
}
__PinGroup vi4h {
	__Group = __Expression { __String = "pin4ah+pin4bh+pin4ch+pin4dh+pin4Ah+pin4Bh"; }
}
__PinGroup vi4l {
	__Group = __Expression { __String = "pin4al+pin4bl+pin4cl+pin4dl+pin4Al+pin4Bl"; }
}
__PinGroup vi4 {
	__Group = __Expression { __String = "vi4h+vi4l"; }
}
__PinGroup vi5h {
	__Group = __Expression { __String = "pin5ah+pin5bh+pin5ch+pin5dh+pin5Ah+pin5Bh"; }
}
__PinGroup vi5l {
	__Group = __Expression { __String = "pin5al+pin5bl+pin5cl+pin5dl+pin5Al+pin5Bl"; }
}
__PinGroup vi5 {
	__Group = __Expression { __String = "vi5h+vi5l"; }
}
__PinGroup vi6h {
	__Group = __Expression { __String = "pin6ah+pin6bh+pin6ch+pin6dh+pin6Ah+pin6Bh"; }
}
__PinGroup vi6l {
	__Group = __Expression { __String = "pin6al+pin6bl+pin6cl+pin6dl+pin6Al+pin6Bl"; }
}
__PinGroup vi6 {
	__Group = __Expression { __String = "vi6h+vi6l"; }
}
__PinGroup vi7h {
	__Group = __Expression { __String = "pin7ah+pin7bh+pin7ch+pin7dh+pin7Ah+pin7Bh"; }
}
__PinGroup vi7l {
	__Group = __Expression { __String = "pin7al+pin7bl+pin7cl+pin7dl+pin7Al+pin7Bl"; }
}
__PinGroup vi7 {
	__Group = __Expression { __String = "vi7h+vi7l"; }
}
__PinGroup vi8h {
	__Group = __Expression { __String = "pin8ah+pin8bh+pin8ch+pin8dh+pin8Ah+pin8Bh"; }
}
__PinGroup vi8l {
	__Group = __Expression { __String = "pin8al+pin8bl+pin8cl+pin8dl+pin8Al+pin8Bl"; }
}
__PinGroup vi8 {
	__Group = __Expression { __String = "vi8h+vi8l"; }
}
__PinGroup allVi {
	__Group = __Expression { __String = "vi1+vi2+vi3+vi4+vi5+vi6+vi7+vi8"; }
}
__PinGroup viah {
	__Group = __Expression { __String = "pin1ah+pin2ah+pin3ah+pin4ah+pin5ah+pin6ah+pin7ah+pin8ah"; }
}
__PinGroup vibh {
	__Group = __Expression { __String = "pin1bh+pin2bh+pin3bh+pin4bh+pin5bh+pin6bh+pin7bh+pin8bh"; }
}
__PinGroup vich {
	__Group = __Expression { __String = "pin1ch+pin2ch+pin3ch+pin4ch+pin5ch+pin6ch+pin7ch+pin8ch"; }
}
__PinGroup vidh {
	__Group = __Expression { __String = "pin1dh+pin2dh+pin3dh+pin4dh+pin5dh+pin6dh+pin7dh+pin8dh"; }
}
__PinGroup viAh {
	__Group = __Expression { __String = "pin1Ah+pin2Ah+pin3Ah+pin4Ah+pin5Ah+pin6Ah+pin7Ah+pin8Ah"; }
}
__PinGroup viBh {
	__Group = __Expression { __String = "pin1Bh+pin2Bh+pin3Bh+pin4Bh+pin5Bh+pin6Bh+pin7Bh+pin8Bh"; }
}

__TestProg viFpviEUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __AdapterBoard = adapterBoardFpvi;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

__SyncTable SyncTableBasic {
    __SyncRow SyncRefTrigOutShared1ToallVi {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigOutShared1"; }
        __DestinationPins = __Expression { __String = "allVi"; }
    }
    __SyncRow SyncRefTrigOutShared5ToallVi {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigOutShared5"; }
        __DestinationPins = __Expression { __String = "allVi"; }
    }
}

