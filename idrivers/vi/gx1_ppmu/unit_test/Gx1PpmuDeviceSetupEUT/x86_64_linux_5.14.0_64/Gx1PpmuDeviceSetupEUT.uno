Unison:U1.0:S4.1;

__PinType pwt_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
        Min {
        PinCurrent = __Expression { __String = "-0.05A"; }
        PinVoltage = __Expression { __String = "-1.6V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.05A"; }
        PinVoltage = __Expression { __String = "5.8V"; }
    }
    __Mux = __False;
}

__AdapterBoard my_lb {
	__Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_64; __SlotChannel[3] = @Slot0.DP_128; }
	}
	__Pin { __Name = P001; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_65; __SlotChannel[3] = @Slot0.DP_129; }
	}
	__Pin { __Name = P002; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_66; __SlotChannel[3] = @Slot0.DP_130; }
	}
	__Pin { __Name = P003; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_67; __SlotChannel[3] = @Slot0.DP_131; }
	}
	__Pin { __Name = P004; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_68; __SlotChannel[3] = @Slot0.DP_132; }
	}
	__Pin { __Name = P005; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_69; __SlotChannel[3] = @Slot0.DP_133; }
	}
	__Pin { __Name = P006; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_70; __SlotChannel[3] = @Slot0.DP_134; }
	}
	__Pin { __Name = P007; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_71; __SlotChannel[3] = @Slot0.DP_135; }
	}
	__Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_72; __SlotChannel[3] = @Slot0.DP_136; }
	}
	__Pin { __Name = P009; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_73; __SlotChannel[3] = @Slot0.DP_137; }
	}
	__Pin { __Name = P010; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_74; __SlotChannel[3] = @Slot0.DP_138; }
	}
	__Pin { __Name = P011; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_75; __SlotChannel[3] = @Slot0.DP_139; }
	}
	__Pin { __Name = P012; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_76; __SlotChannel[3] = @Slot0.DP_140; }
	}
	__Pin { __Name = P013; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_77; __SlotChannel[3] = @Slot0.DP_141; }
	}
	__Pin { __Name = P014; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_78; __SlotChannel[3] = @Slot0.DP_142; }
	}
	__Pin { __Name = P015; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_79; __SlotChannel[3] = @Slot0.DP_143; }
	}
	__Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_80; __SlotChannel[3] = @Slot0.DP_144; }
	}
	__Pin { __Name = P017; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_81; __SlotChannel[3] = @Slot0.DP_145; }
	}
	__Pin { __Name = P018; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_82; __SlotChannel[3] = @Slot0.DP_146; }
	}
	__Pin { __Name = P019; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_83; __SlotChannel[3] = @Slot0.DP_147; }
	}
	__Pin { __Name = P020; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_84; __SlotChannel[3] = @Slot0.DP_148; }
	}
	__Pin { __Name = P021; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_85; __SlotChannel[3] = @Slot0.DP_149; }
	}
	__Pin { __Name = P022; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_86; __SlotChannel[3] = @Slot0.DP_150; }
	}
	__Pin { __Name = P023; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_87; __SlotChannel[3] = @Slot0.DP_151; }
	}
	__Pin { __Name = P024; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_88; __SlotChannel[3] = @Slot0.DP_152; }
	}
	__Pin { __Name = P025; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_89; __SlotChannel[3] = @Slot0.DP_153; }
	}
	__Pin { __Name = P026; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_90; __SlotChannel[3] = @Slot0.DP_154; }
	}
	__Pin { __Name = P027; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_91; __SlotChannel[3] = @Slot0.DP_155; }
	}
	__Pin { __Name = P028; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_92; __SlotChannel[3] = @Slot0.DP_156; }
	}
	__Pin { __Name = P029; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_93; __SlotChannel[3] = @Slot0.DP_157; }
	}
	__Pin { __Name = P030; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_94; __SlotChannel[3] = @Slot0.DP_158; }
	}
	__Pin { __Name = P031; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_95; __SlotChannel[3] = @Slot0.DP_159; }
	}
	__Pin { __Name = P032; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_32; __SlotChannel[2] = @Slot0.DP_96; __SlotChannel[3] = @Slot0.DP_160; }
	}
	__Pin { __Name = P033; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_33; __SlotChannel[2] = @Slot0.DP_97; __SlotChannel[3] = @Slot0.DP_161; }
	}
	__Pin { __Name = P034; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_34; __SlotChannel[2] = @Slot0.DP_98; __SlotChannel[3] = @Slot0.DP_162; }
	}
	__Pin { __Name = P035; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_35; __SlotChannel[2] = @Slot0.DP_99; __SlotChannel[3] = @Slot0.DP_163; }
	}
	__Pin { __Name = P036; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_36; __SlotChannel[2] = @Slot0.DP_100; __SlotChannel[3] = @Slot0.DP_164; }
	}
	__Pin { __Name = P037; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_37; __SlotChannel[2] = @Slot0.DP_101; __SlotChannel[3] = @Slot0.DP_165; }
	}
	__Pin { __Name = P038; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_38; __SlotChannel[2] = @Slot0.DP_102; __SlotChannel[3] = @Slot0.DP_166; }
	}
	__Pin { __Name = P039; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_39; __SlotChannel[2] = @Slot0.DP_103; __SlotChannel[3] = @Slot0.DP_167; }
	}
	__Pin { __Name = P040; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_40; __SlotChannel[2] = @Slot0.DP_104; __SlotChannel[3] = @Slot0.DP_168; }
	}
	__Pin { __Name = P041; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_41; __SlotChannel[2] = @Slot0.DP_105; __SlotChannel[3] = @Slot0.DP_169; }
	}
	__Pin { __Name = P042; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_42; __SlotChannel[2] = @Slot0.DP_106; __SlotChannel[3] = @Slot0.DP_170; }
	}
	__Pin { __Name = P043; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_43; __SlotChannel[2] = @Slot0.DP_107; __SlotChannel[3] = @Slot0.DP_171; }
	}
	__Pin { __Name = P044; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_44; __SlotChannel[2] = @Slot0.DP_108; __SlotChannel[3] = @Slot0.DP_172; }
	}
	__Pin { __Name = P045; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_45; __SlotChannel[2] = @Slot0.DP_109; __SlotChannel[3] = @Slot0.DP_173; }
	}
	__Pin { __Name = P046; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_46; __SlotChannel[2] = @Slot0.DP_110; __SlotChannel[3] = @Slot0.DP_174; }
	}
	__Pin { __Name = P047; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_47; __SlotChannel[2] = @Slot0.DP_111; __SlotChannel[3] = @Slot0.DP_175; }
	}
	__Pin { __Name = P048; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_48; __SlotChannel[2] = @Slot0.DP_112; __SlotChannel[3] = @Slot0.DP_176; }
	}
	__Pin { __Name = P049; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_49; __SlotChannel[2] = @Slot0.DP_113; __SlotChannel[3] = @Slot0.DP_177; }
	}
	__Pin { __Name = P050; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_50; __SlotChannel[2] = @Slot0.DP_114; __SlotChannel[3] = @Slot0.DP_178; }
	}
	__Pin { __Name = P051; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_51; __SlotChannel[2] = @Slot0.DP_115; __SlotChannel[3] = @Slot0.DP_179; }
	}
	__Pin { __Name = P052; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_52; __SlotChannel[2] = @Slot0.DP_116; __SlotChannel[3] = @Slot0.DP_180; }
	}
	__Pin { __Name = P053; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_53; __SlotChannel[2] = @Slot0.DP_117; __SlotChannel[3] = @Slot0.DP_181; }
	}
	__Pin { __Name = P054; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_54; __SlotChannel[2] = @Slot0.DP_118; __SlotChannel[3] = @Slot0.DP_182; }
	}
	__Pin { __Name = P055; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_55; __SlotChannel[2] = @Slot0.DP_119; __SlotChannel[3] = @Slot0.DP_183; }
	}
	__Pin { __Name = P056; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_56; __SlotChannel[2] = @Slot0.DP_120; __SlotChannel[3] = @Slot0.DP_184; }
	}
	__Pin { __Name = P057; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_57; __SlotChannel[2] = @Slot0.DP_121; __SlotChannel[3] = @Slot0.DP_185; }
	}
	__Pin { __Name = P058; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_58; __SlotChannel[2] = @Slot0.DP_122; __SlotChannel[3] = @Slot0.DP_186; }
	}
	__Pin { __Name = P059; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_59; __SlotChannel[2] = @Slot0.DP_123; __SlotChannel[3] = @Slot0.DP_187; }
	}
	__Pin { __Name = P060; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_60; __SlotChannel[2] = @Slot0.DP_124; __SlotChannel[3] = @Slot0.DP_188; }
	}
	__Pin { __Name = P061; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_61; __SlotChannel[2] = @Slot0.DP_125; __SlotChannel[3] = @Slot0.DP_189; }
	}
	__Pin { __Name = P062; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_62; __SlotChannel[2] = @Slot0.DP_126; __SlotChannel[3] = @Slot0.DP_190; }
	}
	__Pin { __Name = P063; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_63; __SlotChannel[2] = @Slot0.DP_127; __SlotChannel[3] = @Slot0.DP_191; }
	}
	__MaxSite = 3;
	__SyncToConfig = __True;
}

__PinGroup PMUOdPins {
	__Group = __Expression { __String = "P001+P003+P005+P007+P009+P011+P013+P015"; }
}

__PinGroup PMUEvPins {
	__Group = __Expression { __String = "P000+P002+P004+P006+P008+P010+P012+P014"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007+P008+P009+P010+P011+P012+P013+P014+P015+P016+P017+P018+P019+P020+P021+P022+P023+P024+P025+P026+P027+P028+P029+P030+P031+P032+P033+P034+P035+P036+P037+P038+P039+P040+P041+P042+P043+P044+P045+P046+P047+P048+P049+P050+P051+P052+P053+P054+P055+P056+P057+P058+P059+P060+P061+P062+P063"; }
}

__PinGroup AllOddPins {
	__Group = __Expression { __String = "P001+P003+P005+P007+P009+P011+P013+P015+P017+P019+P021+P023+P025+P027+P029+P031+P033+P035+P037+P039+P041+P043+P045+P047+P049+P051+P053+P055+P057+P059+P061+P063"; }
}

__PinGroup AllEvenPins {
	__Group = __Expression { __String = "P000+P002+P004+P006+P008+P010+P012+P014+P016+P018+P020+P022+P024+P026+P028+P030+P032+P034+P036+P038+P040+P042+P044+P046+P048+P050+P052+P054+P056+P058+P060+P062"; }
}

__Levels lvl_gx1_vi {
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Title = VI_Level;
        __Group = __Expression { __String = "pinGroupRng1"; }
        __ForceValue = __Expression { __String = "5.0V"; }
        __ForceRange = __Expression { __String = "5.5V"; }
        __MeasureRange = __Expression { __String = "200uA"; }
        __LowClamp = __Expression { __String = "-20mA"; }
        __HighClamp = __Expression { __String = "30mA"; }
        Delay = __Expression { __String = "14ms"; }
    }
}


__PinGroup pinGroupOdd
{
  __Group = __Expression { __String = "pin1+pin3"; }
}

__PinGroup pinGroupEven
{
  __Group = __Expression { __String = "pin2+pin4"; }
}

__SyncTable SyncTable1 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "mixPin"; }
    __DestinationPins = __Expression { __String = "viPin1"; }
  }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
