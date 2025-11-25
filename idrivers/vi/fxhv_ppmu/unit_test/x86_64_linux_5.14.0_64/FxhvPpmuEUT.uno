Unison:U1.0:S4.3;

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard my_simple_lb {
	__Pin { __Name = Pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_0; }
	}
	__Pin { __Name = Pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_1; }
	}
	__Pin { __Name = Pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_2; }
	}
	__Pin { __Name = Pin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_3; }
	}
	__Pin { __Name = Pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_4; }
	}
	__Pin { __Name = Pin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_5; }
	}
	__Pin { __Name = Pin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_6; }
	}
	__Pin { __Name = Pin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_7; }
	}
	__Pin { __Name = RefPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_8; }
	}
	__Pin { __Name = RefPin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_9; }
	}
	__Pin { __Name = RefPin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_10; }
	}
	__Pin { __Name = RefPin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_11; }
	}
	__Pin { __Name = RefPin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_12; }
	}
	__Pin { __Name = RefPin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_13; }
	}
	__Pin { __Name = RefPin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_14; }
	}
	__Pin { __Name = RefPin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot0.DP_15; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}
__AdapterBoard my_lb {
	__Pin { __Name = Pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_10; __SlotChannel[2] = @Slot3.DP_4; __SlotChannel[3] = @Slot4.DP_2; __SlotChannel[4] = @Slot4.DP_6; }
	}
	__Pin { __Name = Pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_11; __SlotChannel[2] = @Slot3.DP_5; __SlotChannel[3] = @Slot4.DP_3; __SlotChannel[4] = @Slot4.DP_7; }
	}
	__Pin { __Name = Pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_12; __SlotChannel[2] = @Slot3.DP_6; __SlotChannel[3] = @Slot1.DP_0; __SlotChannel[4] = @Slot4.DP_8; }
	}
	__Pin { __Name = Pin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_13; __SlotChannel[2] = @Slot3.DP_7; __SlotChannel[3] = @Slot1.DP_1; __SlotChannel[4] = @Slot4.DP_9; }
	}
	__Pin { __Name = Pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_14; __SlotChannel[2] = @Slot3.DP_8; __SlotChannel[3] = @Slot1.DP_2; __SlotChannel[4] = @Slot4.DP_10; }
	}
	__Pin { __Name = Pin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_15; __SlotChannel[2] = @Slot3.DP_9; __SlotChannel[3] = @Slot1.DP_4; __SlotChannel[4] = @Slot4.DP_11; }
	}
	__Pin { __Name = Pin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot4.DP_0; __SlotChannel[2] = @Slot3.DP_10; __SlotChannel[3] = @Slot1.DP_5; __SlotChannel[4] = @Slot4.DP_13; }
	}
	__Pin { __Name = Pin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot4.DP_1; __SlotChannel[2] = @Slot3.DP_11; __SlotChannel[3] = @Slot1.DP_7; __SlotChannel[4] = @Slot4.DP_12; }
	}
	__Pin { __Name = RefPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_2; __SlotChannel[2] = @Slot3.DP_12; __SlotChannel[3] = @Slot4.DP_4; __SlotChannel[4] = @Slot4.DP_14; }
	}
	__Pin { __Name = RefPin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_3; __SlotChannel[2] = @Slot3.DP_13; __SlotChannel[3] = @Slot4.DP_5; __SlotChannel[4] = @Slot4.DP_15; }
	}
	__Pin { __Name = RefPin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_4; __SlotChannel[2] = @Slot3.DP_14; __SlotChannel[3] = @Slot1.DP_8; __SlotChannel[4] = @Slot0.DP_0; }
	}
	__Pin { __Name = RefPin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_5; __SlotChannel[2] = @Slot3.DP_15; __SlotChannel[3] = @Slot1.DP_9; __SlotChannel[4] = @Slot0.DP_1; }
	}
	__Pin { __Name = RefPin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_6; __SlotChannel[2] = @Slot3.DP_0; __SlotChannel[3] = @Slot1.DP_10; __SlotChannel[4] = @Slot0.DP_2; }
	}
	__Pin { __Name = RefPin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_7; __SlotChannel[2] = @Slot3.DP_1; __SlotChannel[3] = @Slot1.DP_12; __SlotChannel[4] = @Slot0.DP_3; }
	}
	__Pin { __Name = RefPin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_8; __SlotChannel[2] = @Slot3.DP_2; __SlotChannel[3] = @Slot1.DP_13; __SlotChannel[4] = @Slot0.DP_4; }
	}
	__Pin { __Name = RefPin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FXHV" }; __SlotChannel[1] = @Slot2.DP_9; __SlotChannel[2] = @Slot3.DP_3; __SlotChannel[3] = @Slot1.DP_15; __SlotChannel[4] = @Slot0.DP_5; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup PG_1Pin {
	__Group = __Expression { __String = "Pin1"; }
}
__PinGroup PG_2Pins {
	__Group = __Expression { __String = "Pin2+Pin3"; }
}
__PinGroup PG_4Pins {
	__Group = __Expression { __String = "Pin5+Pin7+Pin4+Pin8"; }
}
__PinGroup PG_8Pins {
	__Group = __Expression { __String = "Pin5+Pin7+Pin6+Pin8+Pin4+Pin2+Pin3+Pin1"; }
}
__PinGroup PG_Ref_8Pins {
	__Group = __Expression { __String = "RefPin5+RefPin7+RefPin6+RefPin8+RefPin4+RefPin2+RefPin3+RefPin1"; }
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}


