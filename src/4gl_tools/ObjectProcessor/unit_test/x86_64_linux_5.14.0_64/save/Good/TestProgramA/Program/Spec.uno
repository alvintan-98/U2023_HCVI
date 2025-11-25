Unison:SyntaxRevision2023.1;

__Spec SpecEverythingIsSameInOther_AB {
    __Comment = "A Spec object comment in AB";
    __Category Cat_01 {
        param_01 = "533.333333MHz";
        param_02 = "1 / (param_01)";
        param_03 = "1ns";
        param_04 = "2ns";
        param_05.Min = "0";
    }
    __Category Cat_02 {
        param_01 = "333.333333MHz";
        param_02 = "1 / (param_01)";
        param_03 = "2ns";
        param_04 = "3ns";
        param_05 = "1";
    }
    __Category Cat_03 {
        __Inherit Cat_02;
        param_04 = "4ns";
        param_07.Min = "'aa_string'";
        param_07.Typ = "'bb string'";
        param_07.Max = "'cc_string'";
        param_06.Min = "1";
        param_06.Typ = "2";
        param_06.Max = "3";
        param_05.Max = "2";
    }
    __ParamGlobals {
        param_01 { __Type = Hz; }
        param_02 { __Type = s; }
        param_03 { __Type = s; __MinConstraint = "1ns"; __MaxConstraint = "10ns"; __Comment = "comment for param_03"; }
        param_04 { __Type = s; }
        param_07 { __Type = STRING; }
        param_06 { __Type = SCALAR; }
        param_05 { __Type = SCALAR; }
    }
}
__Spec SpecNonExistingInOther_B {
    __Category Cat_21 {
        param_21.Min = "20";
        param_21.Typ = "21";
        param_21.Max = "22";
    }
    __Category Cat_22 {
        param_21.Min = "30";
        param_21.Typ = "31";
        param_21.Max = "32";
    }
    __Category Cat_23 {
        param_21.Min = "40";
        param_21.Typ = "41";
        param_21.Max = "42";
    }
    __ParamGlobals {
        param_21 { __Type = SCALAR; __MinConstraint = "15"; __MaxConstraint = "45"; __Comment = "comment for param_21"; }
        __BlankLine;
        param_22 { __Type = SCALAR; __MinConstraint = "15"; __MaxConstraint = "45"; __Comment = "comment for param_22"; }
    }
}

__Spec ACTimingSpec {
    __Category AC_Cat {
        t0 = "0nS";
        ac_freq = "2MHz";
        ac_period = "1/ac_freq";
        load_dly = "ac_period * 0.1";
        load_wid = "1/ac_freq";
        data_dly = "ac_period * 0.05";
        data_wid = "ac_period * 0.90";
        q_outs = "ac_period * 0.95";
        c_out = "ac_period * 0.2";
        b_out = "ac_period * 0.2";
        clr_wid = "1/ac_freq";
        clr_dly = "ac_period * 0.1";
        clk_dly = "ac_period * 0.0";
        clk_wid = "ac_period * 0.5";
        MaxFreq = "0MHz";
        q_outs_r = "ac_period * 0.95";
        q_outs_f = "ac_period * 0.95";
        Tsu1 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas1 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas2 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas3 = "Array(0nS)";
        tprop_meas4 = "Array(0nS)";
        tprop_meas5 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas6 = "Array(0nS,0nS,0nS,0nS)";
        twid_1 = "Array(0nS)";
        twid_2 = "Array(0nS)";
        Counter = "0";
        TrackParam = "1";
        tprop_meas7 = "Array(0nS)";
        tprop_meas8 = "Array(0nS)";
        tprop_meas9 = "Array(0nS)";
        tprop_meas10 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas11 = "Array(0nS,0nS,0nS,0nS)";
        tprop_meas12 = "Array(0nS)";
        tprop_meas13 = "Array(0nS)";
        thold = "1.5nS";
        trise80_q_meas = "Array(0nS,0nS,0nS,0nS)";
        trise20_q_meas = "Array(0nS,0nS,0nS,0nS)";
        tfall80_q_meas = "Array(0nS,0nS,0nS,0nS)";
        tfall20_q_meas = "Array(0nS,0nS,0nS,0nS)";
        trise = "trise80_q_meas - trise20_q_meas";
        tfall = "tfall20_q_meas - tfall80_q_meas";
        tr = "rise_ns_per_V * 3.3V * (0.8 - 0.2)";
        tf = "fall_ns_per_V * 3.3V * (0.8 - 0.2)";
        srch_vol = "Array(0.0V,0.0V,0.0V,0.0V)";
        srch_voh = "Array(0.0V,0.0V,0.0V,0.0V)";
        vtt_40 = "srch_vol+(delta_VohVol * 0.4)";
        vtt_60 = "srch_vol+(delta_VohVol * 0.6)";
        delta_VohVol = "srch_voh-srch_vol";
        trise60_q_meas = "Array(0.0s,0.0s,0.0s,0.0s)";
        trise40_q_meas = "Array(0.0s,0.0s,0.0s,0.0s)";
        tfall60_q_meas = "Array(0.0s,0.0s,0.0s,0.0s)";
        tfall40_q_meas = "Array(0.0s,0.0s,0.0s,0.0s)";
        rise_ns_per_V = "(trise60_q_meas - trise40_q_meas) / (vtt_60 - vtt_40)";
        fall_ns_per_V = "(tfall40_q_meas - tfall60_q_meas) / (vtt_60 - vtt_40)";
    }
    __Category  {
    }
    __ParamGlobals {
        t0 { __Type = s; }
        ac_freq { __Type = Hz; }
        ac_period { __Type = s; }
        load_dly { __Type = s; }
        load_wid { __Type = s; }
        data_dly { __Type = s; }
        data_wid { __Type = s; }
        q_outs { __Type = s; }
        c_out { __Type = s; }
        b_out { __Type = s; }
        clr_wid { __Type = s; }
        clr_dly { __Type = s/V; }
        clk_dly { __Type = s; }
        clk_wid { __Type = s; }
        MinTime { __Type = s[INTEGER]; }
        MaxFreq { __Type = Hz[INTEGER][INTEGER]; }
        q_outs_r { __Type = s; }
        q_outs_f { __Type = s; }
        Tsu1 { __Type = s[INTEGER]; }
        tprop_meas1 { __Type = s[INTEGER]; }
        tprop_meas2 { __Type = s[INTEGER]; }
        tprop_meas3 { __Type = s[INTEGER]; }
        tprop_meas4 { __Type = s[INTEGER]; }
        tprop_meas5 { __Type = s[INTEGER]; }
        tprop_meas6 { __Type = s[INTEGER]; }
        twid_1 { __Type = s[INTEGER]; }
        twid_2 { __Type = s[INTEGER]; }
        Counter { __Type = SCALAR; }
        TrackParam { __Type = SCALAR; }
        tprop_meas7 { __Type = s[INTEGER]; }
        tprop_meas8 { __Type = s[INTEGER]; }
        tprop_meas9 { __Type = s[INTEGER]; }
        tprop_meas10 { __Type = s[INTEGER]; }
        tprop_meas11 { __Type = s[INTEGER]; }
        tprop_meas12 { __Type = s[INTEGER]; }
        tprop_meas13 { __Type = s[INTEGER]; }
        thold { __Type = s; }
        __BlankLine;
        trise80_q_meas { __Type = s[INTEGER]; }
        trise20_q_meas { __Type = s[INTEGER]; }
        tfall80_q_meas { __Type = s[INTEGER]; }
        tfall20_q_meas { __Type = s[INTEGER]; }
        trise { __Type = s[INTEGER]; }
        tfall { __Type = s[INTEGER]; }
        tr { __Type = s[INTEGER]; }
        tf { __Type = s[INTEGER]; }
        srch_vol { __Type = V[INTEGER]; }
        srch_voh { __Type = V[INTEGER]; }
        vtt_40 { __Type = V[INTEGER]; }
        vtt_60 { __Type = V[INTEGER]; }
        delta_VohVol { __Type = V[INTEGER]; }
        trise60_q_meas { __Type = s/V[INTEGER]; }
        trise40_q_meas { __Type = s[INTEGER]; }
        tfall60_q_meas { __Type = s[INTEGER]; }
        tfall40_q_meas { __Type = %[INTEGER]; }
        rise_ns_per_V { __Type = s/V[INTEGER]; }
        fall_ns_per_V { __Type = s/V[INTEGER]; }
    }
}
__Spec specGlobal {
    __Comment = " AT1x Global Specs
    __EndComment";
    __Category catCommon {
        spec_DIGSLOT = "14";
        spec_000pct = "0.0%";
        spec_001pct = "1.0%";
        spec_005pct = "5.0%";
        spec_010pct = "10.0%";
        spec_015pct = "15.0%";
        spec_020pct = "20.0%";
        spec_025pct = "25.0%";
        spec_030pct = "30.0%";
        spec_035pct = "35.0%";
        spec_040pct = "40.0%";
        spec_045pct = "45.0%";
        spec_050pct = "50.0%";
        spec_055pct = "55.0%";
        spec_060pct = "60.0%";
        spec_065pct = "65.0%";
        spec_070pct = "70.0%";
        spec_075pct = "75.0%";
        spec_080pct = "80.0%";
        spec_085pct = "85.0%";
        spec_090pct = "90.0%";
        spec_095pct = "95.0%";
        spec_Count = "20";
        specSampDly = "20.0us";
        specSampNum = "4";
    }
    __ParamGlobals {
        spec_DIGSLOT { __Type = INTEGER; __Comment = "Digital Instrument Slot #"; }
        spec_000pct { __Type = %; __Comment = "General Percentage  0.0%"; }
        spec_001pct { __Type = %; __Comment = "General Percentage  1.0%"; }
        spec_005pct { __Type = %; __Comment = "General Percentage  5.0%"; }
        spec_010pct { __Type = %; __Comment = "General Percentage 10.0%"; }
        spec_015pct { __Type = %; __Comment = "General Percentage 15.0%"; }
        spec_020pct { __Type = %; __Comment = "General Percentage 20.0%"; }
        spec_025pct { __Type = %; __Comment = "General Percentage 25.0%"; }
        spec_030pct { __Type = %; __Comment = "General Percentage 30.0%"; }
        spec_035pct { __Type = %; __Comment = "General Percentage 35.0%"; }
        spec_040pct { __Type = %; __Comment = "General Percentage 40.0%"; }
        spec_045pct { __Type = %; __Comment = "General Percentage 45.0%"; }
        spec_050pct { __Type = %; __Comment = "General Percentage 50.0%"; }
        spec_055pct { __Type = %; __Comment = "General Percentage 55.0%"; }
        spec_060pct { __Type = %; __Comment = "General Percentage 60.0%"; }
        spec_065pct { __Type = %; __Comment = "General Percentage 65.0%"; }
        spec_070pct { __Type = %; __Comment = "General Percentage 70.0%"; }
        spec_075pct { __Type = %; __Comment = "General Percentage 75.0%"; }
        spec_080pct { __Type = %; __Comment = "General Percentage 80.0%"; }
        spec_085pct { __Type = %; __Comment = "General Percentage 85.0%"; }
        spec_090pct { __Type = %; __Comment = "General Percentage 90.0%"; }
        spec_095pct { __Type = %; __Comment = "General Percentage 95.0%"; }
        spec_Count { __Type = SCALAR; __Comment = "Sample count"; }
        specSampDly { __Type = s; __Comment = "Wavelet single sample delay"; }
        specSampNum { __Type = SCALAR; __Comment = "Samples per Wavelet"; }
    }
}
