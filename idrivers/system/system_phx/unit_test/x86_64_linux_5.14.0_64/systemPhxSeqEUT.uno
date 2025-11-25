Unison:U1.0:S4.3;

__PinType ResPinType {
__Type = ResourcePin;
}

__PinType VIS16PinType {
__Type = VIPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = vis16Pin; __XCoord = (0,0); __Shape = 16; __PinType = VIS16PinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_5; }
	}
	__Pin { __Name = syncOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SDUSYNC" }; __SlotChannel[1] = @Slot0.SYNC_1; __SlotChannel[2] = @Slot1.SYNC_1; }
	}
	__Pin { __Name = trigIn; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; __SlotChannel[2] = @SYSTRIGIN_2; }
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
