Unison:SyntaxRevision1903.1;
__TestProg fishletEUT {
    __ParamCheck = 1;
        __OperatorVariable[0] = Verbose;
        __OperatorVariable[1] = VerboseCount;        
        __AdapterBoard = AdapterBoard_wdsp_dig;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x000019fb;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}

__PinType DIGType {
    __Type = DSPPin;
    __Direction = Output;
}
__PinType ResourceType {
    __Type = ResourcePin;
}

__AdapterBoard AdapterBoard_wdsp_dig {
    __Pin { __Name = Dig_OddA; __XCoord = (480,0); __Shape = 16; __PinType = DIGType; 
        __Connection[0] { __Instrument { "WDSPDIG" }; __SlotChannel[1] = Slot13.DIG_1_A; __SlotChannel[2] = Slot13.DIG_3_A; __SlotChannel[3] = Slot14.DIG_1_A; __SlotChannel[4] = Slot14.DIG_3_A; }
    }
    __Pin { __Name = Dig_OddB; __XCoord = (480,0); __Shape = 16; __PinType = DIGType; 
        __Connection[0] { __Instrument { "WDSPDIG" }; __SlotChannel[1] = Slot13.DIG_1_B; __SlotChannel[2] = Slot13.DIG_3_B; __SlotChannel[3] = Slot14.DIG_1_B; __SlotChannel[4] = Slot14.DIG_3_B; }
    }
    __Pin { __Name = Dig_EvenA; __XCoord = (480,0); __Shape = 16; __PinType = DIGType; 
        __Connection[0] { __Instrument { "WDSPDIG" }; __SlotChannel[1] = Slot13.DIG_2_A; __SlotChannel[2] = Slot13.DIG_4_A; __SlotChannel[3] = Slot14.DIG_2_A; __SlotChannel[4] = Slot14.DIG_4_A; }
    }
    __Pin { __Name = Dig_EvenB; __XCoord = (480,0); __Shape = 16; __PinType = DIGType; 
        __Connection[0] { __Instrument { "WDSPDIG" }; __SlotChannel[1] = Slot13.DIG_2_B; __SlotChannel[2] = Slot13.DIG_4_B; __SlotChannel[3] = Slot14.DIG_2_B; __SlotChannel[4] = Slot14.DIG_4_B; }
    }
    __Pin { __Name = SysTrigOutNotShared; __XCoord = (0,0); __Shape = 0; __PinType = ResourceType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; __SlotChannel[3] = SYSTRIGOUT_3; __SlotChannel[4] = SYSTRIGOUT_4; }
    }
    __Pin { __Name = SysTrigOutShared; __XCoord = (0,0); __Shape = 0; __PinType = ResourceType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __MaxSite = 4;
}

__PinGroup Dig_Odd {
    __Group = __Expression { __String = "Dig_OddA+Dig_OddB"; }
}
__PinGroup Dig_Even {
    __Group = __Expression { __String = "Dig_EvenA+Dig_EvenB"; }
}
__PinGroup Dig_A {
    __Group = __Expression { __String = "Dig_OddA+Dig_EvenA"; }
}
__PinGroup Dig_B {
    __Group = __Expression { __String = "Dig_OddB+Dig_EvenB"; }
}
__PinGroup Dig {
    __Group = __Expression { __String = "Dig_Odd+Dig_Even"; }
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable VerboseCount {
    __Comment = "Number of records to display from first fail or pass if Verbose level is >= 5";
    __Expression = __Expression { __String = "5"; __Type = INTEGER; }
    __UserMode = Production;
}

__SyncTable SyncTableNotShared {
    __SyncRow SyncRowNotSharedAPins {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigOutNotShared"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "Dig_OddA+Dig_EvenA"; __Type = PIN; }
    }
}

__SyncTable SyncTableShared {
    __SyncRow SyncRowSharedAPins {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigOutShared"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "Dig_OddA+Dig_EvenA"; __Type = PIN; }
    }
}
