Unison:SyntaxRevision7.000000;

__AdapterBoard Loadboard1 {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot002.DP_1; __SlotChannel[2] = Slot2.DP_033; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard Loadboard2 {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard LoadboardEdit {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard LoadboardHasMissingSite {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot3.DP_32; __SlotChannel[3] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot3.DP_33; __SlotChannel[3] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; __SlotChannel[3] = Slot4.VI_5; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 3;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard LoadboardHasNullPins {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard LoadboardHasAllNullPins {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}
__AdapterBoard LoadboardHasIncompatibleResourceTypes {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = serdesPin; 
		__Connection[0] { __Instrument { "DPIN96,HSIO" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot7.TX_1_P; }
	}
	__MaxSite = 2;
}

__AdapterBoard LoadboardHasIncorrectResourceType {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = cbitPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
	}
	__Pin { __Name = P3; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = tmuPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; }
	}
	__Pin { __Name = P4; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = serdesPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard LoadboardHasMissingPinType {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nonesuchPinType; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__MaxSite = 2;
}


__AdapterBoard SamePinTwice {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
}

__AdapterBoard PackagePinTestLoadboard {
	__Pin { __Name = P0; __Ppid = "Ppid0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "Ppid1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "Ppid2"; __XCoord = (2,0); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "Ppid3"; __XCoord = (3,3); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard PinTestLoadboard {
	__Pin { __Name = P0; __Ppid = "Ppid0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "Ppid1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "Ppid2"; __XCoord = (2,0); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16,VIS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "Ppid3"; __XCoord = (3,3); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard LoadboardTestLoadboard {
	__Pin { __Name = P0; __Ppid = "Ppid0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "Ppid1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "Ppid2"; __XCoord = (2,0); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "Ppid3"; __XCoord = (3,3); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard TsChContainerTestsLoadboard {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
	}
	__Pin { __Name = P3; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; }
	}
	__Pin { __Name = P4; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard ConnectionContainerTestsLoadboard {
	__Pin { __Name = P0; __Ppid = "Ppid0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "Ppid1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "Ppid2"; __XCoord = (2,0); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "Ppid3"; __XCoord = (3,3); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard Loadboard1_4Sites_2Load { 
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot20.DP_32;}
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot20.DP_33;}
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; __SlotChannel[3] = Slot22.VI_2; __SlotChannel[4] = Slot22.VI_4;}
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 4;
}
__AdapterBoard Loadboard1_2Sites { 
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}
__AdapterBoard Loadboard1_4Sites { 
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_16; __SlotChannel[3] = Slot2.DP_32; __SlotChannel[4] = Slot2.DP_48;}
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_17; __SlotChannel[3] = Slot2.DP_33; __SlotChannel[4] = Slot2.DP_49;}
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; __SlotChannel[3] = Slot4.VI_6; __SlotChannel[4] = Slot4.VI_8;}
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 4;
}

__AdapterBoard Loadboard1_P1DPS {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_6; __SlotChannel[2] = Slot4.VI_8; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}

__AdapterBoard NullLoadboard_4Sites {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
		__Connection[0] { }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = nullPin; 
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = nullPin; 
	}
	__MaxSite = 4;
}

__AdapterBoard LoadboardViolatesMaxSite {
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" };
__SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_2; __SlotChannel[3] = @Slot0.VI_3; __SlotChannel[4] = @Slot0.VI_4; __SlotChannel[5] = @Slot0.VI_5; __SlotChannel[6] = @Slot0.VI_6; __SlotChannel[7] = @Slot0.VI_7; __SlotChannel[8] = @Slot0.VI_8; __SlotChannel[9] = @Slot0.VI_9; __SlotChannel[10] = @Slot0.VI_10; __SlotChannel[11] = @Slot0.VI_11; __SlotChannel[12] = @Slot0.VI_12; __SlotChannel[13] = @Slot0.VI_13; __SlotChannel[14] = @Slot0.VI_14; __SlotChannel[15] = @Slot0.VI_15; __SlotChannel[16] = @Slot0.VI_16; __SlotChannel[17] = @Slot1.VI_1; __SlotChannel[18] = @Slot1.VI_2; __SlotChannel[19] = @Slot1.VI_3; __SlotChannel[20] = @Slot1.VI_4; __SlotChannel[21] = @Slot1.VI_5; __SlotChannel[22] = @Slot1.VI_6; __SlotChannel[23] = @Slot1.VI_7; __SlotChannel[24] = @Slot1.VI_8; __SlotChannel[25] = @Slot1.VI_9; __SlotChannel[26] = @Slot1.VI_10; __SlotChannel[27] = @Slot1.VI_11; __SlotChannel[28] = @Slot1.VI_12; __SlotChannel[29] = @Slot1.VI_13; __SlotChannel[30] = @Slot1.VI_14; __SlotChannel[31] = @Slot1.VI_15; __SlotChannel[32] = @Slot1.VI_16; __SlotChannel[33] = @Slot2.VI_1; __SlotChannel[34] = @Slot2.VI_2; __SlotChannel[35] = @Slot2.VI_3; __SlotChannel[36] = @Slot2.VI_4; __SlotChannel[37] = @Slot2.VI_5; __SlotChannel[38] = @Slot2.VI_6; __SlotChannel[39] = @Slot2.VI_7; __SlotChannel[40] = @Slot2.VI_8; __SlotChannel[41] = @Slot2.VI_9; __SlotChannel[42] = @Slot2.VI_10; __SlotChannel[43] = @Slot2.VI_11; __SlotChannel[44] = @Slot2.VI_12; __SlotChannel[45] = @Slot2.VI_13; __SlotChannel[46] = @Slot2.VI_14; __SlotChannel[47] = @Slot2.VI_15; __SlotChannel[48] = @Slot2.VI_16; __SlotChannel[49] = @Slot3.VI_1; __SlotChannel[50] = @Slot3.VI_2; __SlotChannel[51] = @Slot3.VI_3; __SlotChannel[52] = @Slot3.VI_4; __SlotChannel[53] = @Slot3.VI_5; __SlotChannel[54] = @Slot3.VI_6; __SlotChannel[55] = @Slot3.VI_7; __SlotChannel[56] = @Slot3.VI_8; __SlotChannel[57] = @Slot3.VI_9; __SlotChannel[58] = @Slot3.VI_10; __SlotChannel[59] = @Slot3.VI_11; __SlotChannel[60] = @Slot3.VI_12; __SlotChannel[61] = @Slot3.VI_13; __SlotChannel[62] = @Slot3.VI_14; __SlotChannel[63] = @Slot3.VI_15; __SlotChannel[64] = @Slot3.VI_16; __SlotChannel[65] = @Slot4.VI_1; __SlotChannel[66] = @Slot4.VI_2; __SlotChannel[67] = @Slot4.VI_3; __SlotChannel[68] = @Slot4.VI_4; __SlotChannel[69] = @Slot4.VI_5; __SlotChannel[70] = @Slot4.VI_6; __SlotChannel[71] = @Slot4.VI_7; __SlotChannel[72] = @Slot4.VI_8; __SlotChannel[73] = @Slot4.VI_9; __SlotChannel[74] = @Slot4.VI_10; __SlotChannel[75] = @Slot4.VI_11; __SlotChannel[76] = @Slot4.VI_12; __SlotChannel[77] = @Slot4.VI_13; __SlotChannel[78] = @Slot4.VI_14; __SlotChannel[79] = @Slot4.VI_15; __SlotChannel[80] = @Slot4.VI_16; __SlotChannel[81] = @Slot5.VI_1; __SlotChannel[82] = @Slot5.VI_2; __SlotChannel[83] = @Slot5.VI_3; __SlotChannel[84] = @Slot5.VI_4; __SlotChannel[85] = @Slot5.VI_5; __SlotChannel[86] = @Slot5.VI_6; __SlotChannel[87] = @Slot5.VI_7; __SlotChannel[88] = @Slot5.VI_8; __SlotChannel[89] = @Slot5.VI_9; __SlotChannel[90] = @Slot5.VI_10; __SlotChannel[91] = @Slot5.VI_11; __SlotChannel[92] = @Slot5.VI_12; __SlotChannel[93] = @Slot5.VI_13; __SlotChannel[94] = @Slot5.VI_14; __SlotChannel[95] = @Slot5.VI_15; __SlotChannel[96] = @Slot5.VI_16; __SlotChannel[97] = @Slot6.VI_1; __SlotChannel[98] = @Slot6.VI_2; __SlotChannel[99] = @Slot6.VI_3; __SlotChannel[100] = @Slot6.VI_4; __SlotChannel[101] = @Slot6.VI_5; __SlotChannel[102] = @Slot6.VI_6; __SlotChannel[103] = @Slot6.VI_7; __SlotChannel[104] = @Slot6.VI_8; __SlotChannel[105] = @Slot6.VI_9; __SlotChannel[106] = @Slot6.VI_10; __SlotChannel[107] = @Slot6.VI_11; __SlotChannel[108] = @Slot6.VI_12; __SlotChannel[109] = @Slot6.VI_13; __SlotChannel[110] = @Slot6.VI_14; __SlotChannel[111] = @Slot6.VI_15; __SlotChannel[112] = @Slot6.VI_16; __SlotChannel[113] = @Slot7.VI_1; __SlotChannel[114] = @Slot7.VI_2; __SlotChannel[115] = @Slot7.VI_3; __SlotChannel[116] = @Slot7.VI_4; __SlotChannel[117] = @Slot7.VI_5; __SlotChannel[118] = @Slot7.VI_6; __SlotChannel[119] = @Slot7.VI_7; __SlotChannel
[120] = @Slot7.VI_8; __SlotChannel[121] = @Slot7.VI_9; __SlotChannel[122] = @Slot7.VI_10; __SlotChannel[123] = @Slot7.VI_11; __SlotChannel[124] = @Slot7.VI_12; __SlotChannel[125] = @Slot7.VI_13; __SlotChannel[126] = @Slot7.VI_14; __SlotChannel[127] = @Slot7.VI_15; __SlotChannel[128] = @Slot7.VI_16; __SlotChannel[129] = @Slot8.VI_1; __SlotChannel[130] = @Slot8.VI_2; __SlotChannel[131] = @Slot8.VI_3; __SlotChannel[132] = @Slot8.VI_4; __SlotChannel[133] = @Slot8.VI_5; __SlotChannel[134] = @Slot8.VI_6; __SlotChannel[135] = @Slot8.VI_7; __SlotChannel[136] = @Slot8.VI_8; __SlotChannel[137] = @Slot8.VI_9; __SlotChannel[138] = @Slot8.VI_10; __SlotChannel[139] = @Slot8.VI_11; __SlotChannel[140] = @Slot8.VI_12; __SlotChannel[141] = @Slot8.VI_13; __SlotChannel[142] = @Slot8.VI_14; __SlotChannel[143] = @Slot8.VI_15; __SlotChannel[144] = @Slot8.VI_16; __SlotChannel[145] = @Slot9.VI_1; __SlotChannel[146] = @Slot9.VI_2; __SlotChannel[147] = @Slot9.VI_3; __SlotChannel[148] = @Slot9.VI_4; __SlotChannel[149] = @Slot9.VI_5; __SlotChannel[150] = @Slot9.VI_6; __SlotChannel[151] = @Slot9.VI_7; __SlotChannel[152] = @Slot9.VI_8; __SlotChannel[153] = @Slot9.VI_9; __SlotChannel[154] = @Slot9.VI_10; __SlotChannel[155] = @Slot9.VI_11; __SlotChannel[156] = @Slot9.VI_12; __SlotChannel[157] = @Slot9.VI_13; __SlotChannel[158] = @Slot9.VI_14; __SlotChannel[159] = @Slot9.VI_15; __SlotChannel[160] = @Slot9.VI_16; __SlotChannel[161] = @Slot10.VI_1; __SlotChannel[162] = @Slot10.VI_2; __SlotChannel[163] = @Slot10.VI_3; __SlotChannel[164] = @Slot10.VI_4; __SlotChannel[165] = @Slot10.VI_5; __SlotChannel[166] = @Slot10.VI_6; __SlotChannel[167] = @Slot10.VI_7; __SlotChannel[168] = @Slot10.VI_8; __SlotChannel[169] = @Slot10.VI_9; __SlotChannel[170] = @Slot10.VI_10; __SlotChannel[171] = @Slot10.VI_11; __SlotChannel[172] = @Slot10.VI_12; __SlotChannel[173] = @Slot10.VI_13; __SlotChannel[174] = @Slot10.VI_14; __SlotChannel[175] = @Slot10.VI_15; __SlotChannel[176] = @Slot10.VI_16; __SlotChannel[177] = @Slot11.VI_1; __SlotChannel[178] = @Slot11.VI_2; __SlotChannel[179] = @Slot11.VI_3; __SlotChannel[180] = @Slot11.VI_4; __SlotChannel[181] = @Slot11.VI_5; __SlotChannel[182] = @Slot11.VI_6; __SlotChannel[183] = @Slot11.VI_7; __SlotChannel[184] = @Slot11.VI_8; __SlotChannel[185] = @Slot11.VI_9; __SlotChannel[186] = @Slot11.VI_10; __SlotChannel[187] = @Slot11.VI_11; __SlotChannel[188] = @Slot11.VI_12; __SlotChannel[189] = @Slot11.VI_13; __SlotChannel[190] = @Slot11.VI_14; __SlotChannel[191] = @Slot11.VI_15; __SlotChannel[192] = @Slot11.VI_16; __SlotChannel[193] = @Slot12.VI_1; __SlotChannel[194] = @Slot12.VI_2; __SlotChannel[195] = @Slot12.VI_3; __SlotChannel[196] = @Slot12.VI_4; __SlotChannel[197] = @Slot12.VI_5; __SlotChannel[198] = @Slot12.VI_6; __SlotChannel[199] = @Slot12.VI_7; __SlotChannel[200] = @Slot12.VI_8; __SlotChannel[201] = @Slot12.VI_9; __SlotChannel[202] = @Slot12.VI_10; __SlotChannel[203] = @Slot12.VI_11; __SlotChannel[204] = @Slot12.VI_12; __SlotChannel[205] = @Slot12.VI_13; __SlotChannel[206] = @Slot12.VI_14; __SlotChannel[207] = @Slot12.VI_15; __SlotChannel[208] = @Slot12.VI_16; __SlotChannel[209] = @Slot13.VI_1; __SlotChannel[210] = @Slot13.VI_2; __SlotChannel[211] = @Slot13.VI_3; __SlotChannel[212] = @Slot13.VI_4; __SlotChannel[213] = @Slot13.VI_5; __SlotChannel[214] = @Slot13.VI_6; __SlotChannel[215] = @Slot13.VI_7; __SlotChannel[216] = @Slot13.VI_8; __SlotChannel[217] = @Slot13.VI_9; __SlotChannel[218] = @Slot13.VI_10; __SlotChannel[219] = @Slot13.VI_11; __SlotChannel[220] = @Slot13.VI_12; __SlotChannel[221] = @Slot13.VI_13; __SlotChannel[222] = @Slot13.VI_14; __SlotChannel[223] = @Slot13.VI_15; __SlotChannel[224] = @Slot13.VI_16; __SlotChannel[225] = @Slot14.VI_1; __SlotChannel[226] = @Slot14.VI_2; __SlotChannel[227] = @Slot14.VI_3; __SlotChannel[228] = @Slot14.VI_4; __SlotChannel[229] = @Slot14.VI_5; __SlotChannel[230] = @Slot14.VI_6; __SlotChannel[231] = @Slot14.VI_7; __SlotChannel[232] = @Slot14.VI_8; __SlotChannel[233] = @Slot14.VI_9; __SlotChannel[234] = @Slot14.VI_10; __SlotChannel[235] = @Slot14.VI_11; __SlotChannel[236] = @Slot14.VI_12; __SlotChannel[237] = @Slot14.VI_13; __SlotChannel[238] = @Slot14.VI_14; __SlotChannel[239] = @Slot14.VI_15; __SlotChannel[240] = @Slot14.VI_16; __SlotChannel[241] = @Slot15.VI_1; __SlotChannel[242] = @Slot15.VI_2; __SlotChannel[243] = @Slot15.VI_3; __SlotChannel[244] = @Slot15.VI_4; __SlotChannel[245] = @Slot15.VI_5; __SlotChannel[246] = @Slot15.VI_6; __SlotChannel[247] = @Slot15.VI_7; __SlotChannel[248] = @Slot15.VI_8; __SlotChannel[249] = @Slot15.VI_9; __SlotChannel[250] = @Slot15.VI_10; __SlotChannel[251] = @Slot15.VI_11; __SlotChannel[252] = @Slot15.VI_12; __SlotChannel[253] = @Slot15.VI_13; __SlotChannel[254] = @Slot15.VI_14; __SlotChannel[255] = @Slot15.VI_15; __SlotChannel[256] = @Slot15.VI_16; __SlotChannel[257] = @Slot16.VI_1; __SlotChannel[258] = @Slot16.VI_2; __SlotChannel[259] = @Slot16.VI_3; __SlotChannel[260] = @Slot16.VI_4; __SlotChannel[261] = @Slot16.VI_5; __SlotChannel[262] = @Slot16.VI_6; __SlotChannel[263] = @Slot16.VI_7; __SlotChannel[264] = @Slot16.VI_8; __SlotChannel[265] = @Slot16.VI_9; __SlotChannel[266] = @Slot16.VI_10; __SlotChannel[267] = @Slot16.VI_11; __SlotChannel[268] = @Slot16.VI_12; __SlotChannel[269] = @Slot16.VI_13; __SlotChannel[270] = @Slot16.VI_14; __SlotChannel[271] = @Slot16.VI_15; __SlotChannel[272] = @Slot16.VI_16;
		 }
	}
	__MaxSite = 272;
	__SyncToConfig = __True;
}

__AdapterBoard LoadboardHasMissingResources {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot12.DP_32; }
	}
	__MaxSite = 2;
}

__PinType digPin {
    __Type = DigitalPin;
}
__PinType analogPin {
    __Type = DSPPin;
    __Direction = Input;
}
__PinType resourcePin {
    __Type = ResourcePin;
}
__PinType powerPin {
    __Type = VIPin;
}
__PinType cbitPin {
    __Type = CBitPin;
}
__PinType nullPin {
    __Type = NullPin;
}
__PinType serdesPin {
    __Type = SerDesPin;
    __Direction = Input;
}
__PinType rfPortPin {
    __Type = RFPin;
    __Direction = Input;
}
__PinType tmuPin {
    __Type = TMUPin;
}
