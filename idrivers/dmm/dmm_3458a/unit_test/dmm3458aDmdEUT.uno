Unison-UDS:U1.0:S4.3;

__PinType digital_pt {
__Type = DigitalPin;
  __Direction = Input;
}

__PinType RESOURCE_PT {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
  	__Pin { __Name = DmmPin; __XCoord = (0,0); __Shape = 0; __PinType = RESOURCE_PT; 
	  	__Connection[0] { __Instrument { "DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
  	}
	__Pin { __Name = FPin; __XCoord = (0,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_80; __SlotChannel[2] = @Slot0.DP_36; }
	}
    __SyncToConfig = __True;
    __MaxSite = 1;
}
__TestProg my_test {
    __ParamCheck = 1;
    __Mode = UDSBoardUser;
    __AdapterBoard = __AdapterBoard { }
}

__SyncTable MySyncTable {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TriggerPins"; }
        __DestinationPins = __Expression { __String = "pin10"; }
    }

}
