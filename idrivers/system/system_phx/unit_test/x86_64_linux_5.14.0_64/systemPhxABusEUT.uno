Unison:U1.0:S4.3;

__PinType DSP_PT {
__Type = DSPPin;
}

__PinType RESOURCE_PT {
__Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = dighsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot2.DIG_1_AP; __SlotChannel[2] = Slot2.DIG_2_AP; }
	}
	__Pin { __Name = awghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSP_PT; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot1.AWG_1_AP; __SlotChannel[2] = Slot1.AWG_2_AP; }
	}
	__MaxSite = 2;
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

__SyncTable MySyncTable {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TriggerPins"; }
        __DestinationPins = __Expression { __String = "awghsbPin"; }
    }
}
