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
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot1.RF_2;}
    }
    __Pin { __Name = p2; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_3; __SlotChannel[2] = @Slot1.RF_4;}
    }
    __Pin { __Name = p3; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot1.RF_6;}
    }
    __Pin { __Name = p4; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_7; __SlotChannel[2] = @Slot1.RF_8;}
    }
    __Pin { __Name = p5; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_9; __SlotChannel[2] = @Slot1.RF_10;}
    }
    __Pin { __Name = p6; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_11; __SlotChannel[2] = @Slot1.RF_12;}
    }
    __Pin { __Name = p7; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_13; __SlotChannel[2] = @Slot1.RF_14;}
    }
    __Pin { __Name = p8; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON,RF32" }; __SlotChannel[1] = @Slot0.RF_15; __SlotChannel[2] = @Slot1.RF_16;}
    }
    
    __MaxSite = 2;
    __SyncToConfig = __True;
        __SerMap {
            __Name = SerSiteMap;
            __Type = SerMapSitesOnly;
            __MapRow {
                __Site[1] = 1;
                __Site[2] = 1;
           }
        }
        __SerMap {
            __Name = SerPinMap;
            __Type = SerMapPinsAndSites;
            __PinGroupMap[0]  {
                __PinGroup = __Expression { __String = "p1+p2+p3+p4"; __Type = PIN; }
                __Pin[0] { 
                    __Name = p1;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                    }
                }
                __Pin[1] { 
                    __Name = p2;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                    }
                }
                __Pin[2] { 
                    __Name = p3;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                    }
                }
                __Pin[3] { 
                    __Name = p4;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                    }
                }
            }
            __PinGroupMap[1]  {
                __PinGroup = __Expression { __String = "p5+p6+p7+p8"; __Type = PIN; }
                __Pin[0] { 
                    __Name = p5;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                    }
                }
                __Pin[1] { 
                    __Name = p6;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                    }
                }
                __Pin[2] { 
                    __Name = p7;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                    }
                }
                __Pin[3] { 
                    __Name = p8;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                    }
                }
            }
        }
}