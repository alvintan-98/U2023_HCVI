Unison:U0.2:S4.3;

__TestProg my_test {
    __ParamCheck = 0;
        __OperatorVariable[0] = op_out;
        __OperatorVariable[1] = op_in;
        __OperatorVariable[2] = Test_Category;
        __AdapterBoard = validation_bd;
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

__AdapterBoard validation_bd {
	__Pin { __Name = AD15; __Ppid = "1"; __XCoord = (0,120); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_0; __SlotChannel[3] = Slot0.DP_0; __SlotChannel[4] = Slot0.DP_0; }
	}
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_2; __SlotChannel[3] = Slot0.DP_1; __SlotChannel[4] = Slot0.DP_2; }
	}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot1.DP_3; __SlotChannel[3] = Slot0.DP_3; __SlotChannel[4] = Slot1.DP_4; }
	}
	__Pin { __Name = vis1; __XCoord = (10,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_1; __SlotChannel[3] = Slot3.VI_1; __SlotChannel[4] = Slot3.VI_1; }
	}
	__Pin { __Name = vis2; __XCoord = (110,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot3.VI_9; __SlotChannel[3] = Slot3.VI_2; __SlotChannel[4] = Slot3.VI_9; }
	}
	__Pin { __Name = vis3; __XCoord = (210,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_10; __SlotChannel[3] = Slot3.VI_10; __SlotChannel[4] = Slot3.VI_10; }
	}
	__Pin { __Name = vis4; __XCoord = (310,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot3.VI_11; __SlotChannel[3] = Slot3.VI_4; __SlotChannel[4] = Slot3.VI_11; }
	}
	__Pin { __Name = dps1; __XCoord = (10,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_1; __SlotChannel[3] = Slot4.VI_1; __SlotChannel[4] = Slot4.VI_1; }
	}
	__Pin { __Name = dps2; __XCoord = (110,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_9; __SlotChannel[3] = Slot4.VI_9; __SlotChannel[4] = Slot4.VI_2; }
	}
	__Pin { __Name = dps3; __XCoord = (210,0); __Shape = 16; __PinType = dps_pt; 
		__Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot4.VI_10; __SlotChannel[3] = Slot4.VI_4; __SlotChannel[4] = Slot4.VI_11; }
	}
	__Pin { __Name = hdvi1; __XCoord = (10,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_1; __SlotChannel[3] = Slot8.VI_1; __SlotChannel[4] = Slot8.VI_1; }
	}
	__Pin { __Name = hdvi2; __XCoord = (110,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_2; __SlotChannel[2] = Slot8.VI_59; __SlotChannel[3] = Slot8.VI_2; __SlotChannel[4] = Slot8.VI_59; }
	}
	__Pin { __Name = hdvi3; __XCoord = (210,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot8.VI_3; __SlotChannel[2] = Slot8.VI_60; __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_61; }
	}
	__Pin { __Name = awgmw1; __XCoord = (10,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_1_P; __SlotChannel[2] = Slot6.AWG_1_N; __SlotChannel[3] = Slot6.AWG_1_P; __SlotChannel[4] = Slot6.AWG_1_N; }
	}
	__Pin { __Name = awgmw2; __XCoord = (110,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_2_P; __SlotChannel[2] = Slot6.AWG_2_N; __SlotChannel[3] = Slot6.AWG_2_P; __SlotChannel[4] = Slot6.AWG_2_N; }
	}
	__Pin { __Name = awgmw3; __XCoord = (210,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = Slot6.AWG_3_P; __SlotChannel[2] = Slot6.AWG_3_N; __SlotChannel[3] = Slot6.AWG_4_P; __SlotChannel[4] = Slot6.AWG_4_N; }
	}
	__Pin { __Name = digmw2; __XCoord = (110,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_2_P; __SlotChannel[2] = Slot6.DIG_2_N; __SlotChannel[3] = Slot6.DIG_2_P; __SlotChannel[4] = Slot6.DIG_2_N; }
	}
	__Pin { __Name = digmw3; __XCoord = (210,0); __Shape = 16; __PinType = ana_pt; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = Slot6.DIG_3_P; __SlotChannel[2] = Slot6.DIG_3_P; __SlotChannel[3] = Slot6.DIG_3_P; __SlotChannel[4] = Slot6.DIG_3_P; }
	}
	__Pin { __Name = cbit1; __XCoord = (0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_1; __SlotChannel[2] = Slot9.CBIT_7; __SlotChannel[3] = Slot9.CBIT_1; __SlotChannel[4] = Slot9.CBIT_1; }
	}
	__Pin { __Name = cbit2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_2; __SlotChannel[2] = Slot9.CBIT_8; __SlotChannel[3] = Slot9.CBIT_2; __SlotChannel[4] = Slot9.CBIT_8; }
	}
	__Pin { __Name = cbit3; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "DIBUCBIT" }; __SlotChannel[1] = Slot9.CBIT_3; __SlotChannel[2] = Slot9.CBIT_9; __SlotChannel[3] = Slot9.CBIT_4; __SlotChannel[4] = Slot9.CBIT_10; }
	}
	__MaxSite = 4;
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
