Unison:U1.0:S4.2;

__PinType DSP_PT {
    __Type = DSPPin;
}
__PinType ResPinType {
    __Type = ResourcePin;
}
__AdapterBoard EUT_Adapterboard {
	__Pin { __Name = pins12; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "DIGNH" }; __SlotChannel[1] = Slot216.DIG_1; __SlotChannel[2] = Slot216.DIG_2; }
	}
	__Pin { __Name = pins34; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "DIGNH" }; __SlotChannel[1] = Slot217.DIG_1; __SlotChannel[2] = Slot217.DIG_2; }
	}
	__Pin { __Name = pins56; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT;
		__Connection[0] { __Instrument { "DIGNH" }; __SlotChannel[1] = Slot216.DIG_3; __SlotChannel[2] = Slot216.DIG_4; }
        }
	__Pin { __Name = pins78; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT;
		__Connection[0] { __Instrument { "DIGNH" }; __SlotChannel[1] = Slot217.DIG_3; __SlotChannel[2] = Slot217.DIG_4; }
        }
  	__MaxSite = 2;
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = EUT_Adapterboard;
}
