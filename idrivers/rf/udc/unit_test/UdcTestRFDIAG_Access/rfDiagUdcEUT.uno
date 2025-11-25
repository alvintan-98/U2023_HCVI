Unison-UDS:SyntaxRevision1809.1;

__PinType rf_pt {
  __Type = RFPin;
  __Direction = Bidirect;
}

__AdapterBoard lb_dual {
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
	__MaxSite = 1;
}

__PinGroup rf1 {
  __Group = __Expression { __String = "udc1"; }
}
__PinGroup allRf {
  __Group = __Expression { __String = "udc1+udc3+udc5+udc7"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __Mode = UDSBoardUser;
  __AdapterBoard = lb_dual;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}
