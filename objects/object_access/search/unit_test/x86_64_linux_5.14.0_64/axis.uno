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
        DUT_Id_enable = "Seq_en:BYPASS";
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
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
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
        DUT_Id_enable = "Seq_en:BYPASS";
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
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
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
        DUT_Id_enable = "Seq_en:BYPASS";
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
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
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
        DUT_Id_enable = "Seq_en:BYPASS";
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
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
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
        DUT_Id_enable = "Seq_en:BYPASS";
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
        Obsolete_test_enable = "Seq_en:BYPASS";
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
        SCM_Id = "if(strcmp(TestProgData.ActiveLoadBrdName,'EX_HCOVI_EXHFAdapter')=0,3230,1121)";
        DUT_Id = "1121";
        DUT_Id_enable = "if(Test_head_type = testhead_type:HF OR Test_head_type = testhead_type:HFi OR strcmp(TestProgData.ActiveLoadBrdName,'EX_HCOVI_EXHFAdapter')=0, Seq_en:BYPASS, Seq_en:DEFAULT_EXECUTION)";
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
        CAL_IOH = "switchx(-10mA, Digital_type_pins = Dig:FX1, -25mA, Digital_type_pins = Dig:HV, -24mA, Digital_type_pins = Dig:HS, -10mA)";
        CAL_IOL = "switchx(10mA, Digital_type_pins = Dig:FX1, 25mA, Digital_type_pins = Dig:HV, 24mA, Digital_type_pins = Dig:HS, 10mA)";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:BYPASS";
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
            DUT_Id_enable { __Type = Seq_en:; __Comment = "DUT interface version Id for native X-Series load boards."; }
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
            Obsolete_test_enable { __Type = Seq_en:; __Comment = "Parameter used to gate execution of Obsolete test objects"; }
    }
}
__Axis Hold_axis 
{
    __Title = "Hold time measurement.";
    __NumberSteps = __Expression { __String = "10000"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "-10ns"; __Type = s; }
        __Stop = __Expression { __String = "30ns"; __Type = s; }
        __SendTo "Th";
    }
}
__Axis Icont_range 
{
    __Title = "Vary Continuity force current.";
    __NumberSteps = __Expression { __String = "8"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "All_pins"; }
        __Start = __Expression { __String = "0uA"; __Type = A; }
        __Stop = __Expression { __String = "1mA"; __Type = A; }
        __SendTo "Icont";
    }
}
__Axis Iih_axis 
{
    __Title = "Iih measurement.";
    __NumberSteps = __Expression { __String = "50"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "All_ins"; }
        __Start = __Expression { __String = "Vsupply"; }
        __Stop = __Expression { __String = "0V"; }
        __SendTo "Input_leakage_high.evForceValue.Iih", "Input_leakage_high.evForceRange.Iih";
    }
}
__Axis Iil_axis 
{
    __Title = "Iil measurement.";
    __NumberSteps = __Expression { __String = "50"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "All_ins"; }
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "Vsupply"; }
        __SendTo "Input_leakage_low.evForceValue.Iil", "Input_leakage_low.evForceRange.Iil";
    }
}
__Axis Ioh_axis 
{
    __Title = "Ioh measurement.";
    __NumberSteps = __Expression { __String = "40"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "0mA"; }
        __Stop = __Expression { __String = "-4mA"; }
        __SendTo "Output_voltage_high.evForceValue.Ioh", "Output_voltage_high.evForceRange.Ioh";
    }
}
__Axis Iol_axis 
{
    __Title = "Iol measurement.";
    __NumberSteps = __Expression { __String = "40"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "0mA"; }
        __Stop = __Expression { __String = "4mA"; }
        __SendTo "Output_voltage_low.evForceValue.Iol", "Output_voltage_low.evForceRange.Iol";
    }
}
__Axis Iozhl_axis 
{
    __Title = "Iozhl measurement.";
    __NumberSteps = __Expression { __String = "50"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_odd"; }
        __Start = __Expression { __String = "Vsupply"; }
        __Stop = __Expression { __String = "0V"; }
        __SendTo "Output_leakage_high_low.evForceValue.Iozh", "Output_leakage_high_low.evForceRange.Iozh";
    }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_even"; }
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "Vsupply"; }
        __SendTo "Output_leakage_high_low.evForceValue.Iozl", "Output_leakage_high_low.evForceRange.Iozl";
    }
}
__Axis Iozlh_axis 
{
    __Title = "Iozlh measurement.";
    __NumberSteps = __Expression { __String = "50"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_odd"; }
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "Vsupply"; }
        __SendTo "Output_leakage_low_high.evForceValue.Iozl", "Output_leakage_low_high.evForceRange.Iozl";
    }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_even"; }
        __Start = __Expression { __String = "Vsupply"; }
        __Stop = __Expression { __String = "0V"; }
        __SendTo "Output_leakage_low_high.evForceValue.Iozh", "Output_leakage_low_high.evForceRange.Iozh";
    }
}
__Axis Prop_delay 
{
    __Title = "Propagation delay measurement.";
    __NumberSteps = __Expression { __String = "10000"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "0ns"; __Type = s; }
        __Stop = __Expression { __String = "90ns"; __Type = s; }
        __SendTo "Tpd";
    }
}
__Axis Setup_axis 
{
    __Title = "Setup time measurement.";
    __NumberSteps = __Expression { __String = "10000"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "-10ns"; __Type = s; }
        __Stop = __Expression { __String = "30ns"; __Type = s; }
        __SendTo "Ts";
    }
}
__Axis VDD_axis 
{
    __Title = "Vary Vsupply parameter in Method characterization.";
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "VDD"; }
        __Start = __Expression { __String = "4V"; __Type = V; }
        __Stop = __Expression { __String = "6V"; __Type = V; }
        __SendTo "Vsupply";
    }
}
__Axis VDD_range 
{
    __Title = "Vary Vsupply parameter.";
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "4V"; __Type = V; }
        __Stop = __Expression { __String = "6V"; __Type = V; }
        __SendTo "Vsupply";
    }
}
__Axis VDD_range_typ 
{
    __Title = "Vary Vsupply parameter.";
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "4V"; }
        __Stop = __Expression { __String = "6V"; }
        __SendTo "Vsupply.Typ";
    }
}
__Axis VDD_os_dly_axis {
    __NumberSteps = __Expression { __String = "100"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0s"; __Type = s; }
        __Stop = __Expression { __String = "20ms"; __Type = s; }
        __SendTo "VDD_os_dly";
    }
}
__Axis Vil_margin 
{
    __Title = "Vil measurement.";
    __NumberSteps = __Expression { __String = "1000"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "All_ins - Test0"; }
        __Start = __Expression { __String = "0V"; __Type = V; }
        __Stop = __Expression { __String = "2.5V"; __Type = V; }
        __SendTo "VIL";
    }
}
__Axis Voh_axis 
{
    __Title = "VOH measurement.";
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AD_bus"; }
        __Start = __Expression { __String = "1V"; __Type = V; }
        __Stop = __Expression { __String = "5V"; __Type = V; }
        __SendTo "VOH";
    }
}
