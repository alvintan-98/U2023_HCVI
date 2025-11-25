Unison:U1.0:S4.3;

__PinType my_pt {
__Type = ResourcePin;
}
__PinType cbit_pt {
__Type = CBitPin;
  __Direction = Input;
}
__PinType dsp_pt {
__Type = DSPPin;
}
__PinType vi_pt {
__Type = VIPin;
}
__PinType null_pt {
  __Type = NullPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinP5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = @Slot0.P5V_1; }
	}
	__Pin { __Name = pinN5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN5V" }; __SlotChannel[1] = @Slot0.N5V_1; }
	}
	__Pin { __Name = pinR5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUR5V" }; __SlotChannel[1] = @Slot0.R5V_1; }
	}
	__Pin { __Name = pinP12; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP12V" }; __SlotChannel[1] = @Slot0.P12V_1; }
	}
	__Pin { __Name = pinP15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP15V" }; __SlotChannel[1] = @Slot0.P15V_1; }
	}
	__Pin { __Name = pinN15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN15V" }; __SlotChannel[1] = @Slot0.N15V_1; }
	}
	__Pin { __Name = pinP48; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP48V" }; __SlotChannel[1] = @Slot0.P48V_1; }
	}
	__Pin { __Name = pinCal; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUCAL" }; __SlotChannel[1] = @Slot0.CAL_1; }
	}
	__Pin { __Name = pinAbus1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUABUS" }; __SlotChannel[1] = @Slot0.ABUS_1; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A,DMM34461A" }; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pinSyncIn; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; }
	}
	__Pin { __Name = pinSyncOut; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_2; }
	}
	__Pin { __Name = trOut1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = trOut2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = trOut3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_3; }
	}
	__Pin { __Name = trOut4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_4; }
	}
	__Pin { __Name = trOut5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_5; }
	}
	__Pin { __Name = trOut6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_60; }
	}
	__Pin { __Name = trOut7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_7; }
	}
	__Pin { __Name = trOut8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_8; }
	}
	__Pin { __Name = trIn1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
	}
	__Pin { __Name = trIn2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_2; }
	}
	__Pin { __Name = trIn3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; }
	}
	__Pin { __Name = trIn4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_4; }
	}
	__Pin { __Name = trIn5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_5; }
	}
	__Pin { __Name = trIn6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_60; }
	}
	__Pin { __Name = trIn7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_7; }
	}
	__Pin { __Name = trIn8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_8; }
	}
	__Pin { __Name = pinCbit; __XCoord = (  0,0); __Shape = 0; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = @Slot0.CBIT_1; }
	}
	__Pin { __Name = pinDspAwg1; __XCoord = (0,0); __Shape = 0; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; }
	}
	__Pin { __Name = pinVi1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pinVi2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; }
	}
	__Pin { __Name = pinNull; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
		__Connection[0] { }
	}
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_vtap {
	__Pin { __Name = pinP5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = @Slot0.P5V_1; }
	}
	__Pin { __Name = pinP15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP15V" }; __SlotChannel[1] = @Slot0.P15V_1; }
	}
	__Pin { __Name = pinN15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN15V" }; __SlotChannel[1] = @Slot0.N15V_1; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A,DMM34461A" }; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pinSyncIn; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; }
	}
	__Pin { __Name = pinSyncOut; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; }
	}
	__Pin { __Name = trOut1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = trOut2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = trOut3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_3; }
	}
	__Pin { __Name = trOut4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_4; }
	}
	__Pin { __Name = trOut5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_5; }
	}
	__Pin { __Name = trOut6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_60; }
	}
	__Pin { __Name = trOut7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_7; }
	}
	__Pin { __Name = trOut8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_8; }
	}
	__Pin { __Name = trIn1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
	}
	__Pin { __Name = trIn2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_2; }
	}
	__Pin { __Name = trIn3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; }
	}
	__Pin { __Name = trIn4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_4; }
	}
	__Pin { __Name = trIn5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_5; }
	}
	__Pin { __Name = trIn6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_60; }
	}
	__Pin { __Name = trIn7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_7; }
	}
	__Pin { __Name = trIn8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_8; }
	}
	__Pin { __Name = pinCbit; __XCoord = (  0,0); __Shape = 0; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_1; }
	}
	__Pin { __Name = pinDspAwg1; __XCoord = (0,0); __Shape = 0; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; }
	}
	__Pin { __Name = pinVi1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pinVi2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; }
	}
	__Pin { __Name = pinNull; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
		__Connection[0] { }
	}
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_dflt {
	__Pin { __Name = pinP5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = @Slot0.P5V_1; }
	}
	__Pin { __Name = pinP15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP15V" }; __SlotChannel[1] = @Slot0.P15V_1; }
	}
	__Pin { __Name = pinN15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN15V" }; __SlotChannel[1] = @Slot0.N15V_1; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A,DMM34461A" }; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pinSyncIn; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; }
	}
	__Pin { __Name = pinSyncOut; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; }
	}
	__Pin { __Name = trOut1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = trOut2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = trOut3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_3; }
	}
	__Pin { __Name = trOut4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_4; }
	}
	__Pin { __Name = trOut5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_5; }
	}
	__Pin { __Name = trOut6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_60; }
	}
	__Pin { __Name = trOut7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_7; }
	}
	__Pin { __Name = trOut8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_8; }
	}
	__Pin { __Name = trIn1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
	}
	__Pin { __Name = trIn2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_2; }
	}
	__Pin { __Name = trIn3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; }
	}
	__Pin { __Name = trIn4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_4; }
	}
	__Pin { __Name = trIn5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_5; }
	}
	__Pin { __Name = trIn6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_60; }
	}
	__Pin { __Name = trIn7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_7; }
	}
	__Pin { __Name = trIn8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_8; }
	}
	__Pin { __Name = pinDspAwg1; __XCoord = (0,0); __Shape = 0; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; }
	}
	__Pin { __Name = pinVi1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pinVi2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; }
	}
	__Pin { __Name = pinNull; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
		__Connection[0] { }
	}
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_2Sites {
	__Pin { __Name = pinP5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = @Slot0.P5V_1; __SlotChannel[2] = @Slot1.P5V_1; }
	}
	__Pin { __Name = pinN5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN5V" }; __SlotChannel[1] = @Slot0.N5V_1; __SlotChannel[2] = @Slot1.N5V_1; }
	}
	__Pin { __Name = pinR5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUR5V" }; __SlotChannel[1] = @Slot0.R5V_1; __SlotChannel[2] = @Slot1.R5V_1; }
	}
	__Pin { __Name = pinP12; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP12V" }; __SlotChannel[1] = @Slot0.P12V_1; __SlotChannel[2] = @Slot1.P12V_1; }
	}
	__Pin { __Name = pinP15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP15V" }; __SlotChannel[1] = @Slot0.P15V_1; __SlotChannel[2] = @Slot1.P15V_1; }
	}
	__Pin { __Name = pinN15; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUN15V" }; __SlotChannel[1] = @Slot0.N15V_1; __SlotChannel[2] = @Slot1.N15V_1; }
	}
	__Pin { __Name = pinP48; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUP48V" }; __SlotChannel[1] = @Slot0.P48V_1; __SlotChannel[2] = @Slot1.P48V_1; }
	}
	__Pin { __Name = pinCal; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUCAL" }; __SlotChannel[1] = @Slot0.CAL_1; __SlotChannel[2] = @Slot1.CAL_1; }
	}
	__Pin { __Name = pinAbus1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUABUS" }; __SlotChannel[1] = @Slot0.ABUS_1; __SlotChannel[2] = @Slot0.ABUS_3; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A,DMM34461A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pinSyncIn; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; __SlotChannel[2] = @Slot1.SYNC_2; }
	}
	__Pin { __Name = pinSyncOut; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_2; __SlotChannel[2] = @Slot1.SYNC_1; }
	}
	__Pin { __Name = trOut1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_11; }
	}
	__Pin { __Name = trOut2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_2; __SlotChannel[2] = @SYSTRIGOUT_12; }
	}
	__Pin { __Name = trOut3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_3; __SlotChannel[2] = @SYSTRIGOUT_13; }
	}
	__Pin { __Name = trOut4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_4; __SlotChannel[2] = @SYSTRIGOUT_14; }
	}
	__Pin { __Name = trOut5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_5; __SlotChannel[2] = @SYSTRIGOUT_15; }
	}
	__Pin { __Name = trOut6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_60; __SlotChannel[2] = @SYSTRIGOUT_16; }
	}
	__Pin { __Name = trOut7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_7; __SlotChannel[2] = @SYSTRIGOUT_17; }
	}
	__Pin { __Name = trOut8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_8; __SlotChannel[2] = @SYSTRIGOUT_18; }
	}
	__Pin { __Name = trIn1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_11; }
	}
	__Pin { __Name = trIn2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_2; __SlotChannel[2] = @SYSTRIGIN_12; }
	}
	__Pin { __Name = trIn3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; __SlotChannel[2] = @SYSTRIGIN_13; }
	}
	__Pin { __Name = trIn4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_4; __SlotChannel[2] = @SYSTRIGIN_14; }
	}
	__Pin { __Name = trIn5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_5; __SlotChannel[2] = @SYSTRIGIN_15; }
	}
	__Pin { __Name = trIn6; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_60; __SlotChannel[2] = @SYSTRIGIN_16; }
	}
	__Pin { __Name = trIn7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_7; __SlotChannel[2] = @SYSTRIGIN_17; }
	}
	__Pin { __Name = trIn8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_8; __SlotChannel[2] = @SYSTRIGIN_18; }
	}
	__Pin { __Name = pinCbit; __XCoord = (  0,0); __Shape = 0; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = @Slot0.CBIT_1; __SlotChannel[2] = @Slot0.CBIT_2; }
	}
	__Pin { __Name = pinDspAwg1; __XCoord = (0,0); __Shape = 0; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = pinVi1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_3; }
	}
	__Pin { __Name = pinVi2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__Pin { __Name = pinNull; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
		__Connection[0] { }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupSupplies
{
  __Group = __Expression { __String = "pinP48+pinP15+pinN15+pinP12+pinP5+pinN5+pinR5"; }
}
__PinGroup pinGroupSupplies_vtap
{
  __Group = __Expression { __String = "pinP15+pinN15+pinP5"; }
}
__PinGroup pinGroupCal
{
  __Group = __Expression { __String = "pinCal"; }
}
__PinGroup pinGroupDmm
{
  __Group = __Expression { __String = "pinDmm"; }
}
__PinGroup pinAllTrigsOut {
  __Group = __Expression { __String = "trOut1+trOut2"; }
}
__PinGroup pinTrigsIn {
  __Group = __Expression { __String = "trIn4+trIn5+trIn8"; }
}
__PinGroup pinAllTrigsIn {
  __Group = __Expression { __String = "pinTrigsIn+trIn1+trIn3"; }
}
__PinGroup pinAllTrigsInVtap {
  __Group = __Expression { __String = "pinTrigsIn+trIn1"; }
}
__PinGroup pinGroupDsp1
{
  __Group = __Expression { __String = "pinDspAwg1"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb_dflt;
  __BinMap = __BinMap {
  }
  __Mode = 0x00000000, 0x00000000, 0x00000001;
  __FunctionalFails = 1;
  __IOStreamList[0] {
    __IOStreamType = DataViewIO;
    __IOStreamCode = 0x00001bff;
  }
  __LotTypeSummary = "Lot";
  __ReportSummary = "Final";
}

__SyncTable SyncTableInvalidPowerPinAsSource {
  __SyncRow SyncBadSource {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinP5"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}
__SyncTable SyncTableInvalidCbitPinAsSource {
  __SyncRow SyncBadSource {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinCbit"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}
__SyncTable SyncTableInvalidPowerPinAsDestination {
  __SyncRow SyncBadDestination {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinP48"; }
  }
}
__SyncTable SyncTableInvalidCbitPinAsDestination {
  __SyncRow SyncBadDestination {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinCbit"; }
  }
}
__SyncTable SyncTableNotSupported {
  __SyncRow SyncNotSupported1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
  __SyncRow SyncNotSupported2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}
__SyncTable SyncTableNotSupportedNC {
  __SyncRow SyncNotSupported1 {
    __SyncType = __Expression { __String = "SyncType:NoConnect"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}

__SyncTable SyncTable0 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "pinVi1+pinNull"; }
  }
}
__SyncTable SyncTable1 {
  __SyncRow SysTrigOut1ToVi1SysTrigIn1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "pinVi1+trIn1+pinNull"; }
  }
  __SyncRow NullToVi1SysTrigIn1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinNull"; }
    __DestinationPins = __Expression { __String = "pinVi1+trIn1"; }
  }
  __SyncRow SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinSyncIn+pinTrigsIn+pinVi2"; }
  }
  __SyncRow NullToSysTrigIn3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinNull"; }
    __DestinationPins = __Expression { __String = "trIn3"; }
  }
  __SyncRow SDUSyncOutToSysTrigIn3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinSyncOut"; }
    __DestinationPins = __Expression { __String = "trIn3"; }
  }
  __SyncRow SysTrigOut1ToVi1SysTrigIn4 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "pinVi1+trIn4"; }
  }
}

