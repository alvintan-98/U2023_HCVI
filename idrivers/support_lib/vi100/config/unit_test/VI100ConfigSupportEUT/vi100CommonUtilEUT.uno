Unison:SyntaxRevision1909.11;

__TestProg vi100EUT {
    __ParamCheck = 1;
        __OperatorVariable[0] = Verbose;
        __OperatorVariable[1] = VerboseCount;
        __AdapterBoard = AdapterBoard_vi100;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0xc0000000;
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

__PinType ResourcePinType {
    __Type = ResourcePin;
}

__PinType VINoGangPinType {
    __Type = VIPin;
}

__PinType VIPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}
// FIXME: revisit the PinType constraints once we get the forumla
__PinType VIGang2PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinVoltage = __Expression { __String = "3.0V"; }
        // PinCurrent = __Expression { __String = "1.0A"; }
        PinCurrent = __Expression { __String = "0.6A"; }
    }
}
// FIXME: revisit the PinType constraints once we get the forumla
__PinType VIGang3PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinVoltage = __Expression { __String = "6.0V"; }
        PinCurrent = __Expression { __String = "0.9A"; }
    }
}
// FIXME: revisit the PinType constraints once we get the forumla
__PinType VIGang4PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
        PinCurrent = __Expression { __String = "2.0A"; }
    }
}

__AdapterBoard AdapterBoard_vi100 {
    __Pin { __Name = pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VINoGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot33.VI_2_A; }
    }
    __Pin { __Name = pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot33.VI_3_A; }
    }
    __Pin { __Name = pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    // __Pin { __Name = pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot33.VI_6_A; }
    // }
    // __Pin { __Name = pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot33.VI_7_A; }
    // }
    // __Pin { __Name = pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot33.VI_8_A; }
    // }
    __Pin { __Name = pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VINoGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_B; __SlotChannel[2] = Slot33.VI_2_B; }
    }
    __Pin { __Name = pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot33.VI_3_B; }
    }
    __Pin { __Name = pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    // __Pin { __Name = pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_B; __SlotChannel[2] = Slot33.VI_6_B; }
    // }
    // __Pin { __Name = pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_B; __SlotChannel[2] = Slot33.VI_7_B; }
    // }
    // __Pin { __Name = pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
    //     __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_B; __SlotChannel[2] = Slot33.VI_8_B; }
    // }

    __MaxSite = 2;
    __SyncToConfig = __True;
}



__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "4"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable VerboseCount {
    __Comment = "Number of records to display from first fail or pass if Verbose level is >= 5";
    __Expression = __Expression { __String = "5"; __Type = INTEGER; }
    __UserMode = Production;
}
