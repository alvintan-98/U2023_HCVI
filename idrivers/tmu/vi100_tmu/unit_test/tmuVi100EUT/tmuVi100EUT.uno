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

__PinType VIType {
    __Type = VIPin;
}
__PinType ResourceType {
    __Type = ResourcePin;
}

__AdapterBoard AdapterBoard_vi100 {
    __Pin { __Name = sysTrigOut1; __XCoord = (0,0); __Shape = 16; __PinType = ResourceType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = sysTrigOut2; __XCoord = (0,0); __Shape = 16; __PinType = ResourceType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_2; }
    }    
    __Pin { __Name = pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot34.VI_2_A; }
    }
    __Pin { __Name = pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot34.VI_3_A; }
    }
    __Pin { __Name = pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot34.VI_4_A; }
    }
    __Pin { __Name = pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; }
    }
    __Pin { __Name = pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot34.VI_6_A; }
    }
    __Pin { __Name = pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot34.VI_7_A; }
    }
    __Pin { __Name = pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot34.VI_8_A; }
    }
    __Pin { __Name = pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_A; __SlotChannel[2] = Slot34.VI_10_A; }
    }
    __Pin { __Name = pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_A; __SlotChannel[2] = Slot34.VI_11_A; }
    }
    __Pin { __Name = pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_A; __SlotChannel[2] = Slot34.VI_12_A; }
    }
    __Pin { __Name = pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_A; __SlotChannel[2] = Slot34.VI_14_A; }
    }
    __Pin { __Name = pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_A; __SlotChannel[2] = Slot34.VI_15_A; }
    }
    __Pin { __Name = pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_A; __SlotChannel[2] = Slot34.VI_16_A; }
    }
    __Pin { __Name = pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_A; __SlotChannel[2] = Slot34.VI_18_A; }
    }
    __Pin { __Name = pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_A; __SlotChannel[2] = Slot34.VI_19_A; }
    }
    __Pin { __Name = pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_A; __SlotChannel[2] = Slot34.VI_20_A; }
    }
    __Pin { __Name = pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_A; __SlotChannel[2] = Slot34.VI_22_A; }
    }
    __Pin { __Name = pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_A; __SlotChannel[2] = Slot34.VI_23_A; }
    }
    __Pin { __Name = pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_A; __SlotChannel[2] = Slot34.VI_24_A; }
    }
    __Pin { __Name = pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_A; __SlotChannel[2] = Slot34.VI_26_A; }
    }
    __Pin { __Name = pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_A; __SlotChannel[2] = Slot34.VI_27_A; }
    }
    __Pin { __Name = pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_A; __SlotChannel[2] = Slot34.VI_28_A; }
    }
    __Pin { __Name = pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_A; __SlotChannel[2] = Slot34.VI_30_A; }
    }
    __Pin { __Name = pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_A; __SlotChannel[2] = Slot34.VI_31_A; }
    }
    __Pin { __Name = pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_A; __SlotChannel[2] = Slot34.VI_32_A; }
    }
    __Pin { __Name = pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_B; __SlotChannel[2] = Slot34.VI_2_B; }
    }
    __Pin { __Name = pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot34.VI_3_B; }
    }
    __Pin { __Name = pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; __SlotChannel[2] = Slot34.VI_4_B; }
    }
    __Pin { __Name = pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot34.VI_5_B; }
    }
    __Pin { __Name = pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_B; __SlotChannel[2] = Slot34.VI_6_B; }
    }
    __Pin { __Name = pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_B; __SlotChannel[2] = Slot34.VI_7_B; }
    }
    __Pin { __Name = pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_B; __SlotChannel[2] = Slot34.VI_8_B; }
    }
    __Pin { __Name = pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_B; __SlotChannel[2] = Slot34.VI_10_B; }
    }
    __Pin { __Name = pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_B; __SlotChannel[2] = Slot34.VI_11_B; }
    }
    __Pin { __Name = pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_B; __SlotChannel[2] = Slot34.VI_12_B; }
    }
    __Pin { __Name = pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_B; __SlotChannel[2] = Slot34.VI_14_B; }
    }
    __Pin { __Name = pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_B; __SlotChannel[2] = Slot34.VI_15_B; }
    }
    __Pin { __Name = pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_B; __SlotChannel[2] = Slot34.VI_16_B; }
    }
    __Pin { __Name = pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_B; __SlotChannel[2] = Slot34.VI_18_B; }
    }
    __Pin { __Name = pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_B; __SlotChannel[2] = Slot34.VI_19_B; }
    }
    __Pin { __Name = pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_B; __SlotChannel[2] = Slot34.VI_20_B; }
    }
    __Pin { __Name = pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_B; __SlotChannel[2] = Slot34.VI_22_B; }
    }
    __Pin { __Name = pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_B; __SlotChannel[2] = Slot34.VI_23_B; }
    }
    __Pin { __Name = pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_B; __SlotChannel[2] = Slot34.VI_24_B; }
    }
    __Pin { __Name = pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_B; __SlotChannel[2] = Slot34.VI_26_B; }
    }
    __Pin { __Name = pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_B; __SlotChannel[2] = Slot34.VI_27_B; }
    }
    __Pin { __Name = pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_B; __SlotChannel[2] = Slot34.VI_28_B; }
    }
    __Pin { __Name = pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }
    __Pin { __Name = pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_B; __SlotChannel[2] = Slot34.VI_30_B; }
    }
    __Pin { __Name = pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_B; __SlotChannel[2] = Slot34.VI_31_B; }
    }
    __Pin { __Name = pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_B; __SlotChannel[2] = Slot34.VI_32_B; }
    }

    __Pin { __Name = P1; __XCoord = (600,120); __Shape = 16; __PinType = VIType;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_1; __SlotChannel[2] = Slot43.DP_1; }
	}
    __Pin { __Name = P2; __XCoord = (600,120); __Shape = 16; __PinType = VIType; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_2; __SlotChannel[2] = Slot43.DP_2; }
	}
    __Pin { __Name = P3; __XCoord = (600,120); __Shape = 16; __PinType = VIType; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_3; __SlotChannel[2] = Slot43.DP_3; }
	}
    __Pin { __Name = P4; __XCoord = (600,120); __Shape = 16; __PinType = VIType; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_4; __SlotChannel[2] = Slot43.DP_4; }
	}    
    __MaxSite = 2;
}

__PinGroup Bank1_A {
    __Group = __Expression { __String = "pin1_A+pin2_A+pin3_A+pin4_A"; }
}
__PinGroup Bank2_A {
    __Group = __Expression { __String = "pin5_A+pin6_A+pin7_A+pin8_A"; }
}
__PinGroup Bank3_A {
    __Group = __Expression { __String = "pin9_A+pin10_A+pin11_A+pin12_A"; }
}
__PinGroup Bank4_A {
    __Group = __Expression { __String = "pin13_A+pin14_A+pin15_A+pin16_A"; }
}
__PinGroup Bank5_A {
    __Group = __Expression { __String = "pin17_A+pin18_A+pin19_A+pin20_A"; }
}
__PinGroup Bank6_A {
    __Group = __Expression { __String = "pin21_A+pin22_A+pin23_A+pin24_A"; }
}
__PinGroup Bank7_A {
    __Group = __Expression { __String = "pin25_A+pin26_A+pin27_A+pin28_A"; }
}
__PinGroup Bank8_A {
    __Group = __Expression { __String = "pin29_A+pin30_A+pin31_A+pin32_A"; }
}
__PinGroup Bank1_B {
    __Group = __Expression { __String = "pin1_B+pin2_B+pin3_B+pin4_B"; }
}
__PinGroup Bank2_B {
    __Group = __Expression { __String = "pin5_B+pin6_B+pin7_B+pin8_B"; }
}
__PinGroup Bank3_B {
    __Group = __Expression { __String = "pin9_B+pin10_B+pin11_B+pin12_B"; }
}
__PinGroup Bank4_B {
    __Group = __Expression { __String = "pin13_B+pin14_B+pin15_B+pin16_B"; }
}
__PinGroup Bank5_B {
    __Group = __Expression { __String = "pin17_B+pin18_B+pin19_B+pin20_B"; }
}
__PinGroup Bank6_B {
    __Group = __Expression { __String = "pin21_B+pin22_B+pin23_B+pin24_B"; }
}
__PinGroup Bank7_B {
    __Group = __Expression { __String = "pin25_B+pin26_B+pin27_B+pin28_B"; }
}
__PinGroup Bank8_B {
    __Group = __Expression { __String = "pin29_B+pin30_B+pin31_B+pin32_B"; }
}
__PinGroup Gx1PinGroup {
    __Group = __Expression { __String = "P1+P2+P3+P4"; }
}

__PinGroup All_A {
    __Group = __Expression { __String = "Bank1_A+Bank2_A+Bank3_A+Bank4_A+Bank5_A+Bank6_A+Bank7_A+Bank8_A"; }
}
__PinGroup All_B {
    __Group = __Expression { __String = "Bank1_B+Bank2_B+Bank3_B+Bank4_B+Bank5_B+Bank6_B+Bank7_B+Bank8_B"; }
}
__PinGroup AllVi100 {
    __Group = __Expression { __String = "All_A+All_B"; }
}

__SyncTable SyncTable1 {
    __SyncRow syncRefTMUTrigger {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
    }
    __SyncRow syncRef2TMUTrigger {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
    }    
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
