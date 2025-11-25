Unison:SyntaxRevision7.000000;

__PinType null_pt {
    __Type = NullPin;
}

__PinType pwt_pt {
    __Type = DigitalPin;
}

__PinType qfvi_pt {
    __Type = VIPin;
}

__PinType hvvi_pt {
    __Type = VIPin;
}

__PinType tmu_pt {
    __Type = TMUPin;
}

__PinType res_pt {
    __Type = ResourcePin;
}

__PinType ecbit_pt {
    __Type = CBitPin;
}

__PinType digit_pt {
    __Type = DigitalPin;
}

__AdapterBoard my_lb_Empty {
}

__AdapterBoard my_lb_phx {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_1; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_2; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_3; }
	}
	__Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_4; }
	}
	__Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_5; }
	}
	__Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_6; }
	}
	__Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_7; }
	}
	__Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_8; }
	}
	__Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_9; }
	}
	__Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_10; }
	}
	__Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_11; }
	}
	__Pin { __Name = tmuA12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_D_A; __SlotChannel[2] = Slot5.TMU_2_D_A; }
	}
	__Pin { __Name = tmuB12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_D_B; __SlotChannel[2] = Slot5.TMU_2_D_B; }
	}
	__Pin { __Name = tmuA34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_D_A; __SlotChannel[2] = Slot5.TMU_4_D_A; }
	}
	__Pin { __Name = tmuB34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_D_B; __SlotChannel[2] = Slot5.TMU_4_D_B; }
	}
	__Pin { __Name = tmuTrig12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_A_TRIG; __SlotChannel[2] = Slot5.TMU_2_A_TRIG; }
	}
	__Pin { __Name = tmuTrig34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_A_TRIG; __SlotChannel[2] = Slot5.TMU_4_A_TRIG; }
	}
	__Pin { __Name = tmuA12DP; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_A_A; __SlotChannel[2] = Slot5.TMU_2_A_A; }
	}
	__Pin { __Name = tmuB12DP; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_A_B; __SlotChannel[2] = Slot5.TMU_2_A_B; }
	}
	__Pin { __Name = tmuA34DP; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_A_A; __SlotChannel[2] = Slot5.TMU_4_A_A; }
	}
	__Pin { __Name = tmuB34DP; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_A_B; __SlotChannel[2] = Slot5.TMU_4_A_B; }
	}
	__Pin { __Name = hvviA12; __XCoord = (0,0); __Shape = 16; __PinType = hvvi_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot6.VI_1_AltB_HF; __SlotChannel[2] = Slot6.VI_2_AltB_HF; }
	}
	__Pin { __Name = hvviB12; __XCoord = (100,0); __Shape = 16; __PinType = hvvi_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot6.VI_5_AltB_HF; __SlotChannel[2] = Slot6.VI_6_AltB_HF; }
	}
	__Pin { __Name = hvviA34; __XCoord = (0,0); __Shape = 16; __PinType = hvvi_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot6.VI_3_AltB_HF; __SlotChannel[2] = Slot6.VI_4_AltB_HF; }
	}
	__Pin { __Name = hvviB34; __XCoord = (100,0); __Shape = 16; __PinType = hvvi_pt; 
		__Connection[0] { __Instrument { "HVVI" }; __SlotChannel[1] = Slot6.VI_7_AltB_HF; __SlotChannel[2] = Slot6.VI_8_AltB_HF; }
	}
	__Pin { __Name = pin13A; __XCoord = (0,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_A_A; __SlotChannel[2] = Slot5.TMU_3_A_A; }
	}
	__Pin { __Name = pin24B; __XCoord = (100,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_2_B_B; __SlotChannel[2] = Slot5.TMU_4_B_B; }
	}
	__Pin { __Name = pin12Trig; __XCoord = (0,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_C_TRIG; __SlotChannel[2] = Slot5.TMU_2_C_TRIG; }
	}
	__Pin { __Name = pin34Trig; __XCoord = (100,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_D_TRIG; __SlotChannel[2] = Slot5.TMU_4_D_TRIG; }
	}
	__Pin { __Name = pin12AltA; __XCoord = (0,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_1_AltA_A; __SlotChannel[2] = Slot5.TMU_2_AltA_A; }
	}
	__Pin { __Name = pin34AltA; __XCoord = (100,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_AltB_A; __SlotChannel[2] = Slot5.TMU_4_AltB_A; }
	}
	__Pin { __Name = pin34AltB; __XCoord = (100,0); __Shape = 16; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot5.TMU_3_AltB_B; __SlotChannel[2] = Slot5.TMU_4_AltB_B; }
	}
	__Pin { __Name = trigpinA; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_3; }
	}
	__Pin { __Name = trigpinB; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = @SYSTRIGOUT_2; __SlotChannel[2] = @SYSTRIGOUT_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_xs {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }
	}
	__Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }
	}
	__Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }
	}
	__Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }
	}
	__Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }
	}
	__Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }
	}
	__Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }
	}
	__Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }
	}
	__Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }
	}
	__Pin { __Name = P15; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_15; }
	}
	__Pin { __Name = tmuA12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_1_A; __SlotChannel[2] = Slot9.TMU_2_A; }
	}
	__Pin { __Name = tmuB12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_1_B; __SlotChannel[2] = Slot9.TMU_2_B; }
	}
	__Pin { __Name = tmuTrig12; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_1_TRIG; __SlotChannel[2] = Slot9.TMU_2_TRIG; }
	}
	__Pin { __Name = tmuA34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_3_A; __SlotChannel[2] = Slot9.TMU_4_A; }
	}
	__Pin { __Name = tmuB34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_3_B; __SlotChannel[2] = Slot9.TMU_4_B; }
	}
	__Pin { __Name = tmuTrig34; __XCoord = (0,0); __Shape = 0; __PinType = tmu_pt; 
		__Connection[0] { __Instrument { "QTMU" }; __SlotChannel[1] = Slot9.TMU_3_TRIG; __SlotChannel[2] = Slot9.TMU_4_TRIG; }
	}
	__Pin { __Name = qfviA12; __XCoord = (0,0); __Shape = 16; __PinType = qfvi_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot7.VI_3; }
	}
	__Pin { __Name = qfviB12; __XCoord = (100,0); __Shape = 16; __PinType = qfvi_pt; 
		__Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot7.VI_2; __SlotChannel[2] = Slot7.VI_4; }
	}
	__Pin { __Name = cbit1; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_51; }
	}
	__Pin { __Name = cbit2; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_52; }
	}
	__Pin { __Name = cbit4; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_54; }
	}
	__Pin { __Name = cbit6; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_56; }
	}
	__Pin { __Name = cbit51; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_35; }
	}
	__Pin { __Name = cbit52; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_36; }
	}
	__Pin { __Name = cbit60; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_62; }
	}
	__Pin { __Name = cbit61; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_63; }
	}
	__Pin { __Name = cbit62; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_64; }
	}
	__Pin { __Name = cbit63; __XCoord = (0,0); __Shape = 16; __PinType = ecbit_pt; 
		__Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_65; }
	}
	__Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; __SlotChannel[2] = @SYSTRIGOUT_3; }
	}
	__Pin { __Name = trigpinA; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_2; __SlotChannel[2] = @SYSTRIGOUT_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1 {
	__Group = __Expression { __String = "tmuA12+tmuTrig12"; }
}

__PinGroup groupTmuA_dmdx {
	__Group = __Expression { __String = "tmuA12DP+tmuA34DP"; }
}
__PinGroup groupTmuB_dmdx {
	__Group = __Expression { __String = "tmuB12DP+tmuB34DP"; }
}
__PinGroup groupTmuAB_dmdx {
	__Group = __Expression { __String = "groupTmuA_dmdx+groupTmuB_dmdx"; }
}

__PinGroup groupTmuA_xs {
	__Group = __Expression { __String = "tmuA12+tmuA34"; }
}
__PinGroup groupTmuB_xs {
	__Group = __Expression { __String = "tmuB12+tmuB34"; }
}
__PinGroup groupTmuAB_xs {
	__Group = __Expression { __String = "groupTmuA_xs+groupTmuB_xs"; }
}

__PinGroup groupTmu_A12_B12 {
	__Group = __Expression { __String = "tmuA12+tmuB12"; }
}

__PinGroup groupTmu_A34_B34_dmdx {
	__Group = __Expression { __String = "tmuA34DP+tmuB34DP"; }
}
__PinGroup groupTmu_B34_A34_dmdx {
	__Group = __Expression { __String = "tmuB34DP+tmuA34DP"; }
}


__PinGroup groupTmu_A34_B34_xs {
	__Group = __Expression { __String = "tmuA34+tmuB34"; }
}
__PinGroup groupTmu_B34_A34_xs {
	__Group = __Expression { __String = "tmuB34+tmuA34"; }
}

__PinGroup groupTmu_A12_B34 {
	__Group = __Expression { __String = "tmuA12+tmuB34"; }
}
__PinGroup groupTmu_B12_A34 {
	__Group = __Expression { __String = "tmuB12+tmuA34"; }
}
__PinGroup groupTmuTrig {
	__Group = __Expression { __String = "tmuTrig12+tmuTrig34"; }
}
__PinGroup tmuTrig34_34 {
	__Group = __Expression { __String = "tmuTrig34+tmuTrig34"; }
}

__PinGroup groupDigSigs {
	__Group = __Expression { __String = "P00+P01+P03+P04+P06+P07+P09+P10"; }
}
__PinGroup tmuDigPins {
	__Group = __Expression { __String = "P00+P01+P02+P03+P04+P05+P06+P07+P08+P09+P10+P11"; }
}
__PinGroup DigTrigSigs {
	__Group = __Expression { __String = "P02+P05+P08+P11"; }
}

__PinGroup MyPatternPins {
	__Group = __Expression { __String = "P00+P01+P02+P03+P04+P05+P06+P07+P08+P09+P10+P11"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "MyPatternPins"; }
}

__PinGroup groupHVVI {
	__Group = __Expression { __String = "hvviA12+hvviB12"; }
}

__PinGroup groupQfvi {
	__Group = __Expression { __String = "qfviA12+qfviB12"; }
}
__PinGroup cbit_A12 {
	__Group = __Expression { __String = "cbit60+cbit51+cbit62+cbit52+cbit2"; }
}
__PinGroup cbit_B12 {
	__Group = __Expression { __String = "cbit61+cbit51+cbit1+cbit63+cbit52+cbit4+cbit6"; }
}
__PinGroup cbit_A12B12 {
	__Group = __Expression { __String = "cbit_A12+cbit_B12"; }
}


__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = tmuQtmpLIB.utso;
   __Path = "./";
}

__Spec time_specs {
    __Category Fmt_1MHz {
        t_freq.Min = "100KHz";
        t_freq.Typ = "100KHz";
        t_freq.Max = "10MHz";
        ticks = "1 / (t_freq * 10)";
        W0_per = "ticks * 10";
        W0_ioedge = "ticks";
        W0_zt1 = "ticks";
        W0_zt2 = "ticks * 7";
        W0_zt5 = "ticks * 3";
        W0_st1 = "ticks * 2";
        W0_st2 = "ticks * 6";
        W0_st3 = "ticks";
        W0_st5 = "ticks * 4";
        W0_nt1 = "ticks";
        W0_nt5 = "ticks * 5";
        W0_nt6 = "W0_nt5 + (ticks * 2)";
        W1_per = "W0_per * 2";
        W1_ticks = "ticks * 2";
        W1_ioedge = "ticks";
        W1_zt1 = "W1_ticks";
        W1_zt2 = "W1_ticks * 7";
        W1_zt5 = "W1_ticks * 3";
        W1_st1 = "W1_ticks * 2";
        W1_st2 = "W1_ticks * 6";
        W1_st3 = "W1_ticks";
        W1_st5 = "W1_ticks * 4";
        W1_nt1 = "W1_ticks";
        W1_nt5 = "W1_ticks * 5";
        W1_nt6 = "W1_nt5 + (W1_ticks * 2)";
    }
    __Category Fmt_2MHz {
        __Inherit Fmt_1MHz;
        t_freq.Typ = "2MHz";
    }

    __ParamGlobals {
            t_freq { __Type = Hz; }
            ticks { __Type = s; }
            W0_per { __Type = s; }
            W0_ioedge { __Type = s; }
            W0_zt1 { __Type = s; }
            W0_zt2 { __Type = s; }
            W0_zt5 { __Type = s; }
            W0_st1 { __Type = s; }
            W0_st2 { __Type = s; }
            W0_st3 { __Type = s; }
            W0_st5 { __Type = s; }
            W0_nt1 { __Type = s; }
            W0_nt5 { __Type = s; }
            W0_nt6 { __Type = s; }
            W1_per { __Type = s; }
            W1_ticks { __Type = s; }
            W1_ioedge { __Type = s; }
            W1_zt1 { __Type = s; }
            W1_zt2 { __Type = s; }
            W1_zt5 { __Type = s; }
            W1_st1 { __Type = s; }
            W1_st2 { __Type = s; }
            W1_st3 { __Type = s; }
            W1_st5 { __Type = s; }
            W1_nt1 { __Type = s; }
            W1_nt5 { __Type = s; }
            W1_nt6 { __Type = s; }
    }
}

__Mask Mask1 {
    t_freq = Typ;
    ticks = Typ;
    W0_per = Typ;
    W0_ioedge = Typ;
    W0_zt1 = Typ;
    W0_zt2 = Typ;
    W0_zt5 = Typ;
    W0_st1 = Typ;
    W0_st2 = Typ;
    W0_st3 = Typ;
    W0_st5 = Typ;
    W0_nt1 = Typ;
    W0_nt5 = Typ;
    W0_nt6 = Typ;
    W1_per = Typ;
    W1_ticks = Typ;
    W1_ioedge = Typ;
    W1_zt1 = Typ;
    W1_zt2 = Typ;
    W1_zt5 = Typ;
    W1_st1 = Typ;
    W1_st2 = Typ;
    W1_st3 = Typ;
    W1_st5 = Typ;
    W1_nt1 = Typ;
    W1_nt5 = Typ;
    W1_nt6 = Typ;
}

__Levels pwt_levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "1.2V"; }
    	Voh = __Expression { __String = "1.8V"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}

__PatternSetup Setup1 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:Normal"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Normal"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row T0 { t0; }
    }
}

__WaveformTable t0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W0_ioedge"; __Type = s; },
            __Expression { __String = "W0_zt1"; __Type = s; }
        }
    }
}


__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb_Empty;
        __BinMap = __BinMap  {
            __Bin evDefaultBin = 0;
        }
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
/*        __ShowAllExecTime = __False;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
          "./";
        }
*/
}

__SyncTable MySyncTable_dmdx {
    __SyncRow MySyncRef_A {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpinA"; }
        __DestinationPins = __Expression { __String = "groupTmuA_dmdx+tmuA12+tmuA34"; }
    }
    __SyncRow MySyncRef_B {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpinB"; }
        __DestinationPins = __Expression { __String = "groupTmuB_dmdx+tmuB12+tmuB34"; }
    }
}

__SyncTable MySyncTable_xs {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin"; }
        __DestinationPins = __Expression { __String = "groupTmuB_xs"; }
    }
    __SyncRow MySyncRefA {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpinA"; }
        __DestinationPins = __Expression { __String = "groupTmuA_xs"; }
    }
}
