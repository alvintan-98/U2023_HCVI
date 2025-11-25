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
	__Pin { __Name = TxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_2_P; }
	}
	__Pin { __Name = TxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_2_N; }
	}
	__Pin { __Name = TxPin2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot0.TX_4_P; }
	}
	__Pin { __Name = TxPin2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot0.TX_4_N; }
	}
	__Pin { __Name = TxPin3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.TX_1_P; __SlotChannel[2] = @Slot1.TX_2_P; }
	}
	__Pin { __Name = TxPin3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.TX_1_N; __SlotChannel[2] = @Slot1.TX_2_N; }
	}
	__Pin { __Name = TxPin4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.TX_3_P; __SlotChannel[2] = @Slot1.TX_4_P; }
	}
	__Pin { __Name = TxPin4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.TX_3_N; __SlotChannel[2] = @Slot1.TX_4_N; }
	}
	__Pin { __Name = RxPin1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_P; __SlotChannel[2] = @Slot0.RX_6_P; }
	}
	__Pin { __Name = RxPin1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_N; __SlotChannel[2] = @Slot0.RX_6_N; }
	}
	__Pin { __Name = RxPin2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_P; __SlotChannel[2] = @Slot0.RX_8_P; }
	}
	__Pin { __Name = RxPin2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_N; __SlotChannel[2] = @Slot0.RX_8_N; }
	}
	__Pin { __Name = RxPin3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.RX_5_P; __SlotChannel[2] = @Slot1.RX_6_P; }
	}
	__Pin { __Name = RxPin3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.RX_5_N; __SlotChannel[2] = @Slot1.RX_6_N; }
	}
	__Pin { __Name = RxPin4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.RX_7_P; __SlotChannel[2] = @Slot1.RX_8_P; }
	}
	__Pin { __Name = RxPin4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot1.RX_7_N; __SlotChannel[2] = @Slot1.RX_8_N; }
	}
	__MaxSite = 2;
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
__PinGroup AllLanes
{
    __Group = __Expression { __String = "Lane1+Lane2+Lane3+Lane4"; }
}
__PinGroup AllTxPins
{
    __Group = __Expression { __String = "TxPin1+TxPin2+TxPin3+TxPin4"; }
}
__PinGroup AllRxPins
{
    __Group = __Expression { __String = "RxPin1+RxPin2+RxPin3+RxPin4"; }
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
	__Cache = TestHsioSupportLIB.utso;
}
