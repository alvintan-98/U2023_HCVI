Unison-UDS:SyntaxRevision1809.1;

__PinType rf_pt {
  __Type = RFPin;
  __Direction = Bidirect;
}

__AdapterBoard lb_dual {
	__Pin { __Name = rf1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_1; }
	}
	__Pin { __Name = rf2; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_2; }
	}
	__Pin { __Name = rf3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_3; }
	}
	__Pin { __Name = rf4; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_4; }
	}
	__Pin { __Name = rf5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_5; }
	}
	__Pin { __Name = rf6; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_6; }
	}
	__Pin { __Name = rf7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_7; }
	}
	__Pin { __Name = rf8; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = @Slot0.RF_8; }
	}
	
	__SyncToConfig = __True;
	__MaxSite = 1;
}

__AdapterBoard lb_dual_xs {
	__Pin { __Name = rf1; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot228.RF_1; }
	}
	__Pin { __Name = rf2; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_2; }
	}
	__Pin { __Name = rf3; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot228.RF_3; }
	}
	__Pin { __Name = rf4; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_4; }
	}
	__Pin { __Name = rf5; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot228.RF_5; }
	}
	__Pin { __Name = rf6; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_6; }
	}
	__Pin { __Name = rf7; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot228.RF_7; }
	}
	__Pin { __Name = rf8; __XCoord = (480,0); __Shape = 16; __PinType = rf_pt; 
		__Connection[0] { __Instrument { "RED_DRAGON" }; __SlotChannel[1] = Slot229.RF_8; }
	}
	
	__MaxSite = 1;
}

__PinGroup allRfOdd {
  __Group = __Expression { __String = "rf1+rf3+rf5+rf7"; }
}
__PinGroup allRfEven {
  __Group = __Expression { __String = "rf2+rf4+rf6+rf8"; }
}
__PinGroup allRf {
  __Group = __Expression { __String = "rf1+rf2+rf3+rf4+rf5+rf6+rf7+rf8"; }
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
