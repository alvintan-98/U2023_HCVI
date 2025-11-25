Unison:U1.0b:S5.1;

__PinType serdes_in_pt {
__Type = SerDesPin;
    __Direction = Input;
}
__PinType serdes_out_pt {
__Type = SerDesPin;
    __Direction = Output;
}
__PinType null_pt {
    __Type = NullPin;
}
__AdapterBoard MyHsioAdapterBoard {
	__Pin { __Name = TxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot1.TX_1_P; __SlotChannel[3] = @Slot2.TX_1_P; __SlotChannel[4] = @Slot3.TX_1_P; }
	}
	__Pin { __Name = TxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot1.TX_1_N; __SlotChannel[3] = @Slot2.TX_1_N; __SlotChannel[4] = @Slot3.TX_1_N; }
	}
	__Pin { __Name = TxPin2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot1.TX_2_P; __SlotChannel[3] = @Slot2.TX_2_P; __SlotChannel[4] = @Slot3.TX_2_P; }
	}
	__Pin { __Name = TxPin2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot1.TX_2_N; __SlotChannel[3] = @Slot2.TX_2_N; __SlotChannel[4] = @Slot3.TX_2_N; }
	}
	__Pin { __Name = TxPin3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot1.TX_3_P; __SlotChannel[3] = @Slot2.TX_3_P; __SlotChannel[4] = @Slot3.TX_3_P; }
	}
	__Pin { __Name = TxPin3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot1.TX_3_N; __SlotChannel[3] = @Slot2.TX_3_N; __SlotChannel[4] = @Slot3.TX_3_N; }
	}
	__Pin { __Name = TxPin4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot1.TX_4_P; __SlotChannel[3] = @Slot2.TX_4_P; __SlotChannel[4] = @Slot3.TX_4_P; }
	}
	__Pin { __Name = TxPin4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot1.TX_4_N; __SlotChannel[3] = @Slot2.TX_4_N; __SlotChannel[4] = @Slot3.TX_4_N; }
	}
	__Pin { __Name = RxPin5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_P; __SlotChannel[2] = @Slot1.RX_5_P; __SlotChannel[3] = @Slot2.RX_5_P; __SlotChannel[4] = @Slot3.RX_5_P; }
	}
	__Pin { __Name = RxPin5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_N; __SlotChannel[2] = @Slot1.RX_5_N; __SlotChannel[3] = @Slot2.RX_5_N; __SlotChannel[4] = @Slot3.RX_5_N; }
	}
	__Pin { __Name = RxPin6P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_6_P; __SlotChannel[2] = @Slot1.RX_6_P; __SlotChannel[3] = @Slot2.RX_6_P; __SlotChannel[4] = @Slot3.RX_6_P; }
	}
	__Pin { __Name = RxPin6N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_6_N; __SlotChannel[2] = @Slot1.RX_6_N; __SlotChannel[3] = @Slot2.RX_6_N; __SlotChannel[4] = @Slot3.RX_6_N; }
	}
	__Pin { __Name = RxPin7P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_P; __SlotChannel[2] = @Slot1.RX_7_P; __SlotChannel[3] = @Slot2.RX_7_P; __SlotChannel[4] = @Slot3.RX_7_P; }
	}
	__Pin { __Name = RxPin7N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_N; __SlotChannel[2] = @Slot1.RX_7_N; __SlotChannel[3] = @Slot2.RX_7_N; __SlotChannel[4] = @Slot3.RX_7_N; }
	}
	__Pin { __Name = RxPin8P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_P; __SlotChannel[2] = @Slot1.RX_8_P; __SlotChannel[3] = @Slot2.RX_8_P; __SlotChannel[4] = @Slot3.RX_8_P; }
	}
	__Pin { __Name = RxPin8N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_N; __SlotChannel[2] = @Slot1.RX_8_N; __SlotChannel[3] = @Slot2.RX_8_N; __SlotChannel[4] = @Slot3.RX_8_N; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup TxPin1 {
	__Group = __Expression { __String = "TxPin1P+TxPin1N"; }
}
__PinGroup TxPin2 {
	__Group = __Expression { __String = "TxPin2P+TxPin2N"; }
}
__PinGroup TxPin3 {
	__Group = __Expression { __String = "TxPin3P+TxPin3N"; }
}
__PinGroup TxPin4 {
	__Group = __Expression { __String = "TxPin4P+TxPin4N"; }
}
__PinGroup RxPin5 {
	__Group = __Expression { __String = "RxPin5P+RxPin5N"; }
}
__PinGroup RxPin6 {
	__Group = __Expression { __String = "RxPin6P+RxPin6N"; }
}
__PinGroup RxPin7 {
	__Group = __Expression { __String = "RxPin7P+RxPin7N"; }
}
__PinGroup RxPin8 {
	__Group = __Expression { __String = "RxPin8P+RxPin8N"; }
}
__PinGroup AllTxPins {
	__Group = __Expression { __String = "TxPin1+TxPin2+TxPin3+TxPin4"; }
}
__PinGroup AllRxPins {
	__Group = __Expression { __String = "RxPin5+RxPin6+RxPin7+RxPin8"; }
}
__PinGroup AllSerdesPins {
	__Group = __Expression { __String = "AllTxPins+AllRxPins"; }
}
__SubFlow Diag_OnStart {
    __Node Test_Level_41 {
        __XCoord = (139,67);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = Test_Level;
    }
    __NameFormat = "{Exec}_{GCounter}";
}
__Flow MainFlow {
    OnStart = Diag_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__TestProg HsioLevelEUT {
    __ParamCheck = 1;
        __AdapterBoard = MyHsioAdapterBoard;
        __Flow = MainFlow;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}


__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = TestHsioLevelLIB.utso;
   __Path = "./";
}


__Levels hsio_levels1 {
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = lv_norm1;
        __Group = __Expression { __String = "AllSerdesPins"; }
        Vil = __Expression { __String = "0.2V"; }
        Vih = __Expression { __String = "1.2V"; }
        Vob = __Expression { __String = "0.8V"; }
        Vod = __Expression { __String = "0.4V"; }
        Vcom = __Expression { __String = "0.5V"; }
        Vref = __Expression { __String = "0.3V"; }
        Emphasis = __Expression { __String = "45%"; }
        Equalization = __Expression { __String = "90%"; }
    }
}
__Levels hsio_levels2 {
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = lv_norm2;
        __Group = __Expression { __String = "TxPin1"; }
        Vil = __Expression { __String = "0.1V"; }
        Vob = __Expression { __String = "0.7V"; }
        Emphasis = __Expression { __String = "80%"; }
    }
}
__Levels hsio_levels3 {
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = lv_norm3;
        __Group = __Expression { __String = "AllSerdesPins"; }
        Vih = __Expression { __String = "1.4V"; }
        Equalization = __Expression { __String = "50%"; }
    }
}
