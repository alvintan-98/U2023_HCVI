Unison:U1.0:S3.6; /* 5.7 */

__PinType my_pt 
{
    __Type = VIPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11,P12,P13" }; 
		__SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_8; __SlotChannel[3] = Slot12.VI_9; __SlotChannel[4] = Slot13.VI_3_A_HF; }}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11,P12,P13" };
		__SlotChannel[1] = Slot12.VI_13; __SlotChannel[2] = Slot12.VI_12; __SlotChannel[3] = Slot13.VI_4_A_HF; __SlotChannel[4] = Slot11.VI_2; }}
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11,P12,P13" }; 
		__SlotChannel[1] = Slot13.VI_5_A_HF; __SlotChannel[2] = Slot13.VI_7_A_HF; __SlotChannel[3] = Slot11.VI_6; __SlotChannel[4] = Slot12.VI_16; }}
	__MaxSite = 4;
}

__PinGroup all_pins
{
    __Group = __Expression { __String = "pin1+pin2+pin3"; }
}

__TestProg my_test 
{
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}
