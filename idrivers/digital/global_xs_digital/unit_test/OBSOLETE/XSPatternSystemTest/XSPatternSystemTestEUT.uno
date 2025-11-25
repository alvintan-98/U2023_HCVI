Unison:U1.0c:S5.3;

__PinType pwt_in_pt {
    __Type = Digital;
    __Mux = __False;
}
__PinType pwt_out_pt {
    __Type = Digital;
    __Mux = __False;
}
__PinType pwt_bid_pt {
    __Type = Digital;
    __Mux = __False;
}
__PinGroup AllCaptureFailPins2 {
	__Group = __Expression { __String = "P08+P09+P10+P11+P12+P13+P14+P15+P24+P25+P26+P27+P28+P29+P30+P31"; }
}
__PinGroup AllCaptureFailPins1 {
	__Group = __Expression { __String = "P00+P01+P02+P03+P04+P05+P06+P07+P16+P17+P18+P19+P20+P21+P22+P23"; }
}
__PinGroup AllIns {
	__Group = __Expression { __String = "P08+P09+P10+P11+P12+P13+P14+P15"; }
}
__PinGroup AllOuts {
	__Group = __Expression { __String = "P00+P01+P02+P03+P04+P05+P06+P07"; }
}
__PinGroup AllBids {
	__Group = __Expression { __String = "P16+P17+P18+P19+P20+P21+P22+P23+P24+P25+P26+P27+P28+P29+P30+P31"; }
}
__PinGroup AllPinsSorted {
	__Group = __Expression { __String = "P08+P00+P09+P01+P10+P02+P11+P03+P12+P04+P13+P05+P14+P06+P15+P07+P24+P16+P25+P17+P26+P18+P27+P19+P28+P20+P29+P21+P30+P22+P31+P23"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "AllOuts+AllIns+AllBids"; }
}
__Spec time_specs {
    __Category Fmt_10MHz {
        t_freq = "10MHz";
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
        __Inherit Fmt_10MHz;
        t_freq = "2MHz";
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
__Flow PWTFlow {
    OnStart = DiagTestCapture_OnStart;
    OnReset = evDefaultReset;
    OnPowerDown = PwrDownFlow;
    OnInitFlow = OnInitFlow;
    __LoopNotify = __False;
}
__SubFlow evDefaultReset {
    __Node evResetBin_45 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __Exec = evResetBin;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = evResetBin_45;
}
__SubFlow OnInitFlow {
    __Node Test_0_61 {
        __XCoord = (40,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __Exec = ConnectPins;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = Test_0_61;
}
__TestProg BurstHUT {
    __ParamCheck = 1;
        __OperatorVariable[0] = ForceFail;
        __OperatorVariable[1] = CaptureFailContinueOnFail;
        __OperatorVariable[2] = CaptureFailDebugPrint;
        __OperatorVariable[3] = CaptureAllContinueOnFail;
        __OperatorVariable[4] = CaptureAllDebugPrint;
        __OperatorVariable[5] = CaptureSelectedContinueOnFail;
        __OperatorVariable[6] = CaptureSelectedDebugPrint;
        __AdapterBoard = FVLB2_24sites_20;
        __Flow = PWTFlow;
        __BinMap = PWTDemo_BM;
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __DatalogObject[0] {
//            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
        }
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 5;
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
    __FastBinning = __True;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
          "./";
        }
}

__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__WaveformCapture DebugCap1 {
  __Start "1";
  __Stop "16";
  __Resolution "2nS";
  __Steps "15";
  __Pins "AllPins" {
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
	__ScopeDriveSize "10";
	__ScopeHi "5V";
	__ScopeLo "-500mV";
  }
  __Pins "P00+P01+P02+P03+P28+P29+P30+P31" {
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "3V";
	__ScopeLo "0V";
  }
  __Pins "AllPinsSorted" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
	__ScopeHi "3.2V";
	__ScopeLo "-200mV";
  }
  __Pins "P00+P08+P01+P09+P02+P10+P03+P11+P04+P12+P05+P13+P06+P14+P07+P15" {
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}
__Mask ACMask {
    tfreq = Typ;
    tper = Typ;
    t00 = Typ;
    t10 = Typ;
    t20 = Typ;
    t30 = Typ;
    t40 = Typ;
    t50 = Typ;
    t60 = Typ;
    t70 = Typ;
    t80 = Typ;
    t90 = Typ;
    t100 = Typ;
    t120 = Typ;
    t140 = Typ;
    t160 = Typ;
    t180 = Typ;
    t200 = Typ;
    ton = Typ;
    tstrobe = Typ;
    tdata = Typ;
    toff = Typ;
}
__Spec ACSpec {
    __Category Cat1 {
        tfreq = "10MHz";
        tper = "1/tfreq";
        t00 = "tper * 0";
        t10 = "tper * 0.1";
        t20 = "tper * 0.2";
        t30 = "tper * 0.3";
        t40 = "tper *0.4";
        t50 = "tper *0.5";
        t60 = "tper * 0.6";
        t70 = "tper * 0.7";
        t80 = "tper * 0.8";
        t90 = "tper * 0.9";
        t100 = "tper * 1.0";
        t120 = "tper * 1.2";
        t140 = "tper * 1.4";
        t160 = "tper * 1.6";
        t180 = "tper * 1.8";
        t200 = "tper * 2.0";
        ton = "tper * 0.2";
        tdata = "tper * 0.4";
        tstrobe = "tper * 0.8";
        toff = "tper * 0.2";
    }
    __ParamGlobals {
            tfreq { __Type = Hz; }
            tper { __Type = s; }
            t00 { __Type = s; }
            t10 { __Type = s; }
            t20 { __Type = s; }
            t30 { __Type = s; }
            t40 { __Type = s; }
            t50 { __Type = s; }
            t60 { __Type = s; }
            t70 { __Type = s; }
            t80 { __Type = s; }
            t90 { __Type = s; }
            t100 { __Type = s; }
            t120 { __Type = s; }
            t140 { __Type = s; }
            t160 { __Type = s; }
            t180 { __Type = s; }
            t200 { __Type = s; }
            ton { __Type = s; }
            tdata { __Type = s; }
            tstrobe { __Type = s; }
            toff { __Type = s; }
    }
}
__Levels FuncLevels {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = InPins;
    	__Group = __Expression { __String = "AllIns"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
    __Column[1] {
    	__LevelsColumnType = evDigitalType;
    	__Title = OutPins;
    	__Group = __Expression { __String = "AllOuts"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
    __Column[2] {
    	__LevelsColumnType = evDigitalType;
    	__Title = BidPins;
    	__Group = __Expression { __String = "AllBids"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}
__Mask DCMask {
    vil = Typ;
    vih = Typ;
    vol = Typ;
    voh = Typ;
    iol = Typ;
    ioh = Typ;
    vref = Typ;
    vtt = Typ;
    vol_vtt = Typ;
    voh_vtt = Typ;
    vtmp = Typ;
    fi1 = Typ;
    fi2 = Typ;
    fi3 = Typ;
    fi4 = Typ;
    fi5 = Typ;
    fi6 = Typ;
    fi7 = Typ;
    fi8 = Typ;
    rlv1 = Typ;
    rlv2 = Typ;
    rlv3 = Typ;
    rlv4 = Typ;
    rlv5 = Typ;
    rlv6 = Typ;
    rlv7 = Typ;
    rlv8 = Typ;
    vm1 = Typ;
    vm2 = Typ;
    vm3 = Typ;
    vm4 = Typ;
    vm5 = Typ;
    vm6 = Typ;
    vm7 = Typ;
    vm8 = Typ;
    gmin = Typ;
    gmax = Typ;
    path_r = Typ;
}
__Spec DCSpec {
    __Category DCCat1 {
        vil = "0V";
        vih = "3V";
        vol = "1V";
        voh = "2V";
        iol = "4mA";
        ioh = "-4mA";
        vref = "vil+(vih-vil) * 0.5";
        vtt = "vil+(vih-vil) * 1.0";
        vol_vtt = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.5)";
        voh_vtt = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.5)";
        vtmp = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.25)";
        fi1.Min = "fi1.Typ - ((fi1.Typ * 0.02) - 80nA)";
        fi1.Typ = "2mA ";
        fi1.Max = "fi1.Typ + ((fi1.Typ * 0.02) + 80nA)";
        fi2.Min = "fi2.Typ - ((fi2.Typ * 0.02) - 80nA)";
        fi2.Typ = "2mA";
        fi2.Max = "fi2.Typ + ((fi2.Typ * 0.02) + 80nA)";
        fi3.Min = "fi3.Typ - ((fi3.Typ * 0.02) - 80nA)";
        fi3.Typ = "1mA";
        fi3.Max = "fi3.Typ + ((fi3.Typ * 0.02) + 80nA)";
        fi4.Min = "fi4.Typ - ((fi4.Typ * 0.02) - 80nA)";
        fi4.Typ = "1mA";
        fi4.Max = "fi4.Typ + ((fi4.Typ * 0.02) + 80nA)";
        fi5.Min = "fi5.Typ - ((fi5.Typ * 0.02) - 80nA)";
        fi5.Typ = "100uA";
        fi5.Max = "fi5.Typ + ((fi5.Typ * 0.02) + 80nA)";
        fi6.Min = "fi6.Typ - ((fi6.Typ * 0.02) - 80nA)";
        fi6.Typ = "100uA";
        fi6.Max = "fi6.Typ + ((fi6.Typ * 0.02) + 80nA)";
        fi7.Min = "fi7.Typ - ((fi7.Typ * 0.02) - 80nA)";
        fi7.Typ = "10uA";
        fi7.Max = "fi7.Typ + ((fi7.Typ * 0.02) + 80nA)";
        fi8.Min = "fi8.Typ - ((fi8.Typ * 0.02) - 80nA)";
        fi8.Typ = "10uA";
        fi8.Max = "fi8.Typ + ((fi8.Typ * 0.02) + 80nA)";
        rlv1 = "31.25Ohm";
        rlv2 = "125Ohm";
        rlv3 = "500Ohm";
        rlv4 = "1950Ohm";
        rlv5 = "7810Ohm";
        rlv6 = "31.25KOhm";
        rlv7 = "125KOhm";
        rlv8 = "500KOhm";
        vm1.Min = "((vref + (fi1.Min * (rlv1 + path_r))) - 25mV - 15mV) * gmin";
        vm1.Typ = "vref + (fi1 * (rlv1 + path_r))";
        vm1.Max = "((vref + (fi1.Max * (rlv1 + path_r))) + 25mV + 15mV) * gmax";
        vm2.Min = "((vref + (fi2.Min * (rlv2 + path_r))) - 25mV - 15mV) * gmin";
        vm2.Typ = "vref + (fi2 * (rlv2 + path_r))";
        vm2.Max = "((vref + (fi2.Max * (rlv2 + path_r))) + 25mV + 15mV) * gmax";
        vm3.Min = "((vref + (fi3.Min * (rlv3 + path_r))) - 25mV - 15mV) * gmin";
        vm3.Typ = "vref + (fi3 * (rlv3 + path_r))";
        vm3.Max = "((vref + (fi3.Max * (rlv3 + path_r))) + 25mV + 15mV) * gmax";
        vm4.Min = "((vref + (fi4.Min * (rlv4 + path_r))) - 25mV - 15mV) * gmin";
        vm4.Typ = "vref + (fi4 * (rlv4 + path_r))";
        vm4.Max = "((vref + (fi4.Max * (rlv4 + path_r))) + 25mV + 15mV) * gmax";
        vm5.Min = "((vref + (fi5.Min * (rlv5 + path_r))) - 25mV - 15mV) * gmin";
        vm5.Typ = "vref + (fi5 * (rlv5 + path_r))";
        vm5.Max = "((vref + (fi5.Max * (rlv5 + path_r))) + 25mV + 15mV) * gmax";
        vm6.Min = "((vref + (fi6.Min * (rlv6 + path_r))) - 25mV - 15mV) * gmin";
        vm6.Typ = "vref + (fi6 * (rlv6 + path_r))";
        vm6.Max = "((vref + (fi6.Max * (rlv6 + path_r))) + 25mV + 15mV) * gmax";
        vm7.Min = "((vref + (fi7.Min * (rlv7 + path_r))) - 25mV - 15mV) * gmin";
        vm7.Typ = "vref + (fi7 * (rlv7 + path_r))";
        vm7.Max = "((vref + (fi7.Max * (rlv7 + path_r))) + 25mV + 15mV) * gmax";
        vm8.Min = "((vref + (fi8.Min * (rlv8 + path_r))) - 25mV - 15mV) * gmin";
        vm8.Typ = "vref + (fi8 * (rlv8 + path_r))";
        vm8.Max = "((vref + (fi8.Max * (rlv8 + path_r))) + 25mV + 15mV) * gmax";
        gmin = "0.90";
        gmax = "1.10";
        path_r = "3.5Ohm * 2";
    }
    __ParamGlobals {
            vil { __Type = V; }
            vih { __Type = V; }
            vol { __Type = V; }
            voh { __Type = V; }
            iol { __Type = A; }
            ioh { __Type = A; }
            vref { __Type = V; }
            vtt { __Type = V; }
            vol_vtt { __Type = V; }
            voh_vtt { __Type = V; }
            vtmp { __Type = V; }
            fi1 { __Type = A; }
            fi2 { __Type = A; }
            fi3 { __Type = A; }
            fi4 { __Type = A; }
            fi5 { __Type = A; }
            fi6 { __Type = A; }
            fi7 { __Type = A; }
            fi8 { __Type = A; }
            rlv1 { __Type = Ohm; }
            rlv2 { __Type = Ohm; }
            rlv3 { __Type = Ohm; }
            rlv4 { __Type = Ohm; }
            rlv5 { __Type = Ohm; }
            rlv6 { __Type = Ohm; }
            rlv7 { __Type = Ohm; }
            rlv8 { __Type = Ohm; }
            vm1 { __Type = V; }
            vm2 { __Type = V; }
            vm3 { __Type = V; }
            vm4 { __Type = V; }
            vm5 { __Type = V; }
            vm6 { __Type = V; }
            vm7 { __Type = V; }
            vm8 { __Type = V; }
            gmin { __Type = SCALAR; }
            gmax { __Type = SCALAR; }
            path_r { __Type = Ohm; }
    }
}
__SubFlow PwrDownFlow {
    __Node Test_0_63 {
        __XCoord = (52,61);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = DisconnectPins;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = Test_0_63;
}

__AdapterBoard FVLB2_20sites_40 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot16.DP_16; __SlotChannel[18] = Slot48.DP_16; __SlotChannel[19] = Slot80.DP_16; __SlotChannel[20] = Slot112.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot16.DP_17; __SlotChannel[18] = Slot48.DP_17; __SlotChannel[19] = Slot80.DP_17; __SlotChannel[20] = Slot112.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot16.DP_18; __SlotChannel[18] = Slot48.DP_18; __SlotChannel[19] = Slot80.DP_18; __SlotChannel[20] = Slot112.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot16.DP_19; __SlotChannel[18] = Slot48.DP_19; __SlotChannel[19] = Slot80.DP_19; __SlotChannel[20] = Slot112.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot16.DP_20; __SlotChannel[18] = Slot48.DP_20; __SlotChannel[19] = Slot80.DP_20; __SlotChannel[20] = Slot112.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot16.DP_21; __SlotChannel[18] = Slot48.DP_21; __SlotChannel[19] = Slot80.DP_21; __SlotChannel[20] = Slot112.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot16.DP_22; __SlotChannel[18] = Slot48.DP_22; __SlotChannel[19] = Slot80.DP_22; __SlotChannel[20] = Slot112.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot16.DP_23; __SlotChannel[18] = Slot48.DP_23; __SlotChannel[19] = Slot80.DP_23; __SlotChannel[20] = Slot112.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot16.DP_24; __SlotChannel[18] = Slot48.DP_24; __SlotChannel[19] = Slot80.DP_24; __SlotChannel[20] = Slot112.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot16.DP_25; __SlotChannel[18] = Slot48.DP_25; __SlotChannel[19] = Slot80.DP_25; __SlotChannel[20] = Slot112.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot16.DP_26; __SlotChannel[18] = Slot48.DP_26; __SlotChannel[19] = Slot80.DP_26; __SlotChannel[20] = Slot112.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot16.DP_27; __SlotChannel[18] = Slot48.DP_27; __SlotChannel[19] = Slot80.DP_27; __SlotChannel[20] = Slot112.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot16.DP_28; __SlotChannel[18] = Slot48.DP_28; __SlotChannel[19] = Slot80.DP_28; __SlotChannel[20] = Slot112.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot16.DP_29; __SlotChannel[18] = Slot48.DP_29; __SlotChannel[19] = Slot80.DP_29; __SlotChannel[20] = Slot112.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot16.DP_30; __SlotChannel[18] = Slot48.DP_30; __SlotChannel[19] = Slot80.DP_30; __SlotChannel[20] = Slot112.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot16.DP_31; __SlotChannel[18] = Slot48.DP_31; __SlotChannel[19] = Slot80.DP_31; __SlotChannel[20] = Slot112.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot18.DP_16; __SlotChannel[18] = Slot50.DP_16; __SlotChannel[19] = Slot82.DP_16; __SlotChannel[20] = Slot114.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot18.DP_17; __SlotChannel[18] = Slot50.DP_17; __SlotChannel[19] = Slot82.DP_17; __SlotChannel[20] = Slot114.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot18.DP_18; __SlotChannel[18] = Slot50.DP_18; __SlotChannel[19] = Slot82.DP_18; __SlotChannel[20] = Slot114.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot18.DP_19; __SlotChannel[18] = Slot50.DP_19; __SlotChannel[19] = Slot82.DP_19; __SlotChannel[20] = Slot114.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot18.DP_20; __SlotChannel[18] = Slot50.DP_20; __SlotChannel[19] = Slot82.DP_20; __SlotChannel[20] = Slot114.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot18.DP_21; __SlotChannel[18] = Slot50.DP_21; __SlotChannel[19] = Slot82.DP_21; __SlotChannel[20] = Slot114.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot18.DP_22; __SlotChannel[18] = Slot50.DP_22; __SlotChannel[19] = Slot82.DP_22; __SlotChannel[20] = Slot114.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot18.DP_23; __SlotChannel[18] = Slot50.DP_23; __SlotChannel[19] = Slot82.DP_23; __SlotChannel[20] = Slot114.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot18.DP_24; __SlotChannel[18] = Slot50.DP_24; __SlotChannel[19] = Slot82.DP_24; __SlotChannel[20] = Slot114.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot18.DP_25; __SlotChannel[18] = Slot50.DP_25; __SlotChannel[19] = Slot82.DP_25; __SlotChannel[20] = Slot114.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot18.DP_26; __SlotChannel[18] = Slot50.DP_26; __SlotChannel[19] = Slot82.DP_26; __SlotChannel[20] = Slot114.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot18.DP_27; __SlotChannel[18] = Slot50.DP_27; __SlotChannel[19] = Slot82.DP_27; __SlotChannel[20] = Slot114.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot18.DP_28; __SlotChannel[18] = Slot50.DP_28; __SlotChannel[19] = Slot82.DP_28; __SlotChannel[20] = Slot114.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot18.DP_29; __SlotChannel[18] = Slot50.DP_29; __SlotChannel[19] = Slot82.DP_29; __SlotChannel[20] = Slot114.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot18.DP_30; __SlotChannel[18] = Slot50.DP_30; __SlotChannel[19] = Slot82.DP_30; __SlotChannel[20] = Slot114.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot18.DP_31; __SlotChannel[18] = Slot50.DP_31; __SlotChannel[19] = Slot82.DP_31; __SlotChannel[20] = Slot114.DP_31; }
    }
    __MaxSite = 20;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_41 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot15.DP_16; __SlotChannel[18] = Slot47.DP_16; __SlotChannel[19] = Slot79.DP_16; __SlotChannel[20] = Slot111.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot15.DP_17; __SlotChannel[18] = Slot47.DP_17; __SlotChannel[19] = Slot79.DP_17; __SlotChannel[20] = Slot111.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot15.DP_18; __SlotChannel[18] = Slot47.DP_18; __SlotChannel[19] = Slot79.DP_18; __SlotChannel[20] = Slot111.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot15.DP_19; __SlotChannel[18] = Slot47.DP_19; __SlotChannel[19] = Slot79.DP_19; __SlotChannel[20] = Slot111.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot15.DP_20; __SlotChannel[18] = Slot47.DP_20; __SlotChannel[19] = Slot79.DP_20; __SlotChannel[20] = Slot111.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot15.DP_21; __SlotChannel[18] = Slot47.DP_21; __SlotChannel[19] = Slot79.DP_21; __SlotChannel[20] = Slot111.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot15.DP_22; __SlotChannel[18] = Slot47.DP_22; __SlotChannel[19] = Slot79.DP_22; __SlotChannel[20] = Slot111.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot15.DP_23; __SlotChannel[18] = Slot47.DP_23; __SlotChannel[19] = Slot79.DP_23; __SlotChannel[20] = Slot111.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot15.DP_24; __SlotChannel[18] = Slot47.DP_24; __SlotChannel[19] = Slot79.DP_24; __SlotChannel[20] = Slot111.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot15.DP_25; __SlotChannel[18] = Slot47.DP_25; __SlotChannel[19] = Slot79.DP_25; __SlotChannel[20] = Slot111.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot15.DP_26; __SlotChannel[18] = Slot47.DP_26; __SlotChannel[19] = Slot79.DP_26; __SlotChannel[20] = Slot111.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot15.DP_27; __SlotChannel[18] = Slot47.DP_27; __SlotChannel[19] = Slot79.DP_27; __SlotChannel[20] = Slot111.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot15.DP_28; __SlotChannel[18] = Slot47.DP_28; __SlotChannel[19] = Slot79.DP_28; __SlotChannel[20] = Slot111.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot15.DP_29; __SlotChannel[18] = Slot47.DP_29; __SlotChannel[19] = Slot79.DP_29; __SlotChannel[20] = Slot111.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot15.DP_30; __SlotChannel[18] = Slot47.DP_30; __SlotChannel[19] = Slot79.DP_30; __SlotChannel[20] = Slot111.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot15.DP_31; __SlotChannel[18] = Slot47.DP_31; __SlotChannel[19] = Slot79.DP_31; __SlotChannel[20] = Slot111.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot19.DP_16; __SlotChannel[18] = Slot51.DP_16; __SlotChannel[19] = Slot83.DP_16; __SlotChannel[20] = Slot115.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot19.DP_17; __SlotChannel[18] = Slot51.DP_17; __SlotChannel[19] = Slot83.DP_17; __SlotChannel[20] = Slot115.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot19.DP_18; __SlotChannel[18] = Slot51.DP_18; __SlotChannel[19] = Slot83.DP_18; __SlotChannel[20] = Slot115.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot19.DP_19; __SlotChannel[18] = Slot51.DP_19; __SlotChannel[19] = Slot83.DP_19; __SlotChannel[20] = Slot115.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot19.DP_20; __SlotChannel[18] = Slot51.DP_20; __SlotChannel[19] = Slot83.DP_20; __SlotChannel[20] = Slot115.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot19.DP_21; __SlotChannel[18] = Slot51.DP_21; __SlotChannel[19] = Slot83.DP_21; __SlotChannel[20] = Slot115.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot19.DP_22; __SlotChannel[18] = Slot51.DP_22; __SlotChannel[19] = Slot83.DP_22; __SlotChannel[20] = Slot115.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot19.DP_23; __SlotChannel[18] = Slot51.DP_23; __SlotChannel[19] = Slot83.DP_23; __SlotChannel[20] = Slot115.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot19.DP_24; __SlotChannel[18] = Slot51.DP_24; __SlotChannel[19] = Slot83.DP_24; __SlotChannel[20] = Slot115.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot19.DP_25; __SlotChannel[18] = Slot51.DP_25; __SlotChannel[19] = Slot83.DP_25; __SlotChannel[20] = Slot115.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot19.DP_26; __SlotChannel[18] = Slot51.DP_26; __SlotChannel[19] = Slot83.DP_26; __SlotChannel[20] = Slot115.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot19.DP_27; __SlotChannel[18] = Slot51.DP_27; __SlotChannel[19] = Slot83.DP_27; __SlotChannel[20] = Slot115.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot19.DP_28; __SlotChannel[18] = Slot51.DP_28; __SlotChannel[19] = Slot83.DP_28; __SlotChannel[20] = Slot115.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot19.DP_29; __SlotChannel[18] = Slot51.DP_29; __SlotChannel[19] = Slot83.DP_29; __SlotChannel[20] = Slot115.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot19.DP_30; __SlotChannel[18] = Slot51.DP_30; __SlotChannel[19] = Slot83.DP_30; __SlotChannel[20] = Slot115.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot19.DP_31; __SlotChannel[18] = Slot51.DP_31; __SlotChannel[19] = Slot83.DP_31; __SlotChannel[20] = Slot115.DP_31; }
    }
    __MaxSite = 20;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_42 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot14.DP_16; __SlotChannel[18] = Slot46.DP_16; __SlotChannel[19] = Slot78.DP_16; __SlotChannel[20] = Slot110.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot14.DP_17; __SlotChannel[18] = Slot46.DP_17; __SlotChannel[19] = Slot78.DP_17; __SlotChannel[20] = Slot110.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot14.DP_18; __SlotChannel[18] = Slot46.DP_18; __SlotChannel[19] = Slot78.DP_18; __SlotChannel[20] = Slot110.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot14.DP_19; __SlotChannel[18] = Slot46.DP_19; __SlotChannel[19] = Slot78.DP_19; __SlotChannel[20] = Slot110.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot14.DP_20; __SlotChannel[18] = Slot46.DP_20; __SlotChannel[19] = Slot78.DP_20; __SlotChannel[20] = Slot110.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot14.DP_21; __SlotChannel[18] = Slot46.DP_21; __SlotChannel[19] = Slot78.DP_21; __SlotChannel[20] = Slot110.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot14.DP_22; __SlotChannel[18] = Slot46.DP_22; __SlotChannel[19] = Slot78.DP_22; __SlotChannel[20] = Slot110.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot14.DP_23; __SlotChannel[18] = Slot46.DP_23; __SlotChannel[19] = Slot78.DP_23; __SlotChannel[20] = Slot110.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot14.DP_24; __SlotChannel[18] = Slot46.DP_24; __SlotChannel[19] = Slot78.DP_24; __SlotChannel[20] = Slot110.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot14.DP_25; __SlotChannel[18] = Slot46.DP_25; __SlotChannel[19] = Slot78.DP_25; __SlotChannel[20] = Slot110.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot14.DP_26; __SlotChannel[18] = Slot46.DP_26; __SlotChannel[19] = Slot78.DP_26; __SlotChannel[20] = Slot110.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot14.DP_27; __SlotChannel[18] = Slot46.DP_27; __SlotChannel[19] = Slot78.DP_27; __SlotChannel[20] = Slot110.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot14.DP_28; __SlotChannel[18] = Slot46.DP_28; __SlotChannel[19] = Slot78.DP_28; __SlotChannel[20] = Slot110.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot14.DP_29; __SlotChannel[18] = Slot46.DP_29; __SlotChannel[19] = Slot78.DP_29; __SlotChannel[20] = Slot110.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot14.DP_30; __SlotChannel[18] = Slot46.DP_30; __SlotChannel[19] = Slot78.DP_30; __SlotChannel[20] = Slot110.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot14.DP_31; __SlotChannel[18] = Slot46.DP_31; __SlotChannel[19] = Slot78.DP_31; __SlotChannel[20] = Slot110.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot20.DP_16; __SlotChannel[18] = Slot52.DP_16; __SlotChannel[19] = Slot84.DP_16; __SlotChannel[20] = Slot116.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot20.DP_17; __SlotChannel[18] = Slot52.DP_17; __SlotChannel[19] = Slot84.DP_17; __SlotChannel[20] = Slot116.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot20.DP_18; __SlotChannel[18] = Slot52.DP_18; __SlotChannel[19] = Slot84.DP_18; __SlotChannel[20] = Slot116.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot20.DP_19; __SlotChannel[18] = Slot52.DP_19; __SlotChannel[19] = Slot84.DP_19; __SlotChannel[20] = Slot116.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot20.DP_20; __SlotChannel[18] = Slot52.DP_20; __SlotChannel[19] = Slot84.DP_20; __SlotChannel[20] = Slot116.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot20.DP_21; __SlotChannel[18] = Slot52.DP_21; __SlotChannel[19] = Slot84.DP_21; __SlotChannel[20] = Slot116.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot20.DP_22; __SlotChannel[18] = Slot52.DP_22; __SlotChannel[19] = Slot84.DP_22; __SlotChannel[20] = Slot116.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot20.DP_23; __SlotChannel[18] = Slot52.DP_23; __SlotChannel[19] = Slot84.DP_23; __SlotChannel[20] = Slot116.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot20.DP_24; __SlotChannel[18] = Slot52.DP_24; __SlotChannel[19] = Slot84.DP_24; __SlotChannel[20] = Slot116.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot20.DP_25; __SlotChannel[18] = Slot52.DP_25; __SlotChannel[19] = Slot84.DP_25; __SlotChannel[20] = Slot116.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot20.DP_26; __SlotChannel[18] = Slot52.DP_26; __SlotChannel[19] = Slot84.DP_26; __SlotChannel[20] = Slot116.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot20.DP_27; __SlotChannel[18] = Slot52.DP_27; __SlotChannel[19] = Slot84.DP_27; __SlotChannel[20] = Slot116.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot20.DP_28; __SlotChannel[18] = Slot52.DP_28; __SlotChannel[19] = Slot84.DP_28; __SlotChannel[20] = Slot116.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot20.DP_29; __SlotChannel[18] = Slot52.DP_29; __SlotChannel[19] = Slot84.DP_29; __SlotChannel[20] = Slot116.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot20.DP_30; __SlotChannel[18] = Slot52.DP_30; __SlotChannel[19] = Slot84.DP_30; __SlotChannel[20] = Slot116.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot20.DP_31; __SlotChannel[18] = Slot52.DP_31; __SlotChannel[19] = Slot84.DP_31; __SlotChannel[20] = Slot116.DP_31; }
    }
    __MaxSite = 20;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_43 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot13.DP_16; __SlotChannel[18] = Slot45.DP_16; __SlotChannel[19] = Slot77.DP_16; __SlotChannel[20] = Slot109.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot13.DP_17; __SlotChannel[18] = Slot45.DP_17; __SlotChannel[19] = Slot77.DP_17; __SlotChannel[20] = Slot109.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot13.DP_18; __SlotChannel[18] = Slot45.DP_18; __SlotChannel[19] = Slot77.DP_18; __SlotChannel[20] = Slot109.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot13.DP_19; __SlotChannel[18] = Slot45.DP_19; __SlotChannel[19] = Slot77.DP_19; __SlotChannel[20] = Slot109.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot13.DP_20; __SlotChannel[18] = Slot45.DP_20; __SlotChannel[19] = Slot77.DP_20; __SlotChannel[20] = Slot109.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot13.DP_21; __SlotChannel[18] = Slot45.DP_21; __SlotChannel[19] = Slot77.DP_21; __SlotChannel[20] = Slot109.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot13.DP_22; __SlotChannel[18] = Slot45.DP_22; __SlotChannel[19] = Slot77.DP_22; __SlotChannel[20] = Slot109.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot13.DP_23; __SlotChannel[18] = Slot45.DP_23; __SlotChannel[19] = Slot77.DP_23; __SlotChannel[20] = Slot109.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot13.DP_24; __SlotChannel[18] = Slot45.DP_24; __SlotChannel[19] = Slot77.DP_24; __SlotChannel[20] = Slot109.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot13.DP_25; __SlotChannel[18] = Slot45.DP_25; __SlotChannel[19] = Slot77.DP_25; __SlotChannel[20] = Slot109.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot13.DP_26; __SlotChannel[18] = Slot45.DP_26; __SlotChannel[19] = Slot77.DP_26; __SlotChannel[20] = Slot109.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot13.DP_27; __SlotChannel[18] = Slot45.DP_27; __SlotChannel[19] = Slot77.DP_27; __SlotChannel[20] = Slot109.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot13.DP_28; __SlotChannel[18] = Slot45.DP_28; __SlotChannel[19] = Slot77.DP_28; __SlotChannel[20] = Slot109.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot13.DP_29; __SlotChannel[18] = Slot45.DP_29; __SlotChannel[19] = Slot77.DP_29; __SlotChannel[20] = Slot109.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot13.DP_30; __SlotChannel[18] = Slot45.DP_30; __SlotChannel[19] = Slot77.DP_30; __SlotChannel[20] = Slot109.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot13.DP_31; __SlotChannel[18] = Slot45.DP_31; __SlotChannel[19] = Slot77.DP_31; __SlotChannel[20] = Slot109.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot21.DP_16; __SlotChannel[18] = Slot53.DP_16; __SlotChannel[19] = Slot85.DP_16; __SlotChannel[20] = Slot117.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot21.DP_17; __SlotChannel[18] = Slot53.DP_17; __SlotChannel[19] = Slot85.DP_17; __SlotChannel[20] = Slot117.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot21.DP_18; __SlotChannel[18] = Slot53.DP_18; __SlotChannel[19] = Slot85.DP_18; __SlotChannel[20] = Slot117.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot21.DP_19; __SlotChannel[18] = Slot53.DP_19; __SlotChannel[19] = Slot85.DP_19; __SlotChannel[20] = Slot117.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot21.DP_20; __SlotChannel[18] = Slot53.DP_20; __SlotChannel[19] = Slot85.DP_20; __SlotChannel[20] = Slot117.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot21.DP_21; __SlotChannel[18] = Slot53.DP_21; __SlotChannel[19] = Slot85.DP_21; __SlotChannel[20] = Slot117.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot21.DP_22; __SlotChannel[18] = Slot53.DP_22; __SlotChannel[19] = Slot85.DP_22; __SlotChannel[20] = Slot117.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot21.DP_23; __SlotChannel[18] = Slot53.DP_23; __SlotChannel[19] = Slot85.DP_23; __SlotChannel[20] = Slot117.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot21.DP_24; __SlotChannel[18] = Slot53.DP_24; __SlotChannel[19] = Slot85.DP_24; __SlotChannel[20] = Slot117.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot21.DP_25; __SlotChannel[18] = Slot53.DP_25; __SlotChannel[19] = Slot85.DP_25; __SlotChannel[20] = Slot117.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot21.DP_26; __SlotChannel[18] = Slot53.DP_26; __SlotChannel[19] = Slot85.DP_26; __SlotChannel[20] = Slot117.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot21.DP_27; __SlotChannel[18] = Slot53.DP_27; __SlotChannel[19] = Slot85.DP_27; __SlotChannel[20] = Slot117.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot21.DP_28; __SlotChannel[18] = Slot53.DP_28; __SlotChannel[19] = Slot85.DP_28; __SlotChannel[20] = Slot117.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot21.DP_29; __SlotChannel[18] = Slot53.DP_29; __SlotChannel[19] = Slot85.DP_29; __SlotChannel[20] = Slot117.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot21.DP_30; __SlotChannel[18] = Slot53.DP_30; __SlotChannel[19] = Slot85.DP_30; __SlotChannel[20] = Slot117.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot21.DP_31; __SlotChannel[18] = Slot53.DP_31; __SlotChannel[19] = Slot85.DP_31; __SlotChannel[20] = Slot117.DP_31; }
    }
    __MaxSite = 20;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_24sites_20 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot16.DP_16; __SlotChannel[18] = Slot14.DP_16; __SlotChannel[19] = Slot48.DP_16; __SlotChannel[20] = Slot46.DP_16; __SlotChannel[21] = Slot80.DP_16; __SlotChannel[22] = Slot78.DP_16; __SlotChannel[23] = Slot112.DP_16; __SlotChannel[24] = Slot110.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot16.DP_17; __SlotChannel[18] = Slot14.DP_17; __SlotChannel[19] = Slot48.DP_17; __SlotChannel[20] = Slot46.DP_17; __SlotChannel[21] = Slot80.DP_17; __SlotChannel[22] = Slot78.DP_17; __SlotChannel[23] = Slot112.DP_17; __SlotChannel[24] = Slot110.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot16.DP_18; __SlotChannel[18] = Slot14.DP_18; __SlotChannel[19] = Slot48.DP_18; __SlotChannel[20] = Slot46.DP_18; __SlotChannel[21] = Slot80.DP_18; __SlotChannel[22] = Slot78.DP_18; __SlotChannel[23] = Slot112.DP_18; __SlotChannel[24] = Slot110.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot16.DP_19; __SlotChannel[18] = Slot14.DP_19; __SlotChannel[19] = Slot48.DP_19; __SlotChannel[20] = Slot46.DP_19; __SlotChannel[21] = Slot80.DP_19; __SlotChannel[22] = Slot78.DP_19; __SlotChannel[23] = Slot112.DP_19; __SlotChannel[24] = Slot110.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot16.DP_20; __SlotChannel[18] = Slot14.DP_20; __SlotChannel[19] = Slot48.DP_20; __SlotChannel[20] = Slot46.DP_20; __SlotChannel[21] = Slot80.DP_20; __SlotChannel[22] = Slot78.DP_20; __SlotChannel[23] = Slot112.DP_20; __SlotChannel[24] = Slot110.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot16.DP_21; __SlotChannel[18] = Slot14.DP_21; __SlotChannel[19] = Slot48.DP_21; __SlotChannel[20] = Slot46.DP_21; __SlotChannel[21] = Slot80.DP_21; __SlotChannel[22] = Slot78.DP_21; __SlotChannel[23] = Slot112.DP_21; __SlotChannel[24] = Slot110.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot16.DP_22; __SlotChannel[18] = Slot14.DP_22; __SlotChannel[19] = Slot48.DP_22; __SlotChannel[20] = Slot46.DP_22; __SlotChannel[21] = Slot80.DP_22; __SlotChannel[22] = Slot78.DP_22; __SlotChannel[23] = Slot112.DP_22; __SlotChannel[24] = Slot110.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot16.DP_23; __SlotChannel[18] = Slot14.DP_23; __SlotChannel[19] = Slot48.DP_23; __SlotChannel[20] = Slot46.DP_23; __SlotChannel[21] = Slot80.DP_23; __SlotChannel[22] = Slot78.DP_23; __SlotChannel[23] = Slot112.DP_23; __SlotChannel[24] = Slot110.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot16.DP_24; __SlotChannel[18] = Slot14.DP_24; __SlotChannel[19] = Slot48.DP_24; __SlotChannel[20] = Slot46.DP_24; __SlotChannel[21] = Slot80.DP_24; __SlotChannel[22] = Slot78.DP_24; __SlotChannel[23] = Slot112.DP_24; __SlotChannel[24] = Slot110.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot16.DP_25; __SlotChannel[18] = Slot14.DP_25; __SlotChannel[19] = Slot48.DP_25; __SlotChannel[20] = Slot46.DP_25; __SlotChannel[21] = Slot80.DP_25; __SlotChannel[22] = Slot78.DP_25; __SlotChannel[23] = Slot112.DP_25; __SlotChannel[24] = Slot110.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot16.DP_26; __SlotChannel[18] = Slot14.DP_26; __SlotChannel[19] = Slot48.DP_26; __SlotChannel[20] = Slot46.DP_26; __SlotChannel[21] = Slot80.DP_26; __SlotChannel[22] = Slot78.DP_26; __SlotChannel[23] = Slot112.DP_26; __SlotChannel[24] = Slot110.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot16.DP_27; __SlotChannel[18] = Slot14.DP_27; __SlotChannel[19] = Slot48.DP_27; __SlotChannel[20] = Slot46.DP_27; __SlotChannel[21] = Slot80.DP_27; __SlotChannel[22] = Slot78.DP_27; __SlotChannel[23] = Slot112.DP_27; __SlotChannel[24] = Slot110.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot16.DP_28; __SlotChannel[18] = Slot14.DP_28; __SlotChannel[19] = Slot48.DP_28; __SlotChannel[20] = Slot46.DP_28; __SlotChannel[21] = Slot80.DP_28; __SlotChannel[22] = Slot78.DP_28; __SlotChannel[23] = Slot112.DP_28; __SlotChannel[24] = Slot110.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot16.DP_29; __SlotChannel[18] = Slot14.DP_29; __SlotChannel[19] = Slot48.DP_29; __SlotChannel[20] = Slot46.DP_29; __SlotChannel[21] = Slot80.DP_29; __SlotChannel[22] = Slot78.DP_29; __SlotChannel[23] = Slot112.DP_29; __SlotChannel[24] = Slot110.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot16.DP_30; __SlotChannel[18] = Slot14.DP_30; __SlotChannel[19] = Slot48.DP_30; __SlotChannel[20] = Slot46.DP_30; __SlotChannel[21] = Slot80.DP_30; __SlotChannel[22] = Slot78.DP_30; __SlotChannel[23] = Slot112.DP_30; __SlotChannel[24] = Slot110.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot16.DP_31; __SlotChannel[18] = Slot14.DP_31; __SlotChannel[19] = Slot48.DP_31; __SlotChannel[20] = Slot46.DP_31; __SlotChannel[21] = Slot80.DP_31; __SlotChannel[22] = Slot78.DP_31; __SlotChannel[23] = Slot112.DP_31; __SlotChannel[24] = Slot110.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot18.DP_16; __SlotChannel[18] = Slot20.DP_16; __SlotChannel[19] = Slot50.DP_16; __SlotChannel[20] = Slot52.DP_16; __SlotChannel[21] = Slot82.DP_16; __SlotChannel[22] = Slot84.DP_16; __SlotChannel[23] = Slot114.DP_16; __SlotChannel[24] = Slot116.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot18.DP_17; __SlotChannel[18] = Slot20.DP_17; __SlotChannel[19] = Slot50.DP_17; __SlotChannel[20] = Slot52.DP_17; __SlotChannel[21] = Slot82.DP_17; __SlotChannel[22] = Slot84.DP_17; __SlotChannel[23] = Slot114.DP_17; __SlotChannel[24] = Slot116.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot18.DP_18; __SlotChannel[18] = Slot20.DP_18; __SlotChannel[19] = Slot50.DP_18; __SlotChannel[20] = Slot52.DP_18; __SlotChannel[21] = Slot82.DP_18; __SlotChannel[22] = Slot84.DP_18; __SlotChannel[23] = Slot114.DP_18; __SlotChannel[24] = Slot116.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot18.DP_19; __SlotChannel[18] = Slot20.DP_19; __SlotChannel[19] = Slot50.DP_19; __SlotChannel[20] = Slot52.DP_19; __SlotChannel[21] = Slot82.DP_19; __SlotChannel[22] = Slot84.DP_19; __SlotChannel[23] = Slot114.DP_19; __SlotChannel[24] = Slot116.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot18.DP_20; __SlotChannel[18] = Slot20.DP_20; __SlotChannel[19] = Slot50.DP_20; __SlotChannel[20] = Slot52.DP_20; __SlotChannel[21] = Slot82.DP_20; __SlotChannel[22] = Slot84.DP_20; __SlotChannel[23] = Slot114.DP_20; __SlotChannel[24] = Slot116.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot18.DP_21; __SlotChannel[18] = Slot20.DP_21; __SlotChannel[19] = Slot50.DP_21; __SlotChannel[20] = Slot52.DP_21; __SlotChannel[21] = Slot82.DP_21; __SlotChannel[22] = Slot84.DP_21; __SlotChannel[23] = Slot114.DP_21; __SlotChannel[24] = Slot116.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot18.DP_22; __SlotChannel[18] = Slot20.DP_22; __SlotChannel[19] = Slot50.DP_22; __SlotChannel[20] = Slot52.DP_22; __SlotChannel[21] = Slot82.DP_22; __SlotChannel[22] = Slot84.DP_22; __SlotChannel[23] = Slot114.DP_22; __SlotChannel[24] = Slot116.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot18.DP_23; __SlotChannel[18] = Slot20.DP_23; __SlotChannel[19] = Slot50.DP_23; __SlotChannel[20] = Slot52.DP_23; __SlotChannel[21] = Slot82.DP_23; __SlotChannel[22] = Slot84.DP_23; __SlotChannel[23] = Slot114.DP_23; __SlotChannel[24] = Slot116.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot18.DP_24; __SlotChannel[18] = Slot20.DP_24; __SlotChannel[19] = Slot50.DP_24; __SlotChannel[20] = Slot52.DP_24; __SlotChannel[21] = Slot82.DP_24; __SlotChannel[22] = Slot84.DP_24; __SlotChannel[23] = Slot114.DP_24; __SlotChannel[24] = Slot116.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot18.DP_25; __SlotChannel[18] = Slot20.DP_25; __SlotChannel[19] = Slot50.DP_25; __SlotChannel[20] = Slot52.DP_25; __SlotChannel[21] = Slot82.DP_25; __SlotChannel[22] = Slot84.DP_25; __SlotChannel[23] = Slot114.DP_25; __SlotChannel[24] = Slot116.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot18.DP_26; __SlotChannel[18] = Slot20.DP_26; __SlotChannel[19] = Slot50.DP_26; __SlotChannel[20] = Slot52.DP_26; __SlotChannel[21] = Slot82.DP_26; __SlotChannel[22] = Slot84.DP_26; __SlotChannel[23] = Slot114.DP_26; __SlotChannel[24] = Slot116.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot18.DP_27; __SlotChannel[18] = Slot20.DP_27; __SlotChannel[19] = Slot50.DP_27; __SlotChannel[20] = Slot52.DP_27; __SlotChannel[21] = Slot82.DP_27; __SlotChannel[22] = Slot84.DP_27; __SlotChannel[23] = Slot114.DP_27; __SlotChannel[24] = Slot116.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot18.DP_28; __SlotChannel[18] = Slot20.DP_28; __SlotChannel[19] = Slot50.DP_28; __SlotChannel[20] = Slot52.DP_28; __SlotChannel[21] = Slot82.DP_28; __SlotChannel[22] = Slot84.DP_28; __SlotChannel[23] = Slot114.DP_28; __SlotChannel[24] = Slot116.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot18.DP_29; __SlotChannel[18] = Slot20.DP_29; __SlotChannel[19] = Slot50.DP_29; __SlotChannel[20] = Slot52.DP_29; __SlotChannel[21] = Slot82.DP_29; __SlotChannel[22] = Slot84.DP_29; __SlotChannel[23] = Slot114.DP_29; __SlotChannel[24] = Slot116.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot18.DP_30; __SlotChannel[18] = Slot20.DP_30; __SlotChannel[19] = Slot50.DP_30; __SlotChannel[20] = Slot52.DP_30; __SlotChannel[21] = Slot82.DP_30; __SlotChannel[22] = Slot84.DP_30; __SlotChannel[23] = Slot114.DP_30; __SlotChannel[24] = Slot116.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot18.DP_31; __SlotChannel[18] = Slot20.DP_31; __SlotChannel[19] = Slot50.DP_31; __SlotChannel[20] = Slot52.DP_31; __SlotChannel[21] = Slot82.DP_31; __SlotChannel[22] = Slot84.DP_31; __SlotChannel[23] = Slot114.DP_31; __SlotChannel[24] = Slot116.DP_31; }
    }
    __MaxSite = 24;
    __SyncToConfig = __True;
}
__AdapterBoard FVLB2_24sites_21 {
    __Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; __SlotChannel[7] = Slot46.DP_0; __SlotChannel[8] = Slot45.DP_0; __SlotChannel[9] = Slot80.DP_0; __SlotChannel[10] = Slot79.DP_0; __SlotChannel[11] = Slot78.DP_0; __SlotChannel[12] = Slot77.DP_0; __SlotChannel[13] = Slot112.DP_0; __SlotChannel[14] = Slot111.DP_0; __SlotChannel[15] = Slot110.DP_0; __SlotChannel[16] = Slot109.DP_0; __SlotChannel[17] = Slot15.DP_16; __SlotChannel[18] = Slot13.DP_16; __SlotChannel[19] = Slot47.DP_16; __SlotChannel[20] = Slot45.DP_16; __SlotChannel[21] = Slot79.DP_16; __SlotChannel[22] = Slot77.DP_16; __SlotChannel[23] = Slot111.DP_16; __SlotChannel[24] = Slot109.DP_16; }
    }
    __Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; __SlotChannel[7] = Slot46.DP_1; __SlotChannel[8] = Slot45.DP_1; __SlotChannel[9] = Slot80.DP_1; __SlotChannel[10] = Slot79.DP_1; __SlotChannel[11] = Slot78.DP_1; __SlotChannel[12] = Slot77.DP_1; __SlotChannel[13] = Slot112.DP_1; __SlotChannel[14] = Slot111.DP_1; __SlotChannel[15] = Slot110.DP_1; __SlotChannel[16] = Slot109.DP_1; __SlotChannel[17] = Slot15.DP_17; __SlotChannel[18] = Slot13.DP_17; __SlotChannel[19] = Slot47.DP_17; __SlotChannel[20] = Slot45.DP_17; __SlotChannel[21] = Slot79.DP_17; __SlotChannel[22] = Slot77.DP_17; __SlotChannel[23] = Slot111.DP_17; __SlotChannel[24] = Slot109.DP_17; }
    }
    __Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; __SlotChannel[7] = Slot46.DP_2; __SlotChannel[8] = Slot45.DP_2; __SlotChannel[9] = Slot80.DP_2; __SlotChannel[10] = Slot79.DP_2; __SlotChannel[11] = Slot78.DP_2; __SlotChannel[12] = Slot77.DP_2; __SlotChannel[13] = Slot112.DP_2; __SlotChannel[14] = Slot111.DP_2; __SlotChannel[15] = Slot110.DP_2; __SlotChannel[16] = Slot109.DP_2; __SlotChannel[17] = Slot15.DP_18; __SlotChannel[18] = Slot13.DP_18; __SlotChannel[19] = Slot47.DP_18; __SlotChannel[20] = Slot45.DP_18; __SlotChannel[21] = Slot79.DP_18; __SlotChannel[22] = Slot77.DP_18; __SlotChannel[23] = Slot111.DP_18; __SlotChannel[24] = Slot109.DP_18; }
    }
    __Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; __SlotChannel[7] = Slot46.DP_3; __SlotChannel[8] = Slot45.DP_3; __SlotChannel[9] = Slot80.DP_3; __SlotChannel[10] = Slot79.DP_3; __SlotChannel[11] = Slot78.DP_3; __SlotChannel[12] = Slot77.DP_3; __SlotChannel[13] = Slot112.DP_3; __SlotChannel[14] = Slot111.DP_3; __SlotChannel[15] = Slot110.DP_3; __SlotChannel[16] = Slot109.DP_3; __SlotChannel[17] = Slot15.DP_19; __SlotChannel[18] = Slot13.DP_19; __SlotChannel[19] = Slot47.DP_19; __SlotChannel[20] = Slot45.DP_19; __SlotChannel[21] = Slot79.DP_19; __SlotChannel[22] = Slot77.DP_19; __SlotChannel[23] = Slot111.DP_19; __SlotChannel[24] = Slot109.DP_19; }
    }
    __Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; __SlotChannel[7] = Slot46.DP_4; __SlotChannel[8] = Slot45.DP_4; __SlotChannel[9] = Slot80.DP_4; __SlotChannel[10] = Slot79.DP_4; __SlotChannel[11] = Slot78.DP_4; __SlotChannel[12] = Slot77.DP_4; __SlotChannel[13] = Slot112.DP_4; __SlotChannel[14] = Slot111.DP_4; __SlotChannel[15] = Slot110.DP_4; __SlotChannel[16] = Slot109.DP_4; __SlotChannel[17] = Slot15.DP_20; __SlotChannel[18] = Slot13.DP_20; __SlotChannel[19] = Slot47.DP_20; __SlotChannel[20] = Slot45.DP_20; __SlotChannel[21] = Slot79.DP_20; __SlotChannel[22] = Slot77.DP_20; __SlotChannel[23] = Slot111.DP_20; __SlotChannel[24] = Slot109.DP_20; }
    }
    __Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; __SlotChannel[7] = Slot46.DP_5; __SlotChannel[8] = Slot45.DP_5; __SlotChannel[9] = Slot80.DP_5; __SlotChannel[10] = Slot79.DP_5; __SlotChannel[11] = Slot78.DP_5; __SlotChannel[12] = Slot77.DP_5; __SlotChannel[13] = Slot112.DP_5; __SlotChannel[14] = Slot111.DP_5; __SlotChannel[15] = Slot110.DP_5; __SlotChannel[16] = Slot109.DP_5; __SlotChannel[17] = Slot15.DP_21; __SlotChannel[18] = Slot13.DP_21; __SlotChannel[19] = Slot47.DP_21; __SlotChannel[20] = Slot45.DP_21; __SlotChannel[21] = Slot79.DP_21; __SlotChannel[22] = Slot77.DP_21; __SlotChannel[23] = Slot111.DP_21; __SlotChannel[24] = Slot109.DP_21; }
    }
    __Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; __SlotChannel[7] = Slot46.DP_6; __SlotChannel[8] = Slot45.DP_6; __SlotChannel[9] = Slot80.DP_6; __SlotChannel[10] = Slot79.DP_6; __SlotChannel[11] = Slot78.DP_6; __SlotChannel[12] = Slot77.DP_6; __SlotChannel[13] = Slot112.DP_6; __SlotChannel[14] = Slot111.DP_6; __SlotChannel[15] = Slot110.DP_6; __SlotChannel[16] = Slot109.DP_6; __SlotChannel[17] = Slot15.DP_22; __SlotChannel[18] = Slot13.DP_22; __SlotChannel[19] = Slot47.DP_22; __SlotChannel[20] = Slot45.DP_22; __SlotChannel[21] = Slot79.DP_22; __SlotChannel[22] = Slot77.DP_22; __SlotChannel[23] = Slot111.DP_22; __SlotChannel[24] = Slot109.DP_22; }
    }
    __Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; __SlotChannel[7] = Slot46.DP_7; __SlotChannel[8] = Slot45.DP_7; __SlotChannel[9] = Slot80.DP_7; __SlotChannel[10] = Slot79.DP_7; __SlotChannel[11] = Slot78.DP_7; __SlotChannel[12] = Slot77.DP_7; __SlotChannel[13] = Slot112.DP_7; __SlotChannel[14] = Slot111.DP_7; __SlotChannel[15] = Slot110.DP_7; __SlotChannel[16] = Slot109.DP_7; __SlotChannel[17] = Slot15.DP_23; __SlotChannel[18] = Slot13.DP_23; __SlotChannel[19] = Slot47.DP_23; __SlotChannel[20] = Slot45.DP_23; __SlotChannel[21] = Slot79.DP_23; __SlotChannel[22] = Slot77.DP_23; __SlotChannel[23] = Slot111.DP_23; __SlotChannel[24] = Slot109.DP_23; }
    }
    __Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; __SlotChannel[7] = Slot46.DP_8; __SlotChannel[8] = Slot45.DP_8; __SlotChannel[9] = Slot80.DP_8; __SlotChannel[10] = Slot79.DP_8; __SlotChannel[11] = Slot78.DP_8; __SlotChannel[12] = Slot77.DP_8; __SlotChannel[13] = Slot112.DP_8; __SlotChannel[14] = Slot111.DP_8; __SlotChannel[15] = Slot110.DP_8; __SlotChannel[16] = Slot109.DP_8; __SlotChannel[17] = Slot15.DP_24; __SlotChannel[18] = Slot13.DP_24; __SlotChannel[19] = Slot47.DP_24; __SlotChannel[20] = Slot45.DP_24; __SlotChannel[21] = Slot79.DP_24; __SlotChannel[22] = Slot77.DP_24; __SlotChannel[23] = Slot111.DP_24; __SlotChannel[24] = Slot109.DP_24; }
    }
    __Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; __SlotChannel[7] = Slot46.DP_9; __SlotChannel[8] = Slot45.DP_9; __SlotChannel[9] = Slot80.DP_9; __SlotChannel[10] = Slot79.DP_9; __SlotChannel[11] = Slot78.DP_9; __SlotChannel[12] = Slot77.DP_9; __SlotChannel[13] = Slot112.DP_9; __SlotChannel[14] = Slot111.DP_9; __SlotChannel[15] = Slot110.DP_9; __SlotChannel[16] = Slot109.DP_9; __SlotChannel[17] = Slot15.DP_25; __SlotChannel[18] = Slot13.DP_25; __SlotChannel[19] = Slot47.DP_25; __SlotChannel[20] = Slot45.DP_25; __SlotChannel[21] = Slot79.DP_25; __SlotChannel[22] = Slot77.DP_25; __SlotChannel[23] = Slot111.DP_25; __SlotChannel[24] = Slot109.DP_25; }
    }
    __Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; __SlotChannel[7] = Slot46.DP_10; __SlotChannel[8] = Slot45.DP_10; __SlotChannel[9] = Slot80.DP_10; __SlotChannel[10] = Slot79.DP_10; __SlotChannel[11] = Slot78.DP_10; __SlotChannel[12] = Slot77.DP_10; __SlotChannel[13] = Slot112.DP_10; __SlotChannel[14] = Slot111.DP_10; __SlotChannel[15] = Slot110.DP_10; __SlotChannel[16] = Slot109.DP_10; __SlotChannel[17] = Slot15.DP_26; __SlotChannel[18] = Slot13.DP_26; __SlotChannel[19] = Slot47.DP_26; __SlotChannel[20] = Slot45.DP_26; __SlotChannel[21] = Slot79.DP_26; __SlotChannel[22] = Slot77.DP_26; __SlotChannel[23] = Slot111.DP_26; __SlotChannel[24] = Slot109.DP_26; }
    }
    __Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; __SlotChannel[7] = Slot46.DP_11; __SlotChannel[8] = Slot45.DP_11; __SlotChannel[9] = Slot80.DP_11; __SlotChannel[10] = Slot79.DP_11; __SlotChannel[11] = Slot78.DP_11; __SlotChannel[12] = Slot77.DP_11; __SlotChannel[13] = Slot112.DP_11; __SlotChannel[14] = Slot111.DP_11; __SlotChannel[15] = Slot110.DP_11; __SlotChannel[16] = Slot109.DP_11; __SlotChannel[17] = Slot15.DP_27; __SlotChannel[18] = Slot13.DP_27; __SlotChannel[19] = Slot47.DP_27; __SlotChannel[20] = Slot45.DP_27; __SlotChannel[21] = Slot79.DP_27; __SlotChannel[22] = Slot77.DP_27; __SlotChannel[23] = Slot111.DP_27; __SlotChannel[24] = Slot109.DP_27; }
    }
    __Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; __SlotChannel[7] = Slot46.DP_12; __SlotChannel[8] = Slot45.DP_12; __SlotChannel[9] = Slot80.DP_12; __SlotChannel[10] = Slot79.DP_12; __SlotChannel[11] = Slot78.DP_12; __SlotChannel[12] = Slot77.DP_12; __SlotChannel[13] = Slot112.DP_12; __SlotChannel[14] = Slot111.DP_12; __SlotChannel[15] = Slot110.DP_12; __SlotChannel[16] = Slot109.DP_12; __SlotChannel[17] = Slot15.DP_28; __SlotChannel[18] = Slot13.DP_28; __SlotChannel[19] = Slot47.DP_28; __SlotChannel[20] = Slot45.DP_28; __SlotChannel[21] = Slot79.DP_28; __SlotChannel[22] = Slot77.DP_28; __SlotChannel[23] = Slot111.DP_28; __SlotChannel[24] = Slot109.DP_28; }
    }
    __Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; __SlotChannel[7] = Slot46.DP_13; __SlotChannel[8] = Slot45.DP_13; __SlotChannel[9] = Slot80.DP_13; __SlotChannel[10] = Slot79.DP_13; __SlotChannel[11] = Slot78.DP_13; __SlotChannel[12] = Slot77.DP_13; __SlotChannel[13] = Slot112.DP_13; __SlotChannel[14] = Slot111.DP_13; __SlotChannel[15] = Slot110.DP_13; __SlotChannel[16] = Slot109.DP_13; __SlotChannel[17] = Slot15.DP_29; __SlotChannel[18] = Slot13.DP_29; __SlotChannel[19] = Slot47.DP_29; __SlotChannel[20] = Slot45.DP_29; __SlotChannel[21] = Slot79.DP_29; __SlotChannel[22] = Slot77.DP_29; __SlotChannel[23] = Slot111.DP_29; __SlotChannel[24] = Slot109.DP_29; }
    }
    __Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; __SlotChannel[7] = Slot46.DP_14; __SlotChannel[8] = Slot45.DP_14; __SlotChannel[9] = Slot80.DP_14; __SlotChannel[10] = Slot79.DP_14; __SlotChannel[11] = Slot78.DP_14; __SlotChannel[12] = Slot77.DP_14; __SlotChannel[13] = Slot112.DP_14; __SlotChannel[14] = Slot111.DP_14; __SlotChannel[15] = Slot110.DP_14; __SlotChannel[16] = Slot109.DP_14; __SlotChannel[17] = Slot15.DP_30; __SlotChannel[18] = Slot13.DP_30; __SlotChannel[19] = Slot47.DP_30; __SlotChannel[20] = Slot45.DP_30; __SlotChannel[21] = Slot79.DP_30; __SlotChannel[22] = Slot77.DP_30; __SlotChannel[23] = Slot111.DP_30; __SlotChannel[24] = Slot109.DP_30; }
    }
    __Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; __SlotChannel[7] = Slot46.DP_15; __SlotChannel[8] = Slot45.DP_15; __SlotChannel[9] = Slot80.DP_15; __SlotChannel[10] = Slot79.DP_15; __SlotChannel[11] = Slot78.DP_15; __SlotChannel[12] = Slot77.DP_15; __SlotChannel[13] = Slot112.DP_15; __SlotChannel[14] = Slot111.DP_15; __SlotChannel[15] = Slot110.DP_15; __SlotChannel[16] = Slot109.DP_15; __SlotChannel[17] = Slot15.DP_31; __SlotChannel[18] = Slot13.DP_31; __SlotChannel[19] = Slot47.DP_31; __SlotChannel[20] = Slot45.DP_31; __SlotChannel[21] = Slot79.DP_31; __SlotChannel[22] = Slot77.DP_31; __SlotChannel[23] = Slot111.DP_31; __SlotChannel[24] = Slot109.DP_31; }
    }
    __Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; __SlotChannel[7] = Slot52.DP_0; __SlotChannel[8] = Slot53.DP_0; __SlotChannel[9] = Slot82.DP_0; __SlotChannel[10] = Slot83.DP_0; __SlotChannel[11] = Slot84.DP_0; __SlotChannel[12] = Slot85.DP_0; __SlotChannel[13] = Slot114.DP_0; __SlotChannel[14] = Slot115.DP_0; __SlotChannel[15] = Slot116.DP_0; __SlotChannel[16] = Slot117.DP_0; __SlotChannel[17] = Slot19.DP_16; __SlotChannel[18] = Slot21.DP_16; __SlotChannel[19] = Slot51.DP_16; __SlotChannel[20] = Slot53.DP_16; __SlotChannel[21] = Slot83.DP_16; __SlotChannel[22] = Slot85.DP_16; __SlotChannel[23] = Slot115.DP_16; __SlotChannel[24] = Slot117.DP_16; }
    }
    __Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; __SlotChannel[7] = Slot52.DP_1; __SlotChannel[8] = Slot53.DP_1; __SlotChannel[9] = Slot82.DP_1; __SlotChannel[10] = Slot83.DP_1; __SlotChannel[11] = Slot84.DP_1; __SlotChannel[12] = Slot85.DP_1; __SlotChannel[13] = Slot114.DP_1; __SlotChannel[14] = Slot115.DP_1; __SlotChannel[15] = Slot116.DP_1; __SlotChannel[16] = Slot117.DP_1; __SlotChannel[17] = Slot19.DP_17; __SlotChannel[18] = Slot21.DP_17; __SlotChannel[19] = Slot51.DP_17; __SlotChannel[20] = Slot53.DP_17; __SlotChannel[21] = Slot83.DP_17; __SlotChannel[22] = Slot85.DP_17; __SlotChannel[23] = Slot115.DP_17; __SlotChannel[24] = Slot117.DP_17; }
    }
    __Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; __SlotChannel[7] = Slot52.DP_2; __SlotChannel[8] = Slot53.DP_2; __SlotChannel[9] = Slot82.DP_2; __SlotChannel[10] = Slot83.DP_2; __SlotChannel[11] = Slot84.DP_2; __SlotChannel[12] = Slot85.DP_2; __SlotChannel[13] = Slot114.DP_2; __SlotChannel[14] = Slot115.DP_2; __SlotChannel[15] = Slot116.DP_2; __SlotChannel[16] = Slot117.DP_2; __SlotChannel[17] = Slot19.DP_18; __SlotChannel[18] = Slot21.DP_18; __SlotChannel[19] = Slot51.DP_18; __SlotChannel[20] = Slot53.DP_18; __SlotChannel[21] = Slot83.DP_18; __SlotChannel[22] = Slot85.DP_18; __SlotChannel[23] = Slot115.DP_18; __SlotChannel[24] = Slot117.DP_18; }
    }
    __Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; __SlotChannel[7] = Slot52.DP_3; __SlotChannel[8] = Slot53.DP_3; __SlotChannel[9] = Slot82.DP_3; __SlotChannel[10] = Slot83.DP_3; __SlotChannel[11] = Slot84.DP_3; __SlotChannel[12] = Slot85.DP_3; __SlotChannel[13] = Slot114.DP_3; __SlotChannel[14] = Slot115.DP_3; __SlotChannel[15] = Slot116.DP_3; __SlotChannel[16] = Slot117.DP_3; __SlotChannel[17] = Slot19.DP_19; __SlotChannel[18] = Slot21.DP_19; __SlotChannel[19] = Slot51.DP_19; __SlotChannel[20] = Slot53.DP_19; __SlotChannel[21] = Slot83.DP_19; __SlotChannel[22] = Slot85.DP_19; __SlotChannel[23] = Slot115.DP_19; __SlotChannel[24] = Slot117.DP_19; }
    }
    __Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; __SlotChannel[7] = Slot52.DP_4; __SlotChannel[8] = Slot53.DP_4; __SlotChannel[9] = Slot82.DP_4; __SlotChannel[10] = Slot83.DP_4; __SlotChannel[11] = Slot84.DP_4; __SlotChannel[12] = Slot85.DP_4; __SlotChannel[13] = Slot114.DP_4; __SlotChannel[14] = Slot115.DP_4; __SlotChannel[15] = Slot116.DP_4; __SlotChannel[16] = Slot117.DP_4; __SlotChannel[17] = Slot19.DP_20; __SlotChannel[18] = Slot21.DP_20; __SlotChannel[19] = Slot51.DP_20; __SlotChannel[20] = Slot53.DP_20; __SlotChannel[21] = Slot83.DP_20; __SlotChannel[22] = Slot85.DP_20; __SlotChannel[23] = Slot115.DP_20; __SlotChannel[24] = Slot117.DP_20; }
    }
    __Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; __SlotChannel[7] = Slot52.DP_5; __SlotChannel[8] = Slot53.DP_5; __SlotChannel[9] = Slot82.DP_5; __SlotChannel[10] = Slot83.DP_5; __SlotChannel[11] = Slot84.DP_5; __SlotChannel[12] = Slot85.DP_5; __SlotChannel[13] = Slot114.DP_5; __SlotChannel[14] = Slot115.DP_5; __SlotChannel[15] = Slot116.DP_5; __SlotChannel[16] = Slot117.DP_5; __SlotChannel[17] = Slot19.DP_21; __SlotChannel[18] = Slot21.DP_21; __SlotChannel[19] = Slot51.DP_21; __SlotChannel[20] = Slot53.DP_21; __SlotChannel[21] = Slot83.DP_21; __SlotChannel[22] = Slot85.DP_21; __SlotChannel[23] = Slot115.DP_21; __SlotChannel[24] = Slot117.DP_21; }
    }
    __Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; __SlotChannel[7] = Slot52.DP_6; __SlotChannel[8] = Slot53.DP_6; __SlotChannel[9] = Slot82.DP_6; __SlotChannel[10] = Slot83.DP_6; __SlotChannel[11] = Slot84.DP_6; __SlotChannel[12] = Slot85.DP_6; __SlotChannel[13] = Slot114.DP_6; __SlotChannel[14] = Slot115.DP_6; __SlotChannel[15] = Slot116.DP_6; __SlotChannel[16] = Slot117.DP_6; __SlotChannel[17] = Slot19.DP_22; __SlotChannel[18] = Slot21.DP_22; __SlotChannel[19] = Slot51.DP_22; __SlotChannel[20] = Slot53.DP_22; __SlotChannel[21] = Slot83.DP_22; __SlotChannel[22] = Slot85.DP_22; __SlotChannel[23] = Slot115.DP_22; __SlotChannel[24] = Slot117.DP_22; }
    }
    __Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; __SlotChannel[7] = Slot52.DP_7; __SlotChannel[8] = Slot53.DP_7; __SlotChannel[9] = Slot82.DP_7; __SlotChannel[10] = Slot83.DP_7; __SlotChannel[11] = Slot84.DP_7; __SlotChannel[12] = Slot85.DP_7; __SlotChannel[13] = Slot114.DP_7; __SlotChannel[14] = Slot115.DP_7; __SlotChannel[15] = Slot116.DP_7; __SlotChannel[16] = Slot117.DP_7; __SlotChannel[17] = Slot19.DP_23; __SlotChannel[18] = Slot21.DP_23; __SlotChannel[19] = Slot51.DP_23; __SlotChannel[20] = Slot53.DP_23; __SlotChannel[21] = Slot83.DP_23; __SlotChannel[22] = Slot85.DP_23; __SlotChannel[23] = Slot115.DP_23; __SlotChannel[24] = Slot117.DP_23; }
    }
    __Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; __SlotChannel[7] = Slot52.DP_8; __SlotChannel[8] = Slot53.DP_8; __SlotChannel[9] = Slot82.DP_8; __SlotChannel[10] = Slot83.DP_8; __SlotChannel[11] = Slot84.DP_8; __SlotChannel[12] = Slot85.DP_8; __SlotChannel[13] = Slot114.DP_8; __SlotChannel[14] = Slot115.DP_8; __SlotChannel[15] = Slot116.DP_8; __SlotChannel[16] = Slot117.DP_8; __SlotChannel[17] = Slot19.DP_24; __SlotChannel[18] = Slot21.DP_24; __SlotChannel[19] = Slot51.DP_24; __SlotChannel[20] = Slot53.DP_24; __SlotChannel[21] = Slot83.DP_24; __SlotChannel[22] = Slot85.DP_24; __SlotChannel[23] = Slot115.DP_24; __SlotChannel[24] = Slot117.DP_24; }
    }
    __Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; __SlotChannel[7] = Slot52.DP_9; __SlotChannel[8] = Slot53.DP_9; __SlotChannel[9] = Slot82.DP_9; __SlotChannel[10] = Slot83.DP_9; __SlotChannel[11] = Slot84.DP_9; __SlotChannel[12] = Slot85.DP_9; __SlotChannel[13] = Slot114.DP_9; __SlotChannel[14] = Slot115.DP_9; __SlotChannel[15] = Slot116.DP_9; __SlotChannel[16] = Slot117.DP_9; __SlotChannel[17] = Slot19.DP_25; __SlotChannel[18] = Slot21.DP_25; __SlotChannel[19] = Slot51.DP_25; __SlotChannel[20] = Slot53.DP_25; __SlotChannel[21] = Slot83.DP_25; __SlotChannel[22] = Slot85.DP_25; __SlotChannel[23] = Slot115.DP_25; __SlotChannel[24] = Slot117.DP_25; }
    }
    __Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; __SlotChannel[7] = Slot52.DP_10; __SlotChannel[8] = Slot53.DP_10; __SlotChannel[9] = Slot82.DP_10; __SlotChannel[10] = Slot83.DP_10; __SlotChannel[11] = Slot84.DP_10; __SlotChannel[12] = Slot85.DP_10; __SlotChannel[13] = Slot114.DP_10; __SlotChannel[14] = Slot115.DP_10; __SlotChannel[15] = Slot116.DP_10; __SlotChannel[16] = Slot117.DP_10; __SlotChannel[17] = Slot19.DP_26; __SlotChannel[18] = Slot21.DP_26; __SlotChannel[19] = Slot51.DP_26; __SlotChannel[20] = Slot53.DP_26; __SlotChannel[21] = Slot83.DP_26; __SlotChannel[22] = Slot85.DP_26; __SlotChannel[23] = Slot115.DP_26; __SlotChannel[24] = Slot117.DP_26; }
    }
    __Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; __SlotChannel[7] = Slot52.DP_11; __SlotChannel[8] = Slot53.DP_11; __SlotChannel[9] = Slot82.DP_11; __SlotChannel[10] = Slot83.DP_11; __SlotChannel[11] = Slot84.DP_11; __SlotChannel[12] = Slot85.DP_11; __SlotChannel[13] = Slot114.DP_11; __SlotChannel[14] = Slot115.DP_11; __SlotChannel[15] = Slot116.DP_11; __SlotChannel[16] = Slot117.DP_11; __SlotChannel[17] = Slot19.DP_27; __SlotChannel[18] = Slot21.DP_27; __SlotChannel[19] = Slot51.DP_27; __SlotChannel[20] = Slot53.DP_27; __SlotChannel[21] = Slot83.DP_27; __SlotChannel[22] = Slot85.DP_27; __SlotChannel[23] = Slot115.DP_27; __SlotChannel[24] = Slot117.DP_27; }
    }
    __Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; __SlotChannel[7] = Slot52.DP_12; __SlotChannel[8] = Slot53.DP_12; __SlotChannel[9] = Slot82.DP_12; __SlotChannel[10] = Slot83.DP_12; __SlotChannel[11] = Slot84.DP_12; __SlotChannel[12] = Slot85.DP_12; __SlotChannel[13] = Slot114.DP_12; __SlotChannel[14] = Slot115.DP_12; __SlotChannel[15] = Slot116.DP_12; __SlotChannel[16] = Slot117.DP_12; __SlotChannel[17] = Slot19.DP_28; __SlotChannel[18] = Slot21.DP_28; __SlotChannel[19] = Slot51.DP_28; __SlotChannel[20] = Slot53.DP_28; __SlotChannel[21] = Slot83.DP_28; __SlotChannel[22] = Slot85.DP_28; __SlotChannel[23] = Slot115.DP_28; __SlotChannel[24] = Slot117.DP_28; }
    }
    __Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; __SlotChannel[7] = Slot52.DP_13; __SlotChannel[8] = Slot53.DP_13; __SlotChannel[9] = Slot82.DP_13; __SlotChannel[10] = Slot83.DP_13; __SlotChannel[11] = Slot84.DP_13; __SlotChannel[12] = Slot85.DP_13; __SlotChannel[13] = Slot114.DP_13; __SlotChannel[14] = Slot115.DP_13; __SlotChannel[15] = Slot116.DP_13; __SlotChannel[16] = Slot117.DP_13; __SlotChannel[17] = Slot19.DP_29; __SlotChannel[18] = Slot21.DP_29; __SlotChannel[19] = Slot51.DP_29; __SlotChannel[20] = Slot53.DP_29; __SlotChannel[21] = Slot83.DP_29; __SlotChannel[22] = Slot85.DP_29; __SlotChannel[23] = Slot115.DP_29; __SlotChannel[24] = Slot117.DP_29; }
    }
    __Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; __SlotChannel[7] = Slot52.DP_14; __SlotChannel[8] = Slot53.DP_14; __SlotChannel[9] = Slot82.DP_14; __SlotChannel[10] = Slot83.DP_14; __SlotChannel[11] = Slot84.DP_14; __SlotChannel[12] = Slot85.DP_14; __SlotChannel[13] = Slot114.DP_14; __SlotChannel[14] = Slot115.DP_14; __SlotChannel[15] = Slot116.DP_14; __SlotChannel[16] = Slot117.DP_14; __SlotChannel[17] = Slot19.DP_30; __SlotChannel[18] = Slot21.DP_30; __SlotChannel[19] = Slot51.DP_30; __SlotChannel[20] = Slot53.DP_30; __SlotChannel[21] = Slot83.DP_30; __SlotChannel[22] = Slot85.DP_30; __SlotChannel[23] = Slot115.DP_30; __SlotChannel[24] = Slot117.DP_30; }
    }
    __Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt;
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; __SlotChannel[7] = Slot52.DP_15; __SlotChannel[8] = Slot53.DP_15; __SlotChannel[9] = Slot82.DP_15; __SlotChannel[10] = Slot83.DP_15; __SlotChannel[11] = Slot84.DP_15; __SlotChannel[12] = Slot85.DP_15; __SlotChannel[13] = Slot114.DP_15; __SlotChannel[14] = Slot115.DP_15; __SlotChannel[15] = Slot116.DP_15; __SlotChannel[16] = Slot117.DP_15; __SlotChannel[17] = Slot19.DP_31; __SlotChannel[18] = Slot21.DP_31; __SlotChannel[19] = Slot51.DP_31; __SlotChannel[20] = Slot53.DP_31; __SlotChannel[21] = Slot83.DP_31; __SlotChannel[22] = Slot85.DP_31; __SlotChannel[23] = Slot115.DP_31; __SlotChannel[24] = Slot117.DP_31; }
    }
    __MaxSite = 24;
    __SyncToConfig = __True;
}
__PatternSetup MSDICaptureFail1 {
    __Namespace = "MSDI";
    __FormatSet LTXC_Formats; 
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __DefaultSourcePath = ".";
    __DefaultBinaryPath = "./$TESTER";

    __PatternList {
        __Pattern MFailCapturePins1_CPM {
            __File = "MFailCapturePins1_CPM";
            __Path = ".";
            __CachePath = "./$TESTER";
    }
        __Pattern MFailCapturePins1_DPM {
            __File = "MFailCapturePins1_DPM";
            __Path = ".";
            __CachePath = "./$TESTER";
        }
        __Pattern MFailCapturePins1_Generic {
            __File = "MFailCapturePins1_Generic";
            __Path = ".";
            __CachePath = "./$TESTER";
        }
        MFailCapturePins1_Generic_simple;
        __Pattern MFailCapturePins1_Generic_simple {
            __File = "MFailCapturePins1_Generic_simple";
            __Path = ".";
            __CachePath = "./$TESTER";
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = EDGE;
        }
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Alias = "X";
            __DrvFormat = NRZ;
            __CmpFormat = EDGE;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row TE1 { TE1; }
        __Row TE2 { TE2; }
    }
}
__WaveformSet TE1 {
    __FormatSet LTXC_Formats; 
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOn
            __Expression { __String = "W0_nt1"; __Type = s; }   // DriveData
        }
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W0_nt5"; __Type = s; }   // CompareData
            __Expression { __String = "W0_per"; __Type = s; }   // DriveOn
        }
    }
    __Row TSR1 {
        __Alias = L, H, M, V, X -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W0_nt5"; __Type = s; }   // CompareData
            __Expression { __String = "W0_per"; __Type = s; }   // DriveOn
        }
    }
}
__WaveformSet TE2 {
    __FormatSet LTXC_Formats; 
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOn
            __Expression { __String = "W1_nt1"; __Type = s; }   // DriveData
        }
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W1_nt5"; __Type = s; }   // CompareData
        }
    }
    __Row TSR1 {
        __Alias = L, H, M, V, X -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare WINDOW {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W1_nt5"; __Type = s; }   // CompareOpenData
            __Expression { __String = "W1_nt6"; __Type = s; }   // Compareclose
            __Expression { __String = "W1_per"; __Type = s; }   // DriveOn
        }
    }
}
__PatternSetup MSDICaptureFail2 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        }
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row TO1 { TO1; }
        __Row TO2 { TO2; }
    }
}
__WaveformSet TO1 {
    __FormatSet LTXC_Formats; 
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOn
            __Expression { __String = "W0_nt1"; __Type = s; }   // DriveData
        }
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W0_nt5"; __Type = s; }   // CompareData
        }
    }
    __Row TSR1 {
        __Alias = L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W0_nt5"; __Type = s; }   // CompareData
            __Expression { __String = "W0_per"; __Type = s; }   // DriveOn
        }
    }
}
__WaveformSet TO2 {
    __FormatSet LTXC_Formats; 
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOn
            __Expression { __String = "W1_nt1"; __Type = s; }   // DriveData
        }
        __Compare EDGE {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W1_nt5"; __Type = s; }   // CompareData
        }
    }
    __Row TSR1 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOOutput;
        __Compare WINDOW {
            ,                                                   // UnknownPrevious
            __Expression { __String = "0nS"; __Type = s; }      // DriveOff
            __Expression { __String = "W1_nt5"; __Type = s; }   // CompareOpenData
            __Expression { __String = "W1_nt6"; __Type = s; }   // CompareClose
            __Expression { __String = "W1_per"; __Type = s; }   // DriveOn
        }
    }
}
__SubFlow DiagTestCapture_OnStart {
    __Node[0] = __FlowNode Test_CapFail_104 {
        __XCoord = (88,86);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Cat1"; __Type = INTEGER; }
            DCSpec = __Expression { __String = "DCSpec.DCCat1"; __Type = INTEGER; }
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "8000000";
        __Exec = Test_CapFail;
    }
    __Node[1] = __FlowNode Test_CapAll_105 {
        __XCoord = (196,88);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Cat1"; __Type = INTEGER; }
            DCSpec = __Expression { __String = "DCSpec.DCCat1"; __Type = INTEGER; }
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "9000000";
        __Exec = Test_CapAll;
    }
    __Node[2] = __FlowNode Test_CapSelected_106 {
        __XCoord = (299,90);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Cat1"; __Type = INTEGER; }
            DCSpec = __Expression { __String = "DCSpec.DCCat1"; __Type = INTEGER; }
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "10000000";
        __Exec = Test_CapSelected;
    }
    __Node[3] = __FlowNode Done_54 {
        __XCoord = (417,247);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Done;
    }
    __Node[4] = __FlowNode Fail_CapFail_108 {
        __XCoord = (87,248);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CapFail;
    }
    __Node[5] = __FlowNode Fail_CapAll_109 {
        __XCoord = (193,249);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CapAll;
    }
    __Node[6] = __FlowNode Fail_CapSelected_110 {
        __XCoord = (297,248);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CapSelected;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = Test_CapFail_104;
    __PortConnections {
        Test_CapFail_104 __Port[0] = Test_CapAll_105;
        Test_CapFail_104 __Port[1] = Fail_CapFail_108;
        Test_CapAll_105 __Port[0] = Done_54;
        Test_CapAll_105 __Port[1] = Fail_CapAll_109;
        Test_CapSelected_106 __Port[1] = Fail_CapSelected_110;
    }
}

__GraphicalDebug MyGDT {
}
__OperatorVariable CaptureFailContinueOnFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CaptureFailDebugPrint {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CaptureAllContinueOnFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CaptureAllDebugPrint {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CaptureSelectedContinueOnFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CaptureSelectedDebugPrint {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = XSPatternSystemTestLIB.utso;
   __Path = "./";
}
