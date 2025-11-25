Unison:SyntaxRevision1709.1;

__PinType my_pt {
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
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_3_B; __SlotChannel[3] = @Slot0.VI_9_C; __SlotChannel[4] = @Slot1.VI_15_D; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_B; __SlotChannel[2] = @Slot1.VI_5_C; __SlotChannel[3] = @Slot0.VI_11_D; __SlotChannel[4] = @Slot1.VI_13_A; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_5_C; __SlotChannel[2] = @Slot1.VI_7_D; __SlotChannel[3] = @Slot0.VI_13_A; __SlotChannel[4] = @Slot1.VI_11_B; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_7_D; __SlotChannel[2] = @Slot1.VI_9_A; __SlotChannel[3] = @Slot0.VI_15_B; __SlotChannel[4] = @Slot1.VI_1_C; }
	}
	__Pin { __Name = pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot1.VI_1_A; __SlotChannel[2] = @Slot0.VI_5_B; __SlotChannel[3] = @Slot1.VI_9_C; __SlotChannel[4] = @Slot0.VI_13_D; }
	}
	__Pin { __Name = alt1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_Alt; __SlotChannel[2] = @Slot1.VI_3_Alt; __SlotChannel[3] = @Slot0.VI_9_Alt; __SlotChannel[4] = @Slot1.VI_15_Alt; }
	}
	__Pin { __Name = alt2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_Alt; __SlotChannel[2] = @Slot1.VI_5_Alt; __SlotChannel[3] = @Slot0.VI_11_Alt; __SlotChannel[4] = @Slot1.VI_13_Alt; }
	}
	__Pin { __Name = alt3; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_5_Alt; __SlotChannel[2] = @Slot1.VI_7_Alt; __SlotChannel[3] = @Slot0.VI_13_Alt; __SlotChannel[4] = @Slot1.VI_11_Alt; }
	}
	__Pin { __Name = alt4; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_7_Alt; __SlotChannel[2] = @Slot1.VI_9_Alt; __SlotChannel[3] = @Slot0.VI_15_Alt; __SlotChannel[4] = @Slot1.VI_1_Alt; }
	}
	__Pin { __Name = pin1a; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot1.VI_3_B; __SlotChannel[3] = @Slot0.VI_9_C; __SlotChannel[4] = @Slot1.VI_15_D; }
	}
	__Pin { __Name = pin1b; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_B; __SlotChannel[2] = @Slot1.VI_3_C; __SlotChannel[3] = @Slot0.VI_9_D; __SlotChannel[4] = @Slot1.VI_15_A; }
	}
	__Pin { __Name = pin1c; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_C; __SlotChannel[2] = @Slot1.VI_3_D; __SlotChannel[3] = @Slot0.VI_9_A; __SlotChannel[4] = @Slot1.VI_15_B; }
	}
	__Pin { __Name = pin1d; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_D; __SlotChannel[2] = @Slot1.VI_3_A; __SlotChannel[3] = @Slot0.VI_9_B; __SlotChannel[4] = @Slot1.VI_15_C; }
	}
	__Pin { __Name = alterr1; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_Alt; __SlotChannel[2] = @Slot0.VI_7_Alt; __SlotChannel[3] = @Slot1.VI_9_Alt; __SlotChannel[4] = @Slot1.VI_15_Alt; }
	}
	__Pin { __Name = alterr2; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_1_Alt; __SlotChannel[2] = @Slot0.VI_5_Alt; __SlotChannel[3] = @Slot1.VI_9_Alt; __SlotChannel[4] = @Slot1.VI_13_Alt; }
	}
	__Pin { __Name = pinm1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_C; __SlotChannel[2] = @Slot1.VI_3_C; __SlotChannel[3] = @Slot0.VI_13_B; __SlotChannel[4] = @Slot1.VI_13_B; }
	}
	__Pin { __Name = pinm2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "VI1" }; __SlotChannel[1] = @Slot0.VI_3_B; __SlotChannel[2] = @Slot1.VI_3_B; __SlotChannel[3] = @Slot0.VI_13_D; __SlotChannel[4] = @Slot1.VI_13_D; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

__PinGroup VI1Pins {
	__Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__PinGroup altPins {
	__Group = __Expression { __String = "alt1+alt2+alt3+alt4"; }
}

__TestProg my_test {
	__ParamCheck = 1;
	__OperatorVariable[0] = GangMultiplier;
	__AdapterBoard = my_lb;
}

__OperatorVariable GangMultiplier {
	__Comment = "";
	__Expression = __Expression { __String = "2"; }
	__UserMode = Production;
}
