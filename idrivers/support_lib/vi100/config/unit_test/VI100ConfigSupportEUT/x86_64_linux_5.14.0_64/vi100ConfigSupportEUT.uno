Unison:SyntaxRevision1909.11;

__TestProg ngviEUT {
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
    __Pin { __Name = pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot33.VI_2_A; }
    }
    __Pin { __Name = pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot33.VI_3_A; }
    }
    __Pin { __Name = pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot33.VI_4_A; }
    }
    __Pin { __Name = pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    __Pin { __Name = pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot33.VI_6_A; }
    }
    __Pin { __Name = pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot33.VI_7_A; }
    }
    __Pin { __Name = pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot33.VI_8_A; }
    }
    __Pin { __Name = pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_A; __SlotChannel[2] = Slot33.VI_9_A; }
    }
    __Pin { __Name = pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_10_A; __SlotChannel[2] = Slot33.VI_10_A; }
    }
    __Pin { __Name = pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_11_A; __SlotChannel[2] = Slot33.VI_11_A; }
    }
    __Pin { __Name = pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_12_A; __SlotChannel[2] = Slot33.VI_12_A; }
    }
    __Pin { __Name = pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_A; __SlotChannel[2] = Slot33.VI_13_A; }
    }
    __Pin { __Name = pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_14_A; __SlotChannel[2] = Slot33.VI_14_A; }
    }
    __Pin { __Name = pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_15_A; __SlotChannel[2] = Slot33.VI_15_A; }
    }
    __Pin { __Name = pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_16_A; __SlotChannel[2] = Slot33.VI_16_A; }
    }
    __Pin { __Name = pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_B; __SlotChannel[2] = Slot33.VI_2_B; }
    }
    __Pin { __Name = pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot33.VI_3_B; }
    }
    __Pin { __Name = pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; __SlotChannel[2] = Slot33.VI_4_B; }
    }
    __Pin { __Name = pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    __Pin { __Name = pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_B; __SlotChannel[2] = Slot33.VI_6_B; }
    }
    __Pin { __Name = pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_B; __SlotChannel[2] = Slot33.VI_7_B; }
    }
    __Pin { __Name = pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_B; __SlotChannel[2] = Slot33.VI_8_B; }
    }
    __Pin { __Name = pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_B; __SlotChannel[2] = Slot33.VI_9_B; }
    }
    __Pin { __Name = pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_10_B; __SlotChannel[2] = Slot33.VI_10_B; }
    }
    __Pin { __Name = pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_11_B; __SlotChannel[2] = Slot33.VI_11_B; }
    }
    __Pin { __Name = pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_12_B; __SlotChannel[2] = Slot33.VI_12_B; }
    }
    __Pin { __Name = pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_B; __SlotChannel[2] = Slot33.VI_13_B; }
    }
    __Pin { __Name = pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_14_B; __SlotChannel[2] = Slot33.VI_14_B; }
    }
    __Pin { __Name = pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_15_B; __SlotChannel[2] = Slot33.VI_15_B; }
    }
    __Pin { __Name = pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_16_B; __SlotChannel[2] = Slot33.VI_16_B; }
    }
    __Pin { __Name = pin1_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = pin2_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot34.VI_2_A; }
    }
    __Pin { __Name = pin3_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot34.VI_3_A; }
    }
    __Pin { __Name = pin4_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot34.VI_4_A; }
    }
    __Pin { __Name = pin5_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; }
    }
    __Pin { __Name = pin6_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot34.VI_6_A; }
    }
    __Pin { __Name = pin7_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot34.VI_7_A; }
    }
    __Pin { __Name = pin8_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot34.VI_8_A; }
    }
    __Pin { __Name = pin9_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = pin10_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_A; __SlotChannel[2] = Slot34.VI_10_A; }
    }
    __Pin { __Name = pin11_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_A; __SlotChannel[2] = Slot34.VI_11_A; }
    }
    __Pin { __Name = pin12_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_A; __SlotChannel[2] = Slot34.VI_12_A; }
    }
    __Pin { __Name = pin13_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = pin14_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_A; __SlotChannel[2] = Slot34.VI_14_A; }
    }
    __Pin { __Name = pin15_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_A; __SlotChannel[2] = Slot34.VI_15_A; }
    }
    __Pin { __Name = pin16_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_A; __SlotChannel[2] = Slot34.VI_16_A; }
    }
    __Pin { __Name = pin1_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = pin2_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_B; __SlotChannel[2] = Slot34.VI_2_B; }
    }
    __Pin { __Name = pin3_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot34.VI_3_B; }
    }
    __Pin { __Name = pin4_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; __SlotChannel[2] = Slot34.VI_4_B; }
    }
    __Pin { __Name = pin5_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot34.VI_5_B; }
    }
    __Pin { __Name = pin6_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_B; __SlotChannel[2] = Slot34.VI_6_B; }
    }
    __Pin { __Name = pin7_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_B; __SlotChannel[2] = Slot34.VI_7_B; }
    }
    __Pin { __Name = pin8_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_B; __SlotChannel[2] = Slot34.VI_8_B; }
    }
    __Pin { __Name = pin9_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = pin10_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_B; __SlotChannel[2] = Slot34.VI_10_B; }
    }
    __Pin { __Name = pin11_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_B; __SlotChannel[2] = Slot34.VI_11_B; }
    }
    __Pin { __Name = pin12_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_B; __SlotChannel[2] = Slot34.VI_12_B; }
    }
    __Pin { __Name = pin13_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = pin14_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_B; __SlotChannel[2] = Slot34.VI_14_B; }
    }
    __Pin { __Name = pin15_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_B; __SlotChannel[2] = Slot34.VI_15_B; }
    }
    __Pin { __Name = pin16_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_B; __SlotChannel[2] = Slot34.VI_16_B; }
    }
    __Pin { __Name = pin17_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = pin18_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_A; __SlotChannel[2] = Slot34.VI_18_A; }
    }
    __Pin { __Name = pin19_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_A; __SlotChannel[2] = Slot34.VI_19_A; }
    }
    __Pin { __Name = pin20_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_A; __SlotChannel[2] = Slot34.VI_20_A; }
    }
    __Pin { __Name = pin21_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = pin22_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_A; __SlotChannel[2] = Slot34.VI_22_A; }
    }
    __Pin { __Name = pin23_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_A; __SlotChannel[2] = Slot34.VI_23_A; }
    }
    __Pin { __Name = pin24_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_A; __SlotChannel[2] = Slot34.VI_24_A; }
    }
    __Pin { __Name = pin25_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = pin26_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_A; __SlotChannel[2] = Slot34.VI_26_A; }
    }
    __Pin { __Name = pin27_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_A; __SlotChannel[2] = Slot34.VI_27_A; }
    }
    __Pin { __Name = pin28_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_A; __SlotChannel[2] = Slot34.VI_28_A; }
    }
    __Pin { __Name = pin29_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = pin30_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_A; __SlotChannel[2] = Slot34.VI_30_A; }
    }
    __Pin { __Name = pin31_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_A; __SlotChannel[2] = Slot34.VI_31_A; }
    }
    __Pin { __Name = pin32_32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_A; __SlotChannel[2] = Slot34.VI_32_A; }
    }
    __Pin { __Name = pin17_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = pin18_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_B; __SlotChannel[2] = Slot34.VI_18_B; }
    }
    __Pin { __Name = pin19_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_B; __SlotChannel[2] = Slot34.VI_19_B; }
    }
    __Pin { __Name = pin20_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_B; __SlotChannel[2] = Slot34.VI_20_B; }
    }
    __Pin { __Name = pin21_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = pin22_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_B; __SlotChannel[2] = Slot34.VI_22_B; }
    }
    __Pin { __Name = pin23_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_B; __SlotChannel[2] = Slot34.VI_23_B; }
    }
    __Pin { __Name = pin24_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_B; __SlotChannel[2] = Slot34.VI_24_B; }
    }
    __Pin { __Name = pin25_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = pin26_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_B; __SlotChannel[2] = Slot34.VI_26_B; }
    }
    __Pin { __Name = pin27_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_B; __SlotChannel[2] = Slot34.VI_27_B; }
    }
    __Pin { __Name = pin28_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_B; __SlotChannel[2] = Slot34.VI_28_B; }
    }
    __Pin { __Name = pin29_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }
    __Pin { __Name = pin30_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_B; __SlotChannel[2] = Slot34.VI_30_B; }
    }
    __Pin { __Name = pin31_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_B; __SlotChannel[2] = Slot34.VI_31_B; }
    }
    __Pin { __Name = pin32_32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_B; __SlotChannel[2] = Slot34.VI_32_B; }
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
__PinGroup All_A {
    __Group = __Expression { __String = "Bank1_A+Bank2_A+Bank3_A+Bank4_A"; }
}
__PinGroup All_B {
    __Group = __Expression { __String = "Bank1_B+Bank2_B+Bank3_B+Bank4_B"; }
}
__PinGroup AllNgvi {
    __Group = __Expression { __String = "All_A+All_B"; }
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
