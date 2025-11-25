Unison:U1.0:S4.3;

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

//FVLB2 - Connections for HSIO
//
//HSIO - 8 Lanes (4 in first SD, 4 in second SD)
//       0 HSIOTX1P        18 HSIORX5P
//       1 HSIOTX1N        19 HSIORX5N
//       2 HSIORX1P        16 HSIOTX5P
//       3 HSIORX1N        17 HSIOTX5N
__AdapterBoard FVLB2_2_Site {
	__Pin { __Name = TxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_2_P; __SlotChannel[3] = @Slot1.TX_1_P; __SlotChannel[4] = @Slot1.TX_2_P; }
	}
	__Pin { __Name = TxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_2_N; __SlotChannel[3] = @Slot1.TX_1_N; __SlotChannel[4] = @Slot1.TX_2_N; }
	}
	__Pin { __Name = RxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_P; __SlotChannel[2] = @Slot0.RX_7_P; __SlotChannel[3] = @Slot1.RX_8_P; __SlotChannel[4] = @Slot1.RX_7_P; }
	}
	__Pin { __Name = RxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_N; __SlotChannel[2] = @Slot0.RX_7_N; __SlotChannel[3] = @Slot1.RX_8_N; __SlotChannel[4] = @Slot1.RX_7_N; }
	}
	__Pin { __Name = TxPin5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_P; __SlotChannel[2] = @Slot0.TX_6_P; __SlotChannel[3] = @Slot1.TX_5_P; __SlotChannel[4] = @Slot1.TX_6_P; }
	}
	__Pin { __Name = TxPin5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_N; __SlotChannel[2] = @Slot0.TX_6_N; __SlotChannel[3] = @Slot1.TX_5_N; __SlotChannel[4] = @Slot1.TX_6_N; }
	}
	__Pin { __Name = RxPin5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_4_P; __SlotChannel[2] = @Slot0.RX_3_P; __SlotChannel[3] = @Slot1.RX_4_P; __SlotChannel[4] = @Slot1.RX_3_P; }
	}
	__Pin { __Name = RxPin5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_4_N; __SlotChannel[2] = @Slot0.RX_3_N; __SlotChannel[3] = @Slot1.RX_4_N; __SlotChannel[4] = @Slot1.RX_3_N; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup TxPin1
{
    __Group = __Expression { __String = "TxPin1P+TxPin1N"; }
}
__PinGroup TxPin5
{
    __Group = __Expression { __String = "TxPin5P+TxPin5N"; }
}
__PinGroup RxPin1
{
    __Group = __Expression { __String = "RxPin1P+RxPin1N"; }
}
__PinGroup RxPin5
{
    __Group = __Expression { __String = "RxPin5P+RxPin5N"; }
}
__PinGroup Lane1
{
    __Group = __Expression { __String = "TxPin1+RxPin1"; }
}
__PinGroup Lane5
{
    __Group = __Expression { __String = "TxPin5+RxPin5"; }
}
__PinGroup AllLanes
{
    __Group = __Expression { __String = "Lane1+Lane5"; }
}
__PinGroup AllTxPins
{
    __Group = __Expression { __String = "TxPin1+TxPin5"; }
}
__PinGroup AllRxPins
{
    __Group = __Expression { __String = "RxPin1+RxPin5"; }
}
__PinGroup OneHsioPin {
	__Group = __Expression { __String = "TxPin1P"; }
}
__PinGroup TwoHsioPins {
	__Group = __Expression { __String = "TxPin1N+TxPin5P"; }
}
__PinGroup THsioPins_P {
    __Group = __Expression { __String = "TxPin5P+TxPin1P"; } 
}
__PinGroup THsioPins_N {
    __Group = __Expression { __String = "TxPin5N+TxPin1N"; } 
}
__PinGroup THsioPins {
	__Group = __Expression { __String = "TxPin5P+TxPin5N+TxPin1P+TxPin1N";}   
}
__PinGroup RHsioPins_P {
    __Group = __Expression { __String = "RxPin5P+RxPin1P"; } 
}
__PinGroup RHsioPins_N {
    __Group = __Expression { __String = "RxPin5N+RxPin1N"; } 
}
__PinGroup RHsioPins {
	__Group = __Expression { __String = "RxPin5P+RxPin5N+RxPin1P+RxPin1N"; } 
}
__TestProg HSIOPPMU_driver_HUT {
    __ParamCheck = 0;
        __AdapterBoard = FVLB2_2_Site;
        __Flow = Flow1;
        __BinMap = BM1;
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
__Flow Flow1 {
    OnStart = F1Start;
    OnReset = evDefaultReset;
    OnInitFlow = F1Init;
    __LoopNotify = __False;
}
__SubFlow F1Start {
    __Node FlowNode_38 {
        __XCoord = (139,64);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = FlowNode_38;
}
__SubFlow F1Init {
    __Node FlowNode_41 {
        __XCoord = (91,47);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = FlowNode_41;
}
__BinMap BM1 {
    __Bin evResetBin = 0;
}
__Bin PassAll {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail1 {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = TestHsioPpmuLIB.utso;
   __Path = "./";
}
__PinType analog_type {
__Type = DSPPin;
    __Direction = Bidirect;
}
