Unison:U1.0:S4.3;

__PinType my_pt {
__Type = ResourcePin;
}
__PinType cbit_pt {
__Type = CBitPin;
  __Direction = Input;
}
__PinType vi_pt {
__Type = VIPin;
}
__PinType null_pt {
  __Type = NullPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinF24; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUF24V" }; __Resource = shared; __SlotChannel[1] = Slot9.F24V_1; }
	}
	__Pin { __Name = pinP12; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUP12V" }; __Resource = shared; __SlotChannel[1] = Slot9.P12V_1; }
	}
	__Pin { __Name = pinP5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUP5V" }; __Resource = shared; __SlotChannel[1] = Slot9.P5V_1; }
	}
	__Pin { __Name = pinN5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUN5V" }; __Resource = shared; __SlotChannel[1] = Slot9.N5V_1; }
	}
	__Pin { __Name = pinR5; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUR5V" }; __Resource = shared; __SlotChannel[1] = Slot9.R5V_1; }
	}
	__Pin { __Name = pinI2C1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUI2C" }; __Resource = shared; __SlotChannel[1] = Slot9.I2C_1; }
	}
	__Pin { __Name = trOut1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__Pin { __Name = trOut2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_2; }
	}
	__Pin { __Name = trOut3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_3; }
	}
	__Pin { __Name = trOut4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_4; }
	}
	__Pin { __Name = trOut56; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_5; __SlotChannel[2] = SYSTRIGOUT_6; }
	}
	__Pin { __Name = trOut7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_7; }
	}
	__Pin { __Name = trOut8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_8; }
	}
	__Pin { __Name = trIn1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_1; }
	}
	__Pin { __Name = trIn2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_2; }
	}
	__Pin { __Name = trIn3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_3; }
	}
	__Pin { __Name = trIn4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_4; }
	}
	__Pin { __Name = trIn56; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = SYSTRIGIN_5; __SlotChannel[2] = SYSTRIGIN_6; }
	}
	__Pin { __Name = trIn7; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_7; }
	}
	__Pin { __Name = trIn8; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __Resource = shared; __SlotChannel[1] = SYSTRIGIN_8; }
	}
	__Pin { __Name = pinCbit; __XCoord = (  0,0); __Shape = 0; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_1; __SlotChannel[2] = Slot9.CBIT_2; }
	}
	__Pin { __Name = pinVi1; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_3; }
	}
	__Pin { __Name = pinVi2; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__Pin { __Name = pinNull; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; 
		__Connection[0] { }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupSupplies {
	__Group = __Expression { __String = "pinF24+pinP12+pinP5+pinN5+pinR5"; }
}
__PinGroup pinAllTrigsOut {
  __Group = __Expression { __String = "trOut1+trOut2+trOut3+trOut56"; }
}
__PinGroup pinTrigsIn {
  __Group = __Expression { __String = "trIn4+trIn56+trIn8"; }
}
__PinGroup pinAllTrigsIn {
  __Group = __Expression { __String = "pinTrigsIn+trIn1+trIn3"; }
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}


__SyncTable SyncTableInvalidPowerPinAsSource {
  __SyncRow SyncBadSource {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinP5"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}
__SyncTable SyncTableInvalidCbitPinAsSource {
  __SyncRow SyncBadSource {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinCbit"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
}
__SyncTable SyncTableInvalidPowerPinAsDestination {
  __SyncRow SyncBadDestination {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinF24"; }
  }
}
__SyncTable SyncTableInvalidCbitPinAsDestination {
  __SyncRow SyncBadDestination {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinCbit"; }
  }
}
__SyncTable SyncTableOutOfSyncLines {
  __SyncRow SyncOutOfSyncLines1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "trIn1"; }
  }
  __SyncRow SyncOutOfSyncLines2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "trIn2"; }
  }
  __SyncRow SyncOutOfSyncLines3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut3"; }
    __DestinationPins = __Expression { __String = "trIn3"; }
  }
  __SyncRow SyncOutOfSyncLines4 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut4"; }
    __DestinationPins = __Expression { __String = "trIn4"; }
  }
  __SyncRow SyncOutOfSyncLines5 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut56"; }
    __DestinationPins = __Expression { __String = "trIn56"; }
  }
  __SyncRow SyncOutOfSyncLines7 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut7"; }
    __DestinationPins = __Expression { __String = "trIn7"; }
  }
}
__SyncTable SyncTable0 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "pinVi1+pinNull"; }
  }
}
__SyncTable SyncTable1 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut1"; }
    __DestinationPins = __Expression { __String = "pinVi1+trIn1+pinNull"; }
  }
  __SyncRow Sync1_null {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinNull"; }
    __DestinationPins = __Expression { __String = "pinVi1+trIn1"; }
  }
  __SyncRow Sync2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut2"; }
    __DestinationPins = __Expression { __String = "pinTrigsIn+pinVi2"; }
  }
  __SyncRow Sync2_bis_null {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "pinNull"; }
    __DestinationPins = __Expression { __String = "trIn3"; }
  }
  __SyncRow Sync3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut3"; }
    __DestinationPins = __Expression { __String = "trIn3"; }
  }
  __SyncRow Sync4 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trOut56"; }
    __DestinationPins = __Expression { __String = "trIn56"; }
  }
}

