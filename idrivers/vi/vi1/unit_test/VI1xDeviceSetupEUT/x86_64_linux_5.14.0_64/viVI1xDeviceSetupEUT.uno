Unison:SyntaxRevisionU1909.12;

__PinType SharedNullPin {
    __Type = NullPin;
}

__PinType my_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__PinType my_res_pt {
    __Type = ResourcePin;
}

__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-600mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "600mA"; }
    }
}

__AdapterBoard my_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_5_B; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_12_C; __SlotChannel[2] = @Slot0.VI_14_D; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_11_D; __SlotChannel[2] = @Slot0.VI_13_B; }
	}
	__Pin { __Name = pin3a; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_15_A; __SlotChannel[2] = @Slot0.VI_13_A; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_4_A; __SlotChannel[2] = @Slot0.VI_6_C; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_C; __SlotChannel[2] = @Slot0.VI_9_B; }
	}
	__Pin { __Name = pin6; __XCoord = (0,0); __Shape = 16; __PinType = SharedNullPin; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_7_A; __SlotChannel[2] = @Slot0.VI_8_A; }
	}
	__Pin { __Name = pin6a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_16_A; __SlotChannel[2] = @Slot0.VI_16_A; }
	}
	__Pin { __Name = sysTrigOut12; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
	}
	__Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "DMM34401A" }; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pin8a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_8_A; }
	}
	__Pin { __Name = pin8b; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_8_B; }
	}
	__Pin { __Name = pin8c; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_8_C; }
	}
	__Pin { __Name = pin8d; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_8_D; }
	}
	__Pin { __Name = pin8alt; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_8_Alt; }
	}	
	__Pin { __Name = pin5a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_5_A; }
	}
	__Pin { __Name = pin5b; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_5_B; }
	}
	__Pin { __Name = pin5c; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_5_C; }
	}
	__Pin { __Name = pin5d; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_5_D; }
	}
	__Pin { __Name = pin5alt; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_5_Alt; }
	}	
 	__Pin { __Name = pin8a5b; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_8_A; __SlotChannel[2] = @Slot0.VI_5_B; }
	}	
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pinGroupOdd1 {
	__Group = __Expression { __String = "pin1+pin3"; }
}
__PinGroup pinGroupEven1 {
	__Group = __Expression { __String = "pin2+pin4"; }
}
__PinGroup pinGroupGangBy2 {
	__Group = __Expression { __String = "pin5"; }
}
__PinGroup pinGroupNullPin {
	__Group = __Expression { __String = "pin6"; }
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
