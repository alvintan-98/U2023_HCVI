Unison:SyntaxRevision1809.1;

__PinType NullPinType {
    __Type = NullPin;
}

__PinType RfPinType {
	__Type = RFPin;
__Direction = Bidirect;

}

__AdapterBoard my_lb {
    __Pin { __Name = p1; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot1.RF_2;}
    }
    __Pin { __Name = p2; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_3; __SlotChannel[2] = @Slot1.RF_4;}
    }
    __Pin { __Name = p3; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot1.RF_6;}
    }
    __Pin { __Name = p4; __XCoord = (480,0); __Shape = 16; __PinType = RfPinType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_7; __SlotChannel[2] = @Slot1.RF_8;}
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
    }
}
