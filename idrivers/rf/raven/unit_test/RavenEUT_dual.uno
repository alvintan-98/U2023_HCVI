Unison:SyntaxRevision6.310000;

__PinType rf_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__AdapterBoard my_lb {

	__Pin { __Name = raven1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_1; }
	}
	__Pin { __Name = raven2; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_2; }
	}
	__Pin { __Name = raven3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_3; }
	}
	__Pin { __Name = raven4; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_4; }
	}
	__Pin { __Name = raven5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_5; }
	}
	__Pin { __Name = raven6; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_6; }
	}
	__Pin { __Name = raven7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_7; }
	}
	__Pin { __Name = raven8; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RAVEN" }; __SlotChannel[1] = @Slot0.RF_8; }
	}
	

	__SyncToConfig = __True;
        __SerMap {
            __Name = map;
            __Type = SerMapSitesOnly;
            __MapRow {
                __Site[1] = 1;
            }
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
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}

