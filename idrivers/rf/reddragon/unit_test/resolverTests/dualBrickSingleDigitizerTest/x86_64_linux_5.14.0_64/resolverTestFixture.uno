Unison:SyntaxRevision1809.1;

__PinType ResourcePinType {
    __Type = ResourcePin;
}

__PinType DspPinType {
    __Type = DSPPin;
    __Direction = Input;
}

__PinType RfPinType {
    __Type = RFPin;
    __Direction = Bidirect;
}

__AdapterBoard my_lb {

    __Pin { __Name = p1; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_1; }
    }
    __Pin { __Name = p2; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_2; }
    }
    __Pin { __Name = p3; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_3; }
    }
    __Pin { __Name = p4; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_4; }
    }
    __Pin { __Name = p5; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_5; }
    }
    __Pin { __Name = p6; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_6; }
    }
    __Pin { __Name = p7; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_7; }
    }
    __Pin { __Name = p8; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_8; }
    }
    __Pin { __Name = p9; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_9; }
    }
    __Pin { __Name = p10; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_10; }
    }
    __Pin { __Name = p11; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_11; }
    }
    __Pin { __Name = p12; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot1.RF_12; }
    }
    
    __SyncToConfig = __True;
        __SerMap {
            __Name = SerPinMap;
            __Type = SerMapPins;
            __PinGroupMap[0]  {
                __PinGroup = __Expression { __String = "p1+p4"; __Type = PIN; }
                __Pin[0] { 
                    __Name = p1;
                    __MapRow {
                        __Site[1] = 1;
                    }
                }
                __Pin[1] { 
                    __Name = p4;
                    __MapRow {
                        __Site[1] = 1;
                    }
                }
            }
            __PinGroupMap[1]  {
                __PinGroup = __Expression { __String = "p2+p5"; __Type = PIN; }
                __Pin[0] { 
                    __Name = p2;
                    __MapRow {
                        __Site[1] = 1;
                    }
                }
                __Pin[1] { 
                    __Name = p5;
                    __MapRow {
                        __Site[1] = 1;
                    }
                }
            }
        }
}