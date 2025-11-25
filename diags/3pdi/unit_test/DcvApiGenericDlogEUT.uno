Unison:U1.0:S4.1;

__PinType SharedNullPin {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = VIPin;
}


__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_2; }
	}
	__Pin { __Name = pin3; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_3; }
	}
	__Pin { __Name = pin4; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__Pin { __Name = pin5; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin6; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_6; }
	}
	__Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_7; }
	}
	__Pin { __Name = pin8; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_8; }
	}
	__Pin { __Name = pin9; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_9; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
