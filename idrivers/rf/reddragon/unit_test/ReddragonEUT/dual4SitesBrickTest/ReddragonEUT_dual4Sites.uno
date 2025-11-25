Unison:SyntaxRevision6.310000;

__PinType rf_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__PinType res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = reddragon1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot1.RF_2; __SlotChannel[3] = @Slot0.RF_3; __SlotChannel[4] = @Slot1.RF_4; }
    }
    __Pin { __Name = reddragon2; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot1.RF_6; __SlotChannel[3] = @Slot0.RF_7; __SlotChannel[4] = @Slot1.RF_8; }
    }
    __Pin { __Name = reddragon3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_9; __SlotChannel[2] = @Slot1.RF_10; __SlotChannel[3] = @Slot0.RF_11; __SlotChannel[4] = @Slot1.RF_12; }
    }
    __Pin { __Name = reddragon4; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_13; __SlotChannel[2] = @Slot1.RF_14; __SlotChannel[3] = @Slot0.RF_15; __SlotChannel[4] = @Slot1.RF_16; }
    }
    __Pin { __Name = reddragon5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_17; __SlotChannel[2] = @Slot1.RF_18; __SlotChannel[3] = @Slot0.RF_19; __SlotChannel[4] = @Slot1.RF_20; }
    }
    __Pin { __Name = reddragon6; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_21; __SlotChannel[2] = @Slot1.RF_22; __SlotChannel[3] = @Slot0.RF_23; __SlotChannel[4] = @Slot1.RF_24; }
    }
    __Pin { __Name = reddragon7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_25; __SlotChannel[2] = @Slot1.RF_26; __SlotChannel[3] = @Slot0.RF_27; __SlotChannel[4] = @Slot1.RF_28; }
    }
    __Pin { __Name = reddragon8; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_29; __SlotChannel[2] = @Slot1.RF_30; __SlotChannel[3] = @Slot0.RF_31; __SlotChannel[4] = @Slot1.RF_32; }
    }
    __Pin { __Name = sysTrigIn1; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_4; __SlotChannel[3] = @SYSTRIGIN_1; __SlotChannel[4] = @SYSTRIGIN_4; }
    }
    __Pin { __Name = sysTrigIn2; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGIN_2; __SlotChannel[2] = @SYSTRIGIN_5; __SlotChannel[3] = @SYSTRIGIN_2; __SlotChannel[4] = @SYSTRIGIN_5; } 
    }
    __Pin { __Name = sysTrigIn3; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGIN_3; __SlotChannel[2] = @SYSTRIGIN_6; __SlotChannel[3] = @SYSTRIGIN_3; __SlotChannel[4] = @SYSTRIGIN_6; }
    }
    __Pin { __Name = sysTrigOut1; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_4; __SlotChannel[3] = @SYSTRIGOUT_1; __SlotChannel[4] = @SYSTRIGOUT_4; }
    }
    __Pin { __Name = sysTrigOut2; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGOUT_2; __SlotChannel[2] = @SYSTRIGOUT_5; __SlotChannel[3] = @SYSTRIGOUT_2; __SlotChannel[4] = @SYSTRIGOUT_5; }
    }
    __Pin { __Name = sysTrigOut3; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = Shared; __SlotChannel[1] = @SYSTRIGOUT_3; __SlotChannel[2] = @SYSTRIGOUT_6; __SlotChannel[3] = @SYSTRIGOUT_3; __SlotChannel[4] = @SYSTRIGOUT_6; }
    }

    __SyncToConfig = __True;
    __MaxSite = 4;
/*
    __SerMap {
        __Name = map;
        __Type = SerMapSitesOnly;
        __MapRow {
            __Site[1] = 1;
        }
    }
*/
}

__PinGroup rfPins1 {
    __Group = __Expression { __String = "reddragon1"; }
}
__PinGroup rfPins2 {
    __Group = __Expression { __String = "reddragon2"; }
}
__PinGroup rfPins3 {
    __Group = __Expression { __String = "reddragon3"; }
}
__PinGroup rfPins4 {
    __Group = __Expression { __String = "reddragon4"; }
}
__PinGroup rfPins12 {
    __Group = __Expression { __String = "rfPins1+rfPins2"; }
}
__PinGroup rfPins13 {
    __Group = __Expression { __String = "rfPins1+rfPins3"; }
}
__PinGroup rfPins24 {
    __Group = __Expression { __String = "rfPins2+rfPins4"; }
}
__PinGroup rfPins34 {
    __Group = __Expression { __String = "rfPins3+rfPins4"; }
}
__PinGroup rfPins1234 {
    __Group = __Expression { __String = "rfPins12+rfPins34"; }
}
__PinGroup rfPins5678 {
    __Group = __Expression { __String = "reddragon5+reddragon6+reddragon7+reddragon8"; }
}
__PinGroup rfPins12345678 {
    __Group = __Expression { __String = "rfPins1234+reddragon5+reddragon6+reddragon7+reddragon8"; }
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

__SyncTable SyncTable1 {
    __SyncRow Sync_SYS_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+sysTrigIn1"; __Type = PIN; }
    }
}
__SyncTable SyncTable2 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn1"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3"; __Type = PIN; }
    }
}
/*
__SyncTable SyncTable3 {
    __SyncRow Sync_RF_to_DIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12"; __Type = PIN; }
    }
}*/
__SyncTable SyncTable4 {
    __SyncRow Sync_RF_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3"; __Type = PIN; }
    }
}
__SyncTable SyncTable4_1 {
    __SyncRow Sync_RF_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins2"; __Type = PIN; }
    }
}
__SyncTable SyncTable5 {
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+sysTrigIn1"; __Type = PIN; }
    }
}
/*
__SyncTable SyncTable6 {
    __SyncRow Sync_AWG_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3"; __Type = PIN; }
    }
}
__SyncTable SyncTable7 {
    __SyncRow Sync_RF_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTable8 {
    __SyncRow Sync_AWG_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTable8RevDest {
    __SyncRow Sync_AWG_to_DIGRF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+rfPins3"; __Type = PIN; }
    }
}
__SyncTable SyncTable9 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+digHsb12+sysTrigIn1"; __Type = PIN; }
    }
}
__SyncTable SyncTable10 {
    __SyncRow Sync_SYS_to_DIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+sysTrigIn1"; __Type = PIN; }
    }
}*/
__SyncTable SyncTable11 {
    __SyncRow Sync_SYS_to_RFsRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins13"; __Type = PIN; }
    }
}
__SyncTable SyncTable11_1 {
    __SyncRow Sync_SYS_to_RFsRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins12"; __Type = PIN; }
    }
}
__SyncTable SyncTable12 {
    __SyncRow Sync_SYS_to_RFsRFs {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins12"; __Type = PIN; }
    }
}
__SyncTable SyncTable13 {
    __SyncRow Sync_SYS_to_RFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins34"; __Type = PIN; }
    }
}
__SyncTable SyncTable14 {
    __SyncRow Sync_SYS_to_RFsRFsRFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins1234"; __Type = PIN; }
    }
}
__SyncTable SyncTable142 {
    __SyncRow Sync_SYS_to_RFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins2"; __Type = PIN; }
    }
}
/*
__SyncTable SyncTable15 {
    __SyncRow Sync_SYS_to_RFsAwgRFmDig {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinsrc12+awgHsb12+rfPins1+digHsb12"; __Type = PIN; }
    }
}*/
__SyncTable SyncTableMultiSetup1 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn1"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3"; __Type = PIN; }
    }
}
/*__SyncTable SyncTableMultiSetup2 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+digHsb12+sysTrigIn1"; __Type = PIN; }
    }
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc34"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr78+sysTrigIn2"; __Type = PIN; }
    }
    __SyncRow Sync_AWG_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn3"; __Type = PIN; }
    }
}
__SyncTable SyncTablePosNoPrepare1 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3+digHsb12+sysTrigIn1"; __Type = PIN; }
    }
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins4+sysTrigIn2"; __Type = PIN; }
    }
    __SyncRow Sync_AWG_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn3"; __Type = PIN; }
    }
}
__SyncTable SyncTablePosNoPrepare2 {
    __SyncRow Sync_SYS_to_DIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+sysTrigIn1"; __Type = PIN; }
    }
}*/
__SyncTable SyncTableNegNoPrepare {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "rfPins1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn1"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "rfPins3"; __Type = PIN; }
    }
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "2"; __Type = INTEGER; }
    __UserMode = Production;
}
