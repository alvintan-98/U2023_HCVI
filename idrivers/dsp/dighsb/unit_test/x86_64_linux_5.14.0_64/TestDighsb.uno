Unison:U1.0:S4.2;

__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__PinType ResPinType {
    __Type = ResourcePin;
}
__AdapterBoard EUT_Adapterboard {
	__Pin { __Name = HF; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot0.DIG_1_BP; __SlotChannel[2] = @Slot2.DIG_2_AP; }
    }
	__Pin { __Name = LF; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot0.DIG_2_AN; __SlotChannel[2] = @Slot2.DIG_1_BP; }
    }
	__Pin { __Name = DIGHSB_BL1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot1.DIG_1_AP; __SlotChannel[2] = @Slot1.DIG_2_AP; }
    }
	__Pin { __Name = AwghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
    }
	__Pin { __Name = TrigOut1; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
    __MaxSite = 2;
    __SyncToConfig = __True;
}
__SyncTable SyncSetupA {
    __SyncRow MyStartTriggerSyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOut1"; }
        __DestinationPins = __Expression { __String = "HF+LF"; }
    }
    __SyncRow MyStepTriggerSyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOut1"; }
        __DestinationPins = __Expression { __String = "HF+LF"; }
    }
    __SyncRow MyClockSourceSyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOut1"; }
        __DestinationPins = __Expression { __String = "HF+LF"; }
    }
    __SyncRow MyClockRefSyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOut1"; }
        __DestinationPins = __Expression { __String = "HF+LF"; }
    }
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = EUT_Adapterboard;
}
