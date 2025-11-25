Unison:U1.0:S4.1;

__PinType my_pt {
__Type = DSPPin;
  __Direction = Bidirect;
}

__PinType vi_pt {
__Type = VIPin;
}

__PinType dp_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}


__AdapterBoard my_lb {
	__Pin { __Name = pin1P; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_P; __SlotChannel[2] = @Slot0.AWG_3_P; }
	}
	__Pin { __Name = pin2P; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_P; __SlotChannel[2] = @Slot0.AWG_4_P; }
	}
	__Pin { __Name = pin1N; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_N; __SlotChannel[2] = @Slot0.AWG_3_N; }
	}
	__Pin { __Name = pin2N; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_N; __SlotChannel[2] = @Slot0.AWG_4_N; }
	}
	__Pin { __Name = digPin1P; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_1_P; __SlotChannel[2] = @Slot0.DIG_3_P; }
	}
	__Pin { __Name = digPin2P; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_2_P; __SlotChannel[2] = @Slot0.DIG_4_P; }
	}
	__Pin { __Name = digPin1N; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_1_N; __SlotChannel[2] = @Slot0.DIG_3_N; }
	}
	__Pin { __Name = digPin2N; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_2_N; __SlotChannel[2] = @Slot0.DIG_4_N; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = dp_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__Pin { __Name = PwrPin1; __XCoord = (0,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupOddP {
  __Group = __Expression { __String = "pin1P"; }
}
__PinGroup pinGroupEvenP {
  __Group = __Expression { __String = "pin2P"; }
}
__PinGroup pinGroupOddN {
  __Group = __Expression { __String = "pin1N"; }
}
__PinGroup pinGroupEvenN {
  __Group = __Expression { __String = "pin2N"; }
}
__PinGroup pinGroupP {
  __Group = __Expression { __String = "pin1P+pin2P"; }
}
__PinGroup pinGroupN {
  __Group = __Expression { __String = "pin1N+pin2N"; }
}
__PinGroup pinGroupPN {
  __Group = __Expression { __String = "pin1P+pin1N+pin2P+pin2N"; }
}

__PinGroup digPinGroupOddP {
  __Group = __Expression { __String = "digPin1P"; }
}
__PinGroup digPinGroupEvenP {
  __Group = __Expression { __String = "digPin2P"; }
}
__PinGroup digPinGroupOddN {
  __Group = __Expression { __String = "digPin1N"; }
}
__PinGroup digPinGroupEvenN {
  __Group = __Expression { __String = "digPin2N"; }
}
__PinGroup digPinGroupP {
  __Group = __Expression { __String = "digPin1P+digPin2P"; }
}
__PinGroup digPinGroupN {
  __Group = __Expression { __String = "digPin1N+digPin2N"; }
}
__PinGroup digPinGroupPN {
  __Group = __Expression { __String = "digPin1P+digPin1N+digPin2P+digPin2N"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "mixPin"; }
        __DestinationPins = __Expression { __String = "PwrPin1"; }
    }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
