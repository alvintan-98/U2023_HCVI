Unison:SyntaxRevision7.000000;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}

__PinType PinTypeVI {
    __Type = VIPin;
}

__PinType PinTypeNull {
    __Type = NullPin;
}

// Quad site per instrument Adapterboard for odd-even DPIN96 and odd-even Stinger loadboards

__AdapterBoard PD_4Sites_Adapterboard {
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
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_17; __SlotChannel[3] = @Slot0.VI_33; __SlotChannel[4] = @Slot0.VI_49; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_19; __SlotChannel[3] = @Slot0.VI_35; __SlotChannel[4] = @Slot0.VI_51; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_21; __SlotChannel[3] = @Slot0.VI_37; __SlotChannel[4] = @Slot0.VI_53; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_23; __SlotChannel[3] = @Slot0.VI_39; __SlotChannel[4] = @Slot0.VI_55; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_25; __SlotChannel[3] = @Slot0.VI_41; __SlotChannel[4] = @Slot0.VI_57; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_27; __SlotChannel[3] = @Slot0.VI_43; __SlotChannel[4] = @Slot0.VI_59; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_29; __SlotChannel[3] = @Slot0.VI_45; __SlotChannel[4] = @Slot0.VI_61; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_15; __SlotChannel[2] = @Slot0.VI_31; __SlotChannel[3] = @Slot0.VI_47; __SlotChannel[4] = @Slot0.VI_63; }
	}

	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_18; __SlotChannel[3] = @Slot0.VI_34; __SlotChannel[4] = @Slot0.VI_50; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_20; __SlotChannel[3] = @Slot0.VI_36; __SlotChannel[4] = @Slot0.VI_52; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_22; __SlotChannel[3] = @Slot0.VI_38; __SlotChannel[4] = @Slot0.VI_54; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_24; __SlotChannel[3] = @Slot0.VI_40; __SlotChannel[4] = @Slot0.VI_56; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_10; __SlotChannel[2] = @Slot0.VI_26; __SlotChannel[3] = @Slot0.VI_42; __SlotChannel[4] = @Slot0.VI_58; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_28; __SlotChannel[3] = @Slot0.VI_44; __SlotChannel[4] = @Slot0.VI_60; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_14; __SlotChannel[2] = @Slot0.VI_30; __SlotChannel[3] = @Slot0.VI_46; __SlotChannel[4] = @Slot0.VI_62; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_32; __SlotChannel[3] = @Slot0.VI_48; __SlotChannel[4] = @Slot0.VI_64; }
	}

	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_81; __SlotChannel[2] = @Slot0.VI_97; __SlotChannel[3] = @Slot0.VI_113; __SlotChannel[4] = @Slot0.VI_129; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_99; __SlotChannel[3] = @Slot0.VI_115; __SlotChannel[4] = @Slot0.VI_131; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_101; __SlotChannel[3] = @Slot0.VI_117; __SlotChannel[4] = @Slot0.VI_133; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_87; __SlotChannel[2] = @Slot0.VI_103; __SlotChannel[3] = @Slot0.VI_119; __SlotChannel[4] = @Slot0.VI_135; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_89; __SlotChannel[2] = @Slot0.VI_105; __SlotChannel[3] = @Slot0.VI_121; __SlotChannel[4] = @Slot0.VI_137; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_91; __SlotChannel[2] = @Slot0.VI_107; __SlotChannel[3] = @Slot0.VI_123; __SlotChannel[4] = @Slot0.VI_139; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_93; __SlotChannel[2] = @Slot0.VI_109; __SlotChannel[3] = @Slot0.VI_125; __SlotChannel[4] = @Slot0.VI_141; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_95; __SlotChannel[2] = @Slot0.VI_111; __SlotChannel[3] = @Slot0.VI_127; __SlotChannel[4] = @Slot0.VI_143; }
	}


 	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_82; __SlotChannel[2] = @Slot0.VI_98; __SlotChannel[3] = @Slot0.VI_114; __SlotChannel[4] = @Slot0.VI_130; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_100; __SlotChannel[3] = @Slot0.VI_116; __SlotChannel[4] = @Slot0.VI_132; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_102; __SlotChannel[3] = @Slot0.VI_118; __SlotChannel[4] = @Slot0.VI_134; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_88; __SlotChannel[2] = @Slot0.VI_104; __SlotChannel[3] = @Slot0.VI_120; __SlotChannel[4] = @Slot0.VI_136; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_90; __SlotChannel[2] = @Slot0.VI_106; __SlotChannel[3] = @Slot0.VI_122; __SlotChannel[4] = @Slot0.VI_138; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_92; __SlotChannel[2] = @Slot0.VI_108; __SlotChannel[3] = @Slot0.VI_124; __SlotChannel[4] = @Slot0.VI_140; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_94; __SlotChannel[2] = @Slot0.VI_110; __SlotChannel[3] = @Slot0.VI_126; __SlotChannel[4] = @Slot0.VI_142; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_96; __SlotChannel[2] = @Slot0.VI_112; __SlotChannel[3] = @Slot0.VI_128; __SlotChannel[4] = @Slot0.VI_144; }
	}


	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_161; __SlotChannel[2] = @Slot0.VI_177; __SlotChannel[3] = @Slot0.VI_193; __SlotChannel[4] = @Slot0.VI_209; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_179; __SlotChannel[3] = @Slot0.VI_195; __SlotChannel[4] = @Slot0.VI_211; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_181; __SlotChannel[3] = @Slot0.VI_197; __SlotChannel[4] = @Slot0.VI_213; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_167; __SlotChannel[2] = @Slot0.VI_183; __SlotChannel[3] = @Slot0.VI_199; __SlotChannel[4] = @Slot0.VI_215; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_169; __SlotChannel[2] = @Slot0.VI_185; __SlotChannel[3] = @Slot0.VI_201; __SlotChannel[4] = @Slot0.VI_217; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_171; __SlotChannel[2] = @Slot0.VI_187; __SlotChannel[3] = @Slot0.VI_203; __SlotChannel[4] = @Slot0.VI_219; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_173; __SlotChannel[2] = @Slot0.VI_189; __SlotChannel[3] = @Slot0.VI_205; __SlotChannel[4] = @Slot0.VI_221; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_175; __SlotChannel[2] = @Slot0.VI_191; __SlotChannel[3] = @Slot0.VI_207; __SlotChannel[4] = @Slot0.VI_231; }
	}


	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_162; __SlotChannel[2] = @Slot0.VI_178; __SlotChannel[3] = @Slot0.VI_194; __SlotChannel[4] = @Slot0.VI_210; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_180; __SlotChannel[3] = @Slot0.VI_196; __SlotChannel[4] = @Slot0.VI_212; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_182; __SlotChannel[3] = @Slot0.VI_198; __SlotChannel[4] = @Slot0.VI_214; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_168; __SlotChannel[2] = @Slot0.VI_184; __SlotChannel[3] = @Slot0.VI_200; __SlotChannel[4] = @Slot0.VI_216; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_170; __SlotChannel[2] = @Slot0.VI_186; __SlotChannel[3] = @Slot0.VI_202; __SlotChannel[4] = @Slot0.VI_218; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_172; __SlotChannel[2] = @Slot0.VI_188; __SlotChannel[3] = @Slot0.VI_204; __SlotChannel[4] = @Slot0.VI_220; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_174; __SlotChannel[2] = @Slot0.VI_190; __SlotChannel[3] = @Slot0.VI_206; __SlotChannel[4] = @Slot0.VI_222; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_176; __SlotChannel[2] = @Slot0.VI_192; __SlotChannel[3] = @Slot0.VI_208; __SlotChannel[4] = @Slot0.VI_224; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

__AdapterBoard PD_8Sites_Adapterboard {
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
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_17; __SlotChannel[3] = @Slot0.VI_33; __SlotChannel[4] = @Slot0.VI_49; __SlotChannel[5] = @Slot1.VI_1; __SlotChannel[6] = @Slot1.VI_17; __SlotChannel[7] = @Slot1.VI_33; __SlotChannel[8] = @Slot1.VI_49; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_19; __SlotChannel[3] = @Slot0.VI_35; __SlotChannel[4] = @Slot0.VI_51; __SlotChannel[5] = @Slot1.VI_3; __SlotChannel[6] = @Slot1.VI_19; __SlotChannel[7] = @Slot1.VI_35; __SlotChannel[8] = @Slot1.VI_51; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_21; __SlotChannel[3] = @Slot0.VI_37; __SlotChannel[4] = @Slot0.VI_53; __SlotChannel[5] = @Slot1.VI_5; __SlotChannel[6] = @Slot1.VI_21; __SlotChannel[7] = @Slot1.VI_37; __SlotChannel[8] = @Slot1.VI_53; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_23; __SlotChannel[3] = @Slot0.VI_39; __SlotChannel[4] = @Slot0.VI_55; __SlotChannel[5] = @Slot1.VI_7; __SlotChannel[6] = @Slot1.VI_23; __SlotChannel[7] = @Slot1.VI_39; __SlotChannel[8] = @Slot1.VI_55; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_25; __SlotChannel[3] = @Slot0.VI_41; __SlotChannel[4] = @Slot0.VI_57; __SlotChannel[5] = @Slot1.VI_9; __SlotChannel[6] = @Slot1.VI_25; __SlotChannel[7] = @Slot1.VI_41; __SlotChannel[8] = @Slot1.VI_57; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_27; __SlotChannel[3] = @Slot0.VI_43; __SlotChannel[4] = @Slot0.VI_59; __SlotChannel[5] = @Slot1.VI_11; __SlotChannel[6] = @Slot1.VI_27; __SlotChannel[7] = @Slot1.VI_43; __SlotChannel[8] = @Slot1.VI_59; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_29; __SlotChannel[3] = @Slot0.VI_45; __SlotChannel[4] = @Slot0.VI_61; __SlotChannel[5] = @Slot1.VI_13; __SlotChannel[6] = @Slot1.VI_29; __SlotChannel[7] = @Slot1.VI_45; __SlotChannel[8] = @Slot1.VI_61; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_15; __SlotChannel[2] = @Slot0.VI_31; __SlotChannel[3] = @Slot0.VI_47; __SlotChannel[4] = @Slot0.VI_63; __SlotChannel[5] = @Slot1.VI_15; __SlotChannel[6] = @Slot1.VI_31; __SlotChannel[7] = @Slot1.VI_47; __SlotChannel[8] = @Slot1.VI_63; }
	}

	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_18; __SlotChannel[3] = @Slot0.VI_34; __SlotChannel[4] = @Slot0.VI_50; __SlotChannel[5] = @Slot1.VI_2; __SlotChannel[6] = @Slot1.VI_18; __SlotChannel[7] = @Slot1.VI_34; __SlotChannel[8] = @Slot1.VI_50; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_20; __SlotChannel[3] = @Slot0.VI_36; __SlotChannel[4] = @Slot0.VI_52; __SlotChannel[5] = @Slot1.VI_4; __SlotChannel[6] = @Slot1.VI_20; __SlotChannel[7] = @Slot1.VI_36; __SlotChannel[8] = @Slot1.VI_52; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_22; __SlotChannel[3] = @Slot0.VI_38; __SlotChannel[4] = @Slot0.VI_54; __SlotChannel[5] = @Slot1.VI_6; __SlotChannel[6] = @Slot1.VI_22; __SlotChannel[7] = @Slot1.VI_38; __SlotChannel[8] = @Slot1.VI_54; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_24; __SlotChannel[3] = @Slot0.VI_40; __SlotChannel[4] = @Slot0.VI_56; __SlotChannel[5] = @Slot1.VI_8; __SlotChannel[6] = @Slot1.VI_24; __SlotChannel[7] = @Slot1.VI_40; __SlotChannel[8] = @Slot1.VI_56; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_10; __SlotChannel[2] = @Slot0.VI_26; __SlotChannel[3] = @Slot0.VI_42; __SlotChannel[4] = @Slot0.VI_58; __SlotChannel[5] = @Slot1.VI_10; __SlotChannel[6] = @Slot1.VI_26; __SlotChannel[7] = @Slot1.VI_42; __SlotChannel[8] = @Slot1.VI_58; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_28; __SlotChannel[3] = @Slot0.VI_44; __SlotChannel[4] = @Slot0.VI_60; __SlotChannel[5] = @Slot1.VI_12; __SlotChannel[6] = @Slot1.VI_28; __SlotChannel[7] = @Slot1.VI_44; __SlotChannel[8] = @Slot1.VI_60; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_14; __SlotChannel[2] = @Slot0.VI_30; __SlotChannel[3] = @Slot0.VI_46; __SlotChannel[4] = @Slot0.VI_62; __SlotChannel[5] = @Slot1.VI_14; __SlotChannel[6] = @Slot1.VI_30; __SlotChannel[7] = @Slot1.VI_46; __SlotChannel[8] = @Slot1.VI_62; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_32; __SlotChannel[3] = @Slot0.VI_48; __SlotChannel[4] = @Slot0.VI_64; __SlotChannel[5] = @Slot1.VI_16; __SlotChannel[6] = @Slot1.VI_32; __SlotChannel[7] = @Slot1.VI_48; __SlotChannel[8] = @Slot1.VI_64; }
	}

	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_81; __SlotChannel[2] = @Slot0.VI_97; __SlotChannel[3] = @Slot0.VI_113; __SlotChannel[4] = @Slot0.VI_129; __SlotChannel[5] = @Slot1.VI_81; __SlotChannel[6] = @Slot1.VI_97; __SlotChannel[7] = @Slot1.VI_113; __SlotChannel[8] = @Slot1.VI_129; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_99; __SlotChannel[3] = @Slot0.VI_115; __SlotChannel[4] = @Slot0.VI_131; __SlotChannel[5] = @Slot1.VI_83; __SlotChannel[6] = @Slot1.VI_99; __SlotChannel[7] = @Slot1.VI_115; __SlotChannel[8] = @Slot1.VI_131; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_101; __SlotChannel[3] = @Slot0.VI_117; __SlotChannel[4] = @Slot0.VI_133; __SlotChannel[5] = @Slot1.VI_85; __SlotChannel[6] = @Slot1.VI_101; __SlotChannel[7] = @Slot1.VI_117; __SlotChannel[8] = @Slot1.VI_133; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_87; __SlotChannel[2] = @Slot0.VI_103; __SlotChannel[3] = @Slot0.VI_119; __SlotChannel[4] = @Slot0.VI_135; __SlotChannel[5] = @Slot1.VI_87; __SlotChannel[6] = @Slot1.VI_103; __SlotChannel[7] = @Slot1.VI_119; __SlotChannel[8] = @Slot1.VI_135; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_89; __SlotChannel[2] = @Slot0.VI_105; __SlotChannel[3] = @Slot0.VI_121; __SlotChannel[4] = @Slot0.VI_137; __SlotChannel[5] = @Slot1.VI_89; __SlotChannel[6] = @Slot1.VI_105; __SlotChannel[7] = @Slot1.VI_121; __SlotChannel[8] = @Slot1.VI_137; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_91; __SlotChannel[2] = @Slot0.VI_107; __SlotChannel[3] = @Slot0.VI_123; __SlotChannel[4] = @Slot0.VI_139; __SlotChannel[5] = @Slot1.VI_91; __SlotChannel[6] = @Slot1.VI_107; __SlotChannel[7] = @Slot1.VI_123; __SlotChannel[8] = @Slot1.VI_139; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_93; __SlotChannel[2] = @Slot0.VI_109; __SlotChannel[3] = @Slot0.VI_125; __SlotChannel[4] = @Slot0.VI_141; __SlotChannel[5] = @Slot1.VI_93; __SlotChannel[6] = @Slot1.VI_109; __SlotChannel[7] = @Slot1.VI_125; __SlotChannel[8] = @Slot1.VI_141; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_95; __SlotChannel[2] = @Slot0.VI_111; __SlotChannel[3] = @Slot0.VI_127; __SlotChannel[4] = @Slot0.VI_143; __SlotChannel[5] = @Slot1.VI_95; __SlotChannel[6] = @Slot1.VI_111; __SlotChannel[7] = @Slot1.VI_127; __SlotChannel[8] = @Slot1.VI_143; }
	}


 	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_82; __SlotChannel[2] = @Slot0.VI_98; __SlotChannel[3] = @Slot0.VI_114; __SlotChannel[4] = @Slot0.VI_130; __SlotChannel[5] = @Slot1.VI_82; __SlotChannel[6] = @Slot1.VI_98; __SlotChannel[7] = @Slot1.VI_114; __SlotChannel[8] = @Slot1.VI_130; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_100; __SlotChannel[3] = @Slot0.VI_116; __SlotChannel[4] = @Slot0.VI_132; __SlotChannel[5] = @Slot1.VI_84; __SlotChannel[6] = @Slot1.VI_100; __SlotChannel[7] = @Slot1.VI_116; __SlotChannel[8] = @Slot1.VI_132; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_102; __SlotChannel[3] = @Slot0.VI_118; __SlotChannel[4] = @Slot0.VI_134; __SlotChannel[5] = @Slot1.VI_86; __SlotChannel[6] = @Slot1.VI_102; __SlotChannel[7] = @Slot1.VI_118; __SlotChannel[8] = @Slot1.VI_134; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_88; __SlotChannel[2] = @Slot0.VI_104; __SlotChannel[3] = @Slot0.VI_120; __SlotChannel[4] = @Slot0.VI_136; __SlotChannel[5] = @Slot1.VI_88; __SlotChannel[6] = @Slot1.VI_104; __SlotChannel[7] = @Slot1.VI_120; __SlotChannel[8] = @Slot1.VI_136; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_90; __SlotChannel[2] = @Slot0.VI_106; __SlotChannel[3] = @Slot0.VI_122; __SlotChannel[4] = @Slot0.VI_138; __SlotChannel[5] = @Slot1.VI_90; __SlotChannel[6] = @Slot1.VI_106; __SlotChannel[7] = @Slot1.VI_122; __SlotChannel[8] = @Slot1.VI_138; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_92; __SlotChannel[2] = @Slot0.VI_108; __SlotChannel[3] = @Slot0.VI_124; __SlotChannel[4] = @Slot0.VI_140; __SlotChannel[5] = @Slot1.VI_92; __SlotChannel[6] = @Slot1.VI_108; __SlotChannel[7] = @Slot1.VI_124; __SlotChannel[8] = @Slot1.VI_140; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_94; __SlotChannel[2] = @Slot0.VI_110; __SlotChannel[3] = @Slot0.VI_126; __SlotChannel[4] = @Slot0.VI_142; __SlotChannel[5] = @Slot1.VI_94; __SlotChannel[6] = @Slot1.VI_110; __SlotChannel[7] = @Slot1.VI_126; __SlotChannel[8] = @Slot1.VI_142; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_96; __SlotChannel[2] = @Slot0.VI_112; __SlotChannel[3] = @Slot0.VI_128; __SlotChannel[4] = @Slot0.VI_144; __SlotChannel[5] = @Slot1.VI_96; __SlotChannel[6] = @Slot1.VI_112; __SlotChannel[7] = @Slot1.VI_128; __SlotChannel[8] = @Slot1.VI_144; }
	}


	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_161; __SlotChannel[2] = @Slot0.VI_177; __SlotChannel[3] = @Slot0.VI_193; __SlotChannel[4] = @Slot0.VI_209; __SlotChannel[5] = @Slot1.VI_161; __SlotChannel[6] = @Slot1.VI_177; __SlotChannel[7] = @Slot1.VI_193; __SlotChannel[8] = @Slot1.VI_209; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_179; __SlotChannel[3] = @Slot0.VI_195; __SlotChannel[4] = @Slot0.VI_211; __SlotChannel[5] = @Slot1.VI_163; __SlotChannel[6] = @Slot1.VI_179; __SlotChannel[7] = @Slot1.VI_195; __SlotChannel[8] = @Slot1.VI_211; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_181; __SlotChannel[3] = @Slot0.VI_197; __SlotChannel[4] = @Slot0.VI_213; __SlotChannel[5] = @Slot1.VI_165; __SlotChannel[6] = @Slot1.VI_181; __SlotChannel[7] = @Slot1.VI_197; __SlotChannel[8] = @Slot1.VI_213; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_167; __SlotChannel[2] = @Slot0.VI_183; __SlotChannel[3] = @Slot0.VI_199; __SlotChannel[4] = @Slot0.VI_215; __SlotChannel[5] = @Slot1.VI_167; __SlotChannel[6] = @Slot1.VI_183; __SlotChannel[7] = @Slot1.VI_199; __SlotChannel[8] = @Slot1.VI_215; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_169; __SlotChannel[2] = @Slot0.VI_185; __SlotChannel[3] = @Slot0.VI_201; __SlotChannel[4] = @Slot0.VI_217; __SlotChannel[5] = @Slot1.VI_169; __SlotChannel[6] = @Slot1.VI_185; __SlotChannel[7] = @Slot1.VI_201; __SlotChannel[8] = @Slot1.VI_217; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_171; __SlotChannel[2] = @Slot0.VI_187; __SlotChannel[3] = @Slot0.VI_203; __SlotChannel[4] = @Slot0.VI_219; __SlotChannel[5] = @Slot1.VI_171; __SlotChannel[6] = @Slot1.VI_187; __SlotChannel[7] = @Slot1.VI_203; __SlotChannel[8] = @Slot1.VI_219; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_173; __SlotChannel[2] = @Slot0.VI_189; __SlotChannel[3] = @Slot0.VI_205; __SlotChannel[4] = @Slot0.VI_221; __SlotChannel[5] = @Slot1.VI_173; __SlotChannel[6] = @Slot1.VI_189; __SlotChannel[7] = @Slot1.VI_205; __SlotChannel[8] = @Slot1.VI_221; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_175; __SlotChannel[2] = @Slot0.VI_191; __SlotChannel[3] = @Slot0.VI_207; __SlotChannel[4] = @Slot0.VI_231; __SlotChannel[5] = @Slot1.VI_175; __SlotChannel[6] = @Slot1.VI_191; __SlotChannel[7] = @Slot1.VI_207; __SlotChannel[8] = @Slot1.VI_231; }
	}


	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_162; __SlotChannel[2] = @Slot0.VI_178; __SlotChannel[3] = @Slot0.VI_194; __SlotChannel[4] = @Slot0.VI_210; __SlotChannel[5] = @Slot1.VI_162; __SlotChannel[6] = @Slot1.VI_178; __SlotChannel[7] = @Slot1.VI_194; __SlotChannel[8] = @Slot1.VI_210; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_180; __SlotChannel[3] = @Slot0.VI_196; __SlotChannel[4] = @Slot0.VI_212; __SlotChannel[5] = @Slot1.VI_164; __SlotChannel[6] = @Slot1.VI_180; __SlotChannel[7] = @Slot1.VI_196; __SlotChannel[8] = @Slot1.VI_212; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_182; __SlotChannel[3] = @Slot0.VI_198; __SlotChannel[4] = @Slot0.VI_214; __SlotChannel[5] = @Slot1.VI_166; __SlotChannel[6] = @Slot1.VI_182; __SlotChannel[7] = @Slot1.VI_198; __SlotChannel[8] = @Slot1.VI_214; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_168; __SlotChannel[2] = @Slot0.VI_184; __SlotChannel[3] = @Slot0.VI_200; __SlotChannel[4] = @Slot0.VI_216; __SlotChannel[5] = @Slot1.VI_168; __SlotChannel[6] = @Slot1.VI_184; __SlotChannel[7] = @Slot1.VI_200; __SlotChannel[8] = @Slot1.VI_216; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_170; __SlotChannel[2] = @Slot0.VI_186; __SlotChannel[3] = @Slot0.VI_202; __SlotChannel[4] = @Slot0.VI_218; __SlotChannel[5] = @Slot1.VI_170; __SlotChannel[6] = @Slot1.VI_186; __SlotChannel[7] = @Slot1.VI_202; __SlotChannel[8] = @Slot1.VI_218; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_172; __SlotChannel[2] = @Slot0.VI_188; __SlotChannel[3] = @Slot0.VI_204; __SlotChannel[4] = @Slot0.VI_220; __SlotChannel[5] = @Slot1.VI_172; __SlotChannel[6] = @Slot1.VI_188; __SlotChannel[7] = @Slot1.VI_204; __SlotChannel[8] = @Slot1.VI_220; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_174; __SlotChannel[2] = @Slot0.VI_190; __SlotChannel[3] = @Slot0.VI_206; __SlotChannel[4] = @Slot0.VI_222; __SlotChannel[5] = @Slot1.VI_174; __SlotChannel[6] = @Slot1.VI_190; __SlotChannel[7] = @Slot1.VI_206; __SlotChannel[8] = @Slot1.VI_222; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_176; __SlotChannel[2] = @Slot0.VI_192; __SlotChannel[3] = @Slot0.VI_208; __SlotChannel[4] = @Slot0.VI_224; __SlotChannel[5] = @Slot1.VI_176; __SlotChannel[6] = @Slot1.VI_192; __SlotChannel[7] = @Slot1.VI_208; __SlotChannel[8] = @Slot1.VI_224; }
	}
	__MaxSite = 8;
	__SyncToConfig = __True;
}

__AdapterBoard PD_12Sites_Adapterboard {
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
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_17; __SlotChannel[3] = @Slot0.VI_33; __SlotChannel[4] = @Slot0.VI_49; __SlotChannel[5] = @Slot1.VI_1; __SlotChannel[6] = @Slot1.VI_17; __SlotChannel[7] = @Slot1.VI_33; __SlotChannel[8] = @Slot1.VI_49; __SlotChannel[9] = @Slot2.VI_1; __SlotChannel[10] = @Slot2.VI_17; __SlotChannel[11] = @Slot2.VI_33; __SlotChannel[12] = @Slot2.VI_49; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_19; __SlotChannel[3] = @Slot0.VI_35; __SlotChannel[4] = @Slot0.VI_51; __SlotChannel[5] = @Slot1.VI_3; __SlotChannel[6] = @Slot1.VI_19; __SlotChannel[7] = @Slot1.VI_35; __SlotChannel[8] = @Slot1.VI_51; __SlotChannel[9] = @Slot2.VI_3; __SlotChannel[10] = @Slot2.VI_19; __SlotChannel[11] = @Slot2.VI_35; __SlotChannel[12] = @Slot2.VI_51; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_21; __SlotChannel[3] = @Slot0.VI_37; __SlotChannel[4] = @Slot0.VI_53; __SlotChannel[5] = @Slot1.VI_5; __SlotChannel[6] = @Slot1.VI_21; __SlotChannel[7] = @Slot1.VI_37; __SlotChannel[8] = @Slot1.VI_53; __SlotChannel[9] = @Slot2.VI_5; __SlotChannel[10] = @Slot2.VI_21; __SlotChannel[11] = @Slot2.VI_37; __SlotChannel[12] = @Slot2.VI_53; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_23; __SlotChannel[3] = @Slot0.VI_39; __SlotChannel[4] = @Slot0.VI_55; __SlotChannel[5] = @Slot1.VI_7; __SlotChannel[6] = @Slot1.VI_23; __SlotChannel[7] = @Slot1.VI_39; __SlotChannel[8] = @Slot1.VI_55; __SlotChannel[9] = @Slot2.VI_7; __SlotChannel[10] = @Slot2.VI_23; __SlotChannel[11] = @Slot2.VI_39; __SlotChannel[12] = @Slot2.VI_55; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_25; __SlotChannel[3] = @Slot0.VI_41; __SlotChannel[4] = @Slot0.VI_57; __SlotChannel[5] = @Slot1.VI_9; __SlotChannel[6] = @Slot1.VI_25; __SlotChannel[7] = @Slot1.VI_41; __SlotChannel[8] = @Slot1.VI_57; __SlotChannel[9] = @Slot2.VI_9; __SlotChannel[10] = @Slot2.VI_25; __SlotChannel[11] = @Slot2.VI_41; __SlotChannel[12] = @Slot2.VI_57; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_27; __SlotChannel[3] = @Slot0.VI_43; __SlotChannel[4] = @Slot0.VI_59; __SlotChannel[5] = @Slot1.VI_11; __SlotChannel[6] = @Slot1.VI_27; __SlotChannel[7] = @Slot1.VI_43; __SlotChannel[8] = @Slot1.VI_59; __SlotChannel[9] = @Slot2.VI_11; __SlotChannel[10] = @Slot2.VI_27; __SlotChannel[11] = @Slot2.VI_43; __SlotChannel[12] = @Slot2.VI_59; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_29; __SlotChannel[3] = @Slot0.VI_45; __SlotChannel[4] = @Slot0.VI_61; __SlotChannel[5] = @Slot1.VI_13; __SlotChannel[6] = @Slot1.VI_29; __SlotChannel[7] = @Slot1.VI_45; __SlotChannel[8] = @Slot1.VI_61; __SlotChannel[9] = @Slot2.VI_13; __SlotChannel[10] = @Slot2.VI_29; __SlotChannel[11] = @Slot2.VI_45; __SlotChannel[12] = @Slot2.VI_61; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_15; __SlotChannel[2] = @Slot0.VI_31; __SlotChannel[3] = @Slot0.VI_47; __SlotChannel[4] = @Slot0.VI_63; __SlotChannel[5] = @Slot1.VI_15; __SlotChannel[6] = @Slot1.VI_31; __SlotChannel[7] = @Slot1.VI_47; __SlotChannel[8] = @Slot1.VI_63; __SlotChannel[9] = @Slot2.VI_15; __SlotChannel[10] = @Slot2.VI_31; __SlotChannel[11] = @Slot2.VI_47; __SlotChannel[12] = @Slot2.VI_63; }
	}

	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_18; __SlotChannel[3] = @Slot0.VI_34; __SlotChannel[4] = @Slot0.VI_50; __SlotChannel[5] = @Slot1.VI_2; __SlotChannel[6] = @Slot1.VI_18; __SlotChannel[7] = @Slot1.VI_34; __SlotChannel[8] = @Slot1.VI_50; __SlotChannel[9] = @Slot2.VI_2; __SlotChannel[10] = @Slot2.VI_18; __SlotChannel[11] = @Slot2.VI_34; __SlotChannel[12] = @Slot2.VI_50; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_20; __SlotChannel[3] = @Slot0.VI_36; __SlotChannel[4] = @Slot0.VI_52; __SlotChannel[5] = @Slot1.VI_4; __SlotChannel[6] = @Slot1.VI_20; __SlotChannel[7] = @Slot1.VI_36; __SlotChannel[8] = @Slot1.VI_52; __SlotChannel[9] = @Slot2.VI_4; __SlotChannel[10] = @Slot2.VI_20; __SlotChannel[11] = @Slot2.VI_36; __SlotChannel[12] = @Slot2.VI_52; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_22; __SlotChannel[3] = @Slot0.VI_38; __SlotChannel[4] = @Slot0.VI_54; __SlotChannel[5] = @Slot1.VI_6; __SlotChannel[6] = @Slot1.VI_22; __SlotChannel[7] = @Slot1.VI_38; __SlotChannel[8] = @Slot1.VI_54; __SlotChannel[9] = @Slot2.VI_6; __SlotChannel[10] = @Slot2.VI_22; __SlotChannel[11] = @Slot2.VI_38; __SlotChannel[12] = @Slot2.VI_54; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_24; __SlotChannel[3] = @Slot0.VI_40; __SlotChannel[4] = @Slot0.VI_56; __SlotChannel[5] = @Slot1.VI_8; __SlotChannel[6] = @Slot1.VI_24; __SlotChannel[7] = @Slot1.VI_40; __SlotChannel[8] = @Slot1.VI_56; __SlotChannel[9] = @Slot2.VI_8; __SlotChannel[10] = @Slot2.VI_24; __SlotChannel[11] = @Slot2.VI_40; __SlotChannel[12] = @Slot2.VI_56; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_10; __SlotChannel[2] = @Slot0.VI_26; __SlotChannel[3] = @Slot0.VI_42; __SlotChannel[4] = @Slot0.VI_58; __SlotChannel[5] = @Slot1.VI_10; __SlotChannel[6] = @Slot1.VI_26; __SlotChannel[7] = @Slot1.VI_42; __SlotChannel[8] = @Slot1.VI_58; __SlotChannel[9] = @Slot2.VI_10; __SlotChannel[10] = @Slot2.VI_26; __SlotChannel[11] = @Slot2.VI_42; __SlotChannel[12] = @Slot2.VI_58; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_28; __SlotChannel[3] = @Slot0.VI_44; __SlotChannel[4] = @Slot0.VI_60; __SlotChannel[5] = @Slot1.VI_12; __SlotChannel[6] = @Slot1.VI_28; __SlotChannel[7] = @Slot1.VI_44; __SlotChannel[8] = @Slot1.VI_60; __SlotChannel[9] = @Slot2.VI_12; __SlotChannel[10] = @Slot2.VI_28; __SlotChannel[11] = @Slot2.VI_44; __SlotChannel[12] = @Slot2.VI_60; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_14; __SlotChannel[2] = @Slot0.VI_30; __SlotChannel[3] = @Slot0.VI_46; __SlotChannel[4] = @Slot0.VI_62; __SlotChannel[5] = @Slot1.VI_14; __SlotChannel[6] = @Slot1.VI_30; __SlotChannel[7] = @Slot1.VI_46; __SlotChannel[8] = @Slot1.VI_62; __SlotChannel[9] = @Slot2.VI_14; __SlotChannel[10] = @Slot2.VI_30; __SlotChannel[11] = @Slot2.VI_46; __SlotChannel[12] = @Slot2.VI_62; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_32; __SlotChannel[3] = @Slot0.VI_48; __SlotChannel[4] = @Slot0.VI_64; __SlotChannel[5] = @Slot1.VI_16; __SlotChannel[6] = @Slot1.VI_32; __SlotChannel[7] = @Slot1.VI_48; __SlotChannel[8] = @Slot1.VI_64; __SlotChannel[9] = @Slot2.VI_16; __SlotChannel[10] = @Slot2.VI_32; __SlotChannel[11] = @Slot2.VI_48; __SlotChannel[12] = @Slot2.VI_64; }
	}

	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_81; __SlotChannel[2] = @Slot0.VI_97; __SlotChannel[3] = @Slot0.VI_113; __SlotChannel[4] = @Slot0.VI_129; __SlotChannel[5] = @Slot1.VI_81; __SlotChannel[6] = @Slot1.VI_97; __SlotChannel[7] = @Slot1.VI_113; __SlotChannel[8] = @Slot1.VI_129; __SlotChannel[9] = @Slot2.VI_81; __SlotChannel[10] = @Slot2.VI_97; __SlotChannel[11] = @Slot2.VI_113; __SlotChannel[12] = @Slot2.VI_129; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_99; __SlotChannel[3] = @Slot0.VI_115; __SlotChannel[4] = @Slot0.VI_131; __SlotChannel[5] = @Slot1.VI_83; __SlotChannel[6] = @Slot1.VI_99; __SlotChannel[7] = @Slot1.VI_115; __SlotChannel[8] = @Slot1.VI_131; __SlotChannel[9] = @Slot2.VI_83; __SlotChannel[10] = @Slot2.VI_99; __SlotChannel[11] = @Slot2.VI_115; __SlotChannel[12] = @Slot2.VI_131; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_101; __SlotChannel[3] = @Slot0.VI_117; __SlotChannel[4] = @Slot0.VI_133; __SlotChannel[5] = @Slot1.VI_85; __SlotChannel[6] = @Slot1.VI_101; __SlotChannel[7] = @Slot1.VI_117; __SlotChannel[8] = @Slot1.VI_133; __SlotChannel[9] = @Slot2.VI_85; __SlotChannel[10] = @Slot2.VI_101; __SlotChannel[11] = @Slot2.VI_117; __SlotChannel[12] = @Slot2.VI_133; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_87; __SlotChannel[2] = @Slot0.VI_103; __SlotChannel[3] = @Slot0.VI_119; __SlotChannel[4] = @Slot0.VI_135; __SlotChannel[5] = @Slot1.VI_87; __SlotChannel[6] = @Slot1.VI_103; __SlotChannel[7] = @Slot1.VI_119; __SlotChannel[8] = @Slot1.VI_135; __SlotChannel[9] = @Slot2.VI_87; __SlotChannel[10] = @Slot2.VI_103; __SlotChannel[11] = @Slot2.VI_119; __SlotChannel[12] = @Slot2.VI_135; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_89; __SlotChannel[2] = @Slot0.VI_105; __SlotChannel[3] = @Slot0.VI_121; __SlotChannel[4] = @Slot0.VI_137; __SlotChannel[5] = @Slot1.VI_89; __SlotChannel[6] = @Slot1.VI_105; __SlotChannel[7] = @Slot1.VI_121; __SlotChannel[8] = @Slot1.VI_137; __SlotChannel[9] = @Slot2.VI_89; __SlotChannel[10] = @Slot2.VI_105; __SlotChannel[11] = @Slot2.VI_121; __SlotChannel[12] = @Slot2.VI_137; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_91; __SlotChannel[2] = @Slot0.VI_107; __SlotChannel[3] = @Slot0.VI_123; __SlotChannel[4] = @Slot0.VI_139; __SlotChannel[5] = @Slot1.VI_91; __SlotChannel[6] = @Slot1.VI_107; __SlotChannel[7] = @Slot1.VI_123; __SlotChannel[8] = @Slot1.VI_139; __SlotChannel[9] = @Slot2.VI_91; __SlotChannel[10] = @Slot2.VI_107; __SlotChannel[11] = @Slot2.VI_123; __SlotChannel[12] = @Slot2.VI_139; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_93; __SlotChannel[2] = @Slot0.VI_109; __SlotChannel[3] = @Slot0.VI_125; __SlotChannel[4] = @Slot0.VI_141; __SlotChannel[5] = @Slot1.VI_93; __SlotChannel[6] = @Slot1.VI_109; __SlotChannel[7] = @Slot1.VI_125; __SlotChannel[8] = @Slot1.VI_141; __SlotChannel[9] = @Slot2.VI_93; __SlotChannel[10] = @Slot2.VI_109; __SlotChannel[11] = @Slot2.VI_125; __SlotChannel[12] = @Slot2.VI_141; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_95; __SlotChannel[2] = @Slot0.VI_111; __SlotChannel[3] = @Slot0.VI_127; __SlotChannel[4] = @Slot0.VI_143; __SlotChannel[5] = @Slot1.VI_95; __SlotChannel[6] = @Slot1.VI_111; __SlotChannel[7] = @Slot1.VI_127; __SlotChannel[8] = @Slot1.VI_143; __SlotChannel[9] = @Slot2.VI_95; __SlotChannel[10] = @Slot2.VI_111; __SlotChannel[11] = @Slot2.VI_127; __SlotChannel[12] = @Slot2.VI_143; }
	}


 	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_82; __SlotChannel[2] = @Slot0.VI_98; __SlotChannel[3] = @Slot0.VI_114; __SlotChannel[4] = @Slot0.VI_130; __SlotChannel[5] = @Slot1.VI_82; __SlotChannel[6] = @Slot1.VI_98; __SlotChannel[7] = @Slot1.VI_114; __SlotChannel[8] = @Slot1.VI_130; __SlotChannel[9] = @Slot2.VI_82; __SlotChannel[10] = @Slot2.VI_98; __SlotChannel[11] = @Slot2.VI_114; __SlotChannel[12] = @Slot2.VI_130; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_100; __SlotChannel[3] = @Slot0.VI_116; __SlotChannel[4] = @Slot0.VI_132; __SlotChannel[5] = @Slot1.VI_84; __SlotChannel[6] = @Slot1.VI_100; __SlotChannel[7] = @Slot1.VI_116; __SlotChannel[8] = @Slot1.VI_132; __SlotChannel[9] = @Slot2.VI_84; __SlotChannel[10] = @Slot2.VI_100; __SlotChannel[11] = @Slot2.VI_116; __SlotChannel[12] = @Slot2.VI_132; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_102; __SlotChannel[3] = @Slot0.VI_118; __SlotChannel[4] = @Slot0.VI_134; __SlotChannel[5] = @Slot1.VI_86; __SlotChannel[6] = @Slot1.VI_102; __SlotChannel[7] = @Slot1.VI_118; __SlotChannel[8] = @Slot1.VI_134; __SlotChannel[9] = @Slot2.VI_86; __SlotChannel[10] = @Slot2.VI_102; __SlotChannel[11] = @Slot2.VI_118; __SlotChannel[12] = @Slot2.VI_134; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_88; __SlotChannel[2] = @Slot0.VI_104; __SlotChannel[3] = @Slot0.VI_120; __SlotChannel[4] = @Slot0.VI_136; __SlotChannel[5] = @Slot1.VI_88; __SlotChannel[6] = @Slot1.VI_104; __SlotChannel[7] = @Slot1.VI_120; __SlotChannel[8] = @Slot1.VI_136; __SlotChannel[9] = @Slot2.VI_88; __SlotChannel[10] = @Slot2.VI_104; __SlotChannel[11] = @Slot2.VI_120; __SlotChannel[12] = @Slot2.VI_136; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_90; __SlotChannel[2] = @Slot0.VI_106; __SlotChannel[3] = @Slot0.VI_122; __SlotChannel[4] = @Slot0.VI_138; __SlotChannel[5] = @Slot1.VI_90; __SlotChannel[6] = @Slot1.VI_106; __SlotChannel[7] = @Slot1.VI_122; __SlotChannel[8] = @Slot1.VI_138; __SlotChannel[9] = @Slot2.VI_90; __SlotChannel[10] = @Slot2.VI_106; __SlotChannel[11] = @Slot2.VI_122; __SlotChannel[12] = @Slot2.VI_138; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_92; __SlotChannel[2] = @Slot0.VI_108; __SlotChannel[3] = @Slot0.VI_124; __SlotChannel[4] = @Slot0.VI_140; __SlotChannel[5] = @Slot1.VI_92; __SlotChannel[6] = @Slot1.VI_108; __SlotChannel[7] = @Slot1.VI_124; __SlotChannel[8] = @Slot1.VI_140; __SlotChannel[9] = @Slot2.VI_92; __SlotChannel[10] = @Slot2.VI_108; __SlotChannel[11] = @Slot2.VI_124; __SlotChannel[12] = @Slot2.VI_140; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_94; __SlotChannel[2] = @Slot0.VI_110; __SlotChannel[3] = @Slot0.VI_126; __SlotChannel[4] = @Slot0.VI_142; __SlotChannel[5] = @Slot1.VI_94; __SlotChannel[6] = @Slot1.VI_110; __SlotChannel[7] = @Slot1.VI_126; __SlotChannel[8] = @Slot1.VI_142; __SlotChannel[9] = @Slot2.VI_94; __SlotChannel[10] = @Slot2.VI_110; __SlotChannel[11] = @Slot2.VI_126; __SlotChannel[12] = @Slot2.VI_142; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_96; __SlotChannel[2] = @Slot0.VI_112; __SlotChannel[3] = @Slot0.VI_128; __SlotChannel[4] = @Slot0.VI_144; __SlotChannel[5] = @Slot1.VI_96; __SlotChannel[6] = @Slot1.VI_112; __SlotChannel[7] = @Slot1.VI_128; __SlotChannel[8] = @Slot1.VI_144; __SlotChannel[9] = @Slot2.VI_96; __SlotChannel[10] = @Slot2.VI_112; __SlotChannel[11] = @Slot2.VI_128; __SlotChannel[12] = @Slot2.VI_144; }
	}


	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_161; __SlotChannel[2] = @Slot0.VI_177; __SlotChannel[3] = @Slot0.VI_193; __SlotChannel[4] = @Slot0.VI_209; __SlotChannel[5] = @Slot1.VI_161; __SlotChannel[6] = @Slot1.VI_177; __SlotChannel[7] = @Slot1.VI_193; __SlotChannel[8] = @Slot1.VI_209; __SlotChannel[9] = @Slot2.VI_161; __SlotChannel[10] = @Slot2.VI_177; __SlotChannel[11] = @Slot2.VI_193; __SlotChannel[12] = @Slot2.VI_209; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_179; __SlotChannel[3] = @Slot0.VI_195; __SlotChannel[4] = @Slot0.VI_211; __SlotChannel[5] = @Slot1.VI_163; __SlotChannel[6] = @Slot1.VI_179; __SlotChannel[7] = @Slot1.VI_195; __SlotChannel[8] = @Slot1.VI_211; __SlotChannel[9] = @Slot2.VI_163; __SlotChannel[10] = @Slot2.VI_179; __SlotChannel[11] = @Slot2.VI_195; __SlotChannel[12] = @Slot2.VI_211; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_181; __SlotChannel[3] = @Slot0.VI_197; __SlotChannel[4] = @Slot0.VI_213; __SlotChannel[5] = @Slot1.VI_165; __SlotChannel[6] = @Slot1.VI_181; __SlotChannel[7] = @Slot1.VI_197; __SlotChannel[8] = @Slot1.VI_213; __SlotChannel[9] = @Slot2.VI_165; __SlotChannel[10] = @Slot2.VI_181; __SlotChannel[11] = @Slot2.VI_197; __SlotChannel[12] = @Slot2.VI_213; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_167; __SlotChannel[2] = @Slot0.VI_183; __SlotChannel[3] = @Slot0.VI_199; __SlotChannel[4] = @Slot0.VI_215; __SlotChannel[5] = @Slot1.VI_167; __SlotChannel[6] = @Slot1.VI_183; __SlotChannel[7] = @Slot1.VI_199; __SlotChannel[8] = @Slot1.VI_215; __SlotChannel[9] = @Slot2.VI_167; __SlotChannel[10] = @Slot2.VI_183; __SlotChannel[11] = @Slot2.VI_199; __SlotChannel[12] = @Slot2.VI_215; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_169; __SlotChannel[2] = @Slot0.VI_185; __SlotChannel[3] = @Slot0.VI_201; __SlotChannel[4] = @Slot0.VI_217; __SlotChannel[5] = @Slot1.VI_169; __SlotChannel[6] = @Slot1.VI_185; __SlotChannel[7] = @Slot1.VI_201; __SlotChannel[8] = @Slot1.VI_217; __SlotChannel[9] = @Slot2.VI_169; __SlotChannel[10] = @Slot2.VI_185; __SlotChannel[11] = @Slot2.VI_201; __SlotChannel[12] = @Slot2.VI_217; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_171; __SlotChannel[2] = @Slot0.VI_187; __SlotChannel[3] = @Slot0.VI_203; __SlotChannel[4] = @Slot0.VI_219; __SlotChannel[5] = @Slot1.VI_171; __SlotChannel[6] = @Slot1.VI_187; __SlotChannel[7] = @Slot1.VI_203; __SlotChannel[8] = @Slot1.VI_219; __SlotChannel[9] = @Slot2.VI_171; __SlotChannel[10] = @Slot2.VI_187; __SlotChannel[11] = @Slot2.VI_203; __SlotChannel[12] = @Slot2.VI_219; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_173; __SlotChannel[2] = @Slot0.VI_189; __SlotChannel[3] = @Slot0.VI_205; __SlotChannel[4] = @Slot0.VI_221; __SlotChannel[5] = @Slot1.VI_173; __SlotChannel[6] = @Slot1.VI_189; __SlotChannel[7] = @Slot1.VI_205; __SlotChannel[8] = @Slot1.VI_221; __SlotChannel[9] = @Slot2.VI_173; __SlotChannel[10] = @Slot2.VI_189; __SlotChannel[11] = @Slot2.VI_205; __SlotChannel[12] = @Slot2.VI_221; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_175; __SlotChannel[2] = @Slot0.VI_191; __SlotChannel[3] = @Slot0.VI_207; __SlotChannel[4] = @Slot0.VI_231; __SlotChannel[5] = @Slot1.VI_175; __SlotChannel[6] = @Slot1.VI_191; __SlotChannel[7] = @Slot1.VI_207; __SlotChannel[8] = @Slot1.VI_231; __SlotChannel[9] = @Slot2.VI_175; __SlotChannel[10] = @Slot2.VI_191; __SlotChannel[11] = @Slot2.VI_207; __SlotChannel[12] = @Slot2.VI_231; }
	}


	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_162; __SlotChannel[2] = @Slot0.VI_178; __SlotChannel[3] = @Slot0.VI_194; __SlotChannel[4] = @Slot0.VI_210; __SlotChannel[5] = @Slot1.VI_162; __SlotChannel[6] = @Slot1.VI_178; __SlotChannel[7] = @Slot1.VI_194; __SlotChannel[8] = @Slot1.VI_210; __SlotChannel[9] = @Slot2.VI_162; __SlotChannel[10] = @Slot2.VI_178; __SlotChannel[11] = @Slot2.VI_194; __SlotChannel[12] = @Slot2.VI_210; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_180; __SlotChannel[3] = @Slot0.VI_196; __SlotChannel[4] = @Slot0.VI_212; __SlotChannel[5] = @Slot1.VI_164; __SlotChannel[6] = @Slot1.VI_180; __SlotChannel[7] = @Slot1.VI_196; __SlotChannel[8] = @Slot1.VI_212; __SlotChannel[9] = @Slot2.VI_164; __SlotChannel[10] = @Slot2.VI_180; __SlotChannel[11] = @Slot2.VI_196; __SlotChannel[12] = @Slot2.VI_212; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_182; __SlotChannel[3] = @Slot0.VI_198; __SlotChannel[4] = @Slot0.VI_214; __SlotChannel[5] = @Slot1.VI_166; __SlotChannel[6] = @Slot1.VI_182; __SlotChannel[7] = @Slot1.VI_198; __SlotChannel[8] = @Slot1.VI_214; __SlotChannel[9] = @Slot2.VI_166; __SlotChannel[10] = @Slot2.VI_182; __SlotChannel[11] = @Slot2.VI_198; __SlotChannel[12] = @Slot2.VI_214; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_168; __SlotChannel[2] = @Slot0.VI_184; __SlotChannel[3] = @Slot0.VI_200; __SlotChannel[4] = @Slot0.VI_216; __SlotChannel[5] = @Slot1.VI_168; __SlotChannel[6] = @Slot1.VI_184; __SlotChannel[7] = @Slot1.VI_200; __SlotChannel[8] = @Slot1.VI_216; __SlotChannel[9] = @Slot2.VI_168; __SlotChannel[10] = @Slot2.VI_184; __SlotChannel[11] = @Slot2.VI_200; __SlotChannel[12] = @Slot2.VI_216; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_170; __SlotChannel[2] = @Slot0.VI_186; __SlotChannel[3] = @Slot0.VI_202; __SlotChannel[4] = @Slot0.VI_218; __SlotChannel[5] = @Slot1.VI_170; __SlotChannel[6] = @Slot1.VI_186; __SlotChannel[7] = @Slot1.VI_202; __SlotChannel[8] = @Slot1.VI_218; __SlotChannel[9] = @Slot2.VI_170; __SlotChannel[10] = @Slot2.VI_186; __SlotChannel[11] = @Slot2.VI_202; __SlotChannel[12] = @Slot2.VI_218; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_172; __SlotChannel[2] = @Slot0.VI_188; __SlotChannel[3] = @Slot0.VI_204; __SlotChannel[4] = @Slot0.VI_220; __SlotChannel[5] = @Slot1.VI_172; __SlotChannel[6] = @Slot1.VI_188; __SlotChannel[7] = @Slot1.VI_204; __SlotChannel[8] = @Slot1.VI_220; __SlotChannel[9] = @Slot2.VI_172; __SlotChannel[10] = @Slot2.VI_188; __SlotChannel[11] = @Slot2.VI_204; __SlotChannel[12] = @Slot2.VI_220; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_174; __SlotChannel[2] = @Slot0.VI_190; __SlotChannel[3] = @Slot0.VI_206; __SlotChannel[4] = @Slot0.VI_222; __SlotChannel[5] = @Slot1.VI_174; __SlotChannel[6] = @Slot1.VI_190; __SlotChannel[7] = @Slot1.VI_206; __SlotChannel[8] = @Slot1.VI_222; __SlotChannel[9] = @Slot2.VI_174; __SlotChannel[10] = @Slot2.VI_190; __SlotChannel[11] = @Slot2.VI_206; __SlotChannel[12] = @Slot2.VI_222; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_176; __SlotChannel[2] = @Slot0.VI_192; __SlotChannel[3] = @Slot0.VI_208; __SlotChannel[4] = @Slot0.VI_224; __SlotChannel[5] = @Slot1.VI_176; __SlotChannel[6] = @Slot1.VI_192; __SlotChannel[7] = @Slot1.VI_208; __SlotChannel[8] = @Slot1.VI_224; __SlotChannel[9] = @Slot2.VI_176; __SlotChannel[10] = @Slot2.VI_192; __SlotChannel[11] = @Slot2.VI_208; __SlotChannel[12] = @Slot2.VI_224; }
	}
	__MaxSite = 12;
	__SyncToConfig = __True;
}

__AdapterBoard PD_16Sites_Adapterboard {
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
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_17; __SlotChannel[3] = @Slot0.VI_33; __SlotChannel[4] = @Slot0.VI_49; __SlotChannel[5] = @Slot1.VI_1; __SlotChannel[6] = @Slot1.VI_17; __SlotChannel[7] = @Slot1.VI_33; __SlotChannel[8] = @Slot1.VI_49; __SlotChannel[9] = @Slot2.VI_1; __SlotChannel[10] = @Slot2.VI_17; __SlotChannel[11] = @Slot2.VI_33; __SlotChannel[12] = @Slot2.VI_49; __SlotChannel[13] = @Slot3.VI_1; __SlotChannel[14] = @Slot3.VI_17; __SlotChannel[15] = @Slot3.VI_33; __SlotChannel[16] = @Slot3.VI_49; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_19; __SlotChannel[3] = @Slot0.VI_35; __SlotChannel[4] = @Slot0.VI_51; __SlotChannel[5] = @Slot1.VI_3; __SlotChannel[6] = @Slot1.VI_19; __SlotChannel[7] = @Slot1.VI_35; __SlotChannel[8] = @Slot1.VI_51; __SlotChannel[9] = @Slot2.VI_3; __SlotChannel[10] = @Slot2.VI_19; __SlotChannel[11] = @Slot2.VI_35; __SlotChannel[12] = @Slot2.VI_51; __SlotChannel[13] = @Slot3.VI_3; __SlotChannel[14] = @Slot3.VI_19; __SlotChannel[15] = @Slot3.VI_35; __SlotChannel[16] = @Slot3.VI_51; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_21; __SlotChannel[3] = @Slot0.VI_37; __SlotChannel[4] = @Slot0.VI_53; __SlotChannel[5] = @Slot1.VI_5; __SlotChannel[6] = @Slot1.VI_21; __SlotChannel[7] = @Slot1.VI_37; __SlotChannel[8] = @Slot1.VI_53; __SlotChannel[9] = @Slot2.VI_5; __SlotChannel[10] = @Slot2.VI_21; __SlotChannel[11] = @Slot2.VI_37; __SlotChannel[12] = @Slot2.VI_53; __SlotChannel[13] = @Slot3.VI_5; __SlotChannel[14] = @Slot3.VI_21; __SlotChannel[15] = @Slot3.VI_37; __SlotChannel[16] = @Slot3.VI_53; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_23; __SlotChannel[3] = @Slot0.VI_39; __SlotChannel[4] = @Slot0.VI_55; __SlotChannel[5] = @Slot1.VI_7; __SlotChannel[6] = @Slot1.VI_23; __SlotChannel[7] = @Slot1.VI_39; __SlotChannel[8] = @Slot1.VI_55; __SlotChannel[9] = @Slot2.VI_7; __SlotChannel[10] = @Slot2.VI_23; __SlotChannel[11] = @Slot2.VI_39; __SlotChannel[12] = @Slot2.VI_55; __SlotChannel[13] = @Slot3.VI_7; __SlotChannel[14] = @Slot3.VI_23; __SlotChannel[15] = @Slot3.VI_39; __SlotChannel[16] = @Slot3.VI_55; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_25; __SlotChannel[3] = @Slot0.VI_41; __SlotChannel[4] = @Slot0.VI_57; __SlotChannel[5] = @Slot1.VI_9; __SlotChannel[6] = @Slot1.VI_25; __SlotChannel[7] = @Slot1.VI_41; __SlotChannel[8] = @Slot1.VI_57; __SlotChannel[9] = @Slot2.VI_9; __SlotChannel[10] = @Slot2.VI_25; __SlotChannel[11] = @Slot2.VI_41; __SlotChannel[12] = @Slot2.VI_57; __SlotChannel[13] = @Slot3.VI_9; __SlotChannel[14] = @Slot2.VI_25; __SlotChannel[15] = @Slot2.VI_41; __SlotChannel[16] = @Slot2.VI_57; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_27; __SlotChannel[3] = @Slot0.VI_43; __SlotChannel[4] = @Slot0.VI_59; __SlotChannel[5] = @Slot1.VI_11; __SlotChannel[6] = @Slot1.VI_27; __SlotChannel[7] = @Slot1.VI_43; __SlotChannel[8] = @Slot1.VI_59; __SlotChannel[9] = @Slot2.VI_11; __SlotChannel[10] = @Slot2.VI_27; __SlotChannel[11] = @Slot2.VI_43; __SlotChannel[12] = @Slot2.VI_59; __SlotChannel[13] = @Slot3.VI_11; __SlotChannel[14] = @Slot3.VI_27; __SlotChannel[15] = @Slot3.VI_43; __SlotChannel[16] = @Slot3.VI_59; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_29; __SlotChannel[3] = @Slot0.VI_45; __SlotChannel[4] = @Slot0.VI_61; __SlotChannel[5] = @Slot1.VI_13; __SlotChannel[6] = @Slot1.VI_29; __SlotChannel[7] = @Slot1.VI_45; __SlotChannel[8] = @Slot1.VI_61; __SlotChannel[9] = @Slot2.VI_13; __SlotChannel[10] = @Slot2.VI_29; __SlotChannel[11] = @Slot2.VI_45; __SlotChannel[12] = @Slot2.VI_61; __SlotChannel[13] = @Slot3.VI_13; __SlotChannel[14] = @Slot3.VI_29; __SlotChannel[15] = @Slot3.VI_45; __SlotChannel[16] = @Slot3.VI_61; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_15; __SlotChannel[2] = @Slot0.VI_31; __SlotChannel[3] = @Slot0.VI_47; __SlotChannel[4] = @Slot0.VI_63; __SlotChannel[5] = @Slot1.VI_15; __SlotChannel[6] = @Slot1.VI_31; __SlotChannel[7] = @Slot1.VI_47; __SlotChannel[8] = @Slot1.VI_63; __SlotChannel[9] = @Slot2.VI_15; __SlotChannel[10] = @Slot2.VI_31; __SlotChannel[11] = @Slot2.VI_47; __SlotChannel[12] = @Slot2.VI_63; __SlotChannel[13] = @Slot3.VI_15; __SlotChannel[14] = @Slot3.VI_31; __SlotChannel[15] = @Slot3.VI_47; __SlotChannel[16] = @Slot3.VI_63; }
	}

	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_18; __SlotChannel[3] = @Slot0.VI_34; __SlotChannel[4] = @Slot0.VI_50; __SlotChannel[5] = @Slot1.VI_2; __SlotChannel[6] = @Slot1.VI_18; __SlotChannel[7] = @Slot1.VI_34; __SlotChannel[8] = @Slot1.VI_50; __SlotChannel[9] = @Slot2.VI_2; __SlotChannel[10] = @Slot2.VI_18; __SlotChannel[11] = @Slot2.VI_34; __SlotChannel[12] = @Slot2.VI_50; __SlotChannel[13] = @Slot3.VI_2; __SlotChannel[14] = @Slot3.VI_18; __SlotChannel[15] = @Slot3.VI_34; __SlotChannel[16] = @Slot3.VI_50; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_20; __SlotChannel[3] = @Slot0.VI_36; __SlotChannel[4] = @Slot0.VI_52; __SlotChannel[5] = @Slot1.VI_4; __SlotChannel[6] = @Slot1.VI_20; __SlotChannel[7] = @Slot1.VI_36; __SlotChannel[8] = @Slot1.VI_52; __SlotChannel[9] = @Slot2.VI_4; __SlotChannel[10] = @Slot2.VI_20; __SlotChannel[11] = @Slot2.VI_36; __SlotChannel[12] = @Slot2.VI_52; __SlotChannel[13] = @Slot3.VI_4; __SlotChannel[14] = @Slot3.VI_20; __SlotChannel[15] = @Slot3.VI_36; __SlotChannel[16] = @Slot3.VI_52; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_22; __SlotChannel[3] = @Slot0.VI_38; __SlotChannel[4] = @Slot0.VI_54; __SlotChannel[5] = @Slot1.VI_6; __SlotChannel[6] = @Slot1.VI_22; __SlotChannel[7] = @Slot1.VI_38; __SlotChannel[8] = @Slot1.VI_54; __SlotChannel[9] = @Slot2.VI_6; __SlotChannel[10] = @Slot2.VI_22; __SlotChannel[11] = @Slot2.VI_38; __SlotChannel[12] = @Slot2.VI_54; __SlotChannel[13] = @Slot3.VI_6; __SlotChannel[14] = @Slot3.VI_22; __SlotChannel[15] = @Slot3.VI_38; __SlotChannel[16] = @Slot3.VI_54; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_24; __SlotChannel[3] = @Slot0.VI_40; __SlotChannel[4] = @Slot0.VI_56; __SlotChannel[5] = @Slot1.VI_8; __SlotChannel[6] = @Slot1.VI_24; __SlotChannel[7] = @Slot1.VI_40; __SlotChannel[8] = @Slot1.VI_56; __SlotChannel[9] = @Slot2.VI_8; __SlotChannel[10] = @Slot2.VI_24; __SlotChannel[11] = @Slot2.VI_40; __SlotChannel[12] = @Slot2.VI_56; __SlotChannel[13] = @Slot3.VI_8; __SlotChannel[14] = @Slot3.VI_24; __SlotChannel[15] = @Slot3.VI_40; __SlotChannel[16] = @Slot3.VI_56; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_10; __SlotChannel[2] = @Slot0.VI_26; __SlotChannel[3] = @Slot0.VI_42; __SlotChannel[4] = @Slot0.VI_58; __SlotChannel[5] = @Slot1.VI_10; __SlotChannel[6] = @Slot1.VI_26; __SlotChannel[7] = @Slot1.VI_42; __SlotChannel[8] = @Slot1.VI_58; __SlotChannel[9] = @Slot2.VI_10; __SlotChannel[10] = @Slot2.VI_26; __SlotChannel[11] = @Slot2.VI_42; __SlotChannel[12] = @Slot2.VI_58; __SlotChannel[13] = @Slot3.VI_10; __SlotChannel[14] = @Slot3.VI_26; __SlotChannel[15] = @Slot3.VI_42; __SlotChannel[16] = @Slot3.VI_58; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_28; __SlotChannel[3] = @Slot0.VI_44; __SlotChannel[4] = @Slot0.VI_60; __SlotChannel[5] = @Slot1.VI_12; __SlotChannel[6] = @Slot1.VI_28; __SlotChannel[7] = @Slot1.VI_44; __SlotChannel[8] = @Slot1.VI_60; __SlotChannel[9] = @Slot2.VI_12; __SlotChannel[10] = @Slot2.VI_28; __SlotChannel[11] = @Slot2.VI_44; __SlotChannel[12] = @Slot2.VI_60; __SlotChannel[13] = @Slot3.VI_12; __SlotChannel[14] = @Slot3.VI_28; __SlotChannel[15] = @Slot3.VI_44; __SlotChannel[16] = @Slot3.VI_60; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_14; __SlotChannel[2] = @Slot0.VI_30; __SlotChannel[3] = @Slot0.VI_46; __SlotChannel[4] = @Slot0.VI_62; __SlotChannel[5] = @Slot1.VI_14; __SlotChannel[6] = @Slot1.VI_30; __SlotChannel[7] = @Slot1.VI_46; __SlotChannel[8] = @Slot1.VI_62; __SlotChannel[9] = @Slot2.VI_14; __SlotChannel[10] = @Slot2.VI_30; __SlotChannel[11] = @Slot2.VI_46; __SlotChannel[12] = @Slot2.VI_62; __SlotChannel[13] = @Slot3.VI_14; __SlotChannel[14] = @Slot3.VI_30; __SlotChannel[15] = @Slot3.VI_46; __SlotChannel[17] = @Slot3.VI_62; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_32; __SlotChannel[3] = @Slot0.VI_48; __SlotChannel[4] = @Slot0.VI_64; __SlotChannel[5] = @Slot1.VI_16; __SlotChannel[6] = @Slot1.VI_32; __SlotChannel[7] = @Slot1.VI_48; __SlotChannel[8] = @Slot1.VI_64; __SlotChannel[9] = @Slot2.VI_16; __SlotChannel[10] = @Slot2.VI_32; __SlotChannel[11] = @Slot2.VI_48; __SlotChannel[12] = @Slot2.VI_64; __SlotChannel[13] = @Slot3.VI_16; __SlotChannel[14] = @Slot3.VI_32; __SlotChannel[15] = @Slot3.VI_48; __SlotChannel[16] = @Slot3.VI_64; }
	}

	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_81; __SlotChannel[2] = @Slot0.VI_97; __SlotChannel[3] = @Slot0.VI_113; __SlotChannel[4] = @Slot0.VI_129; __SlotChannel[5] = @Slot1.VI_81; __SlotChannel[6] = @Slot1.VI_97; __SlotChannel[7] = @Slot1.VI_113; __SlotChannel[8] = @Slot1.VI_129; __SlotChannel[9] = @Slot2.VI_81; __SlotChannel[10] = @Slot2.VI_97; __SlotChannel[11] = @Slot2.VI_113; __SlotChannel[12] = @Slot2.VI_129; __SlotChannel[13] = @Slot3.VI_81; __SlotChannel[14] = @Slot3.VI_97; __SlotChannel[15] = @Slot3.VI_113; __SlotChannel[16] = @Slot3.VI_129; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_99; __SlotChannel[3] = @Slot0.VI_115; __SlotChannel[4] = @Slot0.VI_131; __SlotChannel[5] = @Slot1.VI_83; __SlotChannel[6] = @Slot1.VI_99; __SlotChannel[7] = @Slot1.VI_115; __SlotChannel[8] = @Slot1.VI_131; __SlotChannel[9] = @Slot2.VI_83; __SlotChannel[10] = @Slot2.VI_99; __SlotChannel[11] = @Slot2.VI_115; __SlotChannel[12] = @Slot2.VI_131; __SlotChannel[13] = @Slot3.VI_83; __SlotChannel[14] = @Slot3.VI_99; __SlotChannel[15] = @Slot3.VI_115; __SlotChannel[16] = @Slot3.VI_131; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_101; __SlotChannel[3] = @Slot0.VI_117; __SlotChannel[4] = @Slot0.VI_133; __SlotChannel[5] = @Slot1.VI_85; __SlotChannel[6] = @Slot1.VI_101; __SlotChannel[7] = @Slot1.VI_117; __SlotChannel[8] = @Slot1.VI_133; __SlotChannel[9] = @Slot2.VI_85; __SlotChannel[10] = @Slot2.VI_101; __SlotChannel[11] = @Slot2.VI_117; __SlotChannel[12] = @Slot2.VI_133; __SlotChannel[13] = Slot14.VI_85; __SlotChannel[14] = Slot14.VI_101; __SlotChannel[15] = Slot14.VI_117; __SlotChannel[16] = Slot14.VI_133; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_87; __SlotChannel[2] = @Slot0.VI_103; __SlotChannel[3] = @Slot0.VI_119; __SlotChannel[4] = @Slot0.VI_135; __SlotChannel[5] = @Slot1.VI_87; __SlotChannel[6] = @Slot1.VI_103; __SlotChannel[7] = @Slot1.VI_119; __SlotChannel[8] = @Slot1.VI_135; __SlotChannel[9] = @Slot2.VI_87; __SlotChannel[10] = @Slot2.VI_103; __SlotChannel[11] = @Slot2.VI_119; __SlotChannel[12] = @Slot2.VI_135; __SlotChannel[13] = @Slot3.VI_87; __SlotChannel[14] = @Slot3.VI_103; __SlotChannel[15] = @Slot3.VI_119; __SlotChannel[16] = @Slot3.VI_135; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_89; __SlotChannel[2] = @Slot0.VI_105; __SlotChannel[3] = @Slot0.VI_121; __SlotChannel[4] = @Slot0.VI_137; __SlotChannel[5] = @Slot1.VI_89; __SlotChannel[6] = @Slot1.VI_105; __SlotChannel[7] = @Slot1.VI_121; __SlotChannel[8] = @Slot1.VI_137; __SlotChannel[9] = @Slot2.VI_89; __SlotChannel[10] = @Slot2.VI_105; __SlotChannel[11] = @Slot2.VI_121; __SlotChannel[12] = @Slot2.VI_137; __SlotChannel[13] = @Slot3.VI_89; __SlotChannel[14] = @Slot3.VI_105; __SlotChannel[15] = @Slot3.VI_121; __SlotChannel[16] = @Slot3.VI_137; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_91; __SlotChannel[2] = @Slot0.VI_107; __SlotChannel[3] = @Slot0.VI_123; __SlotChannel[4] = @Slot0.VI_139; __SlotChannel[5] = @Slot1.VI_91; __SlotChannel[6] = @Slot1.VI_107; __SlotChannel[7] = @Slot1.VI_123; __SlotChannel[8] = @Slot1.VI_139; __SlotChannel[9] = @Slot2.VI_91; __SlotChannel[10] = @Slot2.VI_107; __SlotChannel[11] = @Slot2.VI_123; __SlotChannel[12] = @Slot2.VI_139; __SlotChannel[13] = @Slot3.VI_91; __SlotChannel[14] = @Slot3.VI_107; __SlotChannel[15] = @Slot3.VI_123; __SlotChannel[16] = @Slot3.VI_139; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_93; __SlotChannel[2] = @Slot0.VI_109; __SlotChannel[3] = @Slot0.VI_125; __SlotChannel[4] = @Slot0.VI_141; __SlotChannel[5] = @Slot1.VI_93; __SlotChannel[6] = @Slot1.VI_109; __SlotChannel[7] = @Slot1.VI_125; __SlotChannel[8] = @Slot1.VI_141; __SlotChannel[9] = @Slot2.VI_93; __SlotChannel[10] = @Slot2.VI_109; __SlotChannel[11] = @Slot2.VI_125; __SlotChannel[12] = @Slot2.VI_141; __SlotChannel[13] = @Slot3.VI_93; __SlotChannel[14] = @Slot3.VI_109; __SlotChannel[15] = @Slot3.VI_125; __SlotChannel[16] = @Slot3.VI_141; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_95; __SlotChannel[2] = @Slot0.VI_111; __SlotChannel[3] = @Slot0.VI_127; __SlotChannel[4] = @Slot0.VI_143; __SlotChannel[5] = @Slot1.VI_95; __SlotChannel[6] = @Slot1.VI_111; __SlotChannel[7] = @Slot1.VI_127; __SlotChannel[8] = @Slot1.VI_143; __SlotChannel[9] = @Slot2.VI_95; __SlotChannel[10] = @Slot2.VI_111; __SlotChannel[11] = @Slot2.VI_127; __SlotChannel[12] = @Slot2.VI_143; __SlotChannel[13] = @Slot3.VI_95; __SlotChannel[14] = @Slot3.VI_111; __SlotChannel[15] = @Slot3.VI_127; __SlotChannel[16] = @Slot3.VI_143; }
	}


 	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_82; __SlotChannel[2] = @Slot0.VI_98; __SlotChannel[3] = @Slot0.VI_114; __SlotChannel[4] = @Slot0.VI_130; __SlotChannel[5] = @Slot1.VI_82; __SlotChannel[6] = @Slot1.VI_98; __SlotChannel[7] = @Slot1.VI_114; __SlotChannel[8] = @Slot1.VI_130; __SlotChannel[9] = @Slot2.VI_82; __SlotChannel[10] = @Slot2.VI_98; __SlotChannel[11] = @Slot2.VI_114; __SlotChannel[12] = @Slot2.VI_130; __SlotChannel[13] = @Slot3.VI_82; __SlotChannel[14] = @Slot3.VI_98; __SlotChannel[15] = @Slot3.VI_114; __SlotChannel[16] = @Slot3.VI_130; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_100; __SlotChannel[3] = @Slot0.VI_116; __SlotChannel[4] = @Slot0.VI_132; __SlotChannel[5] = @Slot1.VI_84; __SlotChannel[6] = @Slot1.VI_100; __SlotChannel[7] = @Slot1.VI_116; __SlotChannel[8] = @Slot1.VI_132; __SlotChannel[9] = @Slot2.VI_84; __SlotChannel[10] = @Slot2.VI_100; __SlotChannel[11] = @Slot2.VI_116; __SlotChannel[12] = @Slot2.VI_132; __SlotChannel[13] = @Slot3.VI_84; __SlotChannel[14] = @Slot3.VI_100; __SlotChannel[15] = @Slot3.VI_116; __SlotChannel[16] = @Slot3.VI_132; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_102; __SlotChannel[3] = @Slot0.VI_118; __SlotChannel[4] = @Slot0.VI_134; __SlotChannel[5] = @Slot1.VI_86; __SlotChannel[6] = @Slot1.VI_102; __SlotChannel[7] = @Slot1.VI_118; __SlotChannel[8] = @Slot1.VI_134; __SlotChannel[9] = @Slot2.VI_86; __SlotChannel[10] = @Slot2.VI_102; __SlotChannel[11] = @Slot2.VI_118; __SlotChannel[12] = @Slot2.VI_134; __SlotChannel[13] = @Slot3.VI_86; __SlotChannel[14] = @Slot3.VI_102; __SlotChannel[15] = @Slot3.VI_118; __SlotChannel[16] = @Slot3.VI_134; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_88; __SlotChannel[2] = @Slot0.VI_104; __SlotChannel[3] = @Slot0.VI_120; __SlotChannel[4] = @Slot0.VI_136; __SlotChannel[5] = @Slot1.VI_88; __SlotChannel[6] = @Slot1.VI_104; __SlotChannel[7] = @Slot1.VI_120; __SlotChannel[8] = @Slot1.VI_136; __SlotChannel[9] = @Slot2.VI_88; __SlotChannel[10] = @Slot2.VI_104; __SlotChannel[11] = @Slot2.VI_120; __SlotChannel[12] = @Slot2.VI_136; __SlotChannel[13] = @Slot3.VI_88; __SlotChannel[14] = @Slot3.VI_104; __SlotChannel[15] = @Slot3.VI_120; __SlotChannel[16] = @Slot3.VI_136; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_90; __SlotChannel[2] = @Slot0.VI_106; __SlotChannel[3] = @Slot0.VI_122; __SlotChannel[4] = @Slot0.VI_138; __SlotChannel[5] = @Slot1.VI_90; __SlotChannel[6] = @Slot1.VI_106; __SlotChannel[7] = @Slot1.VI_122; __SlotChannel[8] = @Slot1.VI_138; __SlotChannel[9] = @Slot2.VI_90; __SlotChannel[10] = @Slot2.VI_106; __SlotChannel[11] = @Slot2.VI_122; __SlotChannel[12] = @Slot2.VI_138; __SlotChannel[13] = @Slot3.VI_90; __SlotChannel[14] = @Slot3.VI_106; __SlotChannel[15] = @Slot3.VI_122; __SlotChannel[16] = @Slot3.VI_138; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_92; __SlotChannel[2] = @Slot0.VI_108; __SlotChannel[3] = @Slot0.VI_124; __SlotChannel[4] = @Slot0.VI_140; __SlotChannel[5] = @Slot1.VI_92; __SlotChannel[6] = @Slot1.VI_108; __SlotChannel[7] = @Slot1.VI_124; __SlotChannel[8] = @Slot1.VI_140; __SlotChannel[9] = @Slot2.VI_92; __SlotChannel[10] = @Slot2.VI_108; __SlotChannel[11] = @Slot2.VI_124; __SlotChannel[12] = @Slot2.VI_140; __SlotChannel[13] = @Slot3.VI_92; __SlotChannel[14] = @Slot3.VI_108; __SlotChannel[15] = @Slot3.VI_124; __SlotChannel[16] = @Slot3.VI_140; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_94; __SlotChannel[2] = @Slot0.VI_110; __SlotChannel[3] = @Slot0.VI_126; __SlotChannel[4] = @Slot0.VI_142; __SlotChannel[5] = @Slot1.VI_94; __SlotChannel[6] = @Slot1.VI_110; __SlotChannel[7] = @Slot1.VI_126; __SlotChannel[8] = @Slot1.VI_142; __SlotChannel[9] = @Slot2.VI_94; __SlotChannel[10] = @Slot2.VI_110; __SlotChannel[11] = @Slot2.VI_126; __SlotChannel[12] = @Slot2.VI_142; __SlotChannel[13] = @Slot3.VI_94; __SlotChannel[14] = @Slot3.VI_110; __SlotChannel[15] = @Slot3.VI_126; __SlotChannel[16] = @Slot3.VI_142; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_96; __SlotChannel[2] = @Slot0.VI_112; __SlotChannel[3] = @Slot0.VI_128; __SlotChannel[4] = @Slot0.VI_144; __SlotChannel[5] = @Slot1.VI_96; __SlotChannel[6] = @Slot1.VI_112; __SlotChannel[7] = @Slot1.VI_128; __SlotChannel[8] = @Slot1.VI_144; __SlotChannel[9] = @Slot2.VI_96; __SlotChannel[10] = @Slot2.VI_112; __SlotChannel[11] = @Slot2.VI_128; __SlotChannel[12] = @Slot2.VI_144; __SlotChannel[13] = @Slot3.VI_96; __SlotChannel[14] = @Slot3.VI_112; __SlotChannel[15] = @Slot3.VI_128; __SlotChannel[16] = @Slot3.VI_144; }
	}


	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_161; __SlotChannel[2] = @Slot0.VI_177; __SlotChannel[3] = @Slot0.VI_193; __SlotChannel[4] = @Slot0.VI_209; __SlotChannel[5] = @Slot1.VI_161; __SlotChannel[6] = @Slot1.VI_177; __SlotChannel[7] = @Slot1.VI_193; __SlotChannel[8] = @Slot1.VI_209; __SlotChannel[9] = @Slot2.VI_161; __SlotChannel[10] = @Slot2.VI_177; __SlotChannel[11] = @Slot2.VI_193; __SlotChannel[12] = @Slot2.VI_209; __SlotChannel[13] = @Slot3.VI_161; __SlotChannel[14] = @Slot3.VI_177; __SlotChannel[15] = @Slot3.VI_193; __SlotChannel[16] = @Slot3.VI_209; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_179; __SlotChannel[3] = @Slot0.VI_195; __SlotChannel[4] = @Slot0.VI_211; __SlotChannel[5] = @Slot1.VI_163; __SlotChannel[6] = @Slot1.VI_179; __SlotChannel[7] = @Slot1.VI_195; __SlotChannel[8] = @Slot1.VI_211; __SlotChannel[9] = @Slot2.VI_163; __SlotChannel[10] = @Slot2.VI_179; __SlotChannel[11] = @Slot2.VI_195; __SlotChannel[12] = @Slot2.VI_211; __SlotChannel[13] = @Slot3.VI_163; __SlotChannel[14] = @Slot3.VI_179; __SlotChannel[15] = @Slot3.VI_195; __SlotChannel[16] = @Slot3.VI_211; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_181; __SlotChannel[3] = @Slot0.VI_197; __SlotChannel[4] = @Slot0.VI_213; __SlotChannel[5] = @Slot1.VI_165; __SlotChannel[6] = @Slot1.VI_181; __SlotChannel[7] = @Slot1.VI_197; __SlotChannel[8] = @Slot1.VI_213; __SlotChannel[9] = @Slot2.VI_165; __SlotChannel[10] = @Slot2.VI_181; __SlotChannel[11] = @Slot2.VI_197; __SlotChannel[12] = @Slot2.VI_213; __SlotChannel[13] = @Slot3.VI_165; __SlotChannel[14] = @Slot3.VI_181; __SlotChannel[15] = @Slot3.VI_197; __SlotChannel[16] = @Slot3.VI_213; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_167; __SlotChannel[2] = @Slot0.VI_183; __SlotChannel[3] = @Slot0.VI_199; __SlotChannel[4] = @Slot0.VI_215; __SlotChannel[5] = @Slot1.VI_167; __SlotChannel[6] = @Slot1.VI_183; __SlotChannel[7] = @Slot1.VI_199; __SlotChannel[8] = @Slot1.VI_215; __SlotChannel[9] = @Slot2.VI_167; __SlotChannel[10] = @Slot2.VI_183; __SlotChannel[11] = @Slot2.VI_199; __SlotChannel[12] = @Slot2.VI_215; __SlotChannel[13] = @Slot3.VI_167; __SlotChannel[14] = @Slot3.VI_183; __SlotChannel[15] = @Slot3.VI_199; __SlotChannel[16] = @Slot3.VI_215; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_169; __SlotChannel[2] = @Slot0.VI_185; __SlotChannel[3] = @Slot0.VI_201; __SlotChannel[4] = @Slot0.VI_217; __SlotChannel[5] = @Slot1.VI_169; __SlotChannel[6] = @Slot1.VI_185; __SlotChannel[7] = @Slot1.VI_201; __SlotChannel[8] = @Slot1.VI_217; __SlotChannel[9] = @Slot2.VI_169; __SlotChannel[10] = @Slot2.VI_185; __SlotChannel[11] = @Slot2.VI_201; __SlotChannel[12] = @Slot2.VI_217; __SlotChannel[13] = @Slot3.VI_169; __SlotChannel[14] = @Slot3.VI_185; __SlotChannel[15] = @Slot3.VI_201; __SlotChannel[16] = @Slot3.VI_217; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_171; __SlotChannel[2] = @Slot0.VI_187; __SlotChannel[3] = @Slot0.VI_203; __SlotChannel[4] = @Slot0.VI_219; __SlotChannel[5] = @Slot1.VI_171; __SlotChannel[6] = @Slot1.VI_187; __SlotChannel[7] = @Slot1.VI_203; __SlotChannel[8] = @Slot1.VI_219; __SlotChannel[9] = @Slot2.VI_171; __SlotChannel[10] = @Slot2.VI_187; __SlotChannel[11] = @Slot2.VI_203; __SlotChannel[12] = @Slot2.VI_219; __SlotChannel[13] = @Slot3.VI_171; __SlotChannel[14] = @Slot3.VI_187; __SlotChannel[15] = @Slot3.VI_203; __SlotChannel[16] = @Slot3.VI_219; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_173; __SlotChannel[2] = @Slot0.VI_189; __SlotChannel[3] = @Slot0.VI_205; __SlotChannel[4] = @Slot0.VI_221; __SlotChannel[5] = @Slot1.VI_173; __SlotChannel[6] = @Slot1.VI_189; __SlotChannel[7] = @Slot1.VI_205; __SlotChannel[8] = @Slot1.VI_221; __SlotChannel[9] = @Slot2.VI_173; __SlotChannel[10] = @Slot2.VI_189; __SlotChannel[11] = @Slot2.VI_205; __SlotChannel[12] = @Slot2.VI_221; __SlotChannel[13] = @Slot3.VI_173; __SlotChannel[14] = @Slot3.VI_189; __SlotChannel[15] = @Slot3.VI_205; __SlotChannel[16] = @Slot3.VI_221; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_175; __SlotChannel[2] = @Slot0.VI_191; __SlotChannel[3] = @Slot0.VI_207; __SlotChannel[4] = @Slot0.VI_231; __SlotChannel[5] = @Slot1.VI_175; __SlotChannel[6] = @Slot1.VI_191; __SlotChannel[7] = @Slot1.VI_207; __SlotChannel[8] = @Slot1.VI_231; __SlotChannel[9] = @Slot2.VI_175; __SlotChannel[10] = @Slot2.VI_191; __SlotChannel[11] = @Slot2.VI_207; __SlotChannel[12] = @Slot2.VI_231; __SlotChannel[13] = @Slot3.VI_175; __SlotChannel[14] = @Slot3.VI_191; __SlotChannel[15] = @Slot3.VI_207; __SlotChannel[16] = @Slot3.VI_231; }
	}


	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_162; __SlotChannel[2] = @Slot0.VI_178; __SlotChannel[3] = @Slot0.VI_194; __SlotChannel[4] = @Slot0.VI_210; __SlotChannel[5] = @Slot1.VI_162; __SlotChannel[6] = @Slot1.VI_178; __SlotChannel[7] = @Slot1.VI_194; __SlotChannel[8] = @Slot1.VI_210; __SlotChannel[9] = @Slot2.VI_162; __SlotChannel[10] = @Slot2.VI_178; __SlotChannel[11] = @Slot2.VI_194; __SlotChannel[12] = @Slot2.VI_210; __SlotChannel[13] = @Slot3.VI_162; __SlotChannel[14] = @Slot3.VI_178; __SlotChannel[15] = @Slot3.VI_194; __SlotChannel[16] = @Slot3.VI_210; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_180; __SlotChannel[3] = @Slot0.VI_196; __SlotChannel[4] = @Slot0.VI_212; __SlotChannel[5] = @Slot1.VI_164; __SlotChannel[6] = @Slot1.VI_180; __SlotChannel[7] = @Slot1.VI_196; __SlotChannel[8] = @Slot1.VI_212; __SlotChannel[9] = @Slot2.VI_164; __SlotChannel[10] = @Slot2.VI_180; __SlotChannel[11] = @Slot2.VI_196; __SlotChannel[12] = @Slot2.VI_212; __SlotChannel[13] = @Slot3.VI_164; __SlotChannel[14] = @Slot3.VI_180; __SlotChannel[15] = @Slot3.VI_196; __SlotChannel[16] = @Slot3.VI_212; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_182; __SlotChannel[3] = @Slot0.VI_198; __SlotChannel[4] = @Slot0.VI_214; __SlotChannel[5] = @Slot1.VI_166; __SlotChannel[6] = @Slot1.VI_182; __SlotChannel[7] = @Slot1.VI_198; __SlotChannel[8] = @Slot1.VI_214; __SlotChannel[9] = @Slot2.VI_166; __SlotChannel[10] = @Slot2.VI_182; __SlotChannel[11] = @Slot2.VI_198; __SlotChannel[12] = @Slot2.VI_214; __SlotChannel[13] = @Slot3.VI_166; __SlotChannel[14] = @Slot3.VI_182; __SlotChannel[15] = @Slot3.VI_198; __SlotChannel[16] = @Slot3.VI_214; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_168; __SlotChannel[2] = @Slot0.VI_184; __SlotChannel[3] = @Slot0.VI_200; __SlotChannel[4] = @Slot0.VI_216; __SlotChannel[5] = @Slot1.VI_168; __SlotChannel[6] = @Slot1.VI_184; __SlotChannel[7] = @Slot1.VI_200; __SlotChannel[8] = @Slot1.VI_216; __SlotChannel[9] = @Slot2.VI_168; __SlotChannel[10] = @Slot2.VI_184; __SlotChannel[11] = @Slot2.VI_200; __SlotChannel[12] = @Slot2.VI_216; __SlotChannel[13] = @Slot3.VI_168; __SlotChannel[14] = @Slot3.VI_184; __SlotChannel[15] = @Slot3.VI_200; __SlotChannel[16] = @Slot3.VI_216; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_170; __SlotChannel[2] = @Slot0.VI_186; __SlotChannel[3] = @Slot0.VI_202; __SlotChannel[4] = @Slot0.VI_218; __SlotChannel[5] = @Slot1.VI_170; __SlotChannel[6] = @Slot1.VI_186; __SlotChannel[7] = @Slot1.VI_202; __SlotChannel[8] = @Slot1.VI_218; __SlotChannel[9] = @Slot2.VI_170; __SlotChannel[10] = @Slot2.VI_186; __SlotChannel[11] = @Slot2.VI_202; __SlotChannel[12] = @Slot2.VI_218; __SlotChannel[13] = @Slot3.VI_170; __SlotChannel[14] = @Slot3.VI_186; __SlotChannel[15] = @Slot3.VI_202; __SlotChannel[16] = @Slot3.VI_218; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_172; __SlotChannel[2] = @Slot0.VI_188; __SlotChannel[3] = @Slot0.VI_204; __SlotChannel[4] = @Slot0.VI_220; __SlotChannel[5] = @Slot1.VI_172; __SlotChannel[6] = @Slot1.VI_188; __SlotChannel[7] = @Slot1.VI_204; __SlotChannel[8] = @Slot1.VI_220; __SlotChannel[9] = @Slot2.VI_172; __SlotChannel[10] = @Slot2.VI_188; __SlotChannel[11] = @Slot2.VI_204; __SlotChannel[12] = @Slot2.VI_220; __SlotChannel[13] = @Slot3.VI_172; __SlotChannel[14] = @Slot3.VI_188; __SlotChannel[15] = @Slot3.VI_204; __SlotChannel[16] = @Slot3.VI_220; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_174; __SlotChannel[2] = @Slot0.VI_190; __SlotChannel[3] = @Slot0.VI_206; __SlotChannel[4] = @Slot0.VI_222; __SlotChannel[5] = @Slot1.VI_174; __SlotChannel[6] = @Slot1.VI_190; __SlotChannel[7] = @Slot1.VI_206; __SlotChannel[8] = @Slot1.VI_222; __SlotChannel[9] = @Slot2.VI_174; __SlotChannel[10] = @Slot2.VI_190; __SlotChannel[11] = @Slot2.VI_206; __SlotChannel[12] = @Slot2.VI_222; __SlotChannel[13] = @Slot3.VI_174; __SlotChannel[14] = @Slot3.VI_190; __SlotChannel[15] = @Slot3.VI_206; __SlotChannel[16] = @Slot3.VI_222; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_176; __SlotChannel[2] = @Slot0.VI_192; __SlotChannel[3] = @Slot0.VI_208; __SlotChannel[4] = @Slot0.VI_224; __SlotChannel[5] = @Slot1.VI_176; __SlotChannel[6] = @Slot1.VI_192; __SlotChannel[7] = @Slot1.VI_208; __SlotChannel[8] = @Slot1.VI_224; __SlotChannel[9] = @Slot2.VI_176; __SlotChannel[10] = @Slot2.VI_192; __SlotChannel[11] = @Slot2.VI_208; __SlotChannel[12] = @Slot2.VI_224; __SlotChannel[13] = @Slot3.VI_176; __SlotChannel[14] = @Slot3.VI_192; __SlotChannel[15] = @Slot3.VI_208; __SlotChannel[16] = @Slot3.VI_224; }
	}
	__MaxSite = 16;
	__SyncToConfig = __True;
}

__AdapterBoard Default_Adapterboard {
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
	__Pin { __Name = D0_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_17; __SlotChannel[3] = @Slot0.VI_33; __SlotChannel[4] = @Slot0.VI_49; }
	}
	__Pin { __Name = D0_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_19; __SlotChannel[3] = @Slot0.VI_35; __SlotChannel[4] = @Slot0.VI_51; }
	}
	__Pin { __Name = D0_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot0.VI_21; __SlotChannel[3] = @Slot0.VI_37; __SlotChannel[4] = @Slot0.VI_53; }
	}
	__Pin { __Name = D0_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_7; __SlotChannel[2] = @Slot0.VI_23; __SlotChannel[3] = @Slot0.VI_39; __SlotChannel[4] = @Slot0.VI_55; }
	}
	__Pin { __Name = D0_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_25; __SlotChannel[3] = @Slot0.VI_41; __SlotChannel[4] = @Slot0.VI_57; }
	}
	__Pin { __Name = D0_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_11; __SlotChannel[2] = @Slot0.VI_27; __SlotChannel[3] = @Slot0.VI_43; __SlotChannel[4] = @Slot0.VI_59; }
	}
	__Pin { __Name = D0_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_13; __SlotChannel[2] = @Slot0.VI_29; __SlotChannel[3] = @Slot0.VI_45; __SlotChannel[4] = @Slot0.VI_61; }
	}
	__Pin { __Name = D0_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_15; __SlotChannel[2] = @Slot0.VI_31; __SlotChannel[3] = @Slot0.VI_47; __SlotChannel[4] = @Slot0.VI_63; }
	}

	__Pin { __Name = D0_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_18; __SlotChannel[3] = @Slot0.VI_34; __SlotChannel[4] = @Slot0.VI_50; }
	}
	__Pin { __Name = D0_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_4; __SlotChannel[2] = @Slot0.VI_20; __SlotChannel[3] = @Slot0.VI_36; __SlotChannel[4] = @Slot0.VI_52; }
	}
	__Pin { __Name = D0_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot0.VI_22; __SlotChannel[3] = @Slot0.VI_38; __SlotChannel[4] = @Slot0.VI_54; }
	}
	__Pin { __Name = D0_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_8; __SlotChannel[2] = @Slot0.VI_24; __SlotChannel[3] = @Slot0.VI_40; __SlotChannel[4] = @Slot0.VI_56; }
	}
	__Pin { __Name = D0_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_10; __SlotChannel[2] = @Slot0.VI_26; __SlotChannel[3] = @Slot0.VI_42; __SlotChannel[4] = @Slot0.VI_58; }
	}
	__Pin { __Name = D0_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_12; __SlotChannel[2] = @Slot0.VI_28; __SlotChannel[3] = @Slot0.VI_44; __SlotChannel[4] = @Slot0.VI_60; }
	}
	__Pin { __Name = D0_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_14; __SlotChannel[2] = @Slot0.VI_30; __SlotChannel[3] = @Slot0.VI_46; __SlotChannel[4] = @Slot0.VI_62; }
	}
	__Pin { __Name = D0_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_16; __SlotChannel[2] = @Slot0.VI_32; __SlotChannel[3] = @Slot0.VI_48; __SlotChannel[4] = @Slot0.VI_64; }
	}

	__Pin { __Name = D1_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_81; __SlotChannel[2] = @Slot0.VI_97; __SlotChannel[3] = @Slot0.VI_113; __SlotChannel[4] = @Slot0.VI_129; }
	}
	__Pin { __Name = D1_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_83; __SlotChannel[2] = @Slot0.VI_99; __SlotChannel[3] = @Slot0.VI_115; __SlotChannel[4] = @Slot0.VI_131; }
	}
	__Pin { __Name = D1_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_85; __SlotChannel[2] = @Slot0.VI_101; __SlotChannel[3] = @Slot0.VI_117; __SlotChannel[4] = @Slot0.VI_133; }
	}
	__Pin { __Name = D1_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_87; __SlotChannel[2] = @Slot0.VI_103; __SlotChannel[3] = @Slot0.VI_119; __SlotChannel[4] = @Slot0.VI_135; }
	}
	__Pin { __Name = D1_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_89; __SlotChannel[2] = @Slot0.VI_105; __SlotChannel[3] = @Slot0.VI_121; __SlotChannel[4] = @Slot0.VI_137; }
	}
	__Pin { __Name = D1_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_91; __SlotChannel[2] = @Slot0.VI_107; __SlotChannel[3] = @Slot0.VI_123; __SlotChannel[4] = @Slot0.VI_139; }
	}
	__Pin { __Name = D1_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_93; __SlotChannel[2] = @Slot0.VI_109; __SlotChannel[3] = @Slot0.VI_125; __SlotChannel[4] = @Slot0.VI_141; }
	}
	__Pin { __Name = D1_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_95; __SlotChannel[2] = @Slot0.VI_111; __SlotChannel[3] = @Slot0.VI_127; __SlotChannel[4] = @Slot0.VI_143; }
	}


 	__Pin { __Name = D1_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_82; __SlotChannel[2] = @Slot0.VI_98; __SlotChannel[3] = @Slot0.VI_114; __SlotChannel[4] = @Slot0.VI_130; }
	}
	__Pin { __Name = D1_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_84; __SlotChannel[2] = @Slot0.VI_100; __SlotChannel[3] = @Slot0.VI_116; __SlotChannel[4] = @Slot0.VI_132; }
	}
	__Pin { __Name = D1_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_86; __SlotChannel[2] = @Slot0.VI_102; __SlotChannel[3] = @Slot0.VI_118; __SlotChannel[4] = @Slot0.VI_134; }
	}
	__Pin { __Name = D1_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_88; __SlotChannel[2] = @Slot0.VI_104; __SlotChannel[3] = @Slot0.VI_120; __SlotChannel[4] = @Slot0.VI_136; }
	}
	__Pin { __Name = D1_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_90; __SlotChannel[2] = @Slot0.VI_106; __SlotChannel[3] = @Slot0.VI_122; __SlotChannel[4] = @Slot0.VI_138; }
	}
	__Pin { __Name = D1_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_92; __SlotChannel[2] = @Slot0.VI_108; __SlotChannel[3] = @Slot0.VI_124; __SlotChannel[4] = @Slot0.VI_140; }
	}
	__Pin { __Name = D1_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_94; __SlotChannel[2] = @Slot0.VI_110; __SlotChannel[3] = @Slot0.VI_126; __SlotChannel[4] = @Slot0.VI_142; }
	}
	__Pin { __Name = D1_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_96; __SlotChannel[2] = @Slot0.VI_112; __SlotChannel[3] = @Slot0.VI_128; __SlotChannel[4] = @Slot0.VI_144; }
	}


	__Pin { __Name = D2_GA00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_161; __SlotChannel[2] = @Slot0.VI_177; __SlotChannel[3] = @Slot0.VI_193; __SlotChannel[4] = @Slot0.VI_209; }
	}
	__Pin { __Name = D2_GA01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_163; __SlotChannel[2] = @Slot0.VI_179; __SlotChannel[3] = @Slot0.VI_195; __SlotChannel[4] = @Slot0.VI_211; }
	}
	__Pin { __Name = D2_GA02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_165; __SlotChannel[2] = @Slot0.VI_181; __SlotChannel[3] = @Slot0.VI_197; __SlotChannel[4] = @Slot0.VI_213; }
	}
	__Pin { __Name = D2_GA03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_167; __SlotChannel[2] = @Slot0.VI_183; __SlotChannel[3] = @Slot0.VI_199; __SlotChannel[4] = @Slot0.VI_215; }
	}
	__Pin { __Name = D2_GA04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_169; __SlotChannel[2] = @Slot0.VI_185; __SlotChannel[3] = @Slot0.VI_201; __SlotChannel[4] = @Slot0.VI_217; }
	}
	__Pin { __Name = D2_GA05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_171; __SlotChannel[2] = @Slot0.VI_187; __SlotChannel[3] = @Slot0.VI_203; __SlotChannel[4] = @Slot0.VI_219; }
	}
	__Pin { __Name = D2_GA06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_173; __SlotChannel[2] = @Slot0.VI_189; __SlotChannel[3] = @Slot0.VI_205; __SlotChannel[4] = @Slot0.VI_221; }
	}
	__Pin { __Name = D2_GA07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_175; __SlotChannel[2] = @Slot0.VI_191; __SlotChannel[3] = @Slot0.VI_207; __SlotChannel[4] = @Slot0.VI_231; }
	}


	__Pin { __Name = D2_GB00; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_162; __SlotChannel[2] = @Slot0.VI_178; __SlotChannel[3] = @Slot0.VI_194; __SlotChannel[4] = @Slot0.VI_210; }
	}
	__Pin { __Name = D2_GB01; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_164; __SlotChannel[2] = @Slot0.VI_180; __SlotChannel[3] = @Slot0.VI_196; __SlotChannel[4] = @Slot0.VI_212; }
	}
	__Pin { __Name = D2_GB02; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_166; __SlotChannel[2] = @Slot0.VI_182; __SlotChannel[3] = @Slot0.VI_198; __SlotChannel[4] = @Slot0.VI_214; }
	}
	__Pin { __Name = D2_GB03; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_168; __SlotChannel[2] = @Slot0.VI_184; __SlotChannel[3] = @Slot0.VI_200; __SlotChannel[4] = @Slot0.VI_216; }
	}
	__Pin { __Name = D2_GB04; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_170; __SlotChannel[2] = @Slot0.VI_186; __SlotChannel[3] = @Slot0.VI_202; __SlotChannel[4] = @Slot0.VI_218; }
	}
	__Pin { __Name = D2_GB05; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_172; __SlotChannel[2] = @Slot0.VI_188; __SlotChannel[3] = @Slot0.VI_204; __SlotChannel[4] = @Slot0.VI_220; }
	}
	__Pin { __Name = D2_GB06; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_174; __SlotChannel[2] = @Slot0.VI_190; __SlotChannel[3] = @Slot0.VI_206; __SlotChannel[4] = @Slot0.VI_222; }
	}
	__Pin { __Name = D2_GB07; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_176; __SlotChannel[2] = @Slot0.VI_192; __SlotChannel[3] = @Slot0.VI_208; __SlotChannel[4] = @Slot0.VI_224; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

//PD3x Time Domain 0 Pin Groups
__PinGroup D0_PDDrivePins {
	__Group = __Expression { __String = "D0_GA00+D0_GA01+D0_GA02+D0_GA03+D0_GA04+D0_GA05+D0_GA06+D0_GA07"; }
}
__PinGroup D0_PDComparePins {
	__Group = __Expression { __String = "D0_GB00+D0_GB01+D0_GB02+D0_GB03+D0_GB04+D0_GB05+D0_GB06+D0_GB07"; }
}
__PinGroup D0_PDPins {
	__Group = __Expression { __String = "D0_PDDrivePins+D0_PDComparePins"; }
}


__PinGroup D0_PatternPins {
	__Group = __Expression { __String = "D0_PDPins"; }
}

__PinGroup D0_AllPins {
	__Group = __Expression { __String = "D0_PatternPins"; }
}

//PD3x Time Domain 1 Pin Groups

__PinGroup D1_PDDrivePins {
	__Group = __Expression { __String = "D1_GA00+D1_GA01+D1_GA02+D1_GA03+D1_GA04+D1_GA05+D1_GA06+D1_GA07"; }
}
__PinGroup D1_PDComparePins {
	__Group = __Expression { __String = "D1_GB00+D1_GB01+D1_GB02+D1_GB03+D1_GB04+D1_GB05+D1_GB06+D1_GB07"; }
}
__PinGroup D1_PatternPins {
	__Group = __Expression { __String = "D1_PDDrivePins+D1_PDComparePins"; }
}
__PinGroup D1_AllPins {
	__Group = __Expression { __String = "D1_PatternPins"; }
}


//PD3x Time Domain 2 Pin Groups

__PinGroup D2_PDDrivePins {
	__Group = __Expression { __String = "D2_GA00+D2_GA01+D2_GA02+D2_GA03+D2_GA04+D2_GA05+D2_GA06+D2_GA07"; }
}
__PinGroup D2_PDComparePins {
	__Group = __Expression { __String = "D2_GB00+D2_GB01+D2_GB02+D2_GB03+D2_GB04+D2_GB05+D2_GB06+D2_GB07"; }
}
__PinGroup D2_PatternPins {
	__Group = __Expression { __String = "D2_PDDrivePins+D2_PDComparePins"; }
}
__PinGroup D2_AllPins {
	__Group = __Expression { __String = "D2_PatternPins"; }
}


__PinGroup PD_Ins {
	__Group = __Expression { __String = "D0_PDDrivePins+D1_PDDrivePins+D2_PDDrivePins"; }
}
__PinGroup PD_Outs {
	__Group = __Expression { __String = "D0_PDComparePins+D1_PDComparePins+D2_PDComparePins"; }
}
__PinGroup PD_AllPins {
	__Group = __Expression { __String = "PD_Ins+PD_Outs"; }
}

__PinGroup AllDrivePins {
	__Group = __Expression { __String = "PD_Ins"; }
}

__PinGroup AllComparePins {
	__Group = __Expression { __String = "PD_Outs"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "PD_AllPins"; }
}





__AliasMap InputMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
    }
}

__AliasMap OutputMap {
    __Group {
        __NumData = 1;
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
    }
}
