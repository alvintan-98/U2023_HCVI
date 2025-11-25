Unison:SyntaxRevision1909.12;

__TestProg viVi100DmmEUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __OperatorVariable[1] = VerboseCount;
    __AdapterBoard = AdapterBoard_vi100DxVConnectToDmm;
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
    __ControlFlags EnableGanging = __True;
}

__AdapterBoard AdapterBoard_vi100DMDxConnectToDmm {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = vi100_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_2_A; __SlotChannel[2] = Slot34.VI_2_A; }
    }
    __Pin { __Name = vi100_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_3_A; __SlotChannel[2] = Slot34.VI_3_A; }
    }
    __Pin { __Name = vi100_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_4_A; __SlotChannel[2] = Slot34.VI_4_A; }
    }
    __Pin { __Name = vi100_shared_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_5_A; }
    }
    __Pin { __Name = vi100_shared_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_6_A; }
    }
    __Pin { __Name = vi100_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_7_A; __SlotChannel[2] = Slot34.VI_7_A; }
    }
    __Pin { __Name = vi100_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_8_A; __SlotChannel[2] = Slot34.VI_8_A; }
    }
    __Pin { __Name = vi100_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = vi100_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_10_A; __SlotChannel[2] = Slot34.VI_10_A; }
    }
    __Pin { __Name = vi100_different_slot_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_11_A; __SlotChannel[2] = Slot2.VI_11_A; }
    }
    __Pin { __Name = vi100_different_slot_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_12_A; __SlotChannel[2] = Slot2.VI_12_A; }
    }
    __Pin { __Name = vi100_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = vi100_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_14_A; __SlotChannel[2] = Slot34.VI_14_A; }
    }
    __Pin { __Name = vi100_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_15_A; __SlotChannel[2] = Slot34.VI_15_A; }
    }
    __Pin { __Name = vi100_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_16_A; __SlotChannel[2] = Slot34.VI_16_A; }
    }
    __Pin { __Name = vi100_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = vi100_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_18_A; __SlotChannel[2] = Slot34.VI_18_A; }
    }
    __Pin { __Name = vi100_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_19_A; __SlotChannel[2] = Slot34.VI_19_A; }
    }
    __Pin { __Name = vi100_shared_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_20_A; }
    }
    __Pin { __Name = vi100_shared_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_21_A; }
    }
    __Pin { __Name = vi100_shared_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_22_A; }
    }
    __Pin { __Name = vi100_shared_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_23_A; }
    }
    __Pin { __Name = vi100_shared_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_24_A; }
    }
    __Pin { __Name = vi100_shared_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_25_A; }
    }
    __Pin { __Name = vi100_shared_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_26_A; }
    }
    __Pin { __Name = vi100_shared_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_27_A; }
    }
    __Pin { __Name = vi100_shared_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_28_A; }
    }
    __Pin { __Name = vi100_shared_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_29_A; }
    }
    __Pin { __Name = vi100_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_30_A; __SlotChannel[2] = Slot34.VI_30_A; }
    }
    __Pin { __Name = vi100_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_31_A; __SlotChannel[2] = Slot34.VI_31_A; }
    }
    __Pin { __Name = vi100_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_32_A; __SlotChannel[2] = Slot34.VI_32_A; }
    }

    __Pin { __Name = vi100_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = vi100_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_2_B; __SlotChannel[2] = Slot34.VI_2_B; }
    }
    __Pin { __Name = vi100_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_3_B; __SlotChannel[2] = Slot34.VI_3_B; }
    }
    __Pin { __Name = vi100_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_4_B; __SlotChannel[2] = Slot34.VI_4_B; }
    }
    __Pin { __Name = vi100_shared_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_5_B; }
    }
    __Pin { __Name = vi100_shared_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_6_B; }
    }
    __Pin { __Name = vi100_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_7_B; __SlotChannel[2] = Slot34.VI_7_B; }
    }
    __Pin { __Name = vi100_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_8_B; __SlotChannel[2] = Slot34.VI_8_B; }
    }
    __Pin { __Name = vi100_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = vi100_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_10_B; __SlotChannel[2] = Slot34.VI_10_B; }
    }
    __Pin { __Name = vi100_different_slot_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_11_B; __SlotChannel[2] = Slot2.VI_11_B; }
    }
    __Pin { __Name = vi100_different_slot_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_12_B; __SlotChannel[2] = Slot2.VI_12_B; }
    }
    __Pin { __Name = vi100_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = vi100_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_14_B; __SlotChannel[2] = Slot34.VI_14_B; }
    }
    __Pin { __Name = vi100_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_15_B; __SlotChannel[2] = Slot34.VI_15_B; }
    }
    __Pin { __Name = vi100_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_16_B; __SlotChannel[2] = Slot34.VI_16_B; }
    }
    __Pin { __Name = vi100_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = vi100_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_18_B; __SlotChannel[2] = Slot34.VI_18_B; }
    }
    __Pin { __Name = vi100_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_19_B; __SlotChannel[2] = Slot34.VI_19_B; }
    }
    __Pin { __Name = vi100_shared_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_20_B; }
    }
    __Pin { __Name = vi100_shared_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_21_B; }
    }
    __Pin { __Name = vi100_shared_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_22_B; }
    }
    __Pin { __Name = vi100_shared_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_23_B; }
    }
    __Pin { __Name = vi100_shared_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_24_B; }
    }
    __Pin { __Name = vi100_shared_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_25_B; }
    }
    __Pin { __Name = vi100_shared_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_26_B; }
    }
    __Pin { __Name = vi100_shared_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_27_B; }
    }
    __Pin { __Name = vi100_shared_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_28_B; }
    }
    __Pin { __Name = vi100_shared_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_29_B; }
    }
    __Pin { __Name = vi100_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_30_B; __SlotChannel[2] = Slot34.VI_30_B; }
    }
    __Pin { __Name = vi100_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_31_B; __SlotChannel[2] = Slot34.VI_31_B; }
    }
    __Pin { __Name = vi100_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_32_B; __SlotChannel[2] = Slot34.VI_32_B; }
    }

	__Pin { __Name = vis16_pin1; __XCoord = (0,0); __Shape = 16; __PinType = VIPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot5.VI_3; }
	}
	__Pin { __Name = vis16_pin2; __XCoord = (0,0); __Shape = 16; __PinType = VIPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot5.VI_2; __SlotChannel[2] = Slot5.VI_4; }
	}
	__Pin { __Name = dmm_pin1; __XCoord = (480,0); __Shape = 16; __PinType = ResourcePinType;
		__Connection[0] { __Instrument { "DMM34401A,DMM34461A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __MaxSite = 2;
}

__AdapterBoard AdapterBoard_vi100DxVConnectToDmm {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_1_A; __SlotChannel[2] = Slot4.VI_1_A; }
    }
    __Pin { __Name = vi100_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_2_A; __SlotChannel[2] = Slot4.VI_2_A; }
    }
    __Pin { __Name = vi100_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_3_A; __SlotChannel[2] = Slot4.VI_3_A; }
    }
    __Pin { __Name = vi100_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_4_A; __SlotChannel[2] = Slot4.VI_4_A; }
    }
    __Pin { __Name = vi100_shared_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_5_A; }
    }
    __Pin { __Name = vi100_shared_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_6_A; }
    }
    __Pin { __Name = vi100_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_7_A; __SlotChannel[2] = Slot4.VI_7_A; }
    }
    __Pin { __Name = vi100_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_8_A; __SlotChannel[2] = Slot4.VI_8_A; }
    }
    __Pin { __Name = vi100_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_9_A; __SlotChannel[2] = Slot4.VI_9_A; }
    }
    __Pin { __Name = vi100_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_10_A; __SlotChannel[2] = Slot4.VI_10_A; }
    }
    __Pin { __Name = vi100_different_slot_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_A; __SlotChannel[2] = Slot2.VI_11_A; }
    }
    __Pin { __Name = vi100_different_slot_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_A; __SlotChannel[2] = Slot2.VI_12_A; }
    }
    __Pin { __Name = vi100_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_13_A; __SlotChannel[2] = Slot4.VI_13_A; }
    }
    __Pin { __Name = vi100_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_14_A; __SlotChannel[2] = Slot4.VI_14_A; }
    }
    __Pin { __Name = vi100_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_15_A; __SlotChannel[2] = Slot4.VI_15_A; }
    }
    __Pin { __Name = vi100_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_16_A; __SlotChannel[2] = Slot4.VI_16_A; }
    }
    __Pin { __Name = vi100_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_17_A; __SlotChannel[2] = Slot4.VI_17_A; }
    }
    __Pin { __Name = vi100_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_18_A; __SlotChannel[2] = Slot4.VI_18_A; }
    }
    __Pin { __Name = vi100_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_19_A; __SlotChannel[2] = Slot4.VI_19_A; }
    }
    __Pin { __Name = vi100_shared_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_20_A; }
    }
    __Pin { __Name = vi100_shared_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_21_A; }
    }
    __Pin { __Name = vi100_shared_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_22_A; }
    }
    __Pin { __Name = vi100_shared_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_23_A; }
    }
    __Pin { __Name = vi100_shared_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_24_A; }
    }
    __Pin { __Name = vi100_shared_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_25_A; }
    }
    __Pin { __Name = vi100_shared_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_26_A; }
    }
    __Pin { __Name = vi100_shared_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_27_A; }
    }
    __Pin { __Name = vi100_shared_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_28_A; }
    }
    __Pin { __Name = vi100_shared_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_29_A; }
    }
    __Pin { __Name = vi100_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_30_A; __SlotChannel[2] = Slot4.VI_30_A; }
    }
    __Pin { __Name = vi100_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_31_A; __SlotChannel[2] = Slot4.VI_31_A; }
    }
    __Pin { __Name = vi100_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_32_A; __SlotChannel[2] = Slot4.VI_32_A; }
    }

    __Pin { __Name = vi100_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_1_B; __SlotChannel[2] = Slot4.VI_1_B; }
    }
    __Pin { __Name = vi100_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_2_B; __SlotChannel[2] = Slot4.VI_2_B; }
    }
    __Pin { __Name = vi100_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_3_B; __SlotChannel[2] = Slot4.VI_3_B; }
    }
    __Pin { __Name = vi100_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_4_B; __SlotChannel[2] = Slot4.VI_4_B; }
    }
    __Pin { __Name = vi100_shared_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_5_B; }
    }
    __Pin { __Name = vi100_shared_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_6_B; }
    }
    __Pin { __Name = vi100_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_7_B; __SlotChannel[2] = Slot4.VI_7_B; }
    }
    __Pin { __Name = vi100_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_8_B; __SlotChannel[2] = Slot4.VI_8_B; }
    }
    __Pin { __Name = vi100_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_9_B; __SlotChannel[2] = Slot4.VI_9_B; }
    }
    __Pin { __Name = vi100_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_10_B; __SlotChannel[2] = Slot4.VI_10_B; }
    }
    __Pin { __Name = vi100_different_slot_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_B; __SlotChannel[2] = Slot2.VI_11_B; }
    }
    __Pin { __Name = vi100_different_slot_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_B; __SlotChannel[2] = Slot2.VI_12_B; }
    }
    __Pin { __Name = vi100_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_13_B; __SlotChannel[2] = Slot4.VI_13_B; }
    }
    __Pin { __Name = vi100_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_14_B; __SlotChannel[2] = Slot4.VI_14_B; }
    }
    __Pin { __Name = vi100_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_15_B; __SlotChannel[2] = Slot4.VI_15_B; }
    }
    __Pin { __Name = vi100_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_16_B; __SlotChannel[2] = Slot4.VI_16_B; }
    }
    __Pin { __Name = vi100_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_17_B; __SlotChannel[2] = Slot4.VI_17_B; }
    }
    __Pin { __Name = vi100_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_18_B; __SlotChannel[2] = Slot4.VI_18_B; }
    }
    __Pin { __Name = vi100_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_19_B; __SlotChannel[2] = Slot4.VI_19_B; }
    }
    __Pin { __Name = vi100_shared_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_20_B; }
    }
    __Pin { __Name = vi100_shared_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_21_B; }
    }
    __Pin { __Name = vi100_shared_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_22_B; }
    }
    __Pin { __Name = vi100_shared_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_23_B; }
    }
    __Pin { __Name = vi100_shared_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_24_B; }
    }
    __Pin { __Name = vi100_shared_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_25_B; }
    }
    __Pin { __Name = vi100_shared_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_26_B; }
    }
    __Pin { __Name = vi100_shared_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_27_B; }
    }
    __Pin { __Name = vi100_shared_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_28_B; }
    }
    __Pin { __Name = vi100_shared_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __Resource = shared; __SlotChannel[1] = Slot2.VI_29_B; }
    }
    __Pin { __Name = vi100_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_30_B; __SlotChannel[2] = Slot4.VI_30_B; }
    }
    __Pin { __Name = vi100_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_31_B; __SlotChannel[2] = Slot4.VI_31_B; }
    }
    __Pin { __Name = vi100_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot2.VI_32_B; __SlotChannel[2] = Slot4.VI_32_B; }
    }

	__Pin { __Name = vis16_pin1; __XCoord = (0,0); __Shape = 16; __PinType = VIPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot5.VI_3; }
	}
	__Pin { __Name = vis16_pin2; __XCoord = (0,0); __Shape = 16; __PinType = VIPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot5.VI_2; __SlotChannel[2] = Slot5.VI_4; }
	}
	__Pin { __Name = dmm_pin1; __XCoord = (480,0); __Shape = 16; __PinType = ResourcePinType;
		__Connection[0] { __Instrument { "DMM34401A,DMM34461A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __MaxSite = 2;
}

__PinGroup All_vi100_non_shared_pins_A {
    __Group = __Expression { __String = "vi100_pin1_A+vi100_pin2_A+vi100_pin3_A+vi100_pin4_A+vi100_pin7_A+vi100_pin8_A+vi100_pin9_A+vi100_pin10_A+vi100_different_slot_pin11_A+vi100_different_slot_pin12_A+vi100_pin13_A+vi100_pin14_A+vi100_pin15_A+vi100_pin16_A+vi100_pin17_A+vi100_pin18_A+vi100_pin19_A+vi100_pin30_A+vi100_pin31_A+vi100_pin32_A"; }
}

__PinGroup All_vi100_non_shared_pins_B {
    __Group = __Expression { __String = "vi100_pin1_B+vi100_pin2_B+vi100_pin3_B+vi100_pin4_B+vi100_pin7_B+vi100_pin8_B+vi100_pin9_B+vi100_pin10_B+vi100_different_slot_pin11_B+vi100_different_slot_pin12_B+vi100_pin13_B+vi100_pin14_B+vi100_pin15_B+vi100_pin16_B+vi100_pin17_B+vi100_pin18_B+vi100_pin19_B+vi100_pin30_B+vi100_pin31_B+vi100_pin32_B"; }
}

__PinGroup All_vi100_non_shared_pins {
    __Group = __Expression { __String = "All_vi100_non_shared_pins_A+All_vi100_non_shared_pins_B"; }
}

__PinGroup All_vi100_shared_pins_A {
    __Group = __Expression { __String = "vi100_shared_pin5_A+vi100_shared_pin6_A+vi100_shared_pin20_A+vi100_shared_pin21_A+vi100_shared_pin22_A+vi100_shared_pin23_A+vi100_shared_pin24_A+vi100_shared_pin25_A+vi100_shared_pin26_A+vi100_shared_pin27_A+vi100_shared_pin28_A+vi100_shared_pin29_A"; }
}

__PinGroup All_vi100_shared_pins_B {
    __Group = __Expression { __String = "vi100_shared_pin5_B+vi100_shared_pin6_B+vi100_shared_pin20_B+vi100_shared_pin21_B+vi100_shared_pin22_B+vi100_shared_pin23_B+vi100_shared_pin24_B+vi100_shared_pin25_B+vi100_shared_pin26_B+vi100_shared_pin27_B+vi100_shared_pin28_B+vi100_shared_pin29_B"; }
}

__PinGroup All_vi100_shared_pins {
    __Group = __Expression { __String = "All_vi100_shared_pins_A+All_vi100_shared_pins_B"; }
}

__PinGroup Seg1_vi100_pins_A {
    __Group = __Expression { __String = "vi100_pin1_A+vi100_pin2_A+vi100_pin3_A+vi100_pin4_A+vi100_pin7_A+vi100_pin8_A+vi100_pin9_A+vi100_pin10_A+vi100_different_slot_pin11_A+vi100_different_slot_pin12_A+vi100_pin13_A+vi100_pin14_A+vi100_pin15_A+vi100_pin16_A+vi100_shared_pin5_A+vi100_shared_pin6_A"; }
}

__PinGroup Seg1_vi100_pins_B {
    __Group = __Expression { __String = "vi100_pin1_B+vi100_pin2_B+vi100_pin3_B+vi100_pin4_B+vi100_pin7_B+vi100_pin8_B+vi100_pin9_B+vi100_pin10_B+vi100_different_slot_pin11_B+vi100_different_slot_pin12_B+vi100_pin13_B+vi100_pin14_B+vi100_pin15_B+vi100_pin16_B+vi100_shared_pin5_B+vi100_shared_pin6_B"; }
}

__PinGroup Seg1_vi100_pins {
    __Group = __Expression { __String = "Seg1_vi100_pins_A+Seg1_vi100_pins_B"; }
}

__PinGroup Seg2_vi100_pins_A {
    __Group = __Expression { __String = "vi100_pin17_A+vi100_pin18_A+vi100_pin19_A+vi100_pin30_A+vi100_pin31_A+vi100_pin32_A+vi100_shared_pin20_A+vi100_shared_pin21_A+vi100_shared_pin22_A+vi100_shared_pin23_A+vi100_shared_pin24_A+vi100_shared_pin25_A+vi100_shared_pin26_A+vi100_shared_pin27_A+vi100_shared_pin28_A+vi100_shared_pin29_A"; }
}

__PinGroup Seg2_vi100_pins_B {
    __Group = __Expression { __String = "vi100_pin17_B+vi100_pin18_B+vi100_pin19_B+vi100_pin30_B+vi100_pin31_B+vi100_pin32_B+vi100_shared_pin20_B+vi100_shared_pin21_B+vi100_shared_pin22_B+vi100_shared_pin23_B+vi100_shared_pin24_B+vi100_shared_pin25_B+vi100_shared_pin26_B+vi100_shared_pin27_B+vi100_shared_pin28_B+vi100_shared_pin29_B"; }
}

__PinGroup Seg2_vi100_pins {
    __Group = __Expression { __String = "Seg2_vi100_pins_A+Seg2_vi100_pins_B"; }
}

__PinGroup All_vi100_pins_A {
    __Group = __Expression { __String = "All_vi100_non_shared_pins_A+All_vi100_shared_pins_A"; }
}

__PinGroup All_vi100_pins_B {
    __Group = __Expression { __String = "All_vi100_non_shared_pins_B+All_vi100_shared_pins_B"; }
}

__PinGroup All_vi100_pins {
    __Group = __Expression { __String = "All_vi100_pins_A+All_vi100_pins_B"; }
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