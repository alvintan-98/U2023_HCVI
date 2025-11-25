Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType diag_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard a1 {
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_1; __SlotChannel[2] = Slot1.DP_2; __SlotChannel[3] = Slot1.DP_3; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_5; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_6; __SlotChannel[2] = Slot1.DP_7; __SlotChannel[3] = Slot1.DP_8; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_10; }
	}
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_11; __SlotChannel[2] = Slot1.DP_12; __SlotChannel[3] = Slot1.DP_13; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_15; }
	}
	__Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_16; __SlotChannel[2] = Slot1.DP_17; __SlotChannel[3] = Slot1.DP_18; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_20; }
	}
	__SlotChannelCal Slot1.DP_1 = __Expression { __String = "1.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_2 = __Expression { __String = "2.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_3 = __Expression { __String = "3.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_4 = __Expression { __String = "4.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_5 = __Expression { __String = "5.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_6 = __Expression { __String = "6.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_7 = __Expression { __String = "7.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_8 = __Expression { __String = "8.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_9 = __Expression { __String = "9.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_10 = __Expression { __String = "1.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_11 = __Expression { __String = "1.1nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_12 = __Expression { __String = "1.2nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_13 = __Expression { __String = "1.3nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_14 = __Expression { __String = "1.4nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_15 = __Expression { __String = "1.5nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_16 = __Expression { __String = "1.6nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_17 = __Expression { __String = "1.7nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_18 = __Expression { __String = "1.8nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_19 = __Expression { __String = "1.9nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_20 = __Expression { __String = "2.0nS"; __Type = s; }
	__MaxSite = 5;
}
__AdapterBoard a2 {
	__Pin { __Name = pin5; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_1; __SlotChannel[2] = Slot1.DP_2; __SlotChannel[3] = Slot1.DP_3; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_5; }
	}
	__Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_6; __SlotChannel[2] = Slot1.DP_7; __SlotChannel[3] = Slot1.DP_8; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_10; }
	}
	__Pin { __Name = pin3; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_11; __SlotChannel[2] = Slot1.DP_12; __SlotChannel[3] = Slot1.DP_13; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_15; }
	}
	__Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_16; __SlotChannel[2] = Slot1.DP_17; __SlotChannel[3] = Slot1.DP_18; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_20; }
	}
	__Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_21; __SlotChannel[2] = Slot1.DP_22; __SlotChannel[3] = Slot1.DP_23; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_25; }
	}
	__SlotChannelCal Slot1.DP_1 = __Expression { __String = "1.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_2 = __Expression { __String = "2.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_3 = __Expression { __String = "3.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_4 = __Expression { __String = "4.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_5 = __Expression { __String = "5.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_6 = __Expression { __String = "6.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_7 = __Expression { __String = "7.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_8 = __Expression { __String = "8.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_9 = __Expression { __String = "9.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_10 = __Expression { __String = "1.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_11 = __Expression { __String = "1.1nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_12 = __Expression { __String = "1.2nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_13 = __Expression { __String = "1.3nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_14 = __Expression { __String = "1.4nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_15 = __Expression { __String = "1.5nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_16 = __Expression { __String = "1.6nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_17 = __Expression { __String = "1.7nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_18 = __Expression { __String = "1.8nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_19 = __Expression { __String = "1.9nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_20 = __Expression { __String = "2.0nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_21 = __Expression { __String = "0.6nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_22 = __Expression { __String = "0.7nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_23 = __Expression { __String = "0.8nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_24 = __Expression { __String = "0.9nS"; __Type = s; }
	__SlotChannelCal Slot1.DP_25 = __Expression { __String = "0.0nS"; __Type = s; }
	__MaxSite = 5;
}
__PinGroup pin
{
        __Group = __Expression { __String = " pin1+pin2+pin3+pin4"; }
}
__PinGroup pins2
{
        __Group = __Expression { __String = " pin4+pin3+pin2+pin1"; }
}
__PinGroup pins3
{
        __Group = __Expression { __String = " pin5+pin4+pin3+pin2+pin1"; }
}

