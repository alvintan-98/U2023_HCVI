Unison:U1.0:S3.5; /* 5.7 */
__Spec AC_spec_table 
{
    __Comment = "This is the Table of AC specifications used by this Test program.";
    __Category High_7MHz {
        Per = "140ns";
        T0 = "0ns";
        T1 = "Per/3+T0";
        T1_dc = "T1";
        PW = "Per/3+T0";
        Tanchor = "Per/10+T0";
        Tpd = "Per*0.35";
        Tpd_dc = "Tpd";
        Ts.Min = "-Per*0.025";
        Ts.Typ = "Per*0.15";
        Ts.Max = "Per*0.025";
        Th.Min = "0ns";
        Th.Typ = "Per/10";
        Th.Max = "Per*0.05";
        Strobe_end = "Per*0.55";
        Strobe_end_dc = "Strobe_end";
        Tpz = "Per/2";
        Tpz_dc = "Tpz";
        Ton = "Per*0.3";
        Toff = "Per*2/3+T0";
        Tbus_width.Min = "0ns";
        Tbus_width.Max = "15ns";
    }
    __Category High_5MHz {
        __Inherit High_7MHz;
        Per = "200ns";
        Tbus_width.Max = "20ns";
    }
    __Category High_4MHz {
        __Inherit High_7MHz;
        Per = "250ns";
        Ts.Min = "-Per*0.05";
        Tbus_width.Max = "25ns";
    }
    __Category Low_speed {
        __Inherit High_7MHz;
        Per = "1us";
        T1 = "Per/2+T0";
        T1_dc = "Per*2/5+T0";
        PW = "Per/6+T0";
        Tanchor = "T0+20ns";
        Tpd = "Per/3+T0";
        Tpd_dc = "Per/5+T0";
        Ts.Min = "-5ns";
        Ts.Typ = "Per*0.3";
        Ts.Max = "5ns";
        Th.Max = "10ns";
        Strobe_end = "400ns";
        Strobe_end_dc = "Tpd_dc+10ns";
        Tpz = "Per/3+T0";
        Tpz_dc = "Tpd_dc";
        Ton = "100ns";
        Toff = "100ns";
        Tbus_width.Max = "100ns";
    }
    __ParamGlobals {
            Per { __Type = s; __Comment = "Period"; }
            T0 { __Type = s; __Comment = "Anchor"; }
            T1 { __Type = s; __Comment = "Clock rising edge"; }
            T1_dc { __Type = s; __Comment = "Clock rising edge dc"; }
            PW { __Type = s; __Comment = "Clock width"; }
            Tanchor { __Type = s; __Comment = "Offset from T0"; }
            Tpd { __Type = s; __Comment = "Propagation delay"; }
            Tpd_dc { __Type = s; __Comment = "Propagation delay dc"; }
            Ts { __Type = s; __Comment = "Setup"; }
            Th { __Type = s; __Comment = "Hold"; }
            Strobe_end { __Type = s; __Comment = "Window strobe end edge"; }
            Strobe_end_dc { __Type = s; __Comment = "Window strobe end edge dc"; }
            Tpz { __Type = s; __Comment = "Tristate delay"; }
            Tpz_dc { __Type = s; __Comment = "Tristate delay dc"; }
            Ton { __Type = s; __Comment = "Driver turn on time"; }
            Toff { __Type = s; __Comment = "Driver turn off"; }
            Tbus_width { __Type = s; __Comment = "Bus pulse width"; }
    }
}
__Spec DC_spec_table 
{
    __Comment = "Table of device DC specifications.";
    __Category StdSpec_DNT {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
	Empty.Typ = "0V";
    }
    __Category StdSpec_VX500 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
    }
    __Category StdSpec_VX4 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "4.75V";
        Vsupply.Max = "4.75V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "4.75V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.75V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
    }
    __Category StdSpec_VX5 {
        Vsupply.Min = "3.3V";
        Vsupply.Typ = "3.4V";
        Vsupply.Max = "3.5V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3.2V";
        VIH.Typ = "3.3V";
        VIH.Max = "3.4V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.75V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "3.5V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
    }
    __Category StdSpec_VX6 {
        Vsupply.Min = "3.3V";
        Vsupply.Typ = "3.4V";
        Vsupply.Max = "3.5V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3.2V";
        VIH.Typ = "3.3V";
        VIH.Max = "3.4V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "3.5V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
    }
    __Category StdSpec_FX1 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.4V";
        Shorts_limit = "-200mV";
        Vcont = "-1.5V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "1121";
        DUT_Id = "1121";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-10mA";
        CAL_IOL = "10mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
    }
    __ParamGlobals {
            Vsupply { __Type = V; __Comment = "Power"; }
            VIL { __Type = V; __Comment = "Low input"; }
            VIH { __Type = V; __Comment = "High input"; }
            VOL { __Type = V; __Comment = "Low ouput"; }
            VOH { __Type = V; __Comment = "High output"; }
            IOH { __Type = A; __Comment = "High output load"; }
            IOL { __Type = A; __Comment = "Low output load"; }
            VREF { __Type = V; __Comment = "Current loads termination"; }
            Icc_stat { __Type = A; __Comment = "Static IDD"; }
            Icc_dyn { __Type = A; __Comment = "Dynamic IDD"; }
            IDD_compliance { __Type = A; __Comment = "IDD Max current allowed"; }
            Iin { __Type = A; __Comment = "Input leakage"; }
            Iout { __Type = A; __Comment = "Output leakage"; }
            Imax { __Type = A; __Comment = "Leakage compliance current"; }
            Icont { __Type = A; __Comment = "Continuity force current"; }
            Opens_limit { __Type = V; __Comment = "Opens limit"; }
            Shorts_limit { __Type = V; __Comment = "Shorts limit"; }
            Vcont { __Type = V; __Comment = "Pull down continuity voltage"; }
            VDD_shorts { __Type = V; __Comment = "VDD voltage for shorts test"; }
            VDD_opens { __Type = V; __Comment = "VDD voltage for opens"; }
            VDD_os_dly { __Type = s; __Comment = "VDD delay for supply continuity tests"; }
            IDD_shorts { __Type = A; __Comment = "IDD shorts limit"; }
            IDD_opens { __Type = A; __Comment = "IDD opens limit"; }
            IDD_OS_max { __Type = A; __Comment = "IDD shorts\/opens Max current"; }
            SCM_Id { __Type = SCALAR; __Comment = "SCM interface version Id."; }
            DUT_Id { __Type = SCALAR; __Comment = "DUT interface version Id."; }
            Cin1 { __Type = F; __Comment = "Input capacitance - 1st value"; }
            Cin2 { __Type = F; __Comment = "Input capacitance - 2nd value"; }
            Cdiff { __Type = F; __Comment = "Capacitance difference"; }
            Xtal1_freq { __Type = Hz; __Comment = "Xtal1 frequency"; }
            Xtal2_freq { __Type = Hz; __Comment = "Xtal2 frequency"; }
            Sync_pin_freq { __Type = Hz; __Comment = "Output pin frequency"; }
            CAL_VIL { __Type = V; __Comment = "Drive low calibration voltage"; }
            CAL_VIH { __Type = V; __Comment = "Drive high calibration voltage"; }
            CAL_IOH { __Type = A; __Comment = "On\/Off calibration load sink calibration current"; }
            CAL_IOL { __Type = A; __Comment = "On\/Off calibration load source calibration current"; }
            CAL_VREF { __Type = V; __Comment = "Termination calibration voltage"; }
            CAL_VIL_ON_OFF { __Type = V; __Comment = "Termination to Drive low calibration voltage"; }
            CAL_VIH_ON_OFF { __Type = V; __Comment = "Termination to Drive high calibration voltage"; }
            Empty { __Type = V; __Comment = "Empty"; }
    }
}
__Spec Globals 
{
    __Comment = "Table of program global variables.";
    __Category Vars {
        MF_flag.Min = "0";
        MF_flag.Typ = "1";
        MF_flag.Max = "2";
    }
    __ParamGlobals {
            MF_flag { __Type = SCALAR; __Comment = "Used to test Microflows in entry\/exit objects\/"; }
    }
}
__Mask AC_typical 
{
    __Comment = "Default parameter value selections for all AC tests.";    Per = Typ;
    T0 = Typ;
    T1 = Typ;
    T1_dc = Typ;
    PW = Typ;
    Tanchor = Typ;
    Tpd = Typ;
    Tpd_dc = Typ;
    Ts = Typ;
    Th = Typ;
    Strobe_end = Typ;
    Strobe_end_dc = Typ;
    Tpz = Typ;
    Tpz_dc = Typ;
    Ton = Typ;
    Tbus_width = Max;
    Toff = Typ;
}
__Mask DC_typical 
{
    __Comment = "List of typical parameter selections for DC tests.  These are generally
associated with relaxed functional testing and DC parameter limits.";    Vsupply = Typ;
    VIL = Typ;
    VIH = Typ;
    VOL = Typ;
    VOH = Typ;
    IOH = Typ;
    IOL = Typ;
    Iin = Typ;
    Iout = Typ;
    Icc_stat = Typ;
    Icc_dyn = Typ;
    Icont = Typ;
    Shorts_limit = Typ;
    Opens_limit = Typ;
    Vcont = Typ;
    VDD_shorts = Typ;
    VDD_opens = Typ;
    VDD_os_dly = Typ;
    IDD_shorts = Typ;
    IDD_opens = Typ;
    VREF = Typ;
    Imax = Typ;
    IDD_OS_max = Typ;
    Cin1 = Max;
    Cin2 = Max;
    Cdiff = Max;
    Xtal1_freq = Max;
    Sync_pin_freq = Max;
    SCM_Id = Typ;
    DUT_Id = Typ;
    IDD_compliance = Typ;
    Xtal2_freq = Max;
    CAL_VIL = Typ;
    CAL_VIH = Typ;
    CAL_IOH = Typ;
    CAL_IOL = Typ;
    CAL_VREF = Typ;
    CAL_VIL_ON_OFF = Typ;
    CAL_VIH_ON_OFF = Typ;
}
__Mask DC_worst_case 
{
    __Comment = "Parameter selections for worst-case Level tests.";    Vsupply = Max;
    VIL = Max;
    VIH = Min;
    VOL = Max;
    VOH = Min;
    IOH = Max;
    IOL = Max;
    Iin = Typ;
    Iout = Typ;
    Icc_stat = Max;
    Icc_dyn = Max;
    Icont = Typ;
    Shorts_limit = Typ;
    Opens_limit = Typ;
    Vcont = Typ;
    VDD_shorts = Typ;
    VDD_opens = Typ;
    VDD_os_dly = Typ;
    IDD_shorts = Typ;
    IDD_opens = Typ;
    VREF = Typ;
    Imax = Typ;
    IDD_OS_max = Typ;
    CAL_VIL = Typ;
    CAL_VIH = Typ;
    CAL_IOH = Typ;
    CAL_IOL = Typ;
    CAL_VREF = Typ;
    CAL_VIL_ON_OFF = Typ;
    CAL_VIH_ON_OFF = Typ;
}
__Mask Global_vars 
{
    MF_flag = Meas;
}
__GraphicalDebug used_hdvi_ {
    __Row "VI_HDVI" { 
    } 
}
__GraphicalDebug used_dp_ {
    __Row "TMU_DD1096_64" { 
    } 
    __Row "VI_DD1096_32" { 
    } 
    __Row "TMU_DD1096_32" { 
    } 
    __Row "DIGITAL_DD1096_32" { 
    } 
    __Row "DIGITAL_DD1096_64" { 
    } 
    __Row "VI_DD1096_64" { 
    } 
}