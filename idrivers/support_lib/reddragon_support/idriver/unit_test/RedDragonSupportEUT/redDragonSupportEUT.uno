Unison:SyntaxRevision6.310000;

__PinType rf_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__PinType res_pt {
    __Type = ResourcePin;
}
__PinType null_pt {
    __Type = NullPin;
}
__AdapterBoard my_lb {
    __Pin { __Name = reddragon1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; }
    }
    __Pin { __Name = reddragon2; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = reddragon3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_3; }
    }
    __Pin { __Name = reddragon5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; }
    }
    __Pin { __Name = reddragon7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_7; }
    }
    __SyncToConfig = __True;
}
__PinGroup rfPins1 {
    __Group = __Expression { __String = "reddragon1"; }
}
__PinGroup rfPins2 {
    __Group = __Expression { __String = "reddragon3"; }
}
__PinGroup rfPins3 {
    __Group = __Expression { __String = "reddragon5"; }
}
__PinGroup rfPins4 {
    __Group = __Expression { __String = "reddragon7"; }
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
    __BinMap = __BinMap  { }
    __Mode = 0x00000000, 0x00000000, 0x80000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x00001bff;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
}
__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "2"; __Type = INTEGER; }
    __UserMode = Production;
}
