Unison:SyntaxRevision6.310000;

__PinType null_pt {
    __Type = NullPin;
}
__PinType pt1 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt2 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt3 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt4 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt5 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt6 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt7 {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinType pt8 {
    __Type = DigitalPin;
    __Mux = __False;
}

__PinType power1 {
__Type = VIPin;
    Min {
        IccMax = __Expression { __String = "-500mA"; }
    }
    Max {
        IccMax = __Expression { __String = "500mA"; }
        PowerSupply = __Expression { __String = "3.2V"; }
        LoadComp = __Expression { __String = "1uF"; }
    }
}


__AdapterBoard Normal_2_Sites {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pt1; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_4; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pt1; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_5; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pt1; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_6; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pt1; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_7; }
	}
	__Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pt2; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_8; }
	}
	__Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pt2; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_9; }
	}
	__Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pt2; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_10; }
	}
	__Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pt2; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_11; }
	}
	__Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pt3; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_12; }
	}
	__Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pt3; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_13; }
	}
	__Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pt3; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_14; }
	}
	__Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pt3; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_15; }
	}
	__Pin { __Name = P12; __XCoord = (600,120); __Shape = 16; __PinType = pt4; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot19.DP_0; }
	}
	__Pin { __Name = P13; __XCoord = (600,120); __Shape = 16; __PinType = pt4; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot19.DP_1; }
	}
	__Pin { __Name = P14; __XCoord = (600,120); __Shape = 16; __PinType = pt4; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot19.DP_2; }
	}
	__Pin { __Name = P15; __XCoord = (600,120); __Shape = 16; __PinType = pt4; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot19.DP_3; }
	}
	__Pin { __Name = P16; __XCoord = (600,120); __Shape = 16; __PinType = pt5; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_4; }
	}
	__Pin { __Name = P17; __XCoord = (600,120); __Shape = 16; __PinType = pt5; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_5; }
	}
	__Pin { __Name = P18; __XCoord = (600,120); __Shape = 16; __PinType = pt5; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_6; }
	}
	__Pin { __Name = P19; __XCoord = (600,120); __Shape = 16; __PinType = pt5; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_7; }
	}
	__Pin { __Name = P20; __XCoord = (600,120); __Shape = 16; __PinType = pt6; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_8; }
	}
	__Pin { __Name = P21; __XCoord = (600,120); __Shape = 16; __PinType = pt6; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_9; }
	}
	__Pin { __Name = P22; __XCoord = (600,120); __Shape = 16; __PinType = pt6; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_10; }
	}
	__Pin { __Name = P23; __XCoord = (600,120); __Shape = 16; __PinType = pt6; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_11; }
	}
	__Pin { __Name = P24; __XCoord = (600,120); __Shape = 16; __PinType = pt7; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_12; }
	}
	__Pin { __Name = P25; __XCoord = (600,120); __Shape = 16; __PinType = pt7; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_13; }
	}
	__Pin { __Name = P26; __XCoord = (600,120); __Shape = 16; __PinType = pt7; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_14; }
	}
	__Pin { __Name = P27; __XCoord = (600,120); __Shape = 16; __PinType = pt7; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_15; }
	}
	__Pin { __Name = P28; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot14.DP_0; }
	}
	__Pin { __Name = P29; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot14.DP_1; }
	}
	__Pin { __Name = P30; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot14.DP_2; }
	}
	__Pin { __Name = P31; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot14.DP_3; }
	}
	__Pin { __Name = P32; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot14.DP_4; }
	}
	__Pin { __Name = P33; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot14.DP_5; }
	}
	__Pin { __Name = P34; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; __SlotChannel[2] = Slot14.DP_6; }
	}
	__Pin { __Name = P35; __XCoord = (600,120); __Shape = 16; __PinType = pt8; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot14.DP_7; }
	}
	__MaxSite = 2;
}


__PinGroup Lbus {
	__Group = __Expression { __String = " P00+P01+P02+P03+P04+P05+P06+P07+P08+P09+P10+P11+P12+P13+P14+P15"; }
}
__PinGroup Hbus {
	__Group = __Expression { __String = " P16+P17+P18+P19+P20+P21+P22+P23+P24+P25+P26+P27+P28+P29+P30+P31"; }
}
__PinGroup DataPins {
	__Group = __Expression { __String = " Lbus+Hbus"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "DataPins"; }
}
__PinGroup ChanA {
	__Group = __Expression { __String = "P00+P04+P08+P12+P16+P20+P24+P28"; }
}
__PinGroup ChanB {
	__Group = __Expression { __String = "P01+P05+P09+P13+P17+P21+P25+P29"; }
}
__PinGroup ChanC {
	__Group = __Expression { __String = "P02+P06+P10+P14+P18+P22+P26+P30"; }
}
__PinGroup ChanD {
	__Group = __Expression { __String = "P03+P07+P11+P15+P19+P23+P27+P31"; }
}
