Unison:SyntaxRevision6.310000;

__PinType rf_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__AdapterBoard my_lb {
	__Pin { __Name = udc1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "UDC" }; __SlotChannel[1] = @Slot0.UDC_1; }
	}
	__Pin { __Name = udc3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "UDC" }; __SlotChannel[1] = @Slot0.UDC_3; }
	}
	__Pin { __Name = udc5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "UDC" }; __SlotChannel[1] = @Slot0.UDC_5; }
	}
	__Pin { __Name = udc7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "UDC" }; __SlotChannel[1] = @Slot0.UDC_7; }
	}

	// These pins are used to verify internal mapping is functioning correctly.
	__Pin { __Name = rfBase1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_2; }
	}
	__Pin { __Name = rfBase3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_6; }
	}
	__Pin { __Name = rfBase5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_10; }
	}
	__Pin { __Name = rfBase7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_14; }
	}

	__SyncToConfig = __True;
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

