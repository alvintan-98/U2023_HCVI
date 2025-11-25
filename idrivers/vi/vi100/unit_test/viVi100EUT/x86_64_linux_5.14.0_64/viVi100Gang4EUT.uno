Unison:SyntaxRevision1909.12;

__TestProg viVi100Gang4EUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __OperatorVariable[1] = VerboseCount;
    __OperatorVariable[2] = GangMultiplier;
    __AdapterBoard = AdapterBoard_vi100;
    __BinMap = __BinMap {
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

__PinType VIPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __False;
}

__PinType VIGangablePinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__PinType VIGang2PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1A"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1A"; }
    }
}

__PinType VIGang4PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2A"; }
    }
    Max {
        PinCurrent = __Expression { __String = "2A"; }
    }
}

__AdapterBoard bad_lb {
    __Pin { __Name = good_16_master_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_1_A; }
    }
    __Pin { __Name = bad_16_unganged_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_1_B; }
    }
    __Pin { __Name = bad_16_master_g2_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_3_A; }
    }
    __Pin { __Name = bad_16_master_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_3_B; }
    }
    __Pin { __Name = bad_16_master_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_2_A; }
    }
    __Pin { __Name = bad_16_unganged_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_4_A; }
    }
    __Pin { __Name = bad_16_master_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_2_B; }
    }
    __Pin { __Name = bad_16_unganged_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_4_B; }
    }
    __Pin { __Name = bad_16_master_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_6_A; }
    }
    __Pin { __Name = bad_16_master_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_8_A; }
    }
    __Pin { __Name = bad_16_master_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_6_B; }
    }
    __Pin { __Name = bad_16_master_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_8_B; }
    }
    __Pin { __Name = good_16_master_g2_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_7_A; }
    }
    __Pin { __Name = bad_16_master_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_5_A; }
    }
    __Pin { __Name = bad_16_master_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_5_B; }
    }
    __Pin { __Name = bad_16_master_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_7_B; }
    }
    __Pin { __Name = good_16_master_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_9_A; }
    }
    __Pin { __Name = bad_16_unganged_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_9_B; }
    }
    __Pin { __Name = bad_16_master_g2_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_11_A; }
    }
    __Pin { __Name = bad_16_master_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_11_B; }
    }
    __Pin { __Name = bad_16_master_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_10_A; }
    }
    __Pin { __Name = bad_16_unganged_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_12_A; }
    }
    __Pin { __Name = bad_16_master_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_10_B; }
    }
    __Pin { __Name = bad_16_unganged_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_12_B; }
    }
    __Pin { __Name = bad_16_master_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_14_A; }
    }
    __Pin { __Name = bad_16_master_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_16_A; }
    }
    __Pin { __Name = bad_16_master_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_14_B; }
    }
    __Pin { __Name = bad_16_master_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_16_B; }
    }
    __Pin { __Name = good_16_master_g2_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_15_A; }
    }
    __Pin { __Name = bad_16_master_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_13_A; }
    }
    __Pin { __Name = bad_16_master_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_13_B; }
    }
    __Pin { __Name = bad_16_master_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot35.VI_15_B; }
    }

    __Pin { __Name = good_32_master_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_1_A; }
    }
    __Pin { __Name = bad_32_unganged_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_1_B; }
    }
    __Pin { __Name = bad_32_master_g2_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_3_A; }
    }
    __Pin { __Name = bad_32_master_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_3_B; }
    }
    __Pin { __Name = bad_32_master_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_2_A; }
    }
    __Pin { __Name = bad_32_unganged_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_4_A; }
    }
    __Pin { __Name = bad_32_master_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_2_B; }
    }
    __Pin { __Name = bad_32_unganged_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_4_B; }
    }
    __Pin { __Name = bad_32_master_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_6_A; }
    }
    __Pin { __Name = bad_32_master_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_8_A; }
    }
    __Pin { __Name = bad_32_master_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_6_B; }
    }
    __Pin { __Name = bad_32_master_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_8_B; }
    }
    __Pin { __Name = good_32_master_g2_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_7_A; }
    }
    __Pin { __Name = bad_32_master_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_5_A; }
    }
    __Pin { __Name = bad_32_master_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_5_B; }
    }
    __Pin { __Name = bad_32__master_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_7_B; }
    }
    __Pin { __Name = good_32_master_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_9_A; }
    }
    __Pin { __Name = bad_32_unganged_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_9_B; }
    }
    __Pin { __Name = bad_32_master_g2_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_11_A; }
    }
    __Pin { __Name = bad_32_master_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_11_B; }
    }
    __Pin { __Name = bad_32_master_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_10_A; }
    }
    __Pin { __Name = bad_32_unganged_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_12_A; }
    }
    __Pin { __Name = bad_32_master_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_10_B; }
    }
    __Pin { __Name = bad_32_unganged_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_12_B; }
    }
    __Pin { __Name = bad_32_master_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_14_A; }
    }
    __Pin { __Name = bad_32_master_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_16_A; }
    }
    __Pin { __Name = bad_32_master_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_14_B; }
    }
    __Pin { __Name = bad_32_master_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_16_B; }
    }
    __Pin { __Name = good_32_master_g2_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_15_A; }
    }
    __Pin { __Name = bad_32_master_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_13_A; }
    }
    __Pin { __Name = bad_32_master_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_13_B; }
    }
    __Pin { __Name = bad_32_master_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_15_B; }
    }

    __Pin { __Name = good_32_master_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_17_A; }
    }
    __Pin { __Name = bad_32_unganged_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_17_B; }
    }
    __Pin { __Name = bad_32_master_g2_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_19_A; }
    }
    __Pin { __Name = bad_32_master_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_19_B; }
    }
    __Pin { __Name = bad_32_master_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_18_A; }
    }
    __Pin { __Name = bad_32_unganged_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_20_A; }
    }
    __Pin { __Name = bad_32_master_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_18_B; }
    }
    __Pin { __Name = bad_32_unganged_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_20_B; }
    }
    __Pin { __Name = bad_32_master_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_22_A; }
    }
    __Pin { __Name = bad_32_master_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_24_A; }
    }
    __Pin { __Name = bad_32_master_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_22_B; }
    }
    __Pin { __Name = bad_32_master_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_24_B; }
    }
    __Pin { __Name = good_32_master_g2_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_23_A; }
    }
    __Pin { __Name = bad_32_master_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_21_A; }
    }
    __Pin { __Name = bad_32_master_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_21_B; }
    }
    __Pin { __Name = bad_32__master_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_23_B; }
    }
    __Pin { __Name = good_32_master_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_25_A; }
    }
    __Pin { __Name = bad_32_unganged_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_25_B; }
    }
    __Pin { __Name = bad_32_master_g2_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_27_A; }
    }
    __Pin { __Name = bad_32_master_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_27_B; }
    }
    __Pin { __Name = bad_32_master_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_26_A; }
    }
    __Pin { __Name = bad_32_unganged_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_28_A; }
    }
    __Pin { __Name = bad_32_master_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_26_B; }
    }
    __Pin { __Name = bad_32_unganged_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_28_B; }
    }
    __Pin { __Name = bad_32_master_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_30_A; }
    }
    __Pin { __Name = bad_32_master_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_32_A; }
    }
    __Pin { __Name = bad_32_master_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_30_B; }
    }
    __Pin { __Name = bad_32_master_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_32_B; }
    }
    __Pin { __Name = good_32_master_g2_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_31_A; }
    }
    __Pin { __Name = bad_32_master_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_29_A; }
    }
    __Pin { __Name = bad_32_master_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_29_B; }
    }
    __Pin { __Name = bad_32_master_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot36.VI_31_B; }
    }
}

__AdapterBoard AdapterBoard_vi100 {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = vi100_16_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    __Pin { __Name = vi100_16_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_A; __SlotChannel[2] = Slot33.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_A; __SlotChannel[2] = Slot33.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = vi100_16_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    __Pin { __Name = vi100_16_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_B; __SlotChannel[2] = Slot33.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_B; __SlotChannel[2] = Slot33.VI_13_B; }
    }
    __Pin { __Name = vi100_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = vi100_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; }
    }
    __Pin { __Name = vi100_32_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = vi100_32_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = vi100_32_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = vi100_32_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = vi100_32_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = vi100_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot34.VI_5_B; }
    }
    __Pin { __Name = vi100_32_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = vi100_32_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = vi100_32_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = vi100_32_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = vi100_32_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }

    __Pin { __Name = gangable_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_A; __SlotChannel[2] = Slot35.VI_1_A; }
    }
    __Pin { __Name = gangable_16_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_A; __SlotChannel[2] = Slot35.VI_2_A; }
    }
    __Pin { __Name = gangable_16_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_A; __SlotChannel[2] = Slot35.VI_3_A; }
    }
    __Pin { __Name = gangable_16_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_A; __SlotChannel[2] = Slot35.VI_4_A; }
    }
    __Pin { __Name = gangable_16_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_A; __SlotChannel[2] = Slot35.VI_5_A; }
    }
    __Pin { __Name = gangable_16_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_6_A; __SlotChannel[2] = Slot35.VI_6_A; }
    }
    __Pin { __Name = gangable_16_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_A; __SlotChannel[2] = Slot35.VI_7_A; }
    }
    __Pin { __Name = gangable_16_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_A; __SlotChannel[2] = Slot35.VI_8_A; }
    }
    __Pin { __Name = gangable_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_A; __SlotChannel[2] = Slot36.VI_1_A; }
    }
    __Pin { __Name = gangable_32_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_A; __SlotChannel[2] = Slot36.VI_2_A; }
    }
    __Pin { __Name = gangable_32_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_A; __SlotChannel[2] = Slot36.VI_3_A; }
    }
    __Pin { __Name = gangable_32_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_A; __SlotChannel[2] = Slot36.VI_4_A; }
    }
    __Pin { __Name = gangable_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_A; __SlotChannel[2] = Slot36.VI_5_A; }
    }
    __Pin { __Name = gangable_32_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_A; __SlotChannel[2] = Slot36.VI_6_A; }
    }
    __Pin { __Name = gangable_32_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_A; __SlotChannel[2] = Slot36.VI_7_A; }
    }
    __Pin { __Name = gangable_32_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_A; __SlotChannel[2] = Slot36.VI_8_A; }
    }
    __Pin { __Name = gangable_32_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_9_A; __SlotChannel[2] = Slot36.VI_9_A; }
    }
    __Pin { __Name = gangable_32_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_10_A; __SlotChannel[2] = Slot36.VI_10_A; }
    }
    __Pin { __Name = gangable_32_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_11_A; __SlotChannel[2] = Slot36.VI_11_A; }
    }
    __Pin { __Name = gangable_32_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_12_A; __SlotChannel[2] = Slot36.VI_12_A; }
    }
    __Pin { __Name = gangable_32_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_13_A; __SlotChannel[2] = Slot36.VI_13_A; }
    }
    __Pin { __Name = gangable_32_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_14_A; __SlotChannel[2] = Slot36.VI_14_A; }
    }
    __Pin { __Name = gangable_32_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_15_A; __SlotChannel[2] = Slot36.VI_15_A; }
    }
    __Pin { __Name = gangable_32_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_16_A; __SlotChannel[2] = Slot36.VI_16_A; }
    }

    __Pin { __Name = gangable_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_B; __SlotChannel[2] = Slot35.VI_1_B; }
    }
    __Pin { __Name = gangable_16_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_B; __SlotChannel[2] = Slot35.VI_2_B; }
    }
    __Pin { __Name = gangable_16_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_B; __SlotChannel[2] = Slot35.VI_3_B; }
    }
    __Pin { __Name = gangable_16_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_B; __SlotChannel[2] = Slot35.VI_4_B; }
    }
    __Pin { __Name = gangable_16_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_B; __SlotChannel[2] = Slot35.VI_5_B; }
    }
    __Pin { __Name = gangable_16_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_6_B; __SlotChannel[2] = Slot35.VI_6_B; }
    }
    __Pin { __Name = gangable_16_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_B; __SlotChannel[2] = Slot35.VI_7_B; }
    }
    __Pin { __Name = gangable_16_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_B; __SlotChannel[2] = Slot35.VI_8_B; }
    }
    __Pin { __Name = gangable_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_B; __SlotChannel[2] = Slot36.VI_1_B; }
    }
    __Pin { __Name = gangable_32_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_B; __SlotChannel[2] = Slot36.VI_2_B; }
    }
    __Pin { __Name = gangable_32_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_B; __SlotChannel[2] = Slot36.VI_3_B; }
    }
    __Pin { __Name = gangable_32_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_B; __SlotChannel[2] = Slot36.VI_4_B; }
    }
    __Pin { __Name = gangable_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_B; __SlotChannel[2] = Slot36.VI_5_B; }
    }
    __Pin { __Name = gangable_32_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_B; __SlotChannel[2] = Slot36.VI_6_B; }
    }
    __Pin { __Name = gangable_32_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_B; __SlotChannel[2] = Slot36.VI_7_B; }
    }
    __Pin { __Name = gangable_32_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_B; __SlotChannel[2] = Slot36.VI_8_B; }
    }
    __Pin { __Name = gangable_32_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_9_B; __SlotChannel[2] = Slot36.VI_9_B; }
    }
    __Pin { __Name = gangable_32_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_10_B; __SlotChannel[2] = Slot36.VI_10_B; }
    }
    __Pin { __Name = gangable_32_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_11_B; __SlotChannel[2] = Slot36.VI_11_B; }
    }
    __Pin { __Name = gangable_32_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_12_B; __SlotChannel[2] = Slot36.VI_12_B; }
    }
    __Pin { __Name = gangable_32_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_13_B; __SlotChannel[2] = Slot36.VI_13_B; }
    }
    __Pin { __Name = gangable_32_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_14_B; __SlotChannel[2] = Slot36.VI_14_B; }
    }
    __Pin { __Name = gangable_32_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_15_B; __SlotChannel[2] = Slot36.VI_15_B; }
    }
    __Pin { __Name = gangable_32_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_16_B; __SlotChannel[2] = Slot36.VI_16_B; }
    }

    __Pin { __Name = site_serialization_gang4_pin1_5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_1_A; __SlotChannel[2] = Slot17.VI_5_A; }
    }
    __Pin { __Name = site_serialization_gang4_pin5_1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_5_B; __SlotChannel[2] = Slot17.VI_1_B; }
    }
    __Pin { __Name = site_serialization_gang4_pin1_AB; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot47.VI_1_A; __SlotChannel[2] = Slot47.VI_1_B; }
    }
    __MaxSite = 2;
}

__PinGroup MainPins_A {
    __Group = __Expression { __String = "vi100_16_pin1_A+vi100_16_pin5_A+vi100_16_pin9_A+vi100_16_pin13_A+vi100_32_pin1_A+vi100_32_pin5_A+vi100_32_pin9_A+vi100_32_pin13_A+vi100_32_pin17_A+vi100_32_pin21_A+vi100_32_pin25_A+vi100_32_pin29_A"; }
}

__PinGroup MainPins_B {
    __Group = __Expression { __String = "vi100_16_pin1_B+vi100_16_pin5_B+vi100_16_pin9_B+vi100_16_pin13_B+vi100_32_pin1_B+vi100_32_pin5_B+vi100_32_pin9_B+vi100_32_pin13_B+vi100_32_pin17_B+vi100_32_pin21_B+vi100_32_pin25_B+vi100_32_pin29_B"; }
}

__PinGroup MainPins_AB {
    __Group = __Expression { __String = "MainPins_A+MainPins_B"; }
}

__PinGroup GangableMaster_A {
    __Group = __Expression { __String = "gangable_16_pin1_A+gangable_16_pin5_A+gangable_32_pin1_A+gangable_32_pin5_A+gangable_32_pin9_A+gangable_32_pin13_A"; }
}

__PinGroup GangableMaster_B {
    __Group = __Expression { __String = "gangable_16_pin1_B+gangable_16_pin5_B+gangable_32_pin1_B+gangable_32_pin5_B+gangable_32_pin9_B+gangable_32_pin13_B"; }
}

__PinGroup GangableMaster_AB {
    __Group = __Expression { __String = "GangableMaster_A+GangableMaster_B"; }
}

__PinGroup GangableSlave_A {
    __Group = __Expression { __String = "gangable_16_pin2_A+gangable_16_pin3_A+gangable_16_pin4_A+gangable_16_pin6_A+gangable_16_pin7_A+gangable_16_pin8_A+gangable_32_pin2_A+gangable_32_pin3_A+gangable_32_pin4_A+gangable_32_pin6_A+gangable_32_pin7_A+gangable_32_pin8_A+gangable_32_pin10_A+gangable_32_pin11_A+gangable_32_pin12_A+gangable_32_pin14_A+gangable_32_pin15_A+gangable_32_pin16_A"; }
}

__PinGroup GangableSlave_B {
    __Group = __Expression { __String = "gangable_16_pin2_B+gangable_16_pin3_B+gangable_16_pin4_B+gangable_16_pin6_B+gangable_16_pin7_B+gangable_16_pin8_B+gangable_32_pin2_B+gangable_32_pin3_B+gangable_32_pin4_B+gangable_32_pin6_B+gangable_32_pin7_B+gangable_32_pin8_B+gangable_32_pin10_B+gangable_32_pin11_B+gangable_32_pin12_B+gangable_32_pin14_B+gangable_32_pin15_B+gangable_32_pin16_B"; }
}

__PinGroup GangableSlave_AB {
    __Group = __Expression { __String = "GangableSlave_A+GangableSlave_B"; }
}

__PinGroup AllVi100 {
    __Group = __Expression { __String = "MainPins_AB+GangableMaster_AB"; }
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigpin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
    }
    __SyncRow MySyncRefMeasTrigger {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigpin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
    }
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

__OperatorVariable GangMultiplier {
    __Comment = "The multiplier of ganging";
    __Expression = __Expression { __String = "4"; __Type = SCALAR; }
    __UserMode = Production;
}
