Unison:SyntaxRevision6.310000;

__PinType PT_DIG {
    __Type = DigitalPin;
}
__PinType PT_VI {
    __Type = VIPin;
}
__PinType PT_DCREF {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-1V"; }
        PinCurrent = __Expression { __String = "-20mA"; }
    }
    Max {
        PinVoltage = __Expression { __String = "4V"; }
        PinCurrent = __Expression { __String = "20mA"; }
    }
}
__AdapterBoard my_lb {
	__Pin { __Name = HDVIDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PT_DCREF; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_5; __SlotChannel[2] = Slot8.VI_6; }
	}
	__Pin { __Name = HDVI_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_VI; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_7; __SlotChannel[2] = Slot8.VI_8; }
	}
	__Pin { __Name = DPINDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PT_DCREF; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_1; }
	}
	__Pin { __Name = DPIN16_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_DIG; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_3; }
	}
	__Pin { __Name = DPIN32_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_DIG; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_1; }
	}
	__Pin { __Name = DPS16_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_VI; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = VIS16_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_VI; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; }
	}
	__Pin { __Name = AWGMW_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_DSP; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_1_P; __SlotChannel[2] = Slot6.AWG_1_N; }
	}
	__Pin { __Name = DIGMW_Pin; __XCoord = (0,0); __Shape = 0; __PinType = PT_DSP; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_1_P; __SlotChannel[2] = Slot6.DIG_1_N; }
	}
	__MaxSite = 2;
}
__PinGroup dcref_pins {
	__Group = __Expression { __String = "HDVIDCRef+DPINDCRef"; }
}
__PinGroup sym_vi_pins {
	__Group = __Expression { __String = "HDVI_Pin+VIS16_Pin+AWGMW_Pin+DIGMW_Pin+DPIN16_Pin+DPIN32_Pin"; }
}
__PinGroup asym_vi_pins {
	__Group = __Expression { __String = "DPS16_Pin"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}
__PinType PT_DSP {
    __Type = DSPPin;
    __Direction = Bidirect;
}
