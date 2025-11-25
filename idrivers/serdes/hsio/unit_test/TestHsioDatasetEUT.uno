Unison:U1.0:S3.6; /* 5.7 */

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
__AdapterBoard MyHsioAdapterBoard {
	__Pin { __Name = SerdesTxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot1.TX_1_P; }
	}
	__Pin { __Name = SerdesTxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot1.TX_1_N; }
	}
	__Pin { __Name = SerdesTxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot1.TX_2_P; }
	}
	__Pin { __Name = SerdesTxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot1.TX_2_N; }
	}
	__Pin { __Name = SerdesTxLane3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot1.TX_3_P; }
	}
	__Pin { __Name = SerdesTxLane3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot1.TX_3_N; }
	}
	__Pin { __Name = SerdesTxLane4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot1.TX_4_P; }
	}
	__Pin { __Name = SerdesTxLane4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot1.TX_4_N; }
	}
	__Pin { __Name = SerdesRxLane1P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_P; __SlotChannel[2] = @Slot1.RX_5_P; }
	}
	__Pin { __Name = SerdesRxLane1N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_5_N; __SlotChannel[2] = @Slot1.RX_5_N; }
	}
	__Pin { __Name = SerdesRxLane2P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_6_P; __SlotChannel[2] = @Slot1.RX_6_P; }
	}
	__Pin { __Name = SerdesRxLane2N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_6_N; __SlotChannel[2] = @Slot1.RX_6_N; }
	}
	__Pin { __Name = SerdesRxLane3P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_P; __SlotChannel[2] = @Slot1.RX_7_P; }
	}
	__Pin { __Name = SerdesRxLane3N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_7_N; __SlotChannel[2] = @Slot1.RX_7_N; }
	}
	__Pin { __Name = SerdesRxLane4P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_P; __SlotChannel[2] = @Slot1.RX_8_P; }
	}
	__Pin { __Name = SerdesRxLane4N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_8_N; __SlotChannel[2] = @Slot1.RX_8_N; }
	}
	__Pin { __Name = SerdesTxLane5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_P; __SlotChannel[2] = @Slot1.TX_5_P; }
	}
	__Pin { __Name = SerdesTxLane5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_5_N; __SlotChannel[2] = @Slot1.TX_5_N; }
	}
	__Pin { __Name = SerdesTxLane6P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_6_P; __SlotChannel[2] = @Slot1.TX_6_P; }
	}
	__Pin { __Name = SerdesTxLane6N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_6_N; __SlotChannel[2] = @Slot1.TX_6_N; }
	}
	__Pin { __Name = SerdesTxLane7P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_P; __SlotChannel[2] = @Slot1.TX_7_P; }
	}
	__Pin { __Name = SerdesTxLane7N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_7_N; __SlotChannel[2] = @Slot1.TX_7_N; }
	}
	__Pin { __Name = SerdesTxLane8P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_8_P; __SlotChannel[2] = @Slot1.TX_8_P; }
	}
	__Pin { __Name = SerdesTxLane8N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_in_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_8_N; __SlotChannel[2] = @Slot1.TX_8_N; }
	}
	__Pin { __Name = SerdesRxLane5P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_P; __SlotChannel[2] = @Slot1.RX_1_P; }
	}
	__Pin { __Name = SerdesRxLane5N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_N; __SlotChannel[2] = @Slot1.RX_1_N; }
	}
	__Pin { __Name = SerdesRxLane6P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_2_P; __SlotChannel[2] = @Slot1.RX_2_P; }
	}
	__Pin { __Name = SerdesRxLane6N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_2_N; __SlotChannel[2] = @Slot1.RX_2_N; }
	}
	__Pin { __Name = SerdesRxLane7P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_P; __SlotChannel[2] = @Slot1.RX_3_P; }
	}
	__Pin { __Name = SerdesRxLane7N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_3_N; __SlotChannel[2] = @Slot1.RX_3_N; }
	}
	__Pin { __Name = SerdesRxLane8P; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_4_P; __SlotChannel[2] = @Slot1.RX_4_P; }
	}
	__Pin { __Name = SerdesRxLane8N; __Ppid = ""; __XCoord = (0,0); __Shape = 16; __PinType = serdes_out_pt; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_4_N; __SlotChannel[2] = @Slot1.RX_4_N; }
	}
	__Pin { __Name = CPU_trig1; __XCoord = (120,120); __Shape = 0; __PinType = Restype; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = CPU_trig2; __XCoord = (120,120); __Shape = 0; __PinType = Restype; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_2; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = CPU_trig3; __XCoord = (120,120); __Shape = 0; __PinType = Restype; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_3; __SlotChannel[2] = @SYSTRIGOUT_3; }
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
__PinGroup SerdesTxLane3 {
    __Group = __Expression { __String = "SerdesTxLane3P+SerdesTxLane3N"; }
}
__PinGroup SerdesTxLane4 {
    __Group = __Expression { __String = "SerdesTxLane4P+SerdesTxLane4N"; }
}
__PinGroup SerdesTxLane5 {
    __Group = __Expression { __String = "SerdesTxLane5P+SerdesTxLane5N"; }
}
__PinGroup SerdesTxLane6 {
    __Group = __Expression { __String = "SerdesTxLane6P+SerdesTxLane6N"; }
}
__PinGroup SerdesTxLane7 {
    __Group = __Expression { __String = "SerdesTxLane7P+SerdesTxLane7N"; }
}
__PinGroup SerdesTxLane8 {
    __Group = __Expression { __String = "SerdesTxLane8P+SerdesTxLane8N"; }
}
__PinGroup SerdesRxLane1 {
    __Group = __Expression { __String = "SerdesRxLane1P+SerdesRxLane1N"; }
}
__PinGroup SerdesRxLane2 {
    __Group = __Expression { __String = "SerdesRxLane2P+SerdesRxLane2N"; }
}
__PinGroup SerdesRxLane3 {
    __Group = __Expression { __String = "SerdesRxLane3P+SerdesRxLane3N"; }
}
__PinGroup SerdesRxLane4 {
    __Group = __Expression { __String = "SerdesRxLane4P+SerdesRxLane4N"; }
}
__PinGroup SerdesRxLane5 {
    __Group = __Expression { __String = "SerdesRxLane5P+SerdesRxLane5N"; }
}
__PinGroup SerdesRxLane6 {
    __Group = __Expression { __String = "SerdesRxLane6P+SerdesRxLane6N"; }
}
__PinGroup SerdesRxLane7 {
    __Group = __Expression { __String = "SerdesRxLane7P+SerdesRxLane7N"; }
}
__PinGroup SerdesRxLane8 {
    __Group = __Expression { __String = "SerdesRxLane8P+SerdesRxLane8N"; }
}
__PinGroup AllSerdesTxLanes {
    __Group = __Expression { __String = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4"; }
}
__PinGroup AllSerdesRxLanes {
    __Group = __Expression { __String = "SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4"; }
}
__PinGroup AllSerdesLanes {
   __Group = __Expression { __String = "AllSerdesTxLanes+AllSerdesRxLanes"; }
}
__PinGroup AllSerdesTxLanesP {
   __Group = __Expression { __String = "SerdesTxLane1P+SerdesTxLane2P+SerdesTxLane3P+SerdesTxLane4P"; }
}
__PinGroup AllSerdesTxLanesN {
   __Group = __Expression { __String = "SerdesTxLane1N+SerdesTxLane2N+SerdesTxLane3N+SerdesTxLane4N"; }
}
__PinGroup AllSerdesRxLanesP {
   __Group = __Expression { __String = "SerdesRxLane1P+SerdesRxLane2P+SerdesRxLane3P+SerdesRxLane4P"; }
}
__PinGroup AllSerdesRxLanesN {
   __Group = __Expression { __String = "SerdesRxLane1N+SerdesRxLane2N+SerdesRxLane3N+SerdesRxLane4N"; }
} 
__SubFlow Diag_OnStart {
}
__Flow MainFlow {
    OnStart = Diag_OnStart;
    __LoopNotify = __False;
}
__TestProg HsioSequenceEUT {
	__ParamCheck = 1;
	__AdapterBoard = MyHsioAdapterBoard;
	__Flow = MainFlow;
}
__ExternalRef {
	__Type = __UnitTestLibrary;
	__Path = "./";
	__Cache = TestHsioDatasetLIB.utso;
}
__SyncTable SerdesSyncTable {
    __SyncRow SysTrig1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "CPU_trig1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllSerdesTxLanes"; __Type = PIN; }
        __GlobalFlag = __True;
    }
    __SyncRow SysTrig2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "CPU_trig2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllSerdesRxLanes"; __Type = PIN; }
        __GlobalFlag = __True;
    }
}
