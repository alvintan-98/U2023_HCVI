Unison:SyntaxRevision1709.1;

__PinType my_pt {
    __Type = VIPin;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_1; __SlotChannel[3] = @SYSTRIGOUT_1; __SlotChannel[4] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_5_B; __SlotChannel[3] = @Slot0.VI_9_C; __SlotChannel[4] = @Slot1.VI_13_D; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_2_B; __SlotChannel[2] = @Slot1.VI_6_C; __SlotChannel[3] = @Slot0.VI_10_D; __SlotChannel[4] = @Slot1.VI_14_A; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_C; __SlotChannel[2] = @Slot1.VI_7_D; __SlotChannel[3] = @Slot0.VI_11_A; __SlotChannel[4] = @Slot1.VI_15_B; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4_D; __SlotChannel[2] = @Slot1.VI_8_A; __SlotChannel[3] = @Slot0.VI_12_B; __SlotChannel[4] = @Slot1.VI_16_C; }
	}
	__Pin { __Name = pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot1.VI_1_A; __SlotChannel[2] = @Slot0.VI_5_B; __SlotChannel[3] = @Slot1.VI_9_C; __SlotChannel[4] = @Slot0.VI_13_D; }
	}
	__Pin { __Name = alt1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_Alt; __SlotChannel[2] = @Slot1.VI_5_Alt; __SlotChannel[3] = @Slot0.VI_9_Alt; __SlotChannel[4] = @Slot1.VI_13_Alt; }
	}
	__Pin { __Name = alt2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_2_Alt; __SlotChannel[2] = @Slot1.VI_6_Alt; __SlotChannel[3] = @Slot0.VI_10_Alt; __SlotChannel[4] = @Slot1.VI_14_Alt; }
	}
	__Pin { __Name = alt3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_Alt; __SlotChannel[2] = @Slot1.VI_7_Alt; __SlotChannel[3] = @Slot0.VI_11_Alt; __SlotChannel[4] = @Slot1.VI_15_Alt; }
	}
	__Pin { __Name = alt4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4_Alt; __SlotChannel[2] = @Slot1.VI_8_Alt; __SlotChannel[3] = @Slot0.VI_12_Alt; __SlotChannel[4] = @Slot1.VI_16_Alt; }
	}
	__Pin { __Name = pin1a; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_5_B; __SlotChannel[3] = @Slot0.VI_9_C; __SlotChannel[4] = @Slot1.VI_13_D; }
	}
	__Pin { __Name = pin1b; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot1.VI_5_C; __SlotChannel[3] = @Slot0.VI_9_D; __SlotChannel[4] = @Slot1.VI_13_A; }
	}
	__Pin { __Name = pin1c; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_C; __SlotChannel[2] = @Slot1.VI_5_D; __SlotChannel[3] = @Slot0.VI_9_A; __SlotChannel[4] = @Slot1.VI_13_B; }
	}
	__Pin { __Name = pin1d; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_D; __SlotChannel[2] = @Slot1.VI_5_A; __SlotChannel[3] = @Slot0.VI_9_B; __SlotChannel[4] = @Slot1.VI_13_C; }
	}
	__Pin { __Name = pin_a; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_5_A; __SlotChannel[3] = @Slot0.VI_9_A; __SlotChannel[4] = @Slot1.VI_13_A; }
	}
	__Pin { __Name = pin_b; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot1.VI_5_B; __SlotChannel[3] = @Slot0.VI_9_B; __SlotChannel[4] = @Slot1.VI_13_B; }
	}
	__Pin { __Name = pin_c; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_C; __SlotChannel[2] = @Slot1.VI_5_C; __SlotChannel[3] = @Slot0.VI_9_C; __SlotChannel[4] = @Slot1.VI_13_C; }
	}
	__Pin { __Name = pin_d; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_D; __SlotChannel[2] = @Slot1.VI_5_D; __SlotChannel[3] = @Slot0.VI_9_D; __SlotChannel[4] = @Slot1.VI_13_D; }
	}
	__Pin { __Name = alterr1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4_Alt; __SlotChannel[2] = @Slot0.VI_6_Alt; __SlotChannel[3] = @Slot1.VI_10_Alt; __SlotChannel[4] = @Slot1.VI_16_Alt; }
	}
	__Pin { __Name = alterr2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_Alt; __SlotChannel[2] = @Slot0.VI_5_Alt; __SlotChannel[3] = @Slot1.VI_9_Alt; __SlotChannel[4] = @Slot1.VI_13_Alt; }
	}
	__Pin { __Name = pinm1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_C; __SlotChannel[2] = @Slot1.VI_3_C; __SlotChannel[3] = @Slot0.VI_13_B; __SlotChannel[4] = @Slot1.VI_13_B; }
	}
	__Pin { __Name = pinm2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_B; __SlotChannel[2] = @Slot1.VI_3_B; __SlotChannel[3] = @Slot0.VI_13_D; __SlotChannel[4] = @Slot1.VI_13_D; }
	}
	__Pin { __Name = pinm3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_D; __SlotChannel[2] = @Slot1.VI_3_D; __SlotChannel[3] = @Slot0.VI_13_C; __SlotChannel[4] = @Slot1.VI_13_C; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

__PinGroup VI1Pins {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__PinGroup altPins {
	__Group = __Expression { __String = "alt1+alt2+alt3+alt4"; }
}

__TestProg my_test {
    __ParamCheck = 1;
        __OperatorVariable[0] = GangMultiplier;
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

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigpin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin3+pin4"; __Type = PIN; }
    }
}
__OperatorVariable GangMultiplier {
    __Comment = "";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
