Unison:U1.0:S4.1;

__PinType SharedNullPin {
    __Type = NullPin;
}
__PinType ana_pt {
__Type = DSPPin;
  __Direction = Bidirect;
}
__PinType res_pt {
__Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1P; __XCoord = (  0,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_P; __SlotChannel[2] = @Slot0.AWG_3_P; }
	}
	__Pin { __Name = pin2P; __XCoord = (100,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_P; __SlotChannel[2] = @Slot0.AWG_4_P; }
	}
	__Pin { __Name = pin1N; __XCoord = (200,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_N; __SlotChannel[2] = @Slot0.AWG_3_N; }
	}
	__Pin { __Name = pin2N; __XCoord = (300,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_N; __SlotChannel[2] = @Slot0.AWG_4_N; }
	}
	__Pin { __Name = pin3P; __XCoord = (  0,0); __Shape = 16; __PinType = SharedNullPin; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot1.AWG_1_P; __SlotChannel[2] = @Slot1.AWG_2_P; }
	}
	__Pin { __Name = trOut; __XCoord = (400,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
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
__PinGroup pinGroupNullPins {
  __Group = __Expression { __String = "pin3P"; }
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
