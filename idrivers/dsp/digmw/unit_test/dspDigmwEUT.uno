Unison:U1.0:S4.1;

__PinType ana_pt {
__Type = DSPPin;
  __Direction = Bidirect;
}
__PinType res_pt {
__Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = awgPin1P; __XCoord = (  0,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_P; __SlotChannel[2] = @Slot0.AWG_3_P; }
	}
	__Pin { __Name = awgPin2P; __XCoord = (100,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_P; __SlotChannel[2] = @Slot0.AWG_4_P; }
	}
	__Pin { __Name = awgPin1N; __XCoord = (200,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_N; __SlotChannel[2] = @Slot0.AWG_3_N; }
	}
	__Pin { __Name = awgPin2N; __XCoord = (300,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_N; __SlotChannel[2] = @Slot0.AWG_4_N; }
	}
	__Pin { __Name = digPin1P; __XCoord = (  0,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_1_P; __SlotChannel[2] = @Slot0.DIG_3_P; }
	}
	__Pin { __Name = digPin2P; __XCoord = (100,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_2_P; __SlotChannel[2] = @Slot0.DIG_4_P; }
	}
	__Pin { __Name = digPin1N; __XCoord = (200,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_1_N; __SlotChannel[2] = @Slot0.DIG_3_N; }
	}
	__Pin { __Name = digPin2N; __XCoord = (300,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_2_N; __SlotChannel[2] = @Slot0.DIG_4_N; }
	}
	__Pin { __Name = trOut; __XCoord = (400,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupP {
  __Group = __Expression { __String = "digPin1P+digPin2P"; }
}
__PinGroup pinGroupN {
  __Group = __Expression { __String = "digPin1N+digPin2N"; }
}
__PinGroup pinGroup1 {
  __Group = __Expression { __String = "digPin1P+digPin1N"; }
}
__PinGroup pinGroup2 {
  __Group = __Expression { __String = "digPin2P+digPin2N"; }
}
__PinGroup awgPinGroupP {
  __Group = __Expression { __String = "awgPin1P+awgPin2P"; }
}
__PinGroup digPinGroupP {
  __Group = __Expression { __String = "pinGroupP"; }
}
__PinGroup pinGroupPN {
  __Group = __Expression { __String = "digPin1P+digPin1N+digPin2P+digPin2N"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
__SyncTable SyncTable1 {
  __SyncRow mySyncRef {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut"; }
    __DestinationPins = __Expression { __String = "pinGroupPN"; }
  }
}
__ExternalRef {
  __Type = __UnitTestLibrary;
  __Path = "./";
  __Cache = dspDigmwLIB.utso;
}
