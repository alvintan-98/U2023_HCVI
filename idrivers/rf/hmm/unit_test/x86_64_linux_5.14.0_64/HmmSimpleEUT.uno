Unison:SyntaxRevision6.310000;

__PinType rf_pt {
    __Type = RFPin;
    __Direction = Bidirect;
}
__AdapterBoard rf32_redd_lb_1s {
	__Pin { __Name = hmm1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_1; }
	}
	__Pin { __Name = hmm3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_3; }
	}
	__Pin { __Name = hmm5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_5; }
	}
	__Pin { __Name = hmm7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_7; }
	}

	// These pins are used to verify internal mapping is functioning correctly.
	__Pin { __Name = rfport9; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32, RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_9; }
	}
	__Pin { __Name = rfport11; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32, RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_11; }
	}
	__Pin { __Name = rfport13; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32, RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_13; }
	}
	__Pin { __Name = rfport15; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32, RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_15; }
	}

	__SyncToConfig = __True;
}

__AdapterBoard rf32_lb_2s {
	__Pin { __Name = hmm1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_1; __SlotChannel[2] = @Slot0.HMM_5; }
	}
	__Pin { __Name = hmm3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_3; __SlotChannel[2] = @Slot0.HMM_7; }
	}

	__Pin { __Name = rfport1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot0.RF_5; }
	}
	__Pin { __Name = rfport3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_3; __SlotChannel[1] = @Slot0.RF_7; }
	}

	__Pin { __Name = rfport17; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_17; __SlotChannel[2] = @Slot0.RF_21; }
	}
	__Pin { __Name = rfport19; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_19; __SlotChannel[1] = @Slot0.RF_23; }
	}

	__Pin { __Name = rfport25; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_25; __SlotChannel[2] = @Slot0.RF_29; }
	}
	__Pin { __Name = rfport27; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_27; __SlotChannel[1] = @Slot0.RF_31; }
	}

	// These pins are used to verify internal mapping is functioning correctly.
	__Pin { __Name = rfport9; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_9; __SlotChannel[2] = @Slot0.RF_13; }
	}
	__Pin { __Name = rfport11; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RF32" }; __SlotChannel[1] = @Slot0.RF_11; __SlotChannel[1] = @Slot0.RF_15; }
	}

	__SyncToConfig = __True;
}

__AdapterBoard redd_lb_1s {
	__Pin { __Name = hmm1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_1; }
	}
	__Pin { __Name = hmm3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_3; }
	}
	__Pin { __Name = hmm5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_5; }
	}
	__Pin { __Name = hmm7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_7; }
	}

	// These pins are used to verify internal mapping is functioning correctly.
	__Pin { __Name = rfport9; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_9; }
	}
	__Pin { __Name = rfport11; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_11; }
	}
	__Pin { __Name = rfport13; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_13; }
	}
	__Pin { __Name = rfport15; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_15; }
	}

	__SyncToConfig = __True;
}

__AdapterBoard redd_lb_2s {
	__Pin { __Name = hmm1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_1; __SlotChannel[2] = @Slot0.HMM_5; }
	}
	__Pin { __Name = hmm3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "HMM" }; __SlotChannel[1] = @Slot0.HMM_3; __SlotChannel[2] = @Slot0.HMM_7; }
	}

	// These pins are used to verify internal mapping is functioning correctly.
	__Pin { __Name = rfport9; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_9; __SlotChannel[2] = @Slot0.RF_13; }
	}
	__Pin { __Name = rfport11; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_11; __SlotChannel[1] = @Slot0.RF_15; }
	}


	__Pin { __Name = rfport1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; __SlotChannel[2] = @Slot0.RF_5; }
	}
	__Pin { __Name = rfport3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_3; __SlotChannel[1] = @Slot0.RF_7; }
	}

	__Pin { __Name = rfport17; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_17; __SlotChannel[2] = @Slot0.RF_21; }
	}
	__Pin { __Name = rfport19; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_19; __SlotChannel[1] = @Slot0.RF_23; }
	}

	__Pin { __Name = rfport25; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_25; __SlotChannel[2] = @Slot0.RF_29; }
	}
	__Pin { __Name = rfport27; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_27; __SlotChannel[1] = @Slot0.RF_31; }
	}

	__SyncToConfig = __True;
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = rf32_redd_lb_1s;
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

