Unison:SyntaxRevision6.310000;


__PinType Signal_Type {
    __Type = DigitalPin;
    __Direction = Bidirect;
    __Termination = NoTermination;
}


__PinType Supply_Type {
    __Type = VIPin;
    __ControlFlags ReloadAtStart = __True;
    Min {
        PinCurrent = __Expression { __String = "-200mA"; }
        PinVoltage = __Expression { __String = "-7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "200mA"; }
        PinVoltage = __Expression { __String = "7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
}

__PinType SupplySingle_Type {
    __Type = VIPin;
    __ControlFlags ReloadAtStart = __True;
    Min {
        PinCurrent = __Expression { __String = "-200mA"; }
        PinVoltage = __Expression { __String = "-7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "200mA"; }
        PinVoltage = __Expression { __String = "7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
}
__PinType Supply2Ganged_Type {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    __ControlFlags ReloadAtStart = __True;
    Min {
        PinCurrent = __Expression { __String = "-400mA"; }
        PinVoltage = __Expression { __String = "-7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "400mA"; }
        PinVoltage = __Expression { __String = "7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
}
__PinType Supply4Ganged_Type {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    __ControlFlags ReloadAtStart = __True;
    Min {
        PinCurrent = __Expression { __String = "-800mA"; }
        PinVoltage = __Expression { __String = "-7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "800mA"; }
        PinVoltage = __Expression { __String = "7V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
}






__PinType UtilityPower_Type {
    __Comment = " PBRLVCC, PBVCC ";
    __Type = ResourcePin;
}


__PinType UtilityBit_Type {
    __Comment = " CW, Load ";
    __Type = CBitPin;
}


__AdapterBoard T4 {
	__Pin { __Name = ENTEST; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 381; __TesterChannel[2] = 378; }
	}
	__Pin { __Name = TSTSEL; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 383; __TesterChannel[2] = 380; }
	}
	__Pin { __Name = DBGEN; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 310; __TesterChannel[2] = 307; }
	}
	__Pin { __Name = TST4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 363; __TesterChannel[2] = 360; }
	}
	__Pin { __Name = TST3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 376; __TesterChannel[2] = 373; }
	}
	__Pin { __Name = TST2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 375; __TesterChannel[2] = 372; }
	}
	__Pin { __Name = TST1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 365; __TesterChannel[2] = 362; }
	}
	__Pin { __Name = TST0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 364; __TesterChannel[2] = 361; }
	}
	__Pin { __Name = SWCLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 304; __TesterChannel[2] = 301; }
	}
	__Pin { __Name = SWDIO; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 303; __TesterChannel[2] = 300; }
	}
	__Pin { __Name = CN_WPZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 335; __TesterChannel[2] = 331; }
	}
	__Pin { __Name = CN_RBZ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 327; __TesterChannel[2] = 332; }
	}
	__Pin { __Name = CN_ALE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 333; __TesterChannel[2] = 542; }
	}
	__Pin { __Name = CN_CLE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 334; __TesterChannel[2] = 330; }
	}
	__Pin { __Name = CLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 502; __TesterChannel[2] = 499; }
	}
	__Pin { __Name = RCLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 520; __TesterChannel[2] = 517; }
	}
	__Pin { __Name = CMD; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 322; __TesterChannel[2] = 318; }
	}
	__Pin { __Name = DAT7; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 321; __TesterChannel[2] = 326; }
	}
	__Pin { __Name = DAT6; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 305; __TesterChannel[2] = 302; }
	}
	__Pin { __Name = DAT5; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 519; __TesterChannel[2] = 516; }
	}
	__Pin { __Name = DAT4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 351; __TesterChannel[2] = 512; }
	}
	__Pin { __Name = DAT3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 311; __TesterChannel[2] = 308; }
	}
	__Pin { __Name = DAT2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 329; __TesterChannel[2] = 325; }
	}
	__Pin { __Name = DAT1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 382; __TesterChannel[2] = 379; }
	}
	__Pin { __Name = DAT0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 328; __TesterChannel[2] = 324; }
	}
	__Pin { __Name = H_ZQ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 358; __TesterChannel[2] = 355; }
	}
	__Pin { __Name = H_ZQ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 377; __TesterChannel[2] = 374; }
	}
	__Pin { __Name = LKRST; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 357; __TesterChannel[2] = 354; }
	}
	__Pin { __Name = IO7; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 537; __TesterChannel[2] = 534; }
	}
	__Pin { __Name = IO6; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 345; __TesterChannel[2] = 342; }
	}
	__Pin { __Name = IO5; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 347; __TesterChannel[2] = 344; }
	}
	__Pin { __Name = IO4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 346; __TesterChannel[2] = 343; }
	}
	__Pin { __Name = IO3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 527; __TesterChannel[2] = 524; }
	}
	__Pin { __Name = IO2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 526; __TesterChannel[2] = 523; }
	}
	__Pin { __Name = IO1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 525; __TesterChannel[2] = 522; }
	}
	__Pin { __Name = IO0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 538; __TesterChannel[2] = 535; }
	}
	__Pin { __Name = WEZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 339; __TesterChannel[2] = 336; }
	}
	__Pin { __Name = DQS; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 539; __TesterChannel[2] = 536; }
	}
	__Pin { __Name = DQSZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 497; __TesterChannel[2] = 494; }
	}
	__Pin { __Name = REZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 533; __TesterChannel[2] = 530; }
	}
	__Pin { __Name = RE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 496; __TesterChannel[2] = 493; }
	}
	__Pin { __Name = F_ZQ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 495; __TesterChannel[2] = 492; }
	}
	__Pin { __Name = F_ZQ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 503; __TesterChannel[2] = 500; }
	}
	__Pin { __Name = ALE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 340; __TesterChannel[2] = 337; }
	}
	__Pin { __Name = CLE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 341; __TesterChannel[2] = 338; }
	}
	__Pin { __Name = WPZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 501; __TesterChannel[2] = 498; }
	}
	__Pin { __Name = CEZ3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 521; __TesterChannel[2] = 518; }
	}
	__Pin { __Name = CEZ2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 513; __TesterChannel[2] = 510; }
	}
	__Pin { __Name = CEZ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 514; __TesterChannel[2] = 511; }
	}
	__Pin { __Name = CEZ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 531; __TesterChannel[2] = 528; }
	}
	__Pin { __Name = RBZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 532; __TesterChannel[2] = 529; }
	}
	__Pin { __Name = IOP; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 359; __TesterChannel[2] = 356; }
	}
	__Pin { __Name = CPDREG; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 309; __TesterChannel[2] = 306; }
	}
	__Pin { __Name = VNAND; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 555; __TesterChannel[2] = 559; }
	}
	__Pin { __Name = SYNC_TRIGGER; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = 289; __TesterChannel[2] = 289; }
	}
	__Pin { __Name = VDDC1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 552; __TesterChannel[2] = 556; }
	}
	__Pin { __Name = VDDC2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 553; __TesterChannel[2] = 557; }
	}
	__Pin { __Name = VDDC3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 554; __TesterChannel[2] = 558; }
	}
	__Pin { __Name = VS1; __XCoord = (0,0); __Shape = 0; __PinType = Supply4Ganged_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI505; __TesterChannel[2] = HDVI573; }
	}
	__Pin { __Name = VS2; __XCoord = (0,0); __Shape = 0; __PinType = Supply2Ganged_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI509; __TesterChannel[2] = HDVI569; }
	}
	__Pin { __Name = VS3; __XCoord = (0,0); __Shape = 0; __PinType = SupplySingle_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI513; __TesterChannel[2] = HDVI567; }
	}
	__Pin { __Name = VS4; __XCoord = (0,0); __Shape = 0; __PinType = SupplySingle_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI515; __TesterChannel[2] = HDVI565; }
	}
	__Pin { __Name = RL1; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT2; __TesterChannel[2] = SDUCBIT2; }
	}
	__Pin { __Name = RL2; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT3; __TesterChannel[2] = SDUCBIT3; }
	}
	__Pin { __Name = RL3; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT4; __TesterChannel[2] = SDUCBIT4; }
	}
	__Pin { __Name = RL4; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT5; __TesterChannel[2] = SDUCBIT5; }
	}
	__Pin { __Name = RL5; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT6; __TesterChannel[2] = SDUCBIT6; }
	}
	__Pin { __Name = RL6; __Comment = ""; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT7; __TesterChannel[2] = SDUCBIT7; }
	}
	__Pin { __Name = PBRLVCC; __XCoord = (0,0); __Shape = 0; __PinType = UtilityPower_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUR5V1; __TesterChannel[2] = SDUR5V1; }
	}
	__MaxSite = 2;
}



__AdapterBoard T4_26Sites {
	__Pin { __Name = ENTEST; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1757; __TesterChannel[2] = 1775; __TesterChannel[3] = 1773; __TesterChannel[4] = 1771; __TesterChannel[5] = 1769; __TesterChannel[6] = 1758; __TesterChannel[7] = 1760; __TesterChannel[8] = 1194; __TesterChannel[9] = 1196; __TesterChannel[10] = 1198; __TesterChannel[11] = 1226; __TesterChannel[12] = 1228; __TesterChannel[13] = 1230; __TesterChannel[14] = 821; __TesterChannel[15] = 823; __TesterChannel[16] = 825; __TesterChannel[17] = 827; __TesterChannel[18] = 650; __TesterChannel[19] = 652; __TesterChannel[20] = 654; __TesterChannel[21] = 635; __TesterChannel[22] = 232; __TesterChannel[23] = 271; __TesterChannel[24] = 269; __TesterChannel[25] = 267; __TesterChannel[26] = 265; }
	}
	__Pin { __Name = TSTSEL; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1551; __TesterChannel[2] = 1549; __TesterChannel[3] = 1786; __TesterChannel[4] = 1784; __TesterChannel[5] = 1782; __TesterChannel[6] = 1817; __TesterChannel[7] = 1816; __TesterChannel[8] = 1424; __TesterChannel[9] = 1426; __TesterChannel[10] = 1428; __TesterChannel[11] = 1410; __TesterChannel[12] = 1412; __TesterChannel[13] = 1414; __TesterChannel[14] = 808; __TesterChannel[15] = 810; __TesterChannel[16] = 812; __TesterChannel[17] = 814; __TesterChannel[18] = 796; __TesterChannel[19] = 841; __TesterChannel[20] = 287; __TesterChannel[21] = 285; __TesterChannel[22] = 283; __TesterChannel[23] = 281; __TesterChannel[24] = 239; __TesterChannel[25] = 237; __TesterChannel[26] = 236; }
	}
	__Pin { __Name = DBGEN; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1754; __TesterChannel[2] = 1761; __TesterChannel[3] = 1763; __TesterChannel[4] = 1753; __TesterChannel[5] = 1751; __TesterChannel[6] = 1749; __TesterChannel[7] = 1748; __TesterChannel[8] = 1153; __TesterChannel[9] = 1155; __TesterChannel[10] = 1157; __TesterChannel[11] = 1205; __TesterChannel[12] = 1207; __TesterChannel[13] = 1209; __TesterChannel[14] = 619; __TesterChannel[15] = 621; __TesterChannel[16] = 623; __TesterChannel[17] = 609; __TesterChannel[18] = 611; __TesterChannel[19] = 613; __TesterChannel[20] = 250; __TesterChannel[21] = 249; __TesterChannel[22] = 247; __TesterChannel[23] = 245; __TesterChannel[24] = 214; __TesterChannel[25] = 216; __TesterChannel[26] = 218; }
	}
	__Pin { __Name = TST4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1736; __TesterChannel[2] = 1738; __TesterChannel[3] = 1740; __TesterChannel[4] = 1742; __TesterChannel[5] = 1590; __TesterChannel[6] = 1592; __TesterChannel[7] = 1408; __TesterChannel[8] = 1390; __TesterChannel[9] = 1398; __TesterChannel[10] = 1172; __TesterChannel[11] = 1174; __TesterChannel[12] = 1176; __TesterChannel[13] = 1178; __TesterChannel[14] = 774; __TesterChannel[15] = 776; __TesterChannel[16] = 778; __TesterChannel[17] = 780; __TesterChannel[18] = 782; __TesterChannel[19] = 630; __TesterChannel[20] = 467; __TesterChannel[21] = 469; __TesterChannel[22] = 471; __TesterChannel[23] = 417; __TesterChannel[24] = 419; __TesterChannel[25] = 421; __TesterChannel[26] = 423; }
	}
	__Pin { __Name = TST3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1756; __TesterChannel[2] = 1774; __TesterChannel[3] = 1772; __TesterChannel[4] = 1770; __TesterChannel[5] = 1768; __TesterChannel[6] = 1759; __TesterChannel[7] = 1193; __TesterChannel[8] = 1195; __TesterChannel[9] = 1197; __TesterChannel[10] = 1199; __TesterChannel[11] = 1227; __TesterChannel[12] = 1229; __TesterChannel[13] = 1231; __TesterChannel[14] = 822; __TesterChannel[15] = 824; __TesterChannel[16] = 826; __TesterChannel[17] = 649; __TesterChannel[18] = 651; __TesterChannel[19] = 653; __TesterChannel[20] = 615; __TesterChannel[21] = 402; __TesterChannel[22] = 233; __TesterChannel[23] = 270; __TesterChannel[24] = 268; __TesterChannel[25] = 266; __TesterChannel[26] = 234; }
	}
	__Pin { __Name = TST2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1577; __TesterChannel[2] = 1579; __TesterChannel[3] = 1581; __TesterChannel[4] = 1583; __TesterChannel[5] = 1610; __TesterChannel[6] = 1553; __TesterChannel[7] = 1555; __TesterChannel[8] = 1392; __TesterChannel[9] = 1394; __TesterChannel[10] = 1416; __TesterChannel[11] = 1418; __TesterChannel[12] = 1420; __TesterChannel[13] = 1422; __TesterChannel[14] = 788; __TesterChannel[15] = 790; __TesterChannel[16] = 792; __TesterChannel[17] = 794; __TesterChannel[18] = 591; __TesterChannel[19] = 593; __TesterChannel[20] = 595; __TesterChannel[21] = 425; __TesterChannel[22] = 427; __TesterChannel[23] = 429; __TesterChannel[24] = 431; __TesterChannel[25] = 453; __TesterChannel[26] = 455; }
	}
	__Pin { __Name = TST1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1578; __TesterChannel[2] = 1580; __TesterChannel[3] = 1582; __TesterChannel[4] = 1609; __TesterChannel[5] = 1611; __TesterChannel[6] = 1554; __TesterChannel[7] = 1391; __TesterChannel[8] = 1393; __TesterChannel[9] = 1395; __TesterChannel[10] = 1417; __TesterChannel[11] = 1419; __TesterChannel[12] = 1421; __TesterChannel[13] = 1423; __TesterChannel[14] = 789; __TesterChannel[15] = 791; __TesterChannel[16] = 793; __TesterChannel[17] = 795; __TesterChannel[18] = 592; __TesterChannel[19] = 594; __TesterChannel[20] = 424; __TesterChannel[21] = 426; __TesterChannel[22] = 428; __TesterChannel[23] = 430; __TesterChannel[24] = 432; __TesterChannel[25] = 454; __TesterChannel[26] = 456; }
	}
	__Pin { __Name = TST0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1755; __TesterChannel[2] = 1762; __TesterChannel[3] = 1764; __TesterChannel[4] = 1576; __TesterChannel[5] = 1752; __TesterChannel[6] = 1750; __TesterChannel[7] = 1152; __TesterChannel[8] = 1154; __TesterChannel[9] = 1156; __TesterChannel[10] = 1158; __TesterChannel[11] = 1206; __TesterChannel[12] = 1208; __TesterChannel[13] = 1210; __TesterChannel[14] = 620; __TesterChannel[15] = 622; __TesterChannel[16] = 629; __TesterChannel[17] = 610; __TesterChannel[18] = 612; __TesterChannel[19] = 614; __TesterChannel[20] = 634; __TesterChannel[21] = 248; __TesterChannel[22] = 246; __TesterChannel[23] = 212; __TesterChannel[24] = 213; __TesterChannel[25] = 215; __TesterChannel[26] = 217; }
	}
	__Pin { __Name = SWCLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1446; __TesterChannel[2] = 1444; __TesterChannel[3] = 1442; __TesterChannel[4] = 1440; __TesterChannel[5] = 1460; __TesterChannel[6] = 1252; __TesterChannel[7] = 1250; __TesterChannel[8] = 1248; __TesterChannel[9] = 1071; __TesterChannel[10] = 1069; __TesterChannel[11] = 1067; __TesterChannel[12] = 1065; __TesterChannel[13] = 1063; __TesterChannel[14] = 864; __TesterChannel[15] = 676; __TesterChannel[16] = 674; __TesterChannel[17] = 672; __TesterChannel[18] = 292; __TesterChannel[19] = 290; __TesterChannel[20] = 288; __TesterChannel[21] = 111; __TesterChannel[22] = 109; __TesterChannel[23] = 107; __TesterChannel[24] = 105; __TesterChannel[25] = 103; __TesterChannel[26] = 101; }
	}
	__Pin { __Name = SWDIO; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1570; __TesterChannel[2] = 1572; __TesterChannel[3] = 1574; __TesterChannel[4] = 1595; __TesterChannel[5] = 1385; __TesterChannel[6] = 1387; __TesterChannel[7] = 1377; __TesterChannel[8] = 1358; __TesterChannel[9] = 1379; __TesterChannel[10] = 1380; __TesterChannel[11] = 1381; __TesterChannel[12] = 1382; __TesterChannel[13] = 1383; __TesterChannel[14] = 799; __TesterChannel[15] = 801; __TesterChannel[16] = 803; __TesterChannel[17] = 805; __TesterChannel[18] = 807; __TesterChannel[19] = 617; __TesterChannel[20] = 451; __TesterChannel[21] = 398; __TesterChannel[22] = 400; __TesterChannel[23] = 192; __TesterChannel[24] = 194; __TesterChannel[25] = 196; __TesterChannel[26] = 197; }
	}
	__Pin { __Name = CN_WPZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1536; __TesterChannel[2] = 1537; __TesterChannel[3] = 1538; __TesterChannel[4] = 1539; __TesterChannel[5] = 1540; __TesterChannel[6] = 1541; __TesterChannel[7] = 1542; __TesterChannel[8] = 1543; __TesterChannel[9] = 1544; __TesterChannel[10] = 1545; __TesterChannel[11] = 1546; __TesterChannel[12] = 1547; __TesterChannel[13] = 1548; __TesterChannel[14] = 596; __TesterChannel[15] = 597; __TesterChannel[16] = 598; __TesterChannel[17] = 599; __TesterChannel[18] = 600; __TesterChannel[19] = 601; __TesterChannel[20] = 602; __TesterChannel[21] = 603; __TesterChannel[22] = 604; __TesterChannel[23] = 605; __TesterChannel[24] = 606; __TesterChannel[25] = 607; __TesterChannel[26] = 608; }
	}
	__Pin { __Name = CN_RBZ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1459; __TesterChannel[2] = 1458; __TesterChannel[3] = 1457; __TesterChannel[4] = 1456; __TesterChannel[5] = 1455; __TesterChannel[6] = 1454; __TesterChannel[7] = 1453; __TesterChannel[8] = 1452; __TesterChannel[9] = 1451; __TesterChannel[10] = 1450; __TesterChannel[11] = 1449; __TesterChannel[12] = 1448; __TesterChannel[13] = 1447; __TesterChannel[14] = 711; __TesterChannel[15] = 710; __TesterChannel[16] = 709; __TesterChannel[17] = 708; __TesterChannel[18] = 707; __TesterChannel[19] = 706; __TesterChannel[20] = 705; __TesterChannel[21] = 704; __TesterChannel[22] = 703; __TesterChannel[23] = 702; __TesterChannel[24] = 701; __TesterChannel[25] = 700; __TesterChannel[26] = 699; }
	}
	__Pin { __Name = CN_ALE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1729; __TesterChannel[2] = 1404; __TesterChannel[3] = 1074; __TesterChannel[4] = 1731; __TesterChannel[5] = 1406; __TesterChannel[6] = 1072; __TesterChannel[7] = 1743; __TesterChannel[8] = 1400; __TesterChannel[9] = 1058; __TesterChannel[10] = 1745; __TesterChannel[11] = 1402; __TesterChannel[12] = 1056; __TesterChannel[13] = 1747; __TesterChannel[14] = 444; __TesterChannel[15] = 114; __TesterChannel[16] = 770; __TesterChannel[17] = 446; __TesterChannel[18] = 112; __TesterChannel[19] = 772; __TesterChannel[20] = 448; __TesterChannel[21] = 98; __TesterChannel[22] = 785; __TesterChannel[23] = 440; __TesterChannel[24] = 96; __TesterChannel[25] = 787; __TesterChannel[26] = 442; }
	}
	__Pin { __Name = CN_CLE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1843; __TesterChannel[2] = 1842; __TesterChannel[3] = 1841; __TesterChannel[4] = 1840; __TesterChannel[5] = 1839; __TesterChannel[6] = 1838; __TesterChannel[7] = 1837; __TesterChannel[8] = 1836; __TesterChannel[9] = 1835; __TesterChannel[10] = 1834; __TesterChannel[11] = 1833; __TesterChannel[12] = 1832; __TesterChannel[13] = 1831; __TesterChannel[14] = 883; __TesterChannel[15] = 882; __TesterChannel[16] = 881; __TesterChannel[17] = 880; __TesterChannel[18] = 879; __TesterChannel[19] = 878; __TesterChannel[20] = 877; __TesterChannel[21] = 876; __TesterChannel[22] = 875; __TesterChannel[23] = 874; __TesterChannel[24] = 873; __TesterChannel[25] = 872; __TesterChannel[26] = 871; }
	}
	__Pin { __Name = CLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1445; __TesterChannel[2] = 1443; __TesterChannel[3] = 1441; __TesterChannel[4] = 1480; __TesterChannel[5] = 1253; __TesterChannel[6] = 1251; __TesterChannel[7] = 1249; __TesterChannel[8] = 1070; __TesterChannel[9] = 1068; __TesterChannel[10] = 1066; __TesterChannel[11] = 1064; __TesterChannel[12] = 1062; __TesterChannel[13] = 1076; __TesterChannel[14] = 865; __TesterChannel[15] = 675; __TesterChannel[16] = 673; __TesterChannel[17] = 692; __TesterChannel[18] = 293; __TesterChannel[19] = 291; __TesterChannel[20] = 289; __TesterChannel[21] = 110; __TesterChannel[22] = 108; __TesterChannel[23] = 106; __TesterChannel[24] = 104; __TesterChannel[25] = 102; __TesterChannel[26] = 116; }
	}
	__Pin { __Name = RCLK; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1344; __TesterChannel[2] = 1345; __TesterChannel[3] = 1346; __TesterChannel[4] = 1347; __TesterChannel[5] = 1348; __TesterChannel[6] = 1349; __TesterChannel[7] = 1350; __TesterChannel[8] = 1351; __TesterChannel[9] = 1352; __TesterChannel[10] = 1353; __TesterChannel[11] = 1354; __TesterChannel[12] = 1355; __TesterChannel[13] = 1356; __TesterChannel[14] = 384; __TesterChannel[15] = 385; __TesterChannel[16] = 386; __TesterChannel[17] = 387; __TesterChannel[18] = 388; __TesterChannel[19] = 389; __TesterChannel[20] = 390; __TesterChannel[21] = 391; __TesterChannel[22] = 392; __TesterChannel[23] = 393; __TesterChannel[24] = 394; __TesterChannel[25] = 395; __TesterChannel[26] = 396; }
	}
	__Pin { __Name = CMD; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1556; __TesterChannel[2] = 1557; __TesterChannel[3] = 1558; __TesterChannel[4] = 1559; __TesterChannel[5] = 1560; __TesterChannel[6] = 1561; __TesterChannel[7] = 1562; __TesterChannel[8] = 1563; __TesterChannel[9] = 1564; __TesterChannel[10] = 1565; __TesterChannel[11] = 1566; __TesterChannel[12] = 1567; __TesterChannel[13] = 1568; __TesterChannel[14] = 576; __TesterChannel[15] = 577; __TesterChannel[16] = 578; __TesterChannel[17] = 579; __TesterChannel[18] = 580; __TesterChannel[19] = 581; __TesterChannel[20] = 582; __TesterChannel[21] = 583; __TesterChannel[22] = 584; __TesterChannel[23] = 585; __TesterChannel[24] = 586; __TesterChannel[25] = 587; __TesterChannel[26] = 588; }
	}
	__Pin { __Name = DAT7; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1479; __TesterChannel[2] = 1478; __TesterChannel[3] = 1477; __TesterChannel[4] = 1476; __TesterChannel[5] = 1475; __TesterChannel[6] = 1474; __TesterChannel[7] = 1473; __TesterChannel[8] = 1472; __TesterChannel[9] = 1471; __TesterChannel[10] = 1470; __TesterChannel[11] = 1469; __TesterChannel[12] = 1468; __TesterChannel[13] = 1467; __TesterChannel[14] = 691; __TesterChannel[15] = 690; __TesterChannel[16] = 689; __TesterChannel[17] = 688; __TesterChannel[18] = 687; __TesterChannel[19] = 686; __TesterChannel[20] = 685; __TesterChannel[21] = 684; __TesterChannel[22] = 683; __TesterChannel[23] = 682; __TesterChannel[24] = 681; __TesterChannel[25] = 680; __TesterChannel[26] = 679; }
	}
	__Pin { __Name = DAT6; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1364; __TesterChannel[2] = 1365; __TesterChannel[3] = 1366; __TesterChannel[4] = 1367; __TesterChannel[5] = 1368; __TesterChannel[6] = 1369; __TesterChannel[7] = 1370; __TesterChannel[8] = 1371; __TesterChannel[9] = 1372; __TesterChannel[10] = 1373; __TesterChannel[11] = 1374; __TesterChannel[12] = 1375; __TesterChannel[13] = 1376; __TesterChannel[14] = 404; __TesterChannel[15] = 405; __TesterChannel[16] = 406; __TesterChannel[17] = 407; __TesterChannel[18] = 408; __TesterChannel[19] = 409; __TesterChannel[20] = 410; __TesterChannel[21] = 411; __TesterChannel[22] = 412; __TesterChannel[23] = 413; __TesterChannel[24] = 414; __TesterChannel[25] = 415; __TesterChannel[26] = 416; }
	}
	__Pin { __Name = DAT5; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1890; __TesterChannel[2] = 1888; __TesterChannel[3] = 1886; __TesterChannel[4] = 1884; __TesterChannel[5] = 1465; __TesterChannel[6] = 1463; __TesterChannel[7] = 1461; __TesterChannel[8] = 1272; __TesterChannel[9] = 1270; __TesterChannel[10] = 1268; __TesterChannel[11] = 1101; __TesterChannel[12] = 1099; __TesterChannel[13] = 1097; __TesterChannel[14] = 930; __TesterChannel[15] = 928; __TesterChannel[16] = 762; __TesterChannel[17] = 760; __TesterChannel[18] = 737; __TesterChannel[19] = 735; __TesterChannel[20] = 733; __TesterChannel[21] = 350; __TesterChannel[22] = 348; __TesterChannel[23] = 174; __TesterChannel[24] = 172; __TesterChannel[25] = 170; __TesterChannel[26] = 127; }
	}
	__Pin { __Name = DAT4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1733; __TesterChannel[2] = 1919; __TesterChannel[3] = 1624; __TesterChannel[4] = 1535; __TesterChannel[5] = 1357; __TesterChannel[6] = 1254; __TesterChannel[7] = 1211; __TesterChannel[8] = 1060; __TesterChannel[9] = 1734; __TesterChannel[10] = 1918; __TesterChannel[11] = 1625; __TesterChannel[12] = 1534; __TesterChannel[13] = 1396; __TesterChannel[14] = 768; __TesterChannel[15] = 959; __TesterChannel[16] = 589; __TesterChannel[17] = 678; __TesterChannel[18] = 397; __TesterChannel[19] = 294; __TesterChannel[20] = 251; __TesterChannel[21] = 100; __TesterChannel[22] = 847; __TesterChannel[23] = 870; __TesterChannel[24] = 590; __TesterChannel[25] = 677; __TesterChannel[26] = 403; }
	}
	__Pin { __Name = DAT3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1909; __TesterChannel[2] = 1908; __TesterChannel[3] = 1907; __TesterChannel[4] = 1906; __TesterChannel[5] = 1905; __TesterChannel[6] = 1904; __TesterChannel[7] = 1095; __TesterChannel[8] = 1094; __TesterChannel[9] = 1093; __TesterChannel[10] = 1092; __TesterChannel[11] = 1091; __TesterChannel[12] = 1090; __TesterChannel[13] = 1089; __TesterChannel[14] = 909; __TesterChannel[15] = 908; __TesterChannel[16] = 907; __TesterChannel[17] = 906; __TesterChannel[18] = 905; __TesterChannel[19] = 904; __TesterChannel[20] = 719; __TesterChannel[21] = 718; __TesterChannel[22] = 717; __TesterChannel[23] = 716; __TesterChannel[24] = 715; __TesterChannel[25] = 714; __TesterChannel[26] = 713; }
	}
	__Pin { __Name = DAT2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1728; __TesterChannel[2] = 1405; __TesterChannel[3] = 1075; __TesterChannel[4] = 1730; __TesterChannel[5] = 1407; __TesterChannel[6] = 1073; __TesterChannel[7] = 1732; __TesterChannel[8] = 1401; __TesterChannel[9] = 1059; __TesterChannel[10] = 1744; __TesterChannel[11] = 1403; __TesterChannel[12] = 1057; __TesterChannel[13] = 1746; __TesterChannel[14] = 445; __TesterChannel[15] = 115; __TesterChannel[16] = 769; __TesterChannel[17] = 447; __TesterChannel[18] = 113; __TesterChannel[19] = 771; __TesterChannel[20] = 439; __TesterChannel[21] = 99; __TesterChannel[22] = 784; __TesterChannel[23] = 441; __TesterChannel[24] = 97; __TesterChannel[25] = 786; __TesterChannel[26] = 443; }
	}
	__Pin { __Name = DAT1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1569; __TesterChannel[2] = 1571; __TesterChannel[3] = 1573; __TesterChannel[4] = 1575; __TesterChannel[5] = 1384; __TesterChannel[6] = 1386; __TesterChannel[7] = 1388; __TesterChannel[8] = 1378; __TesterChannel[9] = 1359; __TesterChannel[10] = 1360; __TesterChannel[11] = 1361; __TesterChannel[12] = 1362; __TesterChannel[13] = 1363; __TesterChannel[14] = 798; __TesterChannel[15] = 800; __TesterChannel[16] = 802; __TesterChannel[17] = 804; __TesterChannel[18] = 806; __TesterChannel[19] = 616; __TesterChannel[20] = 618; __TesterChannel[21] = 452; __TesterChannel[22] = 399; __TesterChannel[23] = 401; __TesterChannel[24] = 193; __TesterChannel[25] = 195; __TesterChannel[26] = 198; }
	}
	__Pin { __Name = DAT0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1863; __TesterChannel[2] = 1862; __TesterChannel[3] = 1861; __TesterChannel[4] = 1860; __TesterChannel[5] = 1859; __TesterChannel[6] = 1858; __TesterChannel[7] = 1857; __TesterChannel[8] = 1856; __TesterChannel[9] = 1855; __TesterChannel[10] = 1854; __TesterChannel[11] = 1853; __TesterChannel[12] = 1852; __TesterChannel[13] = 1851; __TesterChannel[14] = 903; __TesterChannel[15] = 902; __TesterChannel[16] = 901; __TesterChannel[17] = 900; __TesterChannel[18] = 899; __TesterChannel[19] = 898; __TesterChannel[20] = 897; __TesterChannel[21] = 896; __TesterChannel[22] = 895; __TesterChannel[23] = 894; __TesterChannel[24] = 893; __TesterChannel[25] = 892; __TesterChannel[26] = 891; }
	}
	__Pin { __Name = H_ZQ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1830; __TesterChannel[2] = 1829; __TesterChannel[3] = 1828; __TesterChannel[4] = 1827; __TesterChannel[5] = 1826; __TesterChannel[6] = 1825; __TesterChannel[7] = 1294; __TesterChannel[8] = 1293; __TesterChannel[9] = 1292; __TesterChannel[10] = 1291; __TesterChannel[11] = 1290; __TesterChannel[12] = 1289; __TesterChannel[13] = 1288; __TesterChannel[14] = 910; __TesterChannel[15] = 890; __TesterChannel[16] = 889; __TesterChannel[17] = 888; __TesterChannel[18] = 887; __TesterChannel[19] = 886; __TesterChannel[20] = 885; __TesterChannel[21] = 884; __TesterChannel[22] = 188; __TesterChannel[23] = 187; __TesterChannel[24] = 186; __TesterChannel[25] = 185; __TesterChannel[26] = 184; }
	}
	__Pin { __Name = H_ZQ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1850; __TesterChannel[2] = 1848; __TesterChannel[3] = 1846; __TesterChannel[4] = 1844; __TesterChannel[5] = 1486; __TesterChannel[6] = 1484; __TesterChannel[7] = 1482; __TesterChannel[8] = 1312; __TesterChannel[9] = 1310; __TesterChannel[10] = 1308; __TesterChannel[11] = 1110; __TesterChannel[12] = 1061; __TesterChannel[13] = 1078; __TesterChannel[14] = 954; __TesterChannel[15] = 952; __TesterChannel[16] = 949; __TesterChannel[17] = 947; __TesterChannel[18] = 946; __TesterChannel[19] = 924; __TesterChannel[20] = 764; __TesterChannel[21] = 132; __TesterChannel[22] = 130; __TesterChannel[23] = 143; __TesterChannel[24] = 141; __TesterChannel[25] = 139; __TesterChannel[26] = 136; }
	}
	__Pin { __Name = LKRST; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1889; __TesterChannel[2] = 1887; __TesterChannel[3] = 1885; __TesterChannel[4] = 1466; __TesterChannel[5] = 1464; __TesterChannel[6] = 1462; __TesterChannel[7] = 1273; __TesterChannel[8] = 1271; __TesterChannel[9] = 1269; __TesterChannel[10] = 1102; __TesterChannel[11] = 1100; __TesterChannel[12] = 1098; __TesterChannel[13] = 1096; __TesterChannel[14] = 929; __TesterChannel[15] = 927; __TesterChannel[16] = 761; __TesterChannel[17] = 738; __TesterChannel[18] = 736; __TesterChannel[19] = 734; __TesterChannel[20] = 351; __TesterChannel[21] = 349; __TesterChannel[22] = 175; __TesterChannel[23] = 173; __TesterChannel[24] = 171; __TesterChannel[25] = 169; __TesterChannel[26] = 128; }
	}
	__Pin { __Name = IO7; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1128; __TesterChannel[2] = 1127; __TesterChannel[3] = 1126; __TesterChannel[4] = 1125; __TesterChannel[5] = 1124; __TesterChannel[6] = 1143; __TesterChannel[7] = 1142; __TesterChannel[8] = 1141; __TesterChannel[9] = 1140; __TesterChannel[10] = 1139; __TesterChannel[11] = 1138; __TesterChannel[12] = 1137; __TesterChannel[13] = 1136; __TesterChannel[14] = 148; __TesterChannel[15] = 147; __TesterChannel[16] = 146; __TesterChannel[17] = 145; __TesterChannel[18] = 144; __TesterChannel[19] = 163; __TesterChannel[20] = 162; __TesterChannel[21] = 161; __TesterChannel[22] = 160; __TesterChannel[23] = 159; __TesterChannel[24] = 158; __TesterChannel[25] = 157; __TesterChannel[26] = 176; }
	}
	__Pin { __Name = IO6; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1287; __TesterChannel[2] = 1286; __TesterChannel[3] = 1285; __TesterChannel[4] = 1284; __TesterChannel[5] = 1283; __TesterChannel[6] = 1282; __TesterChannel[7] = 1281; __TesterChannel[8] = 1280; __TesterChannel[9] = 1279; __TesterChannel[10] = 1278; __TesterChannel[11] = 1277; __TesterChannel[12] = 1276; __TesterChannel[13] = 1275; __TesterChannel[14] = 327; __TesterChannel[15] = 326; __TesterChannel[16] = 325; __TesterChannel[17] = 324; __TesterChannel[18] = 323; __TesterChannel[19] = 322; __TesterChannel[20] = 321; __TesterChannel[21] = 320; __TesterChannel[22] = 319; __TesterChannel[23] = 318; __TesterChannel[24] = 317; __TesterChannel[25] = 316; __TesterChannel[26] = 315; }
	}
	__Pin { __Name = IO5; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1179; __TesterChannel[2] = 1180; __TesterChannel[3] = 1181; __TesterChannel[4] = 1182; __TesterChannel[5] = 1183; __TesterChannel[6] = 1184; __TesterChannel[7] = 1185; __TesterChannel[8] = 1186; __TesterChannel[9] = 1187; __TesterChannel[10] = 1188; __TesterChannel[11] = 1189; __TesterChannel[12] = 1190; __TesterChannel[13] = 1191; __TesterChannel[14] = 219; __TesterChannel[15] = 220; __TesterChannel[16] = 221; __TesterChannel[17] = 222; __TesterChannel[18] = 223; __TesterChannel[19] = 224; __TesterChannel[20] = 225; __TesterChannel[21] = 226; __TesterChannel[22] = 227; __TesterChannel[23] = 228; __TesterChannel[24] = 229; __TesterChannel[25] = 230; __TesterChannel[26] = 231; }
	}
	__Pin { __Name = IO4; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1788; __TesterChannel[2] = 1789; __TesterChannel[3] = 1790; __TesterChannel[4] = 1791; __TesterChannel[5] = 1792; __TesterChannel[6] = 1793; __TesterChannel[7] = 1794; __TesterChannel[8] = 1795; __TesterChannel[9] = 1776; __TesterChannel[10] = 1777; __TesterChannel[11] = 1778; __TesterChannel[12] = 1779; __TesterChannel[13] = 1780; __TesterChannel[14] = 828; __TesterChannel[15] = 829; __TesterChannel[16] = 830; __TesterChannel[17] = 831; __TesterChannel[18] = 832; __TesterChannel[19] = 833; __TesterChannel[20] = 834; __TesterChannel[21] = 835; __TesterChannel[22] = 816; __TesterChannel[23] = 817; __TesterChannel[24] = 818; __TesterChannel[25] = 819; __TesterChannel[26] = 820; }
	}
	__Pin { __Name = IO3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1883; __TesterChannel[2] = 1902; __TesterChannel[3] = 1901; __TesterChannel[4] = 1900; __TesterChannel[5] = 1899; __TesterChannel[6] = 1898; __TesterChannel[7] = 1897; __TesterChannel[8] = 1896; __TesterChannel[9] = 1895; __TesterChannel[10] = 1894; __TesterChannel[11] = 1893; __TesterChannel[12] = 1892; __TesterChannel[13] = 1911; __TesterChannel[14] = 943; __TesterChannel[15] = 942; __TesterChannel[16] = 941; __TesterChannel[17] = 940; __TesterChannel[18] = 939; __TesterChannel[19] = 938; __TesterChannel[20] = 937; __TesterChannel[21] = 936; __TesterChannel[22] = 935; __TesterChannel[23] = 934; __TesterChannel[24] = 933; __TesterChannel[25] = 932; __TesterChannel[26] = 951; }
	}
	__Pin { __Name = IO2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1616; __TesterChannel[2] = 1617; __TesterChannel[3] = 1618; __TesterChannel[4] = 1619; __TesterChannel[5] = 1620; __TesterChannel[6] = 1621; __TesterChannel[7] = 1622; __TesterChannel[8] = 1623; __TesterChannel[9] = 1604; __TesterChannel[10] = 1605; __TesterChannel[11] = 1606; __TesterChannel[12] = 1607; __TesterChannel[13] = 1608; __TesterChannel[14] = 656; __TesterChannel[15] = 657; __TesterChannel[16] = 658; __TesterChannel[17] = 659; __TesterChannel[18] = 660; __TesterChannel[19] = 661; __TesterChannel[20] = 662; __TesterChannel[21] = 663; __TesterChannel[22] = 644; __TesterChannel[23] = 645; __TesterChannel[24] = 646; __TesterChannel[25] = 647; __TesterChannel[26] = 648; }
	}
	__Pin { __Name = IO1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1499; __TesterChannel[2] = 1498; __TesterChannel[3] = 1497; __TesterChannel[4] = 1496; __TesterChannel[5] = 1495; __TesterChannel[6] = 1494; __TesterChannel[7] = 1493; __TesterChannel[8] = 1492; __TesterChannel[9] = 1491; __TesterChannel[10] = 1490; __TesterChannel[11] = 1489; __TesterChannel[12] = 1488; __TesterChannel[13] = 1507; __TesterChannel[14] = 731; __TesterChannel[15] = 730; __TesterChannel[16] = 729; __TesterChannel[17] = 728; __TesterChannel[18] = 727; __TesterChannel[19] = 726; __TesterChannel[20] = 725; __TesterChannel[21] = 724; __TesterChannel[22] = 723; __TesterChannel[23] = 722; __TesterChannel[24] = 721; __TesterChannel[25] = 720; __TesterChannel[26] = 739; }
	}
	__Pin { __Name = IO0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1307; __TesterChannel[2] = 1306; __TesterChannel[3] = 1305; __TesterChannel[4] = 1304; __TesterChannel[5] = 1303; __TesterChannel[6] = 1302; __TesterChannel[7] = 1301; __TesterChannel[8] = 1300; __TesterChannel[9] = 1299; __TesterChannel[10] = 1298; __TesterChannel[11] = 1297; __TesterChannel[12] = 1296; __TesterChannel[13] = 1315; __TesterChannel[14] = 347; __TesterChannel[15] = 346; __TesterChannel[16] = 345; __TesterChannel[17] = 344; __TesterChannel[18] = 343; __TesterChannel[19] = 342; __TesterChannel[20] = 341; __TesterChannel[21] = 340; __TesterChannel[22] = 339; __TesterChannel[23] = 338; __TesterChannel[24] = 337; __TesterChannel[25] = 336; __TesterChannel[26] = 355; }
	}
	__Pin { __Name = WEZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1267; __TesterChannel[2] = 1266; __TesterChannel[3] = 1265; __TesterChannel[4] = 1264; __TesterChannel[5] = 1263; __TesterChannel[6] = 1262; __TesterChannel[7] = 1261; __TesterChannel[8] = 1260; __TesterChannel[9] = 1259; __TesterChannel[10] = 1258; __TesterChannel[11] = 1257; __TesterChannel[12] = 1256; __TesterChannel[13] = 1255; __TesterChannel[14] = 307; __TesterChannel[15] = 306; __TesterChannel[16] = 305; __TesterChannel[17] = 304; __TesterChannel[18] = 303; __TesterChannel[19] = 302; __TesterChannel[20] = 301; __TesterChannel[21] = 300; __TesterChannel[22] = 299; __TesterChannel[23] = 298; __TesterChannel[24] = 297; __TesterChannel[25] = 296; __TesterChannel[26] = 295; }
	}
	__Pin { __Name = DQS; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1108; __TesterChannel[2] = 1107; __TesterChannel[3] = 1106; __TesterChannel[4] = 1105; __TesterChannel[5] = 1104; __TesterChannel[6] = 1123; __TesterChannel[7] = 1122; __TesterChannel[8] = 1121; __TesterChannel[9] = 1120; __TesterChannel[10] = 1119; __TesterChannel[11] = 1118; __TesterChannel[12] = 1117; __TesterChannel[13] = 1116; __TesterChannel[14] = 168; __TesterChannel[15] = 167; __TesterChannel[16] = 166; __TesterChannel[17] = 165; __TesterChannel[18] = 164; __TesterChannel[19] = 183; __TesterChannel[20] = 182; __TesterChannel[21] = 181; __TesterChannel[22] = 180; __TesterChannel[23] = 179; __TesterChannel[24] = 178; __TesterChannel[25] = 177; __TesterChannel[26] = 156; }
	}
	__Pin { __Name = DQSZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1916; __TesterChannel[2] = 1914; __TesterChannel[3] = 1912; __TesterChannel[4] = 1910; __TesterChannel[5] = 1869; __TesterChannel[6] = 1867; __TesterChannel[7] = 1343; __TesterChannel[8] = 1341; __TesterChannel[9] = 1339; __TesterChannel[10] = 1334; __TesterChannel[11] = 1332; __TesterChannel[12] = 1330; __TesterChannel[13] = 1328; __TesterChannel[14] = 869; __TesterChannel[15] = 867; __TesterChannel[16] = 945; __TesterChannel[17] = 757; __TesterChannel[18] = 755; __TesterChannel[19] = 753; __TesterChannel[20] = 752; __TesterChannel[21] = 190; __TesterChannel[22] = 126; __TesterChannel[23] = 124; __TesterChannel[24] = 122; __TesterChannel[25] = 120; __TesterChannel[26] = 118; }
	}
	__Pin { __Name = REZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1212; __TesterChannel[2] = 1213; __TesterChannel[3] = 1214; __TesterChannel[4] = 1215; __TesterChannel[5] = 1216; __TesterChannel[6] = 1217; __TesterChannel[7] = 1218; __TesterChannel[8] = 1219; __TesterChannel[9] = 1200; __TesterChannel[10] = 1201; __TesterChannel[11] = 1202; __TesterChannel[12] = 1203; __TesterChannel[13] = 1204; __TesterChannel[14] = 252; __TesterChannel[15] = 253; __TesterChannel[16] = 254; __TesterChannel[17] = 255; __TesterChannel[18] = 256; __TesterChannel[19] = 257; __TesterChannel[20] = 258; __TesterChannel[21] = 259; __TesterChannel[22] = 240; __TesterChannel[23] = 241; __TesterChannel[24] = 242; __TesterChannel[25] = 243; __TesterChannel[26] = 244; }
	}
	__Pin { __Name = RE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1917; __TesterChannel[2] = 1915; __TesterChannel[3] = 1913; __TesterChannel[4] = 1871; __TesterChannel[5] = 1870; __TesterChannel[6] = 1868; __TesterChannel[7] = 1866; __TesterChannel[8] = 1342; __TesterChannel[9] = 1340; __TesterChannel[10] = 1314; __TesterChannel[11] = 1333; __TesterChannel[12] = 1331; __TesterChannel[13] = 1329; __TesterChannel[14] = 911; __TesterChannel[15] = 868; __TesterChannel[16] = 866; __TesterChannel[17] = 758; __TesterChannel[18] = 756; __TesterChannel[19] = 754; __TesterChannel[20] = 191; __TesterChannel[21] = 189; __TesterChannel[22] = 125; __TesterChannel[23] = 123; __TesterChannel[24] = 121; __TesterChannel[25] = 119; __TesterChannel[26] = 117; }
	}
	__Pin { __Name = F_ZQ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1865; __TesterChannel[2] = 1864; __TesterChannel[3] = 1526; __TesterChannel[4] = 1505; __TesterChannel[5] = 1503; __TesterChannel[6] = 1481; __TesterChannel[7] = 1500; __TesterChannel[8] = 1115; __TesterChannel[9] = 1113; __TesterChannel[10] = 1131; __TesterChannel[11] = 1129; __TesterChannel[12] = 1083; __TesterChannel[13] = 1081; __TesterChannel[14] = 697; __TesterChannel[15] = 695; __TesterChannel[16] = 693; __TesterChannel[17] = 383; __TesterChannel[18] = 381; __TesterChannel[19] = 378; __TesterChannel[20] = 376; __TesterChannel[21] = 332; __TesterChannel[22] = 330; __TesterChannel[23] = 328; __TesterChannel[24] = 154; __TesterChannel[25] = 152; __TesterChannel[26] = 150; }
	}
	__Pin { __Name = F_ZQ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1824; __TesterChannel[2] = 1528; __TesterChannel[3] = 1506; __TesterChannel[4] = 1504; __TesterChannel[5] = 1502; __TesterChannel[6] = 1501; __TesterChannel[7] = 1274; __TesterChannel[8] = 1114; __TesterChannel[9] = 1112; __TesterChannel[10] = 1130; __TesterChannel[11] = 1103; __TesterChannel[12] = 1082; __TesterChannel[13] = 1080; __TesterChannel[14] = 696; __TesterChannel[15] = 694; __TesterChannel[16] = 712; __TesterChannel[17] = 382; __TesterChannel[18] = 380; __TesterChannel[19] = 377; __TesterChannel[20] = 333; __TesterChannel[21] = 331; __TesterChannel[22] = 329; __TesterChannel[23] = 155; __TesterChannel[24] = 153; __TesterChannel[25] = 151; __TesterChannel[26] = 149; }
	}
	__Pin { __Name = ALE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1159; __TesterChannel[2] = 1160; __TesterChannel[3] = 1161; __TesterChannel[4] = 1162; __TesterChannel[5] = 1163; __TesterChannel[6] = 1164; __TesterChannel[7] = 1165; __TesterChannel[8] = 1166; __TesterChannel[9] = 1167; __TesterChannel[10] = 1168; __TesterChannel[11] = 1169; __TesterChannel[12] = 1170; __TesterChannel[13] = 1171; __TesterChannel[14] = 199; __TesterChannel[15] = 200; __TesterChannel[16] = 201; __TesterChannel[17] = 202; __TesterChannel[18] = 203; __TesterChannel[19] = 204; __TesterChannel[20] = 205; __TesterChannel[21] = 206; __TesterChannel[22] = 207; __TesterChannel[23] = 208; __TesterChannel[24] = 209; __TesterChannel[25] = 210; __TesterChannel[26] = 211; }
	}
	__Pin { __Name = CLE; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1808; __TesterChannel[2] = 1809; __TesterChannel[3] = 1810; __TesterChannel[4] = 1811; __TesterChannel[5] = 1812; __TesterChannel[6] = 1813; __TesterChannel[7] = 1814; __TesterChannel[8] = 1815; __TesterChannel[9] = 1796; __TesterChannel[10] = 1797; __TesterChannel[11] = 1798; __TesterChannel[12] = 1799; __TesterChannel[13] = 1800; __TesterChannel[14] = 848; __TesterChannel[15] = 849; __TesterChannel[16] = 850; __TesterChannel[17] = 851; __TesterChannel[18] = 852; __TesterChannel[19] = 853; __TesterChannel[20] = 854; __TesterChannel[21] = 855; __TesterChannel[22] = 836; __TesterChannel[23] = 837; __TesterChannel[24] = 838; __TesterChannel[25] = 839; __TesterChannel[26] = 840; }
	}
	__Pin { __Name = WPZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1849; __TesterChannel[2] = 1847; __TesterChannel[3] = 1845; __TesterChannel[4] = 1487; __TesterChannel[5] = 1485; __TesterChannel[6] = 1483; __TesterChannel[7] = 1313; __TesterChannel[8] = 1311; __TesterChannel[9] = 1309; __TesterChannel[10] = 1111; __TesterChannel[11] = 1109; __TesterChannel[12] = 1079; __TesterChannel[13] = 1077; __TesterChannel[14] = 953; __TesterChannel[15] = 950; __TesterChannel[16] = 948; __TesterChannel[17] = 926; __TesterChannel[18] = 925; __TesterChannel[19] = 944; __TesterChannel[20] = 133; __TesterChannel[21] = 131; __TesterChannel[22] = 129; __TesterChannel[23] = 142; __TesterChannel[24] = 140; __TesterChannel[25] = 138; __TesterChannel[26] = 137; }
	}
	__Pin { __Name = CEZ3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1903; __TesterChannel[2] = 1882; __TesterChannel[3] = 1881; __TesterChannel[4] = 1880; __TesterChannel[5] = 1879; __TesterChannel[6] = 1878; __TesterChannel[7] = 1877; __TesterChannel[8] = 1876; __TesterChannel[9] = 1875; __TesterChannel[10] = 1874; __TesterChannel[11] = 1873; __TesterChannel[12] = 1872; __TesterChannel[13] = 1891; __TesterChannel[14] = 923; __TesterChannel[15] = 922; __TesterChannel[16] = 921; __TesterChannel[17] = 920; __TesterChannel[18] = 919; __TesterChannel[19] = 918; __TesterChannel[20] = 917; __TesterChannel[21] = 916; __TesterChannel[22] = 915; __TesterChannel[23] = 914; __TesterChannel[24] = 913; __TesterChannel[25] = 912; __TesterChannel[26] = 931; }
	}
	__Pin { __Name = CEZ2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1596; __TesterChannel[2] = 1597; __TesterChannel[3] = 1598; __TesterChannel[4] = 1599; __TesterChannel[5] = 1600; __TesterChannel[6] = 1601; __TesterChannel[7] = 1602; __TesterChannel[8] = 1603; __TesterChannel[9] = 1584; __TesterChannel[10] = 1585; __TesterChannel[11] = 1586; __TesterChannel[12] = 1587; __TesterChannel[13] = 1588; __TesterChannel[14] = 636; __TesterChannel[15] = 637; __TesterChannel[16] = 638; __TesterChannel[17] = 639; __TesterChannel[18] = 640; __TesterChannel[19] = 641; __TesterChannel[20] = 642; __TesterChannel[21] = 643; __TesterChannel[22] = 624; __TesterChannel[23] = 625; __TesterChannel[24] = 626; __TesterChannel[25] = 627; __TesterChannel[26] = 628; }
	}
	__Pin { __Name = CEZ1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1519; __TesterChannel[2] = 1518; __TesterChannel[3] = 1517; __TesterChannel[4] = 1516; __TesterChannel[5] = 1515; __TesterChannel[6] = 1514; __TesterChannel[7] = 1513; __TesterChannel[8] = 1512; __TesterChannel[9] = 1511; __TesterChannel[10] = 1510; __TesterChannel[11] = 1509; __TesterChannel[12] = 1508; __TesterChannel[13] = 1527; __TesterChannel[14] = 751; __TesterChannel[15] = 750; __TesterChannel[16] = 749; __TesterChannel[17] = 748; __TesterChannel[18] = 747; __TesterChannel[19] = 746; __TesterChannel[20] = 745; __TesterChannel[21] = 744; __TesterChannel[22] = 743; __TesterChannel[23] = 742; __TesterChannel[24] = 741; __TesterChannel[25] = 740; __TesterChannel[26] = 759; }
	}
	__Pin { __Name = CEZ0; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1327; __TesterChannel[2] = 1326; __TesterChannel[3] = 1325; __TesterChannel[4] = 1324; __TesterChannel[5] = 1323; __TesterChannel[6] = 1322; __TesterChannel[7] = 1321; __TesterChannel[8] = 1320; __TesterChannel[9] = 1319; __TesterChannel[10] = 1318; __TesterChannel[11] = 1317; __TesterChannel[12] = 1316; __TesterChannel[13] = 1335; __TesterChannel[14] = 367; __TesterChannel[15] = 366; __TesterChannel[16] = 365; __TesterChannel[17] = 364; __TesterChannel[18] = 363; __TesterChannel[19] = 362; __TesterChannel[20] = 361; __TesterChannel[21] = 360; __TesterChannel[22] = 359; __TesterChannel[23] = 358; __TesterChannel[24] = 357; __TesterChannel[25] = 356; __TesterChannel[26] = 375; }
	}
	__Pin { __Name = RBZ; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1232; __TesterChannel[2] = 1233; __TesterChannel[3] = 1234; __TesterChannel[4] = 1235; __TesterChannel[5] = 1236; __TesterChannel[6] = 1237; __TesterChannel[7] = 1238; __TesterChannel[8] = 1239; __TesterChannel[9] = 1220; __TesterChannel[10] = 1221; __TesterChannel[11] = 1222; __TesterChannel[12] = 1223; __TesterChannel[13] = 1224; __TesterChannel[14] = 272; __TesterChannel[15] = 273; __TesterChannel[16] = 274; __TesterChannel[17] = 275; __TesterChannel[18] = 276; __TesterChannel[19] = 277; __TesterChannel[20] = 278; __TesterChannel[21] = 279; __TesterChannel[22] = 260; __TesterChannel[23] = 261; __TesterChannel[24] = 262; __TesterChannel[25] = 263; __TesterChannel[26] = 264; }
	}
	__Pin { __Name = IOP; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1735; __TesterChannel[2] = 1737; __TesterChannel[3] = 1739; __TesterChannel[4] = 1741; __TesterChannel[5] = 1589; __TesterChannel[6] = 1591; __TesterChannel[7] = 1593; __TesterChannel[8] = 1389; __TesterChannel[9] = 1397; __TesterChannel[10] = 1399; __TesterChannel[11] = 1173; __TesterChannel[12] = 1175; __TesterChannel[13] = 1177; __TesterChannel[14] = 773; __TesterChannel[15] = 775; __TesterChannel[16] = 777; __TesterChannel[17] = 779; __TesterChannel[18] = 781; __TesterChannel[19] = 783; __TesterChannel[20] = 631; __TesterChannel[21] = 468; __TesterChannel[22] = 470; __TesterChannel[23] = 472; __TesterChannel[24] = 418; __TesterChannel[25] = 420; __TesterChannel[26] = 422; }
	}
	__Pin { __Name = CPDREG; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1552; __TesterChannel[2] = 1550; __TesterChannel[3] = 1787; __TesterChannel[4] = 1785; __TesterChannel[5] = 1783; __TesterChannel[6] = 1781; __TesterChannel[7] = 1594; __TesterChannel[8] = 1425; __TesterChannel[9] = 1427; __TesterChannel[10] = 1409; __TesterChannel[11] = 1411; __TesterChannel[12] = 1413; __TesterChannel[13] = 1415; __TesterChannel[14] = 809; __TesterChannel[15] = 811; __TesterChannel[16] = 813; __TesterChannel[17] = 815; __TesterChannel[18] = 797; __TesterChannel[19] = 842; __TesterChannel[20] = 843; __TesterChannel[21] = 286; __TesterChannel[22] = 284; __TesterChannel[23] = 282; __TesterChannel[24] = 280; __TesterChannel[25] = 238; __TesterChannel[26] = 235; }
	}
	__Pin { __Name = VNAND; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1818; __TesterChannel[2] = 1819; __TesterChannel[3] = 1820; __TesterChannel[4] = 1821; __TesterChannel[5] = 1822; __TesterChannel[6] = 1823; __TesterChannel[7] = 1436; __TesterChannel[8] = 1437; __TesterChannel[9] = 1438; __TesterChannel[10] = 1439; __TesterChannel[11] = 1245; __TesterChannel[12] = 1246; __TesterChannel[13] = 1247; __TesterChannel[14] = 856; __TesterChannel[15] = 857; __TesterChannel[16] = 858; __TesterChannel[17] = 859; __TesterChannel[18] = 860; __TesterChannel[19] = 655; __TesterChannel[20] = 457; __TesterChannel[21] = 458; __TesterChannel[22] = 459; __TesterChannel[23] = 460; __TesterChannel[24] = 461; __TesterChannel[25] = 462; __TesterChannel[26] = 463; }
	}
	__Pin { __Name = SYNC_TRIGGER; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = 134; __TesterChannel[2] = 134; __TesterChannel[3] = 134; __TesterChannel[4] = 134; __TesterChannel[5] = 134; __TesterChannel[6] = 134; __TesterChannel[7] = 134; __TesterChannel[8] = 134; __TesterChannel[9] = 134; __TesterChannel[10] = 134; __TesterChannel[11] = 134; __TesterChannel[12] = 134; __TesterChannel[13] = 134; __TesterChannel[14] = 134; __TesterChannel[15] = 134; __TesterChannel[16] = 134; __TesterChannel[17] = 134; __TesterChannel[18] = 134; __TesterChannel[19] = 134; __TesterChannel[20] = 134; __TesterChannel[21] = 134; __TesterChannel[22] = 134; __TesterChannel[23] = 134; __TesterChannel[24] = 134; __TesterChannel[25] = 134; __TesterChannel[26] = 134; }
	}
	__Pin { __Name = VDDC1; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1629; __TesterChannel[2] = 1630; __TesterChannel[3] = 1631; __TesterChannel[4] = 1612; __TesterChannel[5] = 1613; __TesterChannel[6] = 1614; __TesterChannel[7] = 1615; __TesterChannel[8] = 1240; __TesterChannel[9] = 1241; __TesterChannel[10] = 1242; __TesterChannel[11] = 1243; __TesterChannel[12] = 1244; __TesterChannel[13] = 1225; __TesterChannel[14] = 861; __TesterChannel[15] = 862; __TesterChannel[16] = 863; __TesterChannel[17] = 844; __TesterChannel[18] = 845; __TesterChannel[19] = 846; __TesterChannel[20] = 473; __TesterChannel[21] = 474; __TesterChannel[22] = 475; __TesterChannel[23] = 476; __TesterChannel[24] = 477; __TesterChannel[25] = 478; __TesterChannel[26] = 479; }
	}
	__Pin { __Name = VDDC2; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1801; __TesterChannel[2] = 1802; __TesterChannel[3] = 1803; __TesterChannel[4] = 1804; __TesterChannel[5] = 1805; __TesterChannel[6] = 1806; __TesterChannel[7] = 1429; __TesterChannel[8] = 1430; __TesterChannel[9] = 1431; __TesterChannel[10] = 1432; __TesterChannel[11] = 1433; __TesterChannel[12] = 1434; __TesterChannel[13] = 1435; __TesterChannel[14] = 664; __TesterChannel[15] = 665; __TesterChannel[16] = 666; __TesterChannel[17] = 667; __TesterChannel[18] = 668; __TesterChannel[19] = 669; __TesterChannel[20] = 670; __TesterChannel[21] = 433; __TesterChannel[22] = 434; __TesterChannel[23] = 435; __TesterChannel[24] = 436; __TesterChannel[25] = 437; __TesterChannel[26] = 438; }
	}
	__Pin { __Name = VDDC3; __XCoord = (0,0); __Shape = 0; __PinType = Signal_Type; 
		__Connection[0] { __TesterChannel[1] = 1533; __TesterChannel[2] = 1532; __TesterChannel[3] = 1531; __TesterChannel[4] = 1530; __TesterChannel[5] = 1529; __TesterChannel[6] = 1338; __TesterChannel[7] = 1337; __TesterChannel[8] = 1336; __TesterChannel[9] = 1148; __TesterChannel[10] = 1147; __TesterChannel[11] = 1146; __TesterChannel[12] = 1145; __TesterChannel[13] = 1144; __TesterChannel[14] = 958; __TesterChannel[15] = 957; __TesterChannel[16] = 956; __TesterChannel[17] = 955; __TesterChannel[18] = 767; __TesterChannel[19] = 766; __TesterChannel[20] = 765; __TesterChannel[21] = 374; __TesterChannel[22] = 373; __TesterChannel[23] = 372; __TesterChannel[24] = 371; __TesterChannel[25] = 370; __TesterChannel[26] = 369; }
	}
	__Pin { __Name = VS1; __XCoord = (0,0); __Shape = 0; __PinType = Supply4Ganged_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI1289; __TesterChannel[2] = HDVI1285; __TesterChannel[3] = HDVI1281; __TesterChannel[4] = HDVI1277; __TesterChannel[5] = HDVI1273; __TesterChannel[6] = HDVI1269; __TesterChannel[7] = HDVI1249; __TesterChannel[8] = HDVI1245; __TesterChannel[9] = HDVI1241; __TesterChannel[10] = HDVI1237; __TesterChannel[11] = HDVI1233; __TesterChannel[12] = HDVI1229; __TesterChannel[13] = HDVI1225; __TesterChannel[14] = HDVI429; __TesterChannel[15] = HDVI425; __TesterChannel[16] = HDVI421; __TesterChannel[17] = HDVI417; __TesterChannel[18] = HDVI413; __TesterChannel[19] = HDVI409; __TesterChannel[20] = HDVI405; __TesterChannel[21] = HDVI401; __TesterChannel[22] = HDVI397; __TesterChannel[23] = HDVI393; __TesterChannel[24] = HDVI389; __TesterChannel[25] = HDVI385; __TesterChannel[26] = HDVI381; }
	}
	__Pin { __Name = VS2; __XCoord = (0,0); __Shape = 0; __PinType = Supply2Ganged_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI1295; __TesterChannel[2] = HDVI1293; __TesterChannel[3] = HDVI1267; __TesterChannel[4] = HDVI1265; __TesterChannel[5] = HDVI1263; __TesterChannel[6] = HDVI1261; __TesterChannel[7] = HDVI1259; __TesterChannel[8] = HDVI1257; __TesterChannel[9] = HDVI1255; __TesterChannel[10] = HDVI1253; __TesterChannel[11] = HDVI791; __TesterChannel[12] = HDVI783; __TesterChannel[13] = HDVI781; __TesterChannel[14] = HDVI779; __TesterChannel[15] = HDVI777; __TesterChannel[16] = HDVI755; __TesterChannel[17] = HDVI379; __TesterChannel[18] = HDVI377; __TesterChannel[19] = HDVI375; __TesterChannel[20] = HDVI373; __TesterChannel[21] = HDVI371; __TesterChannel[22] = HDVI369; __TesterChannel[23] = HDVI367; __TesterChannel[24] = HDVI365; __TesterChannel[25] = HDVI363; __TesterChannel[26] = HDVI361; }
	}
	__Pin { __Name = VS3; __XCoord = (0,0); __Shape = 0; __PinType = Supply_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI789; __TesterChannel[2] = HDVI787; __TesterChannel[3] = HDVI785; __TesterChannel[4] = HDVI776; __TesterChannel[5] = HDVI774; __TesterChannel[6] = HDVI772; __TesterChannel[7] = HDVI770; __TesterChannel[8] = HDVI768; __TesterChannel[9] = HDVI766; __TesterChannel[10] = HDVI764; __TesterChannel[11] = HDVI762; __TesterChannel[12] = HDVI760; __TesterChannel[13] = HDVI758; __TesterChannel[14] = HDVI750; __TesterChannel[15] = HDVI748; __TesterChannel[16] = HDVI746; __TesterChannel[17] = HDVI744; __TesterChannel[18] = HDVI742; __TesterChannel[19] = HDVI740; __TesterChannel[20] = HDVI738; __TesterChannel[21] = HDVI736; __TesterChannel[22] = HDVI730; __TesterChannel[23] = HDVI728; __TesterChannel[24] = HDVI726; __TesterChannel[25] = HDVI724; __TesterChannel[26] = HDVI722; }
	}
	__Pin { __Name = VS4; __XCoord = (0,0); __Shape = 0; __PinType = Supply_Type; 
		__Connection[0] { __TesterChannel[1] = HDVI721; __TesterChannel[2] = HDVI723; __TesterChannel[3] = HDVI725; __TesterChannel[4] = HDVI727; __TesterChannel[5] = HDVI729; __TesterChannel[6] = HDVI735; __TesterChannel[7] = HDVI737; __TesterChannel[8] = HDVI739; __TesterChannel[9] = HDVI741; __TesterChannel[10] = HDVI743; __TesterChannel[11] = HDVI745; __TesterChannel[12] = HDVI747; __TesterChannel[13] = HDVI749; __TesterChannel[14] = HDVI757; __TesterChannel[15] = HDVI759; __TesterChannel[16] = HDVI761; __TesterChannel[17] = HDVI763; __TesterChannel[18] = HDVI765; __TesterChannel[19] = HDVI767; __TesterChannel[20] = HDVI769; __TesterChannel[21] = HDVI771; __TesterChannel[22] = HDVI773; __TesterChannel[23] = HDVI775; __TesterChannel[24] = HDVI786; __TesterChannel[25] = HDVI788; __TesterChannel[26] = HDVI790; }
	}
	__Pin { __Name = RL1; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT106; __TesterChannel[2] = SDUCBIT106; __TesterChannel[3] = SDUCBIT106; __TesterChannel[4] = SDUCBIT106; __TesterChannel[5] = SDUCBIT49; __TesterChannel[6] = SDUCBIT49; __TesterChannel[7] = SDUCBIT49; __TesterChannel[8] = SDUCBIT49; __TesterChannel[9] = SDUCBIT84; __TesterChannel[10] = SDUCBIT84; __TesterChannel[11] = SDUCBIT84; __TesterChannel[12] = SDUCBIT84; __TesterChannel[13] = SDUCBIT89; __TesterChannel[14] = SDUCBIT89; __TesterChannel[15] = SDUCBIT89; __TesterChannel[16] = SDUCBIT89; __TesterChannel[17] = SDUCBIT83; __TesterChannel[18] = SDUCBIT83; __TesterChannel[19] = SDUCBIT83; __TesterChannel[20] = SDUCBIT83; __TesterChannel[21] = SDUCBIT66; __TesterChannel[22] = SDUCBIT66; __TesterChannel[23] = SDUCBIT66; __TesterChannel[24] = SDUCBIT66; __TesterChannel[25] = SDUCBIT70; __TesterChannel[26] = SDUCBIT70; }
	}
	__Pin { __Name = RL2; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT107; __TesterChannel[2] = SDUCBIT107; __TesterChannel[3] = SDUCBIT107; __TesterChannel[4] = SDUCBIT107; __TesterChannel[5] = SDUCBIT50; __TesterChannel[6] = SDUCBIT50; __TesterChannel[7] = SDUCBIT50; __TesterChannel[8] = SDUCBIT50; __TesterChannel[9] = SDUCBIT88; __TesterChannel[10] = SDUCBIT88; __TesterChannel[11] = SDUCBIT88; __TesterChannel[12] = SDUCBIT88; __TesterChannel[13] = SDUCBIT90; __TesterChannel[14] = SDUCBIT90; __TesterChannel[15] = SDUCBIT90; __TesterChannel[16] = SDUCBIT90; __TesterChannel[17] = SDUCBIT91; __TesterChannel[18] = SDUCBIT91; __TesterChannel[19] = SDUCBIT91; __TesterChannel[20] = SDUCBIT91; __TesterChannel[21] = SDUCBIT68; __TesterChannel[22] = SDUCBIT68; __TesterChannel[23] = SDUCBIT68; __TesterChannel[24] = SDUCBIT68; __TesterChannel[25] = SDUCBIT71; __TesterChannel[26] = SDUCBIT71; }
	}
	__Pin { __Name = RL3; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT110; __TesterChannel[2] = SDUCBIT110; __TesterChannel[3] = SDUCBIT110; __TesterChannel[4] = SDUCBIT110; __TesterChannel[5] = SDUCBIT127; __TesterChannel[6] = SDUCBIT127; __TesterChannel[7] = SDUCBIT127; __TesterChannel[8] = SDUCBIT127; __TesterChannel[9] = SDUCBIT100; __TesterChannel[10] = SDUCBIT100; __TesterChannel[11] = SDUCBIT100; __TesterChannel[12] = SDUCBIT100; __TesterChannel[13] = SDUCBIT101; __TesterChannel[14] = SDUCBIT101; __TesterChannel[15] = SDUCBIT101; __TesterChannel[16] = SDUCBIT101; __TesterChannel[17] = SDUCBIT102; __TesterChannel[18] = SDUCBIT102; __TesterChannel[19] = SDUCBIT102; __TesterChannel[20] = SDUCBIT102; __TesterChannel[21] = SDUCBIT64; __TesterChannel[22] = SDUCBIT64; __TesterChannel[23] = SDUCBIT64; __TesterChannel[24] = SDUCBIT64; __TesterChannel[25] = SDUCBIT39; __TesterChannel[26] = SDUCBIT39; }
	}
	__Pin { __Name = RL4; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT108; __TesterChannel[2] = SDUCBIT108; __TesterChannel[3] = SDUCBIT108; __TesterChannel[4] = SDUCBIT108; __TesterChannel[5] = SDUCBIT51; __TesterChannel[6] = SDUCBIT51; __TesterChannel[7] = SDUCBIT51; __TesterChannel[8] = SDUCBIT51; __TesterChannel[9] = SDUCBIT94; __TesterChannel[10] = SDUCBIT94; __TesterChannel[11] = SDUCBIT94; __TesterChannel[12] = SDUCBIT94; __TesterChannel[13] = SDUCBIT82; __TesterChannel[14] = SDUCBIT82; __TesterChannel[15] = SDUCBIT82; __TesterChannel[16] = SDUCBIT82; __TesterChannel[17] = SDUCBIT76; __TesterChannel[18] = SDUCBIT76; __TesterChannel[19] = SDUCBIT76; __TesterChannel[20] = SDUCBIT76; __TesterChannel[21] = SDUCBIT67; __TesterChannel[22] = SDUCBIT67; __TesterChannel[23] = SDUCBIT67; __TesterChannel[24] = SDUCBIT67; __TesterChannel[25] = SDUCBIT72; __TesterChannel[26] = SDUCBIT72; }
	}
	__Pin { __Name = RL5; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT111; __TesterChannel[2] = SDUCBIT111; __TesterChannel[3] = SDUCBIT111; __TesterChannel[4] = SDUCBIT111; __TesterChannel[5] = SDUCBIT126; __TesterChannel[6] = SDUCBIT126; __TesterChannel[7] = SDUCBIT126; __TesterChannel[8] = SDUCBIT126; __TesterChannel[9] = SDUCBIT103; __TesterChannel[10] = SDUCBIT103; __TesterChannel[11] = SDUCBIT103; __TesterChannel[12] = SDUCBIT103; __TesterChannel[13] = SDUCBIT105; __TesterChannel[14] = SDUCBIT105; __TesterChannel[15] = SDUCBIT105; __TesterChannel[16] = SDUCBIT105; __TesterChannel[17] = SDUCBIT104; __TesterChannel[18] = SDUCBIT104; __TesterChannel[19] = SDUCBIT104; __TesterChannel[20] = SDUCBIT104; __TesterChannel[21] = SDUCBIT128; __TesterChannel[22] = SDUCBIT128; __TesterChannel[23] = SDUCBIT128; __TesterChannel[24] = SDUCBIT128; __TesterChannel[25] = SDUCBIT41; __TesterChannel[26] = SDUCBIT41; }
	}
	__Pin { __Name = RL6; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUCBIT109; __TesterChannel[2] = SDUCBIT109; __TesterChannel[3] = SDUCBIT109; __TesterChannel[4] = SDUCBIT109; __TesterChannel[5] = SDUCBIT125; __TesterChannel[6] = SDUCBIT125; __TesterChannel[7] = SDUCBIT125; __TesterChannel[8] = SDUCBIT125; __TesterChannel[9] = SDUCBIT85; __TesterChannel[10] = SDUCBIT85; __TesterChannel[11] = SDUCBIT85; __TesterChannel[12] = SDUCBIT85; __TesterChannel[13] = SDUCBIT86; __TesterChannel[14] = SDUCBIT86; __TesterChannel[15] = SDUCBIT86; __TesterChannel[16] = SDUCBIT86; __TesterChannel[17] = SDUCBIT87; __TesterChannel[18] = SDUCBIT87; __TesterChannel[19] = SDUCBIT87; __TesterChannel[20] = SDUCBIT87; __TesterChannel[21] = SDUCBIT65; __TesterChannel[22] = SDUCBIT65; __TesterChannel[23] = SDUCBIT65; __TesterChannel[24] = SDUCBIT65; __TesterChannel[25] = SDUCBIT73; __TesterChannel[26] = SDUCBIT73; }
	}
	__Pin { __Name = PBRLVCC; __XCoord = (0,0); __Shape = 0; __PinType = UtilityPower_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = SDUR5V1; __TesterChannel[2] = SDUR5V1; __TesterChannel[3] = SDUR5V1; __TesterChannel[4] = SDUR5V1; __TesterChannel[5] = SDUR5V1; __TesterChannel[6] = SDUR5V1; __TesterChannel[7] = SDUR5V1; __TesterChannel[8] = SDUR5V1; __TesterChannel[9] = SDUR5V1; __TesterChannel[10] = SDUR5V1; __TesterChannel[11] = SDUR5V1; __TesterChannel[12] = SDUR5V1; __TesterChannel[13] = SDUR5V1; __TesterChannel[14] = SDUR5V1; __TesterChannel[15] = SDUR5V1; __TesterChannel[16] = SDUR5V1; __TesterChannel[17] = SDUR5V1; __TesterChannel[18] = SDUR5V1; __TesterChannel[19] = SDUR5V1; __TesterChannel[20] = SDUR5V1; __TesterChannel[21] = SDUR5V1; __TesterChannel[22] = SDUR5V1; __TesterChannel[23] = SDUR5V1; __TesterChannel[24] = SDUR5V1; __TesterChannel[25] = SDUR5V1; __TesterChannel[26] = SDUR5V1; }
	}
	__MaxSite = 26;
}
