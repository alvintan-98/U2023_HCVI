Unison:SyntaxRevision1709.1;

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

__AdapterBoard my_lb_full {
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
	__Pin { __Name = pin7; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_14; }
	}
	__Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_13; }
	}
	__Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_6; }
	}
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; }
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
	__Pin { __Name = pin16a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_16_A; }
	}
	__Pin { __Name = pin16b; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_16_B; }
	}
	__Pin { __Name = pin16c; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_16_C; }
	}
	__Pin { __Name = pin16d; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_16_D; }
	}
	__Pin { __Name = pin16alt; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __Resource = shared; __SlotChannel[1] = @Slot0.VI_16_Alt; }
	}	
 	__Pin { __Name = pin8a16b; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_8_A; __SlotChannel[2] = @Slot0.VI_16_B; }
	}	    
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin7+pin8+pin9+pin10"; }
}
__PinGroup pinGroupOdd1 {
	__Group = __Expression { __String = "pin1+pin3+pin7+pin9"; }
}
__PinGroup pinGroupOdd1a {
	__Group = __Expression { __String = "pin1+pin3a+pin7+pin9"; }
}
__PinGroup pinGroupEven1 {
	__Group = __Expression { __String = "pin2+pin4+pin8+pin10"; }
}
__PinGroup pinGroupGangBy2 {
	__Group = __Expression { __String = "pin5+pin11"; }
}
__PinGroup pinGroupNullPin {
	__Group = __Expression { __String = "pin6"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin4+pin5+pin7+pin8+pin10+pin11"; __Type = PIN; }
    }
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb_full;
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

__PinType bad_Vconstraints_pt {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-60.1V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "60.5V"; }
    }
}

__PinType bad_nogang_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __False;
    Max {
        PinVoltage = __Expression { __String = "21V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "101mA"; }
    }
}

__PinType bad_gang_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "601mA"; }
    }
}

__AdapterBoard bad_Vconstraints_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = bad_Vconstraints_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_nogang_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = bad_nogang_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_gang_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = bad_gang_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_pins_lb {
	__Pin { __Name = pin3a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_A; }
	}
	__Pin { __Name = pin3c; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_C; }
	}
	__Pin { __Name = pinSlave; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_2_B; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_instruments_lb {
	__Pin { __Name = pin_VI1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI1, VIS16" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; __SlotChannel[3] = Slot3.VI_3; __SlotChannel[4] = Slot3.VI_4; }
	}
	__Pin { __Name = pin_VIS16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VIS16, VI1" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; __SlotChannel[3] = Slot4.VI_3; __SlotChannel[4] = Slot4.VI_4; }
	}
	__Pin { __Name = pin_VI1_VIS16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VI1, VIS16" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot3.VI_6; __SlotChannel[3] = Slot3.VI_7; __SlotChannel[4] = Slot4.VI_8; }
	}
	__Pin { __Name = pin_VIS16_VI1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "VIS16, VI1" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot4.VI_10; __SlotChannel[3] = Slot4.VI_11; __SlotChannel[4] = Slot4.VI_12; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
