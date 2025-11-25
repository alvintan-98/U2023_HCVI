Unison:SyntaxRevision1809.1;

__PinType DspPinType {
    __Type = DSPPin;
    __Direction = Input;
}

__PinType ResourcePinType {
    __Type = ResourcePin;
}

__PinType NullPinType {
    __Type = NullPin;
}

__PinType RfPinType {
	__Type = RFPin;
__Direction = Bidirect;

}

__AdapterBoard  nw_pax_eng6 {
      __Pin { __Name = TrigOut1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1;}
	}
	__Pin { __Name = TrigIn1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_1;}
	}
	
	__Pin { __Name = p1; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1;  __SlotChannel[2] = @Slot1.RF_2; }
    }
    __Pin { __Name = p2; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_3;  __SlotChannel[2] = @Slot1.RF_4; }
    }
    
    __MaxSite = 2;
    __SyncToConfig = __True;
    
    __SerMap {
        __Name = map;
        __Type = SerMapSitesOnly;
        __MapRow {
            __Site[1] = 1;
        }
    }
}


