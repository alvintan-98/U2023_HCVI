Unison:U1.0:S4.1;

__PinType  PinTypeVI_12p5V{
__Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-1.8mA"; }
        PinVoltage = __Expression { __String = "-10V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.8mA"; }
        PinVoltage = __Expression { __String = "11.5V"; }
    }
}
__PinType  PinTypeVI_25V{
__Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-1.8mA"; }
        PinVoltage = __Expression { __String = "-2V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.8mA"; }
        PinVoltage = __Expression { __String = "25V"; }
    }
}
__PinType  PinTypeVI_PinTypeCons{
__Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-1mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1mA"; }
        PinVoltage = __Expression { __String = "1V"; }
    }
}
__PinType  PinTypeVI_NoPinTypeCons{
__Type = VIPin;
}


__AdapterBoard my_lb {
	__Pin { __Name = Pin300_12p5V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_33; __SlotChannel[3] = @Slot0.VI_37; }
	}
	__Pin { __Name = Pin300_12p5V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_113; __SlotChannel[3] = @Slot0.VI_117; }
	}
	__Pin { __Name = Pin300_12p5V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_193; __SlotChannel[3] = @Slot0.VI_197; }
	}
	__Pin { __Name = Pin300_12p5V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_261; __SlotChannel[2] = @Slot0.VI_270; __SlotChannel[3] = @Slot0.VI_277; }
	}
	__Pin { __Name = Pin3K_12p5V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_34; __SlotChannel[3] = @Slot0.VI_38; }
	}
	__Pin { __Name = Pin3K_12p5V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_114; __SlotChannel[3] = @Slot0.VI_118; }
	}
	__Pin { __Name = Pin3K_12p5V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_194; __SlotChannel[3] = @Slot0.VI_198; }
	}
	__Pin { __Name = Pin3K_12p5V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_262; __SlotChannel[2] = @Slot0.VI_274; __SlotChannel[3] = @Slot0.VI_278; }
	}
	__Pin { __Name = Pin30K_12p5V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_35; __SlotChannel[3] = @Slot0.VI_39; }
	}
	__Pin { __Name = Pin30K_12p5V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_115; __SlotChannel[3] = @Slot0.VI_119; }
	}
	__Pin { __Name = Pin30K_12p5V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_195; __SlotChannel[3] = @Slot0.VI_199; }
	}
	__Pin { __Name = Pin30K_12p5V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_263; __SlotChannel[2] = @Slot0.VI_275; __SlotChannel[3] = @Slot0.VI_279; }
	}
	__Pin { __Name = Pin300K_12p5V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_36; __SlotChannel[3] = @Slot0.VI_40; }
	}
	__Pin { __Name = Pin300K_12p5V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_116; __SlotChannel[3] = @Slot0.VI_120; }
	}
	__Pin { __Name = Pin300K_12p5V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_196; __SlotChannel[3] = @Slot0.VI_200; }
	}
	__Pin { __Name = Pin300K_12p5V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_12p5V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_264; __SlotChannel[2] = @Slot0.VI_276; __SlotChannel[3] = @Slot0.VI_280; }
	}
	__Pin { __Name = Pin300_25V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_3; __SlotChannel[2] = @Slot1.VI_33; __SlotChannel[3] = @Slot1.VI_37; }
	}
	__Pin { __Name = Pin300_25V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_83; __SlotChannel[2] = @Slot1.VI_113; __SlotChannel[3] = @Slot1.VI_117; }
	}
	__Pin { __Name = Pin300_25V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_163; __SlotChannel[2] = @Slot1.VI_193; __SlotChannel[3] = @Slot1.VI_197; }
	}
	__Pin { __Name = Pin300_25V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_261; __SlotChannel[2] = @Slot1.VI_270; __SlotChannel[3] = @Slot1.VI_277; }
	}
	__Pin { __Name = Pin3K_25V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_4; __SlotChannel[2] = @Slot1.VI_34; __SlotChannel[3] = @Slot1.VI_38; }
	}
	__Pin { __Name = Pin3K_25V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_84; __SlotChannel[2] = @Slot1.VI_114; __SlotChannel[3] = @Slot1.VI_118; }
	}
	__Pin { __Name = Pin3K_25V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_164; __SlotChannel[2] = @Slot1.VI_194; __SlotChannel[3] = @Slot1.VI_198; }
	}
	__Pin { __Name = Pin3K_25V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_262; __SlotChannel[2] = @Slot1.VI_274; __SlotChannel[3] = @Slot1.VI_278; }
	}
	__Pin { __Name = Pin30K_25V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_5; __SlotChannel[2] = @Slot1.VI_35; __SlotChannel[3] = @Slot1.VI_39; }
	}
	__Pin { __Name = Pin30K_25V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_85; __SlotChannel[2] = @Slot1.VI_115; __SlotChannel[3] = @Slot1.VI_119; }
	}
	__Pin { __Name = Pin30K_25V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_165; __SlotChannel[2] = @Slot1.VI_195; __SlotChannel[3] = @Slot1.VI_199; }
	}
	__Pin { __Name = Pin30K_25V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_263; __SlotChannel[2] = @Slot1.VI_275; __SlotChannel[3] = @Slot1.VI_279; }
	}
	__Pin { __Name = Pin300K_25V_1; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_6; __SlotChannel[2] = @Slot1.VI_36; __SlotChannel[3] = @Slot1.VI_40; }
	}
	__Pin { __Name = Pin300K_25V_2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_86; __SlotChannel[2] = @Slot1.VI_116; __SlotChannel[3] = @Slot1.VI_120; }
	}
	__Pin { __Name = Pin300K_25V_3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_166; __SlotChannel[2] = @Slot1.VI_196; __SlotChannel[3] = @Slot1.VI_200; }
	}
	__Pin { __Name = Pin300K_25V_4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_25V; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot1.VI_264; __SlotChannel[2] = @Slot1.VI_276; __SlotChannel[3] = @Slot1.VI_280; }
	}
	__Pin { __Name = Pin_NoPinTypeCons; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_NoPinTypeCons; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot2.VI_264; __SlotChannel[2] = @Slot2.VI_276; __SlotChannel[3] = @Slot2.VI_280; }
	}
	__Pin { __Name = Pin_PinTypeCons; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI_PinTypeCons; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot3.VI_264; __SlotChannel[2] = @Slot3.VI_276; __SlotChannel[3] = @Slot3.VI_280; }
	}
	__MaxSite = 3;
	__SyncToConfig = __True;
}

__PinGroup PG_12p5V {
	__Group = __Expression { __String = "Pin300_12p5V_1+Pin300_12p5V_2+Pin300_12p5V_3+Pin300_12p5V_4+Pin3K_12p5V_1+Pin3K_12p5V_2+Pin3K_12p5V_3+Pin3K_12p5V_4+Pin30K_12p5V_1+Pin30K_12p5V_2+Pin30K_12p5V_3+Pin30K_12p5V_4+Pin300K_12p5V_1+Pin300K_12p5V_2+Pin300K_12p5V_3+Pin300K_12p5V_4"; }
}

__PinGroup PG_25V {
	__Group = __Expression { __String = "Pin300_25V_1+Pin300_25V_2+Pin300_25V_3+Pin300_25V_4+Pin3K_25V_1+Pin3K_25V_2+Pin3K_25V_3+Pin3K_25V_4+Pin30K_25V_1+Pin30K_25V_2+Pin30K_25V_3+Pin30K_25V_4+Pin300K_25V_1+Pin300K_25V_2+Pin300K_25V_3+Pin300K_25V_4"; }
}
__PinGroup PG_12p5V_Odd {
	__Group = __Expression { __String = "Pin300_12p5V_1+Pin300_12p5V_3+Pin3K_12p5V_1+Pin3K_12p5V_3+Pin30K_12p5V_1+Pin30K_12p5V_3+Pin300K_12p5V_1+Pin300K_12p5V_3"; }
}
__PinGroup PG_12p5V_Even {
	__Group = __Expression { __String = "Pin300_12p5V_2+Pin300_12p5V_4+Pin3K_12p5V_2+Pin3K_12p5V_4+Pin30K_12p5V_2+Pin30K_12p5V_4+Pin300K_12p5V_2+Pin300K_12p5V_4"; }
}
__PinGroup PG300_12p5V {
	__Group = __Expression { __String = "Pin300_12p5V_1+Pin300_12p5V_2+Pin300_12p5V_3+Pin300_12p5V_4";}
}
__PinGroup PG3K_12p5V {
	__Group = __Expression { __String = "Pin3K_12p5V_1+Pin3K_12p5V_2+Pin3K_12p5V_3+Pin3K_12p5V_4";}
}
__PinGroup PG30K_12p5V {
	__Group = __Expression { __String = "Pin30K_12p5V_1+Pin30K_12p5V_2+Pin30K_12p5V_3+Pin30K_12p5V_4";}
}
__PinGroup PG300K_12p5V {
	__Group = __Expression { __String = "Pin300K_12p5V_1+Pin300K_12p5V_2+Pin300K_12p5V_3+Pin300K_12p5V_4";}
}
__PinGroup AllPins {
	__Group = __Expression { __String = "PG_12p5V+PG_25V"; }
}

__Levels lvl_gx1_vi {
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Title = VI_Level;
        __Group = __Expression { __String = "pinGroupRng1"; }
        __ForceValue = __Expression { __String = "5.0V"; }
        __ForceRange = __Expression { __String = "5.5V"; }
        __MeasureRange = __Expression { __String = "200uA"; }
        __LowClamp = __Expression { __String = "-20mA"; }
        __HighClamp = __Expression { __String = "30mA"; }
        Delay = __Expression { __String = "14ms"; }
    }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}


