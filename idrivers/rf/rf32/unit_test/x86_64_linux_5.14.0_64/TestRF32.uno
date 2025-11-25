Unison:SyntaxRevision6.310000;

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
}
__PinType dsp_pt {
    __Type = DSPPin;
    __Direction = Input;
}
__AdapterBoard my_lb {
	__Pin { __Name = pinsrc12; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot0.RF_2; }
	}
	__Pin { __Name = pinsrc34; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_3; __SlotChannel[2] = @Slot0.RF_4; }
	}
	__Pin { __Name = pinmsr56; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_5; __SlotChannel[2] = @Slot0.RF_6; }
	}
	__Pin { __Name = pinmsr78; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_7; __SlotChannel[2] = @Slot0.RF_8; }
	}
	__Pin { __Name = pins09_10; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_9; __SlotChannel[2] = @Slot0.RF_10; }
	}
	__Pin { __Name = pins11_12; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_11; __SlotChannel[2] = @Slot0.RF_12; }
	}
	__Pin { __Name = pins13_14; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_13; __SlotChannel[2] = @Slot0.RF_14; }
	}
	__Pin { __Name = pins15_16; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_15; __SlotChannel[2] = @Slot0.RF_16; }
	}
	__Pin { __Name = pins17_18; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_17; __SlotChannel[2] = @Slot0.RF_18; }
	}
	__Pin { __Name = pins19_20; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_19; __SlotChannel[2] = @Slot0.RF_20; }
	}
	__Pin { __Name = pins21_22; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_21; __SlotChannel[2] = @Slot0.RF_22; }
	}
	__Pin { __Name = pins23_24; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_23; __SlotChannel[2] = @Slot0.RF_24; }
	}
	__Pin { __Name = pins25_26; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_25; __SlotChannel[2] = @Slot0.RF_26; }
	}
	__Pin { __Name = pins27_28; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_27; __SlotChannel[2] = @Slot0.RF_28; }
	}
	__Pin { __Name = pins29_30; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_29; __SlotChannel[2] = @Slot0.RF_30; }
	}
	__Pin { __Name = pins31_32; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_31; __SlotChannel[2] = @Slot0.RF_32; }
	}
	__Pin { __Name = sysTrigIn12; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_2; }
	}
	__Pin { __Name = sysTrigIn34; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; __SlotChannel[2] = @SYSTRIGIN_4; }
	}
	__Pin { __Name = sysTrigIn56; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_5; __SlotChannel[2] = @SYSTRIGIN_6; }
	}
	__Pin { __Name = sysTrigOut12; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = sysTrigOut34; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_3; __SlotChannel[2] = @SYSTRIGOUT_4; }
	}
	__Pin { __Name = sysTrigOut56; __XCoord = (480,0); __Shape = 16; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_5; __SlotChannel[2] = @SYSTRIGOUT_6; }
	}
	__Pin { __Name = awgHsb12; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = digHsb12; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt; 
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot0.DIG_1_AP; __SlotChannel[2] = @Slot0.DIG_2_AP; }
	}
	__Pin { __Name = pinNull; __XCoord = (480,0); __Shape = 16; __PinType = null_pt; 
		__Connection[0] { }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
        __SerMap {
            __Name = map;
            __Type = SerMapSitesOnly;
            __MapRow {
                __Site[1] = 1;
            }
        }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
        __BinMap =         __BinMap  {
        }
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
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+sysTrigIn12"; __Type = PIN; }
    }
}
__SyncTable SyncTable2 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTable3 {
    __SyncRow Sync_RF_to_DIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTable4 {
    __SyncRow Sync_RF_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTable5 {
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+sysTrigIn12"; __Type = PIN; }
    }
}
__SyncTable SyncTable6 {
    __SyncRow Sync_AWG_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTable7 {
    __SyncRow Sync_RF_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTable8 {
    __SyncRow Sync_AWG_to_RFDIG {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTable8RevDest {
    __SyncRow Sync_AWG_to_DIGRF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTable9 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12+sysTrigIn12"; __Type = PIN; }
    }
}
__SyncTable SyncTable10 {
    __SyncRow Sync_SYS_to_DIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+sysTrigIn12"; __Type = PIN; }
    }
}
__SyncTable SyncTable11 {
    __SyncRow Sync_SYS_to_RFsRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTable12 {
    __SyncRow Sync_SYS_to_RFsRFs {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinsrc34"; __Type = PIN; }
    }
}
__SyncTable SyncTable13 {
    __SyncRow Sync_SYS_to_RFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+pinmsr78"; __Type = PIN; }
    }
}
__SyncTable SyncTable14 {
    __SyncRow Sync_SYS_to_RFsRFsRFmRFm {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinsrc12+pinsrc34+pinmsr56+pinmsr78"; __Type = PIN; }
    }
}
__SyncTable SyncTable15 {
    __SyncRow Sync_SYS_to_RFsAwgRFmDig {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinsrc12+awgHsb12+pinmsr56+digHsb12"; __Type = PIN; }
    }
}
__SyncTable SyncTableMultiSetup1 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTableMultiSetup2 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12+sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc34"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr78+sysTrigIn34"; __Type = PIN; }
    }
    __SyncRow Sync_AWG_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn56"; __Type = PIN; }
    }
}
__SyncTable SyncTablePosNoPrepare1 {
    __SyncRow Sync_RF_to_RFDIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56+digHsb12+sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_RF_to_RFSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc34"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr78+sysTrigIn34"; __Type = PIN; }
    }
    __SyncRow Sync_AWG_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn56"; __Type = PIN; }
    }
}

__SyncTable SyncTablePosNoPrepare2 {
    __SyncRow Sync_SYS_to_DIGSYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+sysTrigIn12"; __Type = PIN; }
    }
}
__SyncTable SyncTableNegNoPrepare1 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
__SyncTable SyncTableNegNoPrepare2 {
    __SyncRow Sync_RF_to_SYS {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "pinsrc12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "sysTrigIn12"; __Type = PIN; }
    }
    __SyncRow Sync_SYS_to_RF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut56"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pinmsr56"; __Type = PIN; }
    }
}
