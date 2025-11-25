Unison:SyntaxRevision6.310000;

__ExternalRef {
   __File = "tc_device.uno";
}
__ExternalRef {
   __File = "tc_waveform.uno";
}


__Spec ACSpec {
    __Category Fmt_10MHz {
        t_freq = "10MHz";
        ticks = "1 / (t_freq * 10)";
        W0_ticks = "ticks * 1";
        W0_per = "W0_ticks * 10";
        W0_zt1 = "W0_ticks * 1";
        W0_zt2 = "W0_ticks * 2";
        W0_zt5 = "W0_ticks * 5";
        W0_zt8 = "W0_ticks * 8";
        W0_zt9 = "W0_ticks * 9";
        W0_ot1 = "W0_ticks * 1";
        W0_ot2 = "W0_ticks * 2";
        W0_ot5 = "W0_ticks * 5";
        W0_ot8 = "W0_ticks * 7";
        W0_ot9 = "W0_ticks * 9";
        W0_st2 = "W0_ticks * 2";
        W0_st3 = "W0_ticks * 3";
        W0_st5 = "W0_ticks * 5";
        W0_st7 = "W0_ticks * 7";
        W0_st8 = "W0_ticks * 8";
        W0_nt1 = "W0_ticks * 1";
        W0_nt2 = "W0_ticks * 2";
        W0_nt6 = "W0_ticks * 6";
        W0_nt9 = "W0_ticks * 9";
        W0_mt1 = "W0_ticks * 1";
        W0_mt5 = "W0_ticks * 5";
        W0_mt9 = "W0_ticks * 9";
        W0_vt5 = "W0_ticks * 5";
        W0_dt1 = "W0_ticks * 1";
        W0_dt2 = "W0_ticks * 2";
        W0_dt6 = "W0_ticks * 6";
        W0_dt9 = "W0_ticks * 9";
        W0_ct1 = "W0_ticks * 1";
        W0_ct5 = "W0_ticks * 5";
        W0_ct9 = "W0_ticks * 9";
        W0_t00 = "W0_per * 0";
        W0_t10 = "W0_per * 0.1";
        W0_t20 = "W0_per * 0.2";
        W0_t30 = "W0_per * 0.3";
        W0_t40 = "W0_per * 0.4";
        W0_t50 = "W0_per * 0.5";
        W0_t60 = "W0_per * 0.6";
        W0_t70 = "W0_per * 0.7";
        W0_t80 = "W0_per * 0.8";
        W0_t90 = "W0_per * 0.9";
        W1_ticks = "ticks * 2";
        W1_per = "W1_ticks * 10";
        W1_zt1 = "W1_ticks * 1";
        W1_zt2 = "W1_ticks * 2";
        W1_zt5 = "W1_ticks * 5";
        W1_zt8 = "W1_ticks * 8";
        W1_zt9 = "W1_ticks * 9";
        W1_ot1 = "W1_ticks * 1";
        W1_ot2 = "W1_ticks * 2";
        W1_ot5 = "W1_ticks * 5";
        W1_ot8 = "W1_ticks * 7";
        W1_ot9 = "W1_ticks * 9";
        W1_st2 = "W1_ticks * 2";
        W1_st3 = "W1_ticks * 3";
        W1_st5 = "W1_ticks * 5";
        W1_st7 = "W1_ticks * 7";
        W1_st8 = "W1_ticks * 8";
        W1_nt1 = "W1_ticks * 1";
        W1_nt2 = "W1_ticks * 2";
        W1_nt6 = "W1_ticks * 6";
        W1_nt9 = "W1_ticks * 9";
        W1_mt1 = "W1_ticks * 1";
        W1_mt5 = "W1_ticks * 5";
        W1_mt9 = "W1_ticks * 9";
        W1_vt5 = "W1_ticks * 5";
        W1_dt1 = "W1_ticks * 1";
        W1_dt2 = "W1_ticks * 2";
        W1_dt6 = "W1_ticks * 6";
        W1_dt9 = "W1_ticks * 9";
        W1_ct1 = "W1_ticks * 1";
        W1_ct5 = "W1_ticks * 5";
        W1_ct9 = "W1_ticks * 9";
        W1_t00 = "W1_per * 0";
        W1_t10 = "W1_per * 0.1";
        W1_t20 = "W1_per * 0.2";
        W1_t30 = "W1_per * 0.3";
        W1_t40 = "W1_per * 0.4";
        W1_t50 = "W1_per * 0.5";
        W1_t60 = "W1_per * 0.6";
        W1_t70 = "W1_per * 0.7";
        W1_t80 = "W1_per * 0.8";
        W1_t90 = "W1_per * 0.9";
    }
    __Category Fmt_2MHz {
        __Inherit Fmt_10MHz;
        t_freq = "2MHz";
    }
    __ParamGlobals {
            t_freq { __Type = Hz; }
            ticks { __Type = s; }
            W0_ticks { __Type = s; }
            W0_per { __Type = s; }
            W0_zt1 { __Type = s; }
            W0_zt2 { __Type = s; }
            W0_zt5 { __Type = s; }
            W0_zt8 { __Type = s; }
            W0_zt9 { __Type = s; }
            W0_ot1 { __Type = s; }
            W0_ot2 { __Type = s; }
            W0_ot5 { __Type = s; }
            W0_ot8 { __Type = s; }
            W0_ot9 { __Type = s; }
            W0_st2 { __Type = s; }
            W0_st3 { __Type = s; }
            W0_st5 { __Type = s; }
            W0_st7 { __Type = s; }
            W0_st8 { __Type = s; }
            W0_nt1 { __Type = s; }
            W0_nt2 { __Type = s; }
            W0_nt6 { __Type = s; }
            W0_nt9 { __Type = s; }
            W0_mt1 { __Type = s; }
            W0_mt5 { __Type = s; }
            W0_mt9 { __Type = s; }
            W0_vt5 { __Type = s; }
            W0_dt1 { __Type = s; }
            W0_dt2 { __Type = s; }
            W0_dt6 { __Type = s; }
            W0_dt9 { __Type = s; }
            W0_ct1 { __Type = s; }
            W0_ct5 { __Type = s; }
            W0_ct9 { __Type = s; }
            W0_t00 { __Type = s; }
            W0_t10 { __Type = s; }
            W0_t20 { __Type = s; }
            W0_t30 { __Type = s; }
            W0_t40 { __Type = s; }
            W0_t50 { __Type = s; }
            W0_t60 { __Type = s; }
            W0_t70 { __Type = s; }
            W0_t80 { __Type = s; }
            W0_t90 { __Type = s; }
            W1_ticks { __Type = s; }
            W1_per { __Type = s; }
            W1_zt1 { __Type = s; }
            W1_zt2 { __Type = s; }
            W1_zt5 { __Type = s; }
            W1_zt8 { __Type = s; }
            W1_zt9 { __Type = s; }
            W1_ot1 { __Type = s; }
            W1_ot2 { __Type = s; }
            W1_ot5 { __Type = s; }
            W1_ot8 { __Type = s; }
            W1_ot9 { __Type = s; }
            W1_st2 { __Type = s; }
            W1_st3 { __Type = s; }
            W1_st5 { __Type = s; }
            W1_st7 { __Type = s; }
            W1_st8 { __Type = s; }
            W1_nt1 { __Type = s; }
            W1_nt2 { __Type = s; }
            W1_nt6 { __Type = s; }
            W1_nt9 { __Type = s; }
            W1_mt1 { __Type = s; }
            W1_mt5 { __Type = s; }
            W1_mt9 { __Type = s; }
            W1_vt5 { __Type = s; }
            W1_dt1 { __Type = s; }
            W1_dt2 { __Type = s; }
            W1_dt6 { __Type = s; }
            W1_dt9 { __Type = s; }
            W1_ct1 { __Type = s; }
            W1_ct5 { __Type = s; }
            W1_ct9 { __Type = s; }
            W1_t00 { __Type = s; }
            W1_t10 { __Type = s; }
            W1_t20 { __Type = s; }
            W1_t30 { __Type = s; }
            W1_t40 { __Type = s; }
            W1_t50 { __Type = s; }
            W1_t60 { __Type = s; }
            W1_t70 { __Type = s; }
            W1_t80 { __Type = s; }
            W1_t90 { __Type = s; }
    }
}
__Mask ACMask {
    t_freq = Typ;
    ticks = Typ;
    W0_ticks = Typ;
    W0_per = Typ;
    W0_zt1 = Typ;
    W0_zt2 = Typ;
    W0_zt5 = Typ;
    W0_zt8 = Typ;
    W0_zt9 = Typ;
    W0_ot1 = Typ;
    W0_ot2 = Typ;
    W0_ot5 = Typ;
    W0_ot8 = Typ;
    W0_ot9 = Typ;
    W0_st2 = Typ;
    W0_st3 = Typ;
    W0_st5 = Typ;
    W0_st7 = Typ;
    W0_st8 = Typ;
    W0_nt1 = Typ;
    W0_nt2 = Typ;
    W0_nt6 = Typ;
    W0_nt9 = Typ;
    W0_mt1 = Typ;
    W0_mt5 = Typ;
    W0_mt9 = Typ;
    W0_vt5 = Typ;
    W0_dt1 = Typ;
    W0_dt2 = Typ;
    W0_dt6 = Typ;
    W0_dt9 = Typ;
    W0_ct1 = Typ;
    W0_ct5 = Typ;
    W0_ct9 = Typ;
    W0_t00 = Typ;
    W0_t10 = Typ;
    W0_t20 = Typ;
    W0_t30 = Typ;
    W0_t40 = Typ;
    W0_t50 = Typ;
    W0_t60 = Typ;
    W0_t70 = Typ;
    W0_t80 = Typ;
    W0_t90 = Typ;
    W1_ticks = Typ;
    W1_per = Typ;
    W1_zt1 = Typ;
    W1_zt2 = Typ;
    W1_zt5 = Typ;
    W1_zt8 = Typ;
    W1_zt9 = Typ;
    W1_ot1 = Typ;
    W1_ot2 = Typ;
    W1_ot5 = Typ;
    W1_ot8 = Typ;
    W1_ot9 = Typ;
    W1_st2 = Typ;
    W1_st3 = Typ;
    W1_st5 = Typ;
    W1_st7 = Typ;
    W1_st8 = Typ;
    W1_nt1 = Typ;
    W1_nt2 = Typ;
    W1_nt6 = Typ;
    W1_nt9 = Typ;
    W1_mt1 = Typ;
    W1_mt5 = Typ;
    W1_mt9 = Typ;
    W1_vt5 = Typ;
    W1_dt1 = Typ;
    W1_dt2 = Typ;
    W1_dt6 = Typ;
    W1_dt9 = Typ;
    W1_ct1 = Typ;
    W1_ct5 = Typ;
    W1_ct9 = Typ;
    W1_t00 = Typ;
    W1_t10 = Typ;
    W1_t20 = Typ;
    W1_t30 = Typ;
    W1_t40 = Typ;
    W1_t50 = Typ;
    W1_t60 = Typ;
    W1_t70 = Typ;
    W1_t80 = Typ;
    W1_t90 = Typ;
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
    	Vol = __Expression { __String = "if(ForceFail,-200mV,vol)"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}

__PatternSetup MPSA {
    __Namespace = "MSDI";
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_Formats = __Expression { __String = "AllIns"; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllOuts"; }
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MPatA {
            __File = "MPatA_UD";
        }
        __Row MPatB {
            __File = "MPatB_UD";
            __Path = ".";
            __CachePath = ".";
        }
        __Row MPatC {
            __File = "MPatC_UD";
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "X";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row TS01 {
            MSDI_TS01;
        }
    }
}

__PatternSetup MPSB {
    __Namespace = "MSDI";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Inherit MPSA.MPatC;
        __Row MPatD {
            __File = "MPatD_UD";
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "X";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row TS01 {
            MSDI_TS01;
        }
    }
}



__Flow PWTFlow {
    OnStart = PWTFlow_OnStart;
}
__SubFlow PWTFlow_OnStart {
    __Node PWTFlow_OnStart_0_2 {
        __XCoord = (880,160);
        __InputPosition = 353;
        __TestID = "11";
        __Exec = TestPass;
    }
    __TestGroup Simple_Tests1 {
        __XCoord = (437,59);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 277;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Fmt_10MHz"; __Type = INTEGER; }
            DCSpec = __Expression { __String = "DCSpec.DCCat1"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __Exec = __Test {
            __Mask[0] = ACMask;
            __Mask[1] = DCMask;
            __Entry[0] = MPSA;
            __Entry[1] = FuncLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = FuncTest_VBurstA;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "TPins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "0"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup Simple_Tests2 {
        __XCoord = (437,59);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 277;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Fmt_10MHz"; __Type = INTEGER; }
            DCSpec = __Expression { __String = "DCSpec.DCCat1"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __Exec = __Test {
            __Mask[0] = ACMask;
            __Mask[1] = DCMask;
            __Entry[0] = MPSB;
            __Entry[1] = FuncLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = FuncTest_VBurstA;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "TPins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "0"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
}

