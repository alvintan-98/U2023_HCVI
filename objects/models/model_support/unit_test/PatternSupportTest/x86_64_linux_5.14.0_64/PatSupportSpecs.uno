Unison:U0.2:S4.3;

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
    	__Title = lv_norm;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "if(ForceFail,-200mV,1.2V)"; }
    	Voh = __Expression { __String = "1.8V"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}
