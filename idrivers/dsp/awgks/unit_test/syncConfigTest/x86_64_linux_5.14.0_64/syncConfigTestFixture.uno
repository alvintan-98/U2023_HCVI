Unison:SyntaxRevision1809.1;

__PinType DspPinType {
    __Type = DSPPin;
    __Direction = Input;
}

__PinType ResourcePinType {
    __Type = ResourcePin;
}

__PinType RfPinType {
    __Type = RFPin;
    __Direction = Bidirect;
}

__AdapterBoard  pxi_M9336A {
    __Pin { __Name = awg1; __XCoord = (480,0); __Shape = 16; __PinType = DspPinType; 
            __Connection[0] { __Instrument { "AWGKS" }; __SlotChannel[1] = @Slot0.AWG_1_P;}
    }
    __Pin { __Name = awg2; __XCoord = (480,0); __Shape = 16; __PinType = DspPinType; 
            __Connection[0] { __Instrument { "AWGKS" }; __SlotChannel[1] = @Slot0.AWG_2_P;}
    }
    __Pin { __Name = awg3; __XCoord = (480,0); __Shape = 16; __PinType = DspPinType; 
            __Connection[0] { __Instrument { "AWGKS" }; __SlotChannel[1] = @Slot1.AWG_1_P;}
    }
    __Pin { __Name = TrigOut1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
            __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1;}
    }
    __Pin { __Name = TrigIn1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
            __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_1;}
    }

    __MaxSite = 2;
    __SyncToConfig = __True;
}
