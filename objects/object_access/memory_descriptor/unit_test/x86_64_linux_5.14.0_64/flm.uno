Unison:U1.0:S3.1; /* 5.7 */
__PinType Ground {
__Type = VIPin;
}
__PinType Low_power {
__Type = VIPin;
    Min {
        IccMax = __Expression { __String = "-1A"; }
    }
    Max {
        IccMax = __Expression { __String = "1A"; }
        LoadComp = __Expression { __String = "10uF"; }
    }
}

__PinType Core_power {
__Type = VIPin;
    Min {
        IccMax = __Expression { __String = "-1A"; }
    }
    Max {
        IccMax = __Expression { __String = "1.0A"; }
        LoadComp = __Expression { __String = "0uF"; }
    }
}
 
__PinType No_connection {
    __Type = NullPin;
}
__PinType In {
__Type = DigitalPin;
    __Direction = Input;
    __Mux = __False;
}
__PinType Out {
__Type = DigitalPin;
    __Direction = Output;
    __Mux = __False;
}
__PinType Bid {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__PinType Pull_up_out {
__Type = DigitalPin;
    __Direction = Output;
    __Mux = __False;
}
__PinType Pull_up_bid {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__PinType Pull_down_bid {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__PinType mux_in {
__Type = DigitalPin;
    __Direction = Input;
    __Mux = __True;
}
__AdapterBoard Niagara2_bd {
	__Comment = "Generated on Mon March 26 2006; VddC (ganged CPS1-CPS18 = 90A)";
	__Pin { __Name = pmo; __Ppid = "bump1"; __XCoord = (110,1010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }
	}
	__Pin { __Name = pmi_0; __Ppid = "bump3"; __XCoord = (120,1020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_1; }
	}
	__Pin { __Name = burnin; __Ppid = "bump4"; __XCoord = (130,1030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_1; }
	}
	__Pin { __Name = pmi_1; __Ppid = "bump5"; __XCoord = (140,1040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_10; }
	}
	__Pin { __Name = pwr_thrttl_1_0; __Ppid = "bump6"; __XCoord = (150,1050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_13; }
	}
	__Pin { __Name = pwr_thrttl_1_1; __Ppid = "bump9"; __XCoord = (160,1060); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_1; }
	}
	__Pin { __Name = pwr_thrttl_0_0; __Ppid = "bump10"; __XCoord = (170,1070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_10; }
	}
	__Pin { __Name = pwr_thrttl_1_2; __Ppid = "bump11"; __XCoord = (180,1080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_11; }
	}
	__Pin { __Name = pwr_thrttl_0_1; __Ppid = "bump12"; __XCoord = (190,1090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_9; }
	}
	__Pin { __Name = pwr_thrttl_0_2; __Ppid = "bump13"; __XCoord = (200,1100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_1; }
	}
	__Pin { __Name = pll_testmode; __Ppid = "bump15"; __XCoord = (210,1110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_9; }
	}
	__Pin { __Name = pll_char_out_1; __Ppid = "bump16"; __XCoord = (220,1120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }
	}
	__Pin { __Name = pll_char_out_0; __Ppid = "bump17"; __XCoord = (230,1130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_13; }
	}
	__Pin { __Name = pwron_rst_l; __Ppid = "bump18"; __XCoord = (240,1140); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_8; }
	}
	__Pin { __Name = vreg_selbg_l; __Ppid = "bump21"; __XCoord = (250,1150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_1; }
	}
	__Pin { __Name = pb_rst_l; __Ppid = "bump22"; __XCoord = (260,1160); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_13; }
	}
	__Pin { __Name = trigout; __Ppid = "bump23"; __XCoord = (270,1170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_12; }
	}
	__Pin { __Name = button_xir_l; __Ppid = "bump24"; __XCoord = (280,1180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_15; }
	}
	__Pin { __Name = pex_reset_l; __Ppid = "bump25"; __XCoord = (290,1190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_11; }
	}
	__Pin { __Name = trigin; __Ppid = "bump27"; __XCoord = (300,1200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }
	}
	__Pin { __Name = dbg_dq_164; __Ppid = "bump28"; __XCoord = (310,1210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_10; }
	}
	__Pin { __Name = dbg_dq_165; __Ppid = "bump29"; __XCoord = (320,1220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; }
	}
	__Pin { __Name = dbg_dq_163; __Ppid = "bump30"; __XCoord = (330,1230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }
	}
	__Pin { __Name = dbg_dq_162; __Ppid = "bump33"; __XCoord = (340,1240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_1; }
	}
	__Pin { __Name = dbg_dq_160; __Ppid = "bump34"; __XCoord = (350,1250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_1; }
	}
	__Pin { __Name = dbg_dq_161; __Ppid = "bump35"; __XCoord = (360,1260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }
	}
	__Pin { __Name = dbg_dq_157; __Ppid = "bump36"; __XCoord = (370,1270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_11; }
	}
	__Pin { __Name = dbg_dq_156; __Ppid = "bump37"; __XCoord = (380,1280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_1; }
	}
	__Pin { __Name = dbg_dq_155; __Ppid = "bump39"; __XCoord = (390,1290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_13; }
	}
	__Pin { __Name = dbg_dq_153; __Ppid = "bump40"; __XCoord = (400,1300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }
	}
	__Pin { __Name = dbg_dq_154; __Ppid = "bump41"; __XCoord = (410,1310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_5; }
	}
	__Pin { __Name = dbg_dq_152; __Ppid = "bump42"; __XCoord = (420,1320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
	}
	__Pin { __Name = dbg_dq_151; __Ppid = "bump45"; __XCoord = (430,1330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_6; }
	}
	__Pin { __Name = dbg_dq_149; __Ppid = "bump46"; __XCoord = (440,1340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_1; }
	}
	__Pin { __Name = dbg_dq_150; __Ppid = "bump47"; __XCoord = (450,1350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_7; }
	}
	__Pin { __Name = dbg_dq_148; __Ppid = "bump48"; __XCoord = (460,1360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_8; }
	}
	__Pin { __Name = dbg_dq_147; __Ppid = "bump49"; __XCoord = (470,1370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_12; }
	}
	__Pin { __Name = dbg_dq_146; __Ppid = "bump51"; __XCoord = (480,1380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_15; }
	}
	__Pin { __Name = dbg_dq_144; __Ppid = "bump52"; __XCoord = (490,1390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_15; }
	}
	__Pin { __Name = dbg_dq_145; __Ppid = "bump53"; __XCoord = (500,1400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_4; }
	}
	__Pin { __Name = dbg_dq_143; __Ppid = "bump54"; __XCoord = (510,1410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_15; }
	}
	__Pin { __Name = dbg_dq_142; __Ppid = "bump57"; __XCoord = (520,1420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_11; }
	}
	__Pin { __Name = dbg_dq_140; __Ppid = "bump58"; __XCoord = (530,1430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_1; }
	}
	__Pin { __Name = dbg_dq_141; __Ppid = "bump59"; __XCoord = (540,1440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; }
	}
	__Pin { __Name = dbg_dq_139; __Ppid = "bump60"; __XCoord = (550,1450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }
	}
	__Pin { __Name = pll_ext_dr_clk; __Ppid = "bump60"; __XCoord = (550,1450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }
	}
	__Pin { __Name = dbg_dq_138; __Ppid = "bump61"; __XCoord = (560,1460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_1; }
	}
	__Pin { __Name = pll_ext_cmp_clk; __Ppid = "bump61"; __XCoord = (560,1460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_1; }
	}
	__Pin { __Name = dbg_dq_137; __Ppid = "bump63"; __XCoord = (570,1470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_10; }
	}
	__Pin { __Name = ac_testmode; __Ppid = "bump63"; __XCoord = (570,1470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_10; }
	}
	__Pin { __Name = dbg_dq_135; __Ppid = "bump64"; __XCoord = (580,1480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_12; }
	}
	__Pin { __Name = aclk; __Ppid = "bump64"; __XCoord = (580,1480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_12; }
	}
	__Pin { __Name = dbg_dq_136; __Ppid = "bump65"; __XCoord = (590,1490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }
	}
	__Pin { __Name = ac_testtrig; __Ppid = "bump65"; __XCoord = (590,1490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }
	}
	__Pin { __Name = dbg_dq_134; __Ppid = "bump66"; __XCoord = (600,1500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }
	}
	__Pin { __Name = bclk; __Ppid = "bump66"; __XCoord = (600,1500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }
	}
	__Pin { __Name = dbg_dq_133; __Ppid = "bump69"; __XCoord = (610,1510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_0; }
	}
	__Pin { __Name = scan_in_30; __Ppid = "bump69"; __XCoord = (610,1510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_0; }
	}
	__Pin { __Name = dbg_dq_131; __Ppid = "bump70"; __XCoord = (620,1520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_14; }
	}
	__Pin { __Name = scan_in_28; __Ppid = "bump70"; __XCoord = (620,1520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_14; }
	}
	__Pin { __Name = dbg_dq_132; __Ppid = "bump71"; __XCoord = (630,1530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_14; }
	}
	__Pin { __Name = scan_in_29; __Ppid = "bump71"; __XCoord = (630,1530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_14; }
	}
	__Pin { __Name = dbg_dq_130; __Ppid = "bump72"; __XCoord = (640,1540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_0; }
	}
	__Pin { __Name = scan_in_27; __Ppid = "bump72"; __XCoord = (640,1540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_0; }
	}
	__Pin { __Name = dbg_dq_129; __Ppid = "bump73"; __XCoord = (650,1550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }
	}
	__Pin { __Name = scan_in_26; __Ppid = "bump73"; __XCoord = (650,1550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }
	}
	__Pin { __Name = dbg_dq_128; __Ppid = "bump75"; __XCoord = (660,1560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_0; }
	}
	__Pin { __Name = scan_in_25; __Ppid = "bump75"; __XCoord = (660,1560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_0; }
	}
	__Pin { __Name = dbg_dq_126; __Ppid = "bump76"; __XCoord = (670,1570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_14; }
	}
	__Pin { __Name = scan_in_23; __Ppid = "bump76"; __XCoord = (670,1570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_14; }
	}
	__Pin { __Name = dbg_dq_127; __Ppid = "bump77"; __XCoord = (680,1580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_0; }
	}
	__Pin { __Name = scan_in_24; __Ppid = "bump77"; __XCoord = (680,1580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_0; }
	}
	__Pin { __Name = dbg_dq_125; __Ppid = "bump78"; __XCoord = (690,1590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_14; }
	}
	__Pin { __Name = scan_in_22; __Ppid = "bump78"; __XCoord = (690,1590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_14; }
	}
	__Pin { __Name = dbg_dq_124; __Ppid = "bump81"; __XCoord = (700,1600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }
	}
	__Pin { __Name = scan_in_21; __Ppid = "bump81"; __XCoord = (700,1600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }
	}
	__Pin { __Name = dbg_dq_122; __Ppid = "bump82"; __XCoord = (710,1610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_0; }
	}
	__Pin { __Name = scan_in_19; __Ppid = "bump82"; __XCoord = (710,1610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_0; }
	}
	__Pin { __Name = dbg_dq_123; __Ppid = "bump83"; __XCoord = (720,1620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_0; }
	}
	__Pin { __Name = scan_in_20; __Ppid = "bump83"; __XCoord = (720,1620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_0; }
	}
	__Pin { __Name = dbg_dq_121; __Ppid = "bump84"; __XCoord = (730,1630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_14; }
	}
	__Pin { __Name = scan_in_18; __Ppid = "bump84"; __XCoord = (730,1630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_14; }
	}
	__Pin { __Name = dbg_dq_120; __Ppid = "bump85"; __XCoord = (740,1640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_0; }
	}
	__Pin { __Name = scan_in_17; __Ppid = "bump85"; __XCoord = (740,1640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_0; }
	}
	__Pin { __Name = dbg_dq_119; __Ppid = "bump87"; __XCoord = (750,1650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_14; }
	}
	__Pin { __Name = scan_in_16; __Ppid = "bump87"; __XCoord = (750,1650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_14; }
	}
	__Pin { __Name = ssi_sync_l; __Ppid = "bump88"; __XCoord = (760,1660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_15; }
	}
	__Pin { __Name = dbg_dq_118; __Ppid = "bump89"; __XCoord = (770,1670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_14; }
	}
	__Pin { __Name = scan_in_15; __Ppid = "bump89"; __XCoord = (770,1670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_14; }
	}
	__Pin { __Name = ssi_ext_int_l; __Ppid = "bump90"; __XCoord = (780,1680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_10; }
	}
	__Pin { __Name = ssi_sck; __Ppid = "bump93"; __XCoord = (790,1690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_12; }
	}
	__Pin { __Name = ssi_mosi; __Ppid = "bump94"; __XCoord = (800,1700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_12; }
	}
	__Pin { __Name = ssi_miso; __Ppid = "bump95"; __XCoord = (810,1710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }
	}
	__Pin { __Name = dbg_ck0; __Ppid = "bump96"; __XCoord = (820,1720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_15; }
	}
	__Pin { __Name = dbg_dq_117; __Ppid = "bump97"; __XCoord = (830,1730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }
	}
	__Pin { __Name = scan_in_14; __Ppid = "bump97"; __XCoord = (830,1730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }
	}
	__Pin { __Name = dbg_dq_116; __Ppid = "bump99"; __XCoord = (840,1740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_0; }
	}
	__Pin { __Name = scan_in_13; __Ppid = "bump99"; __XCoord = (840,1740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_0; }
	}
	__Pin { __Name = dbg_dq_114; __Ppid = "bump100"; __XCoord = (850,1750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
	}
	__Pin { __Name = scan_in_11; __Ppid = "bump100"; __XCoord = (850,1750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
	}
	__Pin { __Name = dbg_dq_115; __Ppid = "bump101"; __XCoord = (860,1760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_0; }
	}
	__Pin { __Name = scan_in_12; __Ppid = "bump101"; __XCoord = (860,1760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_0; }
	}
	__Pin { __Name = dbg_dq_113; __Ppid = "bump102"; __XCoord = (870,1770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_0; }
	}
	__Pin { __Name = scan_in_10; __Ppid = "bump102"; __XCoord = (870,1770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_0; }
	}
	__Pin { __Name = dbg_dq_112; __Ppid = "bump105"; __XCoord = (880,1780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_0; }
	}
	__Pin { __Name = scan_in_09; __Ppid = "bump105"; __XCoord = (880,1780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_0; }
	}
	__Pin { __Name = dbg_dq_110; __Ppid = "bump106"; __XCoord = (890,1790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_14; }
	}
	__Pin { __Name = scan_in_07; __Ppid = "bump106"; __XCoord = (890,1790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_14; }
	}
	__Pin { __Name = dbg_dq_111; __Ppid = "bump107"; __XCoord = (900,1800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_14; }
	}
	__Pin { __Name = scan_in_08; __Ppid = "bump107"; __XCoord = (900,1800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_14; }
	}
	__Pin { __Name = dbg_dq_109; __Ppid = "bump108"; __XCoord = (910,1810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_14; }
	}
	__Pin { __Name = scan_in_06; __Ppid = "bump108"; __XCoord = (910,1810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_14; }
	}
	__Pin { __Name = dbg_dq_108; __Ppid = "bump109"; __XCoord = (920,1820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_0; }
	}
	__Pin { __Name = scan_in_05; __Ppid = "bump109"; __XCoord = (920,1820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_0; }
	}
	__Pin { __Name = dbg_dq_107; __Ppid = "bump111"; __XCoord = (930,1830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_14; }
	}
	__Pin { __Name = scan_in_04; __Ppid = "bump111"; __XCoord = (930,1830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_14; }
	}
	__Pin { __Name = dbg_dq_105; __Ppid = "bump112"; __XCoord = (940,1840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_14; }
	}
	__Pin { __Name = scan_in_02; __Ppid = "bump112"; __XCoord = (940,1840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_14; }
	}
	__Pin { __Name = dbg_dq_106; __Ppid = "bump113"; __XCoord = (950,1850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_14; }
	}
	__Pin { __Name = scan_in_03; __Ppid = "bump113"; __XCoord = (950,1850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_14; }
	}
	__Pin { __Name = dbg_dq_104; __Ppid = "bump114"; __XCoord = (960,1860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_0; }
	}
	__Pin { __Name = scan_in_01; __Ppid = "bump114"; __XCoord = (960,1860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_0; }
	}
	__Pin { __Name = dbg_dq_103; __Ppid = "bump117"; __XCoord = (970,1870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_14; }
	}
	__Pin { __Name = scan_in_00; __Ppid = "bump117"; __XCoord = (970,1870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_14; }
	}
	__Pin { __Name = dbg_dq_101; __Ppid = "bump118"; __XCoord = (980,1880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_13; }
	}
	__Pin { __Name = dbg_dq_102; __Ppid = "bump119"; __XCoord = (990,1890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_15; }
	}
	__Pin { __Name = dbg_dq_100; __Ppid = "bump120"; __XCoord = (1000,1900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_12; }
	}
	__Pin { __Name = dbg_dq_099; __Ppid = "bump121"; __XCoord = (1010,1910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_1; }
	}
	__Pin { __Name = dbg_dq_098; __Ppid = "bump123"; __XCoord = (1020,1920); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_15; }
	}
	__Pin { __Name = dbg_dq_096; __Ppid = "bump124"; __XCoord = (1030,1930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_13; }
	}
	__Pin { __Name = dbg_dq_097; __Ppid = "bump125"; __XCoord = (1040,1940); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_13; }
	}
	__Pin { __Name = dbg_dq_095; __Ppid = "bump126"; __XCoord = (1050,1950); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; }
	}
	__Pin { __Name = dbg_dq_094; __Ppid = "bump129"; __XCoord = (1060,1960); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_12; }
	}
	__Pin { __Name = dbg_dq_092; __Ppid = "bump130"; __XCoord = (1070,1970); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_15; }
	}
	__Pin { __Name = dbg_dq_093; __Ppid = "bump131"; __XCoord = (1080,1980); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_12; }
	}
	__Pin { __Name = dbg_dq_091; __Ppid = "bump132"; __XCoord = (1090,1990); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_15; }
	}
	__Pin { __Name = dbg_dq_090; __Ppid = "bump133"; __XCoord = (1100,2000); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_13; }
	}
	__Pin { __Name = dbg_dq_089; __Ppid = "bump135"; __XCoord = (1110,2010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_1; }
	}
	__Pin { __Name = dbg_dq_087; __Ppid = "bump136"; __XCoord = (1120,2020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_12; }
	}
	__Pin { __Name = dbg_dq_088; __Ppid = "bump137"; __XCoord = (1130,2030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_10; }
	}
	__Pin { __Name = dbg_dq_086; __Ppid = "bump138"; __XCoord = (1140,2040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_13; }
	}
	__Pin { __Name = dbg_dq_085; __Ppid = "bump141"; __XCoord = (1150,2050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_13; }
	}
	__Pin { __Name = dbg_dq_083; __Ppid = "bump142"; __XCoord = (1160,2060); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_15; }
	}
	__Pin { __Name = dbg_dq_084; __Ppid = "bump143"; __XCoord = (1170,2070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_15; }
	}
	__Pin { __Name = peu_clk_ext; __Ppid = "bump143"; __XCoord = (1170,2070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_15; }
	}
	__Pin { __Name = dbg_dq_082; __Ppid = "bump144"; __XCoord = (1180,2080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_13; }
	}
	__Pin { __Name = niu_clk_ext_5; __Ppid = "bump144"; __XCoord = (1180,2080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_13; }
	}
	__Pin { __Name = dbg_dq_081; __Ppid = "bump145"; __XCoord = (1190,2090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_13; }
	}
	__Pin { __Name = niu_clk_ext_4; __Ppid = "bump145"; __XCoord = (1190,2090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_13; }
	}
	__Pin { __Name = dbg_dq_080; __Ppid = "bump147"; __XCoord = (1200,2100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_12; }
	}
	__Pin { __Name = niu_clk_ext_3; __Ppid = "bump147"; __XCoord = (1200,2100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_12; }
	}
	__Pin { __Name = dbg_dq_078; __Ppid = "bump148"; __XCoord = (1210,2110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }
	}
	__Pin { __Name = niu_clk_ext_1; __Ppid = "bump148"; __XCoord = (1210,2110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }
	}
	__Pin { __Name = dbg_dq_079; __Ppid = "bump149"; __XCoord = (1220,2120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; }
	}
	__Pin { __Name = niu_clk_ext_2; __Ppid = "bump149"; __XCoord = (1220,2120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; }
	}
	__Pin { __Name = dbg_dq_077; __Ppid = "bump150"; __XCoord = (1230,2130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_12; }
	}
	__Pin { __Name = niu_clk_ext_0; __Ppid = "bump150"; __XCoord = (1230,2130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_12; }
	}
	__Pin { __Name = dbg_dq_076; __Ppid = "bump153"; __XCoord = (1240,2140); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; }
	}
	__Pin { __Name = dbg_dq_074; __Ppid = "bump154"; __XCoord = (1250,2150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_11; }
	}
	__Pin { __Name = scan_enable; __Ppid = "bump154"; __XCoord = (1250,2150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_11; }
	}
	__Pin { __Name = dbg_dq_075; __Ppid = "bump155"; __XCoord = (1260,2160); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_15; }
	}
	__Pin { __Name = dbg_dq_073; __Ppid = "bump156"; __XCoord = (1270,2170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_14; }
	}
	__Pin { __Name = scan_out_30; __Ppid = "bump156"; __XCoord = (1270,2170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_14; }
	}
	__Pin { __Name = dbg_dq_072; __Ppid = "bump157"; __XCoord = (1280,2180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_14; }
	}
	__Pin { __Name = scan_out_29; __Ppid = "bump157"; __XCoord = (1280,2180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_14; }
	}
	__Pin { __Name = dbg_dq_159; __Ppid = "bump159"; __XCoord = (1290,2190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_0; }
	}
	__Pin { __Name = scan_out_31; __Ppid = "bump159"; __XCoord = (1290,2190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_0; }
	}
	__Pin { __Name = dbg_dq_071; __Ppid = "bump160"; __XCoord = (1300,2200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_14; }
	}
	__Pin { __Name = scan_out_28; __Ppid = "bump160"; __XCoord = (1300,2200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_14; }
	}
	__Pin { __Name = dbg_dq_158; __Ppid = "bump161"; __XCoord = (1310,2210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_0; }
	}
	__Pin { __Name = scan_in_31; __Ppid = "bump161"; __XCoord = (1310,2210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_0; }
	}
	__Pin { __Name = dbg_dq_070; __Ppid = "bump162"; __XCoord = (1320,2220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_0; }
	}
	__Pin { __Name = scan_out_27; __Ppid = "bump162"; __XCoord = (1320,2220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_0; }
	}
	__Pin { __Name = dbg_dq_069; __Ppid = "bump165"; __XCoord = (1330,2230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_0; }
	}
	__Pin { __Name = scan_out_26; __Ppid = "bump165"; __XCoord = (1330,2230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_0; }
	}
	__Pin { __Name = dbg_dq_067; __Ppid = "bump166"; __XCoord = (1340,2240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_14; }
	}
	__Pin { __Name = scan_out_24; __Ppid = "bump166"; __XCoord = (1340,2240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_14; }
	}
	__Pin { __Name = dbg_dq_068; __Ppid = "bump167"; __XCoord = (1350,2250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_0; }
	}
	__Pin { __Name = scan_out_25; __Ppid = "bump167"; __XCoord = (1350,2250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_0; }
	}
	__Pin { __Name = dbg_dq_066; __Ppid = "bump168"; __XCoord = (1360,2260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_0; }
	}
	__Pin { __Name = scan_out_23; __Ppid = "bump168"; __XCoord = (1360,2260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_0; }
	}
	__Pin { __Name = dbg_dq_065; __Ppid = "bump169"; __XCoord = (1370,2270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_14; }
	}
	__Pin { __Name = scan_out_22; __Ppid = "bump169"; __XCoord = (1370,2270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_14; }
	}
	__Pin { __Name = dbg_dq_064; __Ppid = "bump171"; __XCoord = (1380,2280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_14; }
	}
	__Pin { __Name = scan_out_21; __Ppid = "bump171"; __XCoord = (1380,2280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_14; }
	}
	__Pin { __Name = dbg_dq_062; __Ppid = "bump172"; __XCoord = (1390,2290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_0; }
	}
	__Pin { __Name = scan_out_19; __Ppid = "bump172"; __XCoord = (1390,2290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_0; }
	}
	__Pin { __Name = dbg_dq_063; __Ppid = "bump173"; __XCoord = (1400,2300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_14; }
	}
	__Pin { __Name = scan_out_20; __Ppid = "bump173"; __XCoord = (1400,2300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_14; }
	}
	__Pin { __Name = dbg_dq_061; __Ppid = "bump174"; __XCoord = (1410,2310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_14; }
	}
	__Pin { __Name = scan_out_18; __Ppid = "bump174"; __XCoord = (1410,2310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_14; }
	}
	__Pin { __Name = dbg_dq_060; __Ppid = "bump177"; __XCoord = (1420,2320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_14; }
	}
	__Pin { __Name = scan_out_17; __Ppid = "bump177"; __XCoord = (1420,2320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_14; }
	}
	__Pin { __Name = dbg_dq_058; __Ppid = "bump178"; __XCoord = (1430,2330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_14; }
	}
	__Pin { __Name = scan_out_15; __Ppid = "bump178"; __XCoord = (1430,2330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_14; }
	}
	__Pin { __Name = dbg_dq_059; __Ppid = "bump179"; __XCoord = (1440,2340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_14; }
	}
	__Pin { __Name = scan_out_16; __Ppid = "bump179"; __XCoord = (1440,2340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_14; }
	}
	__Pin { __Name = dbg_dq_057; __Ppid = "bump180"; __XCoord = (1450,2350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_14; }
	}
	__Pin { __Name = scan_out_14; __Ppid = "bump180"; __XCoord = (1450,2350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_14; }
	}
	__Pin { __Name = dbg_dq_056; __Ppid = "bump181"; __XCoord = (1460,2360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_0; }
	}
	__Pin { __Name = scan_out_13; __Ppid = "bump181"; __XCoord = (1460,2360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_0; }
	}
	__Pin { __Name = dbg_dq_055; __Ppid = "bump183"; __XCoord = (1470,2370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_0; }
	}
	__Pin { __Name = scan_out_12; __Ppid = "bump183"; __XCoord = (1470,2370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_0; }
	}
	__Pin { __Name = dbg_dq_053; __Ppid = "bump184"; __XCoord = (1480,2380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_0; }
	}
	__Pin { __Name = scan_out_10; __Ppid = "bump184"; __XCoord = (1480,2380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_0; }
	}
	__Pin { __Name = dbg_dq_054; __Ppid = "bump185"; __XCoord = (1490,2390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_0; }
	}
	__Pin { __Name = scan_out_11; __Ppid = "bump185"; __XCoord = (1490,2390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_0; }
	}
	__Pin { __Name = dbg_dq_052; __Ppid = "bump186"; __XCoord = (1500,2400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_0; }
	}
	__Pin { __Name = scan_out_09; __Ppid = "bump186"; __XCoord = (1500,2400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_0; }
	}
	__Pin { __Name = dbg_dq_051; __Ppid = "bump189"; __XCoord = (1510,2410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_14; }
	}
	__Pin { __Name = scan_out_08; __Ppid = "bump189"; __XCoord = (1510,2410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_14; }
	}
	__Pin { __Name = dbg_dq_049; __Ppid = "bump190"; __XCoord = (1520,2420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }
	}
	__Pin { __Name = scan_out_06; __Ppid = "bump190"; __XCoord = (1520,2420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }
	}
	__Pin { __Name = dbg_dq_050; __Ppid = "bump191"; __XCoord = (1530,2430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_0; }
	}
	__Pin { __Name = scan_out_07; __Ppid = "bump191"; __XCoord = (1530,2430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_0; }
	}
	__Pin { __Name = dbg_dq_048; __Ppid = "bump192"; __XCoord = (1540,2440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_14; }
	}
	__Pin { __Name = scan_out_05; __Ppid = "bump192"; __XCoord = (1540,2440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_14; }
	}
	__Pin { __Name = dbg_dq_047; __Ppid = "bump193"; __XCoord = (1550,2450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_0; }
	}
	__Pin { __Name = scan_out_04; __Ppid = "bump193"; __XCoord = (1550,2450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_0; }
	}
	__Pin { __Name = dbg_dq_046; __Ppid = "bump195"; __XCoord = (1560,2460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_14; }
	}
	__Pin { __Name = scan_out_03; __Ppid = "bump195"; __XCoord = (1560,2460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_14; }
	}
	__Pin { __Name = dbg_dq_044; __Ppid = "bump196"; __XCoord = (1570,2470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_0; }
	}
	__Pin { __Name = scan_out_01; __Ppid = "bump196"; __XCoord = (1570,2470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_0; }
	}
	__Pin { __Name = dbg_dq_045; __Ppid = "bump197"; __XCoord = (1580,2480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_14; }
	}
	__Pin { __Name = scan_out_02; __Ppid = "bump197"; __XCoord = (1580,2480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_14; }
	}
	__Pin { __Name = dbg_dq_043; __Ppid = "bump198"; __XCoord = (1590,2490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_0; }
	}
	__Pin { __Name = scan_out_00; __Ppid = "bump198"; __XCoord = (1590,2490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_0; }
	}
	__Pin { __Name = dbg_dq_042; __Ppid = "bump201"; __XCoord = (1600,2500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }
	}
	__Pin { __Name = dmo_sync; __Ppid = "bump201"; __XCoord = (1600,2500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }
	}
	__Pin { __Name = dbg_dq_040; __Ppid = "bump202"; __XCoord = (1610,2510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_15; }
	}
	__Pin { __Name = dmo_data_38; __Ppid = "bump202"; __XCoord = (1610,2510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_15; }
	}
	__Pin { __Name = dbg_dq_041; __Ppid = "bump203"; __XCoord = (1620,2520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_15; }
	}
	__Pin { __Name = dmo_data_39; __Ppid = "bump203"; __XCoord = (1620,2520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_15; }
	}
	__Pin { __Name = dbg_dq_039; __Ppid = "bump204"; __XCoord = (1630,2530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_15; }
	}
	__Pin { __Name = dmo_data_37; __Ppid = "bump204"; __XCoord = (1630,2530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_15; }
	}
	__Pin { __Name = dbg_dq_038; __Ppid = "bump205"; __XCoord = (1640,2540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_15; }
	}
	__Pin { __Name = dmo_data_36; __Ppid = "bump205"; __XCoord = (1640,2540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_15; }
	}
	__Pin { __Name = dbg_dq_037; __Ppid = "bump207"; __XCoord = (1650,2550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_13; }
	}
	__Pin { __Name = dmo_data_35; __Ppid = "bump207"; __XCoord = (1650,2550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_13; }
	}
	__Pin { __Name = dbg_dq_035; __Ppid = "bump208"; __XCoord = (1660,2560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_15; }
	}
	__Pin { __Name = dmo_data_33; __Ppid = "bump208"; __XCoord = (1660,2560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_15; }
	}
	__Pin { __Name = dbg_dq_036; __Ppid = "bump209"; __XCoord = (1670,2570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }
	}
	__Pin { __Name = dmo_data_34; __Ppid = "bump209"; __XCoord = (1670,2570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }
	}
	__Pin { __Name = dbg_dq_034; __Ppid = "bump210"; __XCoord = (1680,2580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_12; }
	}
	__Pin { __Name = dmo_data_32; __Ppid = "bump210"; __XCoord = (1680,2580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_12; }
	}
	__Pin { __Name = dbg_dq_033; __Ppid = "bump213"; __XCoord = (1690,2590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_15; }
	}
	__Pin { __Name = dmo_data_31; __Ppid = "bump213"; __XCoord = (1690,2590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_15; }
	}
	__Pin { __Name = dbg_dq_031; __Ppid = "bump214"; __XCoord = (1700,2600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_12; }
	}
	__Pin { __Name = dmo_data_29; __Ppid = "bump214"; __XCoord = (1700,2600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_12; }
	}
	__Pin { __Name = dbg_dq_032; __Ppid = "bump215"; __XCoord = (1710,2610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }
	}
	__Pin { __Name = dmo_data_30; __Ppid = "bump215"; __XCoord = (1710,2610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }
	}
	__Pin { __Name = dbg_dq_030; __Ppid = "bump216"; __XCoord = (1720,2620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_15; }
	}
	__Pin { __Name = dmo_data_28; __Ppid = "bump216"; __XCoord = (1720,2620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_15; }
	}
	__Pin { __Name = dbg_dq_029; __Ppid = "bump217"; __XCoord = (1730,2630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_1; }
	}
	__Pin { __Name = dmo_data_27; __Ppid = "bump217"; __XCoord = (1730,2630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_1; }
	}
	__Pin { __Name = dbg_dq_028; __Ppid = "bump219"; __XCoord = (1740,2640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_13; }
	}
	__Pin { __Name = dmo_data_26; __Ppid = "bump219"; __XCoord = (1740,2640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_13; }
	}
	__Pin { __Name = dbg_dq_026; __Ppid = "bump220"; __XCoord = (1750,2650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_1; }
	}
	__Pin { __Name = dmo_data_24; __Ppid = "bump220"; __XCoord = (1750,2650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_1; }
	}
	__Pin { __Name = dbg_dq_027; __Ppid = "bump221"; __XCoord = (1760,2660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }
	}
	__Pin { __Name = dmo_data_25; __Ppid = "bump221"; __XCoord = (1760,2660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }
	}
	__Pin { __Name = dbg_dq_025; __Ppid = "bump222"; __XCoord = (1770,2670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_1; }
	}
	__Pin { __Name = dmo_data_23; __Ppid = "bump222"; __XCoord = (1770,2670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_1; }
	}
	__Pin { __Name = dbg_dq_024; __Ppid = "bump225"; __XCoord = (1780,2680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_13; }
	}
	__Pin { __Name = dmo_data_22; __Ppid = "bump225"; __XCoord = (1780,2680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_13; }
	}
	__Pin { __Name = dbg_dq_022; __Ppid = "bump226"; __XCoord = (1790,2690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_1; }
	}
	__Pin { __Name = dmo_data_20; __Ppid = "bump226"; __XCoord = (1790,2690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_1; }
	}
	__Pin { __Name = dbg_dq_023; __Ppid = "bump227"; __XCoord = (1800,2700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }
	}
	__Pin { __Name = dmo_data_21; __Ppid = "bump227"; __XCoord = (1800,2700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }
	}
	__Pin { __Name = dbg_dq_021; __Ppid = "bump228"; __XCoord = (1810,2710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_12; }
	}
	__Pin { __Name = dmo_data_19; __Ppid = "bump228"; __XCoord = (1810,2710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_12; }
	}
	__Pin { __Name = dbg_dq_020; __Ppid = "bump229"; __XCoord = (1820,2720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_15; }
	}
	__Pin { __Name = dmo_data_18; __Ppid = "bump229"; __XCoord = (1820,2720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_15; }
	}
	__Pin { __Name = dbg_dq_019; __Ppid = "bump231"; __XCoord = (1830,2730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_10; }
	}
	__Pin { __Name = dmo_data_17; __Ppid = "bump231"; __XCoord = (1830,2730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_10; }
	}
	__Pin { __Name = dbg_dq_017; __Ppid = "bump232"; __XCoord = (1840,2740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_13; }
	}
	__Pin { __Name = dmo_data_15; __Ppid = "bump232"; __XCoord = (1840,2740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_13; }
	}
	__Pin { __Name = dbg_dq_018; __Ppid = "bump233"; __XCoord = (1850,2750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }
	}
	__Pin { __Name = dmo_data_16; __Ppid = "bump233"; __XCoord = (1850,2750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }
	}
	__Pin { __Name = dbg_dq_016; __Ppid = "bump234"; __XCoord = (1860,2760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_11; }
	}
	__Pin { __Name = dmo_data_14; __Ppid = "bump234"; __XCoord = (1860,2760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_11; }
	}
	__Pin { __Name = dbg_dq_015; __Ppid = "bump237"; __XCoord = (1870,2770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_12; }
	}
	__Pin { __Name = dmo_data_13; __Ppid = "bump237"; __XCoord = (1870,2770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_12; }
	}
	__Pin { __Name = dbg_dq_013; __Ppid = "bump238"; __XCoord = (1880,2780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_15; }
	}
	__Pin { __Name = dmo_data_11; __Ppid = "bump238"; __XCoord = (1880,2780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_15; }
	}
	__Pin { __Name = dbg_dq_014; __Ppid = "bump239"; __XCoord = (1890,2790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }
	}
	__Pin { __Name = dmo_data_12; __Ppid = "bump239"; __XCoord = (1890,2790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }
	}
	__Pin { __Name = dbg_dq_012; __Ppid = "bump240"; __XCoord = (1900,2800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }
	}
	__Pin { __Name = dmo_data_10; __Ppid = "bump240"; __XCoord = (1900,2800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }
	}
	__Pin { __Name = dbg_dq_011; __Ppid = "bump241"; __XCoord = (1910,2810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_11; }
	}
	__Pin { __Name = dmo_data_09; __Ppid = "bump241"; __XCoord = (1910,2810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_11; }
	}
	__Pin { __Name = dbg_dq_010; __Ppid = "bump243"; __XCoord = (1920,2820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_13; }
	}
	__Pin { __Name = dmo_data_08; __Ppid = "bump243"; __XCoord = (1920,2820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_13; }
	}
	__Pin { __Name = dbg_dq_008; __Ppid = "bump244"; __XCoord = (1930,2830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_12; }
	}
	__Pin { __Name = dmo_data_06; __Ppid = "bump244"; __XCoord = (1930,2830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_12; }
	}
	__Pin { __Name = dbg_dq_009; __Ppid = "bump245"; __XCoord = (1940,2840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }
	}
	__Pin { __Name = dmo_data_07; __Ppid = "bump245"; __XCoord = (1940,2840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }
	}
	__Pin { __Name = dbg_dq_007; __Ppid = "bump246"; __XCoord = (1950,2850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_9; }
	}
	__Pin { __Name = dmo_data_05; __Ppid = "bump246"; __XCoord = (1950,2850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_9; }
	}
	__Pin { __Name = dbg_dq_006; __Ppid = "bump249"; __XCoord = (1960,2860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_13; }
	}
	__Pin { __Name = dmo_data_04; __Ppid = "bump249"; __XCoord = (1960,2860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_13; }
	}
	__Pin { __Name = dbg_dq_004; __Ppid = "bump250"; __XCoord = (1970,2870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_15; }
	}
	__Pin { __Name = dmo_data_02; __Ppid = "bump250"; __XCoord = (1970,2870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_15; }
	}
	__Pin { __Name = dbg_dq_005; __Ppid = "bump251"; __XCoord = (1980,2880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_1; }
	}
	__Pin { __Name = dmo_data_03; __Ppid = "bump251"; __XCoord = (1980,2880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_1; }
	}
	__Pin { __Name = dbg_dq_003; __Ppid = "bump252"; __XCoord = (1990,2890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }
	}
	__Pin { __Name = dmo_data_01; __Ppid = "bump252"; __XCoord = (1990,2890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }
	}
	__Pin { __Name = dbg_dq_002; __Ppid = "bump253"; __XCoord = (2000,2900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_12; }
	}
	__Pin { __Name = dmo_data_00; __Ppid = "bump253"; __XCoord = (2000,2900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_12; }
	}
	__Pin { __Name = dbg_dq_001; __Ppid = "bump255"; __XCoord = (2010,2910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_13; }
	}
	__Pin { __Name = mbist_fail; __Ppid = "bump255"; __XCoord = (2010,2910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_13; }
	}
	__Pin { __Name = spare_0; __Ppid = "bump256"; __XCoord = (2020,2920); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_1; }
	}
	__Pin { __Name = dbg_dq_000; __Ppid = "bump257"; __XCoord = (2030,2930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_5; }
	}
	__Pin { __Name = mbist_done; __Ppid = "bump257"; __XCoord = (2030,2930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_5; }
	}
	__Pin { __Name = spare_1; __Ppid = "bump258"; __XCoord = (2040,2940); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_8; }
	}
	__Pin { __Name = pll_cmp_bypass; __Ppid = "bump261"; __XCoord = (2050,2950); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_11; }
	}
	__Pin { __Name = testclkr; __Ppid = "bump262"; __XCoord = (2060,2960); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_15; }
	}
	__Pin { __Name = divider_bypass; __Ppid = "bump263"; __XCoord = (2070,2970); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_6; }
	}
	__Pin { __Name = testclkt; __Ppid = "bump264"; __XCoord = (2080,2980); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; }
	}
	__Pin { __Name = stciclk; __Ppid = "bump265"; __XCoord = (2090,2990); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_1; }
	}
	__Pin { __Name = stcicfg_0; __Ppid = "bump267"; __XCoord = (2100,3000); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_15; }
	}
	__Pin { __Name = stcid; __Ppid = "bump268"; __XCoord = (2110,3010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_10; }
	}
	__Pin { __Name = stcicfg_1; __Ppid = "bump269"; __XCoord = (2120,3020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_7; }
	}
	__Pin { __Name = stciq; __Ppid = "bump270"; __XCoord = (2130,3030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; }
	}
	__Pin { __Name = testmode; __Ppid = "bump273"; __XCoord = (2140,3040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_10; }
	}
	__Pin { __Name = tms; __Ppid = "bump274"; __XCoord = (2150,3050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_1; }
	}
	__Pin { __Name = trst_l; __Ppid = "bump275"; __XCoord = (2160,3060); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_1; }
	}
	__Pin { __Name = tdo; __Ppid = "bump276"; __XCoord = (2170,3070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_9; }
	}
	__Pin { __Name = tdi; __Ppid = "bump277"; __XCoord = (2180,3080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_1; }
	}
	__Pin { __Name = tck; __Ppid = "bump279"; __XCoord = (2190,3090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_15; }
	}
	__Pin { __Name = xaui1_link_led; __Ppid = "bump280"; __XCoord = (2200,3100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_8; }
	}
	__Pin { __Name = pgrm_en; __Ppid = "bump281"; __XCoord = (2210,3110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_4; }
	}
	__Pin { __Name = xaui1_act_led; __Ppid = "bump282"; __XCoord = (2220,3120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_1; }
	}
	__Pin { __Name = xaui0_link_led; __Ppid = "bump285"; __XCoord = (2230,3130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_11; }
	}
	__Pin { __Name = xaui_mdio; __Ppid = "bump286"; __XCoord = (2240,3140); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_10; }
	}
	__Pin { __Name = xaui0_act_led; __Ppid = "bump287"; __XCoord = (2250,3150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_15; }
	}
	__Pin { __Name = xaui_mdc; __Ppid = "bump288"; __XCoord = (2260,3160); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_13; }
	}
	__Pin { __Name = fbdimm2a_tx_p_8; __Ppid = "bump292"; __XCoord = (2270,3170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; }
	}
	__Pin { __Name = fbdimm2a_rx_n_11; __Ppid = "bump293"; __XCoord = (2280,3180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_3; }
	}
	__Pin { __Name = fbdimm2a_tx_n_8; __Ppid = "bump295"; __XCoord = (2290,3190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }
	}
	__Pin { __Name = fbdimm2a_rx_p_11; __Ppid = "bump296"; __XCoord = (2300,3200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot79.DP_2; }
	}
	__Pin { __Name = fbdimm2a_tx_n_5; __Ppid = "bump320"; __XCoord = (2310,3210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_9; }
	}
	__Pin { __Name = fbdimm2a_rx_p_8; __Ppid = "bump321"; __XCoord = (2320,3220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; }
	}
	__Pin { __Name = fbdimm2a_tx_p_5; __Ppid = "bump322"; __XCoord = (2330,3230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_8; }
	}
	__Pin { __Name = fbdimm2a_rx_n_8; __Ppid = "bump323"; __XCoord = (2340,3240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; }
	}
	__Pin { __Name = fbdimm2a_tx_p_9; __Ppid = "bump327"; __XCoord = (2350,3250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_6; }
	}
	__Pin { __Name = fbdimm2a_rx_n_7; __Ppid = "bump328"; __XCoord = (2360,3260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; }
	}
	__Pin { __Name = fbdimm2a_tx_n_9; __Ppid = "bump330"; __XCoord = (2370,3270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_7; }
	}
	__Pin { __Name = fbdimm2a_rx_p_7; __Ppid = "bump331"; __XCoord = (2380,3280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_2; }
	}
	__Pin { __Name = fbdimm2a_rx_n_12; __Ppid = "bump335"; __XCoord = (2390,3290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_5; }
	}
	__Pin { __Name = fbdimm2a_rx_p_6; __Ppid = "bump336"; __XCoord = (2400,3300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; }
	}
	__Pin { __Name = fbdimm2a_rx_p_12; __Ppid = "bump337"; __XCoord = (2410,3310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_4; }
	}
	__Pin { __Name = fbdimm2a_rx_n_6; __Ppid = "bump338"; __XCoord = (2420,3320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; }
	}
	__Pin { __Name = fbdimm2a_amux_1; __Ppid = "bump344"; __XCoord = (2430,3330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_12; }
	}
	__Pin { __Name = fbdimm2a_rx_p_13; __Ppid = "bump347"; __XCoord = (2440,3340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; }
	}
	__Pin { __Name = fbdimm2a_rx_n_5; __Ppid = "bump348"; __XCoord = (2450,3350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_3; }
	}
	__Pin { __Name = fbdimm2a_rx_n_13; __Ppid = "bump350"; __XCoord = (2460,3360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; }
	}
	__Pin { __Name = fbdimm2a_rx_p_5; __Ppid = "bump351"; __XCoord = (2470,3370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_2; }
	}
	__Pin { __Name = fbdimm2a_tx_n_4; __Ppid = "bump355"; __XCoord = (2480,3380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_7; }
	}
	__Pin { __Name = fbdimm2a_rx_p_4; __Ppid = "bump356"; __XCoord = (2490,3390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_6; }
	}
	__Pin { __Name = fbdimm2a_tx_p_4; __Ppid = "bump357"; __XCoord = (2500,3400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_6; }
	}
	__Pin { __Name = fbdimm2a_rx_n_4; __Ppid = "bump358"; __XCoord = (2510,3410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_7; }
	}
	__Pin { __Name = fbdimm2a_tx_p_3; __Ppid = "bump362"; __XCoord = (2520,3420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_8; }
	}
	__Pin { __Name = fbdimm2a_rx_n_3; __Ppid = "bump363"; __XCoord = (2530,3430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_5; }
	}
	__Pin { __Name = fbdimm2a_tx_n_3; __Ppid = "bump365"; __XCoord = (2540,3440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_9; }
	}
	__Pin { __Name = fbdimm2a_rx_p_3; __Ppid = "bump366"; __XCoord = (2550,3450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_4; }
	}
	__Pin { __Name = fbdimm2a_tx_n_0; __Ppid = "bump390"; __XCoord = (2560,3460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_9; }
	}
	__Pin { __Name = fbdimm2a_rx_p_0; __Ppid = "bump391"; __XCoord = (2570,3470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_4; }
	}
	__Pin { __Name = fbdimm2a_tx_p_0; __Ppid = "bump392"; __XCoord = (2580,3480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_8; }
	}
	__Pin { __Name = fbdimm2a_rx_n_0; __Ppid = "bump393"; __XCoord = (2590,3490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_5; }
	}
	__Pin { __Name = fbdimm2b_tx_p_8; __Ppid = "bump397"; __XCoord = (2600,3500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_6; }
	}
	__Pin { __Name = fbdimm2b_rx_n_11; __Ppid = "bump398"; __XCoord = (2610,3510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_3; }
	}
	__Pin { __Name = fbdimm2b_tx_n_8; __Ppid = "bump400"; __XCoord = (2620,3520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_7; }
	}
	__Pin { __Name = fbdimm2b_rx_p_11; __Ppid = "bump401"; __XCoord = (2630,3530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_2; }
	}
	__Pin { __Name = fbdimm2b_tx_n_5; __Ppid = "bump425"; __XCoord = (2640,3540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_9; }
	}
	__Pin { __Name = fbdimm2b_rx_p_8; __Ppid = "bump426"; __XCoord = (2650,3550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_2; }
	}
	__Pin { __Name = fbdimm2b_tx_p_5; __Ppid = "bump427"; __XCoord = (2660,3560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_8; }
	}
	__Pin { __Name = fbdimm2b_rx_n_8; __Ppid = "bump428"; __XCoord = (2670,3570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_3; }
	}
	__Pin { __Name = fbdimm2b_tx_p_9; __Ppid = "bump432"; __XCoord = (2680,3580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_10; }
	}
	__Pin { __Name = fbdimm2b_rx_n_7; __Ppid = "bump433"; __XCoord = (2690,3590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_5; }
	}
	__Pin { __Name = fbdimm2b_tx_n_9; __Ppid = "bump435"; __XCoord = (2700,3600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_11; }
	}
	__Pin { __Name = fbdimm2b_rx_p_7; __Ppid = "bump436"; __XCoord = (2710,3610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_4; }
	}
	__Pin { __Name = fbdimm2b_tx_n_4; __Ppid = "bump460"; __XCoord = (2720,3620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_9; }
	}
	__Pin { __Name = fbdimm2b_rx_p_4; __Ppid = "bump461"; __XCoord = (2730,3630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_4; }
	}
	__Pin { __Name = fbdimm2b_tx_p_4; __Ppid = "bump462"; __XCoord = (2740,3640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_8; }
	}
	__Pin { __Name = fbdimm2b_rx_n_4; __Ppid = "bump463"; __XCoord = (2750,3650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_5; }
	}
	__Pin { __Name = fbdimm2b_tx_p_3; __Ppid = "bump467"; __XCoord = (2760,3660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_10; }
	}
	__Pin { __Name = fbdimm2b_rx_n_3; __Ppid = "bump468"; __XCoord = (2770,3670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_3; }
	}
	__Pin { __Name = fbdimm2b_tx_n_3; __Ppid = "bump470"; __XCoord = (2780,3680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_11; }
	}
	__Pin { __Name = fbdimm2b_rx_p_3; __Ppid = "bump471"; __XCoord = (2790,3690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_2; }
	}
	__Pin { __Name = fbdimm2b_tx_n_0; __Ppid = "bump495"; __XCoord = (2800,3700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_11; }
	}
	__Pin { __Name = fbdimm2b_rx_p_0; __Ppid = "bump496"; __XCoord = (2810,3710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_2; }
	}
	__Pin { __Name = fbdimm2b_tx_p_0; __Ppid = "bump497"; __XCoord = (2820,3720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_10; }
	}
	__Pin { __Name = fbdimm2b_rx_n_0; __Ppid = "bump498"; __XCoord = (2830,3730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_3; }
	}
	__Pin { __Name = fbdimm2_refclk_p; __Ppid = "bump502"; __XCoord = (2840,3740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_6; }
	}
	__Pin { __Name = fbdimm2_refclk_n; __Ppid = "bump503"; __XCoord = (2850,3750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_7; }
	}
	__Pin { __Name = fbdimm3a_tx_p_8; __Ppid = "bump507"; __XCoord = (2860,3760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_8; }
	}
	__Pin { __Name = fbdimm3a_rx_n_11; __Ppid = "bump508"; __XCoord = (2870,3770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_7; }
	}
	__Pin { __Name = fbdimm3a_tx_n_8; __Ppid = "bump510"; __XCoord = (2880,3780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_9; }
	}
	__Pin { __Name = fbdimm3a_rx_p_11; __Ppid = "bump511"; __XCoord = (2890,3790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot84.DP_6; }
	}
	__Pin { __Name = fbdimm3a_tx_n_5; __Ppid = "bump535"; __XCoord = (2900,3800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_9; }
	}
	__Pin { __Name = fbdimm3a_rx_p_8; __Ppid = "bump536"; __XCoord = (2910,3810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_2; }
	}
	__Pin { __Name = fbdimm3a_tx_p_5; __Ppid = "bump537"; __XCoord = (2920,3820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_8; }
	}
	__Pin { __Name = fbdimm3a_rx_n_8; __Ppid = "bump538"; __XCoord = (2930,3830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_3; }
	}
	__Pin { __Name = fbdimm3a_tx_p_9; __Ppid = "bump542"; __XCoord = (2940,3840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_6; }
	}
	__Pin { __Name = fbdimm3a_rx_n_7; __Ppid = "bump543"; __XCoord = (2950,3850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_5; }
	}
	__Pin { __Name = fbdimm3a_tx_n_9; __Ppid = "bump545"; __XCoord = (2960,3860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_7; }
	}
	__Pin { __Name = fbdimm3a_rx_p_7; __Ppid = "bump546"; __XCoord = (2970,3870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_4; }
	}
	__Pin { __Name = fbdimm3a_tx_n_4; __Ppid = "bump570"; __XCoord = (2980,3880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_11; }
	}
	__Pin { __Name = fbdimm3a_rx_p_4; __Ppid = "bump571"; __XCoord = (2990,3890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_6; }
	}
	__Pin { __Name = fbdimm3a_tx_p_4; __Ppid = "bump572"; __XCoord = (3000,3900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_10; }
	}
	__Pin { __Name = fbdimm3a_rx_n_4; __Ppid = "bump573"; __XCoord = (3010,3910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_7; }
	}
	__Pin { __Name = fbdimm3a_tx_p_3; __Ppid = "bump577"; __XCoord = (3020,3920); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_10; }
	}
	__Pin { __Name = fbdimm3a_rx_n_3; __Ppid = "bump578"; __XCoord = (3030,3930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_5; }
	}
	__Pin { __Name = fbdimm3a_tx_n_3; __Ppid = "bump580"; __XCoord = (3040,3940); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_11; }
	}
	__Pin { __Name = fbdimm3a_rx_p_3; __Ppid = "bump581"; __XCoord = (3050,3950); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_4; }
	}
	__Pin { __Name = fbdimm3a_tx_p_1; __Ppid = "bump597"; __XCoord = (3060,3960); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_8; }
	}
	__Pin { __Name = fbdimm3a_rx_n_1; __Ppid = "bump598"; __XCoord = (3070,3970); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_5; }
	}
	__Pin { __Name = fbdimm3a_tx_n_1; __Ppid = "bump600"; __XCoord = (3080,3980); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_9; }
	}
	__Pin { __Name = fbdimm3a_rx_p_1; __Ppid = "bump601"; __XCoord = (3090,3990); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_4; }
	}
	__Pin { __Name = fbdimm3a_tx_n_0; __Ppid = "bump605"; __XCoord = (3100,4000); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_11; }
	}
	__Pin { __Name = fbdimm3a_rx_p_0; __Ppid = "bump606"; __XCoord = (3110,4010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_2; }
	}
	__Pin { __Name = fbdimm3a_tx_p_0; __Ppid = "bump607"; __XCoord = (3120,4020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_10; }
	}
	__Pin { __Name = fbdimm3a_rx_n_0; __Ppid = "bump608"; __XCoord = (3130,4030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_3; }
	}
	__Pin { __Name = fbdimm3_refclk_p; __Ppid = "bump615"; __XCoord = (3140,4040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_2; }
	}
	__Pin { __Name = fbdimm3_refclk_n; __Ppid = "bump616"; __XCoord = (3150,4050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_3; }
	}
	__Pin { __Name = fbdimm3b_tx_p_8; __Ppid = "bump620"; __XCoord = (3160,4060); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_12; }
	}
	__Pin { __Name = fbdimm3b_rx_n_11; __Ppid = "bump621"; __XCoord = (3170,4070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_7; }
	}
	__Pin { __Name = fbdimm3b_tx_n_8; __Ppid = "bump623"; __XCoord = (3180,4080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_13; }
	}
	__Pin { __Name = fbdimm3b_rx_p_11; __Ppid = "bump624"; __XCoord = (3190,4090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_6; }
	}
	__Pin { __Name = fbdimm3b_tx_n_7; __Ppid = "bump628"; __XCoord = (3200,4100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_11; }
	}
	__Pin { __Name = fbdimm3b_rx_p_10; __Ppid = "bump629"; __XCoord = (3210,4110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_4; }
	}
	__Pin { __Name = fbdimm3b_tx_p_7; __Ppid = "bump630"; __XCoord = (3220,4120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_10; }
	}
	__Pin { __Name = fbdimm3b_rx_n_10; __Ppid = "bump631"; __XCoord = (3230,4130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_5; }
	}
	__Pin { __Name = fbdimm3b_tx_n_5; __Ppid = "bump648"; __XCoord = (3240,4140); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_9; }
	}
	__Pin { __Name = fbdimm3b_rx_p_8; __Ppid = "bump649"; __XCoord = (3250,4150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_6; }
	}
	__Pin { __Name = fbdimm3b_tx_p_5; __Ppid = "bump650"; __XCoord = (3260,4160); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_8; }
	}
	__Pin { __Name = fbdimm3b_rx_n_8; __Ppid = "bump651"; __XCoord = (3270,4170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_7; }
	}
	__Pin { __Name = fbdimm3b_tx_p_9; __Ppid = "bump655"; __XCoord = (3280,4180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_10; }
	}
	__Pin { __Name = fbdimm3b_rx_n_7; __Ppid = "bump656"; __XCoord = (3290,4190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_5; }
	}
	__Pin { __Name = fbdimm3b_tx_n_9; __Ppid = "bump658"; __XCoord = (3300,4200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_11; }
	}
	__Pin { __Name = fbdimm3b_rx_p_7; __Ppid = "bump659"; __XCoord = (3310,4210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_4; }
	}
	__Pin { __Name = fbdimm3b_tx_n_4; __Ppid = "bump683"; __XCoord = (3320,4220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_9; }
	}
	__Pin { __Name = fbdimm3b_rx_p_4; __Ppid = "bump684"; __XCoord = (3330,4230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_2; }
	}
	__Pin { __Name = fbdimm3b_tx_p_4; __Ppid = "bump685"; __XCoord = (3340,4240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_8; }
	}
	__Pin { __Name = fbdimm3b_rx_n_4; __Ppid = "bump686"; __XCoord = (3350,4250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_3; }
	}
	__Pin { __Name = fbdimm3b_tx_p_3; __Ppid = "bump690"; __XCoord = (3360,4260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_12; }
	}
	__Pin { __Name = fbdimm3b_rx_n_3; __Ppid = "bump691"; __XCoord = (3370,4270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_9; }
	}
	__Pin { __Name = fbdimm3b_tx_n_3; __Ppid = "bump693"; __XCoord = (3380,4280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_13; }
	}
	__Pin { __Name = fbdimm3b_rx_p_3; __Ppid = "bump694"; __XCoord = (3390,4290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_8; }
	}
	__Pin { __Name = fbdimm3b_tx_p_1; __Ppid = "bump710"; __XCoord = (3400,4300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_12; }
	}
	__Pin { __Name = fbdimm3b_rx_n_1; __Ppid = "bump711"; __XCoord = (3410,4310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_3; }
	}
	__Pin { __Name = fbdimm3b_tx_n_1; __Ppid = "bump713"; __XCoord = (3420,4320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_13; }
	}
	__Pin { __Name = fbdimm3b_rx_p_1; __Ppid = "bump714"; __XCoord = (3430,4330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_2; }
	}
	__Pin { __Name = fbdimm3b_tx_n_0; __Ppid = "bump718"; __XCoord = (3440,4340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_7; }
	}
	__Pin { __Name = fbdimm3b_rx_p_0; __Ppid = "bump719"; __XCoord = (3450,4350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_4; }
	}
	__Pin { __Name = fbdimm3b_tx_p_0; __Ppid = "bump720"; __XCoord = (3460,4360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_6; }
	}
	__Pin { __Name = fbdimm3b_rx_n_0; __Ppid = "bump721"; __XCoord = (3470,4370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_5; }
	}
	__Pin { __Name = xaui1_tx_p_3; __Ppid = "bump728"; __XCoord = (3480,4380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_10; }
	}
	__Pin { __Name = xaui1_rx_n_3; __Ppid = "bump729"; __XCoord = (3490,4390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_3; }
	}
	__Pin { __Name = xaui1_tx_n_3; __Ppid = "bump731"; __XCoord = (3500,4400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_11; }
	}
	__Pin { __Name = xaui1_rx_p_3; __Ppid = "bump732"; __XCoord = (3510,4410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_2; }
	}
	__Pin { __Name = xaui1_tx_n_0; __Ppid = "bump756"; __XCoord = (3520,4420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_13; }
	}
	__Pin { __Name = xaui1_rx_p_0; __Ppid = "bump757"; __XCoord = (3530,4430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_4; }
	}
	__Pin { __Name = xaui1_tx_p_0; __Ppid = "bump758"; __XCoord = (3540,4440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_12; }
	}
	__Pin { __Name = xaui1_rx_n_0; __Ppid = "bump759"; __XCoord = (3550,4450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_5; }
	}
	__Pin { __Name = xaui0_refclk_p; __Ppid = "bump763"; __XCoord = (3560,4460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_8; }
	}
	__Pin { __Name = xaui0_refclk_n; __Ppid = "bump764"; __XCoord = (3570,4470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_9; }
	}
	__Pin { __Name = xaui0_tx_p_3; __Ppid = "bump768"; __XCoord = (3580,4480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_8; }
	}
	__Pin { __Name = xaui0_rx_n_3; __Ppid = "bump769"; __XCoord = (3590,4490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_3; }
	}
	__Pin { __Name = xaui0_tx_n_3; __Ppid = "bump771"; __XCoord = (3600,4500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_9; }
	}
	__Pin { __Name = xaui0_rx_p_3; __Ppid = "bump772"; __XCoord = (3610,4510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_2; }
	}
	__Pin { __Name = xaui0_tx_n_2; __Ppid = "bump776"; __XCoord = (3620,4520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_7; }
	}
	__Pin { __Name = xaui0_rx_p_2; __Ppid = "bump777"; __XCoord = (3630,4530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_6; }
	}
	__Pin { __Name = xaui0_tx_p_2; __Ppid = "bump778"; __XCoord = (3640,4540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_6; }
	}
	__Pin { __Name = xaui0_rx_n_2; __Ppid = "bump779"; __XCoord = (3650,4550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_7; }
	}
	__Pin { __Name = xaui0_amux; __Ppid = "bump780"; __XCoord = (3660,4560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_1; }
	}
	__Pin { __Name = xaui0_tx_p_1; __Ppid = "bump788"; __XCoord = (3670,4570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_10; }
	}
	__Pin { __Name = xaui0_rx_n_1; __Ppid = "bump789"; __XCoord = (3680,4580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_5; }
	}
	__Pin { __Name = xaui0_tx_n_1; __Ppid = "bump791"; __XCoord = (3690,4590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_11; }
	}
	__Pin { __Name = xaui0_rx_p_1; __Ppid = "bump792"; __XCoord = (3700,4600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_4; }
	}
	__Pin { __Name = xaui0_tx_n_0; __Ppid = "bump796"; __XCoord = (3710,4610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_13; }
	}
	__Pin { __Name = xaui0_rx_p_0; __Ppid = "bump797"; __XCoord = (3720,4620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_2; }
	}
	__Pin { __Name = xaui0_tx_p_0; __Ppid = "bump798"; __XCoord = (3730,4630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_12; }
	}
	__Pin { __Name = xaui0_rx_n_0; __Ppid = "bump799"; __XCoord = (3740,4640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_3; }
	}
	__Pin { __Name = pex_tx_p_7; __Ppid = "bump806"; __XCoord = (3750,4650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_10; }
	}
	__Pin { __Name = pex_rx_n_7; __Ppid = "bump807"; __XCoord = (3760,4660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_5; }
	}
	__Pin { __Name = pex_tx_n_7; __Ppid = "bump809"; __XCoord = (3770,4670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_11; }
	}
	__Pin { __Name = pex_rx_p_7; __Ppid = "bump810"; __XCoord = (3780,4680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_4; }
	}
	__Pin { __Name = pex_tx_n_4; __Ppid = "bump834"; __XCoord = (3790,4690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_9; }
	}
	__Pin { __Name = pex_rx_p_4; __Ppid = "bump835"; __XCoord = (3800,4700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_6; }
	}
	__Pin { __Name = pex_tx_p_4; __Ppid = "bump836"; __XCoord = (3810,4710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_8; }
	}
	__Pin { __Name = pex_rx_n_4; __Ppid = "bump837"; __XCoord = (3820,4720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_7; }
	}
	__Pin { __Name = pex_refclk_p; __Ppid = "bump841"; __XCoord = (3830,4730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_8; }
	}
	__Pin { __Name = pex_refclk_n; __Ppid = "bump842"; __XCoord = (3840,4740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_9; }
	}
	__Pin { __Name = pex_tx_p_3; __Ppid = "bump846"; __XCoord = (3850,4750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_12; }
	}
	__Pin { __Name = pex_rx_n_3; __Ppid = "bump847"; __XCoord = (3860,4760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_5; }
	}
	__Pin { __Name = pex_tx_n_3; __Ppid = "bump849"; __XCoord = (3870,4770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_13; }
	}
	__Pin { __Name = pex_rx_p_3; __Ppid = "bump850"; __XCoord = (3880,4780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_4; }
	}
	__Pin { __Name = pex_tx_n_2; __Ppid = "bump854"; __XCoord = (3890,4790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_13; }
	}
	__Pin { __Name = pex_rx_p_2; __Ppid = "bump855"; __XCoord = (3900,4800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_2; }
	}
	__Pin { __Name = pex_tx_p_2; __Ppid = "bump856"; __XCoord = (3910,4810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_12; }
	}
	__Pin { __Name = pex_rx_n_2; __Ppid = "bump857"; __XCoord = (3920,4820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_3; }
	}
	__Pin { __Name = pex_amux_0; __Ppid = "bump858"; __XCoord = (3930,4830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_15; }
	}
	__Pin { __Name = pex_tx_p_1; __Ppid = "bump866"; __XCoord = (3940,4840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_10; }
	}
	__Pin { __Name = pex_rx_n_1; __Ppid = "bump867"; __XCoord = (3950,4850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_7; }
	}
	__Pin { __Name = pex_tx_n_1; __Ppid = "bump869"; __XCoord = (3960,4860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_11; }
	}
	__Pin { __Name = pex_rx_p_1; __Ppid = "bump870"; __XCoord = (3970,4870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_6; }
	}
	__Pin { __Name = pex_tx_n_0; __Ppid = "bump874"; __XCoord = (3980,4880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_13; }
	}
	__Pin { __Name = pex_rx_p_0; __Ppid = "bump875"; __XCoord = (3990,4890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_4; }
	}
	__Pin { __Name = pex_tx_p_0; __Ppid = "bump876"; __XCoord = (4000,4900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_12; }
	}
	__Pin { __Name = pex_rx_n_0; __Ppid = "bump877"; __XCoord = (4010,4910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_5; }
	}
	__Pin { __Name = fbdimm1b_tx_p_8; __Ppid = "bump884"; __XCoord = (4020,4920); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_10; }
	}
	__Pin { __Name = fbdimm1b_rx_n_11; __Ppid = "bump885"; __XCoord = (4030,4930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_3; }
	}
	__Pin { __Name = fbdimm1b_tx_n_8; __Ppid = "bump887"; __XCoord = (4040,4940); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_11; }
	}
	__Pin { __Name = fbdimm1b_rx_p_11; __Ppid = "bump888"; __XCoord = (4050,4950); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_2; }
	}
	__Pin { __Name = fbdimm1b_tx_n_7; __Ppid = "bump892"; __XCoord = (4060,4960); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_9; }
	}
	__Pin { __Name = fbdimm1b_rx_p_10; __Ppid = "bump893"; __XCoord = (4070,4970); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_2; }
	}
	__Pin { __Name = fbdimm1b_tx_p_7; __Ppid = "bump894"; __XCoord = (4080,4980); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_8; }
	}
	__Pin { __Name = fbdimm1b_rx_n_10; __Ppid = "bump895"; __XCoord = (4090,4990); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_3; }
	}
	__Pin { __Name = fbdimm1b_tx_n_5; __Ppid = "bump912"; __XCoord = (4100,5000); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_7; }
	}
	__Pin { __Name = fbdimm1b_rx_p_8; __Ppid = "bump913"; __XCoord = (4110,5010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_6; }
	}
	__Pin { __Name = fbdimm1b_tx_p_5; __Ppid = "bump914"; __XCoord = (4120,5020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_6; }
	}
	__Pin { __Name = fbdimm1b_rx_n_8; __Ppid = "bump915"; __XCoord = (4130,5030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_7; }
	}
	__Pin { __Name = fbdimm1b_tx_p_9; __Ppid = "bump919"; __XCoord = (4140,5040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_12; }
	}
	__Pin { __Name = fbdimm1b_rx_n_7; __Ppid = "bump920"; __XCoord = (4150,5050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_5; }
	}
	__Pin { __Name = fbdimm1b_tx_n_9; __Ppid = "bump922"; __XCoord = (4160,5060); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_13; }
	}
	__Pin { __Name = fbdimm1b_rx_p_7; __Ppid = "bump923"; __XCoord = (4170,5070); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_4; }
	}
	__Pin { __Name = fbdimm1b_tx_n_4; __Ppid = "bump947"; __XCoord = (4180,5080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_11; }
	}
	__Pin { __Name = fbdimm1b_rx_p_4; __Ppid = "bump948"; __XCoord = (4190,5090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_2; }
	}
	__Pin { __Name = fbdimm1b_tx_p_4; __Ppid = "bump949"; __XCoord = (4200,5100); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_10; }
	}
	__Pin { __Name = fbdimm1b_rx_n_4; __Ppid = "bump950"; __XCoord = (4210,5110); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_3; }
	}
	__Pin { __Name = fbdimm1b_tx_p_3; __Ppid = "bump954"; __XCoord = (4220,5120); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_10; }
	}
	__Pin { __Name = fbdimm1b_rx_n_3; __Ppid = "bump955"; __XCoord = (4230,5130); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_5; }
	}
	__Pin { __Name = fbdimm1b_tx_n_3; __Ppid = "bump957"; __XCoord = (4240,5140); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_11; }
	}
	__Pin { __Name = fbdimm1b_rx_p_3; __Ppid = "bump958"; __XCoord = (4250,5150); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_4; }
	}
	__Pin { __Name = fbdimm1b_tx_n_0; __Ppid = "bump982"; __XCoord = (4260,5160); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_11; }
	}
	__Pin { __Name = fbdimm1b_rx_p_0; __Ppid = "bump983"; __XCoord = (4270,5170); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_2; }
	}
	__Pin { __Name = fbdimm1b_tx_p_0; __Ppid = "bump984"; __XCoord = (4280,5180); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_10; }
	}
	__Pin { __Name = fbdimm1b_rx_n_0; __Ppid = "bump985"; __XCoord = (4290,5190); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_3; }
	}
	__Pin { __Name = fbdimm1a_tx_p_8; __Ppid = "bump989"; __XCoord = (4300,5200); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_8; }
	}
	__Pin { __Name = fbdimm1a_rx_n_11; __Ppid = "bump990"; __XCoord = (4310,5210); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_5; }
	}
	__Pin { __Name = fbdimm1a_tx_n_8; __Ppid = "bump992"; __XCoord = (4320,5220); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_9; }
	}
	__Pin { __Name = fbdimm1a_rx_p_11; __Ppid = "bump993"; __XCoord = (4330,5230); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_4; }
	}
	__Pin { __Name = fbdimm1a_tx_n_5; __Ppid = "bump1017"; __XCoord = (4340,5240); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_7; }
	}
	__Pin { __Name = fbdimm1a_rx_p_8; __Ppid = "bump1018"; __XCoord = (4350,5250); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_2; }
	}
	__Pin { __Name = fbdimm1a_tx_p_5; __Ppid = "bump1019"; __XCoord = (4360,5260); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_6; }
	}
	__Pin { __Name = fbdimm1a_rx_n_8; __Ppid = "bump1020"; __XCoord = (4370,5270); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_3; }
	}
	__Pin { __Name = fbdimm1a_tx_p_9; __Ppid = "bump1024"; __XCoord = (4380,5280); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_10; }
	}
	__Pin { __Name = fbdimm1a_rx_n_7; __Ppid = "bump1025"; __XCoord = (4390,5290); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_5; }
	}
	__Pin { __Name = fbdimm1a_tx_n_9; __Ppid = "bump1027"; __XCoord = (4400,5300); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_11; }
	}
	__Pin { __Name = fbdimm1a_rx_p_7; __Ppid = "bump1028"; __XCoord = (4410,5310); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_4; }
	}
	__Pin { __Name = fbdimm1a_tx_n_4; __Ppid = "bump1052"; __XCoord = (4420,5320); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_9; }
	}
	__Pin { __Name = fbdimm1a_rx_p_4; __Ppid = "bump1053"; __XCoord = (4430,5330); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_4; }
	}
	__Pin { __Name = fbdimm1a_tx_p_4; __Ppid = "bump1054"; __XCoord = (4440,5340); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_8; }
	}
	__Pin { __Name = fbdimm1a_rx_n_4; __Ppid = "bump1055"; __XCoord = (4450,5350); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_5; }
	}
	__Pin { __Name = fbdimm1a_tx_p_3; __Ppid = "bump1059"; __XCoord = (4460,5360); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_6; }
	}
	__Pin { __Name = fbdimm1a_rx_n_3; __Ppid = "bump1060"; __XCoord = (4470,5370); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_3; }
	}
	__Pin { __Name = fbdimm1a_tx_n_3; __Ppid = "bump1062"; __XCoord = (4480,5380); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_7; }
	}
	__Pin { __Name = fbdimm1a_rx_p_3; __Ppid = "bump1063"; __XCoord = (4490,5390); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_2; }
	}
	__Pin { __Name = fbdimm1a_tx_n_0; __Ppid = "bump1087"; __XCoord = (4500,5400); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_7; }
	}
	__Pin { __Name = fbdimm1a_rx_p_0; __Ppid = "bump1088"; __XCoord = (4510,5410); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_4; }
	}
	__Pin { __Name = fbdimm1a_tx_p_0; __Ppid = "bump1089"; __XCoord = (4520,5420); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_6; }
	}
	__Pin { __Name = fbdimm1a_rx_n_0; __Ppid = "bump1090"; __XCoord = (4530,5430); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_5; }
	}
	__Pin { __Name = fbdimm1_refclk_p; __Ppid = "bump1094"; __XCoord = (4540,5440); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_6; }
	}
	__Pin { __Name = fbdimm1_refclk_n; __Ppid = "bump1095"; __XCoord = (4550,5450); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_7; }
	}
	__Pin { __Name = fbdimm0b_tx_p_8; __Ppid = "bump1099"; __XCoord = (4560,5460); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_8; }
	}
	__Pin { __Name = fbdimm0b_rx_n_11; __Ppid = "bump1100"; __XCoord = (4570,5470); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_3; }
	}
	__Pin { __Name = fbdimm0b_tx_n_8; __Ppid = "bump1102"; __XCoord = (4580,5480); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot52.DP_9; }
	}
	__Pin { __Name = fbdimm0b_rx_p_11; __Ppid = "bump1103"; __XCoord = (4590,5490); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_2; }
	}
	__Pin { __Name = fbdimm0b_tx_n_5; __Ppid = "bump1127"; __XCoord = (4600,5500); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_11; }
	}
	__Pin { __Name = fbdimm0b_rx_p_8; __Ppid = "bump1128"; __XCoord = (4610,5510); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_2; }
	}
	__Pin { __Name = fbdimm0b_tx_p_5; __Ppid = "bump1129"; __XCoord = (4620,5520); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_10; }
	}
	__Pin { __Name = fbdimm0b_rx_n_8; __Ppid = "bump1130"; __XCoord = (4630,5530); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_3; }
	}
	__Pin { __Name = fbdimm0b_tx_p_9; __Ppid = "bump1134"; __XCoord = (4640,5540); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_8; }
	}
	__Pin { __Name = fbdimm0b_rx_n_7; __Ppid = "bump1135"; __XCoord = (4650,5550); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_5; }
	}
	__Pin { __Name = fbdimm0b_tx_n_9; __Ppid = "bump1137"; __XCoord = (4660,5560); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_9; }
	}
	__Pin { __Name = fbdimm0b_rx_p_7; __Ppid = "bump1138"; __XCoord = (4670,5570); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_4; }
	}
	__Pin { __Name = fbdimm0b_tx_n_4; __Ppid = "bump1162"; __XCoord = (4680,5580); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_7; }
	}
	__Pin { __Name = fbdimm0b_rx_p_4; __Ppid = "bump1163"; __XCoord = (4690,5590); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_4; }
	}
	__Pin { __Name = fbdimm0b_tx_p_4; __Ppid = "bump1164"; __XCoord = (4700,5600); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_6; }
	}
	__Pin { __Name = fbdimm0b_rx_n_4; __Ppid = "bump1165"; __XCoord = (4710,5610); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_5; }
	}
	__Pin { __Name = fbdimm0b_tx_p_3; __Ppid = "bump1169"; __XCoord = (4720,5620); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_8; }
	}
	__Pin { __Name = fbdimm0b_rx_n_3; __Ppid = "bump1170"; __XCoord = (4730,5630); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_3; }
	}
	__Pin { __Name = fbdimm0b_tx_n_3; __Ppid = "bump1172"; __XCoord = (4740,5640); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot45.DP_9; }
	}
	__Pin { __Name = fbdimm0b_rx_p_3; __Ppid = "bump1173"; __XCoord = (4750,5650); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_2; }
	}
	__Pin { __Name = fbdimm0b_tx_n_0; __Ppid = "bump1197"; __XCoord = (4760,5660); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_7; }
	}
	__Pin { __Name = fbdimm0b_rx_p_0; __Ppid = "bump1198"; __XCoord = (4770,5670); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_2; }
	}
	__Pin { __Name = fbdimm0b_tx_p_0; __Ppid = "bump1199"; __XCoord = (4780,5680); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_6; }
	}
	__Pin { __Name = fbdimm0b_rx_n_0; __Ppid = "bump1200"; __XCoord = (4790,5690); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_3; }
	}
	__Pin { __Name = fbdimm0a_tx_p_8; __Ppid = "bump1204"; __XCoord = (4800,5700); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_8; }
	}
	__Pin { __Name = fbdimm0a_rx_n_11; __Ppid = "bump1205"; __XCoord = (4810,5710); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_5; }
	}
	__Pin { __Name = fbdimm0a_tx_n_8; __Ppid = "bump1207"; __XCoord = (4820,5720); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_9; }
	}
	__Pin { __Name = fbdimm0a_rx_p_11; __Ppid = "bump1208"; __XCoord = (4830,5730); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_4; }
	}
	__Pin { __Name = fbdimm0a_tx_n_5; __Ppid = "bump1232"; __XCoord = (4840,5740); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_9; }
	}
	__Pin { __Name = fbdimm0a_rx_p_8; __Ppid = "bump1233"; __XCoord = (4850,5750); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
	}
	__Pin { __Name = fbdimm0a_tx_p_5; __Ppid = "bump1234"; __XCoord = (4860,5760); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_8; }
	}
	__Pin { __Name = fbdimm0a_rx_n_8; __Ppid = "bump1235"; __XCoord = (4870,5770); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
	}
	__Pin { __Name = fbdimm0a_tx_p_9; __Ppid = "bump1239"; __XCoord = (4880,5780); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_6; }
	}
	__Pin { __Name = fbdimm0a_rx_n_7; __Ppid = "bump1240"; __XCoord = (4890,5790); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
	}
	__Pin { __Name = fbdimm0a_tx_n_9; __Ppid = "bump1242"; __XCoord = (4900,5800); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_7; }
	}
	__Pin { __Name = fbdimm0a_rx_p_7; __Ppid = "bump1243"; __XCoord = (4910,5810); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
	}
	__Pin { __Name = fbdimm0a_tx_n_4; __Ppid = "bump1267"; __XCoord = (4920,5820); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_7; }
	}
	__Pin { __Name = fbdimm0a_rx_p_4; __Ppid = "bump1268"; __XCoord = (4930,5830); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_2; }
	}
	__Pin { __Name = fbdimm0a_tx_p_4; __Ppid = "bump1269"; __XCoord = (4940,5840); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_6; }
	}
	__Pin { __Name = fbdimm0a_rx_n_4; __Ppid = "bump1270"; __XCoord = (4950,5850); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_3; }
	}
	__Pin { __Name = fbdimm0a_tx_p_3; __Ppid = "bump1274"; __XCoord = (4960,5860); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }
	}
	__Pin { __Name = fbdimm0a_rx_n_3; __Ppid = "bump1275"; __XCoord = (4970,5870); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_7; }
	}
	__Pin { __Name = fbdimm0a_tx_n_3; __Ppid = "bump1277"; __XCoord = (4980,5880); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }
	}
	__Pin { __Name = fbdimm0a_rx_p_3; __Ppid = "bump1278"; __XCoord = (4990,5890); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_6; }
	}
	__Pin { __Name = fbdimm0a_tx_n_2; __Ppid = "bump1282"; __XCoord = (5000,5900); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_9; }
	}
	__Pin { __Name = fbdimm0a_rx_p_2; __Ppid = "bump1283"; __XCoord = (5010,5910); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }
	}
	__Pin { __Name = fbdimm0a_tx_p_2; __Ppid = "bump1284"; __XCoord = (5020,5920); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot117.DP_8; }
	}
	__Pin { __Name = fbdimm0a_rx_n_2; __Ppid = "bump1285"; __XCoord = (5030,5930); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }
	}
	__Pin { __Name = fbdimm0a_amux_0; __Ppid = "bump1286"; __XCoord = (5040,5940); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot53.DP_11; }
	}
	__Pin { __Name = fbdimm0a_tx_p_1; __Ppid = "bump1294"; __XCoord = (5050,5950); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_4; }
	}
	__Pin { __Name = fbdimm0a_rx_n_1; __Ppid = "bump1295"; __XCoord = (5060,5960); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_3; }
	}
	__Pin { __Name = fbdimm0a_tx_n_1; __Ppid = "bump1297"; __XCoord = (5070,5970); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_5; }
	}
	__Pin { __Name = fbdimm0a_rx_p_1; __Ppid = "bump1298"; __XCoord = (5080,5980); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot82.DP_2; }
	}
	__Pin { __Name = fbdimm0a_tx_n_0; __Ppid = "bump1302"; __XCoord = (5090,5990); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }
	}
	__Pin { __Name = fbdimm0a_rx_p_0; __Ppid = "bump1303"; __XCoord = (5100,6000); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; }
	}
	__Pin { __Name = fbdimm0a_tx_p_0; __Ppid = "bump1304"; __XCoord = (5110,6010); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }
	}
	__Pin { __Name = fbdimm0a_rx_n_0; __Ppid = "bump1305"; __XCoord = (5120,6020); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; }
	}
	__Pin { __Name = diode_top_1; __Ppid = "bump1309"; __XCoord = (5130,6030); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_12; }
	}
	__Pin { __Name = diode_top_2; __Ppid = "bump1310"; __XCoord = (5140,6040); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_15; }
	}
	__Pin { __Name = diode_top_0; __Ppid = "bump1311"; __XCoord = (5150,6050); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot78.DP_12; }
	}
	__Pin { __Name = pll_cmp_clk_p; __Ppid = "bump1313"; __XCoord = (5160,6060); __Shape = 15; __PinType = mux_in; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_2; }
	}
	__Pin { __Name = pll_cmp_clk_n; __Ppid = "bump1315"; __XCoord = (5170,6070); __Shape = 15; __PinType = mux_in; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot77.DP_3; }
	}
	__Pin { __Name = vdd_sense; __Ppid = "bump1328"; __XCoord = (5180,6080); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_15; }
	}
	__Pin { __Name = vss_sense; __Ppid = "bump1329"; __XCoord = (5190,6090); __Shape = 15; __PinType = Bid; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_1; }
	}
	//	__Pin { __Name = VddC; __Ppid = "bump_VDDC"; __XCoord = (5200,6100); __Shape = 15; __PinType = Core_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS1; }
	//	}
	//	__Pin { __Name = Vpp; __Ppid = "bump_VPP"; __XCoord = (5210,6110); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS2; }
	//	}
	//	__Pin { __Name = VddA; __Ppid = "bump_VDDA"; __XCoord = (5220,6120); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS3; }
	//	}
	//	__Pin { __Name = VddR; __Ppid = "bump_VDDR"; __XCoord = (5230,6130); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS4; }
	//	}
	//	__Pin { __Name = VddT_FSR; __Ppid = "bump_VDDT_FSR"; __XCoord = (5240,6140); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS5; }
	//	}
	//	__Pin { __Name = VddT_PESR; __Ppid = "bump_VDDT_PESR"; __XCoord = (5250,6150); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS6; }
	//	}
	//	__Pin { __Name = Vdd_PLL; __Ppid = "bump_VDD_PLL"; __XCoord = (5260,6160); __Shape = 15; __PinType = Low_power; 
	//		__Connection[0] { __TesterChannel[1] = CPS7; }
	//	}
	__Pin { __Name = VSS; __Ppid = "bump_VSS"; __XCoord = (5270,1900); __Shape = 15; __PinType = Ground; 
		__Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }
	}
	__Pin { __Name = dummy_Xaddr0; __Ppid = "dummy_Xaddr0"; __XCoord = (100,100); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_24; }
	}
	__Pin { __Name = dummy_Xaddr1; __Ppid = "dummy_Xaddr1"; __XCoord = (100,110); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_25; }
	}
	__Pin { __Name = dummy_Xaddr2; __Ppid = "dummy_Xaddr2"; __XCoord = (100,120); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_26; }
	}
	__Pin { __Name = dummy_Xaddr3; __Ppid = "dummy_Xaddr3"; __XCoord = (100,130); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_27; }
	}
	__Pin { __Name = dummy_Xaddr4; __Ppid = "dummy_Xaddr4"; __XCoord = (100,140); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_28; }
	}
	__Pin { __Name = dummy_Xaddr5; __Ppid = "dummy_Xaddr5"; __XCoord = (100,150); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_29; }
	}
	__Pin { __Name = dummy_Xaddr6; __Ppid = "dummy_Xaddr6"; __XCoord = (100,160); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_30; }
	}
	__Pin { __Name = dummy_Xaddr7; __Ppid = "dummy_Xaddr7"; __XCoord = (100,170); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot20.DP_31; }
	}
	__Pin { __Name = dummy_Xaddr8; __Ppid = "dummy_Xaddr8"; __XCoord = (100,180); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_16; }
	}
	__Pin { __Name = dummy_Xaddr9; __Ppid = "dummy_Xaddr9"; __XCoord = (100,190); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_17; }
	}
	__Pin { __Name = dummy_Xaddr10; __Ppid = "dummy_Xaddr10"; __XCoord = (100,200); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_18; }
	}
	__Pin { __Name = dummy_Xaddr11; __Ppid = "dummy_Xaddr11"; __XCoord = (100,210); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_19; }
	}
	__Pin { __Name = dummy_Xaddr12; __Ppid = "dummy_Xaddr12"; __XCoord = (100,220); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_20; }
	}
	__Pin { __Name = dummy_Xaddr13; __Ppid = "dummy_Xaddr13"; __XCoord = (100,215); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_21; }
	}
	__Pin { __Name = dummy_Xaddr14; __Ppid = "dummy_Xaddr14"; __XCoord = (100,225); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_22; }
	}
	__Pin { __Name = dummy_Yaddr0; __Ppid = "dummy_Yaddr0"; __XCoord = (100,230); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_23; }
	}
	__Pin { __Name = dummy_Yaddr1; __Ppid = "dummy_Yaddr1"; __XCoord = (100,240); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_24; }
	}
	__Pin { __Name = dummy_Yaddr2; __Ppid = "dummy_Yaddr2"; __XCoord = (100,250); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_25; }
	}
	__Pin { __Name = dummy_Yaddr3; __Ppid = "dummy_Yaddr3"; __XCoord = (100,260); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_26; }
	}
	__Pin { __Name = dummy_Yaddr4; __Ppid = "dummy_Yaddr4"; __XCoord = (100,270); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_27; }
	}
	__Pin { __Name = dummy_Yaddr5; __Ppid = "dummy_Yaddr5"; __XCoord = (100,280); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_28; }
	}
	__Pin { __Name = dummy_Yaddr6; __Ppid = "dummy_Yaddr6"; __XCoord = (100,290); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_29; }
	}
	__Pin { __Name = dummy_Yaddr7; __Ppid = "dummy_Yaddr7"; __XCoord = (100,300); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_30; }
	}
	__Pin { __Name = dummy_Yaddr8; __Ppid = "dummy_Yaddr8"; __XCoord = (100,310); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot13.DP_31; }
	}
	__Pin { __Name = dummy_Yaddr9; __Ppid = "dummy_Yaddr9"; __XCoord = (100,320); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_16; }
	}
	__Pin { __Name = dummy_Yaddr10; __Ppid = "dummy_Yaddr10"; __XCoord = (100,330); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_17; }
	}
	__Pin { __Name = dummy_Yaddr11; __Ppid = "dummy_Yaddr11"; __XCoord = (100,340); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_18; }
	}
	__Pin { __Name = dummy_Yaddr12; __Ppid = "dummy_Yaddr12"; __XCoord = (100,350); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_19; }
	}
	__Pin { __Name = dummy_Zaddr0; __Ppid = "dummy_Zaddr0"; __XCoord = (100,360); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_20; }
	}
	__Pin { __Name = dummy_Zaddr1; __Ppid = "dummy_Zaddr1"; __XCoord = (100,370); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_21; }
	}
	__Pin { __Name = dummy_Zaddr2; __Ppid = "dummy_Zaddr2"; __XCoord = (100,380); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_22; }
	}
	__Pin { __Name = dummy_Zaddr3; __Ppid = "dummy_Zaddr3"; __XCoord = (100,390); __Shape = 15; __PinType = In; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot21.DP_23; }
	}
}
__MemoryDescriptor ZF_mem {
    __Bus X {
        __BusType Address;
        __Pin dummy_Xaddr0, dummy_Xaddr1, dummy_Xaddr2;
    }
    __Bus Y {
        __BusType Address;
        __Pin dummy_Yaddr0, dummy_Yaddr1;
    }
    __Bus Z {
        __BusType Address;
        __Pin dummy_Zaddr0;
    }
    __Bus Q {
        __BusType Output;
        __Pin dmo_data_01, dmo_data_00;
    }
    __DUTLatency = __Expression { __String = "0"; __Type = INTEGER; }
    __TotalFails = __Expression { __String = "128"; __Type = INTEGER; }
    __DataAddress {
        __NumberAddress = 1;
        __Bit 0 = Q0;
        __Bit 1 = Q1;
    }
    __AddressTransform {
        __Row {
            __NumberAddress = 3;
            __Bit 0 = X0;
            __Bit 1 = X1;
            __Bit 2 = X2;
        }
        __Column {
            __NumberAddress = 4;
            __Bit 0 = Y0;
            __Bit 1 = Y1;
            __Bit 2 = Z0;
            __Bit 3 = DA0;
        }
        __File = "./Custom/scramble/ZF_mem.scram";
    }
}
