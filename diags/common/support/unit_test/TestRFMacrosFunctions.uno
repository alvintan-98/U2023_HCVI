Unison-UDS:SyntaxRevision6.310000;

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

__TestProg my_test {
    __ParamCheck = 1;
    __Mode = UDSEngDev;
        __AdapterBoard = __AdapterBoard { }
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

__SyncTable SyncTable8RevDest {
    __SyncRow Sync_AWG_to_DIGRF {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "awgHsb12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "digHsb12+pinmsr56"; __Type = PIN; }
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
