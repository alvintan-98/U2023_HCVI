Unison:SyntaxRevision6.310000;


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
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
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
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
}

__PinType Signal_Type {
    __Type = DigitalPin;
    __Direction = Bidirect;
    __Termination = NoTermination;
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
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT2; __TesterChannel[2] = DIBUCBIT2; }
	}
	__Pin { __Name = RL2; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT3; __TesterChannel[2] = DIBUCBIT3; }
	}
	__Pin { __Name = RL3; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT4; __TesterChannel[2] = DIBUCBIT4; }
	}
	__Pin { __Name = RL4; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT5; __TesterChannel[2] = DIBUCBIT5; }
	}
	__Pin { __Name = RL5; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT6; __TesterChannel[2] = DIBUCBIT6; }
	}
	__Pin { __Name = RL6; __Comment = ""; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = UtilityBit_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUCBIT7; __TesterChannel[2] = DIBUCBIT7; }
	}
	__Pin { __Name = PBRLVCC; __XCoord = (0,0); __Shape = 0; __PinType = UtilityPower_Type; 
		__Connection[0] { __Resource = shared; __TesterChannel[1] = DIBUR5V1; __TesterChannel[2] = DIBUR5V1; }
	}
	__MaxSite = 2;
}
