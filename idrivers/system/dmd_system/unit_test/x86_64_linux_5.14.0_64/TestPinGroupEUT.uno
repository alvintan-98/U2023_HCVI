Unison:U0.2:S4.3;

__TestProg my_test {
    __ParamCheck = 0;
        __OperatorVariable[0] = op_out;
        __OperatorVariable[1] = op_in;
        __OperatorVariable[2] = Test_Category;
        __AdapterBoard = my_bd;
        __BinMap = Simple_BM;
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}
__PinType BID {
__Type = DigitalPin;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "800mV"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "5V"; }
    }
}
__PinType IN {
__Type = DigitalPin;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "800mV"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "5V"; }
    }
}
__PinType OUT {
__Type = DigitalPin;
    __Mux = __False;
}

__PinType cbit_pt {
__Type = CBitPin;
}

__PinType vi_pt {
__Type = VIPin;
}

__PinType ana_pt {
__Type = DSPPin;
    __Direction = Input;
}

__PinType norm_pt {
__Type = DigitalPin;
    __Mux = __False;
}


__AdapterBoard my_bd {
	__Pin { __Name = AD15; __Ppid = "1"; __XCoord = (0,120); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot1.DP_1; }
	}
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot1.DP_2; }
	}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot1.DP_3; }
	}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot1.DP_4; }
	}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot1.DP_5; }
	}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot1.DP_6; }
	}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot1.DP_7; }
	}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot1.DP_8; }
	}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot1.DP_9; }
	}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot1.DP_10; }
	}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot1.DP_11; }
	}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot1.DP_12; }
	}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot1.DP_13; }
	}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot1.DP_14; }
	}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot1.DP_15; }
	}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot1.DP_16; }
	}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot1.DP_17; }
	}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot1.DP_18; }
	}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot1.DP_19; }
	}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot1.DP_20; }
	}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot1.DP_21; }
	}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot1.DP_22; }
	}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot1.DP_23; }
	}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot1.DP_24; }
	}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot1.DP_25; }
	}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot1.DP_26; }
	}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot1.DP_27; }
	}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot1.DP_28; }
	}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot1.DP_29; }
	}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot1.DP_30; }
	}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot1.DP_31; }
	}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot1.DP_32; }
	}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot1.DP_33; }
	}
	__Pin { __Name = vis1; __XCoord = (10,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_8; }
	}
	__Pin { __Name = vis2; __XCoord = (110,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot3.VI_9; }
	}
	__Pin { __Name = vis3; __XCoord = (210,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_10; }
	}
	__Pin { __Name = vis4; __XCoord = (310,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot3.VI_11; }
	}
	__Pin { __Name = dps1; __XCoord = (10,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_8; }
	}
	__Pin { __Name = dps2; __XCoord = (110,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_9; }
	}
	__Pin { __Name = dps3; __XCoord = (210,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot4.VI_10; }
	}
	__Pin { __Name = dps4; __XCoord = (310,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_4; __SlotChannel[2] = Slot4.VI_11; }
	}
	__Pin { __Name = hdvi1; __XCoord = (10,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_58; }
	}
	__Pin { __Name = hdvi2; __XCoord = (110,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_2; __SlotChannel[2] = Slot8.VI_59; }
	}
	__Pin { __Name = hdvi3; __XCoord = (210,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_3; __SlotChannel[2] = Slot8.VI_60; }
	}
	__Pin { __Name = hdvi4; __XCoord = (310,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_4; __SlotChannel[2] = Slot8.VI_61; }
	}
	__Pin { __Name = awgmw1; __XCoord = (10,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_1_P; __SlotChannel[2] = Slot6.AWG_1_N; }
	}
	__Pin { __Name = awgmw2; __XCoord = (110,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_2_P; __SlotChannel[2] = Slot6.AWG_2_N; }
	}
	__Pin { __Name = awgmw3; __XCoord = (210,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_3_P; __SlotChannel[2] = Slot6.AWG_3_N; }
	}
	__Pin { __Name = awgmw4; __XCoord = (310,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_4_P; __SlotChannel[2] = Slot6.AWG_4_N; }
	}
	__Pin { __Name = digmw1; __XCoord = (10,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_1_P; __SlotChannel[2] = Slot6.DIG_1_N; }
	}
	__Pin { __Name = digmw2; __XCoord = (110,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_2_P; __SlotChannel[2] = Slot6.DIG_2_N; }
	}
	__Pin { __Name = digmw3; __XCoord = (210,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_3_P; __SlotChannel[2] = Slot6.DIG_3_N; }
	}
	__Pin { __Name = digmw4; __XCoord = (310,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_4_P; __SlotChannel[2] = Slot6.DIG_4_N; }
	}
	__Pin { __Name = cbit1; __XCoord = (0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_1; __SlotChannel[2] = Slot9.CBIT_7; }
	}
	__Pin { __Name = cbit2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_2; __SlotChannel[2] = Slot9.CBIT_8; }
	}
	__Pin { __Name = cbit3; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_3; __SlotChannel[2] = Slot9.CBIT_9; }
	}
	__Pin { __Name = cbit4; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_4; __SlotChannel[2] = Slot9.CBIT_10; }
	}
	__Pin { __Name = P12V; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "DIBUP12V" }; __Resource = shared; __SlotChannel[1] = Slot9.P12V_1; }
	}
	__Pin { __Name = P5V; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "DIBUP5V" }; __Resource = shared; __SlotChannel[1] = Slot9.P5V_1; }
	}
	__Pin { __Name = N5V; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "DIBUN5V" }; __Resource = shared; __SlotChannel[1] = Slot9.N5V_1; }
	}
	__Pin { __Name = R5V; __XCoord = (0,0); __Shape = 0; __PinType = res_pt; 
		__Connection[0] { __Instrument { "DIBUR5V" }; __Resource = shared; __SlotChannel[1] = Slot9.R5V_1; }
	}
	__MaxSite = 2;
}

__PinGroup AD_bus {
	__Group = __Expression { __String = "AD15+AD14+AD13+AD12+AD11+AD10+AD9+AD8+AD7+AD6+AD5+AD4+AD3+AD2+AD1+AD0 "; }
}
__PinGroup AD_even {
	__Group = __Expression { __String = "AD14+AD12+AD10+AD8+AD6+AD4+AD2+AD0"; }
}
__PinGroup AD_odd {
	__Group = __Expression { __String = "AD15+AD13+AD11+AD9+AD7+AD5+AD3+AD1"; }
}

__PinGroup AD_1_4 {
	__Group = __Expression { __String = "AD1+AD2+AD3+AD4"; }
}


__PinGroup AD_0_6 {
	__Group = __Expression { __String = "AD6+AD5+AD4+AD3+AD2+AD1+AD0"; }
}

__PinGroup AD_10_15 {
	__Group = __Expression { __String = "AD15+AD14+AD13+AD12+AD11+AD10"; }
}

__PinGroup Ins {
	__Group = __Expression { __String = "Clk+RES+Ready+MN_MX"; }
}
__PinGroup QS {
	__Group = __Expression { __String = "QS1+QS0"; }
}
__PinGroup RQ_gnt {
	__Group = __Expression { __String = "RQ_GT1+RQ_GT0"; }
}
__PinGroup Stats {
	__Group = __Expression { __String = "S0+S1+S2"; }
}

__PinGroup vis_grp {
	__Group = __Expression { __String = "vis1+vis2+vis3+vis4"; }
}

__PinGroup dps_grp {
	__Group = __Expression { __String = "dps1+dps2+dps3+dps4"; }
}

__PinGroup hdvi_grp {
	__Group = __Expression { __String = "hdvi1+hdvi2+hdvi3+hdvi4"; }
}

__PinGroup vi_grp {
	__Group = __Expression { __String = "vis_grp+dps_grp+hdvi_grp"; }
}

__PinGroup awgmw_grp {
	__Group = __Expression { __String = "awgmw1+awgmw2+awgmw3+awgmw4"; }
}

__PinGroup digmw_grp {
	__Group = __Expression { __String = "digmw1+digmw2+digmw3+digmw4"; }
}

__PinGroup multiwave_grp {
	__Group = __Expression { __String = "awgmw_grp+digmw_grp"; }
}

__PinGroup cbit_grp {
	__Group = __Expression { __String = "cbit1+cbit2+cbit3+cbit4"; }
}

__PinGroup power_grp {
	__Group = __Expression { __String = "P12V+P5V+N5V+R5V"; }
}

__PinGroup powerPins {
	__Group = __Expression { __String = "P12V+R5V"; }
}

__OperatorVariable op_out {
    __Comment = "";
    __Expression = __Expression { __String = "#"; __Mode = Output; }
    __Direction = Output;
    __Value = "TRUE";
    __UserMode = Production;
}
__OperatorVariable op_in {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__BinMap Simple_BM {
    __Bin evDefaultBin = 0;
}
__OperatorVariable Test_Category {
    __Comment = "";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__PinType dps_pt {
__Type = VIPin;
}
__PinType res_pt {
__Type = ResourcePin;
}
