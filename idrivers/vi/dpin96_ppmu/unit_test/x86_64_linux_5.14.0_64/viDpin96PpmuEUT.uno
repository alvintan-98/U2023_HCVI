Unison:SyntaxRevision6.310000;

__PinType my_pt {
__Type = DigitalPin;
    __Mux = __False;
}

__PinType vi_pt {
__Type = VIPin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_44; }}
	__Pin { __Name = pin20; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_37; __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_45; }}
	__Pin { __Name = pin30; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_46; }}
	__Pin { __Name = pin40; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_39; __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_47; }}
	// this pair of construct works.  3 of the 4 channels for these two pins are shared.  There are no "siteless" channels created since no channel occurs in more than one site
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_52; __SlotChannel[2] = @Slot0.DP_84; __SlotChannel[3] = @Slot0.DP_0; __SlotChannel[4] = @Slot0.DP_1; }}
	__Pin { __Name = pin12; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_52; __SlotChannel[2] = @Slot0.DP_83; __SlotChannel[3] = @Slot0.DP_0; __SlotChannel[4] = @Slot0.DP_1; }}
	__Pin { __Name = pin21; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_53; __SlotChannel[2] = @Slot0.DP_85; __SlotChannel[3] = @Slot0.DP_2; __SlotChannel[4] = @Slot0.DP_3; }}
	__Pin { __Name = pin31; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_54; __SlotChannel[2] = @Slot0.DP_86; __SlotChannel[3] = @Slot0.DP_8; __SlotChannel[4] = @Slot0.DP_9; }}
	/*  this construct fails, because if sites 3 and 4 are disabled, channel 8 will still be in the list of active channels resulting in the DPIN96 expecting to measure 3 channels and the utl_IPinML only containing 2 channels
	__Pin { __Name = pin31;     __XCoord = (200,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __TesterChannel[1] = @54;  __TesterChannel[2] = @86;   __TesterChannel[3] = @8; __TesterChannel[4] = @8;  }}
*/
	__Pin { __Name = pin41; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_55; __SlotChannel[2] = @Slot0.DP_87; __SlotChannel[3] = @Slot0.DP_11; __SlotChannel[4] = @Slot0.DP_12; }}
	// this pair of constructs works.  no channel occurs on more than one site.
	__Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_29; __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_40; }}
	__Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_29; __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_40; }}
	__Pin { __Name = pin7; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_25; __SlotChannel[2] = @Slot1.DP_30; __SlotChannel[3] = @Slot1.DP_74; __SlotChannel[4] = @Slot1.DP_75; }}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; __SlotChannel[3] = @Slot1.DP_76; __SlotChannel[4] = @Slot1.DP_77; }}
	__Pin { __Name = sameChan1; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_10; __SlotChannel[3] = @Slot0.DP_10; __SlotChannel[4] = @Slot0.DP_10; }}
	/* this construct fails, because if sites 3 and 4 are disabled, channel 20 will still be in the list of active channels resulting in the DPIN96 expecting to measure 2 channels and the utl_IPinML only containing 1 channel
	__Pin { __Name = sameChan1; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __TesterChannel[1] = @10;  __TesterChannel[2] = @10;   __TesterChannel[3] = @20; __TesterChannel[4] = @20;  }}
*/
	__Pin { __Name = sameChan2; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_10; __SlotChannel[3] = @Slot1.DP_10; __SlotChannel[4] = @Slot1.DP_10; }}
	__Pin { __Name = sameChan3; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_10; __SlotChannel[3] = @Slot1.DP_10; __SlotChannel[4] = @Slot1.DP_10; }}
	__Pin { __Name = sameChan4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_10; __SlotChannel[3] = @Slot1.DP_10; __SlotChannel[4] = @Slot1.DP_10; }}
	/* this construct fails, because if sites 3 and 4 are disabled, channel 20 will still be in the list of active channels resulting in the DPIN96 expecting to measure 2 channels and the utl_IPinML only containing 1 channel
	__Pin { __Name = sameChan4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __TesterChannel[1] = @106; __TesterChannel[2] = @106;  __TesterChannel[3] = @107; __TesterChannel[4] = @107;  }}
*/
	__Pin { __Name = PwrPin1; __XCoord = (0,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__AdapterBoard my_lb_old {
	__Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; }
	}
	__Pin { __Name = pin20; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_37; }
	}
	__Pin { __Name = pin30; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; }
	}
	__Pin { __Name = pin40; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_39; }
	}
	__Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_52; __SlotChannel[2] = @Slot0.DP_84; }
	}
	__Pin { __Name = pin21; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_53; __SlotChannel[2] = @Slot0.DP_85; }
	}
	__Pin { __Name = pin31; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_54; __SlotChannel[2] = @Slot0.DP_86; }
	}
	__Pin { __Name = pin41; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_55; __SlotChannel[2] = @Slot0.DP_87; }
	}
	__Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_29; }
	}
	__Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_29; }
	}
	__Pin { __Name = pin7; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_25; __SlotChannel[2] = @Slot1.DP_30; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__Pin { __Name = sameChan1; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_10; }
	}
	__Pin { __Name = sameChan2; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_10; }
	}
	__Pin { __Name = sameChan3; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_10; }
	}
	__Pin { __Name = PwrPin1; __XCoord = (0,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup grp_twobds {
	__Group = __Expression { __String = "pin21+pin7"; }
}
__PinGroup grp_4_7K {
	__Group = __Expression { __String = "pin10+pin11"; }
}
__PinGroup grp_56_2K {
	__Group = __Expression { __String = "pin20+pin21"; }
}
__PinGroup grp_sameChans {
	__Group = __Expression { __String = "sameChan1+sameChan2"; }
}
__PinGroup grp_324 {
	__Group = __Expression { __String = "pin30+pin31"; }
}
__PinGroup grp_750K {
	__Group = __Expression { __String = "pin40+pin41"; }
}

__PinGroup pinGroup32 {
	__Group = __Expression { __String = "pin10+pin20+pin30+pin40+pin11+pin21+pin31+pin41"; }
}

__PinGroup pinGroup16 {
	__Group = __Expression { __String = "pin5"; }
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "pin10+pin20+pin30+pin40"; }
}

__PinGroup mixedGrp {
	__Group = __Expression { __String = "pin20+pin21+pin5"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "mixPin"; }
        __DestinationPins = __Expression { __String = "PwrPin1"; }
    }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
