Unison:U1.0:S4.3;

__PinType DIGHBPinType {
    __Type = DSPPin;
}

__PinType RESOURCEPinType {
    __Type = ResourcePin;
}

__AdapterBoard DIGHBLoadBoard {
	__Pin { __Name = DIGHB_1_2; __XCoord = (480,0); __Shape = 16; __PinType = DIGHBPinType; 
		__Connection[0] { __Instrument { "DIGHB" }; __SlotChannel[1] = @Slot0.DIG_1; __SlotChannel[2] = @Slot0.DIG_2; }
	}
	__Pin { __Name = SYSTRIGOUT_1_2; __XCoord = (480,0); __Shape = 16; __PinType = RESOURCEPinType; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__TestProg DIGHBTest {
    __ParamCheck = 1;
    __AdapterBoard = DIGHBLoadBoard;
}

__SyncTable DIGHBSyncTable {
    __SyncRow DIGHBSyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT_1_2"; }
        __DestinationPins = __Expression { __String = "DIGHB_1_2"; }
    }
}
