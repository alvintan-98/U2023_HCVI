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
__PinType cbit_pt {
    __Type = CBitPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = oviPin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot3.VI_3; }
    }
	__Pin { __Name = oviPin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_4; __SlotChannel[2] = Slot3.VI_4; }
    }
	__Pin { __Name = oviPin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; __SlotChannel[2] = Slot3.VI_5; }
    }   
	__Pin { __Name = oviPin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_6; __SlotChannel[2] = Slot3.VI_6; }
    }
	__Pin { __Name = oviPin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_7; __SlotChannel[2] = Slot3.VI_7; }
    }
	__Pin { __Name = oviPin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_8; __SlotChannel[2] = Slot3.VI_8; }
    } 
	__Pin { __Name = oviPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot3.VI_1; }
    }
	__Pin { __Name = oviPin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_2; __SlotChannel[2] = Slot3.VI_2; }
    }
	__Pin { __Name = oviPin9; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot5.VI_3; }
    }
	__Pin { __Name = oviPin10; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot4.VI_4; __SlotChannel[2] = Slot5.VI_4; }
    }
  __Pin { __Name = cbitPin1; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_3; __SlotChannel[2] = Slot2.CBIT_4; }
    } 
  __Pin { __Name = cbitPin2; __XCoord = (480,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_5; __SlotChannel[2] = Slot2.CBIT_6; }
    } 
	__Pin { __Name = dvmpin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }     
    __MaxSite = 2;
}
__PinGroup Pin1and2
{
        __Group = __Expression { __String = "oviPin1+oviPin2"; }
}
__PinGroup Pin3and4
{
        __Group = __Expression { __String = "oviPin3+oviPin4"; }
}
__PinGroup Pin5and6
{
        __Group = __Expression { __String = "oviPin5+oviPin6"; }
}
__PinGroup Pin7and8
{
        __Group = __Expression { __String = "oviPin7+oviPin8"; }
}
__PinGroup Pin9and10
{
        __Group = __Expression { __String = "oviPin9+oviPin10"; }
}
__PinGroup allOviPins
{
        __Group = __Expression { __String = "oviPin1+oviPin2+oviPin3+oviPin4+oviPin5+oviPin6+oviPin7+oviPin8"; }
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

