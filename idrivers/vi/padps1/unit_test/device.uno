Unison:SyntaxRevision6.430000;

////////////////////////////////////////////////////////////////////////////////
__OperatorVariable CompaundBreakpoins {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
////////////////////////////////////////////////////////////////////////////////
__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable BusTracer {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

////////////////////////////////////////////////////////////////////////////////
__OperatorVariable Scratch1 {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable Scratch2 {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


__OperatorVariable DynamicGangMultiplier {
    __Comment = "Verbose Level 1 - 4";
    __Expression = __Expression { __String = "3"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable ForceAndMeasure {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable Triggers {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable RegisterCheck {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable Composite {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}


__PinType NoPin {
    __Type = NullPin;
}

__PinType viGang1PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-1.9A"; }
    PinVoltage = __Expression { __String = "-2V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "1.9A"; }
    PinVoltage = __Expression { __String = "16V"; }
    LoadComp = __Expression { __String = "500uF"; }
  }
}

__PinType viGang2PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-3.9A"; }
    PinVoltage = __Expression { __String = "-2V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "3.9A"; }
    PinVoltage = __Expression { __String = "16V"; }
    LoadComp = __Expression { __String = "500uF*2"; }
  }
}

__PinType viGang3PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-5.9A"; }
    PinVoltage = __Expression { __String = "-2V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "5.9A"; }
    PinVoltage = __Expression { __String = "16V"; }
    LoadComp = __Expression { __String = "500uF*3"; }
  }
}

__PinType viGang4PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-7.9A"; }
    PinVoltage = __Expression { __String = "-2V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "7.9A"; }
    PinVoltage = __Expression { __String = "16V"; }
    LoadComp = __Expression { __String = "500uF*4"; }
  }
}


__PinType resPT {
    __Type = ResourcePin;
}

__AdapterBoard AdapterBoard1 {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_2; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__Pin { __Name = pin4; __XCoord = (100,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_4; }
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoard2 {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = pin3; __XCoord = (100,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_4; }
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoard3 {
	__Pin { __Name = pin1; __XCoord = (100,0); __Shape = 16; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = pin3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 16; __PinType = viGang1PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_4; }
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard AdapterBoard4 {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = pin2; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = pin3; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = pin4; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	}
	__Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}

__PinGroup allPins {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}


__SyncTable SyncTable {
    __SyncRow SyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigOut"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "allPins"; __Type = PIN; }
    }
}
