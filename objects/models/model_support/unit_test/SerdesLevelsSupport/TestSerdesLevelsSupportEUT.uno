Unison:U1.0:S4.3;

__PinType null_pt {
    __Type = NullPin;
}
__PinType digital1 {
__Type = DigitalPin;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-300mV"; }
    }
}
__PinType digital2 {
__Type = DigitalPin;
    __Mux = __False;
    Max {
        Voh = __Expression { __String = "4.5V"; }
    }
}
__PinType serdesIn {
__Type = SerDesPin;
    __Direction = Input;
    __Mux = __False;
    Max {
        Vih = __Expression { __String = "1.1V"; }
        Vil = __Expression { __String = "0.1V"; }
        Vob = __Expression { __String = "2.0V"; }
    }
    Min {
        Vih = __Expression { __String = "0.7V"; }
        Vob = __Expression { __String = "1.5V"; }
    }
}
__PinType serdesOut {
__Type = SerDesPin;
    __Direction = Output;
    __Mux = __False;
    Max {
        Vod  = __Expression { __String = "0.6V"; }
        Vref = __Expression { __String = "0.5V"; }
    }
    Min {
        Vcom = __Expression { __String = "-0.05V"; }
        Vref = __Expression { __String = "0.4V"; }
    }
}

__AdapterBoard AdaptS2 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = digital1; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_12; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = digital1; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_13; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = digital2; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_14; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = digital2; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_15; }
	}
	__Pin { __Name = TxPin1P; __XCoord = (600,120); __Shape = 16; __PinType = serdesIn; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_8_P; }
	}
	__Pin { __Name = TxPin1N; __XCoord = (600,120); __Shape = 16; __PinType = serdesIn; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_8_N; }
	}
	__Pin { __Name = RxPin1P; __XCoord = (600,120); __Shape = 16; __PinType = serdesOut; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_P; __SlotChannel[2] = @Slot0.RX_8_P; }
	}
	__Pin { __Name = RxPin1N; __XCoord = (600,120); __Shape = 16; __PinType = serdesOut; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_1_N; __SlotChannel[2] = @Slot0.RX_8_N; }
	}
	__Pin { __Name = TxPin2P; __XCoord = (600,120); __Shape = 16; __PinType = serdesIn; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot0.TX_3_P; }
	}
	__Pin { __Name = TxPin2N; __XCoord = (600,120); __Shape = 16; __PinType = serdesIn; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot0.TX_3_N; }
	}
	__Pin { __Name = RxPin2P; __XCoord = (600,120); __Shape = 16; __PinType = serdesOut; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_2_P; __SlotChannel[2] = @Slot0.RX_3_P; }
	}
	__Pin { __Name = RxPin2N; __XCoord = (600,120); __Shape = 16; __PinType = serdesOut; 
		__Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = @Slot0.RX_2_N; __SlotChannel[2] = @Slot0.RX_3_N; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup Digital1 {
    __Group = __Expression { __String = " P00+P01"; }
}
__PinGroup Digital2 {
    __Group = __Expression { __String = " P02+P03"; }
}
__PinGroup HSIOIn {
    __Group = __Expression { __String = " TxPin1P+TxPin1N+TxPin2P+TxPin2N"; }
}
__PinGroup HSIOOut {
    __Group = __Expression { __String = " RxPin1P+RxPin1N+RxPin2P+RxPin2N"; }
}
__PinGroup AllPins {
    __Group = __Expression { __String = " Digital1+Digital2"; }
}
__OperatorVariable TPins {
    __Comment = "";
    __Expression = __Expression { __String = "AllPins"; }
    __UserMode = Production;
}
__OperatorVariable DoFoc {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__Spec time_specs {
    __Category Fmt_10MHz {
        t_freq = "10MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        off_time = "ticks";
        anrz_on = "ticks";
        zt1 = "ticks";
        zt2 = "ticks * 7";
        zt5 = "ticks * 3";
        st1 = "ticks * 3";
        st2 = "ticks * 5";
        st3 = "ticks";
        st5 = "ticks * 4";
        nt1 = "ticks";
        nt2 = "ticks";
        nt5 = "ticks * 8";
        mt1 = "ticks * 2";
        mt2 = "ticks * 2";
        mt5 = "ticks";
        cdel = "ticks / 2";
        swid = "ticks * 1.25";
        dwid = "ticks * 0.625";
        cwid = "ticks * 2.5";
        pwid = "ticks * 5";
    }
    __Category Fmt_1Mhz {
        t_freq = "2MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        off_time = "ticks";
        anrz_on = "ticks";
        zt1 = "ticks";
        zt2 = "ticks * 7";
        zt5 = "ticks * 3";
        st1 = "ticks * 3";
        st2 = "ticks * 5";
        st3 = "ticks";
        st5 = "ticks * 4";
        nt1 = "ticks";
        nt2 = "ticks";
        nt5 = "ticks * 8";
        mt1 = "ticks * 2";
        mt2 = "ticks * 2";
        mt5 = "ticks";
        cdel = "ticks / 2";
        swid = "ticks * 1.25";
        dwid = "ticks * 0.625";
        cwid = "ticks * 2.5";
        pwid = "ticks * 5";
    }
    __ParamGlobals {
            t_freq { __Type = Hz; }
            ticks { __Type = s; }
            std_per { __Type = s; }
            off_time { __Type = s; }
            anrz_on { __Type = s; }
            zt1 { __Type = s; }
            zt2 { __Type = s; }
            zt5 { __Type = s; }
            st1 { __Type = s; }
            st2 { __Type = s; }
            st3 { __Type = s; }
            st5 { __Type = s; }
            nt1 { __Type = s; }
            nt2 { __Type = s; }
            nt5 { __Type = s; }
            mt1 { __Type = s; }
            mt2 { __Type = s; }
            mt5 { __Type = s; }
            cdel { __Type = s; }
            swid { __Type = s; }
            dwid { __Type = s; }
            cwid { __Type = s; }
            pwid { __Type = s; }
    }
}
__Mask Mask1 {
    t_freq = Typ;
    ticks = Typ;
    std_per = Typ;
    off_time = Typ;
    anrz_on = Typ;
    zt1 = Typ;
    zt2 = Typ;
    zt5 = Typ;
    st1 = Typ;
    st2 = Typ;
    st3 = Typ;
    st5 = Typ;
    nt1 = Typ;
    nt2 = Typ;
    nt5 = Typ;
    mt1 = Typ;
    mt2 = Typ;
    mt5 = Typ;
    cdel = Typ;
    swid = Typ;
    dwid = Typ;
    cwid = Typ;
    pwid = Typ;
}
__Levels diag_levels {
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Title = lv_dig;
        __Group = __Expression { __String = "AllDigital"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "3V"; }
        Vol = __Expression { __String = "1.2V"; }
        Voh = __Expression { __String = "1.8V"; }
        Iol = __Expression { __String = "2mA"; }
        Ioh = __Expression { __String = "-2mA"; }
        Vref = __Expression { __String = "1.5V"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Title = lv_pwr;
        __Group = __Expression { __String = "AllPWR"; }
        __ForceValue = __Expression { __String = "1V"; }
        Delay = __Expression { __String = "1mS"; }
    }
    __Column[2] {
        __LevelsColumnType = __VIType;
        __Title = lviref;
        __Group = __Expression { __String = "DCR1"; }
        __ForceValue = __Expression { __String = "100uA"; }
        Delay = __Expression { __String = "500uS"; }
    }
    __Column[3] {
        __LevelsColumnType = __VIType;
        __Title = lvvref;
        __ForceValue = __Expression { __String = "500mV"; }
        Delay = __Expression { __String = "800us"; }
    }
}
__Flow DiagFlow {
    OnStart = DiagFlow_OnStart;
    OnReset = evDefaultReset;
    OnInitFlow = DiagFlow_OnInitFlow;
    UsrCal = CalFlow;
    __LoopNotify = __False;
}
__SubFlow DiagFlow_OnStart {
    __Node DiagFlow_OnStart_0_0 {
        __XCoord = (121,39);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "1";
        __PortSelect = "0";
    }
    __Node DiagFlow_OnStart_0_1 {
        __XCoord = (121,160);
        __Port[0] {
            __PortPosition = 260;
        }
        __Port[1] {
            __PortPosition = 104;
        }
        __Port[2] {
            __PortPosition = 78;
        }
        __InputPosition = 0;
        __TestID = "9";
        __Exec = SubF_10MHz_OnStart;
    }
    __Node DiagFlow_OnStart_0_2 {
        __XCoord = (107,332);
        __InputPosition = 0;
        __TestID = "11";
        __Exec = Pass_10MHz;
    }
    __Node DiagFlow_OnStart_0_4 {
        __XCoord = (361,280);
        __InputPosition = 0;
        __TestID = "24";
        __Exec = Pass_1MHz;
    }
    __Node DiagFlow_OnStart_0_5 {
        __XCoord = (432,130);
        __InputPosition = 0;
        __TestID = "25";
        __Exec = Fail_Pat1;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = DiagFlow_OnStart_0_0;
    __PortConnections {
        DiagFlow_OnStart_0_0 __Port[0] = DiagFlow_OnStart_0_1;
        DiagFlow_OnStart_0_1 __Port[0] = DiagFlow_OnStart_0_2;
        DiagFlow_OnStart_0_1 __Port[1] = DiagFlow_OnStart_0_4;
        DiagFlow_OnStart_0_1 __Port[2] = DiagFlow_OnStart_0_5;
    }
}
__SubFlow SubF_10MHz_OnStart {
    __Node SubF_10MHz_OnStart_0_1 {
        __XCoord = (102,68);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __TestID = "13";
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_2 {
        __XCoord = (400,73);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __TestID = "8";
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_3 {
        __XCoord = (250,76);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __TestID = "9";
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_4 {
        __XCoord = (559,73);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __TestID = "10";
        __PortSelect = "0";
    }
    __Node SubF_10MHz_OnStart_0_5 {
        __XCoord = (733,88);
        __InputPosition = 0;
        __TestID = "8";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_10MHz_OnStart_0_6 {
        __XCoord = (730,274);
        __InputPosition = 0;
        __TestID = "9";
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node FlowNode_57 {
        __XCoord = (102,240);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "1000000";
        __PortSelect = "";
    }
    __Node FlowNode_58 {
        __XCoord = (141,438);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "";
        __PortNumber = 2;
    }
    __Node FlowNode_59 {
        __XCoord = (241,245);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "2000000";
        __PortSelect = "";
    }
    __Node FlowNode_60 {
        __XCoord = (402,252);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "3000000";
        __PortSelect = "";
    }
    __Node FlowNode_61 {
        __XCoord = (562,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "4000000";
        __PortSelect = "";
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = SubF_10MHz_OnStart_0_1;
    __PortConnections {
        SubF_10MHz_OnStart_0_1 __Port[0] = SubF_10MHz_OnStart_0_3;
        SubF_10MHz_OnStart_0_1 __Port[1] = FlowNode_57;
        SubF_10MHz_OnStart_0_2 __Port[0] = SubF_10MHz_OnStart_0_4;
        SubF_10MHz_OnStart_0_2 __Port[1] = FlowNode_60;
        SubF_10MHz_OnStart_0_3 __Port[0] = SubF_10MHz_OnStart_0_2;
        SubF_10MHz_OnStart_0_3 __Port[1] = FlowNode_59;
        SubF_10MHz_OnStart_0_4 __Port[0] = SubF_10MHz_OnStart_0_5;
        SubF_10MHz_OnStart_0_4 __Port[1] = FlowNode_61;
        FlowNode_57 __Port[0] = FlowNode_59;
        FlowNode_57 __Port[1] = FlowNode_58;
        FlowNode_59 __Port[0] = FlowNode_60;
        FlowNode_59 __Port[1] = FlowNode_58;
        FlowNode_60 __Port[0] = FlowNode_61;
        FlowNode_60 __Port[1] = FlowNode_58;
        FlowNode_61 __Port[0] = SubF_10MHz_OnStart_0_6;
        FlowNode_61 __Port[1] = FlowNode_58;
    }
}
__Calibration FC1 {
}
__Bin Pass_10MHz {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow SubF_1MHz_OnStart {
    __Node SubF_1MHz_OnStart_0_0 {
        __XCoord = (154,26);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "13";
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_1 {
        __XCoord = (118,140);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __Port[3] {
            __PortPosition = 220;
        }
        __Port[4] {
            __PortPosition = 240;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "15";
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_2 {
        __XCoord = (315,165);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "10";
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_3 {
        __XCoord = (600,160);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __Port[2] {
            __PortPosition = 200;
        }
        __InputPosition = 0;
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; }
        }
        __TestID = "11";
        __PortSelect = "0";
    }
    __Node SubF_1MHz_OnStart_0_4 {
        __XCoord = (720,160);
        __InputPosition = 0;
        __TestID = "17";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node SubF_1MHz_OnStart_0_5 {
        __XCoord = (601,280);
        __InputPosition = 0;
        __TestID = "18";
        __PortSelect = "0";
        __PortNumber = 5;
    }
    __Node SubF_1MHz_OnStart_0_6 {
        __XCoord = (359,40);
        __InputPosition = 0;
        __TestID = "19";
        __PortSelect = "0";
        __PortNumber = 6;
    }
    __Node SubF_1MHz_OnStart_0_7 {
        __XCoord = (400,277);
        __InputPosition = 0;
        __TestID = "20";
        __PortSelect = "0";
        __PortNumber = 4;
    }
    __Node SubF_1MHz_OnStart_0_8 {
        __XCoord = (40,276);
        __InputPosition = 0;
        __TestID = "21";
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __Node SubF_1MHz_OnStart_0_9 {
        __XCoord = (160,278);
        __InputPosition = 0;
        __TestID = "22";
        __PortSelect = "0";
        __PortNumber = 2;
    }
    __Node SubF_1MHz_OnStart_0_10 {
        __XCoord = (280,279);
        __InputPosition = 0;
        __TestID = "23";
        __PortSelect = "0";
        __PortNumber = 3;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = SubF_1MHz_OnStart_0_0;
    __PortConnections {
        SubF_1MHz_OnStart_0_0 __Port[0] = SubF_1MHz_OnStart_0_1;
        SubF_1MHz_OnStart_0_1 __Port[0] = SubF_1MHz_OnStart_0_2;
        SubF_1MHz_OnStart_0_1 __Port[1] = SubF_1MHz_OnStart_0_8;
        SubF_1MHz_OnStart_0_1 __Port[2] = SubF_1MHz_OnStart_0_9;
        SubF_1MHz_OnStart_0_1 __Port[3] = SubF_1MHz_OnStart_0_10;
        SubF_1MHz_OnStart_0_1 __Port[4] = SubF_1MHz_OnStart_0_6;
        SubF_1MHz_OnStart_0_2 __Port[0] = SubF_1MHz_OnStart_0_3;
        SubF_1MHz_OnStart_0_2 __Port[1] = SubF_1MHz_OnStart_0_7;
        SubF_1MHz_OnStart_0_2 __Port[2] = SubF_1MHz_OnStart_0_6;
        SubF_1MHz_OnStart_0_3 __Port[0] = SubF_1MHz_OnStart_0_4;
        SubF_1MHz_OnStart_0_3 __Port[1] = SubF_1MHz_OnStart_0_5;
        SubF_1MHz_OnStart_0_3 __Port[2] = SubF_1MHz_OnStart_0_6;
    }
}
__Bin Pass_1MHz {
    __Number = 2;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Pat1 {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Pat2 {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Auto {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Mux {
    __Number = 6;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Clk {
    __Number = 7;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin ParamFail {
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__SubFlow evDefaultReset {
    __Node evResetBin_67 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __Exec = evResetBin;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = evResetBin_67;
}
__Bin evResetBin {
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow DiagFlow_OnInitFlow {
    __Node DiagFlow_OnInitFlow_0_11 {
        __XCoord = (43,47);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "31";
        __PortSelect = "0";
    }
    __Node DiagFlow_OnInitFlow_0_12 {
        __XCoord = (234,56);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6";
        __PortSelect = "0";
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = DiagFlow_OnInitFlow_0_11;
    __PortConnections {
        DiagFlow_OnInitFlow_0_11 __Port[0] = DiagFlow_OnInitFlow_0_12;
    }
}
__SubFlow CalFlow {
    __NameFormat = "{Exec}_{GCounter}";
}
__Flow SubF_10MHz {
    OnStart = SubF_10MHz_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__Flow SubF_1MHz {
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__WaveformCapture capPat1 {
  __Start "1";
  __Stop "12";
  __Pins "A00" {
    __Enable __True;
    __DriveEnable __True;
  }
  __Pins "A00" {
    __Enable __True;
    __ResponseEnable __True;
  }
}
__BinMap FailsTest_BM {
    __Bin Pass_10MHz = 1;
    __Bin Pass_1MHz = 2;
    __Bin Fail_Pat1 = 3;
    __Bin Fail_Pat2 = 4;
    __Bin Fail_Auto = 5;
    __Bin Fail_Mux = 6;
    __Bin Fail_Clk = 7;
    __Bin ParamFail = 8;
    __Bin evResetBin = 0;
}
__TestProg FailsTest {
    __ParamCheck = 1;
    __AdapterBoard = AdaptS2;
}
__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__ExternalRef {
    __Type = __UnitTestLibrary;
    __Cache = TestSerdesLevelsSupportLIB.utso;
    __Path = "./";
}
