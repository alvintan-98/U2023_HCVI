Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__PinType res_pt {
    __Type = ResourcePin;
}
__PinType cbit_pt {
    __Type = CBitPin;
    __Direction = Input;
}
__PinType dsp_pt {
__Type = DSPPin;
}
__PinType DD1096_32_pin_type {
__Type = DigitalPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinsrc12; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RFNH" }; __SlotChannel[1] = Slot216.RF_1; __SlotChannel[2] = Slot216.RF_2; }
	}
	__Pin { __Name = pinsrc34; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RFNH" }; __SlotChannel[1] = Slot216.RF_3; __SlotChannel[2] = Slot216.RF_4; }
	}
	__Pin { __Name = pinmsr56; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RFNH" }; __SlotChannel[1] = Slot217.RF_1; __SlotChannel[2] = Slot217.RF_2; }
	}
	__Pin { __Name = dmdPin; __XCoord = (0,0); __Shape = 0; __PinType = DD1096_32_pin_type; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_1; }
	}
	__MaxSite = 2;
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}

__SyncTable SyncTable1 {
    __SyncRow Sync_SYS_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+sysTrigIn12"; }
    }
}
__SyncTable SyncTable2 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; }
        __DestinationPins = __Expression { __String = "pinmsr56"; }
    }
}
__SyncTable SyncTable3 {
    __SyncRow Sync_RF_to_DIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "digHsb12"; }
    }
}
__SyncTable SyncTable4 {
    __SyncRow Sync_RF_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "pinmsr56"; }
    }
}
__SyncTable SyncTable5 {
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+sysTrigIn12"; }
    }
}
__SyncTable SyncTable6 {
    __SyncRow Sync_AWG_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "awgHsb12"; }
        __DestinationPins = __Expression { __String = "pinmsr56"; }
    }
}
__SyncTable SyncTable7 {
    __SyncRow Sync_RF_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12"; }
    }
}
__SyncTable SyncTable8 {
    __SyncRow Sync_AWG_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "awgHsb12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12"; }
    }
}
__SyncTable SyncTable9 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12+sysTrigIn12"; }
    }
}
__SyncTable SyncTable10 {
    __SyncRow Sync_SYS_to_DIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "digHsb12+sysTrigIn12"; }
    }
}
__SyncTable SyncTable11 {
    __SyncRow Sync_SYS_to_RFsRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinmsr56"; }
    }
}
__SyncTable SyncTable12 {
    __SyncRow Sync_SYS_to_RFsRFs {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinsrc34"; }
    }
}
__SyncTable SyncTable13 {
    __SyncRow Sync_SYS_to_RFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+pinmsr78"; }
    }
}
__SyncTable SyncTable14 {
    __SyncRow Sync_SYS_to_RFsRFsRFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinsrc34+pinmsr56+pinmsr78"; }
    }
}
__SyncTable SyncTable15 {
    __SyncRow Sync_SYS_to_RFsAwgRFmDig {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; }
        __DestinationPins = __Expression { __String = "pinsrc12+awgHsb12+pinmsr56+digHsb12"; }
    }
}
__SyncTable SyncTableMultiSetup1 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; }
        __DestinationPins = __Expression { __String = "pinmsr56"; }
    }
}
__SyncTable SyncTableMultiSetup2 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc12"; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12+sysTrigIn12"; }
    }
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinsrc34"; }
        __DestinationPins = __Expression { __String = "pinmsr78+sysTrigIn34"; }
    }
    __SyncRow Sync_AWG_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "awgHsb12"; }
        __DestinationPins = __Expression { __String = "sysTrigIn56"; }
    }
}
