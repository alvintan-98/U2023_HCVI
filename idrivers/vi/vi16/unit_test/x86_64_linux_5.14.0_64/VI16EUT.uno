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
	__Pin { __Name = vi16pin; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot5.VI_2; }
    }
	__Pin { __Name = vi16pin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16" }; __SlotChannel[1] = Slot8.VI_15; __SlotChannel[2] = Slot5.VI_16; }
    }
	__Pin { __Name = vi16bpin; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot13.VI_1; }
    }
	__Pin { __Name = vi16bpin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_3; __SlotChannel[2] = Slot7.VI_4; }
    }
	__Pin { __Name = vi16bpin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_5; __SlotChannel[2] = Slot7.VI_6; }
    }
	__Pin { __Name = vi16bpin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_7; __SlotChannel[2] = Slot7.VI_8; }
    }
	__Pin { __Name = vi16bpin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_9; __SlotChannel[2] = Slot7.VI_10; }
    }
	__Pin { __Name = vi16bpin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_11; __SlotChannel[2] = Slot7.VI_12; }
    }
	__Pin { __Name = vi16bpin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_13; __SlotChannel[2] = Slot7.VI_14; }
    }
	__Pin { __Name = vi16bpin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot7.VI_15; __SlotChannel[2] = Slot13.VI_2; }
    }
	__Pin { __Name = vi16bpin9; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI16B" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot6.VI_2; }
    }
	__Pin { __Name = dvmpin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __MaxSite = 2;
}
__PinGroup vi16pins
{
        __Group = __Expression { __String = "vi16pin+vi16bpin"; }
}
__PinGroup vi16refpins
{
        __Group = __Expression { __String = "vi16pin8+vi16bpin8"; }
}
__PinGroup vi16bboardpins
{
        __Group = __Expression { __String = "vi16bpin+vi16bpin2+vi16bpin3+vi16bpin4+vi16bpin5+vi16bpin6+vi16bpin7+vi16bpin8"; }
}
__PinGroup vi16bsurroundpins
{
        __Group = __Expression { __String = "vi16pin8+vi16bpin9"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

