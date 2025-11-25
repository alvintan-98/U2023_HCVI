Unison:SyntaxRevision6.310000;

__PinType RfType {
    __Type = RFPin;
    __Direction = Bidirect;
}

__PinType SystemTriggerType {
    __Type = ResourcePin;
}

__AdapterBoard my_lb_4site {
    __Pin { __Name = RF_Tx1; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot0.RF_3; __SlotChannel[3] = @Slot0.RF_2; __SlotChannel[4] = @Slot0.RF_4; }
    }
    __Pin { __Name = RF_Tx2; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot0.RF_7; __SlotChannel[3] = @Slot0.RF_6; __SlotChannel[4] = @Slot0.RF_8; }
    }
    __Pin { __Name = RF_Rx1; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_31; __SlotChannel[2] = @Slot0.RF_29; __SlotChannel[3] = @Slot0.RF_32; __SlotChannel[4] = @Slot0.RF_30; }
    }
    __Pin { __Name = RF_Rx2; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_27; __SlotChannel[2] = @Slot0.RF_25; __SlotChannel[3] = @Slot0.RF_28; __SlotChannel[4] = @Slot0.RF_26; }
    }
    __Pin { __Name = sysTrigIn1; __XCoord = (480,0); __Shape = 16; __PinType = SystemTriggerType; 
        __Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_1; __SlotChannel[3] = @SYSTRIGIN_1; __SlotChannel[4] = @SYSTRIGIN_1; }
    }
    __Pin { __Name = sysTrigOut1; __XCoord = (480,0); __Shape = 16; __PinType = SystemTriggerType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; __SlotChannel[3] = @SYSTRIGOUT_1; __SlotChannel[4] = @SYSTRIGOUT_1; }
    }
    __SyncToConfig = __True;
    __MaxSite = 4;
}

__AdapterBoard my_lb_2site {
    __Pin { __Name = RF_Tx1; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot0.RF_3; }
    }
    __Pin { __Name = RF_Tx2; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot0.RF_7; }
    }
    __Pin { __Name = RF_Rx1; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_31; __SlotChannel[2] = @Slot0.RF_29; }
    }
    __Pin { __Name = RF_Rx2; __XCoord = (480,0); __Shape = 16; __PinType = RfType; 
        __Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_27; __SlotChannel[2] = @Slot0.RF_25; }
    }
    __Pin { __Name = sysTrigIn1; __XCoord = (480,0); __Shape = 16; __PinType = SystemTriggerType; 
        __Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_1; }
    }
    __Pin { __Name = sysTrigOut1; __XCoord = (480,0); __Shape = 16; __PinType = SystemTriggerType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; }
    }
    __SyncToConfig = __True;
    __MaxSite = 2;
}

__PinGroup rfTxPins {
    __Group = __Expression { __String = "RF_Tx1+RF_Tx2"; }
}
__PinGroup rfRxPins {
    __Group = __Expression { __String = "RF_Rx1+RF_Rx2"; }
}
__PinGroup rfPins {
    __Group = __Expression { __String = "rfTxPins+rfRfPins"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb_2site;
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
        __DestinationPins = __Expression { __String = "rfPins+sysTrigIn1"; __Type = PIN; }
    }
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "2"; __Type = INTEGER; }
    __UserMode = Production;
}
