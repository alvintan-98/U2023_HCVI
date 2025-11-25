Unison:U1.0:S4.2;
__PinType OviPin {
__Type = ResourcePin;
}
__AdapterBoard MyAdaptor {
	__Pin { __Name = Ovi1; __XCoord = (0,0); __Shape = 0; __PinType = OviPin; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_2; }
	}
	__Pin { __Name = Ovi2; __XCoord = (0,0); __Shape = 0; __PinType = OviPin; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; }
	}
	__Pin { __Name = dig1; __XCoord = (0,0); __Shape = 0; __PinType = digital; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup Ovi {
	__Group = __Expression { __String = "Ovi1+Ovi2"; }
}
__PinGroup MyPins {
	__Group = __Expression { __String = "dig1+Ovi2"; }
}
__PinType digital {
__Type = DigitalPin;
    __Mux = __False;
}
__Levels MyLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dig1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    }
}
__SyncTable MySyncTable1 {
    __SyncRow MySyncRef1_1 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; }
        __DestinationPins = __Expression { __String = "Ovi"; }
    }
    __SyncRow MySyncRef1_2 {
        __SyncType = __Expression { __String = "SyncType:NoConnect"; }
    }
}
__SyncTable MySyncTable2 {
    __SyncRow MySyncRef2_1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "Ovi"; }
        __DestinationPins = __Expression { __String = "MyPins"; }
        __GlobalFlag = __True;
        __GroupID = "A";
    }
    __SyncRow MySyncRef2_2 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; }
        __SourcePin = __Expression { __String = "MyPins"; }
        __GlobalFlag = __False;
        __GroupID = "B";
    }
    __SyncRow MySyncRef2_3 {
        __SyncType = __Expression { __String = "SyncType:NoConnect"; }
        __SourcePin = __Expression { __String = "MyPins"; }
        __DestinationPins = __Expression { __String = "dig1"; }
        __GlobalFlag = __True;
        __GroupID = "C";
    }
}
