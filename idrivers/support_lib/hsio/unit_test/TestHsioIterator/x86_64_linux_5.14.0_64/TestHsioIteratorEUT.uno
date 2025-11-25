Unison:U1.0:S3.6; /* 5.7 */

__PinType pwt_in_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__PinType pwt_out_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__PinType pwt_bid_pt {
__Type = DigitalPin;
    __Mux = __False;
}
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
	__Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot48.DP_0; __SlotChannel[3] = Slot80.DP_0; __SlotChannel[4] = Slot112.DP_0; }
	}
	__Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot48.DP_8; __SlotChannel[3] = Slot80.DP_8; __SlotChannel[4] = Slot112.DP_8; }
	}
	__Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot50.DP_0; __SlotChannel[3] = Slot82.DP_0; __SlotChannel[4] = Slot114.DP_0; }
	}
	__Pin { __Name = TxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_1_P; __SlotChannel[2] = Slot45.TX_1_P; __SlotChannel[3] = Slot77.TX_1_P; __SlotChannel[4] = Slot109.TX_1_P; }
	}
	__Pin { __Name = TxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_1_N; __SlotChannel[2] = Slot45.TX_1_N; __SlotChannel[3] = Slot77.TX_1_N; __SlotChannel[4] = Slot109.TX_1_N; }
	}
	__Pin { __Name = RxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_1_P; __SlotChannel[2] = Slot45.RX_1_P; __SlotChannel[3] = Slot77.RX_1_P; __SlotChannel[4] = Slot109.RX_1_P; }
	}
	__Pin { __Name = RxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_1_N; __SlotChannel[2] = Slot45.RX_1_N; __SlotChannel[3] = Slot77.RX_1_N; __SlotChannel[4] = Slot109.RX_1_N; }
	}
	__Pin { __Name = TxPin2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_2_P; __SlotChannel[2] = Slot45.TX_2_P; __SlotChannel[3] = Slot77.TX_2_P; __SlotChannel[4] = Slot109.TX_2_P; }
	}
	__Pin { __Name = TxPin2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_2_N; __SlotChannel[2] = Slot45.TX_2_N; __SlotChannel[3] = Slot77.TX_2_N; __SlotChannel[4] = Slot109.TX_2_N; }
	}
	__Pin { __Name = RxPin2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_2_P; __SlotChannel[2] = Slot45.RX_2_P; __SlotChannel[3] = Slot77.RX_2_P; __SlotChannel[4] = Slot109.RX_2_P; }
	}
	__Pin { __Name = RxPin2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_2_N; __SlotChannel[2] = Slot45.RX_2_N; __SlotChannel[3] = Slot77.RX_2_N; __SlotChannel[4] = Slot109.RX_2_N; }
	}
	__Pin { __Name = TxPin3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_3_P; __SlotChannel[2] = Slot45.TX_3_P; __SlotChannel[3] = Slot77.TX_3_P; __SlotChannel[4] = Slot109.TX_3_P; }
	}
	__Pin { __Name = TxPin3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_3_N; __SlotChannel[2] = Slot45.TX_3_N; __SlotChannel[3] = Slot77.TX_3_N; __SlotChannel[4] = Slot109.TX_3_N; }
	}
	__Pin { __Name = RxPin3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_3_P; __SlotChannel[2] = Slot45.RX_3_P; __SlotChannel[3] = Slot77.RX_3_P; __SlotChannel[4] = Slot109.RX_3_P; }
	}
	__Pin { __Name = RxPin3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_3_N; __SlotChannel[2] = Slot45.RX_3_N; __SlotChannel[3] = Slot77.RX_3_N; __SlotChannel[4] = Slot109.RX_3_N; }
	}
	__Pin { __Name = TxPin4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_4_P; __SlotChannel[2] = Slot45.TX_4_P; __SlotChannel[3] = Slot77.TX_4_P; __SlotChannel[4] = Slot109.TX_4_P; }
	}
	__Pin { __Name = TxPin4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_4_N; __SlotChannel[2] = Slot45.TX_4_N; __SlotChannel[3] = Slot77.TX_4_N; __SlotChannel[4] = Slot109.TX_4_N; }
	}
	__Pin { __Name = RxPin4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_4_P; __SlotChannel[2] = Slot45.RX_4_P; __SlotChannel[3] = Slot77.RX_4_P; __SlotChannel[4] = Slot109.RX_4_P; }
	}
	__Pin { __Name = RxPin4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_4_N; __SlotChannel[2] = Slot45.RX_4_N; __SlotChannel[3] = Slot77.RX_4_N; __SlotChannel[4] = Slot109.RX_4_N; }
	}
	__Pin { __Name = TxPin5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_5_P; __SlotChannel[2] = Slot45.TX_5_P; __SlotChannel[3] = Slot77.TX_5_P; __SlotChannel[4] = Slot109.TX_5_P; }
	}
	__Pin { __Name = TxPin5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_5_N; __SlotChannel[2] = Slot45.TX_5_N; __SlotChannel[3] = Slot77.TX_5_N; __SlotChannel[4] = Slot109.TX_5_N; }
	}
	__Pin { __Name = RxPin5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_5_P; __SlotChannel[2] = Slot45.RX_5_P; __SlotChannel[3] = Slot77.RX_5_P; __SlotChannel[4] = Slot109.RX_5_P; }
	}
	__Pin { __Name = RxPin5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_5_N; __SlotChannel[2] = Slot45.RX_5_N; __SlotChannel[3] = Slot77.RX_5_N; __SlotChannel[4] = Slot109.RX_5_N; }
	}
	__Pin { __Name = TxPin6P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_6_P; __SlotChannel[2] = Slot45.TX_6_P; __SlotChannel[3] = Slot77.TX_6_P; __SlotChannel[4] = Slot109.TX_6_P; }
	}
	__Pin { __Name = TxPin6N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_6_N; __SlotChannel[2] = Slot45.TX_6_N; __SlotChannel[3] = Slot77.TX_6_N; __SlotChannel[4] = Slot109.TX_6_N; }
	}
	__Pin { __Name = RxPin6P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_6_P; __SlotChannel[2] = Slot45.RX_6_P; __SlotChannel[3] = Slot77.RX_6_P; __SlotChannel[4] = Slot109.RX_6_P; }
	}
	__Pin { __Name = RxPin6N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_6_N; __SlotChannel[2] = Slot45.RX_6_N; __SlotChannel[3] = Slot77.RX_6_N; __SlotChannel[4] = Slot109.RX_6_N; }
	}
	__Pin { __Name = TxPin7P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_7_P; __SlotChannel[2] = Slot45.TX_7_P; __SlotChannel[3] = Slot77.TX_7_P; __SlotChannel[4] = Slot109.TX_7_P; }
	}
	__Pin { __Name = TxPin7N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_7_N; __SlotChannel[2] = Slot45.TX_7_N; __SlotChannel[3] = Slot77.TX_7_N; __SlotChannel[4] = Slot109.TX_7_N; }
	}
	__Pin { __Name = RxPin7P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_7_P; __SlotChannel[2] = Slot45.RX_7_P; __SlotChannel[3] = Slot77.RX_7_P; __SlotChannel[4] = Slot109.RX_7_P; }
	}
	__Pin { __Name = RxPin7N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_7_N; __SlotChannel[2] = Slot45.RX_7_N; __SlotChannel[3] = Slot77.RX_7_N; __SlotChannel[4] = Slot109.RX_7_N; }
	}
	__Pin { __Name = TxPin8P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_8_P; __SlotChannel[2] = Slot45.TX_8_P; __SlotChannel[3] = Slot77.TX_8_P; __SlotChannel[4] = Slot109.TX_8_P; }
	}
	__Pin { __Name = TxPin8N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.TX_8_N; __SlotChannel[2] = Slot45.TX_8_N; __SlotChannel[3] = Slot77.TX_8_N; __SlotChannel[4] = Slot109.TX_8_N; }
	}
	__Pin { __Name = RxPin8P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_8_P; __SlotChannel[2] = Slot45.RX_8_P; __SlotChannel[3] = Slot77.RX_8_P; __SlotChannel[4] = Slot109.RX_8_P; }
	}
	__Pin { __Name = RxPin8N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot13.RX_8_N; __SlotChannel[2] = Slot45.RX_8_N; __SlotChannel[3] = Slot77.RX_8_N; __SlotChannel[4] = Slot109.RX_8_N; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup TxPin1
{
    __Group = __Expression { __String = "TxPin1P+TxPin1N"; }
}
__PinGroup TxPin2
{
    __Group = __Expression { __String = "TxPin2P+TxPin2N"; }
}
__PinGroup TxPin3
{
    __Group = __Expression { __String = "TxPin3P+TxPin3N"; }
}
__PinGroup TxPin4
{
    __Group = __Expression { __String = "TxPin4P+TxPin4N"; }
}
__PinGroup TxPin5
{
    __Group = __Expression { __String = "TxPin5P+TxPin5N"; }
}
__PinGroup TxPin6
{
    __Group = __Expression { __String = "TxPin6P+TxPin6N"; }
}
__PinGroup TxPin7
{
    __Group = __Expression { __String = "TxPin7P+TxPin7N"; }
}
__PinGroup TxPin8
{
    __Group = __Expression { __String = "TxPin8P+TxPin8N"; }
}
__PinGroup RxPin1
{
    __Group = __Expression { __String = "RxPin1P+RxPin1N"; }
}
__PinGroup RxPin2
{
    __Group = __Expression { __String = "RxPin2P+RxPin2N"; }
}
__PinGroup RxPin3
{
    __Group = __Expression { __String = "RxPin3P+RxPin3N"; }
}
__PinGroup RxPin4
{
    __Group = __Expression { __String = "RxPin4P+RxPin4N"; }
}
__PinGroup RxPin5
{
    __Group = __Expression { __String = "RxPin5P+RxPin5N"; }
}
__PinGroup RxPin6
{
    __Group = __Expression { __String = "RxPin6P+RxPin6N"; }
}
__PinGroup RxPin7
{
    __Group = __Expression { __String = "RxPin7P+RxPin7N"; }
}
__PinGroup RxPin8
{
    __Group = __Expression { __String = "RxPin8P+RxPin8N"; }
}
__PinGroup Lane1
{
    __Group = __Expression { __String = "TxPin1+RxPin1"; }
}
__PinGroup Lane2
{
    __Group = __Expression { __String = "TxPin2+RxPin2"; }
}
__PinGroup Lane3
{
    __Group = __Expression { __String = "TxPin3+RxPin3"; }
}
__PinGroup Lane4
{
    __Group = __Expression { __String = "TxPin4+RxPin4"; }
}
__PinGroup Lane5
{
    __Group = __Expression { __String = "TxPin5+RxPin5"; }
}
__PinGroup Lane6
{
    __Group = __Expression { __String = "TxPin6+RxPin6"; }
}
__PinGroup Lane7
{
    __Group = __Expression { __String = "TxPin7+RxPin7"; }
}
__PinGroup Lane8
{
    __Group = __Expression { __String = "TxPin8+RxPin8"; }
}
__PinGroup AllLanes
{
    __Group = __Expression { __String = "Lane1+Lane2+Lane3+Lane4+Lane5+Lane6+Lane7+Lane8"; }
}
__PinGroup AllTxPins
{
    __Group = __Expression { __String = "TxPin1+TxPin2+TxPin3+TxPin4+TxPin5+TxPin6+TxPin7+TxPin8"; }
}
__PinGroup AllRxPins
{
    __Group = __Expression { __String = "RxPin1+RxPin2+RxPin3+RxPin4+RxPin5+RxPin6+RxPin7+RxPin8"; }
}
__PinGroup AllDigitalPins
{
    __Group = __Expression { __String = "P000+P008+P016"; }
}
__SubFlow Diag_OnStart {
}
__Flow MainFlow {
    OnStart = Diag_OnStart;
    __LoopNotify = __False;
}
__TestProg HsioIteratorEUT {
	__ParamCheck = 1;
	__AdapterBoard = MyHsioAdapterBoard;
	__Flow = MainFlow;
}
__ExternalRef {
	__Type = __UnitTestLibrary;
	__Path = "./";
	__Cache = TestHsioIteratorLIB.utso;
}
