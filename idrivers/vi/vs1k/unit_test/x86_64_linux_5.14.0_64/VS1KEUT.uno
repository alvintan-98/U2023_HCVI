Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
__Type = VIPin;
}
__PinType my_res_pt {
__Type = ResourcePin;
}
__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VS1K" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_5; __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_7; }
    }
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VS1K" }; __SlotChannel[1] = Slot8.VI_8; __SlotChannel[2] = Slot8.VI_4; __SlotChannel[3] = Slot10.VI_2; __SlotChannel[4] = Slot10.VI_6; }
    }
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VS1K" }; __SlotChannel[1] = Slot8.VI_2; __SlotChannel[2] = Slot8.VI_6; __SlotChannel[3] = Slot10.VI_4; __SlotChannel[4] = Slot10.VI_8; }
    }
	__Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VS1K" }; __SlotChannel[1] = Slot8.VI_3; __SlotChannel[2] = Slot8.VI_7; __SlotChannel[3] = Slot10.VI_5; __SlotChannel[4] = Slot10.VI_1; }
    }
	__Pin { __Name = dvmpin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __MaxSite = 4;
}
__PinGroup twopins
{
        __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup allpins
{
        __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

