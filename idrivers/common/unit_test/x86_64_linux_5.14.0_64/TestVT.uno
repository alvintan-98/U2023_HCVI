Unison:U1.0:S3.6; /* 5.7 */

__PinType my_pt 
{
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;}}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11" }; __SlotChannel[1] = Slot11.VI_3; __SlotChannel[2] = Slot11.VI_4;}}
	__MaxSite = 2;
}

__PinGroup pin12
{
    __Group = __Expression { __String = "pin1+pin2"; }
}

__TestProg my_test 
{
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}
