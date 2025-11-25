Unison:SyntaxRevision2023.1;
__AdapterBoard Site4 {
    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; }
    }
    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; }
    }
    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; }
    }
    __Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; }
    }
    __MaxSite = 4;
        __SerMap {
            __Name = SerMap_0;
            __Type = SerMapPinsAndSites;
            __UserExpression[0] {
                __Name = MyExpression_00;
                __Expression = __Expression { __String = "TRUE"; __Mode = Output; }
            }
            __UserExpression[1] {
                __Name = MyExpression_01;
                __Expression = __Expression { __String = "FALSE"; __Mode = Output; }
            }
            __PinGroupMap[0]  {
                __PinGroup = __Expression { __String = "even"; }
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 3;
                        __Site[3] = 5;
                        __Site[4] = 7;
                    }
                }
                __Pin[1] { 
                    __Name = P02;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 4;
                        __Site[3] = 6;
                        __Site[4] = 8;
                    }
                }
            }
            __PinGroupMap[1]  {
                __PinGroup = __Expression { __String = "odd"; }
                __Pin[0] { 
                    __Name = P01;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 3;
                        __Site[3] = 5;
                        __Site[4] = 7;
                    }
                }
                __Pin[1] { 
                    __Name = P03;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 4;
                        __Site[3] = 6;
                        __Site[4] = 8;
                    }
                }
            }
            __PinGroupMap[2]  {
                __PinGroup = __Expression { __String = "P00"; }
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1, 1, 1, 1;
                        __Site[2] = 2, 2, 2, 2;
                        __Site[3] = 3, 3, 3, 3;
                        __Site[4] = 4, 4, 4, 4;
                    }
                }
            }
        }
        __SerMap {
            __Name = SerMap_1;
            __Type = SerMapSitesOnly;
            __UserExpression[0] {
                __Name = MyExpression_10;
                __Expression = __Expression { __String = "TRUE"; __Mode = Output; }
            }
            __UserExpression[1] {
                __Name = MyExpression_11;
                __Expression = __Expression { __String = "FALSE"; __Mode = Output; }
            }
            __MapRow {
                __Site[1] = 1, 3, 5, 7;
                __Site[2] = 2, 4, 6, 8;
                __Site[3] = 1, 3, 5, 7;
                __Site[4] = 2, 4, 6, 8;
            }
        }
        __SerMap {
            __Name = SerMap_2;
            __Type = SerMapRef;
            __Reference = __Expression { __String = "'SerMap_0'"; __Type = STRING; }
        }
}
