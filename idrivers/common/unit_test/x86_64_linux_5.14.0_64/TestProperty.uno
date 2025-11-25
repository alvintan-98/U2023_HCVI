Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt 
{
    __Type = NullPin;
}

__PinType my_pt 
{
    __Type = VIPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin12a; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11,P12" }; 
		__SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot12.VI_2; }}
	__Pin { __Name = pin12b; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11,P12" }; 
		__SlotChannel[1] = Slot11.VI_4; __SlotChannel[2] = Slot12.VI_3; }}
	__Pin { __Name = pin1;   __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11" }; 
		__SlotChannel[1] = Slot11.VI_3; __SlotChannel[2] = Slot11.VI_2; }}
	__Pin { __Name = pin111;   __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11" }; 
		__SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2; }}
	__Pin { __Name = pin112;   __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "P11" }; 
		__SlotChannel[1] = Slot11.VI_3; __SlotChannel[2] = Slot11.VI_4; }}
    __MaxSite = 2;
}

__PinGroup pin12
{
    __Group = __Expression { __String = "pin12a+pin12b"; }
}

__PinGroup pin11
{
    __Group = __Expression { __String = "pin111+pin112"; }
}

__TestProg my_test 
{
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}
