Unison:SyntaxRevision1909.3;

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
__PinType Restype {
    __Type = ResourcePin;
}
__AdapterBoard FVLB2_XSlot21_2Site_TX_SD0_RX_SD1 {
    __Pin { __Name = SerdesTxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_2_P; }
    }
    __Pin { __Name = SerdesTxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_2_N; }
    }
    __Pin { __Name = SerdesTxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_P; __SlotChannel[2] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = SerdesTxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_N; __SlotChannel[2] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = SerdesRxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_P; __SlotChannel[2] = @Slot0.RX_6_P; }
    }
    __Pin { __Name = SerdesRxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_N; __SlotChannel[2] = @Slot0.RX_6_N; }
    }
    __Pin { __Name = SerdesRxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_P; __SlotChannel[2] = @Slot0.RX_4_P; }
    }
    __Pin { __Name = SerdesRxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_N; __SlotChannel[2] = @Slot0.RX_4_N; }
    }
    __Pin { __Name = CPU_trig1; __XCoord = (120,120); __Shape = 0; __PinType = Restype; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_XSlot21_2Site_TX_SD1_RX_SD0 {
    __Pin { __Name = SerdesTxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_P; __SlotChannel[2] = @Slot0.TX_6_P; }
    }
    __Pin { __Name = SerdesTxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_N; __SlotChannel[2] = @Slot0.TX_6_N; }
    }
    __Pin { __Name = SerdesTxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_P; __SlotChannel[2] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = SerdesTxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_N; __SlotChannel[2] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = SerdesRxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_P; __SlotChannel[2] = @Slot0.RX_2_P; }
    }
    __Pin { __Name = SerdesRxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_N; __SlotChannel[2] = @Slot0.RX_2_N; }
    }
    __Pin { __Name = SerdesRxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_P; __SlotChannel[2] = @Slot0.RX_4_P; }
    }
    __Pin { __Name = SerdesRxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_N; __SlotChannel[2] = @Slot0.RX_4_N; }
    }
    __Pin { __Name = CPU_trig1; __XCoord = (120,120); __Shape = 0; __PinType = Restype; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}
__PinGroup SerdesTxLane1 {
    __Group = __Expression { __String = "SerdesTxLane1P+SerdesTxLane1N"; }
}
__PinGroup SerdesTxLane2 {
    __Group = __Expression { __String = "SerdesTxLane2P+SerdesTxLane2N"; }
}
__PinGroup SerdesRxLane1 {
    __Group = __Expression { __String = "SerdesRxLane1P+SerdesRxLane1N"; }
}
__PinGroup SerdesRxLane2 {
    __Group = __Expression { __String = "SerdesRxLane2P+SerdesRxLane2N"; }
}
__PinGroup AllSerdesTxLanes {
    __Group = __Expression { __String = "SerdesTxLane1+SerdesTxLane2"; }
}
__PinGroup AllSerdesRxLanes {
    __Group = __Expression { __String = "SerdesRxLane1+SerdesRxLane2"; }
}
__PinGroup AllSerdesLanes {
    __Group = __Expression { __String = "AllSerdesTxLanes+AllSerdesRxLanes"; }
}
__PinGroup AllSerdesTxLanesP {
    __Group = __Expression { __String = "SerdesTxLane1P+SerdesTxLane2P"; }
}
__PinGroup AllSerdesTxLanesN {
    __Group = __Expression { __String = "SerdesTxLane1N+SerdesTxLane2N"; }
}
__PinGroup AllSerdesRxLanesP {
    __Group = __Expression { __String = "SerdesRxLane1P+SerdesRxLane2P"; }
}
__PinGroup AllSerdesRxLanesN {
    __Group = __Expression { __String = "SerdesRxLane1N+SerdesRxLane2N"; }
}
__Flow PWTFlow {
    OnStart = PWTFlow_OnStart;
    OnReset = evDefaultReset;
    OnInitFlow = PWTFlow_OnInit;
    __LoopNotify = __False;
}
__SubFlow PWTFlow_OnStart {
    __Node PWTFlow_OnStart_0_0 {
        __XCoord = (139,64);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Cat1"; __Type = INTEGER; }
        }
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node PWTFlow_OnStart_0_2 {
        __XCoord = (445,185);
        __InputPosition = 267;
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = TestPass;
    }
    __StartNode = PWTFlow_OnStart_0_0;
}
__SubFlow evDefaultReset {
    __Node evResetBin_45 {
        __XCoord = (-1,-1);
        __InputPosition = 0;
        __TestID = "\'33\'";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_45;
}
__SubFlow PWTFlow_OnInit {
    __Node PWTFlow_OnInit_0_61 {
        __XCoord = (91,47);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = PWTFlow_OnInit_0_61;
}
__Bin TestPass {
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__BinMap PWTDemo_BM {
    __Bin evResetBin = 0;
    __Bin TestPass = 1;
    __Bin evDefaultBin = 0;
}
__TestProg HsioEyeHUT {
    __ParamCheck = 0;
        __AdapterBoard = FVLB2_XSlot21_2Site_TX_SD0_RX_SD1;
        __Flow = PWTFlow;
        __BinMap = PWTDemo_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 5;
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__Mask ACMask {
    SerdesPeriod1 = Typ;
}
__Spec ACSpec {
    __Category Cat1 {
        SerdesPeriod1 = "2.0GHz";
    }
    __ParamGlobals {
            SerdesPeriod1 { __Type = Hz; }
    }
}
__Levels SerdesFuncLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = TxLevels;
        __Group = __Expression { __String = "AllSerdesTxLanes"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "1.0V"; }
        Vob = __Expression { __String = "0V"; }
        Emphasis = __Expression { __String = "15%"; }
    }
    __Column[1] {
        __LevelsColumnType = __SerDesType;
        __Title = RxLevels;
        __Group = __Expression { __String = "AllSerdesRxLanes"; }
        Vod = __Expression { __String = "0V"; }
        Vcom = __Expression { __String = "0V"; }
        Vref = __Expression { __String = "500mV"; }
        Equalization = __Expression { __String = "15%"; }
    }
}
__Levels SerdesSafeLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = AllTxLanes;
        __Group = __Expression { __String = "AllSerdesTxLanes"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "200mV"; }
        Vob = __Expression { __String = "100mV"; }
    }
    __Column[1] {
        __LevelsColumnType = __SerDesType;
        __Title = AllRxLanes;
        __Group = __Expression { __String = "AllSerdesRxLanes"; }
        Vcom = __Expression { __String = "0V"; }
        Vref = __Expression { __String = "100mV"; }
    }
}
__PatternSetup SetupHSIO {
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllSerdesTxLanes+AllSerdesRxLanes"; __Type = PIN; }
            __T0 = __Expression { __String = "SerdesPeriod1"; __Type = ANY_REAL; }
        }
        __SyncRow SysTrig1 {
            __A0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
        }
    }
}
__SyncTable SerdesSyncTable {
    __SyncRow SysTrig1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "CPU_trig1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllSerdesLanes"; __Type = PIN; }
    }
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = TestHsioEyeLIB.utso;
   __Path = "./";
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
