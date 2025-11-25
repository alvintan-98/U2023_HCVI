Unison:U1.0:S3.2; /* 5.7 */

__AdapterBoard OneToOne {
    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_32; __SlotChannel[3] = Slot1.DP_64; __SlotChannel[4] = Slot1.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_8; __SlotChannel[2] = Slot1.DP_40; __SlotChannel[3] = Slot1.DP_72; __SlotChannel[4] = Slot1.DP_8; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_16; __SlotChannel[2] = Slot1.DP_48; __SlotChannel[3] = Slot1.DP_80; __SlotChannel[4] = Slot1.DP_16; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_24; __SlotChannel[2] = Slot1.DP_56; __SlotChannel[3] = Slot1.DP_88; __SlotChannel[4] = Slot1.DP_24; }
	}
	__MaxSite = 4;
}
__PinType pwt_pt {
    __Type = DigitalPin;
    __Mux = __False;
}
__PinGroup Abus {
	__Group = __Expression { __String = "P00+P01"; }
}
__PinGroup Hbus {
	__Group = __Expression { __String = "P02+P03"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "P00+P01+P02+P03"; }
}
__OperatorVariable TPins {
    __Comment = "";
    __Expression = __Expression { __String = "AllPins"; }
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
        t_freq = "1MHz";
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

__Axis param_axis {
    __Title = "ParamAxisTest";
    __NumberSteps = __Expression { __String = "9"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "10MHz"; __Type = Hz; }
        __Stop = __Expression { __String = "1MHz"; __Type = Hz; }
        __SendTo "t_freq";
    }
}
__Axis rel_axis {
    __NumberSteps = __Expression { __String = "9"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "20ns"; __Type = s; }
        __Stop = __Expression { __String = "40ns"; __Type = s; }
        __SendTo "zt1";
    }
}
__Axis expr_axis {
    __NumberSteps = __Expression { __String = "10"; }
    __ExpressionVariance {
        __Function = __Expression { __String = "4V"; __Type = s; }
        __Start = __Expression { __String = "3V"; }
        __Stop = __Expression { __String = "5V"; }
        __SendTo "diag_levels.Voh.lv_norm";
    }
    __Comment = "My Comment";
}

__TestProg Check {
	__ParamCheck = 0;
	__AdapterBoard = OneToOne;
    __FunctionalFails = 5;
}
__Axis FuncAxis {
    __Comment = "FuncAxis comments";
    __Title = "FuncAxis title";
    __NumberSteps = __Expression { __String = "5"; }
    __ExpressionVariance {
        __Function = __Expression { __String = "selectx (#, 1.0V, 1.2V, 1.4V, 1.6V, 1.8V, 2.0V)"; __Mode = Output; }
        __SendTo "diag_levels.Voh.lv_norm";
    }
}
__Axis StartStopAxis {
    __NumberSteps = __Expression { __String = "5"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0"; }
        __Stop = __Expression { __String = "3"; }
        __SendTo "diag_levels.Voh.lv_norm";
    }
}
