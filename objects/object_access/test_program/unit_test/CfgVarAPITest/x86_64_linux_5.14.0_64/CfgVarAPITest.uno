Unison:U1.0:S4.1;

__PinType digital_pt {
  __Type = DigitalPin;
}

__AdapterBoard my_bd {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_0; __SlotChannel[2] = Slot4.DP_4; __SlotChannel[3] = Slot4.DP_8; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_1; __SlotChannel[2] = Slot4.DP_5; __SlotChannel[3] = Slot4.DP_9; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_2; __SlotChannel[2] = Slot4.DP_6; __SlotChannel[3] = Slot4.DP_10; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_3; __SlotChannel[2] = Slot4.DP_7; __SlotChannel[3] = Slot4.DP_11; }
	}
	__MaxSite = 3;
}

__PinGroup pinGroup1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pinGroup1seg
{
  __Group = __Expression { __String = "pin1+pin2+pin3"; }
}
__PinGroup pinGroup3seg
{
  __Group = __Expression { __String = "pin1+pin5+pin7"; }
}
__PinGroup pinGroup15seg
{
  __Group = __Expression { __String = "pin1+pin5+pin7+pin8+pin9+pin10+pin11+pin12"; }
}
__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_bd;
}
