Unison:U1.0:S4.3;

__ExternalRef {
    __File = "tc_device.uno";
}
__ExternalRef {
    __File = "tc_waveform.uno";
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = WFCompilerSupportEutLib.utso;
   __Path = "./";
}
__Flow PWTFlow {
    OnStart = PWTFlow_OnStart;
    OnReset = evDefaultReset;
    OnInitFlow = PWTFlow_OnInitFlow;
    UsrCal = CalFlow;
    __LoopNotify = __False;
}
__SubFlow PWTFlow_OnStart {
    __Node PWTFlow_OnStart_0_0 {
        __XCoord = (732,175);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "1";
        __PortSelect = "0";
        __Exec = Pass_Test;
    }
    __Node Test1_high {
        __XCoord = (105,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = Pass_Test;
    }
    __Node Test1_low {
        __XCoord = (244,51);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
         __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_1MHz"; }
        }
        __InputPosition = 0;
        __TestID = "2000000";
        __Exec = Pass_Test;
    }
    __Node Test1_Misc1 {
        __XCoord = (105,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = Pass_Test;
    }
    __Node Test1_Misc2 {
        __XCoord = (105,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __InputPosition = 0;
        __TestID = "4000000";
        __Exec = Pass_Test;
    }
    __Node Test1_Misc3 {
        __XCoord = (105,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __SpecPairs {
            time_specs = __Expression { __String = "time_specs.Fmt_10MHz"; }
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = Pass_Test;
    }

    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = Test1_high;
    __PortConnections {
        Test1_high __Port[0] = Test1_low;
        Test1_high __Port[1] = Test1_low;
        Test1_low __Port[0] = Test1_Misc1;
        Test1_low __Port[1] = Test1_Misc1;
        Test1_Misc1 __Port[0] = Test1_Misc2;
        Test1_Misc1 __Port[1] = Test1_Misc2;
        Test1_Misc2 __Port[0] = Test1_Misc3;
        Test1_Misc2 __Port[1] = Test1_Misc3;
        Test1_Misc3 __Port[0] = PWTFlow_OnStart_0_0;
        Test1_Misc3 __Port[1] = PWTFlow_OnStart_0_0;
    }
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
        nt6 = "nt5 + (ticks * 2)";
        mt1 = "ticks * 2";
        mt2 = "ticks * 2";
        mt5 = "ticks";
        ot1 = "ticks";
        ot2 = "ticks * 7";
        ot5 = "ticks * 3";
        cdel = "ticks / 2";
        swid = "ticks * 1.25";
        dwid = "ticks * 0.625";
        cwid = "ticks * 2.5";
        pwid = "ticks * 5";
        std_t00 = "std_per * 0";
        std_t01 = "std_per * 0.01";
        std_t02 = "std_per * 0.02";
        std_t03 = "std_per * 0.03";
        std_t09 = "std_per * 0.09";
        std_t10 = "std_per * 0.10";
        std_t11 = "std_per * 0.11";
        std_t20 = "std_per * 0.2";
        std_t30 = "std_per * 0.3";
        std_t40 = "std_per *0.4";
        std_t45 = "std_per * 0.45";
        std_t50 = "std_per *0.5";
        std_t60 = "std_per * 0.6";
        std_t70 = "std_per * 0.7";
        std_t80 = "std_per * 0.8";
        std_t90 = "std_per * 0.9";
        std_t95 = "std_per * 0.95";
        std_t96 = "std_per * 0.96";
        std_t97 = "std_per * 0.97";
        std_t98 = "std_per * 0.98";
        std_t99 = "std_per * 0.99";
        std_t100 = "std_per * 1.0";
        std_t120 = "std_per * 1.2";
        std_t140 = "std_per * 1.4";
        std_t160 = "std_per * 1.6";
        std_t180 = "std_per * 1.8";
        std_t200 = "std_per * 2.0";
        nrz_t30 = "std_per * 0.3";
        nrz_t60 = "std_per * 0.6";
        rz_t30 = "std_per * 0.3";
        ro_t30 = "std_per * 0.3";
        rc_t30 = "std_per * 0.3";
        man_t30 = "std_per * 0.3";
        pbc_t30 = "std_per * 0.3";
        pbo_t30 = "std_per * 0.3";
        pbz_t30 = "std_per * 0.3";
        e_t70 = "std_per * 0.7";
        nrzl_t30 = "std_per * 0.3";
        nrzh_t30 = "std_per * 0.3";
        rzl_t30 = "std_per * 0.3";
        rzh_t30 = "std_per * 0.3";
        rol_t30 = "std_per * 0.3";
        roh_t30 = "std_per * 0.3";
        rcl_t30 = "std_per * 0.3";
        rch_t30 = "std_per * 0.3";
        manl_t70 = "std_per * 0.7";
        manh_t70 = "std_per * 0.7";
        pbcl_t70 = "std_per * 0.7";
        pbch_t70 = "std_per * 0.7";
        pbol_t70 = "std_per * 0.7";
        pboh_t70 = "std_per * 0.7";
        pbzl_t70 = "std_per * 0.7";
        pbzh_t70 = "std_per * 0.7";
        sbcl_t40 = "std_per * 0.4";
        sbch_t40 = "std_per * 0.4";
        sbol_t40 = "std_per * 0.4";
        sboh_t40 = "std_per * 0.4";
        sbzl_t40 = "std_per * 0.4";
        sbzh_t40 = "std_per * 0.4";
        nrz2l_t30 = "std_per * 0.3";
        nrz2h_t30 = "std_per * 0.3";
        rz2l_t20 = "std_per * 0.2";
        rz2h_t20 = "std_per * 0.2";
        ro2l_t20 = "std_per * 0.2";
        ro2h_t20 = "std_per * 0.2";
        rc2l_t20 = "std_per * 0.2";
        rc2h_t20 = "std_per * 0.2";
        pbc2l_t40 = "std_per * 0.4";
        pbc2h_t40 = "std_per * 0.4";
        nrz3l_t20 = "std_per * 0.2";
        nrz3h_t20 = "std_per * 0.2";
        clkl_t20 = "std_per * 0.2";
        clkh_t20 = "std_per * 0.2";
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
        nt6 = "nt5 + (ticks * 2)";
        mt1 = "ticks * 2";
        mt2 = "ticks * 2";
        mt5 = "ticks";
        ot1 = "ticks";
        ot2 = "ticks * 7";
        ot5 = "ticks * 3";
        cdel = "ticks / 2";
        swid = "ticks * 1.25";
        dwid = "ticks * 0.625";
        cwid = "ticks * 2.5";
        pwid = "ticks * 5";
        std_t00 = "std_per * 0";
        std_t01 = "std_per * 0.01";
        std_t02 = "std_per * 0.02";
        std_t03 = "std_per * 0.03";
        std_t09 = "std_per * 0.09";
        std_t10 = "std_per * 0.10";
        std_t20 = "std_per * 0.2";
        std_t30 = "std_per * 0.3";
        std_t40 = "std_per *0.4";
        std_t45 = "std_per * 0.45";
        std_t50 = "std_per *0.5";
        std_t60 = "std_per * 0.6";
        std_t70 = "std_per * 0.7";
        std_t80 = "std_per * 0.8";
        std_t90 = "std_per * 0.9";
        std_t95 = "std_per * 0.95";
        std_t96 = "std_per * 0.96";
        std_t97 = "std_per * 0.97";
        std_t98 = "std_per * 0.98";
        std_t99 = "std_per * 0.99";
        std_t100 = "std_per * 1.0";
        std_t120 = "std_per * 1.2";
        std_t140 = "std_per * 1.4";
        std_t160 = "std_per * 1.6";
        std_t180 = "std_per * 1.8";
        std_t200 = "std_per * 2.0";
        nrz_t30 = "std_per * 0.3";
        nrz_t60 = "std_per * 0.6";
        rz_t30 = "std_per * 0.3";
        ro_t30 = "std_per * 0.3";
        rc_t30 = "std_per * 0.3";
        man_t30 = "std_per * 0.3";
        pbc_t30 = "std_per * 0.3";
        pbo_t30 = "std_per * 0.3";
        pbz_t30 = "std_per * 0.3";
        e_t70 = "std_per * 0.7";
        nrzl_t30 = "std_per * 0.3";
        nrzh_t30 = "std_per * 0.3";
        rzl_t30 = "std_per * 0.3";
        rzh_t30 = "std_per * 0.3";
        rol_t30 = "std_per * 0.3";
        roh_t30 = "std_per * 0.3";
        rcl_t30 = "std_per * 0.3";
        rch_t30 = "std_per * 0.3";
        manl_t70 = "std_per * 0.7";
        manh_t70 = "std_per * 0.7";
        pbcl_t70 = "std_per * 0.7";
        pbch_t70 = "std_per * 0.7";
        pbol_t70 = "std_per * 0.7";
        pboh_t70 = "std_per * 0.7";
        pbzl_t70 = "std_per * 0.7";
        pbzh_t70 = "std_per * 0.7";
        sbcl_t40 = "std_per * 0.4";
        sbch_t40 = "std_per * 0.4";
        sbol_t40 = "std_per * 0.4";
        sboh_t40 = "std_per * 0.4";
        sbzl_t40 = "std_per * 0.4";
        sbzh_t40 = "std_per * 0.4";
        nrz2l_t30 = "std_per * 0.3";
        nrz2h_t30 = "std_per * 0.3";
        rz2l_t20 = "std_per * 0.2";
        rz2h_t20 = "std_per * 0.2";
        ro2l_t20 = "std_per * 0.2";
        ro2h_t20 = "std_per * 0.2";
        rc2l_t20 = "std_per * 0.2";
        rc2h_t20 = "std_per * 0.2";
        pbc2l_t40 = "std_per * 0.4";
        pbc2h_t40 = "std_per * 0.4";
        nrz3l_t20 = "std_per * 0.2";
        nrz3h_t20 = "std_per * 0.2";
        clkl_t20 = "std_per * 0.2";
        clkh_t20 = "std_per * 0.2";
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
       nt6 { __Type = s; }
       mt1 { __Type = s; }
       mt2 { __Type = s; }
       mt5 { __Type = s; }
       ot1 { __Type = s; }
       ot2 { __Type = s; }
       ot5 { __Type = s; }
       cdel { __Type = s; }
       swid { __Type = s; }
       dwid { __Type = s; }
       cwid { __Type = s; }
       pwid { __Type = s; }
       std_t00 { __Type = s; }
       std_t01 { __Type = s; }
       std_t02 { __Type = s; }
       std_t03 { __Type = s; }
       std_t09 { __Type = s; }
       std_t10 { __Type = s; }
       std_t11 { __Type = s; }
       std_t20 { __Type = s; }
       std_t30 { __Type = s; }
       std_t40 { __Type = s; }
       std_t45 { __Type = s; }
       std_t50 { __Type = s; }
       std_t60 { __Type = s; }
       std_t70 { __Type = s; }
       std_t80 { __Type = s; }
       std_t90 { __Type = s; }
       std_t95 { __Type = s; }
       std_t96 { __Type = s; }
       std_t97 { __Type = s; }
       std_t98 { __Type = s; }
       std_t99 { __Type = s; }
       std_t100 { __Type = s; }
       std_t120 { __Type = s; }
       std_t140 { __Type = s; }
       std_t160 { __Type = s; }
       std_t180 { __Type = s; }
       std_t200 { __Type = s; }
       nrz_t30 { __Type = s; }
       nrz_t60 { __Type = s; }
       rz_t30 { __Type = s; }
       ro_t30 { __Type = s; }
       rc_t30 { __Type = s; }
       man_t30 { __Type = s; }
       pbc_t30 { __Type = s; }
       pbo_t30 { __Type = s; }
       pbz_t30 { __Type = s; }
       e_t70 { __Type = s; }
       nrzl_t30 { __Type = s; }
       nrzh_t30 { __Type = s; }
       rzl_t30 { __Type = s; }
       rzh_t30 { __Type = s; }
       rol_t30 { __Type = s; }
       roh_t30 { __Type = s; }
       rcl_t30 { __Type = s; }
       rch_t30 { __Type = s; }
       manl_t70 { __Type = s; }
       manh_t70 { __Type = s; }
       pbcl_t70 { __Type = s; }
       pbch_t70 { __Type = s; }
       pbol_t70 { __Type = s; }
       pboh_t70 { __Type = s; }
       pbzl_t70 { __Type = s; }
       pbzh_t70 { __Type = s; }
       sbcl_t40 { __Type = s; }
       sbch_t40 { __Type = s; }
       sbol_t40 { __Type = s; }
       sboh_t40 { __Type = s; }
       sbzl_t40 { __Type = s; }
       sbzh_t40 { __Type = s; }
       nrz2l_t30 { __Type = s; }
       nrz2h_t30 { __Type = s; }
       rz2l_t20 { __Type = s; }
       rz2h_t20 { __Type = s; }
       ro2l_t20 { __Type = s; }
       ro2h_t20 { __Type = s; }
       rc2l_t20 { __Type = s; }
       rc2h_t20 { __Type = s; }
       pbc2l_t40 { __Type = s; }
       pbc2h_t40 { __Type = s; }
       nrz3l_t20 { __Type = s; }
       nrz3h_t20 { __Type = s; }
       clkl_t20 { __Type = s; }
       clkh_t20 { __Type = s; }
    }
}
/* Not supported
*/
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
    nt6 = Typ;
    mt1 = Typ;
    mt2 = Typ;
    mt5 = Typ;
    ot1 = Typ;
    ot2 = Typ;
    ot5 = Typ;
    cdel = Typ;
    swid = Typ;
    dwid = Typ;
    cwid = Typ;
    pwid = Typ;
    std_t00 = Typ;
    std_t01 = Typ;
    std_t02 = Typ;
    std_t03 = Typ;
    std_t09 = Typ;
    std_t10 = Typ;
    std_t11 = Typ;
    std_t20 = Typ;
    std_t30 = Typ;
    std_t40 = Typ;
    std_t45 = Typ;
    std_t50 = Typ;
    std_t60 = Typ;
    std_t70 = Typ;
    std_t80 = Typ;
    std_t90 = Typ;
    std_t95 = Typ;
    std_t96 = Typ;
    std_t97 = Typ;
    std_t98 = Typ;
    std_t99 = Typ;
    std_t100 = Typ;
    std_t120 = Typ;
    std_t140 = Typ;
    std_t160 = Typ;
    std_t180 = Typ;
    std_t200 = Typ;
    nrz_t30 = Typ;
    nrz_t60 = Typ;
    rz_t30 = Typ;
    ro_t30 = Typ;
    rc_t30 = Typ;
    man_t30 = Typ;
    pbc_t30 = Typ;
    pbo_t30 = Typ;
    pbz_t30 = Typ;
    e_t70 = Typ;
}
__Levels pwt_levels {
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Title = lv_norm;
        __Group = __Expression { __String = "AllPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "3V"; }
        Vol = __Expression { __String = "1.0V"; }
        Voh = __Expression { __String = "2.0V"; }
        Iol = __Expression { __String = "2mA"; }
        Ioh = __Expression { __String = "-2mA"; }
        Vref = __Expression { __String = "1.5V"; }
    }
}
__Calibration FC1 {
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
__WaveformCapture capPat2 {
  __Start "1";
  __Stop "20";
  __Pins "Lbus" {
    __Enable __True;
    __DriveEnable __True;
  }
  __Pins "Lbus" {
    __Enable __True;
    __ResponseEnable __True;
  }
}

__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__MemoryDescriptor MD1 {
    __Bus X {
        __BusType Address;
        __Pin P16, P17, P18, P19, P20, P21;
    }
    __Bus Y {
        __BusType Address;
        __Pin P24, P25, P26, P27, P28;
    }
    __Bus Q {
        __BusType Output;
        __Pin P00, P01, P02, P03, P04, P05, P06, P07, P08, P09, P10, P11, P12, P13, P14, P15;
    }
    __DUTLatency = __Expression { __String = "0"; }
    __AddressTransform {
        __Row {
            __NumberAddress = 8;
            __Bit 0 = X0;
            __Bit 1 = X1;
            __Bit 2 = X2;
            __Bit 3 = X3;
            __Bit 4 = X4;
            __Bit 5 = X5;
            __Bit 6 = DA0;
            __Bit 7 = DA1;
        }
        __Column {
            __NumberAddress = 7;
            __Bit 0 = Y0;
            __Bit 1 = Y1;
            __Bit 2 = Y2;
            __Bit 3 = Y3;
            __Bit 4 = Y4;
            __Bit 5 = DA2;
            __Bit 6 = DA3;
        }
    }
}
__MemoryBitMap BM1 {
}
__Axis nt5_axis {
    __NumberSteps = __Expression { __String = "100"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "DataPins"; }
        __Start = __Expression { __String = "nt1"; }
        __Stop = __Expression { __String = "nt1 + (ticks * 3)"; }
        __SendTo "nt5";
    }
}
__Axis zt5_axis {
    __Title = "zt5 Search";
    __NumberSteps = __Expression { __String = "100"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "DataPins"; }
        __Start = __Expression { __String = "zt1"; }
        __Stop = __Expression { __String = "zt5"; }
        __SendTo "zt5";
    }
}
__PinType power1 {
    __Type = VIPin;
    Min {
        IccMax = __Expression { __String = "-500mA"; }
    }
    Max {
        IccMax = __Expression { __String = "500mA"; }
        PowerSupply = __Expression { __String = "3.2V"; }
        LoadComp = __Expression { __String = "1uF"; }
    }
}
__Bin Pass_Test {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Test {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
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
__Bin evResetBin {
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow PWTFlow_OnInitFlow {
    __Node PWTFlow_OnInitFlow_0_11 {
        __XCoord = (28,615);
        __TestID = "31";
        __PortSelect = "0";
    }
    __Node PWTFlow_OnInitFlow_0_12 {
        __XCoord = (167,615);
        __TestID = "6";
        __PortSelect = "0";
        __Exec = Pass_Test;
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = PWTFlow_OnInitFlow_0_11;
}
__SubFlow CalFlow {
    __NameFormat = "{Exec}_{GCounter}";
}
__PatternSetup UdigVLSI {
    __Namespace = "VLSI";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPat1 {
            __File = "Pat1";
            __Path = "./";
            __CachePath = "./";
        }
        __Row VPat2 {
            __File = "Pat2";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformAll; }
        __Row W1 { WaveformAll; }
    }
}
__PatternSetup PinModeUndefined {
    __Namespace = "VlsiPM";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPat4 {
            __File = "PatPinMode";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeNone {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeDrvLow {  /* DriveOff, DriveLow, Pattern */
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveLow"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeDrvHigh {  /* DriveHigh, DriveOn */
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveHigh"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeCmpMask {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeLoadOff {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeLoadRLoad {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:RLoad"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:RLoad"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:RLoad"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeLoadVtt {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeAlias0LX {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "L";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "X";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup PinModeAlias1xH {
    __Namespace = "VlsiPM";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "1";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "H";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Inherit PinModeUndefined.VPat4;
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WaveformTable2; }
    }
}
__PatternSetup UdigFmts {
    __Namespace = "VlsiFmts";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatFmt1 {
            __File = "PatFmt";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __DrvFormat = NRZ;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "0"; 
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WNRZ { 
            WFT_NrzNrzc_IoN; 
        }
        __Row WRZ { 
            WFT_RzRzc_IoN; 
        }
        __Row WRO { 
            WFT_RoRoc_IoN; 
        }
        __Row WRC { 
            WFT_RcRcc_IoN; 
        }
        __Row WMAN { 
            WFT_ManManc_IoN; 
        }
        __Row WPBZ {
            WFT_PbzPbzc_IoN;
        }
        __Row WPBO {
            WFT_PboPboc_IoN;
        }
        __Row WPBC { 
            WFT_PbcPbcc_IoN; 
        }
        __Row WSBC { 
            WFT_SbcSbcc_IoN; 
        }
        __Row WSBO { 
            WFT_SboSboc_IoN; 
        }
        __Row WSBZ { 
            WFT_SbzSbzc_IoN; 
        }
        __Row WNRZ2 { 
            WFT_Nrz2_IoN; 
        }
        __Row WRZ2 { 
            WFT_Rz2_IoN; 
        }
        __Row WRO2 { 
            WFT_Ro2_IoN; 
        }
        __Row WRC2 { 
            WFT_Rc2_IoN; 
        }
        __Row WPBC2 { 
            WFT_Pbc2_IoN; 
        }
        __Row WNRZ3 { 
            WFT_Nrz3_IoN; 
        }
        __Row WCLKS {
            WFT_Clks_IoN;
        }
        __Row WFLTVLD {
            WFT_WindowFloatValid;
        }
        __Row WLH {
            WFT_WindowLowHigh;
        }
        __Row WDX {
            WFT_InsDrvOff;
        }
    }
}
__PatternSetup UdigResolveNegTests1 {
    __Namespace = "NegResolveTest1";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatResolveErr1 {
            __File = "PatResolveErr1";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __DrvFormat = NRZ;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "0"; 
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFNeg1 { 
            WFT_NegTest_1; 
        }
    }
}

__PatternSetup UdigReduceNegTests1 {
    __Namespace = "NegReduceTest1";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatReduceErr1 {
            __File = "PatReduceErr1";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __DrvFormat = NRZ;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "0"; 
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFNeg1 { 
            WFT_NegTest_1; 
        }
    }
}

__AliasMap WFCompilerNeg1AliasMap {
    __Group {
        __NumData = 1;
        __Alias 0 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias 1 {  __Data = 1;  __Direction = Input;  __Source = Pat; }
        __Alias L {  __Data = 0;  __Direction = Output;  __Source = Pat; }
        __Alias H {  __Data = 1;  __Direction = Output;  __Source = Pat; }
        __Alias x {  __Data = -1; __Direction = Mask;  __Source = Pat; }
        __Alias X {  __Data = -1; __Direction = Mask;  __Source = Pat; }
    }
    __Group {
        __NumData = 4;
        __Alias 4 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 {  __Data = 0;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 3;
        __Alias 3 {  __Data = 0;  __Direction = Output;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias 5 {  __Data = 8;  __Direction = Output;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias 6 {  __Data = 0;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias 7 {  __Data = 0;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 3;
        __Alias 8 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias a {  __Data = 0;  __Direction = Input;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias 9 {  __Data = 0;  __Direction = Output;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias b {  __Data = 0;  __Direction = Output;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias c {  __Data = 0;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias d {  __Data = 0;  __Direction = Both;  __Source = Pat; } /* WindowData */
    }
    __Group {
        __NumData = 0;
        __Alias f {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* WindowFloat */
    }
}

__WaveformTable WFT_NegTest_1 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerNeg1AliasMap;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowNrz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowDataBits4 {
        __Alias = 4;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
    }
    __Row RowDataBitsBidir {
        __Alias = 2;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowDataBitsOutput {
        __Alias = 3;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowDataValue {
        __Alias = 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowDonDoffExpr {
        __Alias = 6;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t10"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowDdataDoffExpr {
        __Alias = 7;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, Data, D1 }
            __Events {
                __UnknownPrevious,
                __DriveData = __Expression { __String = "std_t00"; __Type = s; }, 
                __DriveHigh = __Expression { __String = "std_t30"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, C1 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "std_t10"; __Type = s; }
            }
        }
    }
    __Row RowInvDriveWf {
        __Alias = 8;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, Data2, Data3 }
            __Events {
                __UnknownPrevious,
                __DriveData2 = __Expression { __String = "std_t10"; __Type = s; }, 
                __DriveData3 = __Expression { __String = "std_t30"; __Type = s; }
            }
        }
    }
    __Row RowInvDriveExprWf {
        __Alias = a;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "std_invalid"; __Type = s; }
        }
    }
    __Row RowInvCompareWf {
        __Alias = 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, C1, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "std_t10"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t30"; __Type = s; }
            }
        }
    }
    __Row RowInvCompareExprWf {
        __Alias = b;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "std_invalid"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowInvNumCompareEdgesWf {
        __Alias = c;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, DL, DH, DL2, DH2 }
            __Events {
                __UnknownPrevious,
                __DriveLow  = __Expression { __String = "std_t10"; __Type = s; }, 
                __DriveHigh = __Expression { __String = "std_t30"; __Type = s; },
                __DriveLow  = __Expression { __String = "std_t50"; __Type = s; }, 
                __DriveHigh = __Expression { __String = "std_t70"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, C1, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "std_t10"; __Type = s; },
                __CompareData = __Expression { __String = "std_t60"; __Type = s; }
            }
        }
    }
    __Row RowWData {
        __Alias = d;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
        __Compare Window {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t20"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t80"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowWFloat {
        __Alias = f;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
        }
        __Compare {
            __EventNames { Entry, Data, Return}
            __Events {
                __UnknownPrevious,
                __CompareOpenFloat = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
    }
}

__PatternSetup UdigTimingViolations {
    __Namespace = "TimingViolations";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatTimingViolations {
            __File = "PatTimingViolations";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __DrvFormat = NRZ;
        }
        __Row {
            __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "ChanC+ChanD"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Alias = "0"; 
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFT0 {
            Wft0_timingViolation;
        }
        __Row WFT1 {
            Wft1_timingViolation;
        }
        __Row WFT2 {
            Wft2_timingViolation;
        }
        __Row WFT3 {
            Wft3_timingViolation;
        }
    }
}
__AliasMap WFCompilerAliasMapStd {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias x { __Data = -1; __Direction = Mask; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Mask; __Source = Pat; }
    }
    __Group {
        __NumData = 0;
        __Alias B { __Data = -1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 0;
        __Alias C { __Data = -1; __Direction = Output; __Source = Pat; }
    }
}
__WaveformTable Wft0_timingViolation {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMapStd;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __Row RzNorm {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins-P16-P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t80"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t40"; __Type = s; }
        }
        __SubRow RzNorm_24 {
            __Pins = __Expression { __String = "P10"; __Type = PIN; }
            __Drive RZ {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t10"; __Type = s; },
                __Expression { __String = "std_t11"; __Type = s; }
            }
        }
        __SubRow RzNorm_34 {
            __Pins = __Expression { __String = "P12"; __Type = PIN; }
            __Drive RZ {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t95"; __Type = s; },
                __Expression { __String = "std_t96"; __Type = s; }
            }
        }
        __SubRow RzNorm_13 {
            __Pins = __Expression { __String = "P13"; __Type = PIN; }
            __Drive RO {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t01"; __Type = s; },
                __Expression { __String = "std_t98"; __Type = s; }
            }
        }
    }
    __Row WTR0 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
    __Row WTR1 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
    __Row RowWL {
        __Alias = B;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, Data, Return }
            __Events {
                __UnknownPrevious,
                __CompareOpenLow = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
        __SubRow RowWL_3 {
            __Pins = __Expression { __String = "P03"; __Type = PIN; }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __CompareOpenLow = __Expression { __String = "std_t90"; __Type = s; },
                    __CompareClose = __Expression { __String = "std_t96"; __Type = s; }
                }
            }
        }
    }
    __Row RowWH {
        __Alias = C;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, Data, Return }
            __Events {
                __UnknownPrevious,
                __CompareOpenHigh = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
        __SubRow RowWH_3 {
            __Pins = __Expression { __String = "P03"; __Type = PIN; }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __CompareOpenHigh = __Expression { __String = "std_t90"; __Type = s; },
                    __CompareClose = __Expression { __String = "std_t97"; __Type = s; }
                }
            }
        }
    }
}

__WaveformTable Wft1_timingViolation {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMapStd;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __Row RoNorm {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins-P16-P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t80"; __Type = s; }
        }
        __SubRow RoNorm_8 {
            __Pins = __Expression { __String = "P08"; __Type = PIN; }
            __Drive SBC {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t10"; __Type = s; },
                __Expression { __String = "std_t99"; __Type = s; }
            }
            __Compare Mask {
                __Expression { __String = "std_t00"; __Type = s; }
            }
        }
        __SubRow RoNorm_9 {
            __Pins = __Expression { __String = "P09"; __Type = PIN; }
            __Drive MANC {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t10"; __Type = s; },
                __Expression { __String = "std_t96"; __Type = s; }
            }
            __Compare Mask {
                __Expression { __String = "std_t00"; __Type = s; }
            }
        }
        __SubRow RoNorm_11 {
            __Pins = __Expression { __String = "P11"; __Type = PIN; }
            __Drive SBO {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t10"; __Type = s; },
                __Expression { __String = "std_t99"; __Type = s; }
            }
            __Compare Mask {
                __Expression { __String = "std_t00"; __Type = s; }
            }
        }
        __SubRow RoNorm_13 {
            __Pins = __Expression { __String = "P13"; __Type = PIN; }
            __Drive CLK {
                __Expression { __String = "std_t00"; __Type = s; },
                __Expression { __String = "std_t95"; __Type = s; },
                __Expression { __String = "std_t96"; __Type = s; }
            }
            __Compare Mask {
                __Expression { __String = "std_t00"; __Type = s; }
            }
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t40"; __Type = s; }
        }
    }
    __Row WTR0 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
    __Row WTR1 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
}
__WaveformTable Wft2_timingViolation {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMapStd;
    __T0 = __Expression { __String = "std_t09"; __Type = ANY_REAL; }
    __Row RoNorm {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins-P16-P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t80"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t40"; __Type = s; }
        }
    }
    __Row WTR0 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
    __Row WTR1 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
}
__WaveformTable Wft3_timingViolation {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMapStd;
    __T0 = __Expression { __String = "126uS"; __Type = ANY_REAL; }
    __Row RoNorm {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins-P16-P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t80"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },
            __Expression { __String = "std_t40"; __Type = s; }
        }
    }
    __Row WTR0 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
    __Row WTR1 {
        __Alias = 0,1,L,H,X;
        __Pins = __Expression { __String = "P17"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t00"; __Type = s; } 
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; }, 
            __Expression { __String = "std_t40"; __Type = s; } 
        }
    }
}
__PatternSetup PatSetupA {
    __Namespace = "MiscNS";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HIVOLTAGE'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatA {
            __File = "PatA";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WFTableA; }
    }
}
__PatternSetup PatSetupB {
    __Namespace = "MiscNS";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HIVOLTAGE'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatB {
            __File = "PatB";
            __Path = "./";
            __CachePath = "./";
        }
    }  
    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WFTableA; }
    }
}


__AliasMap DE012_DM10_Map {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias P { __Data = __DriveOn; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias S { __RefAlias = 0; __Source = DspSend; }
        __Alias K { __RefAlias = L; __Source = DspSend; }
        __Alias W { __RefAlias = 0; __Source = RegSend; }
        __Alias R { __RefAlias = L; __Source = DspSend; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 1;
        __Alias 2 { __Data = __Mask; __Direction = Mask; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __ScanGroup Output = M;
    }
    __Group {
        __NumData = 1;
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias F { __Data = __Data0; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias s { __Data = __Data0; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias q { __Data = __Mask; __Direction = Output; __Source = Pat; }
    }
}

__WaveformTable WFTableA {
    __FormatSet LTXC_Formats;
    __AliasMap DE012_DM10_Map;
    __T0 = __Expression { __String = "1us"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1, P, L, H, X, S, K, W, R;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, On, Data }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "3ns"; __Type = s; },
                __DriveData = __Expression { __String = "200ns"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, Off, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "3ns"; __Type = s; },
                __CompareData = __Expression { __String = "900ns"; __Type = s; }
            }
        }
    }
    __Row WTR1 {
        __Alias = M;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, Off, C1 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0ns"; __Type = s; },
                __CompareFloat = __Expression { __String = "900ns"; __Type = s; }
            }
        }
    }
    __Row WTR2 {
        __Alias = V;
        __Pins = __Expression { __String = "P16"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, Off, C1 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0ns"; __Type = s; },
                __CompareData = __Expression { __String = "900ns"; __Type = s; }
            }
        }
    }
    __Row WTR3 {
        __Alias = 0, 1, P, L, H, X, S, K, W, R;
        __Pins = __Expression { __String = "AllPins - P16"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, On, Data }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "0ns"; __Type = s; },
                __DriveData = __Expression { __String = "1.5ns"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, Off, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0ns"; __Type = s; },
                __CompareData = __Expression { __String = "900ns"; __Type = s; }
            }
        }
    }
}


__AliasMap AliasMapTVCrash {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __ScanGroup Input = 0, 1;
    }
    __Group {
        __NumData = 1;
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __ScanGroup Output = L, H;
    }
    __Group {
        __NumData = 1;
        __Alias x { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __ScanGroup Output = X;
    }
}


__PatternSetup PatSetupTVCrash {
    __Namespace = "MiscTV";
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HIVOLTAGE'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }


    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row VPatTVCrash {
            __File = "PatTVCrash";
            __Path = "./";
            __CachePath = "./";
        }

    }  

    __Clocking {
        __AutoBasePeriod = __True;
        __Row W0 { WFTableTVCrash; }
    }
}

__WaveformTable WFTableTVCrash {
    __FormatSet LTXC_Formats;
    __AliasMap AliasMapTVCrash;
    __T0 = __Expression { __String = "1us"; __Type = ANY_REAL; }
    __Row WTIn {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, On, Data }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "0ns"; __Type = s; },
                __DriveData = __Expression { __String = "1.5ns"; __Type = s; }
            }
        }
    }

    __Row WTout {
        __Alias = L, H;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, Off, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0ns"; __Type = s; },
                __CompareData = __Expression { __String = "900ns"; __Type = s; }
            }
        }
    }

    __Row Dont_Care2 {
        __Alias = x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Compare {
            __EventNames { Entry, C1, C2 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0ns"; __Type = s; },
                
            }
        }
    }


}





__TestProg FailsTest {
    __ParamCheck = 1;
    __AdapterBoard = DPIN96_Dual_Sites;
    __Flow = PWTFlow;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
        }
}
