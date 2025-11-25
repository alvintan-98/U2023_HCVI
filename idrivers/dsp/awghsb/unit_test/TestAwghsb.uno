Unison:U1.0:S4.3;

__PinType DSP_PT {
    __Type = DSPPin;
}

__PinType RESOURCE_PT {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = awghsb2Pin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = awghsb0Pin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot1.AWG_1_AP; __SlotChannel[2] = @Slot1.AWG_2_AP; }
	}
	__Pin { __Name = awghsb3Pin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot2.AWG_1_AP; __SlotChannel[2] = @Slot2.AWG_2_AP; }
	}
	__Pin { __Name = swghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = swghsbAP; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = swghsbAN; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AN; __SlotChannel[2] = @Slot0.AWG_2_AN; }
	}
	__Pin { __Name = swghsbBP; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_BP; __SlotChannel[2] = @Slot0.AWG_2_BP; }
	}
	__Pin { __Name = swghsbBN; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_BN; __SlotChannel[2] = @Slot0.AWG_2_BN; }
	}
	__Pin { __Name = dighsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot0.DIG_1_AP; __SlotChannel[2] = @Slot0.DIG_2_AP; }
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = RESOURCE_PT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = trigIn; __XCoord = (0,0); __Shape = 0; __PinType = RESOURCE_PT; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_2; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

__SyncTable MySyncTable {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigOut"; }
        __DestinationPins = __Expression { __String = "swghsbPin"; }
    }
    __SyncRow syncref2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "swghsbPin"; }
        __DestinationPins = __Expression { __String = "trigIn"; }
    }
    __SyncRow syncref3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "awghsb0Pin"; }
        __DestinationPins = __Expression { __String = "trigIn"; }
    }

}
