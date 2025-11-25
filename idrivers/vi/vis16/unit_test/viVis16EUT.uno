Unison:SyntaxRevision1909.5;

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
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_14; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_13; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_6; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; }
	}
	__Pin { __Name = pin6; __XCoord = (0,0); __Shape = 16; __PinType = SharedNullPin; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_8; }
	}
	__Pin { __Name = pin6a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_16; }
	}
	__Pin { __Name = sysTrigOut12; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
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

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin4+pin5"; __Type = PIN; }
    }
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
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_nogang_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = bad_nogang_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_gang_lb {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = bad_gang_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard bad_pins_lb {
	__Pin { __Name = pin3a; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__Pin { __Name = pin3c; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__Pin { __Name = pinSlave; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_2; }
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

__AdapterBoard AdapterBoard_SPR180568 {
    __Pin { __Name = Pin_01_09; __Ppid = "1"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot7.VI_9; __SlotChannel[3] = Slot8.VI_1; __SlotChannel[4] = Slot8.VI_9; }
    }
    __Pin { __Name = Pin_02_10; __Ppid = "2"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_2; __SlotChannel[2] = Slot7.VI_10; __SlotChannel[3] = Slot8.VI_2; __SlotChannel[4] = Slot8.VI_10; }
    }
    __Pin { __Name = Pin_03_11; __Ppid = "3"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_3; __SlotChannel[2] = Slot7.VI_11; __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_11; }
    }
    __Pin { __Name = Pin_04_12; __Ppid = "4"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_4; __SlotChannel[2] = Slot7.VI_12; __SlotChannel[3] = Slot8.VI_4; __SlotChannel[4] = Slot8.VI_12; }
    }
    __Pin { __Name = Pin_05_13; __Ppid = "5"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_5; __SlotChannel[2] = Slot7.VI_13; __SlotChannel[3] = Slot8.VI_5; __SlotChannel[4] = Slot8.VI_13; }
    }
    __Pin { __Name = Pin_06_14; __Ppid = "6"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_6; __SlotChannel[2] = Slot7.VI_14; __SlotChannel[3] = Slot8.VI_6; __SlotChannel[4] = Slot8.VI_14; }
    }
    __Pin { __Name = Pin_07_15; __Ppid = "7"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_7; __SlotChannel[2] = Slot7.VI_15; __SlotChannel[3] = Slot8.VI_7; __SlotChannel[4] = Slot8.VI_15; }
    }
    __Pin { __Name = Pin_08_16; __Ppid = "8"; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot7.VI_8; __SlotChannel[2] = Slot7.VI_16; __SlotChannel[3] = Slot8.VI_8; __SlotChannel[4] = Slot8.VI_16; }
    }
    __Pin { __Name = Pin_SysTrigOut; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = Pin_SysTrigIn; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = SYSTRIGIN_1; }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}
__SyncTable SyncTable_SPR180568 {
    __SyncRow StepSource {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "Pin_SysTrigOut"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "Pin_06_14+Pin_SysTrigIn"; __Type = PIN; }
    }
}
