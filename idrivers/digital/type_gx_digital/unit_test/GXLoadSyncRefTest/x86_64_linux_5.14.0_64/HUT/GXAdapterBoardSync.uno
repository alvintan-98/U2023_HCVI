Unison:U1.0c:S5.3;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}
__PinType PinTypeResource {
    __Type = ResourcePin;
}

__AdapterBoard AdapterBoardSync {

    __Pin { __Name = PinSysTrigIn1; __XCoord = (  0,0); __Shape = 0; __PinType = PinTypeResource; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
    }
    __Pin { __Name = PinSysTrigIn2; __XCoord = (100,0); __Shape = 0; __PinType = PinTypeResource; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_2; }
    }
    __Pin { __Name = PinSysTrigIn3; __XCoord = (  0,0); __Shape = 0; __PinType = PinTypeResource; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; }
    }
    __Pin { __Name = PinSysTrigIn4; __XCoord = (100,0); __Shape = 0; __PinType = PinTypeResource; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_4; }
    }
    
    
    __Pin { __Name = P000; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_64; __SlotChannel[3] = @Slot0.DP_128; }
    }
    __Pin { __Name = P001; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_02; __SlotChannel[2] = @Slot0.DP_65; __SlotChannel[3] = @Slot0.DP_129; }
    }
    __MaxSite = 3;
    __SyncToConfig = __True;
    
}
