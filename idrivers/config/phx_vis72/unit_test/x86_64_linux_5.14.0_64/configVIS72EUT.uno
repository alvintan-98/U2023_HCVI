Unison:SyntaxRevision1909.3;

__PinType my_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}
__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_gang_by4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_gang_by8_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}

__PinType pwt_pt {
    __Type = DigitalPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_65; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot33.VI_66; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_69; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot33.VI_70; }
    }
    __Pin { __Name = pin5; __XCoord = (400,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot3.VI_11; }
    }
    __Pin { __Name = pin6; __XCoord = (500,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_10; __SlotChannel[2] = Slot3.VI_12; }
    }
    __Pin { __Name = pin7; __XCoord = (600,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot3.VI_14; }
    }
    __Pin { __Name = pin8; __XCoord = (700,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot3.VI_16; }
    }
    __Pin { __Name = pin9; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_17; __SlotChannel[2] = Slot3.VI_21; }
    }
    __Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_19; __SlotChannel[2] = Slot3.VI_23; }
    }
    __Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_25; __SlotChannel[2] = Slot3.VI_33; }
    }
    __Pin { __Name = pin12; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_29; __SlotChannel[2] = Slot3.VI_37; }
    }
    __Pin { __Name = pin13; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_41; __SlotChannel[2] = Slot3.VI_57; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}

__PinGroup pinGroupOdd1 {
    __Group = __Expression { __String = "pin1+pin3"; }
}
__PinGroup pinGroupEven1 {
    __Group = __Expression { __String = "pin2+pin4"; }
}
__PinGroup pinGroupAll1 {
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pinGroupOdd2 {
    __Group = __Expression { __String = "pin5+pin7"; }
}
__PinGroup pinGroupEven2 {
    __Group = __Expression { __String = "pin6+pin8"; }
}
__PinGroup pinGroupAll2 {
    __Group = __Expression { __String = "pin5+pin6+pin7+pin8"; }
}

__PinGroup pinGroupOdd3 {
    __Group = __Expression { __String = "pin7"; }
}
__PinGroup pinGroupEven3 {
    __Group = __Expression { __String = "pin8"; }
}
__PinGroup pinGroupAll3 {
    __Group = __Expression { __String = "pin7+pin8"; }
}

__PinGroup pinGroupOdd4 {
    __Group = __Expression { __String = "pin1"; }
}
__PinGroup pinGroupEven4 {
    __Group = __Expression { __String = "pin2"; }
}
__PinGroup pinGroupAll4 {
    __Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup pinGroupOdd5 {
    __Group = __Expression { __String = "pin3"; }
}
__PinGroup pinGroupEven5 {
    __Group = __Expression { __String = "pin4"; }
}
__PinGroup pinGroupAll5 {
    __Group = __Expression { __String = "pin3+pin4"; }
}
__PinGroup pinGroupGangBy2 {
    __Group = __Expression { __String = "pin9"; }
}
__PinGroup pinGroupGangBy4 {
    __Group = __Expression { __String = "pin11"; }
}
__PinGroup pinGroupGangBy8 {
    __Group = __Expression { __String = "pin13"; }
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
           __IOStreamCode = 0x000019fb;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
