Unison:SyntaxRevision7.000000;

__AdapterBoard NullLoadboard {
}

__AdapterBoard Loadboard1 {
	__Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
	}
	__Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
	}
	__Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__MaxSite = 2;
	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
	__SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}
__AdapterBoard MT6755_JADE_PinMap {
	__Pin { __Name = PAD_ANT_SEL0; __Ppid = "1"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_173; __SlotChannel[2] = Slot14.DP_99; __SlotChannel[3] = Slot11.DP_176; __SlotChannel[4] = Slot15.DP_87; }
	}
	__Pin { __Name = PAD_ANT_SEL1; __Ppid = "2"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_99; __SlotChannel[2] = Slot5.DP_94; __SlotChannel[3] = Slot11.DP_168; __SlotChannel[4] = Slot15.DP_96; }
	}
	__Pin { __Name = PAD_ANT_SEL2; __Ppid = "3"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_70; __SlotChannel[2] = Slot8.DP_115; __SlotChannel[3] = Slot11.DP_162; __SlotChannel[4] = Slot15.DP_81; }
	}
	__Pin { __Name = PAD_AUD_CLK_MOSI; __Ppid = "4"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_138; __SlotChannel[2] = Slot7.DP_138; __SlotChannel[3] = Slot8.DP_158; __SlotChannel[4] = Slot4.DP_97; }
	}
	__Pin { __Name = PAD_AUD_DAT_MISO; __Ppid = "5"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_110; __SlotChannel[2] = Slot9.DP_175; __SlotChannel[3] = Slot16.DP_122; __SlotChannel[4] = Slot6.DP_72; }
	}
	__Pin { __Name = PAD_AUD_DAT_MOSI; __Ppid = "6"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_167; __SlotChannel[2] = Slot16.DP_102; __SlotChannel[3] = Slot16.DP_86; __SlotChannel[4] = Slot6.DP_100; }
	}
	__Pin { __Name = PAD_AUXIN0; __Ppid = "7"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_109; __SlotChannel[2] = Slot4.DP_110; __SlotChannel[3] = Slot15.DP_190; __SlotChannel[4] = Slot8.DP_80; }
	}
	__Pin { __Name = PAD_AUXIN1; __Ppid = "8"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_161; __SlotChannel[2] = Slot4.DP_175; __SlotChannel[3] = Slot15.DP_182; __SlotChannel[4] = Slot8.DP_94; }
	}
	__Pin { __Name = PAD_AUXIN2; __Ppid = "9"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_175; __SlotChannel[2] = Slot4.DP_116; __SlotChannel[3] = Slot15.DP_176; __SlotChannel[4] = Slot8.DP_72; }
	}
	__Pin { __Name = PAD_AUXIN3; __Ppid = "10"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_115; __SlotChannel[2] = Slot4.DP_124; __SlotChannel[3] = Slot15.DP_189; __SlotChannel[4] = Slot8.DP_86; }
	}
	__Pin { __Name = PAD_AUXIN4; __Ppid = "11"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_101; __SlotChannel[2] = Slot4.DP_102; __SlotChannel[3] = Slot8.DP_120; __SlotChannel[4] = Slot8.DP_146; }
	}
	__Pin { __Name = PAD_BPI_ANT0; __Ppid = "12"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_154; __SlotChannel[2] = Slot8.DP_173; __SlotChannel[3] = Slot16.DP_167; __SlotChannel[4] = Slot6.DP_174; }
	}
	__Pin { __Name = PAD_BPI_ANT1; __Ppid = "13"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_148; __SlotChannel[2] = Slot8.DP_179; __SlotChannel[3] = Slot16.DP_161; __SlotChannel[4] = Slot6.DP_188; }
	}
	__Pin { __Name = PAD_BPI_ANT2; __Ppid = "14"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_162; __SlotChannel[2] = Slot12.DP_172; __SlotChannel[3] = Slot5.DP_183; __SlotChannel[4] = Slot6.DP_166; }
	}
	__Pin { __Name = PAD_BPI_ANT3; __Ppid = "15"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_168; __SlotChannel[2] = Slot12.DP_187; __SlotChannel[3] = Slot5.DP_177; __SlotChannel[4] = Slot6.DP_180; }
	}
	__Pin { __Name = PAD_BPI_BUS0; __Ppid = "16"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_169; __SlotChannel[2] = Slot13.DP_150; __SlotChannel[3] = Slot4.DP_155; __SlotChannel[4] = Slot15.DP_186; }
	}
	__Pin { __Name = PAD_BPI_BUS1; __Ppid = "17"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_168; __SlotChannel[2] = Slot13.DP_112; __SlotChannel[3] = Slot7.DP_97; __SlotChannel[4] = Slot15.DP_173; }
	}
	__Pin { __Name = PAD_BPI_BUS10; __Ppid = "18"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_182; __SlotChannel[2] = Slot6.DP_187; __SlotChannel[3] = Slot16.DP_81; __SlotChannel[4] = Slot16.DP_73; }
	}
	__Pin { __Name = PAD_BPI_BUS11; __Ppid = "19"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_176; __SlotChannel[2] = Slot6.DP_179; __SlotChannel[3] = Slot16.DP_87; __SlotChannel[4] = Slot16.DP_82; }
	}
	__Pin { __Name = PAD_BPI_BUS2; __Ppid = "20"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_73; __SlotChannel[2] = Slot13.DP_144; __SlotChannel[3] = Slot7.DP_73; __SlotChannel[4] = Slot15.DP_187; }
	}
	__Pin { __Name = PAD_BPI_BUS3; __Ppid = "21"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_190; __SlotChannel[2] = Slot14.DP_145; __SlotChannel[3] = Slot7.DP_87; __SlotChannel[4] = Slot15.DP_179; }
	}
	__Pin { __Name = PAD_BPI_BUS4; __Ppid = "22"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_181; __SlotChannel[2] = Slot11.DP_120; __SlotChannel[3] = Slot14.DP_180; __SlotChannel[4] = Slot12.DP_152; }
	}
	__Pin { __Name = PAD_BPI_BUS5; __Ppid = "23"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_189; __SlotChannel[2] = Slot11.DP_84; __SlotChannel[3] = Slot14.DP_188; __SlotChannel[4] = Slot12.DP_165; }
	}
	__Pin { __Name = PAD_BPI_BUS6; __Ppid = "24"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_168; __SlotChannel[2] = Slot8.DP_165; __SlotChannel[3] = Slot12.DP_115; __SlotChannel[4] = Slot14.DP_152; }
	}
	__Pin { __Name = PAD_BPI_BUS7; __Ppid = "25"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_182; __SlotChannel[2] = Slot8.DP_159; __SlotChannel[3] = Slot12.DP_123; __SlotChannel[4] = Slot14.DP_146; }
	}
	__Pin { __Name = PAD_BPI_BUS8; __Ppid = "26"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_176; __SlotChannel[2] = Slot12.DP_173; __SlotChannel[3] = Slot16.DP_147; __SlotChannel[4] = Slot14.DP_160; }
	}
	__Pin { __Name = PAD_BPI_BUS9; __Ppid = "27"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_162; __SlotChannel[2] = Slot12.DP_179; __SlotChannel[3] = Slot16.DP_153; __SlotChannel[4] = Slot14.DP_165; }
	}
	__Pin { __Name = PAD_RA0; __Ppid = "28"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_158; __SlotChannel[2] = Slot16.DP_150; __SlotChannel[3] = Slot7.DP_152; __SlotChannel[4] = Slot9.DP_75; }
	}
	__Pin { __Name = PAD_RA1; __Ppid = "29"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_145; __SlotChannel[2] = Slot5.DP_140; __SlotChannel[3] = Slot14.DP_106; __SlotChannel[4] = Slot6.DP_101; }
	}
	__Pin { __Name = PAD_RA2; __Ppid = "30"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_92; __SlotChannel[2] = Slot13.DP_163; __SlotChannel[3] = Slot7.DP_164; __SlotChannel[4] = Slot9.DP_83; }
	}
	__Pin { __Name = PAD_RA3; __Ppid = "31"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_151; __SlotChannel[2] = Slot5.DP_81; __SlotChannel[3] = Slot14.DP_112; __SlotChannel[4] = Slot6.DP_109; }
	}
	__Pin { __Name = PAD_RA4; __Ppid = "32"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_169; __SlotChannel[2] = Slot16.DP_144; __SlotChannel[3] = Slot7.DP_146; __SlotChannel[4] = Slot5.DP_148; }
	}
	__Pin { __Name = PAD_RA5; __Ppid = "33"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_85; __SlotChannel[2] = Slot11.DP_154; __SlotChannel[3] = Slot8.DP_112; __SlotChannel[4] = Slot13.DP_153; }
	}
	__Pin { __Name = PAD_RA6; __Ppid = "34"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_172; __SlotChannel[2] = Slot13.DP_177; __SlotChannel[3] = Slot4.DP_150; __SlotChannel[4] = Slot15.DP_152; }
	}
	__Pin { __Name = PAD_RA7; __Ppid = "35"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_164; __SlotChannel[2] = Slot13.DP_103; __SlotChannel[3] = Slot8.DP_106; __SlotChannel[4] = Slot13.DP_147; }
	}
	__Pin { __Name = PAD_RA8; __Ppid = "36"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_151; __SlotChannel[2] = Slot13.DP_97; __SlotChannel[3] = Slot7.DP_92; __SlotChannel[4] = Slot15.DP_165; }
	}
	__Pin { __Name = PAD_RA9; __Ppid = "37"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_150; __SlotChannel[2] = Slot13.DP_169; __SlotChannel[3] = Slot6.DP_144; __SlotChannel[4] = Slot5.DP_83; }
	}
	__Pin { __Name = PAD_CAM_CLK0; __Ppid = "38"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_107; __SlotChannel[2] = Slot5.DP_160; __SlotChannel[3] = Slot9.DP_169; __SlotChannel[4] = Slot14.DP_80; }
	}
	__Pin { __Name = PAD_CAM_CLK1; __Ppid = "39"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_113; __SlotChannel[2] = Slot5.DP_114; __SlotChannel[3] = Slot9.DP_163; __SlotChannel[4] = Slot14.DP_72; }
	}
	__Pin { __Name = PAD_CAM_PDN0; __Ppid = "40"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_92; __SlotChannel[2] = Slot5.DP_180; __SlotChannel[3] = Slot9.DP_147; __SlotChannel[4] = Slot14.DP_93; }
	}
	__Pin { __Name = PAD_CAM_PDN1; __Ppid = "41"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_150; __SlotChannel[2] = Slot12.DP_107; __SlotChannel[3] = Slot9.DP_153; __SlotChannel[4] = Slot14.DP_86; }
	}
	__Pin { __Name = PAD_CAM_RST0; __Ppid = "42"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_165; __SlotChannel[2] = Slot5.DP_174; __SlotChannel[3] = Slot4.DP_92; __SlotChannel[4] = Slot7.DP_155; }
	}
	__Pin { __Name = PAD_CAM_RST1; __Ppid = "43"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_144; __SlotChannel[2] = Slot5.DP_108; __SlotChannel[3] = Slot4.DP_70; __SlotChannel[4] = Slot7.DP_177; }
	}
	__Pin { __Name = PAD_CHD_DM_P0; __Ppid = "44"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_177; __SlotChannel[2] = Slot7.DP_117; __SlotChannel[3] = Slot16.DP_138; __SlotChannel[4] = Slot6.DP_152; }
	}
	__Pin { __Name = PAD_CHD_DP_P0; __Ppid = "45"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_149; __SlotChannel[2] = Slot7.DP_124; __SlotChannel[3] = Slot16.DP_143; __SlotChannel[4] = Slot6.DP_146; }
	}
	__Pin { __Name = PAD_RCKE; __Ppid = "46"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_84; __SlotChannel[2] = Slot16.DP_158; __SlotChannel[3] = Slot6.DP_150; __SlotChannel[4] = Slot5.DP_89; }
	}
	__Pin { __Name = PAD_RRAS_; __Ppid = "47"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_93; __SlotChannel[2] = Slot13.DP_183; __SlotChannel[3] = Slot7.DP_86; __SlotChannel[4] = Slot15.DP_159; }
	}
	__Pin { __Name = PAD_RCLK0_; __Ppid = "48"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_187; __SlotChannel[2] = Slot5.DP_87; __SlotChannel[3] = Slot14.DP_120; __SlotChannel[4] = Slot6.DP_88; }
	}
	__Pin { __Name = PAD_RCLK0; __Ppid = "49"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_188; __SlotChannel[2] = Slot5.DP_123; __SlotChannel[3] = Slot14.DP_178; __SlotChannel[4] = Slot6.DP_82; }
	}
	__Pin { __Name = PAD_RCS_; __Ppid = "50"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_150; __SlotChannel[2] = Slot13.DP_117; __SlotChannel[3] = Slot7.DP_158; __SlotChannel[4] = Slot5.DP_103; }
	}
	__Pin { __Name = PAD_RCS1_; __Ppid = "51"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_78; __SlotChannel[2] = Slot13.DP_111; __SlotChannel[3] = Slot14.DP_100; __SlotChannel[4] = Slot5.DP_97; }
	}
	__Pin { __Name = VDD_EMI_VREF; __Ppid = "52"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_143; __SlotChannel[2] = Slot7.DP_145; __SlotChannel[3] = Slot16.DP_112; __SlotChannel[4] = Slot2.DP_102; }
	}
	__Pin { __Name = PAD_DET_BPI0; __Ppid = "53"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_163; __SlotChannel[2] = Slot13.DP_78; __SlotChannel[3] = Slot8.DP_78; __SlotChannel[4] = Slot13.DP_152; }
	}
	__Pin { __Name = PAD_DET_BPI1; __Ppid = "54"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_95; __SlotChannel[2] = Slot11.DP_178; __SlotChannel[3] = Slot8.DP_70; __SlotChannel[4] = Slot13.DP_146; }
	}
	__Pin { __Name = PAD_DISP_PWM; __Ppid = "55"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_98; __SlotChannel[2] = Slot9.DP_172; __SlotChannel[3] = Slot8.DP_97; __SlotChannel[4] = Slot4.DP_117; }
	}
	__Pin { __Name = PAD_DPI_CK; __Ppid = "56"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_100; __SlotChannel[2] = Slot4.DP_108; __SlotChannel[3] = Slot8.DP_84; __SlotChannel[4] = Slot8.DP_160; }
	}
	__Pin { __Name = PAD_DPI_D0; __Ppid = "57"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_143; __SlotChannel[2] = Slot9.DP_138; __SlotChannel[3] = Slot6.DP_158; __SlotChannel[4] = Slot2.DP_164; }
	}
	__Pin { __Name = PAD_DPI_D1; __Ppid = "58"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_89; __SlotChannel[2] = Slot7.DP_84; __SlotChannel[3] = Slot8.DP_143; __SlotChannel[4] = Slot2.DP_150; }
	}
	__Pin { __Name = PAD_DPI_D10; __Ppid = "59"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_114; __SlotChannel[2] = Slot14.DP_182; __SlotChannel[3] = Slot9.DP_72; __SlotChannel[4] = Slot6.DP_86; }
	}
	__Pin { __Name = PAD_DPI_D11; __Ppid = "60"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_108; __SlotChannel[2] = Slot4.DP_122; __SlotChannel[3] = Slot15.DP_154; __SlotChannel[4] = Slot8.DP_114; }
	}
	__Pin { __Name = PAD_DPI_D2; __Ppid = "61"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_138; __SlotChannel[2] = Slot9.DP_106; __SlotChannel[3] = Slot8.DP_149; __SlotChannel[4] = Slot2.DP_158; }
	}
	__Pin { __Name = PAD_DPI_D3; __Ppid = "62"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_83; __SlotChannel[2] = Slot7.DP_70; __SlotChannel[3] = Slot8.DP_172; __SlotChannel[4] = Slot2.DP_144; }
	}
	__Pin { __Name = PAD_DPI_D4; __Ppid = "63"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_70; __SlotChannel[2] = Slot9.DP_144; __SlotChannel[3] = Slot8.DP_117; __SlotChannel[4] = Slot2.DP_178; }
	}
	__Pin { __Name = PAD_DPI_D5; __Ppid = "64"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_78; __SlotChannel[2] = Slot9.DP_120; __SlotChannel[3] = Slot8.DP_125; __SlotChannel[4] = Slot2.DP_172; }
	}
	__Pin { __Name = PAD_DPI_D6; __Ppid = "65"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_96; __SlotChannel[2] = Slot9.DP_115; __SlotChannel[3] = Slot11.DP_102; __SlotChannel[4] = Slot13.DP_158; }
	}
	__Pin { __Name = PAD_DPI_D7; __Ppid = "66"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_102; __SlotChannel[2] = Slot9.DP_109; __SlotChannel[3] = Slot11.DP_110; __SlotChannel[4] = Slot11.DP_72; }
	}
	__Pin { __Name = PAD_DPI_D8; __Ppid = "67"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_181; __SlotChannel[2] = Slot9.DP_101; __SlotChannel[3] = Slot11.DP_96; __SlotChannel[4] = Slot13.DP_164; }
	}
	__Pin { __Name = PAD_DPI_D9; __Ppid = "68"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_88; __SlotChannel[2] = Slot16.DP_175; __SlotChannel[3] = Slot11.DP_116; __SlotChannel[4] = Slot6.DP_94; }
	}
	__Pin { __Name = PAD_DPI_DE; __Ppid = "69"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_94; __SlotChannel[2] = Slot4.DP_100; __SlotChannel[3] = Slot15.DP_168; __SlotChannel[4] = Slot8.DP_100; }
	}
	__Pin { __Name = PAD_DPI_HSYNC; __Ppid = "70"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_166; __SlotChannel[2] = Slot4.DP_145; __SlotChannel[3] = Slot15.DP_148; __SlotChannel[4] = Slot8.DP_122; }
	}
	__Pin { __Name = PAD_DPI_VSYNC; __Ppid = "71"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_160; __SlotChannel[2] = Slot4.DP_114; __SlotChannel[3] = Slot15.DP_162; __SlotChannel[4] = Slot8.DP_108; }
	}
	__Pin { __Name = PAD_RDQ0; __Ppid = "72"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_113; __SlotChannel[2] = Slot8.DP_107; __SlotChannel[3] = Slot4.DP_144; __SlotChannel[4] = Slot5.DP_149; }
	}
	__Pin { __Name = PAD_RDQ2; __Ppid = "73"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_89; __SlotChannel[2] = Slot5.DP_115; __SlotChannel[3] = Slot6.DP_75; __SlotChannel[4] = Slot5.DP_155; }
	}
	__Pin { __Name = PAD_RDQ12; __Ppid = "74"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_166; __SlotChannel[2] = Slot7.DP_166; __SlotChannel[3] = Slot5.DP_112; __SlotChannel[4] = Slot12.DP_86; }
	}
	__Pin { __Name = PAD_RDQ10; __Ppid = "75"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_116; __SlotChannel[2] = Slot5.DP_95; __SlotChannel[3] = Slot9.DP_146; __SlotChannel[4] = Slot14.DP_95; }
	}
	__Pin { __Name = PAD_RDQ11; __Ppid = "76"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_162; __SlotChannel[2] = Slot5.DP_161; __SlotChannel[3] = Slot4.DP_120; __SlotChannel[4] = Slot7.DP_178; }
	}
	__Pin { __Name = PAD_RDQ15; __Ppid = "77"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_93; __SlotChannel[2] = Slot7.DP_114; __SlotChannel[3] = Slot5.DP_98; __SlotChannel[4] = Slot12.DP_80; }
	}
	__Pin { __Name = PAD_RDQ14; __Ppid = "78"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_163; __SlotChannel[2] = Slot5.DP_101; __SlotChannel[3] = Slot4.DP_112; __SlotChannel[4] = Slot7.DP_172; }
	}
	__Pin { __Name = PAD_RDQ13; __Ppid = "79"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_160; __SlotChannel[2] = Slot7.DP_160; __SlotChannel[3] = Slot5.DP_106; __SlotChannel[4] = Slot12.DP_72; }
	}
	__Pin { __Name = PAD_RDQ23; __Ppid = "80"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_188; __SlotChannel[2] = Slot7.DP_143; __SlotChannel[3] = Slot16.DP_79; __SlotChannel[4] = Slot6.DP_161; }
	}
	__Pin { __Name = PAD_RDQ16; __Ppid = "81"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_75; __SlotChannel[2] = Slot8.DP_121; __SlotChannel[3] = Slot11.DP_173; __SlotChannel[4] = Slot15.DP_103; }
	}
	__Pin { __Name = PAD_RDQ17; __Ppid = "82"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_123; __SlotChannel[2] = Slot5.DP_82; __SlotChannel[3] = Slot16.DP_84; __SlotChannel[4] = Slot6.DP_148; }
	}
	__Pin { __Name = PAD_RDQ19; __Ppid = "83"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_96; __SlotChannel[2] = Slot5.DP_109; __SlotChannel[3] = Slot11.DP_179; __SlotChannel[4] = Slot15.DP_111; }
	}
	__Pin { __Name = PAD_RDQ1; __Ppid = "84"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_155; __SlotChannel[2] = Slot5.DP_175; __SlotChannel[3] = Slot6.DP_89; __SlotChannel[4] = Slot5.DP_154; }
	}
	__Pin { __Name = PAD_RDQ20; __Ppid = "85"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_187; __SlotChannel[2] = Slot5.DP_74; __SlotChannel[3] = Slot16.DP_78; __SlotChannel[4] = Slot6.DP_162; }
	}
	__Pin { __Name = PAD_RDQ18; __Ppid = "86"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_125; __SlotChannel[2] = Slot5.DP_141; __SlotChannel[3] = Slot14.DP_98; __SlotChannel[4] = Slot6.DP_96; }
	}
	__Pin { __Name = PAD_RDQ22; __Ppid = "87"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_102; __SlotChannel[2] = Slot12.DP_102; __SlotChannel[3] = Slot11.DP_165; __SlotChannel[4] = Slot9.DP_89; }
	}
	__Pin { __Name = PAD_RDQ21; __Ppid = "88"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_190; __SlotChannel[2] = Slot5.DP_73; __SlotChannel[3] = Slot16.DP_85; __SlotChannel[4] = Slot6.DP_154; }
	}
	__Pin { __Name = PAD_RDQ24; __Ppid = "89"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_182; __SlotChannel[2] = Slot14.DP_116; __SlotChannel[3] = Slot11.DP_159; __SlotChannel[4] = Slot15.DP_117; }
	}
	__Pin { __Name = PAD_RDQ25; __Ppid = "90"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_176; __SlotChannel[2] = Slot14.DP_110; __SlotChannel[3] = Slot4.DP_106; __SlotChannel[4] = Slot7.DP_144; }
	}
	__Pin { __Name = PAD_RDQ28; __Ppid = "91"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_168; __SlotChannel[2] = Slot14.DP_102; __SlotChannel[3] = Slot4.DP_98; __SlotChannel[4] = Slot7.DP_150; }
	}
	__Pin { __Name = PAD_RDQ30; __Ppid = "92"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_86; __SlotChannel[2] = Slot6.DP_102; __SlotChannel[3] = Slot6.DP_97; __SlotChannel[4] = Slot15.DP_123; }
	}
	__Pin { __Name = PAD_RDQ27; __Ppid = "93"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_114; __SlotChannel[2] = Slot7.DP_100; __SlotChannel[3] = Slot13.DP_107; __SlotChannel[4] = Slot4.DP_87; }
	}
	__Pin { __Name = PAD_RDQ26; __Ppid = "94"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_140; __SlotChannel[2] = Slot7.DP_89; __SlotChannel[3] = Slot16.DP_71; __SlotChannel[4] = Slot2.DP_154; }
	}
	__Pin { __Name = PAD_RDQ4; __Ppid = "95"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_107; __SlotChannel[2] = Slot6.DP_113; __SlotChannel[3] = Slot13.DP_179; __SlotChannel[4] = Slot4.DP_152; }
	}
	__Pin { __Name = PAD_RDQ29; __Ppid = "96"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_94; __SlotChannel[2] = Slot7.DP_94; __SlotChannel[3] = Slot13.DP_93; __SlotChannel[4] = Slot4.DP_95; }
	}
	__Pin { __Name = PAD_RDQ31; __Ppid = "97"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_108; __SlotChannel[2] = Slot7.DP_108; __SlotChannel[3] = Slot13.DP_99; __SlotChannel[4] = Slot4.DP_81; }
	}
	__Pin { __Name = PAD_RDQ5; __Ppid = "98"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_83; __SlotChannel[2] = Slot5.DP_167; __SlotChannel[3] = Slot9.DP_164; __SlotChannel[4] = Slot14.DP_73; }
	}
	__Pin { __Name = PAD_RDQ3; __Ppid = "99"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_97; __SlotChannel[2] = Slot8.DP_101; __SlotChannel[3] = Slot6.DP_83; __SlotChannel[4] = Slot9.DP_97; }
	}
	__Pin { __Name = PAD_RDQ6; __Ppid = "100"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_149; __SlotChannel[2] = Slot12.DP_110; __SlotChannel[3] = Slot9.DP_152; __SlotChannel[4] = Slot14.DP_81; }
	}
	__Pin { __Name = PAD_RDQ7; __Ppid = "101"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_94; __SlotChannel[2] = Slot6.DP_107; __SlotChannel[3] = Slot13.DP_173; __SlotChannel[4] = Slot4.DP_160; }
	}
	__Pin { __Name = PAD_RDQ8; __Ppid = "102"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_110; __SlotChannel[2] = Slot5.DP_181; __SlotChannel[3] = Slot9.DP_158; __SlotChannel[4] = Slot14.DP_87; }
	}
	__Pin { __Name = PAD_RDQ9; __Ppid = "103"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_99; __SlotChannel[2] = Slot6.DP_99; __SlotChannel[3] = Slot13.DP_159; __SlotChannel[4] = Slot4.DP_146; }
	}
	__Pin { __Name = PAD_RDQM0; __Ppid = "104"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_180; __SlotChannel[2] = Slot7.DP_180; __SlotChannel[3] = Slot13.DP_165; __SlotChannel[4] = Slot4.DP_166; }
	}
	__Pin { __Name = PAD_RDQM1; __Ppid = "105"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_174; __SlotChannel[2] = Slot7.DP_174; __SlotChannel[3] = Slot5.DP_120; __SlotChannel[4] = Slot12.DP_94; }
	}
	__Pin { __Name = PAD_RDQM2; __Ppid = "106"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_89; __SlotChannel[2] = Slot7.DP_139; __SlotChannel[3] = Slot16.DP_93; __SlotChannel[4] = Slot2.DP_74; }
	}
	__Pin { __Name = PAD_RDQM3; __Ppid = "107"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_100; __SlotChannel[2] = Slot8.DP_109; __SlotChannel[3] = Slot13.DP_113; __SlotChannel[4] = Slot4.DP_73; }
	}
	__Pin { __Name = PAD_RDQS0_; __Ppid = "108"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_143; __SlotChannel[2] = Slot7.DP_151; __SlotChannel[3] = Slot12.DP_138; __SlotChannel[4] = Slot2.DP_99; }
	}
	__Pin { __Name = PAD_RDQS0; __Ppid = "109"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_85; __SlotChannel[2] = Slot11.DP_87; __SlotChannel[3] = Slot12.DP_106; __SlotChannel[4] = Slot2.DP_113; }
	}
	__Pin { __Name = PAD_RDQS1_; __Ppid = "110"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_122; __SlotChannel[2] = Slot7.DP_83; __SlotChannel[3] = Slot16.DP_70; __SlotChannel[4] = Slot2.DP_148; }
	}
	__Pin { __Name = PAD_RDQS1; __Ppid = "111"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_142; __SlotChannel[2] = Slot11.DP_73; __SlotChannel[3] = Slot14.DP_125; __SlotChannel[4] = Slot2.DP_79; }
	}
	__Pin { __Name = PAD_RDQS2_; __Ppid = "112"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_121; __SlotChannel[2] = Slot5.DP_142; __SlotChannel[3] = Slot14.DP_138; __SlotChannel[4] = Slot6.DP_123; }
	}
	__Pin { __Name = PAD_RDQS2; __Ppid = "113"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_75; __SlotChannel[2] = Slot7.DP_142; __SlotChannel[3] = Slot12.DP_98; __SlotChannel[4] = Slot2.DP_85; }
	}
	__Pin { __Name = PAD_RDQS3_; __Ppid = "114"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_79; __SlotChannel[2] = Slot7.DP_111; __SlotChannel[3] = Slot16.DP_139; __SlotChannel[4] = Slot2.DP_162; }
	}
	__Pin { __Name = PAD_RDQS3; __Ppid = "115"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_190; __SlotChannel[2] = Slot11.DP_140; __SlotChannel[3] = Slot16.DP_142; __SlotChannel[4] = Slot2.DP_71; }
	}
	__Pin { __Name = PAD_DRVBUS; __Ppid = "116"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_106; __SlotChannel[2] = Slot7.DP_125; __SlotChannel[3] = Slot8.DP_103; __SlotChannel[4] = Slot4.DP_125; }
	}
	__Pin { __Name = PAD_DSI_TE; __Ppid = "117"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_84; __SlotChannel[2] = Slot9.DP_178; __SlotChannel[3] = Slot8.DP_89; __SlotChannel[4] = Slot4.DP_163; }
	}
	__Pin { __Name = PAD_EINT0; __Ppid = "118"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_121; __SlotChannel[2] = Slot5.DP_71; __SlotChannel[3] = Slot6.DP_78; __SlotChannel[4] = Slot2.DP_75; }
	}
	__Pin { __Name = PAD_EINT1; __Ppid = "119"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_183; __SlotChannel[2] = Slot5.DP_186; __SlotChannel[3] = Slot6.DP_120; __SlotChannel[4] = Slot2.DP_138; }
	}
	__Pin { __Name = PAD_EINT2; __Ppid = "120"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_71; __SlotChannel[2] = Slot2.DP_177; __SlotChannel[3] = Slot6.DP_143; __SlotChannel[4] = Slot2.DP_120; }
	}
	__Pin { __Name = PAD_EINT3; __Ppid = "121"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_164; __SlotChannel[2] = Slot16.DP_164; __SlotChannel[3] = Slot7.DP_169; __SlotChannel[4] = Slot5.DP_144; }
	}
	__Pin { __Name = PAD_EINT4; __Ppid = "122"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_116; __SlotChannel[2] = Slot8.DP_99; __SlotChannel[3] = Slot4.DP_149; __SlotChannel[4] = Slot5.DP_158; }
	}
	__Pin { __Name = PAD_EINT5; __Ppid = "123"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_82; __SlotChannel[2] = Slot5.DP_124; __SlotChannel[3] = Slot8.DP_102; __SlotChannel[4] = Slot6.DP_142; }
	}
	__Pin { __Name = PAD_EINT6; __Ppid = "124"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_141; __SlotChannel[2] = Slot5.DP_189; __SlotChannel[3] = Slot8.DP_96; __SlotChannel[4] = Slot6.DP_159; }
	}
	__Pin { __Name = PAD_EINT7; __Ppid = "125"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_74; __SlotChannel[2] = Slot7.DP_75; __SlotChannel[3] = Slot8.DP_124; __SlotChannel[4] = Slot6.DP_147; }
	}
	__Pin { __Name = PAD_EINT8; __Ppid = "126"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_179; __SlotChannel[2] = Slot14.DP_113; __SlotChannel[3] = Slot4.DP_84; __SlotChannel[4] = Slot7.DP_149; }
	}
	__Pin { __Name = PAD_EINT9; __Ppid = "127"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_159; __SlotChannel[2] = Slot14.DP_107; __SlotChannel[3] = Slot4.DP_78; __SlotChannel[4] = Slot7.DP_183; }
	}
	__Pin { __Name = PAD_EINT10; __Ppid = "128"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_72; __SlotChannel[2] = Slot6.DP_121; __SlotChannel[3] = Slot6.DP_125; __SlotChannel[4] = Slot15.DP_73; }
	}
	__Pin { __Name = PAD_EINT11; __Ppid = "129"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_161; __SlotChannel[2] = Slot16.DP_110; __SlotChannel[3] = Slot5.DP_163; __SlotChannel[4] = Slot11.DP_98; }
	}
	__Pin { __Name = PAD_EINT12; __Ppid = "130"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_116; __SlotChannel[2] = Slot9.DP_181; __SlotChannel[3] = Slot15.DP_113; __SlotChannel[4] = Slot8.DP_188; }
	}
	__Pin { __Name = PAD_F2W_CLK; __Ppid = "131"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_78; __SlotChannel[2] = Slot8.DP_113; __SlotChannel[3] = Slot6.DP_111; __SlotChannel[4] = Slot9.DP_78; }
	}
	__Pin { __Name = PAD_F2W_DATA; __Ppid = "132"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot5.DP_93; __SlotChannel[2] = Slot12.DP_99; __SlotChannel[3] = Slot11.DP_182; __SlotChannel[4] = Slot9.DP_70; }
	}
	__Pin { __Name = PAD_GPS_RXIN; __Ppid = "133"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_172; __SlotChannel[2] = Slot6.DP_168; __SlotChannel[3] = Slot12.DP_188; __SlotChannel[4] = Slot13.DP_73; }
	}
	__Pin { __Name = PAD_GPS_RXIP; __Ppid = "134"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_164; __SlotChannel[2] = Slot6.DP_176; __SlotChannel[3] = Slot12.DP_180; __SlotChannel[4] = Slot11.DP_189; }
	}
	__Pin { __Name = PAD_GPS_RXQN; __Ppid = "135"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_115; __SlotChannel[2] = Slot12.DP_116; __SlotChannel[3] = Slot9.DP_86; __SlotChannel[4] = Slot13.DP_87; }
	}
	__Pin { __Name = PAD_GPS_RXQP; __Ppid = "136"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_178; __SlotChannel[2] = Slot12.DP_124; __SlotChannel[3] = Slot9.DP_122; __SlotChannel[4] = Slot13.DP_81; }
	}
	__Pin { __Name = PAD_IDDIG; __Ppid = "137"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_120; __SlotChannel[2] = Slot7.DP_191; __SlotChannel[3] = Slot8.DP_83; __SlotChannel[4] = Slot4.DP_111; }
	}
	__Pin { __Name = PAD_INT_SIM1; __Ppid = "138"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_92; __SlotChannel[2] = Slot9.DP_150; __SlotChannel[3] = Slot8.DP_111; __SlotChannel[4] = Slot2.DP_186; }
	}
	__Pin { __Name = PAD_INT_SIM2; __Ppid = "139"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_75; __SlotChannel[2] = Slot7.DP_78; __SlotChannel[3] = Slot8.DP_164; __SlotChannel[4] = Slot4.DP_89; }
	}
	__Pin { __Name = PAD_KPCOL0; __Ppid = "140"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_145; __SlotChannel[2] = Slot5.DP_85; __SlotChannel[3] = Slot6.DP_92; __SlotChannel[4] = Slot2.DP_142; }
	}
	__Pin { __Name = PAD_KPCOL1; __Ppid = "141"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_150; __SlotChannel[2] = Slot5.DP_151; __SlotChannel[3] = Slot6.DP_106; __SlotChannel[4] = Slot2.DP_143; }
	}
	__Pin { __Name = PAD_KPROW0; __Ppid = "142"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_144; __SlotChannel[2] = Slot5.DP_79; __SlotChannel[3] = Slot6.DP_84; __SlotChannel[4] = Slot2.DP_83; }
	}
	__Pin { __Name = PAD_KPROW1; __Ppid = "143"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_139; __SlotChannel[2] = Slot2.DP_183; __SlotChannel[3] = Slot4.DP_138; __SlotChannel[4] = Slot2.DP_106; }
	}
	__Pin { __Name = PAD_LCM_RST; __Ppid = "144"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_112; __SlotChannel[2] = Slot9.DP_186; __SlotChannel[3] = Slot8.DP_75; __SlotChannel[4] = Slot4.DP_103; }
	}
	__Pin { __Name = PAD_MAIN_X26M_IN; __Ppid = "145"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_139; __SlotChannel[2] = Slot2.DP_110; __SlotChannel[3] = Slot14.DP_89; __SlotChannel[4] = Slot4.DP_139; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_0; __Ppid = "146"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_169; __SlotChannel[2] = Slot11.DP_164; __SlotChannel[3] = Slot14.DP_114; __SlotChannel[4] = Slot16.DP_88; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_1; __Ppid = "147"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_81; __SlotChannel[2] = Slot11.DP_70; __SlotChannel[3] = Slot14.DP_174; __SlotChannel[4] = Slot12.DP_146; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_2; __Ppid = "148"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_182; __SlotChannel[2] = Slot14.DP_144; __SlotChannel[3] = Slot7.DP_81; __SlotChannel[4] = Slot11.DP_169; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_3; __Ppid = "149"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_81; __SlotChannel[2] = Slot14.DP_151; __SlotChannel[3] = Slot12.DP_167; __SlotChannel[4] = Slot11.DP_147; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_0; __Ppid = "150"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_87; __SlotChannel[2] = Slot11.DP_158; __SlotChannel[3] = Slot14.DP_122; __SlotChannel[4] = Slot16.DP_95; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_1; __Ppid = "151"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_73; __SlotChannel[2] = Slot11.DP_78; __SlotChannel[3] = Slot14.DP_166; __SlotChannel[4] = Slot12.DP_160; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_2; __Ppid = "152"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_87; __SlotChannel[2] = Slot14.DP_121; __SlotChannel[3] = Slot12.DP_175; __SlotChannel[4] = Slot11.DP_153; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_3; __Ppid = "153"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_183; __SlotChannel[2] = Slot6.DP_165; __SlotChannel[3] = Slot12.DP_181; __SlotChannel[4] = Slot11.DP_163; }
	}
	__Pin { __Name = PAD_MSDC0_CLK; __Ppid = "154"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_181; __SlotChannel[2] = Slot7.DP_175; __SlotChannel[3] = Slot13.DP_182; __SlotChannel[4] = Slot4.DP_147; }
	}
	__Pin { __Name = PAD_MSDC0_CMD; __Ppid = "155"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_80; __SlotChannel[2] = Slot6.DP_110; __SlotChannel[3] = Slot13.DP_162; __SlotChannel[4] = Slot4.DP_153; }
	}
	__Pin { __Name = PAD_MSDC0_DAT0; __Ppid = "156"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_110; __SlotChannel[2] = Slot6.DP_124; __SlotChannel[3] = Slot13.DP_176; __SlotChannel[4] = Slot4.DP_161; }
	}
	__Pin { __Name = PAD_MSDC0_DAT1; __Ppid = "157"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_102; __SlotChannel[2] = Slot6.DP_116; __SlotChannel[3] = Slot13.DP_168; __SlotChannel[4] = Slot4.DP_167; }
	}
	__Pin { __Name = PAD_MSDC0_DAT2; __Ppid = "158"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_95; __SlotChannel[2] = Slot7.DP_95; __SlotChannel[3] = Slot13.DP_85; __SlotChannel[4] = Slot4.DP_101; }
	}
	__Pin { __Name = PAD_MSDC0_DAT3; __Ppid = "159"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_109; __SlotChannel[2] = Slot7.DP_115; __SlotChannel[3] = Slot13.DP_110; __SlotChannel[4] = Slot4.DP_109; }
	}
	__Pin { __Name = PAD_MSDC0_DAT4; __Ppid = "160"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_96; __SlotChannel[2] = Slot7.DP_101; __SlotChannel[3] = Slot5.DP_92; __SlotChannel[4] = Slot12.DP_73; }
	}
	__Pin { __Name = PAD_MSDC0_DAT5; __Ppid = "161"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_167; __SlotChannel[2] = Slot7.DP_181; __SlotChannel[3] = Slot5.DP_72; __SlotChannel[4] = Slot12.DP_87; }
	}
	__Pin { __Name = PAD_MSDC0_DAT6; __Ppid = "162"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_175; __SlotChannel[2] = Slot7.DP_161; __SlotChannel[3] = Slot5.DP_80; __SlotChannel[4] = Slot12.DP_81; }
	}
	__Pin { __Name = PAD_MSDC0_DAT7; __Ppid = "163"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_115; __SlotChannel[2] = Slot8.DP_123; __SlotChannel[3] = Slot13.DP_116; __SlotChannel[4] = Slot4.DP_123; }
	}
	__Pin { __Name = PAD_MSDC0_DSL; __Ppid = "164"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_101; __SlotChannel[2] = Slot7.DP_109; __SlotChannel[3] = Slot13.DP_102; __SlotChannel[4] = Slot4.DP_115; }
	}
	__Pin { __Name = PAD_MSDC0_RSTB; __Ppid = "165"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_161; __SlotChannel[2] = Slot7.DP_167; __SlotChannel[3] = Slot5.DP_86; __SlotChannel[4] = Slot12.DP_95; }
	}
	__Pin { __Name = PAD_MSDC1_CLK; __Ppid = "166"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_174; __SlotChannel[2] = Slot9.DP_167; __SlotChannel[3] = Slot9.DP_80; __SlotChannel[4] = Slot8.DP_174; }
	}
	__Pin { __Name = PAD_MSDC1_CMD; __Ppid = "167"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_93; __SlotChannel[2] = Slot9.DP_94; __SlotChannel[3] = Slot11.DP_99; __SlotChannel[4] = Slot13.DP_178; }
	}
	__Pin { __Name = PAD_MSDC1_DAT0; __Ppid = "168"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_99; __SlotChannel[2] = Slot9.DP_100; __SlotChannel[3] = Slot11.DP_107; __SlotChannel[4] = Slot11.DP_80; }
	}
	__Pin { __Name = PAD_MSDC1_DAT1; __Ppid = "169"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_96; __SlotChannel[2] = Slot16.DP_181; __SlotChannel[3] = Slot11.DP_113; __SlotChannel[4] = Slot6.DP_122; }
	}
	__Pin { __Name = PAD_MSDC1_DAT2; __Ppid = "170"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_180; __SlotChannel[2] = Slot9.DP_108; __SlotChannel[3] = Slot11.DP_93; __SlotChannel[4] = Slot13.DP_172; }
	}
	__Pin { __Name = PAD_MSDC1_DAT3; __Ppid = "171"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_115; __SlotChannel[2] = Slot9.DP_95; __SlotChannel[3] = Slot8.DP_92; __SlotChannel[4] = Slot8.DP_166; }
	}
	__Pin { __Name = PAD_PA_VM0; __Ppid = "172"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_155; __SlotChannel[2] = Slot16.DP_172; __SlotChannel[3] = Slot7.DP_163; __SlotChannel[4] = Slot9.DP_84; }
	}
	__Pin { __Name = PAD_PA_VM1; __Ppid = "173"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_88; __SlotChannel[2] = Slot13.DP_151; __SlotChannel[3] = Slot7.DP_147; __SlotChannel[4] = Slot9.DP_92; }
	}
	__Pin { __Name = PAD_PWM_A; __Ppid = "174"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_98; __SlotChannel[2] = Slot5.DP_172; __SlotChannel[3] = Slot6.DP_151; __SlotChannel[4] = Slot2.DP_92; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CK; __Ppid = "175"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_95; __SlotChannel[2] = Slot9.DP_161; __SlotChannel[3] = Slot15.DP_116; __SlotChannel[4] = Slot16.DP_159; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CSN; __Ppid = "176"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_101; __SlotChannel[2] = Slot4.DP_165; __SlotChannel[3] = Slot12.DP_109; __SlotChannel[4] = Slot16.DP_151; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MI; __Ppid = "177"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_181; __SlotChannel[2] = Slot4.DP_151; __SlotChannel[3] = Slot5.DP_169; __SlotChannel[4] = Slot16.DP_145; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MO; __Ppid = "178"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_109; __SlotChannel[2] = Slot4.DP_159; __SlotChannel[3] = Slot12.DP_101; __SlotChannel[4] = Slot16.DP_165; }
	}
	__Pin { __Name = PAD_RCN; __Ppid = "179"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_173; __SlotChannel[2] = Slot6.DP_182; __SlotChannel[3] = Slot16.DP_114; __SlotChannel[4] = Slot16.DP_115; }
	}
	__Pin { __Name = PAD_RCN_A; __Ppid = "180"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_71; __SlotChannel[2] = Slot11.DP_148; __SlotChannel[3] = Slot14.DP_115; __SlotChannel[4] = Slot16.DP_101; }
	}
	__Pin { __Name = PAD_RCP; __Ppid = "181"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_179; __SlotChannel[2] = Slot6.DP_190; __SlotChannel[3] = Slot16.DP_108; __SlotChannel[4] = Slot16.DP_123; }
	}
	__Pin { __Name = PAD_RCP_A; __Ppid = "182"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_163; __SlotChannel[2] = Slot11.DP_149; __SlotChannel[3] = Slot14.DP_123; __SlotChannel[4] = Slot16.DP_109; }
	}
	__Pin { __Name = PAD_RDN0; __Ppid = "183"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_165; __SlotChannel[2] = Slot12.DP_168; __SlotChannel[3] = Slot5.DP_191; __SlotChannel[4] = Slot6.DP_167; }
	}
	__Pin { __Name = PAD_RDN0_A; __Ppid = "184"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_187; __SlotChannel[2] = Slot11.DP_111; __SlotChannel[3] = Slot14.DP_147; __SlotChannel[4] = Slot12.DP_147; }
	}
	__Pin { __Name = PAD_RDN1; __Ppid = "185"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_172; __SlotChannel[2] = Slot8.DP_181; __SlotChannel[3] = Slot16.DP_166; __SlotChannel[4] = Slot6.DP_181; }
	}
	__Pin { __Name = PAD_RDN1_A; __Ppid = "186"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_85; __SlotChannel[2] = Slot11.DP_97; __SlotChannel[3] = Slot14.DP_161; __SlotChannel[4] = Slot12.DP_162; }
	}
	__Pin { __Name = PAD_RDN2; __Ppid = "187"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_179; __SlotChannel[2] = Slot12.DP_190; __SlotChannel[3] = Slot16.DP_146; __SlotChannel[4] = Slot14.DP_175; }
	}
	__Pin { __Name = PAD_RDN3; __Ppid = "188"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_165; __SlotChannel[2] = Slot8.DP_167; __SlotChannel[3] = Slot12.DP_114; __SlotChannel[4] = Slot14.DP_181; }
	}
	__Pin { __Name = PAD_RDP0; __Ppid = "189"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_159; __SlotChannel[2] = Slot12.DP_176; __SlotChannel[3] = Slot5.DP_190; __SlotChannel[4] = Slot6.DP_175; }
	}
	__Pin { __Name = PAD_RDP0_A; __Ppid = "190"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_179; __SlotChannel[2] = Slot11.DP_117; __SlotChannel[3] = Slot14.DP_153; __SlotChannel[4] = Slot12.DP_153; }
	}
	__Pin { __Name = PAD_RDP1; __Ppid = "191"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_173; __SlotChannel[2] = Slot8.DP_189; __SlotChannel[3] = Slot16.DP_160; __SlotChannel[4] = Slot6.DP_189; }
	}
	__Pin { __Name = PAD_RDP1_A; __Ppid = "192"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_93; __SlotChannel[2] = Slot11.DP_103; __SlotChannel[3] = Slot14.DP_167; __SlotChannel[4] = Slot12.DP_189; }
	}
	__Pin { __Name = PAD_RDP2; __Ppid = "193"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_173; __SlotChannel[2] = Slot12.DP_182; __SlotChannel[3] = Slot16.DP_152; __SlotChannel[4] = Slot14.DP_148; }
	}
	__Pin { __Name = PAD_RDP3; __Ppid = "194"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_159; __SlotChannel[2] = Slot8.DP_175; __SlotChannel[3] = Slot12.DP_122; __SlotChannel[4] = Slot14.DP_189; }
	}
	__Pin { __Name = PAD_REFP; __Ppid = "195"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_83; __SlotChannel[2] = Slot5.DP_139; __SlotChannel[3] = Slot14.DP_83; __SlotChannel[4] = Slot8.DP_163; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_CK; __Ppid = "196"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_95; __SlotChannel[2] = Slot14.DP_159; __SlotChannel[3] = Slot9.DP_87; __SlotChannel[4] = Slot6.DP_80; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D0; __Ppid = "197"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_191; __SlotChannel[2] = Slot12.DP_121; __SlotChannel[3] = Slot9.DP_73; __SlotChannel[4] = Slot13.DP_72; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D1; __Ppid = "198"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_95; __SlotChannel[2] = Slot12.DP_113; __SlotChannel[3] = Slot9.DP_81; __SlotChannel[4] = Slot13.DP_80; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D2; __Ppid = "199"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_74; __SlotChannel[2] = Slot11.DP_172; __SlotChannel[3] = Slot14.DP_108; __SlotChannel[4] = Slot13.DP_84; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_EN; __Ppid = "200"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot6.DP_177; __SlotChannel[2] = Slot6.DP_173; __SlotChannel[3] = Slot12.DP_161; __SlotChannel[4] = Slot13.DP_92; }
	}
	__Pin { __Name = PAD_RTC32K_CK; __Ppid = "201"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_167; __SlotChannel[2] = Slot9.DP_166; __SlotChannel[3] = Slot9.DP_123; __SlotChannel[4] = Slot8.DP_152; }
	}
	__Pin { __Name = PAD_SCL_APPM; __Ppid = "202"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_71; __SlotChannel[2] = Slot11.DP_81; __SlotChannel[3] = Slot16.DP_141; __SlotChannel[4] = Slot4.DP_79; }
	}
	__Pin { __Name = PAD_SCL0; __Ppid = "203"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_141; __SlotChannel[2] = Slot2.DP_168; __SlotChannel[3] = Slot8.DP_155; __SlotChannel[4] = Slot2.DP_93; }
	}
	__Pin { __Name = PAD_SCL1; __Ppid = "204"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_75; __SlotChannel[2] = Slot2.DP_189; __SlotChannel[3] = Slot8.DP_82; __SlotChannel[4] = Slot6.DP_139; }
	}
	__Pin { __Name = PAD_SCL2; __Ppid = "205"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_189; __SlotChannel[2] = Slot2.DP_191; __SlotChannel[3] = Slot8.DP_110; __SlotChannel[4] = Slot6.DP_74; }
	}
	__Pin { __Name = PAD_SCL3; __Ppid = "206"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_144; __SlotChannel[2] = Slot11.DP_146; __SlotChannel[3] = Slot16.DP_140; __SlotChannel[4] = Slot4.DP_93; }
	}
	__Pin { __Name = PAD_SDA_APPM; __Ppid = "207"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_79; __SlotChannel[2] = Slot11.DP_151; __SlotChannel[3] = Slot14.DP_103; __SlotChannel[4] = Slot4.DP_85; }
	}
	__Pin { __Name = PAD_SDA0; __Ppid = "208"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_74; __SlotChannel[2] = Slot2.DP_190; __SlotChannel[3] = Slot8.DP_88; __SlotChannel[4] = Slot6.DP_140; }
	}
	__Pin { __Name = PAD_SDA1; __Ppid = "209"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_143; __SlotChannel[2] = Slot2.DP_182; __SlotChannel[3] = Slot8.DP_74; __SlotChannel[4] = Slot6.DP_153; }
	}
	__Pin { __Name = PAD_SDA2; __Ppid = "210"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot7.DP_188; __SlotChannel[2] = Slot2.DP_176; __SlotChannel[3] = Slot8.DP_116; __SlotChannel[4] = Slot6.DP_141; }
	}
	__Pin { __Name = PAD_SDA3; __Ppid = "211"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_186; __SlotChannel[2] = Slot7.DP_140; __SlotChannel[3] = Slot16.DP_75; __SlotChannel[4] = Slot2.DP_107; }
	}
	__Pin { __Name = PAD_SIM1_SCLK; __Ppid = "212"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_158; __SlotChannel[2] = Slot11.DP_187; __SlotChannel[3] = Slot14.DP_117; __SlotChannel[4] = Slot4.DP_113; }
	}
	__Pin { __Name = PAD_SIM1_SIO; __Ppid = "213"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_191; __SlotChannel[2] = Slot11.DP_188; __SlotChannel[3] = Slot12.DP_112; __SlotChannel[4] = Slot4.DP_107; }
	}
	__Pin { __Name = PAD_SIM1_SRST; __Ppid = "214"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_150; __SlotChannel[2] = Slot11.DP_152; __SlotChannel[3] = Slot14.DP_111; __SlotChannel[4] = Slot4.DP_99; }
	}
	__Pin { __Name = PAD_SIM2_SCLK; __Ppid = "215"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_172; __SlotChannel[2] = Slot7.DP_88; __SlotChannel[3] = Slot12.DP_186; __SlotChannel[4] = Slot4.DP_164; }
	}
	__Pin { __Name = PAD_SIM2_SIO; __Ppid = "216"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_164; __SlotChannel[2] = Slot7.DP_123; __SlotChannel[3] = Slot12.DP_120; __SlotChannel[4] = Slot4.DP_158; }
	}
	__Pin { __Name = PAD_SIM2_SRST; __Ppid = "217"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot15.DP_178; __SlotChannel[2] = Slot7.DP_82; __SlotChannel[3] = Slot12.DP_178; __SlotChannel[4] = Slot4.DP_121; }
	}
	__Pin { __Name = PAD_SPI_CLK; __Ppid = "218"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_85; __SlotChannel[2] = Slot5.DP_138; __SlotChannel[3] = Slot6.DP_70; __SlotChannel[4] = Slot2.DP_89; }
	}
	__Pin { __Name = PAD_SPI_CSB; __Ppid = "219"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_70; __SlotChannel[2] = Slot2.DP_169; __SlotChannel[3] = Slot4.DP_83; __SlotChannel[4] = Slot2.DP_112; }
	}
	__Pin { __Name = PAD_SPI_MI; __Ppid = "220"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_112; __SlotChannel[2] = Slot5.DP_121; __SlotChannel[3] = Slot6.DP_98; __SlotChannel[4] = Slot2.DP_70; }
	}
	__Pin { __Name = PAD_SPI_MO; __Ppid = "221"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_191; __SlotChannel[2] = Slot5.DP_178; __SlotChannel[3] = Slot6.DP_145; __SlotChannel[4] = Slot2.DP_84; }
	}
	__Pin { __Name = PAD_SRCLKENA0; __Ppid = "222"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_175; __SlotChannel[2] = Slot16.DP_116; __SlotChannel[3] = Slot15.DP_110; __SlotChannel[4] = Slot11.DP_86; }
	}
	__Pin { __Name = PAD_SRCLKENA1; __Ppid = "223"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_82; __SlotChannel[2] = Slot16.DP_124; __SlotChannel[3] = Slot15.DP_102; __SlotChannel[4] = Slot11.DP_92; }
	}
	__Pin { __Name = PAD_SRCLKENAI; __Ppid = "224"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_186; __SlotChannel[2] = Slot5.DP_145; __SlotChannel[3] = Slot6.DP_112; __SlotChannel[4] = Slot2.DP_78; }
	}
	__Pin { __Name = PAD_SYSRSTB; __Ppid = "225"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_155; __SlotChannel[2] = Slot7.DP_74; __SlotChannel[3] = Slot16.DP_89; __SlotChannel[4] = Slot4.DP_178; }
	}
	__Pin { __Name = PAD_TCN; __Ppid = "226"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_108; __SlotChannel[2] = Slot4.DP_180; __SlotChannel[3] = Slot12.DP_100; __SlotChannel[4] = Slot16.DP_174; }
	}
	__Pin { __Name = PAD_TCP; __Ppid = "227"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_100; __SlotChannel[2] = Slot4.DP_174; __SlotChannel[3] = Slot12.DP_108; __SlotChannel[4] = Slot16.DP_180; }
	}
	__Pin { __Name = PAD_TDN0; __Ppid = "228"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_113; __SlotChannel[2] = Slot9.DP_180; __SlotChannel[3] = Slot16.DP_100; __SlotChannel[4] = Slot6.DP_108; }
	}
	__Pin { __Name = PAD_TDN1; __Ppid = "229"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_174; __SlotChannel[2] = Slot4.DP_188; __SlotChannel[3] = Slot5.DP_153; __SlotChannel[4] = Slot16.DP_187; }
	}
	__Pin { __Name = PAD_TDN2; __Ppid = "230"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_160; __SlotChannel[2] = Slot16.DP_74; __SlotChannel[3] = Slot15.DP_107; __SlotChannel[4] = Slot11.DP_106; }
	}
	__Pin { __Name = PAD_TDN3; __Ppid = "231"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_107; __SlotChannel[2] = Slot9.DP_174; __SlotChannel[3] = Slot15.DP_93; __SlotChannel[4] = Slot8.DP_187; }
	}
	__Pin { __Name = PAD_TDP0; __Ppid = "232"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_180; __SlotChannel[2] = Slot16.DP_80; __SlotChannel[3] = Slot16.DP_94; __SlotChannel[4] = Slot6.DP_114; }
	}
	__Pin { __Name = PAD_TDP1; __Ppid = "233"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_166; __SlotChannel[2] = Slot16.DP_72; __SlotChannel[3] = Slot5.DP_147; __SlotChannel[4] = Slot11.DP_122; }
	}
	__Pin { __Name = PAD_TDP2; __Ppid = "234"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_114; __SlotChannel[2] = Slot9.DP_160; __SlotChannel[3] = Slot15.DP_99; __SlotChannel[4] = Slot16.DP_188; }
	}
	__Pin { __Name = PAD_TDP3; __Ppid = "235"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_74; __SlotChannel[2] = Slot16.DP_96; __SlotChannel[3] = Slot15.DP_85; __SlotChannel[4] = Slot11.DP_112; }
	}
	__Pin { __Name = PAD_TESTMODE; __Ppid = "236"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_149; __SlotChannel[2] = Slot7.DP_141; __SlotChannel[3] = Slot16.DP_83; __SlotChannel[4] = Slot4.DP_186; }
	}
	__Pin { __Name = PAD_TX_SWAP0; __Ppid = "237"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_149; __SlotChannel[2] = Slot13.DP_106; __SlotChannel[3] = Slot7.DP_153; __SlotChannel[4] = Slot5.DP_70; }
	}
	__Pin { __Name = PAD_TX_SWAP1; __Ppid = "238"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_82; __SlotChannel[2] = Slot13.DP_98; __SlotChannel[3] = Slot14.DP_101; __SlotChannel[4] = Slot5.DP_75; }
	}
	__Pin { __Name = PAD_TX_SWAP2; __Ppid = "239"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_96; __SlotChannel[2] = Slot16.DP_178; __SlotChannel[3] = Slot6.DP_155; __SlotChannel[4] = Slot5.DP_78; }
	}
	__Pin { __Name = PAD_TX_SWAP3; __Ppid = "240"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_176; __SlotChannel[2] = Slot13.DP_145; __SlotChannel[3] = Slot6.DP_149; __SlotChannel[4] = Slot5.DP_84; }
	}
	__Pin { __Name = PAD_URXD0; __Ppid = "241"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_158; __SlotChannel[2] = Slot5.DP_166; __SlotChannel[3] = Slot6.DP_103; __SlotChannel[4] = Slot5.DP_150; }
	}
	__Pin { __Name = PAD_UTXD0; __Ppid = "242"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot12.DP_84; __SlotChannel[2] = Slot5.DP_100; __SlotChannel[3] = Slot6.DP_117; __SlotChannel[4] = Slot5.DP_164; }
	}
	__Pin { __Name = PAD_VREF_AP; __Ppid = "243"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_124; __SlotChannel[2] = Slot7.DP_71; __SlotChannel[3] = Slot16.DP_98; __SlotChannel[4] = Slot2.DP_88; }
	}
	__Pin { __Name = PAD_VREF_CA; __Ppid = "244"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_74; __SlotChannel[2] = Slot7.DP_154; __SlotChannel[3] = Slot16.DP_106; __SlotChannel[4] = Slot2.DP_96; }
	}
	__Pin { __Name = PAD_VREF_DQ; __Ppid = "245"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_139; __SlotChannel[2] = Slot7.DP_148; __SlotChannel[3] = Slot16.DP_120; __SlotChannel[4] = Slot2.DP_82; }
	}
	__Pin { __Name = PAD_WATCHDOG; __Ppid = "246"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_94; __SlotChannel[2] = Slot9.DP_114; __SlotChannel[3] = Slot8.DP_98; __SlotChannel[4] = Slot8.DP_180; }
	}
	__Pin { __Name = PAD_WB_CTRL0; __Ppid = "247"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_138; __SlotChannel[2] = Slot5.DP_143; __SlotChannel[3] = Slot15.DP_125; __SlotChannel[4] = Slot2.DP_117; }
	}
	__Pin { __Name = PAD_WB_CTRL1; __Ppid = "248"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_139; __SlotChannel[2] = Slot5.DP_125; __SlotChannel[3] = Slot15.DP_155; __SlotChannel[4] = Slot2.DP_111; }
	}
	__Pin { __Name = PAD_WB_CTRL2; __Ppid = "249"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_186; __SlotChannel[2] = Slot7.DP_120; __SlotChannel[3] = Slot15.DP_97; __SlotChannel[4] = Slot2.DP_125; }
	}
	__Pin { __Name = PAD_WB_CTRL3; __Ppid = "250"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_86; __SlotChannel[2] = Slot7.DP_186; __SlotChannel[3] = Slot15.DP_169; __SlotChannel[4] = Slot2.DP_149; }
	}
	__Pin { __Name = PAD_WB_CTRL4; __Ppid = "251"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_121; __SlotChannel[2] = Slot7.DP_112; __SlotChannel[3] = Slot15.DP_163; __SlotChannel[4] = Slot2.DP_163; }
	}
	__Pin { __Name = PAD_WB_CTRL5; __Ppid = "252"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_120; __SlotChannel[2] = Slot7.DP_106; __SlotChannel[3] = Slot15.DP_177; __SlotChannel[4] = Slot2.DP_155; }
	}
	__Pin { __Name = PAD_WB_RSTB; __Ppid = "253"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_70; __SlotChannel[2] = Slot11.DP_155; __SlotChannel[3] = Slot14.DP_94; __SlotChannel[4] = Slot13.DP_96; }
	}
	__Pin { __Name = PAD_WB_RXIN; __Ppid = "254"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_144; __SlotChannel[2] = Slot14.DP_168; __SlotChannel[3] = Slot7.DP_80; __SlotChannel[4] = Slot11.DP_191; }
	}
	__Pin { __Name = PAD_WB_RXIP; __Ppid = "255"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_145; __SlotChannel[2] = Slot14.DP_176; __SlotChannel[3] = Slot7.DP_72; __SlotChannel[4] = Slot15.DP_149; }
	}
	__Pin { __Name = PAD_WB_RXQN; __Ppid = "256"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_79; __SlotChannel[2] = Slot14.DP_162; __SlotChannel[3] = Slot12.DP_174; __SlotChannel[4] = Slot11.DP_177; }
	}
	__Pin { __Name = PAD_WB_RXQP; __Ppid = "257"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot8.DP_71; __SlotChannel[2] = Slot14.DP_124; __SlotChannel[3] = Slot12.DP_166; __SlotChannel[4] = Slot11.DP_183; }
	}
	__Pin { __Name = PAD_WB_SCLK; __Ppid = "258"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_79; __SlotChannel[2] = Slot7.DP_98; __SlotChannel[3] = Slot6.DP_138; __SlotChannel[4] = Slot2.DP_98; }
	}
	__Pin { __Name = PAD_WB_SDATA; __Ppid = "259"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_71; __SlotChannel[2] = Slot5.DP_117; __SlotChannel[3] = Slot4.DP_143; __SlotChannel[4] = Slot2.DP_97; }
	}
	__Pin { __Name = PAD_WB_SEN; __Ppid = "260"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_79; __SlotChannel[2] = Slot5.DP_111; __SlotChannel[3] = Slot4.DP_75; __SlotChannel[4] = Slot2.DP_103; }
	}
	__Pin { __Name = PAD_XIN_WBG; __Ppid = "261"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot11.DP_88; __SlotChannel[2] = Slot7.DP_85; __SlotChannel[3] = Slot6.DP_160; __SlotChannel[4] = Slot2.DP_141; }
	}
	__Pin { __Name = DDRV; __Ppid = "262"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_6; __SlotChannel[2] = Slot3.VI_11; __SlotChannel[3] = Slot17.VI_11; __SlotChannel[4] = Slot3.VI_8; }
	}
	__Pin { __Name = DVDD_DVFS; __Ppid = "263"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16_8A; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_13; __SlotChannel[2] = Slot3.VI_13; __SlotChannel[3] = Slot10.VI_1; __SlotChannel[4] = Slot10.VI_13; }
	}
	__Pin { __Name = DVDD_MD1; __Ppid = "264"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_4; __SlotChannel[2] = Slot3.VI_5; __SlotChannel[3] = Slot10.VI_8; __SlotChannel[4] = Slot10.VI_7; }
	}
	__Pin { __Name = DVDD_MFG; __Ppid = "265"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16_4A; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_9; __SlotChannel[2] = Slot3.VI_9; __SlotChannel[3] = Slot10.VI_5; __SlotChannel[4] = Slot10.VI_11; }
	}
	__Pin { __Name = DVDD_MODEM; __Ppid = "266"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_5; __SlotChannel[2] = Slot3.VI_4; __SlotChannel[3] = Slot17.VI_3; __SlotChannel[4] = Slot3.VI_2; }
	}
	__Pin { __Name = DVDD_SRAM_MODEM; __Ppid = "267"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_7; __SlotChannel[2] = Slot3.VI_6; __SlotChannel[3] = Slot17.VI_2; __SlotChannel[4] = Slot3.VI_12; }
	}
	__Pin { __Name = DVDD_TOP; __Ppid = "268"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_1; __SlotChannel[2] = Slot3.VI_1; __SlotChannel[3] = Slot10.VI_9; __SlotChannel[4] = Slot10.VI_10; }
	}
	__Pin { __Name = DVDD18; __Ppid = "269"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_12; __SlotChannel[2] = Slot3.VI_7; __SlotChannel[3] = Slot17.VI_8; __SlotChannel[4] = Slot3.VI_3; }
	}
	__Pin { __Name = AUXIN; __Ppid = "270"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_69; __SlotChannel[2] = Slot18.VI_11; __SlotChannel[3] = Slot18.VI_70; __SlotChannel[4] = Slot18.VI_17; }
	}
	__Pin { __Name = AVDD10_SSUSB; __Ppid = "271"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_71; __SlotChannel[2] = Slot18.VI_26; __SlotChannel[3] = Slot18.VI_58; __SlotChannel[4] = Slot18.VI_59; }
	}
	__Pin { __Name = AVDD18; __Ppid = "272"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_512mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_15; __SlotChannel[2] = Slot18.VI_19; __SlotChannel[3] = Slot18.VI_13; __SlotChannel[4] = Slot18.VI_67; }
	}
	__Pin { __Name = AVDD18_AP; __Ppid = "273"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_49; __SlotChannel[2] = Slot18.VI_52; __SlotChannel[3] = Slot18.VI_63; __SlotChannel[4] = Slot18.VI_18; }
	}
	__Pin { __Name = AVDD18_WBG; __Ppid = "274"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_51; __SlotChannel[2] = Slot18.VI_65; __SlotChannel[3] = Slot18.VI_25; __SlotChannel[4] = Slot18.VI_27; }
	}
	__Pin { __Name = AVDD28_DAC; __Ppid = "275"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_50; __SlotChannel[2] = Slot18.VI_66; __SlotChannel[3] = Slot18.VI_64; __SlotChannel[4] = Slot18.VI_72; }
	}
	__Pin { __Name = AVDD33_USB; __Ppid = "276"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_30; __SlotChannel[2] = Slot18.VI_31; __SlotChannel[3] = Slot18.VI_10; __SlotChannel[4] = Slot18.VI_60; }
	}
	__Pin { __Name = DVDD_EFUSE; __Ppid = "277"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_250mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_61; __SlotChannel[2] = Slot18.VI_32; __SlotChannel[3] = Slot18.VI_9; __SlotChannel[4] = Slot18.VI_62; }
	}
	__Pin { __Name = DVDD_SRAM; __Ppid = "278"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_250mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_57; __SlotChannel[2] = Slot18.VI_12; __SlotChannel[3] = Slot18.VI_29; __SlotChannel[4] = Slot18.VI_28; }
	}
	__Pin { __Name = DVDD28_MSDC1; __Ppid = "279"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_200mA_gang; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_21; __SlotChannel[2] = Slot18.VI_5; __SlotChannel[3] = Slot18.VI_45; __SlotChannel[4] = Slot18.VI_1; }
	}
	__Pin { __Name = DVDD28_SIM; __Ppid = "280"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_1A; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_33; __SlotChannel[2] = Slot18.VI_41; __SlotChannel[3] = Slot18.VI_53; __SlotChannel[4] = Slot18.VI_37; }
	}
	__Pin { __Name = K2; __Ppid = "281"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_88; __SlotChannel[2] = Slot0.CBIT_104; __SlotChannel[3] = Slot0.CBIT_29; __SlotChannel[4] = Slot0.CBIT_19; }
	}
	__Pin { __Name = K9; __Ppid = "282"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_60; __SlotChannel[2] = Slot0.CBIT_87; __SlotChannel[3] = Slot0.CBIT_11; __SlotChannel[4] = Slot0.CBIT_52; }
	}
	__Pin { __Name = K10; __Ppid = "283"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_69; __SlotChannel[2] = Slot0.CBIT_59; __SlotChannel[3] = Slot0.CBIT_23; __SlotChannel[4] = Slot0.CBIT_100; }
	}
	__Pin { __Name = K11; __Ppid = "284"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_51; __SlotChannel[2] = Slot0.CBIT_47; __SlotChannel[3] = Slot0.CBIT_115; __SlotChannel[4] = Slot0.CBIT_95; }
	}
	__Pin { __Name = K12; __Ppid = "285"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_63; __SlotChannel[2] = Slot0.CBIT_93; __SlotChannel[3] = Slot0.CBIT_32; __SlotChannel[4] = Slot0.CBIT_83; }
	}
	__Pin { __Name = K13; __Ppid = "286"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_75; __SlotChannel[2] = Slot0.CBIT_54; __SlotChannel[3] = Slot0.CBIT_44; __SlotChannel[4] = Slot0.CBIT_53; }
	}
	__Pin { __Name = K14; __Ppid = "287"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_67; __SlotChannel[2] = Slot0.CBIT_12; __SlotChannel[3] = Slot0.CBIT_25; __SlotChannel[4] = Slot0.CBIT_34; }
	}
	__Pin { __Name = K15; __Ppid = "288"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_68; __SlotChannel[2] = Slot0.CBIT_18; __SlotChannel[3] = Slot0.CBIT_94; __SlotChannel[4] = Slot0.CBIT_45; }
	}
	__Pin { __Name = K16; __Ppid = "289"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_81; __SlotChannel[2] = Slot0.CBIT_117; __SlotChannel[3] = Slot0.CBIT_50; __SlotChannel[4] = Slot0.CBIT_84; }
	}
	__Pin { __Name = K17; __Ppid = "290"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_118; __SlotChannel[2] = Slot0.CBIT_48; __SlotChannel[3] = Slot0.CBIT_56; __SlotChannel[4] = Slot0.CBIT_7; }
	}
	__Pin { __Name = K18; __Ppid = "291"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_124; __SlotChannel[2] = Slot0.CBIT_70; __SlotChannel[3] = Slot0.CBIT_58; __SlotChannel[4] = Slot0.CBIT_6; }
	}
	__Pin { __Name = K19; __Ppid = "292"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_55; __SlotChannel[2] = Slot0.CBIT_65; __SlotChannel[3] = Slot0.CBIT_85; __SlotChannel[4] = Slot0.CBIT_31; }
	}
	__Pin { __Name = K25; __Ppid = "293"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_43; __SlotChannel[2] = Slot0.CBIT_61; __SlotChannel[3] = Slot0.CBIT_46; __SlotChannel[4] = Slot0.CBIT_125; }
	}
	__Pin { __Name = K26; __Ppid = "294"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_2; __SlotChannel[2] = Slot0.CBIT_64; __SlotChannel[3] = Slot0.CBIT_78; __SlotChannel[4] = Slot0.CBIT_105; }
	}
	__Pin { __Name = K27; __Ppid = "295"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_3; __SlotChannel[2] = Slot0.CBIT_62; __SlotChannel[3] = Slot0.CBIT_79; __SlotChannel[4] = Slot0.CBIT_36; }
	}
	__Pin { __Name = K28; __Ppid = "296"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_128; __SlotChannel[2] = Slot0.CBIT_71; __SlotChannel[3] = Slot0.CBIT_40; __SlotChannel[4] = Slot0.CBIT_1; }
	}
	__Pin { __Name = K29; __Ppid = "297"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_74; __SlotChannel[2] = Slot0.CBIT_126; __SlotChannel[3] = Slot0.CBIT_77; __SlotChannel[4] = Slot0.CBIT_24; }
	}
	__Pin { __Name = K30; __Ppid = "298"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_49; __SlotChannel[2] = Slot0.CBIT_42; __SlotChannel[3] = Slot0.CBIT_80; __SlotChannel[4] = Slot0.CBIT_30; }
	}
	__Pin { __Name = K31; __Ppid = "299"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_37; __SlotChannel[2] = Slot0.CBIT_92; __SlotChannel[3] = Slot0.CBIT_39; __SlotChannel[4] = Slot0.CBIT_13; }
	}
	__Pin { __Name = K32; __Ppid = "300"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_82; __SlotChannel[2] = Slot0.CBIT_116; __SlotChannel[3] = Slot0.CBIT_86; __SlotChannel[4] = Slot0.CBIT_106; }
	}
	__Pin { __Name = K33; __Ppid = "301"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_73; __SlotChannel[2] = Slot0.CBIT_111; __SlotChannel[3] = Slot0.CBIT_91; __SlotChannel[4] = Slot0.CBIT_121; }
	}
	__Pin { __Name = K34; __Ppid = "302"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_66; __SlotChannel[2] = Slot0.CBIT_123; __SlotChannel[3] = Slot0.CBIT_35; __SlotChannel[4] = Slot0.CBIT_4; }
	}
	__Pin { __Name = K35; __Ppid = "303"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_72; __SlotChannel[2] = Slot0.CBIT_99; __SlotChannel[3] = Slot0.CBIT_41; __SlotChannel[4] = Slot0.CBIT_5; }
	}
	__Pin { __Name = K36; __Ppid = "304"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_76; __SlotChannel[2] = Slot0.CBIT_127; __SlotChannel[3] = Slot0.CBIT_110; __SlotChannel[4] = Slot0.CBIT_122; }
	}
	__Pin { __Name = R5V; __Ppid = "305"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUR5V" }; __SlotChannel[1] = Slot0.R5V_1; __SlotChannel[2] = Slot0.R5V_1; __SlotChannel[3] = Slot0.R5V_1; __SlotChannel[4] = Slot0.R5V_1; }
	}
	__Pin { __Name = P5V; __Ppid = "306"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = Slot0.P5V_1; __SlotChannel[2] = Slot0.P5V_1; __SlotChannel[3] = Slot0.P5V_1; __SlotChannel[4] = Slot0.P5V_1; }
	}
	__Pin { __Name = N5V; __Ppid = "307"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUN5V" }; __SlotChannel[1] = Slot0.N5V_1; __SlotChannel[2] = Slot0.N5V_1; __SlotChannel[3] = Slot0.N5V_1; __SlotChannel[4] = Slot0.N5V_1; }
	}
	__Pin { __Name = P12V; __Ppid = "308"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP12V" }; __SlotChannel[1] = Slot0.P12V_1; __SlotChannel[2] = Slot0.P12V_1; __SlotChannel[3] = Slot0.P12V_1; __SlotChannel[4] = Slot0.P12V_1; }
	}
	__Pin { __Name = PAD_APC1; __Ppid = "309"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IN; __Ppid = "310"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IP; __Ppid = "311"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QN; __Ppid = "312"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QP; __Ppid = "313"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIN; __Ppid = "314"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIP; __Ppid = "315"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQN; __Ppid = "316"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQP; __Ppid = "317"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIN; __Ppid = "318"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIP; __Ppid = "319"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQN; __Ppid = "320"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQP; __Ppid = "321"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIN; __Ppid = "322"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIP; __Ppid = "323"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQN; __Ppid = "324"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQP; __Ppid = "325"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIN; __Ppid = "326"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIP; __Ppid = "327"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQN; __Ppid = "328"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQP; __Ppid = "329"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_N; __Ppid = "330"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_P; __Ppid = "331"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_RX_REF; __Ppid = "332"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXN; __Ppid = "333"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXP; __Ppid = "334"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXN; __Ppid = "335"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXP; __Ppid = "336"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_VRT; __Ppid = "337"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_XTALI; __Ppid = "338"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_MEMPLL; __Ppid = "339"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_PLLGP; __Ppid = "340"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_MEMPLL; __Ppid = "341"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_PLLGP; __Ppid = "342"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIN; __Ppid = "343"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIP; __Ppid = "344"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQN; __Ppid = "345"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQP; __Ppid = "346"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P0; __Ppid = "347"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P1; __Ppid = "348"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P0; __Ppid = "349"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P1; __Ppid = "350"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIN; __Ppid = "351"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIP; __Ppid = "352"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQN; __Ppid = "353"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQP; __Ppid = "354"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN2_A; __Ppid = "355"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN3_A; __Ppid = "356"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP2_A; __Ppid = "357"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP3_A; __Ppid = "358"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA10; __Ppid = "359"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA11; __Ppid = "360"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA12; __Ppid = "361"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA13; __Ppid = "362"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA14; __Ppid = "363"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA15; __Ppid = "364"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA0; __Ppid = "365"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA1; __Ppid = "366"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA2; __Ppid = "367"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1; __Ppid = "368"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1_; __Ppid = "369"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDUMMY0; __Ppid = "370"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRCAS_; __Ppid = "371"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRESET; __Ppid = "372"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRWE_; __Ppid = "373"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_VRT; __Ppid = "374"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_REXTDN; __Ppid = "375"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__MaxSite = 4;
}

__AdapterBoard MT6755_JADE_GX1_6P_PinMap {
	__Pin { __Name = PAD_ANT_SEL0; __Ppid = "1"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_71; __SlotChannel[2] = Slot9.DP_184; __SlotChannel[3] = Slot14.DP_115; __SlotChannel[4] = Slot2.DP_120; }
	}
	__Pin { __Name = PAD_ANT_SEL1; __Ppid = "2"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_20; __SlotChannel[2] = Slot5.DP_158; __SlotChannel[3] = Slot6.DP_158; __SlotChannel[4] = Slot2.DP_46; }
	}
	__Pin { __Name = PAD_ANT_SEL2; __Ppid = "3"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_79; __SlotChannel[2] = Slot5.DP_60; __SlotChannel[3] = Slot14.DP_109; __SlotChannel[4] = Slot6.DP_162; }
	}
	__Pin { __Name = PAD_AUD_CLK_MOSI; __Ppid = "4"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_160; __SlotChannel[2] = Slot9.DP_180; __SlotChannel[3] = Slot14.DP_140; __SlotChannel[4] = Slot6.DP_108; }
	}
	__Pin { __Name = PAD_AUD_DAT_MISO; __Ppid = "5"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_24; __SlotChannel[2] = Slot5.DP_73; __SlotChannel[3] = Slot14.DP_104; __SlotChannel[4] = Slot6.DP_116; }
	}
	__Pin { __Name = PAD_AUD_DAT_MOSI; __Ppid = "6"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_172; __SlotChannel[2] = Slot13.DP_137; __SlotChannel[3] = Slot14.DP_25; __SlotChannel[4] = Slot6.DP_70; }
	}
	__Pin { __Name = PAD_AUXIN0; __Ppid = "7"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_189; __SlotChannel[2] = Slot2.DP_63; __SlotChannel[3] = Slot14.DP_40; __SlotChannel[4] = Slot6.DP_115; }
	}
	__Pin { __Name = PAD_AUXIN1; __Ppid = "8"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_175; __SlotChannel[2] = Slot2.DP_73; __SlotChannel[3] = Slot6.DP_14; __SlotChannel[4] = Slot6.DP_123; }
	}
	__Pin { __Name = PAD_AUXIN2; __Ppid = "9"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_181; __SlotChannel[2] = Slot2.DP_141; __SlotChannel[3] = Slot6.DP_6; __SlotChannel[4] = Slot6.DP_153; }
	}
	__Pin { __Name = PAD_AUXIN3; __Ppid = "10"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_188; __SlotChannel[2] = Slot2.DP_67; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot6.DP_101; }
	}
	__Pin { __Name = PAD_AUXIN4; __Ppid = "11"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_167; __SlotChannel[2] = Slot2.DP_55; __SlotChannel[3] = Slot14.DP_20; __SlotChannel[4] = Slot6.DP_109; }
	}
	__Pin { __Name = PAD_BPI_ANT0; __Ppid = "12"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_15; __SlotChannel[2] = Slot2.DP_36; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot2.DP_105; }
	}
	__Pin { __Name = PAD_BPI_ANT1; __Ppid = "13"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_10; __SlotChannel[2] = Slot5.DP_39; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot6.DP_142; }
	}
	__Pin { __Name = PAD_BPI_ANT2; __Ppid = "14"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_21; __SlotChannel[2] = Slot5.DP_27; __SlotChannel[3] = Slot6.DP_185; __SlotChannel[4] = Slot6.DP_43; }
	}
	__Pin { __Name = PAD_BPI_ANT3; __Ppid = "15"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_46; __SlotChannel[2] = Slot2.DP_182; __SlotChannel[3] = Slot14.DP_43; __SlotChannel[4] = Slot6.DP_37; }
	}
	__Pin { __Name = PAD_BPI_BUS0; __Ppid = "16"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_56; __SlotChannel[2] = Slot2.DP_142; __SlotChannel[3] = Slot6.DP_144; __SlotChannel[4] = Slot2.DP_60; }
	}
	__Pin { __Name = PAD_BPI_BUS1; __Ppid = "17"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_133; __SlotChannel[2] = Slot2.DP_82; __SlotChannel[3] = Slot14.DP_154; __SlotChannel[4] = Slot2.DP_129; }
	}
	__Pin { __Name = PAD_BPI_BUS10; __Ppid = "18"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_38; __SlotChannel[2] = Slot2.DP_190; __SlotChannel[3] = Slot6.DP_27; __SlotChannel[4] = Slot6.DP_74; }
	}
	__Pin { __Name = PAD_BPI_BUS11; __Ppid = "19"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_35; __SlotChannel[2] = Slot2.DP_42; __SlotChannel[3] = Slot6.DP_33; __SlotChannel[4] = Slot2.DP_104; }
	}
	__Pin { __Name = PAD_BPI_BUS2; __Ppid = "20"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_48; __SlotChannel[2] = Slot2.DP_68; __SlotChannel[3] = Slot14.DP_116; __SlotChannel[4] = Slot2.DP_136; }
	}
	__Pin { __Name = PAD_BPI_BUS3; __Ppid = "21"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_34; __SlotChannel[2] = Slot5.DP_83; __SlotChannel[3] = Slot6.DP_119; __SlotChannel[4] = Slot2.DP_45; }
	}
	__Pin { __Name = PAD_BPI_BUS4; __Ppid = "22"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_41; __SlotChannel[2] = Slot2.DP_50; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot2.DP_91; }
	}
	__Pin { __Name = PAD_BPI_BUS5; __Ppid = "23"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_66; __SlotChannel[2] = Slot5.DP_44; __SlotChannel[3] = Slot6.DP_184; __SlotChannel[4] = Slot6.DP_82; }
	}
	__Pin { __Name = PAD_BPI_BUS6; __Ppid = "24"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_29; __SlotChannel[2] = Slot5.DP_19; __SlotChannel[3] = Slot14.DP_16; __SlotChannel[4] = Slot6.DP_51; }
	}
	__Pin { __Name = PAD_BPI_BUS7; __Ppid = "25"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_140; __SlotChannel[2] = Slot5.DP_129; __SlotChannel[3] = Slot6.DP_13; __SlotChannel[4] = Slot6.DP_96; }
	}
	__Pin { __Name = PAD_BPI_BUS8; __Ppid = "26"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_26; __SlotChannel[2] = Slot2.DP_56; __SlotChannel[3] = Slot6.DP_19; __SlotChannel[4] = Slot6.DP_133; }
	}
	__Pin { __Name = PAD_BPI_BUS9; __Ppid = "27"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_52; __SlotChannel[2] = Slot5.DP_45; __SlotChannel[3] = Slot6.DP_39; __SlotChannel[4] = Slot6.DP_68; }
	}
	__Pin { __Name = PAD_RA0; __Ppid = "28"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_18; __SlotChannel[2] = Slot9.DP_104; __SlotChannel[3] = Slot14.DP_131; __SlotChannel[4] = Slot2.DP_11; }
	}
	__Pin { __Name = PAD_RA1; __Ppid = "29"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_143; __SlotChannel[2] = Slot9.DP_91; __SlotChannel[3] = Slot13.DP_37; __SlotChannel[4] = Slot6.DP_36; }
	}
	__Pin { __Name = PAD_RA2; __Ppid = "30"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_12; __SlotChannel[2] = Slot5.DP_106; __SlotChannel[3] = Slot13.DP_14; __SlotChannel[4] = Slot2.DP_10; }
	}
	__Pin { __Name = PAD_RA3; __Ppid = "31"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_4; __SlotChannel[2] = Slot9.DP_90; __SlotChannel[3] = Slot13.DP_74; __SlotChannel[4] = Slot2.DP_3; }
	}
	__Pin { __Name = PAD_RA4; __Ppid = "32"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_13; __SlotChannel[2] = Slot5.DP_98; __SlotChannel[3] = Slot14.DP_139; __SlotChannel[4] = Slot2.DP_12; }
	}
	__Pin { __Name = PAD_RA5; __Ppid = "33"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_57; __SlotChannel[2] = Slot9.DP_119; __SlotChannel[3] = Slot13.DP_28; __SlotChannel[4] = Slot2.DP_26; }
	}
	__Pin { __Name = PAD_RA6; __Ppid = "34"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_38; __SlotChannel[2] = Slot5.DP_120; __SlotChannel[3] = Slot13.DP_134; __SlotChannel[4] = Slot2.DP_32; }
	}
	__Pin { __Name = PAD_RA7; __Ppid = "35"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_3; __SlotChannel[2] = Slot9.DP_156; __SlotChannel[3] = Slot13.DP_31; __SlotChannel[4] = Slot6.DP_16; }
	}
	__Pin { __Name = PAD_RA8; __Ppid = "36"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_11; __SlotChannel[2] = Slot9.DP_157; __SlotChannel[3] = Slot13.DP_23; __SlotChannel[4] = Slot2.DP_70; }
	}
	__Pin { __Name = PAD_RA9; __Ppid = "37"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_32; __SlotChannel[2] = Slot5.DP_112; __SlotChannel[3] = Slot13.DP_142; __SlotChannel[4] = Slot2.DP_64; }
	}
	__Pin { __Name = PAD_CAM_CLK0; __Ppid = "38"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_53; __SlotChannel[2] = Slot5.DP_191; __SlotChannel[3] = Slot6.DP_44; __SlotChannel[4] = Slot2.DP_169; }
	}
	__Pin { __Name = PAD_CAM_CLK1; __Ppid = "39"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_47; __SlotChannel[2] = Slot5.DP_177; __SlotChannel[3] = Slot6.DP_45; __SlotChannel[4] = Slot6.DP_46; }
	}
	__Pin { __Name = PAD_CAM_PDN0; __Ppid = "40"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_92; __SlotChannel[2] = Slot5.DP_178; __SlotChannel[3] = Slot14.DP_82; __SlotChannel[4] = Slot2.DP_163; }
	}
	__Pin { __Name = PAD_CAM_PDN1; __Ppid = "41"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_113; __SlotChannel[2] = Slot5.DP_62; __SlotChannel[3] = Slot14.DP_182; __SlotChannel[4] = Slot2.DP_155; }
	}
	__Pin { __Name = PAD_CAM_RST0; __Ppid = "42"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_6; __SlotChannel[2] = Slot5.DP_169; __SlotChannel[3] = Slot6.DP_136; __SlotChannel[4] = Slot2.DP_178; }
	}
	__Pin { __Name = PAD_CAM_RST1; __Ppid = "43"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_99; __SlotChannel[2] = Slot5.DP_172; __SlotChannel[3] = Slot14.DP_101; __SlotChannel[4] = Slot2.DP_164; }
	}
	__Pin { __Name = PAD_CHD_DM_P0; __Ppid = "44"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_73; __SlotChannel[2] = Slot13.DP_171; __SlotChannel[3] = Slot14.DP_105; __SlotChannel[4] = Slot6.DP_120; }
	}
	__Pin { __Name = PAD_CHD_DP_P0; __Ppid = "45"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_81; __SlotChannel[2] = Slot5.DP_102; __SlotChannel[3] = Slot14.DP_98; __SlotChannel[4] = Slot6.DP_112; }
	}
	__Pin { __Name = PAD_RCKE; __Ppid = "46"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_26; __SlotChannel[2] = Slot9.DP_118; __SlotChannel[3] = Slot13.DP_20; __SlotChannel[4] = Slot2.DP_18; }
	}
	__Pin { __Name = PAD_RRAS_; __Ppid = "47"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_10; __SlotChannel[2] = Slot5.DP_144; __SlotChannel[3] = Slot14.DP_72; __SlotChannel[4] = Slot6.DP_8; }
	}
	__Pin { __Name = PAD_RCLK0_; __Ppid = "48"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_46; __SlotChannel[2] = Slot9.DP_170; __SlotChannel[3] = Slot13.DP_128; __SlotChannel[4] = Slot6.DP_2; }
	}
	__Pin { __Name = PAD_RCLK0; __Ppid = "49"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_24; __SlotChannel[2] = Slot5.DP_81; __SlotChannel[3] = Slot13.DP_95; __SlotChannel[4] = Slot2.DP_92; }
	}
	__Pin { __Name = PAD_RCS_; __Ppid = "50"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_135; __SlotChannel[2] = Slot5.DP_94; __SlotChannel[3] = Slot13.DP_68; __SlotChannel[4] = Slot6.DP_30; }
	}
	__Pin { __Name = PAD_RCS1_; __Ppid = "51"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_19; __SlotChannel[2] = Slot9.DP_105; __SlotChannel[3] = Slot14.DP_65; __SlotChannel[4] = Slot6.DP_22; }
	}
	__Pin { __Name = VDD_EMI_VREF; __Ppid = "52"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_88; __SlotChannel[2] = Slot5.DP_109; __SlotChannel[3] = Slot13.DP_162; __SlotChannel[4] = Slot2.DP_29; }
	}
	__Pin { __Name = PAD_DET_BPI0; __Ppid = "53"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_17; __SlotChannel[2] = Slot5.DP_48; __SlotChannel[3] = Slot14.DP_168; __SlotChannel[4] = Slot6.DP_182; }
	}
	__Pin { __Name = PAD_DET_BPI1; __Ppid = "54"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_22; __SlotChannel[2] = Slot5.DP_28; __SlotChannel[3] = Slot6.DP_118; __SlotChannel[4] = Slot2.DP_57; }
	}
	__Pin { __Name = PAD_DISP_PWM; __Ppid = "55"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_115; __SlotChannel[2] = Slot9.DP_151; __SlotChannel[3] = Slot14.DP_147; __SlotChannel[4] = Slot6.DP_114; }
	}
	__Pin { __Name = PAD_DPI_CK; __Ppid = "56"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_5; __SlotChannel[2] = Slot9.DP_100; __SlotChannel[3] = Slot6.DP_47; __SlotChannel[4] = Slot6.DP_134; }
	}
	__Pin { __Name = PAD_DPI_D0; __Ppid = "57"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_174; __SlotChannel[2] = Slot9.DP_48; __SlotChannel[3] = Slot14.DP_189; __SlotChannel[4] = Slot6.DP_181; }
	}
	__Pin { __Name = PAD_DPI_D1; __Ppid = "58"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_121; __SlotChannel[2] = Slot9.DP_188; __SlotChannel[3] = Slot14.DP_132; __SlotChannel[4] = Slot2.DP_126; }
	}
	__Pin { __Name = PAD_DPI_D10; __Ppid = "59"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_13; __SlotChannel[2] = Slot9.DP_158; __SlotChannel[3] = Slot14.DP_31; __SlotChannel[4] = Slot2.DP_118; }
	}
	__Pin { __Name = PAD_DPI_D11; __Ppid = "60"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_25; __SlotChannel[2] = Slot5.DP_67; __SlotChannel[3] = Slot14.DP_23; __SlotChannel[4] = Slot6.DP_17; }
	}
	__Pin { __Name = PAD_DPI_D2; __Ppid = "61"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_161; __SlotChannel[2] = Slot9.DP_108; __SlotChannel[3] = Slot14.DP_181; __SlotChannel[4] = Slot6.DP_189; }
	}
	__Pin { __Name = PAD_DPI_D3; __Ppid = "62"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_126; __SlotChannel[2] = Slot9.DP_179; __SlotChannel[3] = Slot14.DP_80; __SlotChannel[4] = Slot2.DP_145; }
	}
	__Pin { __Name = PAD_DPI_D4; __Ppid = "63"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_153; __SlotChannel[2] = Slot9.DP_122; __SlotChannel[3] = Slot14.DP_167; __SlotChannel[4] = Slot6.DP_160; }
	}
	__Pin { __Name = PAD_DPI_D5; __Ppid = "64"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_123; __SlotChannel[2] = Slot9.DP_114; __SlotChannel[3] = Slot14.DP_175; __SlotChannel[4] = Slot6.DP_166; }
	}
	__Pin { __Name = PAD_DPI_D6; __Ppid = "65"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_138; __SlotChannel[2] = Slot5.DP_141; __SlotChannel[3] = Slot14.DP_183; __SlotChannel[4] = Slot2.DP_156; }
	}
	__Pin { __Name = PAD_DPI_D7; __Ppid = "66"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_27; __SlotChannel[2] = Slot9.DP_164; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot6.DP_9; }
	}
	__Pin { __Name = PAD_DPI_D8; __Ppid = "67"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_33; __SlotChannel[2] = Slot5.DP_68; __SlotChannel[3] = Slot14.DP_17; __SlotChannel[4] = Slot2.DP_119; }
	}
	__Pin { __Name = PAD_DPI_D9; __Ppid = "68"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_1; __SlotChannel[2] = Slot5.DP_86; __SlotChannel[3] = Slot14.DP_191; __SlotChannel[4] = Slot6.DP_23; }
	}
	__Pin { __Name = PAD_DPI_DE; __Ppid = "69"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_7; __SlotChannel[2] = Slot9.DP_144; __SlotChannel[3] = Slot14.DP_37; __SlotChannel[4] = Slot6.DP_31; }
	}
	__Pin { __Name = PAD_DPI_HSYNC; __Ppid = "70"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_84; __SlotChannel[2] = Slot5.DP_74; __SlotChannel[3] = Slot14.DP_177; __SlotChannel[4] = Slot6.DP_56; }
	}
	__Pin { __Name = PAD_DPI_VSYNC; __Ppid = "71"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_19; __SlotChannel[2] = Slot5.DP_82; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot6.DP_128; }
	}
	__Pin { __Name = PAD_RDQ0; __Ppid = "72"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_15; __SlotChannel[2] = Slot9.DP_58; __SlotChannel[3] = Slot14.DP_99; __SlotChannel[4] = Slot2.DP_85; }
	}
	__Pin { __Name = PAD_RDQ2; __Ppid = "73"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_29; __SlotChannel[2] = Slot9.DP_135; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot5.DP_157; }
	}
	__Pin { __Name = PAD_RDQ12; __Ppid = "74"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_55; __SlotChannel[2] = Slot5.DP_24; __SlotChannel[3] = Slot13.DP_190; __SlotChannel[4] = Slot5.DP_104; }
	}
	__Pin { __Name = PAD_RDQ10; __Ppid = "75"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_56; __SlotChannel[2] = Slot5.DP_25; __SlotChannel[3] = Slot14.DP_21; __SlotChannel[4] = Slot5.DP_105; }
	}
	__Pin { __Name = PAD_RDQ11; __Ppid = "76"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_125; __SlotChannel[2] = Slot9.DP_97; __SlotChannel[3] = Slot14.DP_29; __SlotChannel[4] = Slot5.DP_91; }
	}
	__Pin { __Name = PAD_RDQ15; __Ppid = "77"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_128; __SlotChannel[2] = Slot9.DP_111; __SlotChannel[3] = Slot14.DP_41; __SlotChannel[4] = Slot2.DP_61; }
	}
	__Pin { __Name = PAD_RDQ14; __Ppid = "78"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_145; __SlotChannel[2] = Slot9.DP_117; __SlotChannel[3] = Slot14.DP_138; __SlotChannel[4] = Slot2.DP_53; }
	}
	__Pin { __Name = PAD_RDQ13; __Ppid = "79"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_155; __SlotChannel[2] = Slot9.DP_125; __SlotChannel[3] = Slot14.DP_186; __SlotChannel[4] = Slot5.DP_90; }
	}
	__Pin { __Name = PAD_RDQ23; __Ppid = "80"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_83; __SlotChannel[2] = Slot9.DP_137; __SlotChannel[3] = Slot14.DP_39; __SlotChannel[4] = Slot2.DP_37; }
	}
	__Pin { __Name = PAD_RDQ16; __Ppid = "81"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_16; __SlotChannel[2] = Slot9.DP_59; __SlotChannel[3] = Slot13.DP_51; __SlotChannel[4] = Slot2.DP_4; }
	}
	__Pin { __Name = PAD_RDQ17; __Ppid = "82"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_17; __SlotChannel[2] = Slot5.DP_84; __SlotChannel[3] = Slot14.DP_53; __SlotChannel[4] = Slot2.DP_31; }
	}
	__Pin { __Name = PAD_RDQ19; __Ppid = "83"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_23; __SlotChannel[2] = Slot9.DP_136; __SlotChannel[3] = Slot14.DP_47; __SlotChannel[4] = Slot5.DP_184; }
	}
	__Pin { __Name = PAD_RDQ1; __Ppid = "84"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_22; __SlotChannel[2] = Slot5.DP_79; __SlotChannel[3] = Slot14.DP_93; __SlotChannel[4] = Slot2.DP_51; }
	}
	__Pin { __Name = PAD_RDQ20; __Ppid = "85"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_7; __SlotChannel[2] = Slot5.DP_85; __SlotChannel[3] = Slot13.DP_43; __SlotChannel[4] = Slot5.DP_185; }
	}
	__Pin { __Name = PAD_RDQ18; __Ppid = "86"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_75; __SlotChannel[2] = Slot5.DP_92; __SlotChannel[3] = Slot13.DP_6; __SlotChannel[4] = Slot6.DP_50; }
	}
	__Pin { __Name = PAD_RDQ22; __Ppid = "87"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_97; __SlotChannel[2] = Slot5.DP_78; __SlotChannel[3] = Slot14.DP_19; __SlotChannel[4] = Slot2.DP_43; }
	}
	__Pin { __Name = PAD_RDQ21; __Ppid = "88"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_8; __SlotChannel[2] = Slot9.DP_76; __SlotChannel[3] = Slot14.DP_61; __SlotChannel[4] = Slot2.DP_23; }
	}
	__Pin { __Name = PAD_RDQ24; __Ppid = "89"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_169; __SlotChannel[2] = Slot9.DP_163; __SlotChannel[3] = Slot14.DP_67; __SlotChannel[4] = Slot2.DP_8; }
	}
	__Pin { __Name = PAD_RDQ25; __Ppid = "90"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_72; __SlotChannel[2] = Slot9.DP_155; __SlotChannel[3] = Slot14.DP_130; __SlotChannel[4] = Slot5.DP_77; }
	}
	__Pin { __Name = PAD_RDQ28; __Ppid = "91"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_134; __SlotChannel[2] = Slot5.DP_138; __SlotChannel[3] = Slot14.DP_178; __SlotChannel[4] = Slot2.DP_47; }
	}
	__Pin { __Name = PAD_RDQ30; __Ppid = "92"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_142; __SlotChannel[2] = Slot5.DP_3; __SlotChannel[3] = Slot14.DP_172; __SlotChannel[4] = Slot5.DP_76; }
	}
	__Pin { __Name = PAD_RDQ27; __Ppid = "93"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_63; __SlotChannel[2] = Slot5.DP_10; __SlotChannel[3] = Slot14.DP_63; __SlotChannel[4] = Slot2.DP_124; }
	}
	__Pin { __Name = PAD_RDQ26; __Ppid = "94"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_68; __SlotChannel[2] = Slot5.DP_9; __SlotChannel[3] = Slot14.DP_164; __SlotChannel[4] = Slot2.DP_154; }
	}
	__Pin { __Name = PAD_RDQ4; __Ppid = "95"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_103; __SlotChannel[2] = Slot9.DP_129; __SlotChannel[3] = Slot13.DP_168; __SlotChannel[4] = Slot2.DP_139; }
	}
	__Pin { __Name = PAD_RDQ29; __Ppid = "96"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_51; __SlotChannel[2] = Slot5.DP_130; __SlotChannel[3] = Slot14.DP_141; __SlotChannel[4] = Slot2.DP_39; }
	}
	__Pin { __Name = PAD_RDQ31; __Ppid = "97"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_163; __SlotChannel[2] = Slot9.DP_149; __SlotChannel[3] = Slot14.DP_133; __SlotChannel[4] = Slot2.DP_148; }
	}
	__Pin { __Name = PAD_RDQ5; __Ppid = "98"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_30; __SlotChannel[2] = Slot9.DP_69; __SlotChannel[3] = Slot13.DP_176; __SlotChannel[4] = Slot2.DP_65; }
	}
	__Pin { __Name = PAD_RDQ3; __Ppid = "99"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_21; __SlotChannel[2] = Slot9.DP_57; __SlotChannel[3] = Slot14.DP_85; __SlotChannel[4] = Slot5.DP_156; }
	}
	__Pin { __Name = PAD_RDQ6; __Ppid = "100"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_41; __SlotChannel[2] = Slot9.DP_83; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot5.DP_118; }
	}
	__Pin { __Name = PAD_RDQ7; __Ppid = "101"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_151; __SlotChannel[2] = Slot9.DP_75; __SlotChannel[3] = Slot13.DP_182; __SlotChannel[4] = Slot5.DP_119; }
	}
	__Pin { __Name = PAD_RDQ8; __Ppid = "102"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_117; __SlotChannel[2] = Slot9.DP_89; __SlotChannel[3] = Slot14.DP_79; __SlotChannel[4] = Slot2.DP_131; }
	}
	__Pin { __Name = PAD_RDQ9; __Ppid = "103"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_50; __SlotChannel[2] = Slot5.DP_71; __SlotChannel[3] = Slot13.DP_0; __SlotChannel[4] = Slot2.DP_102; }
	}
	__Pin { __Name = PAD_RDQM0; __Ppid = "104"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_35; __SlotChannel[2] = Slot9.DP_143; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot2.DP_96; }
	}
	__Pin { __Name = PAD_RDQM1; __Ppid = "105"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_49; __SlotChannel[2] = Slot9.DP_103; __SlotChannel[3] = Slot14.DP_71; __SlotChannel[4] = Slot2.DP_110; }
	}
	__Pin { __Name = PAD_RDQM2; __Ppid = "106"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_36; __SlotChannel[2] = Slot5.DP_33; __SlotChannel[3] = Slot13.DP_147; __SlotChannel[4] = Slot2.DP_49; }
	}
	__Pin { __Name = PAD_RDQM3; __Ppid = "107"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_133; __SlotChannel[2] = Slot9.DP_169; __SlotChannel[3] = Slot14.DP_60; __SlotChannel[4] = Slot2.DP_2; }
	}
	__Pin { __Name = PAD_RDQS0_; __Ppid = "108"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_154; __SlotChannel[2] = Slot5.DP_108; __SlotChannel[3] = Slot14.DP_56; __SlotChannel[4] = Slot6.DP_124; }
	}
	__Pin { __Name = PAD_RDQS0; __Ppid = "109"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_101; __SlotChannel[2] = Slot5.DP_55; __SlotChannel[3] = Slot14.DP_102; __SlotChannel[4] = Slot2.DP_138; }
	}
	__Pin { __Name = PAD_RDQS1_; __Ppid = "110"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_80; __SlotChannel[2] = Slot5.DP_11; __SlotChannel[3] = Slot14.DP_35; __SlotChannel[4] = Slot2.DP_116; }
	}
	__Pin { __Name = PAD_RDQS1; __Ppid = "111"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_162; __SlotChannel[2] = Slot5.DP_142; __SlotChannel[3] = Slot14.DP_97; __SlotChannel[4] = Slot2.DP_71; }
	}
	__Pin { __Name = PAD_RDQS2_; __Ppid = "112"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_1; __SlotChannel[2] = Slot9.DP_77; __SlotChannel[3] = Slot14.DP_107; __SlotChannel[4] = Slot6.DP_42; }
	}
	__Pin { __Name = PAD_RDQS2; __Ppid = "113"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_67; __SlotChannel[2] = Slot5.DP_15; __SlotChannel[3] = Slot14.DP_110; __SlotChannel[4] = Slot2.DP_130; }
	}
	__Pin { __Name = PAD_RDQS3_; __Ppid = "114"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_141; __SlotChannel[2] = Slot5.DP_17; __SlotChannel[3] = Slot14.DP_52; __SlotChannel[4] = Slot2.DP_27; }
	}
	__Pin { __Name = PAD_RDQS3; __Ppid = "115"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_87; __SlotChannel[2] = Slot5.DP_114; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot6.DP_73; }
	}
	__Pin { __Name = PAD_DRVBUS; __Ppid = "116"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_127; __SlotChannel[2] = Slot9.DP_173; __SlotChannel[3] = Slot14.DP_153; __SlotChannel[4] = Slot6.DP_152; }
	}
	__Pin { __Name = PAD_DSI_TE; __Ppid = "117"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_86; __SlotChannel[2] = Slot9.DP_145; __SlotChannel[3] = Slot14.DP_146; __SlotChannel[4] = Slot6.DP_146; }
	}
	__Pin { __Name = PAD_EINT0; __Ppid = "118"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_152; __SlotChannel[2] = Slot5.DP_99; __SlotChannel[3] = Slot6.DP_60; __SlotChannel[4] = Slot2.DP_54; }
	}
	__Pin { __Name = PAD_EINT1; __Ppid = "119"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_54; __SlotChannel[2] = Slot5.DP_145; __SlotChannel[3] = Slot6.DP_93; __SlotChannel[4] = Slot2.DP_20; }
	}
	__Pin { __Name = PAD_EINT10; __Ppid = "120"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_95; __SlotChannel[2] = Slot5.DP_70; __SlotChannel[3] = Slot6.DP_83; __SlotChannel[4] = Slot6.DP_167; }
	}
	__Pin { __Name = PAD_EINT11; __Ppid = "121"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_85; __SlotChannel[2] = Slot13.DP_76; __SlotChannel[3] = Slot14.DP_32; __SlotChannel[4] = Slot6.DP_21; }
	}
	__Pin { __Name = PAD_EINT12; __Ppid = "122"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_11; __SlotChannel[2] = Slot9.DP_86; __SlotChannel[3] = Slot14.DP_91; __SlotChannel[4] = Slot6.DP_103; }
	}
	__Pin { __Name = PAD_EINT2; __Ppid = "123"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_159; __SlotChannel[2] = Slot5.DP_187; __SlotChannel[3] = Slot6.DP_40; __SlotChannel[4] = Slot2.DP_113; }
	}
	__Pin { __Name = PAD_EINT3; __Ppid = "124"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_112; __SlotChannel[2] = Slot5.DP_117; __SlotChannel[3] = Slot14.DP_142; __SlotChannel[4] = Slot2.DP_97; }
	}
	__Pin { __Name = PAD_EINT4; __Ppid = "125"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_147; __SlotChannel[2] = Slot9.DP_44; __SlotChannel[3] = Slot6.DP_164; __SlotChannel[4] = Slot6.DP_148; }
	}
	__Pin { __Name = PAD_EINT5; __Ppid = "126"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_121; __SlotChannel[2] = Slot5.DP_186; __SlotChannel[3] = Slot14.DP_74; __SlotChannel[4] = Slot2.DP_117; }
	}
	__Pin { __Name = PAD_EINT6; __Ppid = "127"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_72; __SlotChannel[2] = Slot5.DP_155; __SlotChannel[3] = Slot6.DP_76; __SlotChannel[4] = Slot6.DP_190; }
	}
	__Pin { __Name = PAD_EINT7; __Ppid = "128"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_153; __SlotChannel[2] = Slot9.DP_45; __SlotChannel[3] = Slot6.DP_69; __SlotChannel[4] = Slot2.DP_137; }
	}
	__Pin { __Name = PAD_EINT8; __Ppid = "129"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_139; __SlotChannel[2] = Slot5.DP_54; __SlotChannel[3] = Slot14.DP_176; __SlotChannel[4] = Slot6.DP_52; }
	}
	__Pin { __Name = PAD_EINT9; __Ppid = "130"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_14; __SlotChannel[2] = Slot2.DP_101; __SlotChannel[3] = Slot6.DP_186; __SlotChannel[4] = Slot6.DP_38; }
	}
	__Pin { __Name = PAD_F2W_CLK; __Ppid = "131"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_27; __SlotChannel[2] = Slot5.DP_64; __SlotChannel[3] = Slot6.DP_178; __SlotChannel[4] = Slot6.DP_176; }
	}
	__Pin { __Name = PAD_F2W_DATA; __Ppid = "132"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_28; __SlotChannel[2] = Slot5.DP_150; __SlotChannel[3] = Slot14.DP_123; __SlotChannel[4] = Slot2.DP_38; }
	}
	__Pin { __Name = PAD_GPS_RXIN; __Ppid = "133"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_98; __SlotChannel[2] = Slot13.DP_184; __SlotChannel[3] = Slot13.DP_81; __SlotChannel[4] = Slot5.DP_170; }
	}
	__Pin { __Name = PAD_GPS_RXIP; __Ppid = "134"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_131; __SlotChannel[2] = Slot5.DP_96; __SlotChannel[3] = Slot13.DP_87; __SlotChannel[4] = Slot5.DP_171; }
	}
	__Pin { __Name = PAD_GPS_RXQN; __Ppid = "135"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_120; __SlotChannel[2] = Slot9.DP_191; __SlotChannel[3] = Slot14.DP_49; __SlotChannel[4] = Slot2.DP_9; }
	}
	__Pin { __Name = PAD_GPS_RXQP; __Ppid = "136"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_80; __SlotChannel[2] = Slot5.DP_31; __SlotChannel[3] = Slot14.DP_55; __SlotChannel[4] = Slot2.DP_17; }
	}
	__Pin { __Name = PAD_IDDIG; __Ppid = "137"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_152; __SlotChannel[2] = Slot9.DP_165; __SlotChannel[3] = Slot14.DP_127; __SlotChannel[4] = Slot6.DP_127; }
	}
	__Pin { __Name = PAD_INT_SIM1; __Ppid = "138"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_109; __SlotChannel[2] = Slot9.DP_127; __SlotChannel[3] = Slot14.DP_161; __SlotChannel[4] = Slot6.DP_175; }
	}
	__Pin { __Name = PAD_INT_SIM2; __Ppid = "139"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_145; __SlotChannel[2] = Slot9.DP_187; __SlotChannel[3] = Slot14.DP_66; __SlotChannel[4] = Slot6.DP_100; }
	}
	__Pin { __Name = PAD_KPCOL0; __Ppid = "140"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_66; __SlotChannel[2] = Slot5.DP_113; __SlotChannel[3] = Slot6.DP_138; __SlotChannel[4] = Slot2.DP_48; }
	}
	__Pin { __Name = PAD_KPCOL1; __Ppid = "141"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_140; __SlotChannel[2] = Slot5.DP_165; __SlotChannel[3] = Slot6.DP_79; __SlotChannel[4] = Slot2.DP_40; }
	}
	__Pin { __Name = PAD_KPROW0; __Ppid = "142"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_146; __SlotChannel[2] = Slot5.DP_107; __SlotChannel[3] = Slot6.DP_130; __SlotChannel[4] = Slot2.DP_62; }
	}
	__Pin { __Name = PAD_KPROW1; __Ppid = "143"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_173; __SlotChannel[2] = Slot5.DP_173; __SlotChannel[3] = Slot6.DP_48; __SlotChannel[4] = Slot2.DP_107; }
	}
	__Pin { __Name = PAD_LCM_RST; __Ppid = "144"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_146; __SlotChannel[2] = Slot9.DP_159; __SlotChannel[3] = Slot14.DP_62; __SlotChannel[4] = Slot6.DP_122; }
	}
	__Pin { __Name = PAD_MAIN_X26M_IN; __Ppid = "145"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_110; __SlotChannel[2] = Slot2.DP_1; __SlotChannel[3] = Slot14.DP_34; __SlotChannel[4] = Slot6.DP_147; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_0; __Ppid = "146"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_12; __SlotChannel[2] = Slot2.DP_128; __SlotChannel[3] = Slot6.DP_5; __SlotChannel[4] = Slot2.DP_90; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_1; __Ppid = "147"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_49; __SlotChannel[2] = Slot5.DP_57; __SlotChannel[3] = Slot6.DP_171; __SlotChannel[4] = Slot6.DP_88; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_2; __Ppid = "148"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_40; __SlotChannel[2] = Slot2.DP_74; __SlotChannel[3] = Slot14.DP_148; __SlotChannel[4] = Slot2.DP_44; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_3; __Ppid = "149"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_16; __SlotChannel[2] = Slot5.DP_14; __SlotChannel[3] = Slot6.DP_157; __SlotChannel[4] = Slot2.DP_59; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_0; __Ppid = "150"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_55; __SlotChannel[2] = Slot5.DP_5; __SlotChannel[3] = Slot14.DP_36; __SlotChannel[4] = Slot6.DP_87; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_1; __Ppid = "151"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_18; __SlotChannel[2] = Slot5.DP_13; __SlotChannel[3] = Slot14.DP_30; __SlotChannel[4] = Slot6.DP_102; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_2; __Ppid = "152"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_3; __SlotChannel[2] = Slot5.DP_20; __SlotChannel[3] = Slot6.DP_156; __SlotChannel[4] = Slot6.DP_154; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_3; __Ppid = "153"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_63; __SlotChannel[2] = Slot5.DP_75; __SlotChannel[3] = Slot14.DP_124; __SlotChannel[4] = Slot2.DP_58; }
	}
	__Pin { __Name = PAD_MSDC0_CLK; __Ppid = "154"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_126; __SlotChannel[2] = Slot5.DP_51; __SlotChannel[3] = Slot14.DP_156; __SlotChannel[4] = Slot5.DP_59; }
	}
	__Pin { __Name = PAD_MSDC0_CMD; __Ppid = "155"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_102; __SlotChannel[2] = Slot5.DP_46; __SlotChannel[3] = Slot14.DP_150; __SlotChannel[4] = Slot2.DP_19; }
	}
	__Pin { __Name = PAD_MSDC0_DAT0; __Ppid = "156"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_123; __SlotChannel[2] = Slot13.DP_185; __SlotChannel[3] = Slot14.DP_170; __SlotChannel[4] = Slot2.DP_22; }
	}
	__Pin { __Name = PAD_MSDC0_DAT1; __Ppid = "157"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_116; __SlotChannel[2] = Slot5.DP_38; __SlotChannel[3] = Slot14.DP_144; __SlotChannel[4] = Slot2.DP_30; }
	}
	__Pin { __Name = PAD_MSDC0_DAT2; __Ppid = "158"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_109; __SlotChannel[2] = Slot5.DP_23; __SlotChannel[3] = Slot14.DP_158; __SlotChannel[4] = Slot2.DP_33; }
	}
	__Pin { __Name = PAD_MSDC0_DAT3; __Ppid = "159"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_183; __SlotChannel[2] = Slot5.DP_37; __SlotChannel[3] = Slot14.DP_120; __SlotChannel[4] = Slot2.DP_13; }
	}
	__Pin { __Name = PAD_MSDC0_DAT4; __Ppid = "160"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_110; __SlotChannel[2] = Slot5.DP_1; __SlotChannel[3] = Slot14.DP_87; __SlotChannel[4] = Slot2.DP_16; }
	}
	__Pin { __Name = PAD_MSDC0_DAT5; __Ppid = "161"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_148; __SlotChannel[2] = Slot5.DP_18; __SlotChannel[3] = Slot14.DP_106; __SlotChannel[4] = Slot2.DP_176; }
	}
	__Pin { __Name = PAD_MSDC0_DAT6; __Ppid = "162"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_124; __SlotChannel[2] = Slot5.DP_32; __SlotChannel[3] = Slot14.DP_157; __SlotChannel[4] = Slot2.DP_168; }
	}
	__Pin { __Name = PAD_MSDC0_DAT7; __Ppid = "163"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_121; __SlotChannel[2] = Slot5.DP_26; __SlotChannel[3] = Slot14.DP_46; __SlotChannel[4] = Slot5.DP_58; }
	}
	__Pin { __Name = PAD_MSDC0_DSL; __Ppid = "164"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_115; __SlotChannel[2] = Slot5.DP_7; __SlotChannel[3] = Slot14.DP_185; __SlotChannel[4] = Slot5.DP_136; }
	}
	__Pin { __Name = PAD_MSDC0_RSTB; __Ppid = "165"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_191; __SlotChannel[2] = Slot5.DP_43; __SlotChannel[3] = Slot14.DP_112; __SlotChannel[4] = Slot2.DP_5; }
	}
	__Pin { __Name = PAD_MSDC1_CLK; __Ppid = "166"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_144; __SlotChannel[2] = Slot13.DP_45; __SlotChannel[3] = Slot14.DP_83; __SlotChannel[4] = Slot6.DP_24; }
	}
	__Pin { __Name = PAD_MSDC1_CMD; __Ppid = "167"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_131; __SlotChannel[2] = Slot5.DP_36; __SlotChannel[3] = Slot14.DP_89; __SlotChannel[4] = Slot6.DP_41; }
	}
	__Pin { __Name = PAD_MSDC1_DAT0; __Ppid = "168"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_158; __SlotChannel[2] = Slot5.DP_162; __SlotChannel[3] = Slot14.DP_26; __SlotChannel[4] = Slot6.DP_183; }
	}
	__Pin { __Name = PAD_MSDC1_DAT1; __Ppid = "169"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_60; __SlotChannel[2] = Slot5.DP_88; __SlotChannel[3] = Slot14.DP_92; __SlotChannel[4] = Slot6.DP_106; }
	}
	__Pin { __Name = PAD_MSDC1_DAT2; __Ppid = "170"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_53; __SlotChannel[2] = Slot5.DP_29; __SlotChannel[3] = Slot14.DP_75; __SlotChannel[4] = Slot6.DP_191; }
	}
	__Pin { __Name = PAD_MSDC1_DAT3; __Ppid = "171"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_61; __SlotChannel[2] = Slot5.DP_168; __SlotChannel[3] = Slot14.DP_103; __SlotChannel[4] = Slot2.DP_185; }
	}
	__Pin { __Name = PAD_PA_VM0; __Ppid = "172"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_73; __SlotChannel[2] = Slot5.DP_103; __SlotChannel[3] = Slot14.DP_134; __SlotChannel[4] = Slot2.DP_83; }
	}
	__Pin { __Name = PAD_PA_VM1; __Ppid = "173"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_9; __SlotChannel[2] = Slot5.DP_40; __SlotChannel[3] = Slot6.DP_104; __SlotChannel[4] = Slot2.DP_69; }
	}
	__Pin { __Name = PAD_PWM_A; __Ppid = "174"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_5; __SlotChannel[2] = Slot5.DP_151; __SlotChannel[3] = Slot6.DP_107; __SlotChannel[4] = Slot2.DP_6; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CK; __Ppid = "175"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_65; __SlotChannel[2] = Slot13.DP_58; __SlotChannel[3] = Slot14.DP_69; __SlotChannel[4] = Slot6.DP_25; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CSN; __Ppid = "176"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_139; __SlotChannel[2] = Slot5.DP_154; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot6.DP_177; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MI; __Ppid = "177"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_150; __SlotChannel[2] = Slot5.DP_30; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot6.DP_35; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MO; __Ppid = "178"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_78; __SlotChannel[2] = Slot5.DP_22; __SlotChannel[3] = Slot14.DP_143; __SlotChannel[4] = Slot6.DP_29; }
	}
	__Pin { __Name = PAD_RCN; __Ppid = "179"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_43; __SlotChannel[2] = Slot9.DP_150; __SlotChannel[3] = Slot14.DP_90; __SlotChannel[4] = Slot2.DP_84; }
	}
	__Pin { __Name = PAD_RCN_A; __Ppid = "180"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_64; __SlotChannel[2] = Slot5.DP_66; __SlotChannel[3] = Slot6.DP_97; __SlotChannel[4] = Slot2.DP_112; }
	}
	__Pin { __Name = PAD_RCP; __Ppid = "181"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_149; __SlotChannel[2] = Slot9.DP_94; __SlotChannel[3] = Slot14.DP_77; __SlotChannel[4] = Slot2.DP_78; }
	}
	__Pin { __Name = PAD_RCP_A; __Ppid = "182"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_25; __SlotChannel[2] = Slot9.DP_185; __SlotChannel[3] = Slot6.DP_89; __SlotChannel[4] = Slot6.DP_12; }
	}
	__Pin { __Name = PAD_RDN0; __Ppid = "183"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_96; __SlotChannel[2] = Slot13.DP_136; __SlotChannel[3] = Slot6.DP_58; __SlotChannel[4] = Slot2.DP_125; }
	}
	__Pin { __Name = PAD_RDN0_A; __Ppid = "184"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_78; __SlotChannel[2] = Slot2.DP_109; __SlotChannel[3] = Slot6.DP_57; __SlotChannel[4] = Slot6.DP_32; }
	}
	__Pin { __Name = PAD_RDN1; __Ppid = "185"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_37; __SlotChannel[2] = Slot9.DP_172; __SlotChannel[3] = Slot14.DP_73; __SlotChannel[4] = Slot2.DP_183; }
	}
	__Pin { __Name = PAD_RDN1_A; __Ppid = "186"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_85; __SlotChannel[2] = Slot5.DP_140; __SlotChannel[3] = Slot6.DP_143; __SlotChannel[4] = Slot2.DP_150; }
	}
	__Pin { __Name = PAD_RDN2; __Ppid = "187"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_69; __SlotChannel[2] = Slot13.DP_44; __SlotChannel[3] = Slot14.DP_171; __SlotChannel[4] = Slot2.DP_144; }
	}
	__Pin { __Name = PAD_RDN3; __Ppid = "188"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_31; __SlotChannel[2] = Slot5.DP_190; __SlotChannel[3] = Slot14.DP_118; __SlotChannel[4] = Slot2.DP_106; }
	}
	__Pin { __Name = PAD_RDP0; __Ppid = "189"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_177; __SlotChannel[2] = Slot13.DP_59; __SlotChannel[3] = Slot6.DP_59; __SlotChannel[4] = Slot2.DP_149; }
	}
	__Pin { __Name = PAD_RDP0_A; __Ppid = "190"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_39; __SlotChannel[2] = Slot2.DP_115; __SlotChannel[3] = Slot6.DP_129; __SlotChannel[4] = Slot2.DP_158; }
	}
	__Pin { __Name = PAD_RDP1; __Ppid = "191"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_111; __SlotChannel[2] = Slot5.DP_133; __SlotChannel[3] = Slot14.DP_81; __SlotChannel[4] = Slot2.DP_191; }
	}
	__Pin { __Name = PAD_RDP1_A; __Ppid = "192"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_70; __SlotChannel[2] = Slot5.DP_164; __SlotChannel[3] = Slot6.DP_135; __SlotChannel[4] = Slot6.DP_26; }
	}
	__Pin { __Name = PAD_RDP2; __Ppid = "193"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_2; __SlotChannel[2] = Slot5.DP_35; __SlotChannel[3] = Slot14.DP_184; __SlotChannel[4] = Slot6.DP_18; }
	}
	__Pin { __Name = PAD_RDP3; __Ppid = "194"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_89; __SlotChannel[2] = Slot5.DP_49; __SlotChannel[3] = Slot14.DP_119; __SlotChannel[4] = Slot2.DP_98; }
	}
	__Pin { __Name = PAD_REFP; __Ppid = "195"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_124; __SlotChannel[2] = Slot2.DP_133; __SlotChannel[3] = Slot14.DP_28; __SlotChannel[4] = Slot6.DP_63; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_CK; __Ppid = "196"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_2; __SlotChannel[2] = Slot5.DP_69; __SlotChannel[3] = Slot14.DP_50; __SlotChannel[4] = Slot6.DP_67; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D0; __Ppid = "197"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_54; __SlotChannel[2] = Slot2.DP_134; __SlotChannel[3] = Slot14.DP_96; __SlotChannel[4] = Slot2.DP_79; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D1; __Ppid = "198"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_4; __SlotChannel[2] = Slot5.DP_0; __SlotChannel[3] = Slot14.DP_42; __SlotChannel[4] = Slot6.DP_110; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D2; __Ppid = "199"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_132; __SlotChannel[2] = Slot5.DP_143; __SlotChannel[3] = Slot6.DP_170; __SlotChannel[4] = Slot2.DP_77; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_EN; __Ppid = "200"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_62; __SlotChannel[2] = Slot5.DP_135; __SlotChannel[3] = Slot14.DP_51; __SlotChannel[4] = Slot6.DP_141; }
	}
	__Pin { __Name = PAD_RTC32K_CK; __Ppid = "201"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_116; __SlotChannel[2] = Slot5.DP_56; __SlotChannel[3] = Slot13.DP_148; __SlotChannel[4] = Slot6.DP_95; }
	}
	__Pin { __Name = PAD_SCL_APPM; __Ppid = "202"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_64; __SlotChannel[2] = Slot9.DP_178; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot2.DP_157; }
	}
	__Pin { __Name = PAD_SCL0; __Ppid = "203"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_161; __SlotChannel[2] = Slot5.DP_6; __SlotChannel[3] = Slot6.DP_172; __SlotChannel[4] = Slot2.DP_52; }
	}
	__Pin { __Name = PAD_SCL1; __Ppid = "204"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_65; __SlotChannel[2] = Slot5.DP_125; __SlotChannel[3] = Slot6.DP_77; __SlotChannel[4] = Slot2.DP_111; }
	}
	__Pin { __Name = PAD_SCL2; __Ppid = "205"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_84; __SlotChannel[2] = Slot5.DP_183; __SlotChannel[3] = Slot14.DP_88; __SlotChannel[4] = Slot2.DP_172; }
	}
	__Pin { __Name = PAD_SCL3; __Ppid = "206"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_98; __SlotChannel[2] = Slot5.DP_63; __SlotChannel[3] = Slot14.DP_18; __SlotChannel[4] = Slot6.DP_3; }
	}
	__Pin { __Name = PAD_SDA_APPM; __Ppid = "207"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_92; __SlotChannel[2] = Slot9.DP_186; __SlotChannel[3] = Slot14.DP_169; __SlotChannel[4] = Slot2.DP_170; }
	}
	__Pin { __Name = PAD_SDA0; __Ppid = "208"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_106; __SlotChannel[2] = Slot5.DP_149; __SlotChannel[3] = Slot14.DP_68; __SlotChannel[4] = Slot2.DP_103; }
	}
	__Pin { __Name = PAD_SDA1; __Ppid = "209"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_126; __SlotChannel[2] = Slot5.DP_111; __SlotChannel[3] = Slot6.DP_90; __SlotChannel[4] = Slot2.DP_89; }
	}
	__Pin { __Name = PAD_SDA2; __Ppid = "210"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_107; __SlotChannel[2] = Slot5.DP_132; __SlotChannel[3] = Slot14.DP_190; __SlotChannel[4] = Slot2.DP_177; }
	}
	__Pin { __Name = PAD_SDA3; __Ppid = "211"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_8; __SlotChannel[2] = Slot13.DP_118; __SlotChannel[3] = Slot14.DP_38; __SlotChannel[4] = Slot2.DP_76; }
	}
	__Pin { __Name = PAD_SIM1_SCLK; __Ppid = "212"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_120; __SlotChannel[2] = Slot5.DP_41; __SlotChannel[3] = Slot14.DP_155; __SlotChannel[4] = Slot6.DP_10; }
	}
	__Pin { __Name = PAD_SIM1_SIO; __Ppid = "213"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_112; __SlotChannel[2] = Slot5.DP_176; __SlotChannel[3] = Slot14.DP_149; __SlotChannel[4] = Slot2.DP_184; }
	}
	__Pin { __Name = PAD_SIM1_SRST; __Ppid = "214"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_106; __SlotChannel[2] = Slot5.DP_50; __SlotChannel[3] = Slot14.DP_163; __SlotChannel[4] = Slot2.DP_171; }
	}
	__Pin { __Name = PAD_SIM2_SCLK; __Ppid = "215"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_47; __SlotChannel[2] = Slot5.DP_182; __SlotChannel[3] = Slot14.DP_125; __SlotChannel[4] = Slot6.DP_55; }
	}
	__Pin { __Name = PAD_SIM2_SIO; __Ppid = "216"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_39; __SlotChannel[2] = Slot5.DP_42; __SlotChannel[3] = Slot14.DP_117; __SlotChannel[4] = Slot6.DP_49; }
	}
	__Pin { __Name = PAD_SIM2_SRST; __Ppid = "217"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_70; __SlotChannel[2] = Slot5.DP_100; __SlotChannel[3] = Slot14.DP_111; __SlotChannel[4] = Slot6.DP_11; }
	}
	__Pin { __Name = PAD_SPI_CLK; __Ppid = "218"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_160; __SlotChannel[2] = Slot5.DP_93; __SlotChannel[3] = Slot6.DP_53; __SlotChannel[4] = Slot2.DP_132; }
	}
	__Pin { __Name = PAD_SPI_CSB; __Ppid = "219"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_165; __SlotChannel[2] = Slot5.DP_179; __SlotChannel[3] = Slot6.DP_20; __SlotChannel[4] = Slot2.DP_121; }
	}
	__Pin { __Name = PAD_SPI_MI; __Ppid = "220"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_62; __SlotChannel[2] = Slot5.DP_121; __SlotChannel[3] = Slot6.DP_85; __SlotChannel[4] = Slot2.DP_28; }
	}
	__Pin { __Name = PAD_SPI_MO; __Ppid = "221"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_0; __SlotChannel[2] = Slot5.DP_159; __SlotChannel[3] = Slot6.DP_99; __SlotChannel[4] = Slot2.DP_14; }
	}
	__Pin { __Name = PAD_SRCLKENA0; __Ppid = "222"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_71; __SlotChannel[2] = Slot5.DP_148; __SlotChannel[3] = Slot14.DP_135; __SlotChannel[4] = Slot6.DP_169; }
	}
	__Pin { __Name = PAD_SRCLKENA1; __Ppid = "223"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_79; __SlotChannel[2] = Slot5.DP_21; __SlotChannel[3] = Slot14.DP_24; __SlotChannel[4] = Slot6.DP_64; }
	}
	__Pin { __Name = PAD_SRCLKENAI; __Ppid = "224"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_132; __SlotChannel[2] = Slot5.DP_126; __SlotChannel[3] = Slot6.DP_71; __SlotChannel[4] = Slot2.DP_34; }
	}
	__Pin { __Name = PAD_SYSRSTB; __Ppid = "225"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_164; __SlotChannel[2] = Slot5.DP_16; __SlotChannel[3] = Slot14.DP_129; __SlotChannel[4] = Slot6.DP_163; }
	}
	__Pin { __Name = PAD_TCN; __Ppid = "226"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_100; __SlotChannel[2] = Slot13.DP_77; __SlotChannel[3] = Slot14.DP_70; __SlotChannel[4] = Slot6.DP_78; }
	}
	__Pin { __Name = PAD_TCP; __Ppid = "227"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_108; __SlotChannel[2] = Slot13.DP_90; __SlotChannel[3] = Slot14.DP_44; __SlotChannel[4] = Slot6.DP_155; }
	}
	__Pin { __Name = PAD_TDN0; __Ppid = "228"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_176; __SlotChannel[2] = Slot13.DP_170; __SlotChannel[3] = Slot14.DP_137; __SlotChannel[4] = Slot6.DP_98; }
	}
	__Pin { __Name = PAD_TDN1; __Ppid = "229"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_122; __SlotChannel[2] = Slot5.DP_110; __SlotChannel[3] = Slot14.DP_84; __SlotChannel[4] = Slot6.DP_92; }
	}
	__Pin { __Name = PAD_TDN2; __Ppid = "230"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_190; __SlotChannel[2] = Slot13.DP_119; __SlotChannel[3] = Slot14.DP_59; __SlotChannel[4] = Slot6.DP_125; }
	}
	__Pin { __Name = PAD_TDN3; __Ppid = "231"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_186; __SlotChannel[2] = Slot13.DP_105; __SlotChannel[3] = Slot14.DP_58; __SlotChannel[4] = Slot6.DP_84; }
	}
	__Pin { __Name = PAD_TDP0; __Ppid = "232"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_168; __SlotChannel[2] = Slot13.DP_157; __SlotChannel[3] = Slot14.DP_136; __SlotChannel[4] = Slot6.DP_1; }
	}
	__Pin { __Name = PAD_TDP1; __Ppid = "233"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_114; __SlotChannel[2] = Slot5.DP_116; __SlotChannel[3] = Slot14.DP_76; __SlotChannel[4] = Slot6.DP_111; }
	}
	__Pin { __Name = PAD_TDP2; __Ppid = "234"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_182; __SlotChannel[2] = Slot13.DP_156; __SlotChannel[3] = Slot14.DP_78; __SlotChannel[4] = Slot6.DP_149; }
	}
	__Pin { __Name = PAD_TDP3; __Ppid = "235"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_93; __SlotChannel[2] = Slot5.DP_2; __SlotChannel[3] = Slot14.DP_45; __SlotChannel[4] = Slot6.DP_117; }
	}
	__Pin { __Name = PAD_TESTMODE; __Ppid = "236"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_178; __SlotChannel[2] = Slot5.DP_8; __SlotChannel[3] = Slot14.DP_57; __SlotChannel[4] = Slot6.DP_7; }
	}
	__Pin { __Name = PAD_TX_SWAP0; __Ppid = "237"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_141; __SlotChannel[2] = Slot5.DP_97; __SlotChannel[3] = Slot14.DP_162; __SlotChannel[4] = Slot2.DP_75; }
	}
	__Pin { __Name = PAD_TX_SWAP1; __Ppid = "238"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_36; __SlotChannel[2] = Slot2.DP_88; __SlotChannel[3] = Slot6.DP_91; __SlotChannel[4] = Slot6.DP_168; }
	}
	__Pin { __Name = PAD_TX_SWAP2; __Ppid = "239"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_67; __SlotChannel[2] = Slot5.DP_34; __SlotChannel[3] = Slot14.DP_128; __SlotChannel[4] = Slot2.DP_135; }
	}
	__Pin { __Name = PAD_TX_SWAP3; __Ppid = "240"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_30; __SlotChannel[2] = Slot5.DP_89; __SlotChannel[3] = Slot6.DP_105; __SlotChannel[4] = Slot2.DP_143; }
	}
	__Pin { __Name = PAD_URXD0; __Ppid = "241"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_61; __SlotChannel[2] = Slot5.DP_163; __SlotChannel[3] = Slot6.DP_137; __SlotChannel[4] = Slot2.DP_186; }
	}
	__Pin { __Name = PAD_UTXD0; __Ppid = "242"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_33; __SlotChannel[2] = Slot2.DP_123; __SlotChannel[3] = Slot6.DP_75; __SlotChannel[4] = Slot6.DP_161; }
	}
	__Pin { __Name = PAD_VREF_AP; __Ppid = "243"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_42; __SlotChannel[2] = Slot5.DP_47; __SlotChannel[3] = Slot13.DP_102; __SlotChannel[4] = Slot2.DP_35; }
	}
	__Pin { __Name = PAD_VREF_CA; __Ppid = "244"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_107; __SlotChannel[2] = Slot5.DP_128; __SlotChannel[3] = Slot13.DP_101; __SlotChannel[4] = Slot2.DP_15; }
	}
	__Pin { __Name = PAD_VREF_DQ; __Ppid = "245"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_82; __SlotChannel[2] = Slot5.DP_4; __SlotChannel[3] = Slot13.DP_154; __SlotChannel[4] = Slot2.DP_21; }
	}
	__Pin { __Name = PAD_WATCHDOG; __Ppid = "246"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_94; __SlotChannel[2] = Slot5.DP_124; __SlotChannel[3] = Slot14.DP_64; __SlotChannel[4] = Slot6.DP_15; }
	}
	__Pin { __Name = PAD_WB_CTRL0; __Ppid = "247"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_181; __SlotChannel[2] = Slot5.DP_123; __SlotChannel[3] = Slot14.DP_108; __SlotChannel[4] = Slot2.DP_86; }
	}
	__Pin { __Name = PAD_WB_CTRL1; __Ppid = "248"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_166; __SlotChannel[2] = Slot5.DP_115; __SlotChannel[3] = Slot14.DP_114; __SlotChannel[4] = Slot2.DP_72; }
	}
	__Pin { __Name = PAD_WB_CTRL2; __Ppid = "249"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_175; __SlotChannel[2] = Slot5.DP_147; __SlotChannel[3] = Slot14.DP_113; __SlotChannel[4] = Slot2.DP_80; }
	}
	__Pin { __Name = PAD_WB_CTRL3; __Ppid = "250"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_187; __SlotChannel[2] = Slot5.DP_167; __SlotChannel[3] = Slot14.DP_100; __SlotChannel[4] = Slot2.DP_147; }
	}
	__Pin { __Name = PAD_WB_CTRL4; __Ppid = "251"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_189; __SlotChannel[2] = Slot5.DP_153; __SlotChannel[3] = Slot14.DP_94; __SlotChannel[4] = Slot2.DP_95; }
	}
	__Pin { __Name = PAD_WB_CTRL5; __Ppid = "252"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_180; __SlotChannel[2] = Slot5.DP_161; __SlotChannel[3] = Slot14.DP_86; __SlotChannel[4] = Slot2.DP_87; }
	}
	__Pin { __Name = PAD_WB_RSTB; __Ppid = "253"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_138; __SlotChannel[2] = Slot9.DP_171; __SlotChannel[3] = Slot6.DP_150; __SlotChannel[4] = Slot6.DP_4; }
	}
	__Pin { __Name = PAD_WB_RXIN; __Ppid = "254"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_34; __SlotChannel[2] = Slot13.DP_91; __SlotChannel[3] = Slot14.DP_33; __SlotChannel[4] = Slot5.DP_137; }
	}
	__Pin { __Name = PAD_WB_RXIP; __Ppid = "255"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_40; __SlotChannel[2] = Slot13.DP_104; __SlotChannel[3] = Slot14.DP_27; __SlotChannel[4] = Slot2.DP_162; }
	}
	__Pin { __Name = PAD_WB_RXQN; __Ppid = "256"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_9; __SlotChannel[2] = Slot9.DP_177; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot2.DP_25; }
	}
	__Pin { __Name = PAD_WB_RXQP; __Ppid = "257"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_129; __SlotChannel[2] = Slot9.DP_183; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot2.DP_24; }
	}
	__Pin { __Name = PAD_WB_SCLK; __Ppid = "258"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_179; __SlotChannel[2] = Slot5.DP_175; __SlotChannel[3] = Slot6.DP_54; __SlotChannel[4] = Slot2.DP_99; }
	}
	__Pin { __Name = PAD_WB_SDATA; __Ppid = "259"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_174; __SlotChannel[2] = Slot5.DP_95; __SlotChannel[3] = Slot6.DP_34; __SlotChannel[4] = Slot2.DP_140; }
	}
	__Pin { __Name = PAD_WB_SEN; __Ppid = "260"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_167; __SlotChannel[2] = Slot5.DP_87; __SlotChannel[3] = Slot6.DP_28; __SlotChannel[4] = Slot2.DP_66; }
	}
	__Pin { __Name = PAD_XIN_WBG; __Ppid = "261"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_130; __SlotChannel[2] = Slot2.DP_0; __SlotChannel[3] = Slot6.DP_0; __SlotChannel[4] = Slot2.DP_7; }
	}
	__Pin { __Name = DDRV; __Ppid = "262"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_6; __SlotChannel[2] = Slot3.VI_11; __SlotChannel[3] = Slot17.VI_11; __SlotChannel[4] = Slot3.VI_8; }
	}
	__Pin { __Name = DVDD_DVFS; __Ppid = "263"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16_8A; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_13; __SlotChannel[2] = Slot3.VI_13; __SlotChannel[3] = Slot10.VI_1; __SlotChannel[4] = Slot10.VI_13; }
	}
	__Pin { __Name = DVDD_MD1; __Ppid = "264"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_4; __SlotChannel[2] = Slot3.VI_5; __SlotChannel[3] = Slot10.VI_8; __SlotChannel[4] = Slot10.VI_7; }
	}
	__Pin { __Name = DVDD_MFG; __Ppid = "265"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16_4A; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_9; __SlotChannel[2] = Slot3.VI_9; __SlotChannel[3] = Slot10.VI_5; __SlotChannel[4] = Slot10.VI_11; }
	}
	__Pin { __Name = DVDD_MODEM; __Ppid = "266"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_5; __SlotChannel[2] = Slot3.VI_4; __SlotChannel[3] = Slot17.VI_3; __SlotChannel[4] = Slot3.VI_2; }
	}
	__Pin { __Name = DVDD_SRAM_MODEM; __Ppid = "267"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_7; __SlotChannel[2] = Slot3.VI_6; __SlotChannel[3] = Slot17.VI_2; __SlotChannel[4] = Slot3.VI_12; }
	}
	__Pin { __Name = DVDD_TOP; __Ppid = "268"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_1; __SlotChannel[2] = Slot3.VI_1; __SlotChannel[3] = Slot10.VI_9; __SlotChannel[4] = Slot10.VI_10; }
	}
	__Pin { __Name = DVDD18; __Ppid = "269"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_DPS16; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot17.VI_12; __SlotChannel[2] = Slot3.VI_7; __SlotChannel[3] = Slot17.VI_8; __SlotChannel[4] = Slot3.VI_3; }
	}
	__Pin { __Name = AUXIN; __Ppid = "270"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_69; __SlotChannel[2] = Slot18.VI_11; __SlotChannel[3] = Slot18.VI_70; __SlotChannel[4] = Slot18.VI_17; }
	}
	__Pin { __Name = AVDD10_SSUSB; __Ppid = "271"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_71; __SlotChannel[2] = Slot18.VI_26; __SlotChannel[3] = Slot18.VI_58; __SlotChannel[4] = Slot18.VI_59; }
	}
	__Pin { __Name = AVDD18; __Ppid = "272"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_512mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_15; __SlotChannel[2] = Slot18.VI_19; __SlotChannel[3] = Slot18.VI_13; __SlotChannel[4] = Slot18.VI_67; }
	}
	__Pin { __Name = AVDD18_AP; __Ppid = "273"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_49; __SlotChannel[2] = Slot18.VI_52; __SlotChannel[3] = Slot18.VI_63; __SlotChannel[4] = Slot18.VI_18; }
	}
	__Pin { __Name = AVDD18_WBG; __Ppid = "274"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_51; __SlotChannel[2] = Slot18.VI_65; __SlotChannel[3] = Slot18.VI_25; __SlotChannel[4] = Slot18.VI_27; }
	}
	__Pin { __Name = AVDD28_DAC; __Ppid = "275"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_50; __SlotChannel[2] = Slot18.VI_66; __SlotChannel[3] = Slot18.VI_64; __SlotChannel[4] = Slot18.VI_72; }
	}
	__Pin { __Name = AVDD33_USB; __Ppid = "276"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_100mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_30; __SlotChannel[2] = Slot18.VI_31; __SlotChannel[3] = Slot18.VI_10; __SlotChannel[4] = Slot18.VI_60; }
	}
	__Pin { __Name = DVDD_EFUSE; __Ppid = "277"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_250mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_61; __SlotChannel[2] = Slot18.VI_32; __SlotChannel[3] = Slot18.VI_9; __SlotChannel[4] = Slot18.VI_62; }
	}
	__Pin { __Name = DVDD_SRAM; __Ppid = "278"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_250mA; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_57; __SlotChannel[2] = Slot18.VI_12; __SlotChannel[3] = Slot18.VI_29; __SlotChannel[4] = Slot18.VI_28; }
	}
	__Pin { __Name = DVDD28_MSDC1; __Ppid = "279"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_200mA_gang; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_21; __SlotChannel[2] = Slot18.VI_5; __SlotChannel[3] = Slot18.VI_45; __SlotChannel[4] = Slot18.VI_1; }
	}
	__Pin { __Name = DVDD28_SIM; __Ppid = "280"; __XCoord = (120,120); __Shape = 16; __PinType = Type_Supply_HDVI_1A; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot18.VI_33; __SlotChannel[2] = Slot18.VI_41; __SlotChannel[3] = Slot18.VI_53; __SlotChannel[4] = Slot18.VI_37; }
	}
	__Pin { __Name = K2; __Ppid = "281"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_88; __SlotChannel[2] = Slot0.CBIT_104; __SlotChannel[3] = Slot0.CBIT_29; __SlotChannel[4] = Slot0.CBIT_19; }
	}
	__Pin { __Name = K9; __Ppid = "282"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_60; __SlotChannel[2] = Slot0.CBIT_87; __SlotChannel[3] = Slot0.CBIT_11; __SlotChannel[4] = Slot0.CBIT_34; }
	}
	__Pin { __Name = K10; __Ppid = "283"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_69; __SlotChannel[2] = Slot0.CBIT_59; __SlotChannel[3] = Slot0.CBIT_23; __SlotChannel[4] = Slot0.CBIT_100; }
	}
	__Pin { __Name = K11; __Ppid = "284"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_39; __SlotChannel[2] = Slot0.CBIT_47; __SlotChannel[3] = Slot0.CBIT_115; __SlotChannel[4] = Slot0.CBIT_95; }
	}
	__Pin { __Name = K12; __Ppid = "285"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_63; __SlotChannel[2] = Slot0.CBIT_93; __SlotChannel[3] = Slot0.CBIT_38; __SlotChannel[4] = Slot0.CBIT_83; }
	}
	__Pin { __Name = K13; __Ppid = "286"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_75; __SlotChannel[2] = Slot0.CBIT_54; __SlotChannel[3] = Slot0.CBIT_44; __SlotChannel[4] = Slot0.CBIT_53; }
	}
	__Pin { __Name = K14; __Ppid = "287"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_67; __SlotChannel[2] = Slot0.CBIT_12; __SlotChannel[3] = Slot0.CBIT_25; __SlotChannel[4] = Slot0.CBIT_51; }
	}
	__Pin { __Name = K15; __Ppid = "288"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_68; __SlotChannel[2] = Slot0.CBIT_18; __SlotChannel[3] = Slot0.CBIT_94; __SlotChannel[4] = Slot0.CBIT_45; }
	}
	__Pin { __Name = K16; __Ppid = "289"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_81; __SlotChannel[2] = Slot0.CBIT_117; __SlotChannel[3] = Slot0.CBIT_50; __SlotChannel[4] = Slot0.CBIT_84; }
	}
	__Pin { __Name = K17; __Ppid = "290"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_118; __SlotChannel[2] = Slot0.CBIT_48; __SlotChannel[3] = Slot0.CBIT_56; __SlotChannel[4] = Slot0.CBIT_7; }
	}
	__Pin { __Name = K18; __Ppid = "291"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_124; __SlotChannel[2] = Slot0.CBIT_70; __SlotChannel[3] = Slot0.CBIT_58; __SlotChannel[4] = Slot0.CBIT_6; }
	}
	__Pin { __Name = K19; __Ppid = "292"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_55; __SlotChannel[2] = Slot0.CBIT_65; __SlotChannel[3] = Slot0.CBIT_85; __SlotChannel[4] = Slot0.CBIT_31; }
	}
	__Pin { __Name = K25; __Ppid = "293"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_43; __SlotChannel[2] = Slot0.CBIT_61; __SlotChannel[3] = Slot0.CBIT_40; __SlotChannel[4] = Slot0.CBIT_125; }
	}
	__Pin { __Name = K26; __Ppid = "294"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_2; __SlotChannel[2] = Slot0.CBIT_64; __SlotChannel[3] = Slot0.CBIT_78; __SlotChannel[4] = Slot0.CBIT_105; }
	}
	__Pin { __Name = K27; __Ppid = "295"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_3; __SlotChannel[2] = Slot0.CBIT_62; __SlotChannel[3] = Slot0.CBIT_79; __SlotChannel[4] = Slot0.CBIT_36; }
	}
	__Pin { __Name = K28; __Ppid = "296"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_128; __SlotChannel[2] = Slot0.CBIT_71; __SlotChannel[3] = Slot0.CBIT_52; __SlotChannel[4] = Slot0.CBIT_1; }
	}
	__Pin { __Name = K29; __Ppid = "297"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_74; __SlotChannel[2] = Slot0.CBIT_126; __SlotChannel[3] = Slot0.CBIT_77; __SlotChannel[4] = Slot0.CBIT_24; }
	}
	__Pin { __Name = K30; __Ppid = "298"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_49; __SlotChannel[2] = Slot0.CBIT_42; __SlotChannel[3] = Slot0.CBIT_80; __SlotChannel[4] = Slot0.CBIT_30; }
	}
	__Pin { __Name = K31; __Ppid = "299"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_37; __SlotChannel[2] = Slot0.CBIT_92; __SlotChannel[3] = Slot0.CBIT_46; __SlotChannel[4] = Slot0.CBIT_13; }
	}
	__Pin { __Name = K32; __Ppid = "300"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_82; __SlotChannel[2] = Slot0.CBIT_116; __SlotChannel[3] = Slot0.CBIT_86; __SlotChannel[4] = Slot0.CBIT_106; }
	}
	__Pin { __Name = K33; __Ppid = "301"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_73; __SlotChannel[2] = Slot0.CBIT_111; __SlotChannel[3] = Slot0.CBIT_91; __SlotChannel[4] = Slot0.CBIT_121; }
	}
	__Pin { __Name = K34; __Ppid = "302"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_66; __SlotChannel[2] = Slot0.CBIT_123; __SlotChannel[3] = Slot0.CBIT_35; __SlotChannel[4] = Slot0.CBIT_4; }
	}
	__Pin { __Name = K35; __Ppid = "303"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_72; __SlotChannel[2] = Slot0.CBIT_99; __SlotChannel[3] = Slot0.CBIT_41; __SlotChannel[4] = Slot0.CBIT_5; }
	}
	__Pin { __Name = K36; __Ppid = "304"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_76; __SlotChannel[2] = Slot0.CBIT_127; __SlotChannel[3] = Slot0.CBIT_110; __SlotChannel[4] = Slot0.CBIT_122; }
	}
	__Pin { __Name = R5V; __Ppid = "305"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUR5V" }; __SlotChannel[1] = Slot0.R5V_1; __SlotChannel[2] = Slot0.R5V_1; __SlotChannel[3] = Slot0.R5V_1; __SlotChannel[4] = Slot0.R5V_1; }
	}
	__Pin { __Name = P5V; __Ppid = "306"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = Slot0.P5V_1; __SlotChannel[2] = Slot0.P5V_1; __SlotChannel[3] = Slot0.P5V_1; __SlotChannel[4] = Slot0.P5V_1; }
	}
	__Pin { __Name = N5V; __Ppid = "307"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUN5V" }; __SlotChannel[1] = Slot0.N5V_1; __SlotChannel[2] = Slot0.N5V_1; __SlotChannel[3] = Slot0.N5V_1; __SlotChannel[4] = Slot0.N5V_1; }
	}
	__Pin { __Name = P12V; __Ppid = "308"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP12V" }; __SlotChannel[1] = Slot0.P12V_1; __SlotChannel[2] = Slot0.P12V_1; __SlotChannel[3] = Slot0.P12V_1; __SlotChannel[4] = Slot0.P12V_1; }
	}
	__Pin { __Name = PAD_APC1; __Ppid = "309"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IN; __Ppid = "310"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IP; __Ppid = "311"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QN; __Ppid = "312"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QP; __Ppid = "313"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIN; __Ppid = "314"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIP; __Ppid = "315"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQN; __Ppid = "316"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQP; __Ppid = "317"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIN; __Ppid = "318"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIP; __Ppid = "319"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQN; __Ppid = "320"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQP; __Ppid = "321"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIN; __Ppid = "322"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIP; __Ppid = "323"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQN; __Ppid = "324"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQP; __Ppid = "325"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIN; __Ppid = "326"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIP; __Ppid = "327"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQN; __Ppid = "328"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQP; __Ppid = "329"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_N; __Ppid = "330"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_P; __Ppid = "331"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_RX_REF; __Ppid = "332"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXN; __Ppid = "333"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXP; __Ppid = "334"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXN; __Ppid = "335"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXP; __Ppid = "336"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_VRT; __Ppid = "337"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_XTALI; __Ppid = "338"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_MEMPLL; __Ppid = "339"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_PLLGP; __Ppid = "340"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_MEMPLL; __Ppid = "341"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_PLLGP; __Ppid = "342"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIN; __Ppid = "343"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIP; __Ppid = "344"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQN; __Ppid = "345"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQP; __Ppid = "346"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P0; __Ppid = "347"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P1; __Ppid = "348"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P0; __Ppid = "349"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P1; __Ppid = "350"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIN; __Ppid = "351"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIP; __Ppid = "352"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQN; __Ppid = "353"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQP; __Ppid = "354"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN2_A; __Ppid = "355"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN3_A; __Ppid = "356"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP2_A; __Ppid = "357"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP3_A; __Ppid = "358"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA10; __Ppid = "359"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA11; __Ppid = "360"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA12; __Ppid = "361"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA13; __Ppid = "362"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA14; __Ppid = "363"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA15; __Ppid = "364"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA0; __Ppid = "365"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA1; __Ppid = "366"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA2; __Ppid = "367"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1; __Ppid = "368"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1_; __Ppid = "369"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDUMMY0; __Ppid = "370"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRCAS_; __Ppid = "371"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRESET; __Ppid = "372"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRWE_; __Ppid = "373"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_VRT; __Ppid = "374"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_REXTDN; __Ppid = "375"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = K37; __Ppid = "304"; __XCoord = (0,0); __Shape = 0; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_112; __SlotChannel[2] = Slot0.CBIT_119; __SlotChannel[3] = Slot0.CBIT_9; __SlotChannel[4] = Slot0.CBIT_120; }
	}
	__MaxSite = 4;
}

__AdapterBoard MT6755_JADE_GX1_6P_LTXC_PinMap {
	__Pin { __Name = PAD_ANT_SEL0; __Ppid = "1"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_71; __SlotChannel[2] = Slot9.DP_184; __SlotChannel[3] = Slot14.DP_115; __SlotChannel[4] = Slot2.DP_120; }
	}
	__Pin { __Name = PAD_ANT_SEL1; __Ppid = "2"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_20; __SlotChannel[2] = Slot5.DP_158; __SlotChannel[3] = Slot6.DP_158; __SlotChannel[4] = Slot2.DP_46; }
	}
	__Pin { __Name = PAD_ANT_SEL2; __Ppid = "3"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_79; __SlotChannel[2] = Slot5.DP_60; __SlotChannel[3] = Slot14.DP_109; __SlotChannel[4] = Slot6.DP_162; }
	}
	__Pin { __Name = PAD_AUD_CLK_MOSI; __Ppid = "4"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_160; __SlotChannel[2] = Slot9.DP_180; __SlotChannel[3] = Slot14.DP_140; __SlotChannel[4] = Slot6.DP_108; }
	}
	__Pin { __Name = PAD_AUD_DAT_MISO; __Ppid = "5"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_24; __SlotChannel[2] = Slot5.DP_73; __SlotChannel[3] = Slot14.DP_104; __SlotChannel[4] = Slot6.DP_116; }
	}
	__Pin { __Name = PAD_AUD_DAT_MOSI; __Ppid = "6"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_172; __SlotChannel[2] = Slot13.DP_137; __SlotChannel[3] = Slot14.DP_25; __SlotChannel[4] = Slot6.DP_70; }
	}
	__Pin { __Name = PAD_AUXIN0; __Ppid = "7"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_189; __SlotChannel[2] = Slot2.DP_63; __SlotChannel[3] = Slot14.DP_40; __SlotChannel[4] = Slot6.DP_115; }
	}
	__Pin { __Name = PAD_AUXIN1; __Ppid = "8"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_175; __SlotChannel[2] = Slot2.DP_73; __SlotChannel[3] = Slot6.DP_14; __SlotChannel[4] = Slot6.DP_123; }
	}
	__Pin { __Name = PAD_AUXIN2; __Ppid = "9"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_181; __SlotChannel[2] = Slot2.DP_141; __SlotChannel[3] = Slot6.DP_6; __SlotChannel[4] = Slot6.DP_153; }
	}
	__Pin { __Name = PAD_AUXIN3; __Ppid = "10"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_188; __SlotChannel[2] = Slot2.DP_67; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot6.DP_101; }
	}
	__Pin { __Name = PAD_AUXIN4; __Ppid = "11"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_167; __SlotChannel[2] = Slot2.DP_55; __SlotChannel[3] = Slot14.DP_20; __SlotChannel[4] = Slot6.DP_109; }
	}
	__Pin { __Name = PAD_BPI_ANT0; __Ppid = "12"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_15; __SlotChannel[2] = Slot2.DP_36; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot2.DP_105; }
	}
	__Pin { __Name = PAD_BPI_ANT1; __Ppid = "13"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_10; __SlotChannel[2] = Slot5.DP_39; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot6.DP_142; }
	}
	__Pin { __Name = PAD_BPI_ANT2; __Ppid = "14"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_21; __SlotChannel[2] = Slot5.DP_27; __SlotChannel[3] = Slot6.DP_185; __SlotChannel[4] = Slot6.DP_43; }
	}
	__Pin { __Name = PAD_BPI_ANT3; __Ppid = "15"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_46; __SlotChannel[2] = Slot2.DP_182; __SlotChannel[3] = Slot14.DP_43; __SlotChannel[4] = Slot6.DP_37; }
	}
	__Pin { __Name = PAD_BPI_BUS0; __Ppid = "16"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_56; __SlotChannel[2] = Slot2.DP_142; __SlotChannel[3] = Slot6.DP_144; __SlotChannel[4] = Slot2.DP_60; }
	}
	__Pin { __Name = PAD_BPI_BUS1; __Ppid = "17"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_133; __SlotChannel[2] = Slot2.DP_82; __SlotChannel[3] = Slot14.DP_154; __SlotChannel[4] = Slot2.DP_129; }
	}
	__Pin { __Name = PAD_BPI_BUS10; __Ppid = "18"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_38; __SlotChannel[2] = Slot2.DP_190; __SlotChannel[3] = Slot6.DP_27; __SlotChannel[4] = Slot6.DP_74; }
	}
	__Pin { __Name = PAD_BPI_BUS11; __Ppid = "19"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_35; __SlotChannel[2] = Slot2.DP_42; __SlotChannel[3] = Slot6.DP_33; __SlotChannel[4] = Slot2.DP_104; }
	}
	__Pin { __Name = PAD_BPI_BUS2; __Ppid = "20"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_48; __SlotChannel[2] = Slot2.DP_68; __SlotChannel[3] = Slot14.DP_116; __SlotChannel[4] = Slot2.DP_136; }
	}
	__Pin { __Name = PAD_BPI_BUS3; __Ppid = "21"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_34; __SlotChannel[2] = Slot5.DP_83; __SlotChannel[3] = Slot6.DP_119; __SlotChannel[4] = Slot2.DP_45; }
	}
	__Pin { __Name = PAD_BPI_BUS4; __Ppid = "22"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_41; __SlotChannel[2] = Slot2.DP_50; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot2.DP_91; }
	}
	__Pin { __Name = PAD_BPI_BUS5; __Ppid = "23"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_66; __SlotChannel[2] = Slot5.DP_44; __SlotChannel[3] = Slot6.DP_184; __SlotChannel[4] = Slot6.DP_82; }
	}
	__Pin { __Name = PAD_BPI_BUS6; __Ppid = "24"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_29; __SlotChannel[2] = Slot5.DP_19; __SlotChannel[3] = Slot14.DP_16; __SlotChannel[4] = Slot6.DP_51; }
	}
	__Pin { __Name = PAD_BPI_BUS7; __Ppid = "25"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_140; __SlotChannel[2] = Slot5.DP_129; __SlotChannel[3] = Slot6.DP_13; __SlotChannel[4] = Slot6.DP_96; }
	}
	__Pin { __Name = PAD_BPI_BUS8; __Ppid = "26"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_26; __SlotChannel[2] = Slot2.DP_56; __SlotChannel[3] = Slot6.DP_19; __SlotChannel[4] = Slot6.DP_133; }
	}
	__Pin { __Name = PAD_BPI_BUS9; __Ppid = "27"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_52; __SlotChannel[2] = Slot5.DP_45; __SlotChannel[3] = Slot6.DP_39; __SlotChannel[4] = Slot6.DP_68; }
	}
	__Pin { __Name = PAD_RA0; __Ppid = "28"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_18; __SlotChannel[2] = Slot9.DP_104; __SlotChannel[3] = Slot14.DP_131; __SlotChannel[4] = Slot2.DP_11; }
	}
	__Pin { __Name = PAD_RA1; __Ppid = "29"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_143; __SlotChannel[2] = Slot9.DP_91; __SlotChannel[3] = Slot13.DP_37; __SlotChannel[4] = Slot6.DP_36; }
	}
	__Pin { __Name = PAD_RA2; __Ppid = "30"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_12; __SlotChannel[2] = Slot5.DP_106; __SlotChannel[3] = Slot13.DP_14; __SlotChannel[4] = Slot2.DP_10; }
	}
	__Pin { __Name = PAD_RA3; __Ppid = "31"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_4; __SlotChannel[2] = Slot9.DP_90; __SlotChannel[3] = Slot13.DP_74; __SlotChannel[4] = Slot2.DP_3; }
	}
	__Pin { __Name = PAD_RA4; __Ppid = "32"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_13; __SlotChannel[2] = Slot5.DP_98; __SlotChannel[3] = Slot14.DP_139; __SlotChannel[4] = Slot2.DP_12; }
	}
	__Pin { __Name = PAD_RA5; __Ppid = "33"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_57; __SlotChannel[2] = Slot9.DP_119; __SlotChannel[3] = Slot13.DP_28; __SlotChannel[4] = Slot2.DP_26; }
	}
	__Pin { __Name = PAD_RA6; __Ppid = "34"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_38; __SlotChannel[2] = Slot5.DP_120; __SlotChannel[3] = Slot13.DP_134; __SlotChannel[4] = Slot2.DP_32; }
	}
	__Pin { __Name = PAD_RA7; __Ppid = "35"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_3; __SlotChannel[2] = Slot9.DP_156; __SlotChannel[3] = Slot13.DP_31; __SlotChannel[4] = Slot6.DP_16; }
	}
	__Pin { __Name = PAD_RA8; __Ppid = "36"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_11; __SlotChannel[2] = Slot9.DP_157; __SlotChannel[3] = Slot13.DP_23; __SlotChannel[4] = Slot2.DP_70; }
	}
	__Pin { __Name = PAD_RA9; __Ppid = "37"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_32; __SlotChannel[2] = Slot5.DP_112; __SlotChannel[3] = Slot13.DP_142; __SlotChannel[4] = Slot2.DP_64; }
	}
	__Pin { __Name = PAD_CAM_CLK0; __Ppid = "38"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_53; __SlotChannel[2] = Slot5.DP_191; __SlotChannel[3] = Slot6.DP_44; __SlotChannel[4] = Slot2.DP_169; }
	}
	__Pin { __Name = PAD_CAM_CLK1; __Ppid = "39"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_47; __SlotChannel[2] = Slot5.DP_177; __SlotChannel[3] = Slot6.DP_45; __SlotChannel[4] = Slot6.DP_46; }
	}
	__Pin { __Name = PAD_CAM_PDN0; __Ppid = "40"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_92; __SlotChannel[2] = Slot5.DP_178; __SlotChannel[3] = Slot14.DP_82; __SlotChannel[4] = Slot2.DP_163; }
	}
	__Pin { __Name = PAD_CAM_PDN1; __Ppid = "41"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_113; __SlotChannel[2] = Slot5.DP_62; __SlotChannel[3] = Slot14.DP_182; __SlotChannel[4] = Slot2.DP_155; }
	}
	__Pin { __Name = PAD_CAM_RST0; __Ppid = "42"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_6; __SlotChannel[2] = Slot5.DP_169; __SlotChannel[3] = Slot6.DP_136; __SlotChannel[4] = Slot2.DP_178; }
	}
	__Pin { __Name = PAD_CAM_RST1; __Ppid = "43"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_99; __SlotChannel[2] = Slot5.DP_172; __SlotChannel[3] = Slot14.DP_101; __SlotChannel[4] = Slot2.DP_164; }
	}
	__Pin { __Name = PAD_CHD_DM_P0; __Ppid = "44"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_73; __SlotChannel[2] = Slot13.DP_171; __SlotChannel[3] = Slot14.DP_105; __SlotChannel[4] = Slot6.DP_120; }
	}
	__Pin { __Name = PAD_CHD_DP_P0; __Ppid = "45"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_81; __SlotChannel[2] = Slot5.DP_102; __SlotChannel[3] = Slot14.DP_98; __SlotChannel[4] = Slot6.DP_112; }
	}
	__Pin { __Name = PAD_RCKE; __Ppid = "46"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_26; __SlotChannel[2] = Slot9.DP_118; __SlotChannel[3] = Slot13.DP_20; __SlotChannel[4] = Slot2.DP_18; }
	}
	__Pin { __Name = PAD_RRAS_; __Ppid = "47"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_10; __SlotChannel[2] = Slot5.DP_144; __SlotChannel[3] = Slot14.DP_72; __SlotChannel[4] = Slot6.DP_8; }
	}
	__Pin { __Name = PAD_RCLK0_; __Ppid = "48"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_46; __SlotChannel[2] = Slot9.DP_170; __SlotChannel[3] = Slot13.DP_128; __SlotChannel[4] = Slot6.DP_2; }
	}
	__Pin { __Name = PAD_RCLK0; __Ppid = "49"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_24; __SlotChannel[2] = Slot5.DP_81; __SlotChannel[3] = Slot13.DP_95; __SlotChannel[4] = Slot2.DP_92; }
	}
	__Pin { __Name = PAD_RCS_; __Ppid = "50"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_135; __SlotChannel[2] = Slot5.DP_94; __SlotChannel[3] = Slot13.DP_68; __SlotChannel[4] = Slot6.DP_30; }
	}
	__Pin { __Name = PAD_RCS1_; __Ppid = "51"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_19; __SlotChannel[2] = Slot9.DP_105; __SlotChannel[3] = Slot14.DP_65; __SlotChannel[4] = Slot6.DP_22; }
	}
	__Pin { __Name = VDD_EMI_VREF; __Ppid = "52"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_88; __SlotChannel[2] = Slot5.DP_109; __SlotChannel[3] = Slot13.DP_162; __SlotChannel[4] = Slot2.DP_29; }
	}
	__Pin { __Name = PAD_DET_BPI0; __Ppid = "53"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_17; __SlotChannel[2] = Slot5.DP_48; __SlotChannel[3] = Slot14.DP_168; __SlotChannel[4] = Slot6.DP_182; }
	}
	__Pin { __Name = PAD_DET_BPI1; __Ppid = "54"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_22; __SlotChannel[2] = Slot5.DP_28; __SlotChannel[3] = Slot6.DP_118; __SlotChannel[4] = Slot2.DP_57; }
	}
	__Pin { __Name = PAD_DISP_PWM; __Ppid = "55"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_115; __SlotChannel[2] = Slot9.DP_151; __SlotChannel[3] = Slot14.DP_147; __SlotChannel[4] = Slot6.DP_114; }
	}
	__Pin { __Name = PAD_DPI_CK; __Ppid = "56"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_5; __SlotChannel[2] = Slot9.DP_100; __SlotChannel[3] = Slot6.DP_47; __SlotChannel[4] = Slot6.DP_134; }
	}
	__Pin { __Name = PAD_DPI_D0; __Ppid = "57"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_174; __SlotChannel[2] = Slot9.DP_48; __SlotChannel[3] = Slot14.DP_189; __SlotChannel[4] = Slot6.DP_181; }
	}
	__Pin { __Name = PAD_DPI_D1; __Ppid = "58"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_121; __SlotChannel[2] = Slot9.DP_188; __SlotChannel[3] = Slot14.DP_132; __SlotChannel[4] = Slot2.DP_126; }
	}
	__Pin { __Name = PAD_DPI_D10; __Ppid = "59"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_13; __SlotChannel[2] = Slot9.DP_158; __SlotChannel[3] = Slot14.DP_31; __SlotChannel[4] = Slot2.DP_118; }
	}
	__Pin { __Name = PAD_DPI_D11; __Ppid = "60"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_25; __SlotChannel[2] = Slot5.DP_67; __SlotChannel[3] = Slot14.DP_23; __SlotChannel[4] = Slot6.DP_17; }
	}
	__Pin { __Name = PAD_DPI_D2; __Ppid = "61"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_161; __SlotChannel[2] = Slot9.DP_108; __SlotChannel[3] = Slot14.DP_181; __SlotChannel[4] = Slot6.DP_189; }
	}
	__Pin { __Name = PAD_DPI_D3; __Ppid = "62"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_126; __SlotChannel[2] = Slot9.DP_179; __SlotChannel[3] = Slot14.DP_80; __SlotChannel[4] = Slot2.DP_145; }
	}
	__Pin { __Name = PAD_DPI_D4; __Ppid = "63"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_153; __SlotChannel[2] = Slot9.DP_122; __SlotChannel[3] = Slot14.DP_167; __SlotChannel[4] = Slot6.DP_160; }
	}
	__Pin { __Name = PAD_DPI_D5; __Ppid = "64"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_123; __SlotChannel[2] = Slot9.DP_114; __SlotChannel[3] = Slot14.DP_175; __SlotChannel[4] = Slot6.DP_166; }
	}
	__Pin { __Name = PAD_DPI_D6; __Ppid = "65"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_138; __SlotChannel[2] = Slot5.DP_141; __SlotChannel[3] = Slot14.DP_183; __SlotChannel[4] = Slot2.DP_156; }
	}
	__Pin { __Name = PAD_DPI_D7; __Ppid = "66"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_27; __SlotChannel[2] = Slot9.DP_164; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot6.DP_9; }
	}
	__Pin { __Name = PAD_DPI_D8; __Ppid = "67"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_33; __SlotChannel[2] = Slot5.DP_68; __SlotChannel[3] = Slot14.DP_17; __SlotChannel[4] = Slot2.DP_119; }
	}
	__Pin { __Name = PAD_DPI_D9; __Ppid = "68"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_1; __SlotChannel[2] = Slot5.DP_86; __SlotChannel[3] = Slot14.DP_191; __SlotChannel[4] = Slot6.DP_23; }
	}
	__Pin { __Name = PAD_DPI_DE; __Ppid = "69"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_7; __SlotChannel[2] = Slot9.DP_144; __SlotChannel[3] = Slot14.DP_37; __SlotChannel[4] = Slot6.DP_31; }
	}
	__Pin { __Name = PAD_DPI_HSYNC; __Ppid = "70"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_84; __SlotChannel[2] = Slot5.DP_74; __SlotChannel[3] = Slot14.DP_177; __SlotChannel[4] = Slot6.DP_56; }
	}
	__Pin { __Name = PAD_DPI_VSYNC; __Ppid = "71"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_19; __SlotChannel[2] = Slot5.DP_82; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot6.DP_128; }
	}
	__Pin { __Name = PAD_RDQ0; __Ppid = "72"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_15; __SlotChannel[2] = Slot9.DP_58; __SlotChannel[3] = Slot14.DP_99; __SlotChannel[4] = Slot2.DP_85; }
	}
	__Pin { __Name = PAD_RDQ2; __Ppid = "73"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_29; __SlotChannel[2] = Slot9.DP_135; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot5.DP_157; }
	}
	__Pin { __Name = PAD_RDQ12; __Ppid = "74"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_55; __SlotChannel[2] = Slot5.DP_24; __SlotChannel[3] = Slot13.DP_190; __SlotChannel[4] = Slot5.DP_104; }
	}
	__Pin { __Name = PAD_RDQ10; __Ppid = "75"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_56; __SlotChannel[2] = Slot5.DP_25; __SlotChannel[3] = Slot14.DP_21; __SlotChannel[4] = Slot5.DP_105; }
	}
	__Pin { __Name = PAD_RDQ11; __Ppid = "76"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_125; __SlotChannel[2] = Slot9.DP_97; __SlotChannel[3] = Slot14.DP_29; __SlotChannel[4] = Slot5.DP_91; }
	}
	__Pin { __Name = PAD_RDQ15; __Ppid = "77"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_128; __SlotChannel[2] = Slot9.DP_111; __SlotChannel[3] = Slot14.DP_41; __SlotChannel[4] = Slot2.DP_61; }
	}
	__Pin { __Name = PAD_RDQ14; __Ppid = "78"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_145; __SlotChannel[2] = Slot9.DP_117; __SlotChannel[3] = Slot14.DP_138; __SlotChannel[4] = Slot2.DP_53; }
	}
	__Pin { __Name = PAD_RDQ13; __Ppid = "79"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_155; __SlotChannel[2] = Slot9.DP_125; __SlotChannel[3] = Slot14.DP_186; __SlotChannel[4] = Slot5.DP_90; }
	}
	__Pin { __Name = PAD_RDQ23; __Ppid = "80"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_83; __SlotChannel[2] = Slot9.DP_137; __SlotChannel[3] = Slot14.DP_39; __SlotChannel[4] = Slot2.DP_37; }
	}
	__Pin { __Name = PAD_RDQ16; __Ppid = "81"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_16; __SlotChannel[2] = Slot9.DP_59; __SlotChannel[3] = Slot13.DP_51; __SlotChannel[4] = Slot2.DP_4; }
	}
	__Pin { __Name = PAD_RDQ17; __Ppid = "82"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_17; __SlotChannel[2] = Slot5.DP_84; __SlotChannel[3] = Slot14.DP_53; __SlotChannel[4] = Slot2.DP_31; }
	}
	__Pin { __Name = PAD_RDQ19; __Ppid = "83"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_23; __SlotChannel[2] = Slot9.DP_136; __SlotChannel[3] = Slot14.DP_47; __SlotChannel[4] = Slot5.DP_184; }
	}
	__Pin { __Name = PAD_RDQ1; __Ppid = "84"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_22; __SlotChannel[2] = Slot5.DP_79; __SlotChannel[3] = Slot14.DP_93; __SlotChannel[4] = Slot2.DP_51; }
	}
	__Pin { __Name = PAD_RDQ20; __Ppid = "85"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_7; __SlotChannel[2] = Slot5.DP_85; __SlotChannel[3] = Slot13.DP_43; __SlotChannel[4] = Slot5.DP_185; }
	}
	__Pin { __Name = PAD_RDQ18; __Ppid = "86"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_75; __SlotChannel[2] = Slot5.DP_92; __SlotChannel[3] = Slot13.DP_6; __SlotChannel[4] = Slot6.DP_50; }
	}
	__Pin { __Name = PAD_RDQ22; __Ppid = "87"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_97; __SlotChannel[2] = Slot5.DP_78; __SlotChannel[3] = Slot14.DP_19; __SlotChannel[4] = Slot2.DP_43; }
	}
	__Pin { __Name = PAD_RDQ21; __Ppid = "88"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_8; __SlotChannel[2] = Slot9.DP_76; __SlotChannel[3] = Slot14.DP_61; __SlotChannel[4] = Slot2.DP_23; }
	}
	__Pin { __Name = PAD_RDQ24; __Ppid = "89"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_169; __SlotChannel[2] = Slot9.DP_163; __SlotChannel[3] = Slot14.DP_67; __SlotChannel[4] = Slot2.DP_8; }
	}
	__Pin { __Name = PAD_RDQ25; __Ppid = "90"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_72; __SlotChannel[2] = Slot9.DP_155; __SlotChannel[3] = Slot14.DP_130; __SlotChannel[4] = Slot5.DP_77; }
	}
	__Pin { __Name = PAD_RDQ28; __Ppid = "91"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_134; __SlotChannel[2] = Slot5.DP_138; __SlotChannel[3] = Slot14.DP_178; __SlotChannel[4] = Slot2.DP_47; }
	}
	__Pin { __Name = PAD_RDQ30; __Ppid = "92"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_142; __SlotChannel[2] = Slot5.DP_3; __SlotChannel[3] = Slot14.DP_172; __SlotChannel[4] = Slot5.DP_76; }
	}
	__Pin { __Name = PAD_RDQ27; __Ppid = "93"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_63; __SlotChannel[2] = Slot5.DP_10; __SlotChannel[3] = Slot14.DP_63; __SlotChannel[4] = Slot2.DP_124; }
	}
	__Pin { __Name = PAD_RDQ26; __Ppid = "94"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_68; __SlotChannel[2] = Slot5.DP_9; __SlotChannel[3] = Slot14.DP_164; __SlotChannel[4] = Slot2.DP_154; }
	}
	__Pin { __Name = PAD_RDQ4; __Ppid = "95"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_103; __SlotChannel[2] = Slot9.DP_129; __SlotChannel[3] = Slot13.DP_168; __SlotChannel[4] = Slot2.DP_139; }
	}
	__Pin { __Name = PAD_RDQ29; __Ppid = "96"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_51; __SlotChannel[2] = Slot5.DP_130; __SlotChannel[3] = Slot14.DP_141; __SlotChannel[4] = Slot2.DP_39; }
	}
	__Pin { __Name = PAD_RDQ31; __Ppid = "97"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_163; __SlotChannel[2] = Slot9.DP_149; __SlotChannel[3] = Slot14.DP_133; __SlotChannel[4] = Slot2.DP_148; }
	}
	__Pin { __Name = PAD_RDQ5; __Ppid = "98"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_30; __SlotChannel[2] = Slot9.DP_69; __SlotChannel[3] = Slot13.DP_176; __SlotChannel[4] = Slot2.DP_65; }
	}
	__Pin { __Name = PAD_RDQ3; __Ppid = "99"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_21; __SlotChannel[2] = Slot9.DP_57; __SlotChannel[3] = Slot14.DP_85; __SlotChannel[4] = Slot5.DP_156; }
	}
	__Pin { __Name = PAD_RDQ6; __Ppid = "100"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_41; __SlotChannel[2] = Slot9.DP_83; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot5.DP_118; }
	}
	__Pin { __Name = PAD_RDQ7; __Ppid = "101"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_151; __SlotChannel[2] = Slot9.DP_75; __SlotChannel[3] = Slot13.DP_182; __SlotChannel[4] = Slot5.DP_119; }
	}
	__Pin { __Name = PAD_RDQ8; __Ppid = "102"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_117; __SlotChannel[2] = Slot9.DP_89; __SlotChannel[3] = Slot14.DP_79; __SlotChannel[4] = Slot2.DP_131; }
	}
	__Pin { __Name = PAD_RDQ9; __Ppid = "103"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_50; __SlotChannel[2] = Slot5.DP_71; __SlotChannel[3] = Slot13.DP_0; __SlotChannel[4] = Slot2.DP_102; }
	}
	__Pin { __Name = PAD_RDQM0; __Ppid = "104"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_35; __SlotChannel[2] = Slot9.DP_143; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot2.DP_96; }
	}
	__Pin { __Name = PAD_RDQM1; __Ppid = "105"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_49; __SlotChannel[2] = Slot9.DP_103; __SlotChannel[3] = Slot14.DP_71; __SlotChannel[4] = Slot2.DP_110; }
	}
	__Pin { __Name = PAD_RDQM2; __Ppid = "106"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_36; __SlotChannel[2] = Slot5.DP_33; __SlotChannel[3] = Slot13.DP_147; __SlotChannel[4] = Slot2.DP_49; }
	}
	__Pin { __Name = PAD_RDQM3; __Ppid = "107"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_133; __SlotChannel[2] = Slot9.DP_169; __SlotChannel[3] = Slot14.DP_60; __SlotChannel[4] = Slot2.DP_2; }
	}
	__Pin { __Name = PAD_RDQS0_; __Ppid = "108"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_154; __SlotChannel[2] = Slot5.DP_108; __SlotChannel[3] = Slot14.DP_56; __SlotChannel[4] = Slot6.DP_124; }
	}
	__Pin { __Name = PAD_RDQS0; __Ppid = "109"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_101; __SlotChannel[2] = Slot5.DP_55; __SlotChannel[3] = Slot14.DP_102; __SlotChannel[4] = Slot2.DP_138; }
	}
	__Pin { __Name = PAD_RDQS1_; __Ppid = "110"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_80; __SlotChannel[2] = Slot5.DP_11; __SlotChannel[3] = Slot14.DP_35; __SlotChannel[4] = Slot2.DP_116; }
	}
	__Pin { __Name = PAD_RDQS1; __Ppid = "111"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_162; __SlotChannel[2] = Slot5.DP_142; __SlotChannel[3] = Slot14.DP_97; __SlotChannel[4] = Slot2.DP_71; }
	}
	__Pin { __Name = PAD_RDQS2_; __Ppid = "112"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_1; __SlotChannel[2] = Slot9.DP_77; __SlotChannel[3] = Slot14.DP_107; __SlotChannel[4] = Slot6.DP_42; }
	}
	__Pin { __Name = PAD_RDQS2; __Ppid = "113"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_67; __SlotChannel[2] = Slot5.DP_15; __SlotChannel[3] = Slot14.DP_110; __SlotChannel[4] = Slot2.DP_130; }
	}
	__Pin { __Name = PAD_RDQS3_; __Ppid = "114"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_141; __SlotChannel[2] = Slot5.DP_17; __SlotChannel[3] = Slot14.DP_52; __SlotChannel[4] = Slot2.DP_27; }
	}
	__Pin { __Name = PAD_RDQS3; __Ppid = "115"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_87; __SlotChannel[2] = Slot5.DP_114; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot6.DP_73; }
	}
	__Pin { __Name = PAD_DRVBUS; __Ppid = "116"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_127; __SlotChannel[2] = Slot9.DP_173; __SlotChannel[3] = Slot14.DP_153; __SlotChannel[4] = Slot6.DP_152; }
	}
	__Pin { __Name = PAD_DSI_TE; __Ppid = "117"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_86; __SlotChannel[2] = Slot9.DP_145; __SlotChannel[3] = Slot14.DP_146; __SlotChannel[4] = Slot6.DP_146; }
	}
	__Pin { __Name = PAD_EINT0; __Ppid = "118"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_152; __SlotChannel[2] = Slot5.DP_99; __SlotChannel[3] = Slot6.DP_60; __SlotChannel[4] = Slot2.DP_54; }
	}
	__Pin { __Name = PAD_EINT1; __Ppid = "119"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_54; __SlotChannel[2] = Slot5.DP_145; __SlotChannel[3] = Slot6.DP_93; __SlotChannel[4] = Slot2.DP_20; }
	}
	__Pin { __Name = PAD_EINT10; __Ppid = "120"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_95; __SlotChannel[2] = Slot5.DP_70; __SlotChannel[3] = Slot6.DP_83; __SlotChannel[4] = Slot6.DP_167; }
	}
	__Pin { __Name = PAD_EINT11; __Ppid = "121"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_85; __SlotChannel[2] = Slot13.DP_76; __SlotChannel[3] = Slot14.DP_32; __SlotChannel[4] = Slot6.DP_21; }
	}
	__Pin { __Name = PAD_EINT12; __Ppid = "122"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_11; __SlotChannel[2] = Slot9.DP_86; __SlotChannel[3] = Slot14.DP_91; __SlotChannel[4] = Slot6.DP_103; }
	}
	__Pin { __Name = PAD_EINT2; __Ppid = "123"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_159; __SlotChannel[2] = Slot5.DP_187; __SlotChannel[3] = Slot6.DP_40; __SlotChannel[4] = Slot2.DP_113; }
	}
	__Pin { __Name = PAD_EINT3; __Ppid = "124"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_112; __SlotChannel[2] = Slot5.DP_117; __SlotChannel[3] = Slot14.DP_142; __SlotChannel[4] = Slot2.DP_97; }
	}
	__Pin { __Name = PAD_EINT4; __Ppid = "125"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_147; __SlotChannel[2] = Slot9.DP_44; __SlotChannel[3] = Slot6.DP_164; __SlotChannel[4] = Slot6.DP_148; }
	}
	__Pin { __Name = PAD_EINT5; __Ppid = "126"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_121; __SlotChannel[2] = Slot5.DP_186; __SlotChannel[3] = Slot14.DP_74; __SlotChannel[4] = Slot2.DP_117; }
	}
	__Pin { __Name = PAD_EINT6; __Ppid = "127"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_72; __SlotChannel[2] = Slot5.DP_155; __SlotChannel[3] = Slot6.DP_76; __SlotChannel[4] = Slot6.DP_190; }
	}
	__Pin { __Name = PAD_EINT7; __Ppid = "128"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_153; __SlotChannel[2] = Slot9.DP_45; __SlotChannel[3] = Slot6.DP_69; __SlotChannel[4] = Slot2.DP_137; }
	}
	__Pin { __Name = PAD_EINT8; __Ppid = "129"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_139; __SlotChannel[2] = Slot5.DP_54; __SlotChannel[3] = Slot14.DP_176; __SlotChannel[4] = Slot6.DP_52; }
	}
	__Pin { __Name = PAD_EINT9; __Ppid = "130"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_14; __SlotChannel[2] = Slot2.DP_101; __SlotChannel[3] = Slot6.DP_186; __SlotChannel[4] = Slot6.DP_38; }
	}
	__Pin { __Name = PAD_F2W_CLK; __Ppid = "131"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_27; __SlotChannel[2] = Slot5.DP_64; __SlotChannel[3] = Slot6.DP_178; __SlotChannel[4] = Slot6.DP_176; }
	}
	__Pin { __Name = PAD_F2W_DATA; __Ppid = "132"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_28; __SlotChannel[2] = Slot5.DP_150; __SlotChannel[3] = Slot14.DP_123; __SlotChannel[4] = Slot2.DP_38; }
	}
	__Pin { __Name = PAD_GPS_RXIN; __Ppid = "133"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_98; __SlotChannel[2] = Slot13.DP_184; __SlotChannel[3] = Slot13.DP_81; __SlotChannel[4] = Slot5.DP_170; }
	}
	__Pin { __Name = PAD_GPS_RXIP; __Ppid = "134"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_131; __SlotChannel[2] = Slot5.DP_96; __SlotChannel[3] = Slot13.DP_87; __SlotChannel[4] = Slot5.DP_171; }
	}
	__Pin { __Name = PAD_GPS_RXQN; __Ppid = "135"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_120; __SlotChannel[2] = Slot9.DP_191; __SlotChannel[3] = Slot14.DP_49; __SlotChannel[4] = Slot2.DP_9; }
	}
	__Pin { __Name = PAD_GPS_RXQP; __Ppid = "136"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_80; __SlotChannel[2] = Slot5.DP_31; __SlotChannel[3] = Slot14.DP_55; __SlotChannel[4] = Slot2.DP_17; }
	}
	__Pin { __Name = PAD_IDDIG; __Ppid = "137"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_152; __SlotChannel[2] = Slot9.DP_165; __SlotChannel[3] = Slot14.DP_127; __SlotChannel[4] = Slot6.DP_127; }
	}
	__Pin { __Name = PAD_INT_SIM1; __Ppid = "138"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_109; __SlotChannel[2] = Slot9.DP_127; __SlotChannel[3] = Slot14.DP_161; __SlotChannel[4] = Slot6.DP_175; }
	}
	__Pin { __Name = PAD_INT_SIM2; __Ppid = "139"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_145; __SlotChannel[2] = Slot9.DP_187; __SlotChannel[3] = Slot14.DP_66; __SlotChannel[4] = Slot6.DP_100; }
	}
	__Pin { __Name = PAD_KPCOL0; __Ppid = "140"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_66; __SlotChannel[2] = Slot5.DP_113; __SlotChannel[3] = Slot6.DP_138; __SlotChannel[4] = Slot2.DP_48; }
	}
	__Pin { __Name = PAD_KPCOL1; __Ppid = "141"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_140; __SlotChannel[2] = Slot5.DP_165; __SlotChannel[3] = Slot6.DP_79; __SlotChannel[4] = Slot2.DP_40; }
	}
	__Pin { __Name = PAD_KPROW0; __Ppid = "142"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_146; __SlotChannel[2] = Slot5.DP_107; __SlotChannel[3] = Slot6.DP_130; __SlotChannel[4] = Slot2.DP_62; }
	}
	__Pin { __Name = PAD_KPROW1; __Ppid = "143"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_173; __SlotChannel[2] = Slot5.DP_173; __SlotChannel[3] = Slot6.DP_48; __SlotChannel[4] = Slot2.DP_107; }
	}
	__Pin { __Name = PAD_LCM_RST; __Ppid = "144"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_146; __SlotChannel[2] = Slot9.DP_159; __SlotChannel[3] = Slot14.DP_62; __SlotChannel[4] = Slot6.DP_122; }
	}
	__Pin { __Name = PAD_MAIN_X26M_IN; __Ppid = "145"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_110; __SlotChannel[2] = Slot2.DP_1; __SlotChannel[3] = Slot14.DP_34; __SlotChannel[4] = Slot6.DP_147; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_0; __Ppid = "146"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_12; __SlotChannel[2] = Slot2.DP_128; __SlotChannel[3] = Slot6.DP_5; __SlotChannel[4] = Slot2.DP_90; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_1; __Ppid = "147"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_49; __SlotChannel[2] = Slot5.DP_57; __SlotChannel[3] = Slot6.DP_171; __SlotChannel[4] = Slot6.DP_88; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_2; __Ppid = "148"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_40; __SlotChannel[2] = Slot2.DP_74; __SlotChannel[3] = Slot14.DP_148; __SlotChannel[4] = Slot2.DP_44; }
	}
	__Pin { __Name = PAD_MISC_BSI_CK_3; __Ppid = "149"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_16; __SlotChannel[2] = Slot5.DP_14; __SlotChannel[3] = Slot6.DP_157; __SlotChannel[4] = Slot2.DP_59; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_0; __Ppid = "150"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_55; __SlotChannel[2] = Slot5.DP_5; __SlotChannel[3] = Slot14.DP_36; __SlotChannel[4] = Slot6.DP_87; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_1; __Ppid = "151"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_18; __SlotChannel[2] = Slot5.DP_13; __SlotChannel[3] = Slot14.DP_30; __SlotChannel[4] = Slot6.DP_102; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_2; __Ppid = "152"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_3; __SlotChannel[2] = Slot5.DP_20; __SlotChannel[3] = Slot6.DP_156; __SlotChannel[4] = Slot6.DP_154; }
	}
	__Pin { __Name = PAD_MISC_BSI_DO_3; __Ppid = "153"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_63; __SlotChannel[2] = Slot5.DP_75; __SlotChannel[3] = Slot14.DP_124; __SlotChannel[4] = Slot2.DP_58; }
	}
	__Pin { __Name = PAD_MSDC0_CLK; __Ppid = "154"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_126; __SlotChannel[2] = Slot5.DP_51; __SlotChannel[3] = Slot14.DP_156; __SlotChannel[4] = Slot5.DP_59; }
	}
	__Pin { __Name = PAD_MSDC0_CMD; __Ppid = "155"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_102; __SlotChannel[2] = Slot5.DP_46; __SlotChannel[3] = Slot14.DP_150; __SlotChannel[4] = Slot2.DP_19; }
	}
	__Pin { __Name = PAD_MSDC0_DAT0; __Ppid = "156"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_123; __SlotChannel[2] = Slot13.DP_185; __SlotChannel[3] = Slot14.DP_170; __SlotChannel[4] = Slot2.DP_22; }
	}
	__Pin { __Name = PAD_MSDC0_DAT1; __Ppid = "157"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_116; __SlotChannel[2] = Slot5.DP_38; __SlotChannel[3] = Slot14.DP_144; __SlotChannel[4] = Slot2.DP_30; }
	}
	__Pin { __Name = PAD_MSDC0_DAT2; __Ppid = "158"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_109; __SlotChannel[2] = Slot5.DP_23; __SlotChannel[3] = Slot14.DP_158; __SlotChannel[4] = Slot2.DP_33; }
	}
	__Pin { __Name = PAD_MSDC0_DAT3; __Ppid = "159"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_183; __SlotChannel[2] = Slot5.DP_37; __SlotChannel[3] = Slot14.DP_120; __SlotChannel[4] = Slot2.DP_13; }
	}
	__Pin { __Name = PAD_MSDC0_DAT4; __Ppid = "160"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_110; __SlotChannel[2] = Slot5.DP_1; __SlotChannel[3] = Slot14.DP_87; __SlotChannel[4] = Slot2.DP_16; }
	}
	__Pin { __Name = PAD_MSDC0_DAT5; __Ppid = "161"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_148; __SlotChannel[2] = Slot5.DP_18; __SlotChannel[3] = Slot14.DP_106; __SlotChannel[4] = Slot2.DP_176; }
	}
	__Pin { __Name = PAD_MSDC0_DAT6; __Ppid = "162"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_124; __SlotChannel[2] = Slot5.DP_32; __SlotChannel[3] = Slot14.DP_157; __SlotChannel[4] = Slot2.DP_168; }
	}
	__Pin { __Name = PAD_MSDC0_DAT7; __Ppid = "163"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_121; __SlotChannel[2] = Slot5.DP_26; __SlotChannel[3] = Slot14.DP_46; __SlotChannel[4] = Slot5.DP_58; }
	}
	__Pin { __Name = PAD_MSDC0_DSL; __Ppid = "164"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_115; __SlotChannel[2] = Slot5.DP_7; __SlotChannel[3] = Slot14.DP_185; __SlotChannel[4] = Slot5.DP_136; }
	}
	__Pin { __Name = PAD_MSDC0_RSTB; __Ppid = "165"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_191; __SlotChannel[2] = Slot5.DP_43; __SlotChannel[3] = Slot14.DP_112; __SlotChannel[4] = Slot2.DP_5; }
	}
	__Pin { __Name = PAD_MSDC1_CLK; __Ppid = "166"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_144; __SlotChannel[2] = Slot13.DP_45; __SlotChannel[3] = Slot14.DP_83; __SlotChannel[4] = Slot6.DP_24; }
	}
	__Pin { __Name = PAD_MSDC1_CMD; __Ppid = "167"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_131; __SlotChannel[2] = Slot5.DP_36; __SlotChannel[3] = Slot14.DP_89; __SlotChannel[4] = Slot6.DP_41; }
	}
	__Pin { __Name = PAD_MSDC1_DAT0; __Ppid = "168"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_158; __SlotChannel[2] = Slot5.DP_162; __SlotChannel[3] = Slot14.DP_26; __SlotChannel[4] = Slot6.DP_183; }
	}
	__Pin { __Name = PAD_MSDC1_DAT1; __Ppid = "169"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_60; __SlotChannel[2] = Slot5.DP_88; __SlotChannel[3] = Slot14.DP_92; __SlotChannel[4] = Slot6.DP_106; }
	}
	__Pin { __Name = PAD_MSDC1_DAT2; __Ppid = "170"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_53; __SlotChannel[2] = Slot5.DP_29; __SlotChannel[3] = Slot14.DP_75; __SlotChannel[4] = Slot6.DP_191; }
	}
	__Pin { __Name = PAD_MSDC1_DAT3; __Ppid = "171"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_61; __SlotChannel[2] = Slot5.DP_168; __SlotChannel[3] = Slot14.DP_103; __SlotChannel[4] = Slot2.DP_185; }
	}
	__Pin { __Name = PAD_PA_VM0; __Ppid = "172"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_73; __SlotChannel[2] = Slot5.DP_103; __SlotChannel[3] = Slot14.DP_134; __SlotChannel[4] = Slot2.DP_83; }
	}
	__Pin { __Name = PAD_PA_VM1; __Ppid = "173"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_9; __SlotChannel[2] = Slot5.DP_40; __SlotChannel[3] = Slot6.DP_104; __SlotChannel[4] = Slot2.DP_69; }
	}
	__Pin { __Name = PAD_PWM_A; __Ppid = "174"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_5; __SlotChannel[2] = Slot5.DP_151; __SlotChannel[3] = Slot6.DP_107; __SlotChannel[4] = Slot2.DP_6; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CK; __Ppid = "175"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_65; __SlotChannel[2] = Slot13.DP_58; __SlotChannel[3] = Slot14.DP_69; __SlotChannel[4] = Slot6.DP_25; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_CSN; __Ppid = "176"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_139; __SlotChannel[2] = Slot5.DP_154; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot6.DP_177; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MI; __Ppid = "177"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_150; __SlotChannel[2] = Slot5.DP_30; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot6.DP_35; }
	}
	__Pin { __Name = PAD_PWRAP_SPI0_MO; __Ppid = "178"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_78; __SlotChannel[2] = Slot5.DP_22; __SlotChannel[3] = Slot14.DP_143; __SlotChannel[4] = Slot6.DP_29; }
	}
	__Pin { __Name = PAD_RCN; __Ppid = "179"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_43; __SlotChannel[2] = Slot9.DP_150; __SlotChannel[3] = Slot14.DP_90; __SlotChannel[4] = Slot2.DP_84; }
	}
	__Pin { __Name = PAD_RCN_A; __Ppid = "180"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_64; __SlotChannel[2] = Slot5.DP_66; __SlotChannel[3] = Slot6.DP_97; __SlotChannel[4] = Slot2.DP_112; }
	}
	__Pin { __Name = PAD_RCP; __Ppid = "181"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_149; __SlotChannel[2] = Slot9.DP_94; __SlotChannel[3] = Slot14.DP_77; __SlotChannel[4] = Slot2.DP_78; }
	}
	__Pin { __Name = PAD_RCP_A; __Ppid = "182"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_25; __SlotChannel[2] = Slot9.DP_185; __SlotChannel[3] = Slot6.DP_89; __SlotChannel[4] = Slot6.DP_12; }
	}
	__Pin { __Name = PAD_RDN0; __Ppid = "183"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_96; __SlotChannel[2] = Slot13.DP_136; __SlotChannel[3] = Slot6.DP_58; __SlotChannel[4] = Slot2.DP_125; }
	}
	__Pin { __Name = PAD_RDN0_A; __Ppid = "184"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_78; __SlotChannel[2] = Slot2.DP_109; __SlotChannel[3] = Slot6.DP_57; __SlotChannel[4] = Slot6.DP_32; }
	}
	__Pin { __Name = PAD_RDN1; __Ppid = "185"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_37; __SlotChannel[2] = Slot9.DP_172; __SlotChannel[3] = Slot14.DP_73; __SlotChannel[4] = Slot2.DP_183; }
	}
	__Pin { __Name = PAD_RDN1_A; __Ppid = "186"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_85; __SlotChannel[2] = Slot5.DP_140; __SlotChannel[3] = Slot6.DP_143; __SlotChannel[4] = Slot2.DP_150; }
	}
	__Pin { __Name = PAD_RDN2; __Ppid = "187"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_69; __SlotChannel[2] = Slot13.DP_44; __SlotChannel[3] = Slot14.DP_171; __SlotChannel[4] = Slot2.DP_144; }
	}
	__Pin { __Name = PAD_RDN3; __Ppid = "188"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_31; __SlotChannel[2] = Slot5.DP_190; __SlotChannel[3] = Slot14.DP_118; __SlotChannel[4] = Slot2.DP_106; }
	}
	__Pin { __Name = PAD_RDP0; __Ppid = "189"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_177; __SlotChannel[2] = Slot13.DP_59; __SlotChannel[3] = Slot6.DP_59; __SlotChannel[4] = Slot2.DP_149; }
	}
	__Pin { __Name = PAD_RDP0_A; __Ppid = "190"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_39; __SlotChannel[2] = Slot2.DP_115; __SlotChannel[3] = Slot6.DP_129; __SlotChannel[4] = Slot2.DP_158; }
	}
	__Pin { __Name = PAD_RDP1; __Ppid = "191"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_111; __SlotChannel[2] = Slot5.DP_133; __SlotChannel[3] = Slot14.DP_81; __SlotChannel[4] = Slot2.DP_191; }
	}
	__Pin { __Name = PAD_RDP1_A; __Ppid = "192"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_70; __SlotChannel[2] = Slot5.DP_164; __SlotChannel[3] = Slot6.DP_135; __SlotChannel[4] = Slot6.DP_26; }
	}
	__Pin { __Name = PAD_RDP2; __Ppid = "193"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_2; __SlotChannel[2] = Slot5.DP_35; __SlotChannel[3] = Slot14.DP_184; __SlotChannel[4] = Slot6.DP_18; }
	}
	__Pin { __Name = PAD_RDP3; __Ppid = "194"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_89; __SlotChannel[2] = Slot5.DP_49; __SlotChannel[3] = Slot14.DP_119; __SlotChannel[4] = Slot2.DP_98; }
	}
	__Pin { __Name = PAD_REFP; __Ppid = "195"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_124; __SlotChannel[2] = Slot2.DP_133; __SlotChannel[3] = Slot14.DP_28; __SlotChannel[4] = Slot6.DP_63; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_CK; __Ppid = "196"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_2; __SlotChannel[2] = Slot5.DP_69; __SlotChannel[3] = Slot14.DP_50; __SlotChannel[4] = Slot6.DP_67; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D0; __Ppid = "197"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_54; __SlotChannel[2] = Slot2.DP_134; __SlotChannel[3] = Slot14.DP_96; __SlotChannel[4] = Slot2.DP_79; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D1; __Ppid = "198"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_4; __SlotChannel[2] = Slot5.DP_0; __SlotChannel[3] = Slot14.DP_42; __SlotChannel[4] = Slot6.DP_110; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_D2; __Ppid = "199"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_132; __SlotChannel[2] = Slot5.DP_143; __SlotChannel[3] = Slot6.DP_170; __SlotChannel[4] = Slot2.DP_77; }
	}
	__Pin { __Name = PAD_RFIC0_BSI_EN; __Ppid = "200"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_62; __SlotChannel[2] = Slot5.DP_135; __SlotChannel[3] = Slot14.DP_51; __SlotChannel[4] = Slot6.DP_141; }
	}
	__Pin { __Name = PAD_RTC32K_CK; __Ppid = "201"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_116; __SlotChannel[2] = Slot5.DP_56; __SlotChannel[3] = Slot13.DP_148; __SlotChannel[4] = Slot6.DP_95; }
	}
	__Pin { __Name = PAD_SCL_APPM; __Ppid = "202"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_64; __SlotChannel[2] = Slot9.DP_178; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot2.DP_157; }
	}
	__Pin { __Name = PAD_SCL0; __Ppid = "203"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_161; __SlotChannel[2] = Slot5.DP_6; __SlotChannel[3] = Slot6.DP_172; __SlotChannel[4] = Slot2.DP_52; }
	}
	__Pin { __Name = PAD_SCL1; __Ppid = "204"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_65; __SlotChannel[2] = Slot5.DP_125; __SlotChannel[3] = Slot6.DP_77; __SlotChannel[4] = Slot2.DP_111; }
	}
	__Pin { __Name = PAD_SCL2; __Ppid = "205"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_84; __SlotChannel[2] = Slot5.DP_183; __SlotChannel[3] = Slot14.DP_88; __SlotChannel[4] = Slot2.DP_172; }
	}
	__Pin { __Name = PAD_SCL3; __Ppid = "206"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_98; __SlotChannel[2] = Slot5.DP_63; __SlotChannel[3] = Slot14.DP_18; __SlotChannel[4] = Slot6.DP_3; }
	}
	__Pin { __Name = PAD_SDA_APPM; __Ppid = "207"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_92; __SlotChannel[2] = Slot9.DP_186; __SlotChannel[3] = Slot14.DP_169; __SlotChannel[4] = Slot2.DP_170; }
	}
	__Pin { __Name = PAD_SDA0; __Ppid = "208"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_106; __SlotChannel[2] = Slot5.DP_149; __SlotChannel[3] = Slot14.DP_68; __SlotChannel[4] = Slot2.DP_103; }
	}
	__Pin { __Name = PAD_SDA1; __Ppid = "209"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_126; __SlotChannel[2] = Slot5.DP_111; __SlotChannel[3] = Slot6.DP_90; __SlotChannel[4] = Slot2.DP_89; }
	}
	__Pin { __Name = PAD_SDA2; __Ppid = "210"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_107; __SlotChannel[2] = Slot5.DP_132; __SlotChannel[3] = Slot14.DP_190; __SlotChannel[4] = Slot2.DP_177; }
	}
	__Pin { __Name = PAD_SDA3; __Ppid = "211"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_8; __SlotChannel[2] = Slot13.DP_118; __SlotChannel[3] = Slot14.DP_38; __SlotChannel[4] = Slot2.DP_76; }
	}
	__Pin { __Name = PAD_SIM1_SCLK; __Ppid = "212"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_120; __SlotChannel[2] = Slot5.DP_41; __SlotChannel[3] = Slot14.DP_155; __SlotChannel[4] = Slot6.DP_10; }
	}
	__Pin { __Name = PAD_SIM1_SIO; __Ppid = "213"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_112; __SlotChannel[2] = Slot5.DP_176; __SlotChannel[3] = Slot14.DP_149; __SlotChannel[4] = Slot2.DP_184; }
	}
	__Pin { __Name = PAD_SIM1_SRST; __Ppid = "214"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_106; __SlotChannel[2] = Slot5.DP_50; __SlotChannel[3] = Slot14.DP_163; __SlotChannel[4] = Slot2.DP_171; }
	}
	__Pin { __Name = PAD_SIM2_SCLK; __Ppid = "215"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_47; __SlotChannel[2] = Slot5.DP_182; __SlotChannel[3] = Slot14.DP_125; __SlotChannel[4] = Slot6.DP_55; }
	}
	__Pin { __Name = PAD_SIM2_SIO; __Ppid = "216"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_39; __SlotChannel[2] = Slot5.DP_42; __SlotChannel[3] = Slot14.DP_117; __SlotChannel[4] = Slot6.DP_49; }
	}
	__Pin { __Name = PAD_SIM2_SRST; __Ppid = "217"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_70; __SlotChannel[2] = Slot5.DP_100; __SlotChannel[3] = Slot14.DP_111; __SlotChannel[4] = Slot6.DP_11; }
	}
	__Pin { __Name = PAD_SPI_CLK; __Ppid = "218"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_160; __SlotChannel[2] = Slot5.DP_93; __SlotChannel[3] = Slot6.DP_53; __SlotChannel[4] = Slot2.DP_132; }
	}
	__Pin { __Name = PAD_SPI_CSB; __Ppid = "219"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_165; __SlotChannel[2] = Slot5.DP_179; __SlotChannel[3] = Slot6.DP_20; __SlotChannel[4] = Slot2.DP_121; }
	}
	__Pin { __Name = PAD_SPI_MI; __Ppid = "220"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_62; __SlotChannel[2] = Slot5.DP_121; __SlotChannel[3] = Slot6.DP_85; __SlotChannel[4] = Slot2.DP_28; }
	}
	__Pin { __Name = PAD_SPI_MO; __Ppid = "221"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_0; __SlotChannel[2] = Slot5.DP_159; __SlotChannel[3] = Slot6.DP_99; __SlotChannel[4] = Slot2.DP_14; }
	}
	__Pin { __Name = PAD_SRCLKENA0; __Ppid = "222"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_71; __SlotChannel[2] = Slot5.DP_148; __SlotChannel[3] = Slot14.DP_135; __SlotChannel[4] = Slot6.DP_169; }
	}
	__Pin { __Name = PAD_SRCLKENA1; __Ppid = "223"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_79; __SlotChannel[2] = Slot5.DP_21; __SlotChannel[3] = Slot14.DP_24; __SlotChannel[4] = Slot6.DP_64; }
	}
	__Pin { __Name = PAD_SRCLKENAI; __Ppid = "224"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_132; __SlotChannel[2] = Slot5.DP_126; __SlotChannel[3] = Slot6.DP_71; __SlotChannel[4] = Slot2.DP_34; }
	}
	__Pin { __Name = PAD_SYSRSTB; __Ppid = "225"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_164; __SlotChannel[2] = Slot5.DP_16; __SlotChannel[3] = Slot14.DP_129; __SlotChannel[4] = Slot6.DP_163; }
	}
	__Pin { __Name = PAD_TCN; __Ppid = "226"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_100; __SlotChannel[2] = Slot13.DP_77; __SlotChannel[3] = Slot14.DP_70; __SlotChannel[4] = Slot6.DP_78; }
	}
	__Pin { __Name = PAD_TCP; __Ppid = "227"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_108; __SlotChannel[2] = Slot13.DP_90; __SlotChannel[3] = Slot14.DP_44; __SlotChannel[4] = Slot6.DP_155; }
	}
	__Pin { __Name = PAD_TDN0; __Ppid = "228"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_176; __SlotChannel[2] = Slot13.DP_170; __SlotChannel[3] = Slot14.DP_137; __SlotChannel[4] = Slot6.DP_98; }
	}
	__Pin { __Name = PAD_TDN1; __Ppid = "229"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_122; __SlotChannel[2] = Slot5.DP_110; __SlotChannel[3] = Slot14.DP_84; __SlotChannel[4] = Slot6.DP_92; }
	}
	__Pin { __Name = PAD_TDN2; __Ppid = "230"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_190; __SlotChannel[2] = Slot13.DP_119; __SlotChannel[3] = Slot14.DP_59; __SlotChannel[4] = Slot6.DP_125; }
	}
	__Pin { __Name = PAD_TDN3; __Ppid = "231"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_186; __SlotChannel[2] = Slot13.DP_105; __SlotChannel[3] = Slot14.DP_58; __SlotChannel[4] = Slot6.DP_84; }
	}
	__Pin { __Name = PAD_TDP0; __Ppid = "232"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_168; __SlotChannel[2] = Slot13.DP_157; __SlotChannel[3] = Slot14.DP_136; __SlotChannel[4] = Slot6.DP_1; }
	}
	__Pin { __Name = PAD_TDP1; __Ppid = "233"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_114; __SlotChannel[2] = Slot5.DP_116; __SlotChannel[3] = Slot14.DP_76; __SlotChannel[4] = Slot6.DP_111; }
	}
	__Pin { __Name = PAD_TDP2; __Ppid = "234"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_182; __SlotChannel[2] = Slot13.DP_156; __SlotChannel[3] = Slot14.DP_78; __SlotChannel[4] = Slot6.DP_149; }
	}
	__Pin { __Name = PAD_TDP3; __Ppid = "235"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_93; __SlotChannel[2] = Slot5.DP_2; __SlotChannel[3] = Slot14.DP_45; __SlotChannel[4] = Slot6.DP_117; }
	}
	__Pin { __Name = PAD_TESTMODE; __Ppid = "236"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_178; __SlotChannel[2] = Slot5.DP_8; __SlotChannel[3] = Slot14.DP_57; __SlotChannel[4] = Slot6.DP_7; }
	}
	__Pin { __Name = PAD_TX_SWAP0; __Ppid = "237"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_141; __SlotChannel[2] = Slot5.DP_97; __SlotChannel[3] = Slot14.DP_162; __SlotChannel[4] = Slot2.DP_75; }
	}
	__Pin { __Name = PAD_TX_SWAP1; __Ppid = "238"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_36; __SlotChannel[2] = Slot2.DP_88; __SlotChannel[3] = Slot6.DP_91; __SlotChannel[4] = Slot6.DP_168; }
	}
	__Pin { __Name = PAD_TX_SWAP2; __Ppid = "239"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_67; __SlotChannel[2] = Slot5.DP_34; __SlotChannel[3] = Slot14.DP_128; __SlotChannel[4] = Slot2.DP_135; }
	}
	__Pin { __Name = PAD_TX_SWAP3; __Ppid = "240"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_30; __SlotChannel[2] = Slot5.DP_89; __SlotChannel[3] = Slot6.DP_105; __SlotChannel[4] = Slot2.DP_143; }
	}
	__Pin { __Name = PAD_URXD0; __Ppid = "241"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_61; __SlotChannel[2] = Slot5.DP_163; __SlotChannel[3] = Slot6.DP_137; __SlotChannel[4] = Slot2.DP_186; }
	}
	__Pin { __Name = PAD_UTXD0; __Ppid = "242"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_33; __SlotChannel[2] = Slot2.DP_123; __SlotChannel[3] = Slot6.DP_75; __SlotChannel[4] = Slot6.DP_161; }
	}
	__Pin { __Name = PAD_VREF_AP; __Ppid = "243"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_42; __SlotChannel[2] = Slot5.DP_47; __SlotChannel[3] = Slot13.DP_102; __SlotChannel[4] = Slot2.DP_35; }
	}
	__Pin { __Name = PAD_VREF_CA; __Ppid = "244"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_107; __SlotChannel[2] = Slot5.DP_128; __SlotChannel[3] = Slot13.DP_101; __SlotChannel[4] = Slot2.DP_15; }
	}
	__Pin { __Name = PAD_VREF_DQ; __Ppid = "245"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_82; __SlotChannel[2] = Slot5.DP_4; __SlotChannel[3] = Slot13.DP_154; __SlotChannel[4] = Slot2.DP_21; }
	}
	__Pin { __Name = PAD_WATCHDOG; __Ppid = "246"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_94; __SlotChannel[2] = Slot5.DP_124; __SlotChannel[3] = Slot14.DP_64; __SlotChannel[4] = Slot6.DP_15; }
	}
	__Pin { __Name = PAD_WB_CTRL0; __Ppid = "247"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_181; __SlotChannel[2] = Slot5.DP_123; __SlotChannel[3] = Slot14.DP_108; __SlotChannel[4] = Slot2.DP_86; }
	}
	__Pin { __Name = PAD_WB_CTRL1; __Ppid = "248"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_166; __SlotChannel[2] = Slot5.DP_115; __SlotChannel[3] = Slot14.DP_114; __SlotChannel[4] = Slot2.DP_72; }
	}
	__Pin { __Name = PAD_WB_CTRL2; __Ppid = "249"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_175; __SlotChannel[2] = Slot5.DP_147; __SlotChannel[3] = Slot14.DP_113; __SlotChannel[4] = Slot2.DP_80; }
	}
	__Pin { __Name = PAD_WB_CTRL3; __Ppid = "250"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_187; __SlotChannel[2] = Slot5.DP_167; __SlotChannel[3] = Slot14.DP_100; __SlotChannel[4] = Slot2.DP_147; }
	}
	__Pin { __Name = PAD_WB_CTRL4; __Ppid = "251"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_189; __SlotChannel[2] = Slot5.DP_153; __SlotChannel[3] = Slot14.DP_94; __SlotChannel[4] = Slot2.DP_95; }
	}
	__Pin { __Name = PAD_WB_CTRL5; __Ppid = "252"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_180; __SlotChannel[2] = Slot5.DP_161; __SlotChannel[3] = Slot14.DP_86; __SlotChannel[4] = Slot2.DP_87; }
	}
	__Pin { __Name = PAD_WB_RSTB; __Ppid = "253"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_138; __SlotChannel[2] = Slot9.DP_171; __SlotChannel[3] = Slot6.DP_150; __SlotChannel[4] = Slot6.DP_4; }
	}
	__Pin { __Name = PAD_WB_RXIN; __Ppid = "254"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_34; __SlotChannel[2] = Slot13.DP_91; __SlotChannel[3] = Slot14.DP_33; __SlotChannel[4] = Slot5.DP_137; }
	}
	__Pin { __Name = PAD_WB_RXIP; __Ppid = "255"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_40; __SlotChannel[2] = Slot13.DP_104; __SlotChannel[3] = Slot14.DP_27; __SlotChannel[4] = Slot2.DP_162; }
	}
	__Pin { __Name = PAD_WB_RXQN; __Ppid = "256"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_9; __SlotChannel[2] = Slot9.DP_177; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot2.DP_25; }
	}
	__Pin { __Name = PAD_WB_RXQP; __Ppid = "257"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_129; __SlotChannel[2] = Slot9.DP_183; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot2.DP_24; }
	}
	__Pin { __Name = PAD_WB_SCLK; __Ppid = "258"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot13.DP_179; __SlotChannel[2] = Slot5.DP_175; __SlotChannel[3] = Slot6.DP_54; __SlotChannel[4] = Slot2.DP_99; }
	}
	__Pin { __Name = PAD_WB_SDATA; __Ppid = "259"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_174; __SlotChannel[2] = Slot5.DP_95; __SlotChannel[3] = Slot6.DP_34; __SlotChannel[4] = Slot2.DP_140; }
	}
	__Pin { __Name = PAD_WB_SEN; __Ppid = "260"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_167; __SlotChannel[2] = Slot5.DP_87; __SlotChannel[3] = Slot6.DP_28; __SlotChannel[4] = Slot2.DP_66; }
	}
	__Pin { __Name = PAD_XIN_WBG; __Ppid = "261"; __XCoord = (120,120); __Shape = 16; __PinType = Type_InOut; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot9.DP_130; __SlotChannel[2] = Slot2.DP_0; __SlotChannel[3] = Slot6.DP_0; __SlotChannel[4] = Slot2.DP_7; }
	}
	__Pin { __Name = DDRV; __Ppid = "262"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_DVFS; __Ppid = "263"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_MD1; __Ppid = "264"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_MFG; __Ppid = "265"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_MODEM; __Ppid = "266"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_SRAM_MODEM; __Ppid = "267"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_TOP; __Ppid = "268"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD18; __Ppid = "269"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AUXIN; __Ppid = "270"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD10_SSUSB; __Ppid = "271"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD18; __Ppid = "272"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD18_AP; __Ppid = "273"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD18_WBG; __Ppid = "274"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD28_DAC; __Ppid = "275"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = AVDD33_USB; __Ppid = "276"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_EFUSE; __Ppid = "277"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD_SRAM; __Ppid = "278"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD28_MSDC1; __Ppid = "279"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = DVDD28_SIM; __Ppid = "280"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = K2; __Ppid = "281"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_88; __SlotChannel[2] = Slot0.CBIT_104; __SlotChannel[3] = Slot0.CBIT_29; __SlotChannel[4] = Slot0.CBIT_19; }
	}
	__Pin { __Name = K9; __Ppid = "282"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_60; __SlotChannel[2] = Slot0.CBIT_87; __SlotChannel[3] = Slot0.CBIT_11; __SlotChannel[4] = Slot0.CBIT_52; }
	}
	__Pin { __Name = K10; __Ppid = "283"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_69; __SlotChannel[2] = Slot0.CBIT_59; __SlotChannel[3] = Slot0.CBIT_23; __SlotChannel[4] = Slot0.CBIT_100; }
	}
	__Pin { __Name = K11; __Ppid = "284"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_51; __SlotChannel[2] = Slot0.CBIT_47; __SlotChannel[3] = Slot0.CBIT_115; __SlotChannel[4] = Slot0.CBIT_95; }
	}
	__Pin { __Name = K12; __Ppid = "285"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_63; __SlotChannel[2] = Slot0.CBIT_93; __SlotChannel[3] = Slot0.CBIT_32; __SlotChannel[4] = Slot0.CBIT_83; }
	}
	__Pin { __Name = K13; __Ppid = "286"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_75; __SlotChannel[2] = Slot0.CBIT_54; __SlotChannel[3] = Slot0.CBIT_44; __SlotChannel[4] = Slot0.CBIT_53; }
	}
	__Pin { __Name = K14; __Ppid = "287"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_67; __SlotChannel[2] = Slot0.CBIT_12; __SlotChannel[3] = Slot0.CBIT_25; __SlotChannel[4] = Slot0.CBIT_34; }
	}
	__Pin { __Name = K15; __Ppid = "288"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_68; __SlotChannel[2] = Slot0.CBIT_18; __SlotChannel[3] = Slot0.CBIT_94; __SlotChannel[4] = Slot0.CBIT_45; }
	}
	__Pin { __Name = K16; __Ppid = "289"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_81; __SlotChannel[2] = Slot0.CBIT_117; __SlotChannel[3] = Slot0.CBIT_50; __SlotChannel[4] = Slot0.CBIT_84; }
	}
	__Pin { __Name = K17; __Ppid = "290"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_118; __SlotChannel[2] = Slot0.CBIT_48; __SlotChannel[3] = Slot0.CBIT_56; __SlotChannel[4] = Slot0.CBIT_7; }
	}
	__Pin { __Name = K18; __Ppid = "291"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_124; __SlotChannel[2] = Slot0.CBIT_70; __SlotChannel[3] = Slot0.CBIT_58; __SlotChannel[4] = Slot0.CBIT_6; }
	}
	__Pin { __Name = K19; __Ppid = "292"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_55; __SlotChannel[2] = Slot0.CBIT_65; __SlotChannel[3] = Slot0.CBIT_85; __SlotChannel[4] = Slot0.CBIT_31; }
	}
	__Pin { __Name = K25; __Ppid = "293"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_43; __SlotChannel[2] = Slot0.CBIT_61; __SlotChannel[3] = Slot0.CBIT_46; __SlotChannel[4] = Slot0.CBIT_125; }
	}
	__Pin { __Name = K26; __Ppid = "294"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_2; __SlotChannel[2] = Slot0.CBIT_64; __SlotChannel[3] = Slot0.CBIT_78; __SlotChannel[4] = Slot0.CBIT_105; }
	}
	__Pin { __Name = K27; __Ppid = "295"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_3; __SlotChannel[2] = Slot0.CBIT_62; __SlotChannel[3] = Slot0.CBIT_79; __SlotChannel[4] = Slot0.CBIT_36; }
	}
	__Pin { __Name = K28; __Ppid = "296"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_128; __SlotChannel[2] = Slot0.CBIT_71; __SlotChannel[3] = Slot0.CBIT_40; __SlotChannel[4] = Slot0.CBIT_1; }
	}
	__Pin { __Name = K29; __Ppid = "297"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_74; __SlotChannel[2] = Slot0.CBIT_126; __SlotChannel[3] = Slot0.CBIT_77; __SlotChannel[4] = Slot0.CBIT_24; }
	}
	__Pin { __Name = K30; __Ppid = "298"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_49; __SlotChannel[2] = Slot0.CBIT_42; __SlotChannel[3] = Slot0.CBIT_80; __SlotChannel[4] = Slot0.CBIT_30; }
	}
	__Pin { __Name = K31; __Ppid = "299"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_37; __SlotChannel[2] = Slot0.CBIT_92; __SlotChannel[3] = Slot0.CBIT_39; __SlotChannel[4] = Slot0.CBIT_13; }
	}
	__Pin { __Name = K32; __Ppid = "300"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_82; __SlotChannel[2] = Slot0.CBIT_116; __SlotChannel[3] = Slot0.CBIT_86; __SlotChannel[4] = Slot0.CBIT_106; }
	}
	__Pin { __Name = K33; __Ppid = "301"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_73; __SlotChannel[2] = Slot0.CBIT_111; __SlotChannel[3] = Slot0.CBIT_91; __SlotChannel[4] = Slot0.CBIT_121; }
	}
	__Pin { __Name = K34; __Ppid = "302"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_66; __SlotChannel[2] = Slot0.CBIT_123; __SlotChannel[3] = Slot0.CBIT_35; __SlotChannel[4] = Slot0.CBIT_4; }
	}
	__Pin { __Name = K35; __Ppid = "303"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_72; __SlotChannel[2] = Slot0.CBIT_99; __SlotChannel[3] = Slot0.CBIT_41; __SlotChannel[4] = Slot0.CBIT_5; }
	}
	__Pin { __Name = K36; __Ppid = "304"; __XCoord = (120,120); __Shape = 16; __PinType = Type_SDUCBIT; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = Slot0.CBIT_76; __SlotChannel[2] = Slot0.CBIT_127; __SlotChannel[3] = Slot0.CBIT_110; __SlotChannel[4] = Slot0.CBIT_122; }
	}
	__Pin { __Name = R5V; __Ppid = "305"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUR5V" }; __SlotChannel[1] = Slot0.R5V_1; __SlotChannel[2] = Slot0.R5V_1; __SlotChannel[3] = Slot0.R5V_1; __SlotChannel[4] = Slot0.R5V_1; }
	}
	__Pin { __Name = P5V; __Ppid = "306"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP5V" }; __SlotChannel[1] = Slot0.P5V_1; __SlotChannel[2] = Slot0.P5V_1; __SlotChannel[3] = Slot0.P5V_1; __SlotChannel[4] = Slot0.P5V_1; }
	}
	__Pin { __Name = N5V; __Ppid = "307"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUN5V" }; __SlotChannel[1] = Slot0.N5V_1; __SlotChannel[2] = Slot0.N5V_1; __SlotChannel[3] = Slot0.N5V_1; __SlotChannel[4] = Slot0.N5V_1; }
	}
	__Pin { __Name = P12V; __Ppid = "308"; __XCoord = (120,120); __Shape = 16; __PinType = Type_DIBUtilities; 
		__Connection[0] { __Instrument { "SDUP12V" }; __SlotChannel[1] = Slot0.P12V_1; __SlotChannel[2] = Slot0.P12V_1; __SlotChannel[3] = Slot0.P12V_1; __SlotChannel[4] = Slot0.P12V_1; }
	}
	__Pin { __Name = PAD_APC1; __Ppid = "309"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IN; __Ppid = "310"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_IP; __Ppid = "311"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QN; __Ppid = "312"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_DPDADC_QP; __Ppid = "313"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIN; __Ppid = "314"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBIP; __Ppid = "315"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQN; __Ppid = "316"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX1_BBQP; __Ppid = "317"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIN; __Ppid = "318"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBIP; __Ppid = "319"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQN; __Ppid = "320"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_DRX2_BBQP; __Ppid = "321"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIN; __Ppid = "322"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBIP; __Ppid = "323"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQN; __Ppid = "324"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX1_BBQP; __Ppid = "325"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIN; __Ppid = "326"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBIP; __Ppid = "327"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQN; __Ppid = "328"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_PRX2_BBQP; __Ppid = "329"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_N; __Ppid = "330"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RFIC_ET_P; __Ppid = "331"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_RX_REF; __Ppid = "332"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXN; __Ppid = "333"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_RXP; __Ppid = "334"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXN; __Ppid = "335"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_TXP; __Ppid = "336"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_VRT; __Ppid = "337"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_SSUSB_XTALI; __Ppid = "338"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_MEMPLL; __Ppid = "339"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TN_PLLGP; __Ppid = "340"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_MEMPLL; __Ppid = "341"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_TP_PLLGP; __Ppid = "342"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIN; __Ppid = "343"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBIP; __Ppid = "344"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQN; __Ppid = "345"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_MAIN_TX_BBQP; __Ppid = "346"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P0; __Ppid = "347"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DM_P1; __Ppid = "348"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P0; __Ppid = "349"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_USB_DP_P1; __Ppid = "350"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIN; __Ppid = "351"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXIP; __Ppid = "352"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQN; __Ppid = "353"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_WB_TXQP; __Ppid = "354"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN2_A; __Ppid = "355"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDN3_A; __Ppid = "356"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP2_A; __Ppid = "357"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDP3_A; __Ppid = "358"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA10; __Ppid = "359"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA11; __Ppid = "360"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA12; __Ppid = "361"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA13; __Ppid = "362"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA14; __Ppid = "363"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RA15; __Ppid = "364"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA0; __Ppid = "365"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA1; __Ppid = "366"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RBA2; __Ppid = "367"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1; __Ppid = "368"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RCLK1_; __Ppid = "369"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RDUMMY0; __Ppid = "370"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRCAS_; __Ppid = "371"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRESET; __Ppid = "372"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_RRWE_; __Ppid = "373"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_VRT; __Ppid = "374"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__Pin { __Name = PAD_REXTDN; __Ppid = "375"; __XCoord = (120,120); __Shape = 16; __PinType = Type_NullPins; 
		__Connection[0] { }
	}
	__MaxSite = 4;
}

__PinType Type_InOut {
    __Type = DigitalPin;
}
__PinType Type_Supply {
    __Type = VIPin;
    Max {
        PinCurrent = __Expression { __String = "2A"; }
    }
}
__PinType Type_DSP {
    __Type = DSPPin;
    __Direction = Input;
}
__PinType Type_CBIT {
    __Type = CBitPin;
}
__PinType Type_DIBUtilities {
    __Type = ResourcePin;
}
__PinType Type_VI {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-300mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "300mA"; }
    }
}
__PinType Type_NullPins {
    __Type = NullPin;
}
__PinType Type_Supply_DPS16 {
    __Type = VIPin;
    Max {
        PinCurrent = __Expression { __String = "2A"; }
    }
}
__PinType Type_Supply_DPS16_4A {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4A"; }
    }
}
__PinType Type_Supply_DPS16_8A {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8A"; }
    }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
}
__PinType Type_Supply_HDVI_100mA {
    __Type = VIPin;
    Max {
        PinCurrent = __Expression { __String = "200mA"; }
    }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
}
__PinType Type_Supply_HDVI_250mA {
    __Type = VIPin;
    Max {
        PinCurrent = __Expression { __String = "250mA"; }
    }
}
__PinType Type_Supply_HDVI_512mA {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "450mA"; }
    }
}
__PinType Type_Supply_HDVI_1A {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "350mA"; }
    }
}

__PinType Type_SDUCBIT {
    __Type = CBitPin;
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

//------------------------------------------------------------------------------
__PinType PinTypeNull {
    __Type = NullPin;
}
//------------------------------------------------------------------------------
__PinType PinTypeResource {
    __Type = ResourcePin;
}
//------------------------------------------------------------------------------
__PinType PinTypeVI {
    __Type = VIPin;
}
//------------------------------------------------------------------------------
__PinType PinTypeBiDirDigNoTerm {
    __Type = DigitalPin;
}
//------------------------------------------------------------------------------
__PinType PinTypeInputDigNoTerm {
    __Type = DigitalPin;
}
//------------------------------------------------------------------------------
__PinType PinTypeOutpuDigNoTerm {
    __Type = DigitalPin;
}

__PinType Type_Supply_HDVI_200mA_gang {
    __Type = VIPin;
    Max {
        PinCurrent = __Expression { __String = "250mA"; }
    }
}
