Unison:U1.0:S4.3;

__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow main_OnStart {
    __NameFormat = "{Exec}_{GCounter}";
}
__SubFlow evDefaultReset {
    __Node evResetBin_37 {
        __XCoord = (-1,-1);
        __TestID = "9";
        __Exec = evResetBin;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = evResetBin_37;
}

__TestProg my_test {
    __ParamCheck = 0;
        __AdapterBoard = my_lb;
        __Flow = main;
        __BinMap = Simple_BM;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}

__BinMap Simple_BM {
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
    __Bin PASS = 1;
    __Bin FAIL = 5;
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = ThorLib.utso;
   __Path = "./";
}

__PinType RFPins {
    __Type = RFPin;
    __Direction = Bidirect;
}
__PinType CBitPins {
    __Type = CBitPin;
}
__PinType VIPins {
    __Type = VIPin;
}
__PinType DigitalPins {
    __Type = DigitalPin;
}
__PinType ResourcePins {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = Src_HP; __XCoord = (0,0); __Shape = 0; __PinType = RFPins; 
        __Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = Slot228.RF_1; __SlotChannel[2] = Slot228.RF_5; __SlotChannel[3] = Slot228.RF_11; __SlotChannel[4] = Slot228.RF_15; }
    }
    __Pin { __Name = Src_LP; __XCoord = (0,0); __Shape = 0; __PinType = RFPins; 
        __Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = Slot228.RF_17; __SlotChannel[2] = Slot228.RF_21; __SlotChannel[3] = Slot228.RF_27; __SlotChannel[4] = Slot228.RF_31; }
    }
    __Pin { __Name = Meas_A; __XCoord = (0,0); __Shape = 0; __PinType = RFPins; 
        __Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = Slot228.RF_3; __SlotChannel[2] = Slot228.RF_7; __SlotChannel[3] = Slot228.RF_9; __SlotChannel[4] = Slot228.RF_13; }
    }
    __Pin { __Name = Meas_B; __XCoord = (0,0); __Shape = 0; __PinType = RFPins; 
        __Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = Slot228.RF_19; __SlotChannel[2] = Slot228.RF_23; __SlotChannel[3] = Slot228.RF_25; __SlotChannel[4] = Slot228.RF_29; }
    }
    __Pin { __Name = ECBIT_1; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_1; __SlotChannel[3] = CBIT_1; __SlotChannel[4] = CBIT_1; }
    }
    __Pin { __Name = ECBIT_2; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_2; __SlotChannel[2] = CBIT_2; __SlotChannel[3] = CBIT_2; __SlotChannel[4] = CBIT_2; }
    }
    __Pin { __Name = ECBIT_3; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_3; __SlotChannel[3] = CBIT_3; __SlotChannel[4] = CBIT_3; }
    }
    __Pin { __Name = ECBIT_4; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_4; __SlotChannel[2] = CBIT_4; __SlotChannel[3] = CBIT_4; __SlotChannel[4] = CBIT_4; }
    }
    __Pin { __Name = ECBIT_5; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_5; __SlotChannel[2] = CBIT_5; __SlotChannel[3] = CBIT_5; __SlotChannel[4] = CBIT_5; }
    }
    __Pin { __Name = ECBIT_6; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_6; __SlotChannel[3] = CBIT_6; __SlotChannel[4] = CBIT_6; }
    }
    __Pin { __Name = ECBIT_7; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_7; __SlotChannel[2] = CBIT_7; __SlotChannel[3] = CBIT_7; __SlotChannel[4] = CBIT_7; }
    }
    __Pin { __Name = ECBIT_8; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_8; __SlotChannel[2] = CBIT_8; __SlotChannel[3] = CBIT_8; __SlotChannel[4] = CBIT_8; }
    }
    __Pin { __Name = ECBIT_9; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_9; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_9; __SlotChannel[4] = CBIT_9; }
    }
    __Pin { __Name = ECBIT_10; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_10; __SlotChannel[2] = CBIT_10; __SlotChannel[3] = CBIT_10; __SlotChannel[4] = CBIT_10; }
    }
    __Pin { __Name = ECBIT_11; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_11; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_11; __SlotChannel[4] = CBIT_11; }
    }
    __Pin { __Name = ECBIT_12; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_12; __SlotChannel[2] = CBIT_12; __SlotChannel[3] = CBIT_12; __SlotChannel[4] = CBIT_12; }
    }
    __Pin { __Name = ECBIT_13; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_13; __SlotChannel[2] = CBIT_13; __SlotChannel[3] = CBIT_13; __SlotChannel[4] = CBIT_13; }
    }
    __Pin { __Name = ECBIT_14; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_14; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_14; __SlotChannel[4] = CBIT_14; }
    }
    __Pin { __Name = ECBIT_15; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_15; __SlotChannel[2] = CBIT_15; __SlotChannel[3] = CBIT_15; __SlotChannel[4] = CBIT_15; }
    }
    __Pin { __Name = ECBIT_16; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_16; __SlotChannel[2] = CBIT_16; __SlotChannel[3] = CBIT_16; __SlotChannel[4] = CBIT_16; }
    }
    __Pin { __Name = ECBIT_17; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_17; __SlotChannel[2] = CBIT_17; __SlotChannel[3] = CBIT_17; __SlotChannel[4] = CBIT_17; }
    }
    __Pin { __Name = ECBIT_18; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_18; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_18; __SlotChannel[4] = CBIT_18; }
    }
    __Pin { __Name = ECBIT_19; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_19; __SlotChannel[3] = CBIT_19; __SlotChannel[4] = CBIT_19; }
    }
    __Pin { __Name = ECBIT_20; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_20; __SlotChannel[2] = CBIT_20; __SlotChannel[3] = CBIT_20; __SlotChannel[4] = CBIT_20; }
    }
    __Pin { __Name = ECBIT_21; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_21; __SlotChannel[2] = CBIT_21; __SlotChannel[3] = CBIT_21; __SlotChannel[4] = CBIT_21; }
    }
    __Pin { __Name = ECBIT_22; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_22; __SlotChannel[2] = CBIT_22; __SlotChannel[3] = CBIT_22; __SlotChannel[4] = CBIT_22; }
    }
    __Pin { __Name = ECBIT_23; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_23; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_23; __SlotChannel[4] = CBIT_23; }
    }
    __Pin { __Name = ECBIT_24; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_24; __SlotChannel[3] = CBIT_24; __SlotChannel[4] = CBIT_24; }
    }
    __Pin { __Name = ECBIT_25; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_25; __SlotChannel[2] = CBIT_25; __SlotChannel[3] = CBIT_25; __SlotChannel[4] = CBIT_25; }
    }
    __Pin { __Name = ThorEnable; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; __SlotChannel[2] = Slot2.CBIT_2; __SlotChannel[3] = Slot2.CBIT_3; __SlotChannel[4] = Slot2.CBIT_4; }
    }
    __Pin { __Name = EEPROM_CTRL_A; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Resource = shared; __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_5; __SlotChannel[2] = Slot2.CBIT_5; __SlotChannel[3] = Slot2.CBIT_5; __SlotChannel[4] = Slot2.CBIT_5; }
    }
    __Pin { __Name = EEPROM_CTRL_B; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_6; __SlotChannel[2] = Slot2.CBIT_6; __SlotChannel[3] = Slot2.CBIT_6; __SlotChannel[4] = Slot2.CBIT_6; }
    }
    __Pin { __Name = CBIT_1; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_1; __SlotChannel[2] = Slot17.CBIT_2; __SlotChannel[3] = Slot17.CBIT_3; __SlotChannel[4] = Slot17.CBIT_4; }
    }
    __Pin { __Name = CBIT_2; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_5; __SlotChannel[2] = Slot17.CBIT_6; __SlotChannel[3] = Slot17.CBIT_7; __SlotChannel[4] = Slot17.CBIT_8; }
    }
    __Pin { __Name = CBIT_3; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_9; __SlotChannel[2] = Slot17.CBIT_10; __SlotChannel[3] = Slot17.CBIT_11; __SlotChannel[4] = Slot17.CBIT_12; }
    }
    __Pin { __Name = CBIT_4; __XCoord = (0,0); __Shape = 0; __PinType = CBitPins; 
        __Connection[0] { __Instrument { "FXCBIT" }; __SlotChannel[1] = Slot17.CBIT_13; __SlotChannel[2] = Slot17.CBIT_14; __SlotChannel[3] = Slot17.CBIT_15; __SlotChannel[4] = Slot17.CBIT_16; }
    }
    __Pin { __Name = SYSTRIGOUT; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePins; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; __SlotChannel[3] = SYSTRIGOUT_1; __SlotChannel[4] = SYSTRIGOUT_1; }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}

__SyncTable RFSyncTable {
    __SyncRow RFSync {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "Meas_A+Meas_B+Src_HP+Src_LP"; __Type = PIN; }
    }
}

