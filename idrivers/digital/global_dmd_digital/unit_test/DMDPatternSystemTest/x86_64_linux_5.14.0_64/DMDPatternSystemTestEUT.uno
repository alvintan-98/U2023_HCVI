Unison:SyntaxRevision6.310000;

__PinType pwt_in_pt {
    __Type = DigitalPin;
}
__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__PinType pwt_bid_pt {
    __Type = DigitalPin;
}

__PinGroup AllCaptureFailPins2 {
	__Group = __Expression { __String = "P00+P02+P04+P06+P08+P10+P12+P14+P16+P18+P20+P22+P24+P26+P28+P30"; }
}
__PinGroup AllCaptureFailPins1 {
	__Group = __Expression { __String = "P01+P03+P05+P07+P09+P11+P13+P15+P17+P19+P21+P23+P25+P27+P29+P31"; }
}
__PinGroup AllIns {
	__Group = __Expression { __String = "P00+P02+P04+P06+P08+P10+P12+P14"; }
}
__PinGroup AllOuts {
	__Group = __Expression { __String = "P01+P03+P05+P07+P09+P11+P13+P15"; }
}
__PinGroup AllBids {
	__Group = __Expression { __String = "P16+P17+P18+P19+P20+P21+P22+P23+P24+P25+P26+P27+P28+P29+P30+P31"; }
}
__PinGroup AllPinsSorted {
	__Group = __Expression { __String = "P08+P00+P09+P01+P10+P02+P11+P03+P12+P04+P13+P05+P14+P06+P15+P07+P24+P16+P25+P17+P26+P18+P27+P19+P28+P20+P29+P21+P30+P22+P31+P23"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "AllIns+AllOuts+AllBids"; }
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
__Bin Done {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin Fail_FocusCal {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Pass_FocusCal {
    __Number = 8;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow evDefaultReset {
    __Node evResetBin_45 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_45;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow OnInitFlow {
    __TestGroup ConnectPins {
        __XCoord = (40,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __StartNode = ConnectPins;
}
__BinMap PWTDemo_BM {
    __Bin Done = 1;
    __Bin Fail_FocusCal = 5;
    __Bin Pass_FocusCal = 8;
    __Bin evResetBin = 0;
    __Bin TestPass = 1;
    __Bin Fail_CapAll = 10;
    __Bin Fail_CapFail = 11;
    __Bin evDefaultBin = 0;
}
__TestProg PatternSystemHUT {
    __ParamCheck = 1;
        __OperatorVariable[0] = ForceFail;
        __OperatorVariable[1] = CaptureFailContinueOnFail;
        __OperatorVariable[2] = CaptureFailDebugPrint;
        __OperatorVariable[3] = CaptureAllContinueOnFail;
        __OperatorVariable[4] = CaptureAllDebugPrint;
        __AdapterBoard = odd_even_6sites;
        __Flow = PWTFlow;
        __BinMap = PWTDemo_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __DatalogObject[0] {
            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __False;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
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
        __ShowAllExecTime = __False;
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
__Bin TestPass {
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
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
    	__LevelsColumnType = __DigitalType;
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
    	__LevelsColumnType = __DigitalType;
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
    	__LevelsColumnType = __DigitalType;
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
    __TestGroup DisconnectPins {
        __XCoord = (52,61);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:DISCONNECT_FROM_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __StartNode = DisconnectPins;
}

__AdapterBoard FVLB2_20sites_40 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot5.DP_32; __SlotChannel[18] = Slot6.DP_64; __SlotChannel[19] = Slot8.DP_0; __SlotChannel[20] = Slot10.DP_32; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot5.DP_33; __SlotChannel[18] = Slot6.DP_65; __SlotChannel[19] = Slot8.DP_1; __SlotChannel[20] = Slot10.DP_33; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot5.DP_34; __SlotChannel[18] = Slot6.DP_66; __SlotChannel[19] = Slot8.DP_2; __SlotChannel[20] = Slot10.DP_34; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot5.DP_35; __SlotChannel[18] = Slot6.DP_67; __SlotChannel[19] = Slot8.DP_3; __SlotChannel[20] = Slot10.DP_35; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot5.DP_36; __SlotChannel[18] = Slot6.DP_68; __SlotChannel[19] = Slot8.DP_4; __SlotChannel[20] = Slot10.DP_36; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot5.DP_37; __SlotChannel[18] = Slot6.DP_69; __SlotChannel[19] = Slot8.DP_5; __SlotChannel[20] = Slot10.DP_37; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot5.DP_38; __SlotChannel[18] = Slot6.DP_70; __SlotChannel[19] = Slot8.DP_6; __SlotChannel[20] = Slot10.DP_38; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot5.DP_39; __SlotChannel[18] = Slot6.DP_71; __SlotChannel[19] = Slot8.DP_7; __SlotChannel[20] = Slot10.DP_39; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot5.DP_40; __SlotChannel[18] = Slot6.DP_72; __SlotChannel[19] = Slot8.DP_8; __SlotChannel[20] = Slot10.DP_40; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot5.DP_41; __SlotChannel[18] = Slot6.DP_73; __SlotChannel[19] = Slot8.DP_9; __SlotChannel[20] = Slot10.DP_41; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot5.DP_42; __SlotChannel[18] = Slot6.DP_74; __SlotChannel[19] = Slot8.DP_10; __SlotChannel[20] = Slot10.DP_42; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot5.DP_43; __SlotChannel[18] = Slot6.DP_75; __SlotChannel[19] = Slot8.DP_11; __SlotChannel[20] = Slot10.DP_43; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot5.DP_44; __SlotChannel[18] = Slot6.DP_76; __SlotChannel[19] = Slot8.DP_12; __SlotChannel[20] = Slot10.DP_44; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot5.DP_45; __SlotChannel[18] = Slot6.DP_77; __SlotChannel[19] = Slot8.DP_13; __SlotChannel[20] = Slot10.DP_45; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot5.DP_46; __SlotChannel[18] = Slot6.DP_78; __SlotChannel[19] = Slot8.DP_14; __SlotChannel[20] = Slot10.DP_46; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot5.DP_47; __SlotChannel[18] = Slot6.DP_79; __SlotChannel[19] = Slot8.DP_15; __SlotChannel[20] = Slot10.DP_47; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot5.DP_48; __SlotChannel[18] = Slot6.DP_80; __SlotChannel[19] = Slot8.DP_16; __SlotChannel[20] = Slot10.DP_48; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot5.DP_49; __SlotChannel[18] = Slot6.DP_81; __SlotChannel[19] = Slot8.DP_17; __SlotChannel[20] = Slot10.DP_49; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot5.DP_50; __SlotChannel[18] = Slot6.DP_82; __SlotChannel[19] = Slot8.DP_18; __SlotChannel[20] = Slot10.DP_50; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot5.DP_51; __SlotChannel[18] = Slot6.DP_83; __SlotChannel[19] = Slot8.DP_19; __SlotChannel[20] = Slot10.DP_51; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot5.DP_52; __SlotChannel[18] = Slot6.DP_84; __SlotChannel[19] = Slot8.DP_20; __SlotChannel[20] = Slot10.DP_52; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot5.DP_53; __SlotChannel[18] = Slot6.DP_85; __SlotChannel[19] = Slot8.DP_21; __SlotChannel[20] = Slot10.DP_53; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot5.DP_54; __SlotChannel[18] = Slot6.DP_86; __SlotChannel[19] = Slot8.DP_22; __SlotChannel[20] = Slot10.DP_54; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot5.DP_55; __SlotChannel[18] = Slot6.DP_87; __SlotChannel[19] = Slot8.DP_23; __SlotChannel[20] = Slot10.DP_55; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot5.DP_56; __SlotChannel[18] = Slot6.DP_88; __SlotChannel[19] = Slot8.DP_24; __SlotChannel[20] = Slot10.DP_56; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot5.DP_57; __SlotChannel[18] = Slot6.DP_89; __SlotChannel[19] = Slot8.DP_25; __SlotChannel[20] = Slot10.DP_57; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot5.DP_58; __SlotChannel[18] = Slot6.DP_90; __SlotChannel[19] = Slot8.DP_26; __SlotChannel[20] = Slot10.DP_58; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot5.DP_59; __SlotChannel[18] = Slot6.DP_91; __SlotChannel[19] = Slot8.DP_27; __SlotChannel[20] = Slot10.DP_59; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot5.DP_60; __SlotChannel[18] = Slot6.DP_92; __SlotChannel[19] = Slot8.DP_28; __SlotChannel[20] = Slot10.DP_60; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot5.DP_61; __SlotChannel[18] = Slot6.DP_93; __SlotChannel[19] = Slot8.DP_29; __SlotChannel[20] = Slot10.DP_61; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot5.DP_62; __SlotChannel[18] = Slot6.DP_94; __SlotChannel[19] = Slot8.DP_30; __SlotChannel[20] = Slot10.DP_62; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot5.DP_63; __SlotChannel[18] = Slot6.DP_95; __SlotChannel[19] = Slot8.DP_31; __SlotChannel[20] = Slot10.DP_63; }
	}
	__MaxSite = 20;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_41 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot5.DP_64; __SlotChannel[18] = Slot7.DP_0; __SlotChannel[19] = Slot8.DP_32; __SlotChannel[20] = Slot10.DP_64; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot5.DP_65; __SlotChannel[18] = Slot7.DP_1; __SlotChannel[19] = Slot8.DP_33; __SlotChannel[20] = Slot10.DP_65; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot5.DP_66; __SlotChannel[18] = Slot7.DP_2; __SlotChannel[19] = Slot8.DP_34; __SlotChannel[20] = Slot10.DP_66; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot5.DP_67; __SlotChannel[18] = Slot7.DP_3; __SlotChannel[19] = Slot8.DP_35; __SlotChannel[20] = Slot10.DP_67; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot5.DP_68; __SlotChannel[18] = Slot7.DP_4; __SlotChannel[19] = Slot8.DP_36; __SlotChannel[20] = Slot10.DP_68; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot5.DP_69; __SlotChannel[18] = Slot7.DP_5; __SlotChannel[19] = Slot8.DP_37; __SlotChannel[20] = Slot10.DP_69; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot5.DP_70; __SlotChannel[18] = Slot7.DP_6; __SlotChannel[19] = Slot8.DP_38; __SlotChannel[20] = Slot10.DP_70; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot5.DP_71; __SlotChannel[18] = Slot7.DP_7; __SlotChannel[19] = Slot8.DP_39; __SlotChannel[20] = Slot10.DP_71; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot5.DP_72; __SlotChannel[18] = Slot7.DP_8; __SlotChannel[19] = Slot8.DP_40; __SlotChannel[20] = Slot10.DP_72; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot5.DP_73; __SlotChannel[18] = Slot7.DP_9; __SlotChannel[19] = Slot8.DP_41; __SlotChannel[20] = Slot10.DP_73; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot5.DP_74; __SlotChannel[18] = Slot7.DP_10; __SlotChannel[19] = Slot8.DP_42; __SlotChannel[20] = Slot10.DP_74; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot5.DP_75; __SlotChannel[18] = Slot7.DP_11; __SlotChannel[19] = Slot8.DP_43; __SlotChannel[20] = Slot10.DP_75; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot5.DP_76; __SlotChannel[18] = Slot7.DP_12; __SlotChannel[19] = Slot8.DP_44; __SlotChannel[20] = Slot10.DP_76; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot5.DP_77; __SlotChannel[18] = Slot7.DP_13; __SlotChannel[19] = Slot8.DP_45; __SlotChannel[20] = Slot10.DP_77; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot5.DP_78; __SlotChannel[18] = Slot7.DP_14; __SlotChannel[19] = Slot8.DP_46; __SlotChannel[20] = Slot10.DP_78; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot5.DP_79; __SlotChannel[18] = Slot7.DP_15; __SlotChannel[19] = Slot8.DP_47; __SlotChannel[20] = Slot10.DP_79; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot5.DP_80; __SlotChannel[18] = Slot7.DP_16; __SlotChannel[19] = Slot8.DP_48; __SlotChannel[20] = Slot10.DP_80; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot5.DP_81; __SlotChannel[18] = Slot7.DP_17; __SlotChannel[19] = Slot8.DP_49; __SlotChannel[20] = Slot10.DP_81; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot5.DP_82; __SlotChannel[18] = Slot7.DP_18; __SlotChannel[19] = Slot8.DP_50; __SlotChannel[20] = Slot10.DP_82; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot5.DP_83; __SlotChannel[18] = Slot7.DP_19; __SlotChannel[19] = Slot8.DP_51; __SlotChannel[20] = Slot10.DP_83; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot5.DP_84; __SlotChannel[18] = Slot7.DP_20; __SlotChannel[19] = Slot8.DP_52; __SlotChannel[20] = Slot10.DP_84; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot5.DP_85; __SlotChannel[18] = Slot7.DP_21; __SlotChannel[19] = Slot8.DP_53; __SlotChannel[20] = Slot10.DP_85; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot5.DP_86; __SlotChannel[18] = Slot7.DP_22; __SlotChannel[19] = Slot8.DP_54; __SlotChannel[20] = Slot10.DP_86; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot5.DP_87; __SlotChannel[18] = Slot7.DP_23; __SlotChannel[19] = Slot8.DP_55; __SlotChannel[20] = Slot10.DP_87; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot5.DP_88; __SlotChannel[18] = Slot7.DP_24; __SlotChannel[19] = Slot8.DP_56; __SlotChannel[20] = Slot10.DP_88; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot5.DP_89; __SlotChannel[18] = Slot7.DP_25; __SlotChannel[19] = Slot8.DP_57; __SlotChannel[20] = Slot10.DP_89; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot5.DP_90; __SlotChannel[18] = Slot7.DP_26; __SlotChannel[19] = Slot8.DP_58; __SlotChannel[20] = Slot10.DP_90; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot5.DP_91; __SlotChannel[18] = Slot7.DP_27; __SlotChannel[19] = Slot8.DP_59; __SlotChannel[20] = Slot10.DP_91; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot5.DP_92; __SlotChannel[18] = Slot7.DP_28; __SlotChannel[19] = Slot8.DP_60; __SlotChannel[20] = Slot10.DP_92; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot5.DP_93; __SlotChannel[18] = Slot7.DP_29; __SlotChannel[19] = Slot8.DP_61; __SlotChannel[20] = Slot10.DP_93; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot5.DP_94; __SlotChannel[18] = Slot7.DP_30; __SlotChannel[19] = Slot8.DP_62; __SlotChannel[20] = Slot10.DP_94; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot5.DP_95; __SlotChannel[18] = Slot7.DP_31; __SlotChannel[19] = Slot8.DP_63; __SlotChannel[20] = Slot10.DP_95; }
	}
	__MaxSite = 20;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_42 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot6.DP_0; __SlotChannel[18] = Slot7.DP_32; __SlotChannel[19] = Slot8.DP_64; __SlotChannel[20] = Slot11.DP_0; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot6.DP_1; __SlotChannel[18] = Slot7.DP_33; __SlotChannel[19] = Slot8.DP_65; __SlotChannel[20] = Slot11.DP_1; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot6.DP_2; __SlotChannel[18] = Slot7.DP_34; __SlotChannel[19] = Slot8.DP_66; __SlotChannel[20] = Slot11.DP_2; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot6.DP_3; __SlotChannel[18] = Slot7.DP_35; __SlotChannel[19] = Slot8.DP_67; __SlotChannel[20] = Slot11.DP_3; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot6.DP_4; __SlotChannel[18] = Slot7.DP_36; __SlotChannel[19] = Slot8.DP_68; __SlotChannel[20] = Slot11.DP_4; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot6.DP_5; __SlotChannel[18] = Slot7.DP_37; __SlotChannel[19] = Slot8.DP_69; __SlotChannel[20] = Slot11.DP_5; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot6.DP_6; __SlotChannel[18] = Slot7.DP_38; __SlotChannel[19] = Slot8.DP_70; __SlotChannel[20] = Slot11.DP_6; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot6.DP_7; __SlotChannel[18] = Slot7.DP_39; __SlotChannel[19] = Slot8.DP_71; __SlotChannel[20] = Slot11.DP_7; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot6.DP_8; __SlotChannel[18] = Slot7.DP_40; __SlotChannel[19] = Slot8.DP_72; __SlotChannel[20] = Slot11.DP_8; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot6.DP_9; __SlotChannel[18] = Slot7.DP_41; __SlotChannel[19] = Slot8.DP_73; __SlotChannel[20] = Slot11.DP_9; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot6.DP_10; __SlotChannel[18] = Slot7.DP_42; __SlotChannel[19] = Slot8.DP_74; __SlotChannel[20] = Slot11.DP_10; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot6.DP_11; __SlotChannel[18] = Slot7.DP_43; __SlotChannel[19] = Slot8.DP_75; __SlotChannel[20] = Slot11.DP_11; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot6.DP_12; __SlotChannel[18] = Slot7.DP_44; __SlotChannel[19] = Slot8.DP_76; __SlotChannel[20] = Slot11.DP_12; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot6.DP_13; __SlotChannel[18] = Slot7.DP_45; __SlotChannel[19] = Slot8.DP_77; __SlotChannel[20] = Slot11.DP_13; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot6.DP_14; __SlotChannel[18] = Slot7.DP_46; __SlotChannel[19] = Slot8.DP_78; __SlotChannel[20] = Slot11.DP_14; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot6.DP_15; __SlotChannel[18] = Slot7.DP_47; __SlotChannel[19] = Slot8.DP_79; __SlotChannel[20] = Slot11.DP_15; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot6.DP_16; __SlotChannel[18] = Slot7.DP_48; __SlotChannel[19] = Slot8.DP_80; __SlotChannel[20] = Slot11.DP_16; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot6.DP_17; __SlotChannel[18] = Slot7.DP_49; __SlotChannel[19] = Slot8.DP_81; __SlotChannel[20] = Slot11.DP_17; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot6.DP_18; __SlotChannel[18] = Slot7.DP_50; __SlotChannel[19] = Slot8.DP_82; __SlotChannel[20] = Slot11.DP_18; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot6.DP_19; __SlotChannel[18] = Slot7.DP_51; __SlotChannel[19] = Slot8.DP_83; __SlotChannel[20] = Slot11.DP_19; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot6.DP_20; __SlotChannel[18] = Slot7.DP_52; __SlotChannel[19] = Slot8.DP_84; __SlotChannel[20] = Slot11.DP_20; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot6.DP_21; __SlotChannel[18] = Slot7.DP_53; __SlotChannel[19] = Slot8.DP_85; __SlotChannel[20] = Slot11.DP_21; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot6.DP_22; __SlotChannel[18] = Slot7.DP_54; __SlotChannel[19] = Slot8.DP_86; __SlotChannel[20] = Slot11.DP_22; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot6.DP_23; __SlotChannel[18] = Slot7.DP_55; __SlotChannel[19] = Slot8.DP_87; __SlotChannel[20] = Slot11.DP_23; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot6.DP_24; __SlotChannel[18] = Slot7.DP_56; __SlotChannel[19] = Slot8.DP_88; __SlotChannel[20] = Slot11.DP_24; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot6.DP_25; __SlotChannel[18] = Slot7.DP_57; __SlotChannel[19] = Slot8.DP_89; __SlotChannel[20] = Slot11.DP_25; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot6.DP_26; __SlotChannel[18] = Slot7.DP_58; __SlotChannel[19] = Slot8.DP_90; __SlotChannel[20] = Slot11.DP_26; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot6.DP_27; __SlotChannel[18] = Slot7.DP_59; __SlotChannel[19] = Slot8.DP_91; __SlotChannel[20] = Slot11.DP_27; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot6.DP_28; __SlotChannel[18] = Slot7.DP_60; __SlotChannel[19] = Slot8.DP_92; __SlotChannel[20] = Slot11.DP_28; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot6.DP_29; __SlotChannel[18] = Slot7.DP_61; __SlotChannel[19] = Slot8.DP_93; __SlotChannel[20] = Slot11.DP_29; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot6.DP_30; __SlotChannel[18] = Slot7.DP_62; __SlotChannel[19] = Slot8.DP_94; __SlotChannel[20] = Slot11.DP_30; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot6.DP_31; __SlotChannel[18] = Slot7.DP_63; __SlotChannel[19] = Slot8.DP_95; __SlotChannel[20] = Slot11.DP_31; }
	}
	__MaxSite = 20;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_20sites_43 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot6.DP_32; __SlotChannel[18] = Slot7.DP_64; __SlotChannel[19] = Slot10.DP_0; __SlotChannel[20] = Slot11.DP_32; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot6.DP_33; __SlotChannel[18] = Slot7.DP_65; __SlotChannel[19] = Slot10.DP_1; __SlotChannel[20] = Slot11.DP_33; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot6.DP_34; __SlotChannel[18] = Slot7.DP_66; __SlotChannel[19] = Slot10.DP_2; __SlotChannel[20] = Slot11.DP_34; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot6.DP_35; __SlotChannel[18] = Slot7.DP_67; __SlotChannel[19] = Slot10.DP_3; __SlotChannel[20] = Slot11.DP_35; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot6.DP_36; __SlotChannel[18] = Slot7.DP_68; __SlotChannel[19] = Slot10.DP_4; __SlotChannel[20] = Slot11.DP_36; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot6.DP_37; __SlotChannel[18] = Slot7.DP_69; __SlotChannel[19] = Slot10.DP_5; __SlotChannel[20] = Slot11.DP_37; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot6.DP_38; __SlotChannel[18] = Slot7.DP_70; __SlotChannel[19] = Slot10.DP_6; __SlotChannel[20] = Slot11.DP_38; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot6.DP_39; __SlotChannel[18] = Slot7.DP_71; __SlotChannel[19] = Slot10.DP_7; __SlotChannel[20] = Slot11.DP_39; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot6.DP_40; __SlotChannel[18] = Slot7.DP_72; __SlotChannel[19] = Slot10.DP_8; __SlotChannel[20] = Slot11.DP_40; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot6.DP_41; __SlotChannel[18] = Slot7.DP_73; __SlotChannel[19] = Slot10.DP_9; __SlotChannel[20] = Slot11.DP_41; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot6.DP_42; __SlotChannel[18] = Slot7.DP_74; __SlotChannel[19] = Slot10.DP_10; __SlotChannel[20] = Slot11.DP_42; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot6.DP_43; __SlotChannel[18] = Slot7.DP_75; __SlotChannel[19] = Slot10.DP_11; __SlotChannel[20] = Slot11.DP_43; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot6.DP_44; __SlotChannel[18] = Slot7.DP_76; __SlotChannel[19] = Slot10.DP_12; __SlotChannel[20] = Slot11.DP_44; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot6.DP_45; __SlotChannel[18] = Slot7.DP_77; __SlotChannel[19] = Slot10.DP_13; __SlotChannel[20] = Slot11.DP_45; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot6.DP_46; __SlotChannel[18] = Slot7.DP_78; __SlotChannel[19] = Slot10.DP_14; __SlotChannel[20] = Slot11.DP_46; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot6.DP_47; __SlotChannel[18] = Slot7.DP_79; __SlotChannel[19] = Slot10.DP_15; __SlotChannel[20] = Slot11.DP_47; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot6.DP_48; __SlotChannel[18] = Slot7.DP_80; __SlotChannel[19] = Slot10.DP_16; __SlotChannel[20] = Slot11.DP_48; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot6.DP_49; __SlotChannel[18] = Slot7.DP_81; __SlotChannel[19] = Slot10.DP_17; __SlotChannel[20] = Slot11.DP_49; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot6.DP_50; __SlotChannel[18] = Slot7.DP_82; __SlotChannel[19] = Slot10.DP_18; __SlotChannel[20] = Slot11.DP_50; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot6.DP_51; __SlotChannel[18] = Slot7.DP_83; __SlotChannel[19] = Slot10.DP_19; __SlotChannel[20] = Slot11.DP_51; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot6.DP_52; __SlotChannel[18] = Slot7.DP_84; __SlotChannel[19] = Slot10.DP_20; __SlotChannel[20] = Slot11.DP_52; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot6.DP_53; __SlotChannel[18] = Slot7.DP_85; __SlotChannel[19] = Slot10.DP_21; __SlotChannel[20] = Slot11.DP_53; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot6.DP_54; __SlotChannel[18] = Slot7.DP_86; __SlotChannel[19] = Slot10.DP_22; __SlotChannel[20] = Slot11.DP_54; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot6.DP_55; __SlotChannel[18] = Slot7.DP_87; __SlotChannel[19] = Slot10.DP_23; __SlotChannel[20] = Slot11.DP_55; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot6.DP_56; __SlotChannel[18] = Slot7.DP_88; __SlotChannel[19] = Slot10.DP_24; __SlotChannel[20] = Slot11.DP_56; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot6.DP_57; __SlotChannel[18] = Slot7.DP_89; __SlotChannel[19] = Slot10.DP_25; __SlotChannel[20] = Slot11.DP_57; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot6.DP_58; __SlotChannel[18] = Slot7.DP_90; __SlotChannel[19] = Slot10.DP_26; __SlotChannel[20] = Slot11.DP_58; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot6.DP_59; __SlotChannel[18] = Slot7.DP_91; __SlotChannel[19] = Slot10.DP_27; __SlotChannel[20] = Slot11.DP_59; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot6.DP_60; __SlotChannel[18] = Slot7.DP_92; __SlotChannel[19] = Slot10.DP_28; __SlotChannel[20] = Slot11.DP_60; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot6.DP_61; __SlotChannel[18] = Slot7.DP_93; __SlotChannel[19] = Slot10.DP_29; __SlotChannel[20] = Slot11.DP_61; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot6.DP_62; __SlotChannel[18] = Slot7.DP_94; __SlotChannel[19] = Slot10.DP_30; __SlotChannel[20] = Slot11.DP_62; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot6.DP_63; __SlotChannel[18] = Slot7.DP_95; __SlotChannel[19] = Slot10.DP_31; __SlotChannel[20] = Slot11.DP_63; }
	}
	__MaxSite = 20;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_2sites_2 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_64; __SlotChannel[2] = Slot2.DP_0; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_65; __SlotChannel[2] = Slot2.DP_1; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_66; __SlotChannel[2] = Slot2.DP_2; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_67; __SlotChannel[2] = Slot2.DP_3; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_68; __SlotChannel[2] = Slot2.DP_4; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_69; __SlotChannel[2] = Slot2.DP_5; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_70; __SlotChannel[2] = Slot2.DP_6; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_71; __SlotChannel[2] = Slot2.DP_7; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_72; __SlotChannel[2] = Slot2.DP_8; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_73; __SlotChannel[2] = Slot2.DP_9; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_74; __SlotChannel[2] = Slot2.DP_10; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_75; __SlotChannel[2] = Slot2.DP_11; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_76; __SlotChannel[2] = Slot2.DP_12; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_77; __SlotChannel[2] = Slot2.DP_13; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_78; __SlotChannel[2] = Slot2.DP_14; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_79; __SlotChannel[2] = Slot2.DP_15; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_80; __SlotChannel[2] = Slot2.DP_16; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_81; __SlotChannel[2] = Slot2.DP_17; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_82; __SlotChannel[2] = Slot2.DP_18; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_83; __SlotChannel[2] = Slot2.DP_19; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_84; __SlotChannel[2] = Slot2.DP_20; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_85; __SlotChannel[2] = Slot2.DP_21; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_86; __SlotChannel[2] = Slot2.DP_22; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_87; __SlotChannel[2] = Slot2.DP_23; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_88; __SlotChannel[2] = Slot2.DP_24; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_89; __SlotChannel[2] = Slot2.DP_25; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_90; __SlotChannel[2] = Slot2.DP_26; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_91; __SlotChannel[2] = Slot2.DP_27; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_92; __SlotChannel[2] = Slot2.DP_28; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_93; __SlotChannel[2] = Slot2.DP_29; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_94; __SlotChannel[2] = Slot2.DP_30; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_95; __SlotChannel[2] = Slot2.DP_31; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_5sites_20 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; }
	}
	__MaxSite = 5;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_24sites_20 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot5.DP_32; __SlotChannel[18] = Slot6.DP_0; __SlotChannel[19] = Slot6.DP_64; __SlotChannel[20] = Slot7.DP_32; __SlotChannel[21] = Slot8.DP_0; __SlotChannel[22] = Slot8.DP_64; __SlotChannel[23] = Slot10.DP_32; __SlotChannel[24] = Slot11.DP_0; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot5.DP_33; __SlotChannel[18] = Slot6.DP_1; __SlotChannel[19] = Slot6.DP_65; __SlotChannel[20] = Slot7.DP_33; __SlotChannel[21] = Slot8.DP_1; __SlotChannel[22] = Slot8.DP_65; __SlotChannel[23] = Slot10.DP_33; __SlotChannel[24] = Slot11.DP_1; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot5.DP_34; __SlotChannel[18] = Slot6.DP_2; __SlotChannel[19] = Slot6.DP_66; __SlotChannel[20] = Slot7.DP_34; __SlotChannel[21] = Slot8.DP_2; __SlotChannel[22] = Slot8.DP_66; __SlotChannel[23] = Slot10.DP_34; __SlotChannel[24] = Slot11.DP_2; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot5.DP_35; __SlotChannel[18] = Slot6.DP_3; __SlotChannel[19] = Slot6.DP_67; __SlotChannel[20] = Slot7.DP_35; __SlotChannel[21] = Slot8.DP_3; __SlotChannel[22] = Slot8.DP_67; __SlotChannel[23] = Slot10.DP_35; __SlotChannel[24] = Slot11.DP_3; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot5.DP_36; __SlotChannel[18] = Slot6.DP_4; __SlotChannel[19] = Slot6.DP_68; __SlotChannel[20] = Slot7.DP_36; __SlotChannel[21] = Slot8.DP_4; __SlotChannel[22] = Slot8.DP_68; __SlotChannel[23] = Slot10.DP_36; __SlotChannel[24] = Slot11.DP_4; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot5.DP_37; __SlotChannel[18] = Slot6.DP_5; __SlotChannel[19] = Slot6.DP_69; __SlotChannel[20] = Slot7.DP_37; __SlotChannel[21] = Slot8.DP_5; __SlotChannel[22] = Slot8.DP_69; __SlotChannel[23] = Slot10.DP_37; __SlotChannel[24] = Slot11.DP_5; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot5.DP_38; __SlotChannel[18] = Slot6.DP_6; __SlotChannel[19] = Slot6.DP_70; __SlotChannel[20] = Slot7.DP_38; __SlotChannel[21] = Slot8.DP_6; __SlotChannel[22] = Slot8.DP_70; __SlotChannel[23] = Slot10.DP_38; __SlotChannel[24] = Slot11.DP_6; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot5.DP_39; __SlotChannel[18] = Slot6.DP_7; __SlotChannel[19] = Slot6.DP_71; __SlotChannel[20] = Slot7.DP_39; __SlotChannel[21] = Slot8.DP_7; __SlotChannel[22] = Slot8.DP_71; __SlotChannel[23] = Slot10.DP_39; __SlotChannel[24] = Slot11.DP_7; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot5.DP_40; __SlotChannel[18] = Slot6.DP_8; __SlotChannel[19] = Slot6.DP_72; __SlotChannel[20] = Slot7.DP_40; __SlotChannel[21] = Slot8.DP_8; __SlotChannel[22] = Slot8.DP_72; __SlotChannel[23] = Slot10.DP_40; __SlotChannel[24] = Slot11.DP_8; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot5.DP_41; __SlotChannel[18] = Slot6.DP_9; __SlotChannel[19] = Slot6.DP_73; __SlotChannel[20] = Slot7.DP_41; __SlotChannel[21] = Slot8.DP_9; __SlotChannel[22] = Slot8.DP_73; __SlotChannel[23] = Slot10.DP_41; __SlotChannel[24] = Slot11.DP_9; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot5.DP_42; __SlotChannel[18] = Slot6.DP_10; __SlotChannel[19] = Slot6.DP_74; __SlotChannel[20] = Slot7.DP_42; __SlotChannel[21] = Slot8.DP_10; __SlotChannel[22] = Slot8.DP_74; __SlotChannel[23] = Slot10.DP_42; __SlotChannel[24] = Slot11.DP_10; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot5.DP_43; __SlotChannel[18] = Slot6.DP_11; __SlotChannel[19] = Slot6.DP_75; __SlotChannel[20] = Slot7.DP_43; __SlotChannel[21] = Slot8.DP_11; __SlotChannel[22] = Slot8.DP_75; __SlotChannel[23] = Slot10.DP_43; __SlotChannel[24] = Slot11.DP_11; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot5.DP_44; __SlotChannel[18] = Slot6.DP_12; __SlotChannel[19] = Slot6.DP_76; __SlotChannel[20] = Slot7.DP_44; __SlotChannel[21] = Slot8.DP_12; __SlotChannel[22] = Slot8.DP_76; __SlotChannel[23] = Slot10.DP_44; __SlotChannel[24] = Slot11.DP_12; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot5.DP_45; __SlotChannel[18] = Slot6.DP_13; __SlotChannel[19] = Slot6.DP_77; __SlotChannel[20] = Slot7.DP_45; __SlotChannel[21] = Slot8.DP_13; __SlotChannel[22] = Slot8.DP_77; __SlotChannel[23] = Slot10.DP_45; __SlotChannel[24] = Slot11.DP_13; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot5.DP_46; __SlotChannel[18] = Slot6.DP_14; __SlotChannel[19] = Slot6.DP_78; __SlotChannel[20] = Slot7.DP_46; __SlotChannel[21] = Slot8.DP_14; __SlotChannel[22] = Slot8.DP_78; __SlotChannel[23] = Slot10.DP_46; __SlotChannel[24] = Slot11.DP_14; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot5.DP_47; __SlotChannel[18] = Slot6.DP_15; __SlotChannel[19] = Slot6.DP_79; __SlotChannel[20] = Slot7.DP_47; __SlotChannel[21] = Slot8.DP_15; __SlotChannel[22] = Slot8.DP_79; __SlotChannel[23] = Slot10.DP_47; __SlotChannel[24] = Slot11.DP_15; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot5.DP_48; __SlotChannel[18] = Slot6.DP_16; __SlotChannel[19] = Slot6.DP_80; __SlotChannel[20] = Slot7.DP_48; __SlotChannel[21] = Slot8.DP_16; __SlotChannel[22] = Slot8.DP_80; __SlotChannel[23] = Slot10.DP_48; __SlotChannel[24] = Slot11.DP_16; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot5.DP_49; __SlotChannel[18] = Slot6.DP_17; __SlotChannel[19] = Slot6.DP_81; __SlotChannel[20] = Slot7.DP_49; __SlotChannel[21] = Slot8.DP_17; __SlotChannel[22] = Slot8.DP_81; __SlotChannel[23] = Slot10.DP_49; __SlotChannel[24] = Slot11.DP_17; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot5.DP_50; __SlotChannel[18] = Slot6.DP_18; __SlotChannel[19] = Slot6.DP_82; __SlotChannel[20] = Slot7.DP_50; __SlotChannel[21] = Slot8.DP_18; __SlotChannel[22] = Slot8.DP_82; __SlotChannel[23] = Slot10.DP_50; __SlotChannel[24] = Slot11.DP_18; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot5.DP_51; __SlotChannel[18] = Slot6.DP_19; __SlotChannel[19] = Slot6.DP_83; __SlotChannel[20] = Slot7.DP_51; __SlotChannel[21] = Slot8.DP_19; __SlotChannel[22] = Slot8.DP_83; __SlotChannel[23] = Slot10.DP_51; __SlotChannel[24] = Slot11.DP_19; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot5.DP_52; __SlotChannel[18] = Slot6.DP_20; __SlotChannel[19] = Slot6.DP_84; __SlotChannel[20] = Slot7.DP_52; __SlotChannel[21] = Slot8.DP_20; __SlotChannel[22] = Slot8.DP_84; __SlotChannel[23] = Slot10.DP_52; __SlotChannel[24] = Slot11.DP_20; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot5.DP_53; __SlotChannel[18] = Slot6.DP_21; __SlotChannel[19] = Slot6.DP_85; __SlotChannel[20] = Slot7.DP_53; __SlotChannel[21] = Slot8.DP_21; __SlotChannel[22] = Slot8.DP_85; __SlotChannel[23] = Slot10.DP_53; __SlotChannel[24] = Slot11.DP_21; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot5.DP_54; __SlotChannel[18] = Slot6.DP_22; __SlotChannel[19] = Slot6.DP_86; __SlotChannel[20] = Slot7.DP_54; __SlotChannel[21] = Slot8.DP_22; __SlotChannel[22] = Slot8.DP_86; __SlotChannel[23] = Slot10.DP_54; __SlotChannel[24] = Slot11.DP_22; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot5.DP_55; __SlotChannel[18] = Slot6.DP_23; __SlotChannel[19] = Slot6.DP_87; __SlotChannel[20] = Slot7.DP_55; __SlotChannel[21] = Slot8.DP_23; __SlotChannel[22] = Slot8.DP_87; __SlotChannel[23] = Slot10.DP_55; __SlotChannel[24] = Slot11.DP_23; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot5.DP_56; __SlotChannel[18] = Slot6.DP_24; __SlotChannel[19] = Slot6.DP_88; __SlotChannel[20] = Slot7.DP_56; __SlotChannel[21] = Slot8.DP_24; __SlotChannel[22] = Slot8.DP_88; __SlotChannel[23] = Slot10.DP_56; __SlotChannel[24] = Slot11.DP_24; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot5.DP_57; __SlotChannel[18] = Slot6.DP_25; __SlotChannel[19] = Slot6.DP_89; __SlotChannel[20] = Slot7.DP_57; __SlotChannel[21] = Slot8.DP_25; __SlotChannel[22] = Slot8.DP_89; __SlotChannel[23] = Slot10.DP_57; __SlotChannel[24] = Slot11.DP_25; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot5.DP_58; __SlotChannel[18] = Slot6.DP_26; __SlotChannel[19] = Slot6.DP_90; __SlotChannel[20] = Slot7.DP_58; __SlotChannel[21] = Slot8.DP_26; __SlotChannel[22] = Slot8.DP_90; __SlotChannel[23] = Slot10.DP_58; __SlotChannel[24] = Slot11.DP_26; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot5.DP_59; __SlotChannel[18] = Slot6.DP_27; __SlotChannel[19] = Slot6.DP_91; __SlotChannel[20] = Slot7.DP_59; __SlotChannel[21] = Slot8.DP_27; __SlotChannel[22] = Slot8.DP_91; __SlotChannel[23] = Slot10.DP_59; __SlotChannel[24] = Slot11.DP_27; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot5.DP_60; __SlotChannel[18] = Slot6.DP_28; __SlotChannel[19] = Slot6.DP_92; __SlotChannel[20] = Slot7.DP_60; __SlotChannel[21] = Slot8.DP_28; __SlotChannel[22] = Slot8.DP_92; __SlotChannel[23] = Slot10.DP_60; __SlotChannel[24] = Slot11.DP_28; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot5.DP_61; __SlotChannel[18] = Slot6.DP_29; __SlotChannel[19] = Slot6.DP_93; __SlotChannel[20] = Slot7.DP_61; __SlotChannel[21] = Slot8.DP_29; __SlotChannel[22] = Slot8.DP_93; __SlotChannel[23] = Slot10.DP_61; __SlotChannel[24] = Slot11.DP_29; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot5.DP_62; __SlotChannel[18] = Slot6.DP_30; __SlotChannel[19] = Slot6.DP_94; __SlotChannel[20] = Slot7.DP_62; __SlotChannel[21] = Slot8.DP_30; __SlotChannel[22] = Slot8.DP_94; __SlotChannel[23] = Slot10.DP_62; __SlotChannel[24] = Slot11.DP_30; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot5.DP_63; __SlotChannel[18] = Slot6.DP_31; __SlotChannel[19] = Slot6.DP_95; __SlotChannel[20] = Slot7.DP_63; __SlotChannel[21] = Slot8.DP_31; __SlotChannel[22] = Slot8.DP_95; __SlotChannel[23] = Slot10.DP_63; __SlotChannel[24] = Slot11.DP_31; }
	}
	__MaxSite = 24;
	__SyncToConfig = __True;
}
__AdapterBoard FVLB2_24sites_21 {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; __SlotChannel[5] = Slot1.DP_32; __SlotChannel[6] = Slot1.DP_64; __SlotChannel[7] = Slot2.DP_0; __SlotChannel[8] = Slot2.DP_32; __SlotChannel[9] = Slot2.DP_64; __SlotChannel[10] = Slot3.DP_0; __SlotChannel[11] = Slot3.DP_32; __SlotChannel[12] = Slot3.DP_64; __SlotChannel[13] = Slot4.DP_0; __SlotChannel[14] = Slot4.DP_32; __SlotChannel[15] = Slot4.DP_64; __SlotChannel[16] = Slot5.DP_0; __SlotChannel[17] = Slot5.DP_64; __SlotChannel[18] = Slot6.DP_32; __SlotChannel[19] = Slot7.DP_0; __SlotChannel[20] = Slot7.DP_64; __SlotChannel[21] = Slot8.DP_32; __SlotChannel[22] = Slot10.DP_0; __SlotChannel[23] = Slot10.DP_64; __SlotChannel[24] = Slot11.DP_32; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_65; __SlotChannel[4] = Slot1.DP_1; __SlotChannel[5] = Slot1.DP_33; __SlotChannel[6] = Slot1.DP_65; __SlotChannel[7] = Slot2.DP_1; __SlotChannel[8] = Slot2.DP_33; __SlotChannel[9] = Slot2.DP_65; __SlotChannel[10] = Slot3.DP_1; __SlotChannel[11] = Slot3.DP_33; __SlotChannel[12] = Slot3.DP_65; __SlotChannel[13] = Slot4.DP_1; __SlotChannel[14] = Slot4.DP_33; __SlotChannel[15] = Slot4.DP_65; __SlotChannel[16] = Slot5.DP_1; __SlotChannel[17] = Slot5.DP_65; __SlotChannel[18] = Slot6.DP_33; __SlotChannel[19] = Slot7.DP_1; __SlotChannel[20] = Slot7.DP_65; __SlotChannel[21] = Slot8.DP_33; __SlotChannel[22] = Slot10.DP_1; __SlotChannel[23] = Slot10.DP_65; __SlotChannel[24] = Slot11.DP_33; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot0.DP_66; __SlotChannel[4] = Slot1.DP_2; __SlotChannel[5] = Slot1.DP_34; __SlotChannel[6] = Slot1.DP_66; __SlotChannel[7] = Slot2.DP_2; __SlotChannel[8] = Slot2.DP_34; __SlotChannel[9] = Slot2.DP_66; __SlotChannel[10] = Slot3.DP_2; __SlotChannel[11] = Slot3.DP_34; __SlotChannel[12] = Slot3.DP_66; __SlotChannel[13] = Slot4.DP_2; __SlotChannel[14] = Slot4.DP_34; __SlotChannel[15] = Slot4.DP_66; __SlotChannel[16] = Slot5.DP_2; __SlotChannel[17] = Slot5.DP_66; __SlotChannel[18] = Slot6.DP_34; __SlotChannel[19] = Slot7.DP_2; __SlotChannel[20] = Slot7.DP_66; __SlotChannel[21] = Slot8.DP_34; __SlotChannel[22] = Slot10.DP_2; __SlotChannel[23] = Slot10.DP_66; __SlotChannel[24] = Slot11.DP_34; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; __SlotChannel[3] = Slot0.DP_67; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_35; __SlotChannel[6] = Slot1.DP_67; __SlotChannel[7] = Slot2.DP_3; __SlotChannel[8] = Slot2.DP_35; __SlotChannel[9] = Slot2.DP_67; __SlotChannel[10] = Slot3.DP_3; __SlotChannel[11] = Slot3.DP_35; __SlotChannel[12] = Slot3.DP_67; __SlotChannel[13] = Slot4.DP_3; __SlotChannel[14] = Slot4.DP_35; __SlotChannel[15] = Slot4.DP_67; __SlotChannel[16] = Slot5.DP_3; __SlotChannel[17] = Slot5.DP_67; __SlotChannel[18] = Slot6.DP_35; __SlotChannel[19] = Slot7.DP_3; __SlotChannel[20] = Slot7.DP_67; __SlotChannel[21] = Slot8.DP_35; __SlotChannel[22] = Slot10.DP_3; __SlotChannel[23] = Slot10.DP_67; __SlotChannel[24] = Slot11.DP_35; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot0.DP_68; __SlotChannel[4] = Slot1.DP_4; __SlotChannel[5] = Slot1.DP_36; __SlotChannel[6] = Slot1.DP_68; __SlotChannel[7] = Slot2.DP_4; __SlotChannel[8] = Slot2.DP_36; __SlotChannel[9] = Slot2.DP_68; __SlotChannel[10] = Slot3.DP_4; __SlotChannel[11] = Slot3.DP_36; __SlotChannel[12] = Slot3.DP_68; __SlotChannel[13] = Slot4.DP_4; __SlotChannel[14] = Slot4.DP_36; __SlotChannel[15] = Slot4.DP_68; __SlotChannel[16] = Slot5.DP_4; __SlotChannel[17] = Slot5.DP_68; __SlotChannel[18] = Slot6.DP_36; __SlotChannel[19] = Slot7.DP_4; __SlotChannel[20] = Slot7.DP_68; __SlotChannel[21] = Slot8.DP_36; __SlotChannel[22] = Slot10.DP_4; __SlotChannel[23] = Slot10.DP_68; __SlotChannel[24] = Slot11.DP_36; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; __SlotChannel[3] = Slot0.DP_69; __SlotChannel[4] = Slot1.DP_5; __SlotChannel[5] = Slot1.DP_37; __SlotChannel[6] = Slot1.DP_69; __SlotChannel[7] = Slot2.DP_5; __SlotChannel[8] = Slot2.DP_37; __SlotChannel[9] = Slot2.DP_69; __SlotChannel[10] = Slot3.DP_5; __SlotChannel[11] = Slot3.DP_37; __SlotChannel[12] = Slot3.DP_69; __SlotChannel[13] = Slot4.DP_5; __SlotChannel[14] = Slot4.DP_37; __SlotChannel[15] = Slot4.DP_69; __SlotChannel[16] = Slot5.DP_5; __SlotChannel[17] = Slot5.DP_69; __SlotChannel[18] = Slot6.DP_37; __SlotChannel[19] = Slot7.DP_5; __SlotChannel[20] = Slot7.DP_69; __SlotChannel[21] = Slot8.DP_37; __SlotChannel[22] = Slot10.DP_5; __SlotChannel[23] = Slot10.DP_69; __SlotChannel[24] = Slot11.DP_37; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot0.DP_70; __SlotChannel[4] = Slot1.DP_6; __SlotChannel[5] = Slot1.DP_38; __SlotChannel[6] = Slot1.DP_70; __SlotChannel[7] = Slot2.DP_6; __SlotChannel[8] = Slot2.DP_38; __SlotChannel[9] = Slot2.DP_70; __SlotChannel[10] = Slot3.DP_6; __SlotChannel[11] = Slot3.DP_38; __SlotChannel[12] = Slot3.DP_70; __SlotChannel[13] = Slot4.DP_6; __SlotChannel[14] = Slot4.DP_38; __SlotChannel[15] = Slot4.DP_70; __SlotChannel[16] = Slot5.DP_6; __SlotChannel[17] = Slot5.DP_70; __SlotChannel[18] = Slot6.DP_38; __SlotChannel[19] = Slot7.DP_6; __SlotChannel[20] = Slot7.DP_70; __SlotChannel[21] = Slot8.DP_38; __SlotChannel[22] = Slot10.DP_6; __SlotChannel[23] = Slot10.DP_70; __SlotChannel[24] = Slot11.DP_38; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_39; __SlotChannel[3] = Slot0.DP_71; __SlotChannel[4] = Slot1.DP_7; __SlotChannel[5] = Slot1.DP_39; __SlotChannel[6] = Slot1.DP_71; __SlotChannel[7] = Slot2.DP_7; __SlotChannel[8] = Slot2.DP_39; __SlotChannel[9] = Slot2.DP_71; __SlotChannel[10] = Slot3.DP_7; __SlotChannel[11] = Slot3.DP_39; __SlotChannel[12] = Slot3.DP_71; __SlotChannel[13] = Slot4.DP_7; __SlotChannel[14] = Slot4.DP_39; __SlotChannel[15] = Slot4.DP_71; __SlotChannel[16] = Slot5.DP_7; __SlotChannel[17] = Slot5.DP_71; __SlotChannel[18] = Slot6.DP_39; __SlotChannel[19] = Slot7.DP_7; __SlotChannel[20] = Slot7.DP_71; __SlotChannel[21] = Slot8.DP_39; __SlotChannel[22] = Slot10.DP_7; __SlotChannel[23] = Slot10.DP_71; __SlotChannel[24] = Slot11.DP_39; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; __SlotChannel[5] = Slot1.DP_40; __SlotChannel[6] = Slot1.DP_72; __SlotChannel[7] = Slot2.DP_8; __SlotChannel[8] = Slot2.DP_40; __SlotChannel[9] = Slot2.DP_72; __SlotChannel[10] = Slot3.DP_8; __SlotChannel[11] = Slot3.DP_40; __SlotChannel[12] = Slot3.DP_72; __SlotChannel[13] = Slot4.DP_8; __SlotChannel[14] = Slot4.DP_40; __SlotChannel[15] = Slot4.DP_72; __SlotChannel[16] = Slot5.DP_8; __SlotChannel[17] = Slot5.DP_72; __SlotChannel[18] = Slot6.DP_40; __SlotChannel[19] = Slot7.DP_8; __SlotChannel[20] = Slot7.DP_72; __SlotChannel[21] = Slot8.DP_40; __SlotChannel[22] = Slot10.DP_8; __SlotChannel[23] = Slot10.DP_72; __SlotChannel[24] = Slot11.DP_40; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_41; __SlotChannel[3] = Slot0.DP_73; __SlotChannel[4] = Slot1.DP_9; __SlotChannel[5] = Slot1.DP_41; __SlotChannel[6] = Slot1.DP_73; __SlotChannel[7] = Slot2.DP_9; __SlotChannel[8] = Slot2.DP_41; __SlotChannel[9] = Slot2.DP_73; __SlotChannel[10] = Slot3.DP_9; __SlotChannel[11] = Slot3.DP_41; __SlotChannel[12] = Slot3.DP_73; __SlotChannel[13] = Slot4.DP_9; __SlotChannel[14] = Slot4.DP_41; __SlotChannel[15] = Slot4.DP_73; __SlotChannel[16] = Slot5.DP_9; __SlotChannel[17] = Slot5.DP_73; __SlotChannel[18] = Slot6.DP_41; __SlotChannel[19] = Slot7.DP_9; __SlotChannel[20] = Slot7.DP_73; __SlotChannel[21] = Slot8.DP_41; __SlotChannel[22] = Slot10.DP_9; __SlotChannel[23] = Slot10.DP_73; __SlotChannel[24] = Slot11.DP_41; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot0.DP_74; __SlotChannel[4] = Slot1.DP_10; __SlotChannel[5] = Slot1.DP_42; __SlotChannel[6] = Slot1.DP_74; __SlotChannel[7] = Slot2.DP_10; __SlotChannel[8] = Slot2.DP_42; __SlotChannel[9] = Slot2.DP_74; __SlotChannel[10] = Slot3.DP_10; __SlotChannel[11] = Slot3.DP_42; __SlotChannel[12] = Slot3.DP_74; __SlotChannel[13] = Slot4.DP_10; __SlotChannel[14] = Slot4.DP_42; __SlotChannel[15] = Slot4.DP_74; __SlotChannel[16] = Slot5.DP_10; __SlotChannel[17] = Slot5.DP_74; __SlotChannel[18] = Slot6.DP_42; __SlotChannel[19] = Slot7.DP_10; __SlotChannel[20] = Slot7.DP_74; __SlotChannel[21] = Slot8.DP_42; __SlotChannel[22] = Slot10.DP_10; __SlotChannel[23] = Slot10.DP_74; __SlotChannel[24] = Slot11.DP_42; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_43; __SlotChannel[3] = Slot0.DP_75; __SlotChannel[4] = Slot1.DP_11; __SlotChannel[5] = Slot1.DP_43; __SlotChannel[6] = Slot1.DP_75; __SlotChannel[7] = Slot2.DP_11; __SlotChannel[8] = Slot2.DP_43; __SlotChannel[9] = Slot2.DP_75; __SlotChannel[10] = Slot3.DP_11; __SlotChannel[11] = Slot3.DP_43; __SlotChannel[12] = Slot3.DP_75; __SlotChannel[13] = Slot4.DP_11; __SlotChannel[14] = Slot4.DP_43; __SlotChannel[15] = Slot4.DP_75; __SlotChannel[16] = Slot5.DP_11; __SlotChannel[17] = Slot5.DP_75; __SlotChannel[18] = Slot6.DP_43; __SlotChannel[19] = Slot7.DP_11; __SlotChannel[20] = Slot7.DP_75; __SlotChannel[21] = Slot8.DP_43; __SlotChannel[22] = Slot10.DP_11; __SlotChannel[23] = Slot10.DP_75; __SlotChannel[24] = Slot11.DP_43; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot0.DP_76; __SlotChannel[4] = Slot1.DP_12; __SlotChannel[5] = Slot1.DP_44; __SlotChannel[6] = Slot1.DP_76; __SlotChannel[7] = Slot2.DP_12; __SlotChannel[8] = Slot2.DP_44; __SlotChannel[9] = Slot2.DP_76; __SlotChannel[10] = Slot3.DP_12; __SlotChannel[11] = Slot3.DP_44; __SlotChannel[12] = Slot3.DP_76; __SlotChannel[13] = Slot4.DP_12; __SlotChannel[14] = Slot4.DP_44; __SlotChannel[15] = Slot4.DP_76; __SlotChannel[16] = Slot5.DP_12; __SlotChannel[17] = Slot5.DP_76; __SlotChannel[18] = Slot6.DP_44; __SlotChannel[19] = Slot7.DP_12; __SlotChannel[20] = Slot7.DP_76; __SlotChannel[21] = Slot8.DP_44; __SlotChannel[22] = Slot10.DP_12; __SlotChannel[23] = Slot10.DP_76; __SlotChannel[24] = Slot11.DP_44; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_45; __SlotChannel[3] = Slot0.DP_77; __SlotChannel[4] = Slot1.DP_13; __SlotChannel[5] = Slot1.DP_45; __SlotChannel[6] = Slot1.DP_77; __SlotChannel[7] = Slot2.DP_13; __SlotChannel[8] = Slot2.DP_45; __SlotChannel[9] = Slot2.DP_77; __SlotChannel[10] = Slot3.DP_13; __SlotChannel[11] = Slot3.DP_45; __SlotChannel[12] = Slot3.DP_77; __SlotChannel[13] = Slot4.DP_13; __SlotChannel[14] = Slot4.DP_45; __SlotChannel[15] = Slot4.DP_77; __SlotChannel[16] = Slot5.DP_13; __SlotChannel[17] = Slot5.DP_77; __SlotChannel[18] = Slot6.DP_45; __SlotChannel[19] = Slot7.DP_13; __SlotChannel[20] = Slot7.DP_77; __SlotChannel[21] = Slot8.DP_45; __SlotChannel[22] = Slot10.DP_13; __SlotChannel[23] = Slot10.DP_77; __SlotChannel[24] = Slot11.DP_45; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot0.DP_78; __SlotChannel[4] = Slot1.DP_14; __SlotChannel[5] = Slot1.DP_46; __SlotChannel[6] = Slot1.DP_78; __SlotChannel[7] = Slot2.DP_14; __SlotChannel[8] = Slot2.DP_46; __SlotChannel[9] = Slot2.DP_78; __SlotChannel[10] = Slot3.DP_14; __SlotChannel[11] = Slot3.DP_46; __SlotChannel[12] = Slot3.DP_78; __SlotChannel[13] = Slot4.DP_14; __SlotChannel[14] = Slot4.DP_46; __SlotChannel[15] = Slot4.DP_78; __SlotChannel[16] = Slot5.DP_14; __SlotChannel[17] = Slot5.DP_78; __SlotChannel[18] = Slot6.DP_46; __SlotChannel[19] = Slot7.DP_14; __SlotChannel[20] = Slot7.DP_78; __SlotChannel[21] = Slot8.DP_46; __SlotChannel[22] = Slot10.DP_14; __SlotChannel[23] = Slot10.DP_78; __SlotChannel[24] = Slot11.DP_46; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_47; __SlotChannel[3] = Slot0.DP_79; __SlotChannel[4] = Slot1.DP_15; __SlotChannel[5] = Slot1.DP_47; __SlotChannel[6] = Slot1.DP_79; __SlotChannel[7] = Slot2.DP_15; __SlotChannel[8] = Slot2.DP_47; __SlotChannel[9] = Slot2.DP_79; __SlotChannel[10] = Slot3.DP_15; __SlotChannel[11] = Slot3.DP_47; __SlotChannel[12] = Slot3.DP_79; __SlotChannel[13] = Slot4.DP_15; __SlotChannel[14] = Slot4.DP_47; __SlotChannel[15] = Slot4.DP_79; __SlotChannel[16] = Slot5.DP_15; __SlotChannel[17] = Slot5.DP_79; __SlotChannel[18] = Slot6.DP_47; __SlotChannel[19] = Slot7.DP_15; __SlotChannel[20] = Slot7.DP_79; __SlotChannel[21] = Slot8.DP_47; __SlotChannel[22] = Slot10.DP_15; __SlotChannel[23] = Slot10.DP_79; __SlotChannel[24] = Slot11.DP_47; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; __SlotChannel[5] = Slot1.DP_48; __SlotChannel[6] = Slot1.DP_80; __SlotChannel[7] = Slot2.DP_16; __SlotChannel[8] = Slot2.DP_48; __SlotChannel[9] = Slot2.DP_80; __SlotChannel[10] = Slot3.DP_16; __SlotChannel[11] = Slot3.DP_48; __SlotChannel[12] = Slot3.DP_80; __SlotChannel[13] = Slot4.DP_16; __SlotChannel[14] = Slot4.DP_48; __SlotChannel[15] = Slot4.DP_80; __SlotChannel[16] = Slot5.DP_16; __SlotChannel[17] = Slot5.DP_80; __SlotChannel[18] = Slot6.DP_48; __SlotChannel[19] = Slot7.DP_16; __SlotChannel[20] = Slot7.DP_80; __SlotChannel[21] = Slot8.DP_48; __SlotChannel[22] = Slot10.DP_16; __SlotChannel[23] = Slot10.DP_80; __SlotChannel[24] = Slot11.DP_48; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot0.DP_81; __SlotChannel[4] = Slot1.DP_17; __SlotChannel[5] = Slot1.DP_49; __SlotChannel[6] = Slot1.DP_81; __SlotChannel[7] = Slot2.DP_17; __SlotChannel[8] = Slot2.DP_49; __SlotChannel[9] = Slot2.DP_81; __SlotChannel[10] = Slot3.DP_17; __SlotChannel[11] = Slot3.DP_49; __SlotChannel[12] = Slot3.DP_81; __SlotChannel[13] = Slot4.DP_17; __SlotChannel[14] = Slot4.DP_49; __SlotChannel[15] = Slot4.DP_81; __SlotChannel[16] = Slot5.DP_17; __SlotChannel[17] = Slot5.DP_81; __SlotChannel[18] = Slot6.DP_49; __SlotChannel[19] = Slot7.DP_17; __SlotChannel[20] = Slot7.DP_81; __SlotChannel[21] = Slot8.DP_49; __SlotChannel[22] = Slot10.DP_17; __SlotChannel[23] = Slot10.DP_81; __SlotChannel[24] = Slot11.DP_49; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot0.DP_82; __SlotChannel[4] = Slot1.DP_18; __SlotChannel[5] = Slot1.DP_50; __SlotChannel[6] = Slot1.DP_82; __SlotChannel[7] = Slot2.DP_18; __SlotChannel[8] = Slot2.DP_50; __SlotChannel[9] = Slot2.DP_82; __SlotChannel[10] = Slot3.DP_18; __SlotChannel[11] = Slot3.DP_50; __SlotChannel[12] = Slot3.DP_82; __SlotChannel[13] = Slot4.DP_18; __SlotChannel[14] = Slot4.DP_50; __SlotChannel[15] = Slot4.DP_82; __SlotChannel[16] = Slot5.DP_18; __SlotChannel[17] = Slot5.DP_82; __SlotChannel[18] = Slot6.DP_50; __SlotChannel[19] = Slot7.DP_18; __SlotChannel[20] = Slot7.DP_82; __SlotChannel[21] = Slot8.DP_50; __SlotChannel[22] = Slot10.DP_18; __SlotChannel[23] = Slot10.DP_82; __SlotChannel[24] = Slot11.DP_50; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot0.DP_83; __SlotChannel[4] = Slot1.DP_19; __SlotChannel[5] = Slot1.DP_51; __SlotChannel[6] = Slot1.DP_83; __SlotChannel[7] = Slot2.DP_19; __SlotChannel[8] = Slot2.DP_51; __SlotChannel[9] = Slot2.DP_83; __SlotChannel[10] = Slot3.DP_19; __SlotChannel[11] = Slot3.DP_51; __SlotChannel[12] = Slot3.DP_83; __SlotChannel[13] = Slot4.DP_19; __SlotChannel[14] = Slot4.DP_51; __SlotChannel[15] = Slot4.DP_83; __SlotChannel[16] = Slot5.DP_19; __SlotChannel[17] = Slot5.DP_83; __SlotChannel[18] = Slot6.DP_51; __SlotChannel[19] = Slot7.DP_19; __SlotChannel[20] = Slot7.DP_83; __SlotChannel[21] = Slot8.DP_51; __SlotChannel[22] = Slot10.DP_19; __SlotChannel[23] = Slot10.DP_83; __SlotChannel[24] = Slot11.DP_51; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot0.DP_84; __SlotChannel[4] = Slot1.DP_20; __SlotChannel[5] = Slot1.DP_52; __SlotChannel[6] = Slot1.DP_84; __SlotChannel[7] = Slot2.DP_20; __SlotChannel[8] = Slot2.DP_52; __SlotChannel[9] = Slot2.DP_84; __SlotChannel[10] = Slot3.DP_20; __SlotChannel[11] = Slot3.DP_52; __SlotChannel[12] = Slot3.DP_84; __SlotChannel[13] = Slot4.DP_20; __SlotChannel[14] = Slot4.DP_52; __SlotChannel[15] = Slot4.DP_84; __SlotChannel[16] = Slot5.DP_20; __SlotChannel[17] = Slot5.DP_84; __SlotChannel[18] = Slot6.DP_52; __SlotChannel[19] = Slot7.DP_20; __SlotChannel[20] = Slot7.DP_84; __SlotChannel[21] = Slot8.DP_52; __SlotChannel[22] = Slot10.DP_20; __SlotChannel[23] = Slot10.DP_84; __SlotChannel[24] = Slot11.DP_52; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot0.DP_85; __SlotChannel[4] = Slot1.DP_21; __SlotChannel[5] = Slot1.DP_53; __SlotChannel[6] = Slot1.DP_85; __SlotChannel[7] = Slot2.DP_21; __SlotChannel[8] = Slot2.DP_53; __SlotChannel[9] = Slot2.DP_85; __SlotChannel[10] = Slot3.DP_21; __SlotChannel[11] = Slot3.DP_53; __SlotChannel[12] = Slot3.DP_85; __SlotChannel[13] = Slot4.DP_21; __SlotChannel[14] = Slot4.DP_53; __SlotChannel[15] = Slot4.DP_85; __SlotChannel[16] = Slot5.DP_21; __SlotChannel[17] = Slot5.DP_85; __SlotChannel[18] = Slot6.DP_53; __SlotChannel[19] = Slot7.DP_21; __SlotChannel[20] = Slot7.DP_85; __SlotChannel[21] = Slot8.DP_53; __SlotChannel[22] = Slot10.DP_21; __SlotChannel[23] = Slot10.DP_85; __SlotChannel[24] = Slot11.DP_53; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot0.DP_86; __SlotChannel[4] = Slot1.DP_22; __SlotChannel[5] = Slot1.DP_54; __SlotChannel[6] = Slot1.DP_86; __SlotChannel[7] = Slot2.DP_22; __SlotChannel[8] = Slot2.DP_54; __SlotChannel[9] = Slot2.DP_86; __SlotChannel[10] = Slot3.DP_22; __SlotChannel[11] = Slot3.DP_54; __SlotChannel[12] = Slot3.DP_86; __SlotChannel[13] = Slot4.DP_22; __SlotChannel[14] = Slot4.DP_54; __SlotChannel[15] = Slot4.DP_86; __SlotChannel[16] = Slot5.DP_22; __SlotChannel[17] = Slot5.DP_86; __SlotChannel[18] = Slot6.DP_54; __SlotChannel[19] = Slot7.DP_22; __SlotChannel[20] = Slot7.DP_86; __SlotChannel[21] = Slot8.DP_54; __SlotChannel[22] = Slot10.DP_22; __SlotChannel[23] = Slot10.DP_86; __SlotChannel[24] = Slot11.DP_54; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot0.DP_87; __SlotChannel[4] = Slot1.DP_23; __SlotChannel[5] = Slot1.DP_55; __SlotChannel[6] = Slot1.DP_87; __SlotChannel[7] = Slot2.DP_23; __SlotChannel[8] = Slot2.DP_55; __SlotChannel[9] = Slot2.DP_87; __SlotChannel[10] = Slot3.DP_23; __SlotChannel[11] = Slot3.DP_55; __SlotChannel[12] = Slot3.DP_87; __SlotChannel[13] = Slot4.DP_23; __SlotChannel[14] = Slot4.DP_55; __SlotChannel[15] = Slot4.DP_87; __SlotChannel[16] = Slot5.DP_23; __SlotChannel[17] = Slot5.DP_87; __SlotChannel[18] = Slot6.DP_55; __SlotChannel[19] = Slot7.DP_23; __SlotChannel[20] = Slot7.DP_87; __SlotChannel[21] = Slot8.DP_55; __SlotChannel[22] = Slot10.DP_23; __SlotChannel[23] = Slot10.DP_87; __SlotChannel[24] = Slot11.DP_55; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; __SlotChannel[5] = Slot1.DP_56; __SlotChannel[6] = Slot1.DP_88; __SlotChannel[7] = Slot2.DP_24; __SlotChannel[8] = Slot2.DP_56; __SlotChannel[9] = Slot2.DP_88; __SlotChannel[10] = Slot3.DP_24; __SlotChannel[11] = Slot3.DP_56; __SlotChannel[12] = Slot3.DP_88; __SlotChannel[13] = Slot4.DP_24; __SlotChannel[14] = Slot4.DP_56; __SlotChannel[15] = Slot4.DP_88; __SlotChannel[16] = Slot5.DP_24; __SlotChannel[17] = Slot5.DP_88; __SlotChannel[18] = Slot6.DP_56; __SlotChannel[19] = Slot7.DP_24; __SlotChannel[20] = Slot7.DP_88; __SlotChannel[21] = Slot8.DP_56; __SlotChannel[22] = Slot10.DP_24; __SlotChannel[23] = Slot10.DP_88; __SlotChannel[24] = Slot11.DP_56; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot0.DP_89; __SlotChannel[4] = Slot1.DP_25; __SlotChannel[5] = Slot1.DP_57; __SlotChannel[6] = Slot1.DP_89; __SlotChannel[7] = Slot2.DP_25; __SlotChannel[8] = Slot2.DP_57; __SlotChannel[9] = Slot2.DP_89; __SlotChannel[10] = Slot3.DP_25; __SlotChannel[11] = Slot3.DP_57; __SlotChannel[12] = Slot3.DP_89; __SlotChannel[13] = Slot4.DP_25; __SlotChannel[14] = Slot4.DP_57; __SlotChannel[15] = Slot4.DP_89; __SlotChannel[16] = Slot5.DP_25; __SlotChannel[17] = Slot5.DP_89; __SlotChannel[18] = Slot6.DP_57; __SlotChannel[19] = Slot7.DP_25; __SlotChannel[20] = Slot7.DP_89; __SlotChannel[21] = Slot8.DP_57; __SlotChannel[22] = Slot10.DP_25; __SlotChannel[23] = Slot10.DP_89; __SlotChannel[24] = Slot11.DP_57; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot0.DP_90; __SlotChannel[4] = Slot1.DP_26; __SlotChannel[5] = Slot1.DP_58; __SlotChannel[6] = Slot1.DP_90; __SlotChannel[7] = Slot2.DP_26; __SlotChannel[8] = Slot2.DP_58; __SlotChannel[9] = Slot2.DP_90; __SlotChannel[10] = Slot3.DP_26; __SlotChannel[11] = Slot3.DP_58; __SlotChannel[12] = Slot3.DP_90; __SlotChannel[13] = Slot4.DP_26; __SlotChannel[14] = Slot4.DP_58; __SlotChannel[15] = Slot4.DP_90; __SlotChannel[16] = Slot5.DP_26; __SlotChannel[17] = Slot5.DP_90; __SlotChannel[18] = Slot6.DP_58; __SlotChannel[19] = Slot7.DP_26; __SlotChannel[20] = Slot7.DP_90; __SlotChannel[21] = Slot8.DP_58; __SlotChannel[22] = Slot10.DP_26; __SlotChannel[23] = Slot10.DP_90; __SlotChannel[24] = Slot11.DP_58; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot0.DP_91; __SlotChannel[4] = Slot1.DP_27; __SlotChannel[5] = Slot1.DP_59; __SlotChannel[6] = Slot1.DP_91; __SlotChannel[7] = Slot2.DP_27; __SlotChannel[8] = Slot2.DP_59; __SlotChannel[9] = Slot2.DP_91; __SlotChannel[10] = Slot3.DP_27; __SlotChannel[11] = Slot3.DP_59; __SlotChannel[12] = Slot3.DP_91; __SlotChannel[13] = Slot4.DP_27; __SlotChannel[14] = Slot4.DP_59; __SlotChannel[15] = Slot4.DP_91; __SlotChannel[16] = Slot5.DP_27; __SlotChannel[17] = Slot5.DP_91; __SlotChannel[18] = Slot6.DP_59; __SlotChannel[19] = Slot7.DP_27; __SlotChannel[20] = Slot7.DP_91; __SlotChannel[21] = Slot8.DP_59; __SlotChannel[22] = Slot10.DP_27; __SlotChannel[23] = Slot10.DP_91; __SlotChannel[24] = Slot11.DP_59; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot0.DP_92; __SlotChannel[4] = Slot1.DP_28; __SlotChannel[5] = Slot1.DP_60; __SlotChannel[6] = Slot1.DP_92; __SlotChannel[7] = Slot2.DP_28; __SlotChannel[8] = Slot2.DP_60; __SlotChannel[9] = Slot2.DP_92; __SlotChannel[10] = Slot3.DP_28; __SlotChannel[11] = Slot3.DP_60; __SlotChannel[12] = Slot3.DP_92; __SlotChannel[13] = Slot4.DP_28; __SlotChannel[14] = Slot4.DP_60; __SlotChannel[15] = Slot4.DP_92; __SlotChannel[16] = Slot5.DP_28; __SlotChannel[17] = Slot5.DP_92; __SlotChannel[18] = Slot6.DP_60; __SlotChannel[19] = Slot7.DP_28; __SlotChannel[20] = Slot7.DP_92; __SlotChannel[21] = Slot8.DP_60; __SlotChannel[22] = Slot10.DP_28; __SlotChannel[23] = Slot10.DP_92; __SlotChannel[24] = Slot11.DP_60; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot0.DP_93; __SlotChannel[4] = Slot1.DP_29; __SlotChannel[5] = Slot1.DP_61; __SlotChannel[6] = Slot1.DP_93; __SlotChannel[7] = Slot2.DP_29; __SlotChannel[8] = Slot2.DP_61; __SlotChannel[9] = Slot2.DP_93; __SlotChannel[10] = Slot3.DP_29; __SlotChannel[11] = Slot3.DP_61; __SlotChannel[12] = Slot3.DP_93; __SlotChannel[13] = Slot4.DP_29; __SlotChannel[14] = Slot4.DP_61; __SlotChannel[15] = Slot4.DP_93; __SlotChannel[16] = Slot5.DP_29; __SlotChannel[17] = Slot5.DP_93; __SlotChannel[18] = Slot6.DP_61; __SlotChannel[19] = Slot7.DP_29; __SlotChannel[20] = Slot7.DP_93; __SlotChannel[21] = Slot8.DP_61; __SlotChannel[22] = Slot10.DP_29; __SlotChannel[23] = Slot10.DP_93; __SlotChannel[24] = Slot11.DP_61; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot0.DP_94; __SlotChannel[4] = Slot1.DP_30; __SlotChannel[5] = Slot1.DP_62; __SlotChannel[6] = Slot1.DP_94; __SlotChannel[7] = Slot2.DP_30; __SlotChannel[8] = Slot2.DP_62; __SlotChannel[9] = Slot2.DP_94; __SlotChannel[10] = Slot3.DP_30; __SlotChannel[11] = Slot3.DP_62; __SlotChannel[12] = Slot3.DP_94; __SlotChannel[13] = Slot4.DP_30; __SlotChannel[14] = Slot4.DP_62; __SlotChannel[15] = Slot4.DP_94; __SlotChannel[16] = Slot5.DP_30; __SlotChannel[17] = Slot5.DP_94; __SlotChannel[18] = Slot6.DP_62; __SlotChannel[19] = Slot7.DP_30; __SlotChannel[20] = Slot7.DP_94; __SlotChannel[21] = Slot8.DP_62; __SlotChannel[22] = Slot10.DP_30; __SlotChannel[23] = Slot10.DP_94; __SlotChannel[24] = Slot11.DP_62; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot0.DP_95; __SlotChannel[4] = Slot1.DP_31; __SlotChannel[5] = Slot1.DP_63; __SlotChannel[6] = Slot1.DP_95; __SlotChannel[7] = Slot2.DP_31; __SlotChannel[8] = Slot2.DP_63; __SlotChannel[9] = Slot2.DP_95; __SlotChannel[10] = Slot3.DP_31; __SlotChannel[11] = Slot3.DP_63; __SlotChannel[12] = Slot3.DP_95; __SlotChannel[13] = Slot4.DP_31; __SlotChannel[14] = Slot4.DP_63; __SlotChannel[15] = Slot4.DP_95; __SlotChannel[16] = Slot5.DP_31; __SlotChannel[17] = Slot5.DP_95; __SlotChannel[18] = Slot6.DP_63; __SlotChannel[19] = Slot7.DP_31; __SlotChannel[20] = Slot7.DP_95; __SlotChannel[21] = Slot8.DP_63; __SlotChannel[22] = Slot10.DP_31; __SlotChannel[23] = Slot10.DP_95; __SlotChannel[24] = Slot11.DP_63; }
	}
	__MaxSite = 24;
	__SyncToConfig = __True;
}

__AdapterBoard odd_even_6sites {
	__Pin { __Name = P00; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot1.DP_0; __SlotChannel[5] = @Slot1.DP_32; __SlotChannel[6] = @Slot1.DP_64; }
	}
	__Pin { __Name = P01; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot1.DP_1; __SlotChannel[5] = @Slot1.DP_33; __SlotChannel[6] = @Slot1.DP_65; }
	}
	__Pin { __Name = P02; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot1.DP_2; __SlotChannel[5] = @Slot1.DP_34; __SlotChannel[6] = @Slot1.DP_66; }
	}
	__Pin { __Name = P03; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot1.DP_3; __SlotChannel[5] = @Slot1.DP_35; __SlotChannel[6] = @Slot1.DP_67; }
	}
	__Pin { __Name = P04; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot1.DP_4; __SlotChannel[5] = @Slot1.DP_36; __SlotChannel[6] = @Slot1.DP_68; }
	}
	__Pin { __Name = P05; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_37; __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot1.DP_5; __SlotChannel[5] = @Slot1.DP_37; __SlotChannel[6] = @Slot1.DP_69; }
	}
	__Pin { __Name = P06; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot1.DP_6; __SlotChannel[5] = @Slot1.DP_38; __SlotChannel[6] = @Slot1.DP_70; }
	}
	__Pin { __Name = P07; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_39; __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot1.DP_7; __SlotChannel[5] = @Slot1.DP_39; __SlotChannel[6] = @Slot1.DP_71; }
	}
	__Pin { __Name = P08; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_40; __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot1.DP_8; __SlotChannel[5] = @Slot1.DP_40; __SlotChannel[6] = @Slot1.DP_72; }
	}
	__Pin { __Name = P09; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_41; __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot1.DP_9; __SlotChannel[5] = @Slot1.DP_41; __SlotChannel[6] = @Slot1.DP_73; }
	}
	__Pin { __Name = P10; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot1.DP_10; __SlotChannel[5] = @Slot1.DP_42; __SlotChannel[6] = @Slot1.DP_74; }
	}
	__Pin { __Name = P11; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot1.DP_11; __SlotChannel[5] = @Slot1.DP_43; __SlotChannel[6] = @Slot1.DP_75; }
	}
	__Pin { __Name = P12; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot1.DP_12; __SlotChannel[5] = @Slot1.DP_44; __SlotChannel[6] = @Slot1.DP_76; }
	}
	__Pin { __Name = P13; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot1.DP_13; __SlotChannel[5] = @Slot1.DP_45; __SlotChannel[6] = @Slot1.DP_77; }
	}
	__Pin { __Name = P14; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot1.DP_14; __SlotChannel[5] = @Slot1.DP_46; __SlotChannel[6] = @Slot1.DP_78; }
	}
	__Pin { __Name = P15; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot1.DP_15; __SlotChannel[5] = @Slot1.DP_47; __SlotChannel[6] = @Slot1.DP_79; }
	}
	__Pin { __Name = P16; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot1.DP_16; __SlotChannel[5] = @Slot1.DP_48; __SlotChannel[6] = @Slot1.DP_80; }
	}
	__Pin { __Name = P17; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot1.DP_17; __SlotChannel[5] = @Slot1.DP_49; __SlotChannel[6] = @Slot1.DP_81; }
	}
	__Pin { __Name = P18; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot1.DP_18; __SlotChannel[5] = @Slot1.DP_50; __SlotChannel[6] = @Slot1.DP_82; }
	}
	__Pin { __Name = P19; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot1.DP_19; __SlotChannel[5] = @Slot1.DP_51; __SlotChannel[6] = @Slot1.DP_83; }
	}
	__Pin { __Name = P20; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot1.DP_20; __SlotChannel[5] = @Slot1.DP_52; __SlotChannel[6] = @Slot1.DP_84; }
	}
	__Pin { __Name = P21; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot1.DP_21; __SlotChannel[5] = @Slot1.DP_53; __SlotChannel[6] = @Slot1.DP_85; }
	}
	__Pin { __Name = P22; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot1.DP_22; __SlotChannel[5] = @Slot1.DP_54; __SlotChannel[6] = @Slot1.DP_86; }
	}
	__Pin { __Name = P23; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot1.DP_23; __SlotChannel[5] = @Slot1.DP_55; __SlotChannel[6] = @Slot1.DP_87; }
	}
	__Pin { __Name = P24; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot1.DP_24; __SlotChannel[5] = @Slot1.DP_56; __SlotChannel[6] = @Slot1.DP_88; }
	}
	__Pin { __Name = P25; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot1.DP_25; __SlotChannel[5] = @Slot1.DP_57; __SlotChannel[6] = @Slot1.DP_89; }
	}
	__Pin { __Name = P26; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot1.DP_26; __SlotChannel[5] = @Slot1.DP_58; __SlotChannel[6] = @Slot1.DP_90; }
	}
	__Pin { __Name = P27; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot1.DP_27; __SlotChannel[5] = @Slot1.DP_59; __SlotChannel[6] = @Slot1.DP_91; }
	}
	__Pin { __Name = P28; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot1.DP_28; __SlotChannel[5] = @Slot1.DP_60; __SlotChannel[6] = @Slot1.DP_92; }
	}
	__Pin { __Name = P29; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot1.DP_29; __SlotChannel[5] = @Slot1.DP_61; __SlotChannel[6] = @Slot1.DP_93; }
	}
	__Pin { __Name = P30; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot1.DP_30; __SlotChannel[5] = @Slot1.DP_62; __SlotChannel[6] = @Slot1.DP_94; }
	}
	__Pin { __Name = P31; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot1.DP_31; __SlotChannel[5] = @Slot1.DP_63; __SlotChannel[6] = @Slot1.DP_95; }
	}
	__MaxSite = 6;
	__SyncToConfig = __True;
}

__AliasMap DMDAliasMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = -1; __Direction = Mask; __Source = Prev; }
        __Alias S { __RefAlias = 0; __Source = DspSend; }
        __Alias K { __RefAlias = L; __Source = DspSend; }
        __Alias W { __RefAlias = 0; __Source = RegSend; }
        __Alias R { __RefAlias = L; __Source = RegSend; }
    }
    __Group {
        __NumData = 1;
        __Alias M { __Data = 256; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = 257; __Direction = Output; __Source = Pat; }
    }
}
__PatternSetup MSDICaptureFail1 {
    __Namespace = "MSDI";

    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row MFailCapturePins1 {
            __File = "MFailCapturePins1";
        }
        __Row MFailCapturePins1_Generic {
            __File = "MFailCapturePins1_Generic";
        }
        __Row MFailCapturePins1_Generic_simple {
            __File = "MFailCapturePins1_Generic_simple";
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "X";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row TE1 {
            TE1;
        }
        __Row TE2 {
            TE2;
        }
    }
}
__WaveformTable TE1 {
    __FormatSet LTXC_Formats;
    __AliasMap DMDAliasMap;
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt1"; __Type = s; }
        }
		__Compare Mask { 
			__Expression { __String = "0nS"; __Type = s; }, 
		//	__Expression { __String = "W0_nt5"; __Type = s; }
		}

	}
    __Row TSR1 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
			__Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt5"; __Type = s; }
        }

    }
    __Row TSR1a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
			__Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt5"; __Type = s; }
        }
    }
}
__WaveformTable TE2 {
    __FormatSet LTXC_Formats;
    __AliasMap DMDAliasMap;
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt1"; __Type = s; }
        }
        __Compare Mask {
            __Expression { __String = "0nS"; __Type = s; },
        }
    }
	/*
    __Row TSR0a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt5"; __Type = s; }
        }
    } */
    __Row TSR1 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        //__Compare Window {
		__Compare Edge {
			__Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt5"; __Type = s; },
          //  __Expression { __String = "W1_nt6"; __Type = s; }
        }
    }
    __Row TSR1a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        //__Compare Window {
			__Compare Edge {
			__Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt5"; __Type = s; },
         //   __Expression { __String = "W1_nt6"; __Type = s; }
        }
    }
}
/*
__PatternSetup MSDICaptureFail2 {
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        }
        __Row {
            __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row TO1 { TO1; }
        __Row TO2 { TO2; }
    }
}
*/
__WaveformTable TO1 {
    __FormatSet LTXC_Formats;
    __AliasMap DMDAliasMap;
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt5"; __Type = s; }
        }
    }
    __Row TSR0a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W0_nt5"; __Type = s; }
        }
    }
    __Row TSR1 {
        __Alias = L, H, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_nt5"; __Type = s; }
        }
    }
    __Row TSR1a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_nt5"; __Type = s; }
        }
    }
}
__WaveformTable TO2 {
    __FormatSet LTXC_Formats;
    __AliasMap DMDAliasMap;
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row TSR0 {
        __Alias = 0, 1, L, H, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt5"; __Type = s; }
        }
    }
    __Row TSR0a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins1"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "W1_nt5"; __Type = s; }
        }
    }
    __Row TSR1 {
        __Alias = 0, 1, L, H, X, -;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window {
            __Expression { __String = "W1_nt5"; __Type = s; },
            __Expression { __String = "W1_nt6"; __Type = s; }
        }
    }
    __Row TSR1a {
        __Alias = M, V;
        __Pins = __Expression { __String = "AllCaptureFailPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window {
            __Expression { __String = "W1_nt5"; __Type = s; },
            __Expression { __String = "W1_nt6"; __Type = s; }
        }
    }
}
/*
__Test Test_CapFail {
    __Mask[0] = DCMask;
    __Mask[1] = Mask1;
    __Entry[0] = MSDICaptureFail1;
    __Entry[1] = FuncLevels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = SetLevelsBlock;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = SetDigitalLevels;
            TestName = __Expression { __String = "'SetLevels'"; }
            Pins = __Expression { __String = "AllPins"; }
            Vil = __Expression { __String = "vil"; }
            Vih = __Expression { __String = "vih"; }
            Vol = __Expression { __String = "vol"; }
            Voh = __Expression { __String = "voh"; }
            Vref = __Expression { __String = "vref"; }
            Iol = __Expression { __String = "iol"; }
            Ioh = __Expression { __String = "ioh"; }
        }
    }
    __Block[1] = {
        __Title = FuncBurstBlock_CPM;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
        }
    }
    __Block[2] = {
        __Title = CapFailTest1;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "1"; }
            TestName = __Expression { __String = "'CapFailTest1 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[3] = {
        __Title = CapFailTest2;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "2"; }
            TestName = __Expression { __String = "'CapFailTest2 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[4] = {
        __Title = CapFailTest3;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "3"; }
            TestName = __Expression { __String = "'CapFailTest3 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[5] = {
        __Title = CapFailTest4;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "4"; }
            TestName = __Expression { __String = "'CapFailTest4 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[6] = {
        __Title = CapFailTest5;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "5"; }
            TestName = __Expression { __String = "'CapFailTest5 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[7] = {
        __Title = CapFailTest6;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "6"; }
            TestName = __Expression { __String = "'CapFailTest6 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[8] = {
        __Title = CapFailTest7;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "7"; }
            TestName = __Expression { __String = "'CapFailTest7 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[9] = {
        __Title = CapFailTest8;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "8"; }
            TestName = __Expression { __String = "'CapFailTest8 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[10] = {
        __Title = FuncBurstBlock;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
        }
    }
    __Block[11] = {
        __Title = CapFailTest11;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "11"; }
            TestName = __Expression { __String = "'CapFailTest11 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[12] = {
        __Title = CapFailTest12;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "12"; }
            TestName = __Expression { __String = "'CapFailTest12 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[13] = {
        __Title = CapFailTest13;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "13"; }
            TestName = __Expression { __String = "'CapFailTest13 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[14] = {
        __Title = CapFailTest14;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "14"; }
            TestName = __Expression { __String = "'CapFailTest14 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[15] = {
        __Title = CapFailTest15;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "15"; }
            TestName = __Expression { __String = "'CapFailTest15 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[16] = {
        __Title = CapFailTest16;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "16"; }
            TestName = __Expression { __String = "'CapFailTest16 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[17] = {
        __Title = CapFailTest17;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "17"; }
            TestName = __Expression { __String = "'CapFailTest17 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[18] = {
        __Title = CapFailTest18;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "18"; }
            TestName = __Expression { __String = "'CapFailTest18 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[19] = {
        __Title = FuncBurstBlock_Generic_simple;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
        }
    }
    __Block[20] = {
        __Title = CapFailTest21;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "21"; }
            TestName = __Expression { __String = "'CapFailTest21 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 1, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[21] = {
        __Title = CapFailTest22;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "22"; }
            TestName = __Expression { __String = "'CapFailTest22 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 2, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "2"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[22] = {
        __Title = CapFailTest23;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "23"; }
            TestName = __Expression { __String = "'CapFailTest23 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 3, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "3"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[23] = {
        __Title = CapFailTest24;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "24"; }
            TestName = __Expression { __String = "'CapFailTest24 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 4, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "4"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[24] = {
        __Title = CapFailTest25;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "25"; }
            TestName = __Expression { __String = "'CapFailTest25 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 5, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "5"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[25] = {
        __Title = CapFailTest26;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "26"; }
            TestName = __Expression { __String = "'CapFailTest26 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 6, PACK_BY_CYCLE, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "6"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[26] = {
        __Title = CapFailTest31;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "31"; }
            TestName = __Expression { __String = "'CapFailTest31 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 1, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[27] = {
        __Title = CapFailTest32;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "32"; }
            TestName = __Expression { __String = "'CapFailTest32 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 2, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "2"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[28] = {
        __Title = CapFailTest33;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "33"; }
            TestName = __Expression { __String = "'CapFailTest33 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 3, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "3"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[29] = {
        __Title = CapFailTest34;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "34"; }
            TestName = __Expression { __String = "'CapFailTest34 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 4, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "4"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[30] = {
        __Title = CapFailTest35;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "35"; }
            TestName = __Expression { __String = "'CapFailTest35 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 5, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "5"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[31] = {
        __Title = CapFailTest36;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "36"; }
            TestName = __Expression { __String = "'CapFailTest36 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 6, PACK_BY_PINS, 1, 5000)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "6"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "5000"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[32] = {
        __Title = CapFailTest41;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "41"; }
            TestName = __Expression { __String = "'CapFailTest41 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*0, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*0"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[33] = {
        __Title = CapFailTest42;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "42"; }
            TestName = __Expression { __String = "'CapFailTest42 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*1, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*1"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[34] = {
        __Title = CapFailTest43;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "43"; }
            TestName = __Expression { __String = "'CapFailTest44 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*2, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*2"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[35] = {
        __Title = CapFailTest44;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "44"; }
            TestName = __Expression { __String = "'CapFailTest44 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*3, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*3"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[36] = {
        __Title = CapFailTest45;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "45"; }
            TestName = __Expression { __String = "'CapFailTest45 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*4, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*4"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[37] = {
        __Title = CapFailTest46;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "46"; }
            TestName = __Expression { __String = "'CapFailTest46 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*5, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*5"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[38] = {
        __Title = CapFailTest47;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "47"; }
            TestName = __Expression { __String = "'CapFailTest47 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*6, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*6"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[39] = {
        __Title = CapFailTest48;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "48"; }
            TestName = __Expression { __String = "'CapFailTest48 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*7, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*7"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[40] = {
        __Title = CapFailTest49;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "49"; }
            TestName = __Expression { __String = "'CapFailTest49 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*8, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*8"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[41] = {
        __Title = CapFailTest50;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "50"; }
            TestName = __Expression { __String = "'CapFailTest50 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*9, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*9"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[42] = {
        __Title = CapFailTest51;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "51"; }
            TestName = __Expression { __String = "'CapFailTest51 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*10, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*10"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[43] = {
        __Title = CapFailTest52;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "52"; }
            TestName = __Expression { __String = "'CapFailTest52 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*11, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*11"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[44] = {
        __Title = CapFailTest53;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "53"; }
            TestName = __Expression { __String = "'CapFailTest53 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*12, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*12"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[45] = {
        __Title = CapFailTest54;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "54"; }
            TestName = __Expression { __String = "'CapFailTest54 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*13, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*13"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[46] = {
        __Title = CapFailTest55;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "55"; }
            TestName = __Expression { __String = "'CapFailTest55 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*14, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*14"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[47] = {
        __Title = CapFailTest56;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "56"; }
            TestName = __Expression { __String = "'CapFailTest56 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*15, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*15"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[48] = {
        __Title = CapFailTest57;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "57"; }
            TestName = __Expression { __String = "'CapFailTest57 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*16, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*16"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[49] = {
        __Title = CapFailTest58;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "58"; }
            TestName = __Expression { __String = "'CapFailTest58 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*17, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*17"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[50] = {
        __Title = CapFailTest59;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "59"; }
            TestName = __Expression { __String = "'CapFailTest59 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*18, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*18"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[51] = {
        __Title = CapFailTest60;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "60"; }
            TestName = __Expression { __String = "'CapFailTest60 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*19, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*19"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[52] = {
        __Title = CapFailTest61;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "61"; }
            TestName = __Expression { __String = "'CapFailTest61 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*20, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*20"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[53] = {
        __Title = CapFailTest62;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "62"; }
            TestName = __Expression { __String = "'CapFailTest62 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*21, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*21"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[54] = {
        __Title = CapFailTest63;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "63"; }
            TestName = __Expression { __String = "'CapFailTest63 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*22, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*22"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[55] = {
        __Title = CapFailTest64;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "64"; }
            TestName = __Expression { __String = "'CapFailTest64 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*23, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*23"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[56] = {
        __Title = CapFailTest65;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "65"; }
            TestName = __Expression { __String = "'CapFailTest65 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*24, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*24"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[57] = {
        __Title = CapFailTest66;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "66"; }
            TestName = __Expression { __String = "'CapFailTest66 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*25, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*25"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[58] = {
        __Title = CapFailTest67;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "67"; }
            TestName = __Expression { __String = "'CapFailTest67 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*26, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*26"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[59] = {
        __Title = CapFailTest68;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "68"; }
            TestName = __Expression { __String = "'CapFailTest68 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*27, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*27"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[60] = {
        __Title = CapFailTest69;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "69"; }
            TestName = __Expression { __String = "'CapFailTest69 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*28, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*28"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[61] = {
        __Title = CapFailTest70;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "70"; }
            TestName = __Expression { __String = "'CapFailTest70 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*29, 128*10)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
            MaxExec = __Expression { __String = "7"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "129+128*29"; }
            MaxFailsCycles = __Expression { __String = "128*10"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[62] = {
        __Title = FuncBurstBlock_Generic;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic_simple'"; }
        }
    }
    __Block[63] = {
        __Title = CapFailTest90;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "90"; }
            TestName = __Expression { __String = "'CapFailTest90 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM.LabelPassing'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[64] = {
        __Title = CapFailTest91;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "91"; }
            TestName = __Expression { __String = "'CapFailTest91 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM.LabelPassing'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[65] = {
        __Title = CapFailTest92;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "92"; }
            TestName = __Expression { __String = "'CapFailTest92 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_CYCLE, 1280, 256)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "142"; }
            MaxFailsCycles = __Expression { __String = "70"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[66] = {
        __Title = CapFailTest93;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "93"; }
            TestName = __Expression { __String = "'CapFailTest93 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_PINS, 1280, 256)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "142"; }
            MaxFailsCycles = __Expression { __String = "70"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[67] = {
        __Title = CapFailTest94;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "94"; }
            TestName = __Expression { __String = "'CapFailTest94 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 2, PACK_BY_CYCLE, 4609, 512)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic'"; }
            MaxExec = __Expression { __String = "2"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "3521"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
    __Block[68] = {
        __Title = CapFailTest95;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureFailContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureFails;
            TestNumber = __Expression { __String = "95"; }
            TestName = __Expression { __String = "'CapFailTest95 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 4, PACK_BY_PINS, ??, ??)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_Generic'"; }
            MaxExec = __Expression { __String = "4"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "3521"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureFailDebugPrint"; }
        }
    }
}
__Test Test_CapAll {
    __Mask[0] = DCMask;
    __Mask[1] = Mask1;
    __Entry[0] = MSDICaptureFail1;
    __Entry[1] = FuncLevels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = SetLevelsBlock;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = SetDigitalLevels;
            TestName = __Expression { __String = "'SetLevels'"; }
            Pins = __Expression { __String = "AllPins"; }
            Vil = __Expression { __String = "vil"; }
            Vih = __Expression { __String = "vih"; }
            Vol = __Expression { __String = "vol"; }
            Voh = __Expression { __String = "voh"; }
            Vref = __Expression { __String = "vref"; }
            Iol = __Expression { __String = "iol"; }
            Ioh = __Expression { __String = "ioh"; }
        }
    }
    __Block[1] = {
        __Title = FuncBurstBlock_CPM;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
        }
    }
    __Block[2] = {
        __Title = CapAllTest1;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "1"; }
            TestName = __Expression { __String = "'CapAllTest1 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[3] = {
        __Title = CapAllTest2;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "2"; }
            TestName = __Expression { __String = "'CapAllTest2 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[4] = {
        __Title = CapAllTest3;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "3"; }
            TestName = __Expression { __String = "'CapAllTest3 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[5] = {
        __Title = CapAllTest4;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "4"; }
            TestName = __Expression { __String = "'CapAllTest4 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[6] = {
        __Title = CapAllTest5;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "5"; }
            TestName = __Expression { __String = "'CapAllTest5 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_CPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[7] = {
        __Title = CapAllTest6;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "6"; }
            TestName = __Expression { __String = "'CapAllTest6 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[8] = {
        __Title = CapAllTest7;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "7"; }
            TestName = __Expression { __String = "'CapAllTest7 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[9] = {
        __Title = CapAllTest8;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "8"; }
            TestName = __Expression { __String = "'CapAllTest8 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[10] = {
        __Title = FuncBurstBlock_DPM;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = FuncBurst;
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
        }
    }
    __Block[11] = {
        __Title = CapAllTest11;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "11"; }
            TestName = __Expression { __String = "'CapAllTest11 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[12] = {
        __Title = CapAllTest12;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "12"; }
            TestName = __Expression { __String = "'CapAllTest12 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "AllCaptureFailPins1"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[13] = {
        __Title = CapAllTest13;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "13"; }
            TestName = __Expression { __String = "'CapAllTest13 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[14] = {
        __Title = CapAllTest14;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "14"; }
            TestName = __Expression { __String = "'CapAllTest14 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P00+P02+P04+P06+P16+P18+P20+P22"; }
            BurstName = __Expression { __String = "'MFailCapturePins1_DPM'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[15] = {
        __Title = CapAllTest15;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "15"; }
            TestName = __Expression { __String = "'CapAllTest15 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[16] = {
        __Title = CapAllTest16;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "16"; }
            TestName = __Expression { __String = "'CapAllTest16 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P01+P03+P05+P07+P17+P19+P21+P23"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[17] = {
        __Title = CapAllTest17;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "17"; }
            TestName = __Expression { __String = "'CapAllTest17 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_CYCLE"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
    __Block[18] = {
        __Title = CapAllTest18;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __ContinueOnFail = __Expression { __String = "CaptureAllContinueOnFail"; }
        __TestMethod {
            __Name = CheckCaptureAll;
            TestNumber = __Expression { __String = "18"; }
            TestName = __Expression { __String = "'CapAllTest18 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)'"; }
            Pins = __Expression { __String = "P04+P05+P17+P16+P23+P00"; }
            BurstName = __Expression { __String = "'MFailCapturePins1'"; }
            MaxExec = __Expression { __String = "1"; }
            PackMode = __Expression { __String = "DIGITAL_PACK_MODE:DIGITAL_PACK_BY_PINS"; }
            StartCycle = __Expression { __String = "1"; }
            MaxFailsCycles = __Expression { __String = "100"; }
            DebugPrint = __Expression { __String = "CaptureAllDebugPrint"; }
        }
    }
}
*/

__SubFlow DiagTestCapture_OnStart {
    __TestGroup Test_CapFail {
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
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup Test_CapAll {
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
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __Node Done_54 {
        __XCoord = (417,247);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Done;
    }
    __Node Fail_CapFail_108 {
        __XCoord = (87,248);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CapFail;
    }
    __Node Fail_CapAll_109 {
        __XCoord = (193,249);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CapAll;
    }
    __TestGroup TestGroup_Digital {
        __XCoord = (572,421);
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
        __TestID = "1000000";
        __Exec = __Test {
            __Mask[0] = Mask1;
            __Entry[0] = FuncLevels;
            __Entry[1] = MSDICaptureFail1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __StartNode = Test_CapFail;
    __PortConnections {
        Test_CapFail __Port[0] = TestGroup_Digital;
        Test_CapAll __Port[0] = Done_54;
        Test_CapAll __Port[1] = Fail_CapAll_109;
        TestGroup_Digital __Port[0] = Test_CapAll;
        TestGroup_Digital __Port[1] = Fail_CapFail_108;
    }
}
__Bin Fail_CapFail {
    __Number = 11;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_CapAll {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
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
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = DMDPatternSystemTestLIB.utso;
   __Path = "./";
}
