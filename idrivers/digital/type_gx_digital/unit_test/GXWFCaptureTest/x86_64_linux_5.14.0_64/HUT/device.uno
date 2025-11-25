Unison:SyntaxRevision7.000000;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}
__PinType PinTypeNull {
    __Type = NullPin;
}

// Quad site per instrument Adapterboard for odd-even DPIN96 and odd-even Stinger loadboards

__AdapterBoard GX_QuadSites_PerInstrument_Adapterboard {
	__Pin { __Name = D0_DA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}
	__Pin { __Name = D0_DB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
	}

	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_16; __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_18; __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_22; __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_24; __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; }
	}
	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_17; __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_19; __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_21; __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_23; __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_25; __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; }
	}
	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_64; __SlotChannel[2] = @Slot0.DP_80; __SlotChannel[3] = @Slot0.DP_96; __SlotChannel[4] = @Slot0.DP_112; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_66; __SlotChannel[2] = @Slot0.DP_82; __SlotChannel[3] = @Slot0.DP_98; __SlotChannel[4] = @Slot0.DP_114; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_68; __SlotChannel[2] = @Slot0.DP_84; __SlotChannel[3] = @Slot0.DP_100; __SlotChannel[4] = @Slot0.DP_116; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_70; __SlotChannel[2] = @Slot0.DP_86; __SlotChannel[3] = @Slot0.DP_102; __SlotChannel[4] = @Slot0.DP_118; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_72; __SlotChannel[2] = @Slot0.DP_88; __SlotChannel[3] = @Slot0.DP_104; __SlotChannel[4] = @Slot0.DP_120; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_74; __SlotChannel[2] = @Slot0.DP_90; __SlotChannel[3] = @Slot0.DP_106; __SlotChannel[4] = @Slot0.DP_122; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_76; __SlotChannel[2] = @Slot0.DP_92; __SlotChannel[3] = @Slot0.DP_108; __SlotChannel[4] = @Slot0.DP_124; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_78; __SlotChannel[2] = @Slot0.DP_94; __SlotChannel[3] = @Slot0.DP_110; __SlotChannel[4] = @Slot0.DP_126; }
	}
	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_65; __SlotChannel[2] = @Slot0.DP_81; __SlotChannel[3] = @Slot0.DP_97; __SlotChannel[4] = @Slot0.DP_113; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_67; __SlotChannel[2] = @Slot0.DP_83; __SlotChannel[3] = @Slot0.DP_99; __SlotChannel[4] = @Slot0.DP_115; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_69; __SlotChannel[2] = @Slot0.DP_85; __SlotChannel[3] = @Slot0.DP_101; __SlotChannel[4] = @Slot0.DP_117; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_71; __SlotChannel[2] = @Slot0.DP_87; __SlotChannel[3] = @Slot0.DP_103; __SlotChannel[4] = @Slot0.DP_119; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_73; __SlotChannel[2] = @Slot0.DP_89; __SlotChannel[3] = @Slot0.DP_105; __SlotChannel[4] = @Slot0.DP_121; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_75; __SlotChannel[2] = @Slot0.DP_91; __SlotChannel[3] = @Slot0.DP_107; __SlotChannel[4] = @Slot0.DP_123; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_77; __SlotChannel[2] = @Slot0.DP_93; __SlotChannel[3] = @Slot0.DP_109; __SlotChannel[4] = @Slot0.DP_125; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_79; __SlotChannel[2] = @Slot0.DP_95; __SlotChannel[3] = @Slot0.DP_111; __SlotChannel[4] = @Slot0.DP_127; }
	}
	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_128; __SlotChannel[2] = @Slot0.DP_144; __SlotChannel[3] = @Slot0.DP_160; __SlotChannel[4] = @Slot0.DP_176; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_130; __SlotChannel[2] = @Slot0.DP_146; __SlotChannel[3] = @Slot0.DP_162; __SlotChannel[4] = @Slot0.DP_178; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_132; __SlotChannel[2] = @Slot0.DP_148; __SlotChannel[3] = @Slot0.DP_164; __SlotChannel[4] = @Slot0.DP_180; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_134; __SlotChannel[2] = @Slot0.DP_150; __SlotChannel[3] = @Slot0.DP_166; __SlotChannel[4] = @Slot0.DP_182; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_136; __SlotChannel[2] = @Slot0.DP_152; __SlotChannel[3] = @Slot0.DP_168; __SlotChannel[4] = @Slot0.DP_184; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_138; __SlotChannel[2] = @Slot0.DP_154; __SlotChannel[3] = @Slot0.DP_170; __SlotChannel[4] = @Slot0.DP_186; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_140; __SlotChannel[2] = @Slot0.DP_156; __SlotChannel[3] = @Slot0.DP_172; __SlotChannel[4] = @Slot0.DP_188; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_142; __SlotChannel[2] = @Slot0.DP_158; __SlotChannel[3] = @Slot0.DP_174; __SlotChannel[4] = @Slot0.DP_190; }
	}
	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_129; __SlotChannel[2] = @Slot0.DP_145; __SlotChannel[3] = @Slot0.DP_161; __SlotChannel[4] = @Slot0.DP_177; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_131; __SlotChannel[2] = @Slot0.DP_147; __SlotChannel[3] = @Slot0.DP_163; __SlotChannel[4] = @Slot0.DP_179; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_133; __SlotChannel[2] = @Slot0.DP_149; __SlotChannel[3] = @Slot0.DP_165; __SlotChannel[4] = @Slot0.DP_181; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_135; __SlotChannel[2] = @Slot0.DP_151; __SlotChannel[3] = @Slot0.DP_167; __SlotChannel[4] = @Slot0.DP_183; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_137; __SlotChannel[2] = @Slot0.DP_153; __SlotChannel[3] = @Slot0.DP_169; __SlotChannel[4] = @Slot0.DP_185; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_139; __SlotChannel[2] = @Slot0.DP_155; __SlotChannel[3] = @Slot0.DP_171; __SlotChannel[4] = @Slot0.DP_187; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_141; __SlotChannel[2] = @Slot0.DP_157; __SlotChannel[3] = @Slot0.DP_173; __SlotChannel[4] = @Slot0.DP_189; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_143; __SlotChannel[2] = @Slot0.DP_159; __SlotChannel[3] = @Slot0.DP_175; __SlotChannel[4] = @Slot0.DP_191; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}


__AdapterBoard D96GX_QuadSites_PerInstrument_Adapterboard {
	__Pin { __Name = D0_DA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_16; __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; }
	}
	__Pin { __Name = D0_DA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_18; __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; }
	}
	__Pin { __Name = D0_DA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; }
	}
	__Pin { __Name = D0_DA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_22; __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; }
	}
	__Pin { __Name = D0_DA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_24; __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; }
	}
	__Pin { __Name = D0_DA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; }
	}
	__Pin { __Name = D0_DA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; }
	}
	__Pin { __Name = D0_DA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; }
	}
	__Pin { __Name = D0_DB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_17; __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; }
	}
	__Pin { __Name = D0_DB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_19; __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; }
	}
	__Pin { __Name = D0_DB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_21; __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; }
	}
	__Pin { __Name = D0_DB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_23; __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; }
	}
	__Pin { __Name = D0_DB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_25; __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; }
	}
	__Pin { __Name = D0_DB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; }
	}
	__Pin { __Name = D0_DB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; }
	}
	__Pin { __Name = D0_DB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; }
	}
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_16; __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_18; __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_22; __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_24; __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; }
	}
	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_17; __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_19; __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_21; __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_23; __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_25; __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; }
	}
	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_64; __SlotChannel[2] = @Slot0.DP_80; __SlotChannel[3] = @Slot0.DP_96; __SlotChannel[4] = @Slot0.DP_112; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_66; __SlotChannel[2] = @Slot0.DP_82; __SlotChannel[3] = @Slot0.DP_98; __SlotChannel[4] = @Slot0.DP_114; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_68; __SlotChannel[2] = @Slot0.DP_84; __SlotChannel[3] = @Slot0.DP_100; __SlotChannel[4] = @Slot0.DP_116; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_70; __SlotChannel[2] = @Slot0.DP_86; __SlotChannel[3] = @Slot0.DP_102; __SlotChannel[4] = @Slot0.DP_118; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_72; __SlotChannel[2] = @Slot0.DP_88; __SlotChannel[3] = @Slot0.DP_104; __SlotChannel[4] = @Slot0.DP_120; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_74; __SlotChannel[2] = @Slot0.DP_90; __SlotChannel[3] = @Slot0.DP_106; __SlotChannel[4] = @Slot0.DP_122; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_76; __SlotChannel[2] = @Slot0.DP_92; __SlotChannel[3] = @Slot0.DP_108; __SlotChannel[4] = @Slot0.DP_124; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_78; __SlotChannel[2] = @Slot0.DP_94; __SlotChannel[3] = @Slot0.DP_110; __SlotChannel[4] = @Slot0.DP_126; }
	}
	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_65; __SlotChannel[2] = @Slot0.DP_81; __SlotChannel[3] = @Slot0.DP_97; __SlotChannel[4] = @Slot0.DP_113; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_67; __SlotChannel[2] = @Slot0.DP_83; __SlotChannel[3] = @Slot0.DP_99; __SlotChannel[4] = @Slot0.DP_115; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_69; __SlotChannel[2] = @Slot0.DP_85; __SlotChannel[3] = @Slot0.DP_101; __SlotChannel[4] = @Slot0.DP_117; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_71; __SlotChannel[2] = @Slot0.DP_87; __SlotChannel[3] = @Slot0.DP_103; __SlotChannel[4] = @Slot0.DP_119; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_73; __SlotChannel[2] = @Slot0.DP_89; __SlotChannel[3] = @Slot0.DP_105; __SlotChannel[4] = @Slot0.DP_121; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_75; __SlotChannel[2] = @Slot0.DP_91; __SlotChannel[3] = @Slot0.DP_107; __SlotChannel[4] = @Slot0.DP_123; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_77; __SlotChannel[2] = @Slot0.DP_93; __SlotChannel[3] = @Slot0.DP_109; __SlotChannel[4] = @Slot0.DP_125; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_79; __SlotChannel[2] = @Slot0.DP_95; __SlotChannel[3] = @Slot0.DP_111; __SlotChannel[4] = @Slot0.DP_127; }
	}
	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_128; __SlotChannel[2] = @Slot0.DP_144; __SlotChannel[3] = @Slot0.DP_160; __SlotChannel[4] = @Slot0.DP_176; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_130; __SlotChannel[2] = @Slot0.DP_146; __SlotChannel[3] = @Slot0.DP_162; __SlotChannel[4] = @Slot0.DP_178; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_132; __SlotChannel[2] = @Slot0.DP_148; __SlotChannel[3] = @Slot0.DP_164; __SlotChannel[4] = @Slot0.DP_180; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_134; __SlotChannel[2] = @Slot0.DP_150; __SlotChannel[3] = @Slot0.DP_166; __SlotChannel[4] = @Slot0.DP_182; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_136; __SlotChannel[2] = @Slot0.DP_152; __SlotChannel[3] = @Slot0.DP_168; __SlotChannel[4] = @Slot0.DP_184; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_138; __SlotChannel[2] = @Slot0.DP_154; __SlotChannel[3] = @Slot0.DP_170; __SlotChannel[4] = @Slot0.DP_186; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_140; __SlotChannel[2] = @Slot0.DP_156; __SlotChannel[3] = @Slot0.DP_172; __SlotChannel[4] = @Slot0.DP_188; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_142; __SlotChannel[2] = @Slot0.DP_158; __SlotChannel[3] = @Slot0.DP_174; __SlotChannel[4] = @Slot0.DP_190; }
	}
	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_129; __SlotChannel[2] = @Slot0.DP_145; __SlotChannel[3] = @Slot0.DP_161; __SlotChannel[4] = @Slot0.DP_177; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_131; __SlotChannel[2] = @Slot0.DP_147; __SlotChannel[3] = @Slot0.DP_163; __SlotChannel[4] = @Slot0.DP_179; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_133; __SlotChannel[2] = @Slot0.DP_149; __SlotChannel[3] = @Slot0.DP_165; __SlotChannel[4] = @Slot0.DP_181; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_135; __SlotChannel[2] = @Slot0.DP_151; __SlotChannel[3] = @Slot0.DP_167; __SlotChannel[4] = @Slot0.DP_183; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_137; __SlotChannel[2] = @Slot0.DP_153; __SlotChannel[3] = @Slot0.DP_169; __SlotChannel[4] = @Slot0.DP_185; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_139; __SlotChannel[2] = @Slot0.DP_155; __SlotChannel[3] = @Slot0.DP_171; __SlotChannel[4] = @Slot0.DP_187; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_141; __SlotChannel[2] = @Slot0.DP_157; __SlotChannel[3] = @Slot0.DP_173; __SlotChannel[4] = @Slot0.DP_189; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_143; __SlotChannel[2] = @Slot0.DP_159; __SlotChannel[3] = @Slot0.DP_175; __SlotChannel[4] = @Slot0.DP_191; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

//DPIN96 Time Domain 0 Pin Groups
__PinGroup D0_D96PinsA {
	__Group = __Expression { __String = "D0_DA00+D0_DA01+D0_DA02+D0_DA03+D0_DA04+D0_DA05+D0_DA06+D0_DA07"; }
}
__PinGroup D0_D96PinsB {
	__Group = __Expression { __String = "D0_DB00+D0_DB01+D0_DB02+D0_DB03+D0_DB04+D0_DB05+D0_DB06+D0_DB07"; }
}
__PinGroup D0_D96Pins {
	__Group = __Expression { __String = "D0_D96PinsA+D0_D96PinsB"; }
}

//GX1 Time Domain 0 Pin Groups
__PinGroup D0_GXPinsA {
	__Group = __Expression { __String = "D0_GA00+D0_GA01+D0_GA02+D0_GA03+D0_GA04+D0_GA05+D0_GA06+D0_GA07"; }
}
__PinGroup D0_GXPinsB {
	__Group = __Expression { __String = "D0_GB00+D0_GB01+D0_GB02+D0_GB03+D0_GB04+D0_GB05+D0_GB06+D0_GB07"; }
}
__PinGroup D0_GXPins {
	__Group = __Expression { __String = "D0_GXPinsA+D0_GXPinsB"; }
}

__PinGroup D0_PinsA {
	__Group = __Expression { __String = "D0_D96PinsA+D0_GXPinsA"; }
}
__PinGroup D0_PinsB {
	__Group = __Expression { __String = "D0_D96PinsB+D0_GXPinsB"; }
}

__PinGroup D0_PatternPins {
	__Group = __Expression { __String = "D0_D96Pins+D0_GXPins"; }
}

__PinGroup D0_AllPins {
	__Group = __Expression { __String = "D0_PatternPins"; }
}

//GX1 Time Domain 1 Pin Groups

__PinGroup D1_GXPinsA {
	__Group = __Expression { __String = "D1_GA00+D1_GA01+D1_GA02+D1_GA03+D1_GA04+D1_GA05+D1_GA06+D1_GA07"; }
}
__PinGroup D1_GXPinsB {
	__Group = __Expression { __String = "D1_GB00+D1_GB01+D1_GB02+D1_GB03+D1_GB04+D1_GB05+D1_GB06+D1_GB07"; }
}
__PinGroup D1_PatternPins {
	__Group = __Expression { __String = "D1_GXPinsA+D1_GXPinsB"; }
}
__PinGroup D1_AllPins {
	__Group = __Expression { __String = "D1_PatternPins"; }
}


//GX1 Time Domain 2 Pin Groups

__PinGroup D2_GXPinsA {
	__Group = __Expression { __String = "D2_GA00+D2_GA01+D2_GA02+D2_GA03+D2_GA04+D2_GA05+D2_GA06+D2_GA07"; }
}
__PinGroup D2_GXPinsB {
	__Group = __Expression { __String = "D2_GB00+D2_GB01+D2_GB02+D2_GB03+D2_GB04+D2_GB05+D2_GB06+D2_GB07"; }
}
__PinGroup D2_PatternPins {
	__Group = __Expression { __String = "D2_GXPinsA+D2_GXPinsB"; }
}
__PinGroup D2_AllPins {
	__Group = __Expression { __String = "D2_PatternPins"; }
}

// Ins and Outs
__PinGroup D96GX_Ins {
	__Group = __Expression { __String = "D0_D96PinsA+D0_GXPinsA+D1_GXPinsA+D2_GXPinsA"; }
}
__PinGroup D96GX_Outs {
	__Group = __Expression { __String = "D0_D96PinsB+D0_GXPinsB+D1_GXPinsB+D2_GXPinsB"; }
}

__PinGroup GX_Ins {
	__Group = __Expression { __String = "D0_GXPinsA+D1_GXPinsA+D2_GXPinsA"; }
}
__PinGroup GX_Outs {
	__Group = __Expression { __String = "D0_GXPinsB+D1_GXPinsB+D2_GXPinsB"; }
}
__PinGroup GX_AllPins {
	__Group = __Expression { __String = "GX_Ins+GX_Outs"; }
}

__PinGroup DP_AllPins {
	__Group = __Expression { __String = "D0_D96Pins"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "DP_AllPins+GX_AllPins"; }
}
