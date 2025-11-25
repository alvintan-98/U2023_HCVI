Unison:U1.0:S4.3;

__PinType ResPinType {
__Type = ResourcePin;
}

__PinType Vis16PinType {
__Type = VIPin;
}

__PinType DSPPinType {
__Type = DSPPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = vis16Pins; __XCoord = (0,0); __Shape = 0; __PinType = Vis16PinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_3; }
	}
	__Pin { __Name = dspAwgPins; __XCoord = (0,0); __Shape = 0; __PinType = DSPPinType; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_AP; __SlotChannel[2] = @Slot0.AWG_2_AP; }
	}
	__Pin { __Name = dspAwgPins2; __XCoord = (0,0); __Shape = 0; __PinType = DSPPinType; 
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = @Slot0.AWG_1_BP; __SlotChannel[2] = @Slot0.AWG_2_BP; }
	}
	__Pin { __Name = dspDigPins; __XCoord = (0,0); __Shape = 0; __PinType = DSPPinType; 
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = @Slot0.DIG_1_AP; __SlotChannel[2] = @Slot0.DIG_2_AP; }
	}
	__Pin { __Name = syncOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; __SlotChannel[2] = @Slot1.SYNC_1; }
	}
	__Pin { __Name = syncIn; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_2; __SlotChannel[2] = @Slot1.SYNC_2; }
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_2; }
	}
	__Pin { __Name = trigIn; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_2; }
	}
	__Pin { __Name = trigIn2; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_3; __SlotChannel[2] = @SYSTRIGIN_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
  __BinMap = __BinMap  {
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

__SyncTable MySyncTable {
  __SyncRow SyncIn1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "dspAwgPins"; }
    __DestinationPins = __Expression { __String = "trigIn"; }
  }
  __SyncRow SyncOut2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigOut"; }
    __DestinationPins = __Expression { __String = "dspDigPins"; }
  }
  __SyncRow SyncOut3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "syncOut"; }
    __DestinationPins = __Expression { __String = "syncIn"; }
  }
}

__SyncTable MySyncTable2 {
  __SyncRow SyncIn1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "dspAwgPins2"; }
    __DestinationPins = __Expression { __String = "trigIn2"; }
  }
  __SyncRow SyncOut2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigOut"; }
    __DestinationPins = __Expression { __String = "dspDigPins"; }
  }
  __SyncRow SyncOut3 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "syncOut"; }
    __DestinationPins = __Expression { __String = "syncIn"; }
  }
}
