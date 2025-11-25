Unison:U1.0:S4.1;

__PinType my_pt {
    __Type = VIPin;
}
__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-512mA"; }
    }
    Max {
        IccMax = __Expression { __String = "512mA"; }
    }
}
__PinType my_gang_by4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-1.024A"; }
    }
    Max {
        IccMax = __Expression { __String = "1.024A"; }
    }
}
__PinType my_gang_by8_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        IccMax = __Expression { __String = "-2.048A"; }
    }
    Max {
        IccMax = __Expression { __String = "2.048A"; }
    }
}

__PinType pwt_pt {
    __Type = DigitalPin;
    __Mux = __False;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_7; }
	}
	__Pin { __Name = pin5; __XCoord = (400,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_9; }
	}
	__Pin { __Name = pin6; __XCoord = (500,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_11; }
	}
	__Pin { __Name = pin7; __XCoord = (600,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_13; }
	}
	__Pin { __Name = pin8; __XCoord = (700,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_15; }
	}
	__Pin { __Name = pin9; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_17; }
	}
	__Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_19; }
	}
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_21; }
	}
	__Pin { __Name = pin12; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_23; }
	}
	__Pin { __Name = pin13; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_25; }
	}
	__Pin { __Name = pin14; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_27; }
	}
	__Pin { __Name = pin15; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_29; }
	}
	__Pin { __Name = pin16; __XCoord = (100,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_31; }
	}
	__Pin { __Name = pin17; __XCoord = (200,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_33; }
	}
	__Pin { __Name = pin18; __XCoord = (300,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_35; }
	}
	__Pin { __Name = pin19; __XCoord = (400,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_37; }
	}
	__Pin { __Name = pin20; __XCoord = (500,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_39; }
	}
	__Pin { __Name = pin21; __XCoord = (600,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_41; }
	}
	__Pin { __Name = pin22; __XCoord = (700,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_43; }
	}
	__Pin { __Name = pin23; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_45; }
	}
	__Pin { __Name = pin24; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_47; }
	}
	__Pin { __Name = pin25; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_49; }
	}
	__Pin { __Name = pin26; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_51; }
	}
	__Pin { __Name = pin27; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_53; }
	}
	__Pin { __Name = pin28; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_55; }
	}
	__Pin { __Name = pin29; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_57; }
	}
	__Pin { __Name = pin30; __XCoord = (100,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_59; }
	}
	__Pin { __Name = pin31; __XCoord = (200,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_61; }
	}
	__Pin { __Name = pin32; __XCoord = (300,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_63; }
	}
	__Pin { __Name = pin33; __XCoord = (400,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_65; }
	}
	__Pin { __Name = pin34; __XCoord = (500,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_67; }
	}
	__Pin { __Name = pin35; __XCoord = (600,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_69; }
	}
	__Pin { __Name = pin36; __XCoord = (700,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_71; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__PinGroup pinGroupAll {
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
