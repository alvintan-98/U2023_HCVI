Unison:U1.0d:S5.4;

__ExternalRef {
   __File = "PHXConcurrentTestDevice.uno";
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = PHXConcurrentTestLIB.utso;
   __Path = "./";
}
__ApplicationLibrary PHXConcurrentTestAppsLIB {
   __LibraryPath = "./";
}
__ApplicationLibrary LTXCCoreMethods {
   __LibraryPath = "$CUSTOMER_DIR/unison/ltx/methods";
}
__Spec SecA_time_specs {
    __Category Fmt_10MHz {
        SecA_t_freq = "10MHz";
        SecA_ticks = "1 / (SecA_t_freq * 10)";
        SecA_W0_per = "SecA_ticks * 10";
        SecA_W0_ioedge = "SecA_ticks";
        SecA_W0_zt1 = "SecA_ticks";
        SecA_W0_zt2 = "SecA_ticks * 7";
        SecA_W0_zt5 = "SecA_ticks * 3";
        SecA_W0_st1 = "SecA_ticks * 2";
        SecA_W0_st2 = "SecA_ticks * 6";
        SecA_W0_st3 = "SecA_ticks";
        SecA_W0_st5 = "SecA_ticks * 4";
        SecA_W0_nt1 = "SecA_ticks";
        SecA_W0_nt5 = "SecA_ticks * 5";
        SecA_W0_nt6 = "SecA_W0_nt5 + (SecA_ticks * 2)";
        SecA_W1_per = "SecA_W0_per * 2";
        SecA_W1_ticks = "SecA_ticks * 2";
        SecA_W1_ioedge = "SecA_ticks";
        SecA_W1_zt1 = "SecA_W1_ticks";
        SecA_W1_zt2 = "SecA_W1_ticks * 7";
        SecA_W1_zt5 = "SecA_W1_ticks * 3";
        SecA_W1_st1 = "SecA_W1_ticks * 2";
        SecA_W1_st2 = "SecA_W1_ticks * 6";
        SecA_W1_st3 = "SecA_W1_ticks";
        SecA_W1_st5 = "SecA_W1_ticks * 4";
        SecA_W1_nt1 = "SecA_W1_ticks";
        SecA_W1_nt5 = "SecA_W1_ticks * 5";
        SecA_W1_nt6 = "SecA_W1_nt5 + (SecA_W1_ticks * 2)";
        SecA_W2_per = "SecA_W2_ticks * 10";
        SecA_W2_ticks = "SecA_ticks * 1000";
        SecA_W2_ioedge = "SecA_W2_ticks";
        SecA_W2_zt1 = "SecA_W2_ticks";
        SecA_W2_zt2 = "SecA_W2_ticks * 7";
        SecA_W2_zt5 = "SecA_W2_ticks * 3";
        SecA_W2_st1 = "SecA_W2_ticks * 2";
        SecA_W2_st2 = "SecA_W2_ticks * 6";
        SecA_W2_st3 = "SecA_W2_ticks";
        SecA_W2_st5 = "SecA_W2_ticks * 4";
        SecA_W2_nt1 = "SecA_W2_ticks";
        SecA_W2_nt5 = "SecA_W2_ticks * 5";
        SecA_W2_nt6 = "SecA_W2_nt5 + (SecA_W2_ticks * 2)";
    }
    __Category Fmt_2MHz {
        __Inherit Fmt_10MHz;
        SecA_t_freq = "2MHz";
    }
    __ParamGlobals {
            SecA_t_freq { __Type = Hz; }
            SecA_ticks { __Type = s; }
            SecA_W0_per { __Type = s; }
            SecA_W0_ioedge { __Type = s; }
            SecA_W0_zt1 { __Type = s; }
            SecA_W0_zt2 { __Type = s; }
            SecA_W0_zt5 { __Type = s; }
            SecA_W0_st1 { __Type = s; }
            SecA_W0_st2 { __Type = s; }
            SecA_W0_st3 { __Type = s; }
            SecA_W0_st5 { __Type = s; }
            SecA_W0_nt1 { __Type = s; }
            SecA_W0_nt5 { __Type = s; }
            SecA_W0_nt6 { __Type = s; }
            SecA_W1_per { __Type = s; }
            SecA_W1_ticks { __Type = s; }
            SecA_W1_ioedge { __Type = s; }
            SecA_W1_zt1 { __Type = s; }
            SecA_W1_zt2 { __Type = s; }
            SecA_W1_zt5 { __Type = s; }
            SecA_W1_st1 { __Type = s; }
            SecA_W1_st2 { __Type = s; }
            SecA_W1_st3 { __Type = s; }
            SecA_W1_st5 { __Type = s; }
            SecA_W1_nt1 { __Type = s; }
            SecA_W1_nt5 { __Type = s; }
            SecA_W1_nt6 { __Type = s; }
            SecA_W2_per { __Type = s; }
            SecA_W2_ticks { __Type = s; }
            SecA_W2_ioedge { __Type = s; }
            SecA_W2_zt1 { __Type = s; }
            SecA_W2_zt2 { __Type = s; }
            SecA_W2_zt5 { __Type = s; }
            SecA_W2_st1 { __Type = s; }
            SecA_W2_st2 { __Type = s; }
            SecA_W2_st3 { __Type = s; }
            SecA_W2_st5 { __Type = s; }
            SecA_W2_nt1 { __Type = s; }
            SecA_W2_nt5 { __Type = s; }
            SecA_W2_nt6 { __Type = s; }
    }
}
__Spec SecB_time_specs {
    __Category Fmt_10MHz {
        SecB_t_freq = "10MHz";
        SecB_ticks = "1 / (SecB_t_freq * 10)";
        SecB_W0_per = "SecB_ticks * 10";
        SecB_W0_ioedge = "SecB_ticks";
        SecB_W0_zt1 = "SecB_ticks";
        SecB_W0_zt2 = "SecB_ticks * 7";
        SecB_W0_zt5 = "SecB_ticks * 3";
        SecB_W0_st1 = "SecB_ticks * 2";
        SecB_W0_st2 = "SecB_ticks * 6";
        SecB_W0_st3 = "SecB_ticks";
        SecB_W0_st5 = "SecB_ticks * 4";
        SecB_W0_nt1 = "SecB_ticks";
        SecB_W0_nt5 = "SecB_ticks * 5";
        SecB_W0_nt6 = "SecB_W0_nt5 + (SecB_ticks * 2)";
        SecB_W1_per = "SecB_W0_per * 2";
        SecB_W1_ticks = "SecB_ticks * 2";
        SecB_W1_ioedge = "SecB_ticks";
        SecB_W1_zt1 = "SecB_W1_ticks";
        SecB_W1_zt2 = "SecB_W1_ticks * 7";
        SecB_W1_zt5 = "SecB_W1_ticks * 3";
        SecB_W1_st1 = "SecB_W1_ticks * 2";
        SecB_W1_st2 = "SecB_W1_ticks * 6";
        SecB_W1_st3 = "SecB_W1_ticks";
        SecB_W1_st5 = "SecB_W1_ticks * 4";
        SecB_W1_nt1 = "SecB_W1_ticks";
        SecB_W1_nt5 = "SecB_W1_ticks * 5";
        SecB_W1_nt6 = "SecB_W1_nt5 + (SecB_W1_ticks * 2)";
        SecB_W2_per = "SecB_W2_ticks * 10";
        SecB_W2_ticks = "SecB_ticks * 1000";
        SecB_W2_ioedge = "SecB_W2_ticks";
        SecB_W2_zt1 = "SecB_W2_ticks";
        SecB_W2_zt2 = "SecB_W2_ticks * 7";
        SecB_W2_zt5 = "SecB_W2_ticks * 3";
        SecB_W2_st1 = "SecB_W2_ticks * 2";
        SecB_W2_st2 = "SecB_W2_ticks * 6";
        SecB_W2_st3 = "SecB_W2_ticks";
        SecB_W2_st5 = "SecB_W2_ticks * 4";
        SecB_W2_nt1 = "SecB_W2_ticks";
        SecB_W2_nt5 = "SecB_W2_ticks * 5";
        SecB_W2_nt6 = "SecB_W2_nt5 + (SecB_W2_ticks * 2)";
    }
    __Category Fmt_2MHz {
        __Inherit Fmt_10MHz;
        SecB_t_freq = "2MHz";
    }
    __ParamGlobals {
            SecB_t_freq { __Type = Hz; }
            SecB_ticks { __Type = s; }
            SecB_W0_per { __Type = s; }
            SecB_W0_ioedge { __Type = s; }
            SecB_W0_zt1 { __Type = s; }
            SecB_W0_zt2 { __Type = s; }
            SecB_W0_zt5 { __Type = s; }
            SecB_W0_st1 { __Type = s; }
            SecB_W0_st2 { __Type = s; }
            SecB_W0_st3 { __Type = s; }
            SecB_W0_st5 { __Type = s; }
            SecB_W0_nt1 { __Type = s; }
            SecB_W0_nt5 { __Type = s; }
            SecB_W0_nt6 { __Type = s; }
            SecB_W1_per { __Type = s; }
            SecB_W1_ticks { __Type = s; }
            SecB_W1_ioedge { __Type = s; }
            SecB_W1_zt1 { __Type = s; }
            SecB_W1_zt2 { __Type = s; }
            SecB_W1_zt5 { __Type = s; }
            SecB_W1_st1 { __Type = s; }
            SecB_W1_st2 { __Type = s; }
            SecB_W1_st3 { __Type = s; }
            SecB_W1_st5 { __Type = s; }
            SecB_W1_nt1 { __Type = s; }
            SecB_W1_nt5 { __Type = s; }
            SecB_W1_nt6 { __Type = s; }
            SecB_W2_per { __Type = s; }
            SecB_W2_ticks { __Type = s; }
            SecB_W2_ioedge { __Type = s; }
            SecB_W2_zt1 { __Type = s; }
            SecB_W2_zt2 { __Type = s; }
            SecB_W2_zt5 { __Type = s; }
            SecB_W2_st1 { __Type = s; }
            SecB_W2_st2 { __Type = s; }
            SecB_W2_st3 { __Type = s; }
            SecB_W2_st5 { __Type = s; }
            SecB_W2_nt1 { __Type = s; }
            SecB_W2_nt5 { __Type = s; }
            SecB_W2_nt6 { __Type = s; }
    }
}
__PinGroup Hd1 {
        __Group = __Expression { __String = "P31+P29+P27+P25+P30+P28+P26+P24
                                            +P23+P21+P19+P17+P22+P20+P18+P16
                                            +P15+P13+P11+P09+P14+P12+P10+P08
                                            +P07+P05+P03+P01+P06+P04+P02+P00
                                            +TG2+TG1"; }
}
__PinGroup SecA_Hd1 {
	__Group = __Expression { __String = "P15+P13+P11+P09+P14+P12+P10+P08+P07+P05+P03+P01+P06+P04+P02+P00+TG1"; }
}
__PinGroup SecB_Hd1 {
	__Group = __Expression { __String = "P31+P29+P27+P25+P30+P28+P26+P24+P23+P21+P19+P17+P22+P20+P18+P16+TG2"; }
}

__WaveformTable SecA_Waveform0 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecA_W0_per"; __Type = ANY_REAL; }
    __Row SecA_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecA_W0_ioedge"; __Type = s; }
        }
    }
    __Row SecA_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecA_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt1"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt5"; __Type = s; }
        }
    }
    __Row SecA_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecA_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt1"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_zt5"; __Type = s; }
        }
    }
    __Row SecA_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_st1"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_st5"; __Type = s; }
        }
    }
    __Row SecA_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt5"; __Type = s; }
        }
    }
    __Row SecA_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt1"; __Type = s; }
        }
    }
    __Row SecA_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt5"; __Type = s; }
        }
    }
    __Row SecA_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W0_ioedge+SecA_W0_nt1"; __Type = s; }
        }
    }
}
__WaveformTable SecB_Waveform0 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecB_W0_per"; __Type = ANY_REAL; }
    __Row SecB_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecB_W0_ioedge"; __Type = s; }
        }
    }
    __Row SecB_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecB_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt1"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt5"; __Type = s; }
        }
    }
    __Row SecB_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecB_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt1"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W0_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_zt5"; __Type = s; }
        }
    }
    __Row SecB_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_st1"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_st5"; __Type = s; }
        }
    }
    __Row SecB_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt5"; __Type = s; }
        }
    }
    __Row SecB_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt1"; __Type = s; }
        }
    }
    __Row SecB_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt5"; __Type = s; }
        }
    }
    __Row SecB_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W0_ioedge+SecB_W0_nt1"; __Type = s; }
        }
    }
}
__WaveformTable SecA_SecB_Waveform0 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecA_W0_per"; __Type = ANY_REAL; }
    __Inherit SecA_Waveform0.SecA_Off;
    __Inherit SecA_Waveform0.SecA_RzNorm;
    __Inherit SecA_Waveform0.SecA_RoNorm;
    __Inherit SecA_Waveform0.SecA_SbzNorm;
    __Inherit SecA_Waveform0.SecA_NrzNorm;
    __Inherit SecA_Waveform0.SecA_Fail1rm;
    __Inherit SecA_Waveform0.SecA_DrNorm;
    __Inherit SecA_Waveform0.SecA_CpNorm;
    __Inherit SecA_Waveform0.SecA_DrApg;
    __Inherit SecA_Waveform0.SecA_DrScan;
    __Inherit SecB_Waveform0.SecB_Off;
    __Inherit SecB_Waveform0.SecB_RzNorm;
    __Inherit SecB_Waveform0.SecB_RoNorm;
    __Inherit SecB_Waveform0.SecB_SbzNorm;
    __Inherit SecB_Waveform0.SecB_NrzNorm;
    __Inherit SecB_Waveform0.SecB_Fail1rm;
    __Inherit SecB_Waveform0.SecB_DrNorm;
    __Inherit SecB_Waveform0.SecB_CpNorm;
    __Inherit SecB_Waveform0.SecB_DrApg;
    __Inherit SecB_Waveform0.SecB_DrScan;
}
__WaveformTable SecA_Waveform1 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecA_W1_per"; __Type = ANY_REAL; }
    __Row SecA_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecA_W1_ioedge"; __Type = s; }
        }
    }
    __Row SecA_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecA_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt1"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt5"; __Type = s; }
        }
    }
    __Row SecA_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecA_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt1"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_zt5"; __Type = s; }
        }
    }
    __Row SecA_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_st1"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_st5"; __Type = s; }
        }
    }
    __Row SecA_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt5"; __Type = s; }
        }
    }
    __Row SecA_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt1"; __Type = s; }
        }
    }
    __Row SecA_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt5"; __Type = s; }
        }
    }
    __Row SecA_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W1_ioedge+SecA_W1_nt1"; __Type = s; }
        }
    }
}
__WaveformTable SecB_Waveform1 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecB_W1_per"; __Type = ANY_REAL; }
    __Row SecB_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecB_W1_ioedge"; __Type = s; }
        }
    }
    __Row SecB_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecB_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt1"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt5"; __Type = s; }
        }
    }
    __Row SecB_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecB_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt1"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W1_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_zt5"; __Type = s; }
        }
    }
    __Row SecB_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_st1"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_st5"; __Type = s; }
        }
    }
    __Row SecB_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt5"; __Type = s; }
        }
    }
    __Row SecB_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt1"; __Type = s; }
        }
    }
    __Row SecB_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt5"; __Type = s; }
        }
    }
    __Row SecB_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W1_ioedge+SecB_W1_nt1"; __Type = s; }
        }
    }
}
__WaveformTable SecA_Waveform2 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecA_W2_per"; __Type = ANY_REAL; }
    __Row SecA_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecA_W2_ioedge"; __Type = s; }
        }
    }
    __Row SecA_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecA_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt1"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt5"; __Type = s; }
        }
    }
    __Row SecA_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecA_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt1"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecA_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_zt5"; __Type = s; }
        }
    }
    __Row SecA_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_st1"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_st5"; __Type = s; }
        }
    }
    __Row SecA_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt5"; __Type = s; }
        }
    }
    __Row SecA_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt1"; __Type = s; }
        }
    }
    __Row SecA_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt5"; __Type = s; }
        }
    }
    __Row SecA_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt1"; __Type = s; }
        }
    }
    __Row SecA_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecA_W2_ioedge+SecA_W2_nt1"; __Type = s; }
        }
    }
}
__WaveformTable SecB_Waveform2 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "SecB_W2_per"; __Type = ANY_REAL; }
    __Row SecB_Off {
        __Alias = x, X;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "SecB_W2_ioedge"; __Type = s; }
        }
    }
    __Row SecB_RzNorm {
        __Alias = z, Z;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "SecB_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt1"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt5"; __Type = s; }
        }
    }
    __Row SecB_RoNorm {
        __Alias = o, O;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "SecB_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt1"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "SecB_W2_ioedge"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_zt5"; __Type = s; }
        }
    }
    __Row SecB_SbzNorm {
        __Alias = s, S;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive SBC {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_st1"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_st5"; __Type = s; }
        }
    }
    __Row SecB_NrzNorm {
        __Alias = n, N;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt5"; __Type = s; }
        }
    }
    __Row SecB_Fail1rm {
        __Alias = f, F;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt1"; __Type = s; }
        }
    }
    __Row SecB_CpNorm {
        __Alias = L, H;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt5"; __Type = s; }
        }
    }
    __Row SecB_DrApg {
        __Alias = a, A;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt1"; __Type = s; }
        }
    }
    __Row SecB_DrScan {
        __Alias = b, B;
        __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; },
            __Expression { __String = "SecB_W2_ioedge+SecB_W2_nt1"; __Type = s; }
        }
    }
}
__AliasMap WFCompilerAliasMap {
    __Group {
        __NumData = 1;
        __Alias s { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias S { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias n { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias N { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias f { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias F { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias z { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias Z { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 0;
        __Alias x { __Data = -1; __Direction = Mask; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Mask; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias o { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias O { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias b { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias B { __Data = 1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias a { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias A { __Data = 1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __ScanGroup Output = L, H;
    }
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __ScanGroup Input = 0, 1;
    }
}
__Mask SecA_Mask1 {
    SecA_t_freq = Typ;
    SecA_ticks = Typ;
    SecA_W0_per = Typ;
    SecA_W0_ioedge = Typ;
    SecA_W0_zt1 = Typ;
    SecA_W0_zt2 = Typ;
    SecA_W0_zt5 = Typ;
    SecA_W0_st1 = Typ;
    SecA_W0_st2 = Typ;
    SecA_W0_st3 = Typ;
    SecA_W0_st5 = Typ;
    SecA_W0_nt1 = Typ;
    SecA_W0_nt5 = Typ;
    SecA_W0_nt6 = Typ;
    SecA_W1_per = Typ;
    SecA_W1_ticks = Typ;
    SecA_W1_ioedge = Typ;
    SecA_W1_zt1 = Typ;
    SecA_W1_zt2 = Typ;
    SecA_W1_zt5 = Typ;
    SecA_W1_st1 = Typ;
    SecA_W1_st2 = Typ;
    SecA_W1_st3 = Typ;
    SecA_W1_st5 = Typ;
    SecA_W1_nt1 = Typ;
    SecA_W1_nt5 = Typ;
    SecA_W1_nt6 = Typ;
    SecA_W2_per = Typ;
    SecA_W2_ticks = Typ;
    SecA_W2_ioedge = Typ;
    SecA_W2_zt1 = Typ;
    SecA_W2_zt2 = Typ;
    SecA_W2_zt5 = Typ;
    SecA_W2_st1 = Typ;
    SecA_W2_st2 = Typ;
    SecA_W2_st3 = Typ;
    SecA_W2_st5 = Typ;
    SecA_W2_nt1 = Typ;
    SecA_W2_nt5 = Typ;
    SecA_W2_nt6 = Typ;
}
__Mask SecB_Mask1 {
    SecB_t_freq = Typ;
    SecB_ticks = Typ;
    SecB_W0_per = Typ;
    SecB_W0_ioedge = Typ;
    SecB_W0_zt1 = Typ;
    SecB_W0_zt2 = Typ;
    SecB_W0_zt5 = Typ;
    SecB_W0_st1 = Typ;
    SecB_W0_st2 = Typ;
    SecB_W0_st3 = Typ;
    SecB_W0_st5 = Typ;
    SecB_W0_nt1 = Typ;
    SecB_W0_nt5 = Typ;
    SecB_W0_nt6 = Typ;
    SecB_W1_per = Typ;
    SecB_W1_ticks = Typ;
    SecB_W1_ioedge = Typ;
    SecB_W1_zt1 = Typ;
    SecB_W1_zt2 = Typ;
    SecB_W1_zt5 = Typ;
    SecB_W1_st1 = Typ;
    SecB_W1_st2 = Typ;
    SecB_W1_st3 = Typ;
    SecB_W1_st5 = Typ;
    SecB_W1_nt1 = Typ;
    SecB_W1_nt5 = Typ;
    SecB_W1_nt6 = Typ;
    SecB_W2_per = Typ;
    SecB_W2_ticks = Typ;
    SecB_W2_ioedge = Typ;
    SecB_W2_zt1 = Typ;
    SecB_W2_zt2 = Typ;
    SecB_W2_zt5 = Typ;
    SecB_W2_st1 = Typ;
    SecB_W2_st2 = Typ;
    SecB_W2_st3 = Typ;
    SecB_W2_st5 = Typ;
    SecB_W2_nt1 = Typ;
    SecB_W2_nt5 = Typ;
    SecB_W2_nt6 = Typ;
}
__Levels pwt_levels1 {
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
__Levels SecA_pwt_levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "SecA_pins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "if(ForceFail,-200mV,1.2V)"; }
    	Voh = __Expression { __String = "1.8V"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}
__Levels SecB_pwt_levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "SecB_pins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "if(ForceFail,-200mV,1.2V)"; }
    	Voh = __Expression { __String = "1.8V"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}
__PatternSetup Seq1 {
    __Namespace = "PHXConcurrentTest";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row Pat1 {
            __File = "CTestPat1";
        }
    }
    __PatternBurstList {
        __PatternBurst Th1 {
            __Row {
                __Pattern = Pat1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row W0 {
            SecA_SecB_Waveform0;
        }
    }
}
__PatternSetup SecA_Seq1 {
    __Namespace = "PHXConcurrentTest_SecA";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecA_Pat1 {
            __File = "CTestSecA_Pat1";
        }
    }
    __PatternBurstList {
        __PatternBurst SecA_Th1 {
            __Row {
                __Pattern = SecA_Pat1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecA_pins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecA_W0 {
            SecA_Waveform0;
        }
    }
}
__PatternSetup SecB_Seq1 {
    __Namespace = "PHXConcurrentTest_SecB";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecB_Pat1 {
            __File = "CTestSecB_Pat1";
        }
    }
    __PatternBurstList {
        __PatternBurst SecB_Th1 {
            __Row {
                __Pattern = SecB_Pat1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecB_pins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecB_W0 {
            SecB_Waveform0;
        }
    }
}
__PatternSetup Seq2 {
    __Namespace = "PHXConcurrentTest";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row Pat2 {
            __File = "CTestPat2";
        }
        __Row Pat3_Flags {
            __File = "CTestPat3_Flags";
        }
    }
    __PatternBurstList {
        __PatternBurst Th2 {
            __Row {
                __Pattern = Pat2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst Th3_F1 {
           __Row {
                __Pattern = Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F1_st"; }
                __EndLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F1_sp"; }
            }
        }
        __PatternBurst Th3_F2 {
           __Row {
                __Pattern = Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F2_st"; }
                __EndLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F2_sp"; }
            }
        }
        __PatternBurst Th3_F3 {
           __Row {
                __Pattern = Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F3_st"; }
                __EndLabel = __Expression { __String = "Pat3_Flags.Pat3_Flags_F3_sp"; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecA_InputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecA_OutputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecA_BidirectPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_InputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_OutputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_BidirectPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row W0 {
            SecA_SecB_Waveform0;
        }
    }
}
__PatternSetup SecA_Seq2 {
    __Namespace = "PHXConcurrentTest_SecA";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecA_Pat2 {
            __File = "CTestSecA_Pat2";
        }
        __Row SecA_Pat3_Flags {
            __File = "CTestSecA_Pat3_Flags";
        }
    }
    __PatternBurstList {
        __PatternBurst SecA_Th2 {
            __Row {
                __Pattern = SecA_Pat2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst SecA_Th3_F1 {
           __Row {
                __Pattern = SecA_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F1_st"; }
                __EndLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F1_sp"; }
            }
        }
        __PatternBurst SecA_Th3_F2 {
           __Row {
                __Pattern = SecA_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F2_st"; }
                __EndLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F2_sp"; }
            }
        }
        __PatternBurst SecA_Th3_F3 {
           __Row {
                __Pattern = SecA_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F3_st"; }
                __EndLabel = __Expression { __String = "SecA_Pat3_Flags.Pat3_Flags_F3_sp"; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecA_InputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecA_OutputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecA_BidirectPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecA_W0 {
            SecA_Waveform0;
        }
    }
}
__PatternSetup SecB_Seq2 {
    __Namespace = "PHXConcurrentTest_SecB";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecB_Pat2 {
            __File = "CTestSecB_Pat2";
        }
        __Row SecB_Pat3_Flags {
            __File = "CTestSecB_Pat3_Flags";
        }
    }
    __PatternBurstList {
        __PatternBurst SecB_Th2 {
            __Row {
                __Pattern = SecB_Pat2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst SecB_Th3_F1 {
           __Row {
                __Pattern = SecB_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F1_st"; }
                __EndLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F1_sp"; }
            }
        }
        __PatternBurst SecB_Th3_F2 {
           __Row {
                __Pattern = SecB_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F2_st"; }
                __EndLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F2_sp"; }
            }
        }
        __PatternBurst SecB_Th3_F3 {
           __Row {
                __Pattern = SecB_Pat3_Flags;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F3_st"; }
                __EndLabel = __Expression { __String = "SecB_Pat3_Flags.Pat3_Flags_F3_sp"; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecB_InputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_OutputPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_BidirectPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecB_W0 {
            SecB_Waveform0;
        }
    }
}
__PatternSetup SecB_Seq2_Error {
    __Namespace = "PHXConcurrentTest_SecB_Error";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecB_Pat2 {
            __File = "CTestSecB_Pat2";
        }
    }
    __PatternBurstList {
        __PatternBurst SecB_Th2_Error {
            __Row {
                __Pattern = SecB_Pat2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecB_InputPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_OutputPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_BidirectPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "P00+P02"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecB_W0 { SecB_Waveform0; }
    }
}

__PatternSetup SecB_Seq2_NoError {
    __Namespace = "PHXConcurrentTest_SecB_NoError";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row SecB_Pat2 {
            __File = "CTestSecB_Pat2";
        }
    }
    __PatternBurstList {
        __PatternBurst SecB_Th2_Error {
            __Row {
                __Pattern = SecB_Pat2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "SecB_InputPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_OutputPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
        __Row {
            __Pins = __Expression { __String = "SecB_BidirectPins"; __Type = PIN; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "x";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __Row SecB_W0 { SecB_Waveform0; }
    }
}

__Flow PWTFlow {
    OnStart = PWTFlow_OnStart;
    OnReset = evDefaultReset;
    OnPowerDown = PWTFlow_OnPowerDown;
    OnInitFlow = PWTFlow_OnInitFlow;
    UsrCal = CalFlow;
    __LoopNotify = __False;
}
__SubFlow PWTFlow_OnStart {
    __Node SimpleTest2_Flow_116 {
        __XCoord = (467,102);
        __Port[0] {
            __PortPosition = 92;
        }
        __InputPosition = 271;
        __TestID = "";
        __Exec = SimpleTest2_Flow;
    }
    __Node Pass_10MHz_139 {
        __XCoord = (520,353);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass_10MHz;
    }
    __Node SimpleTest1_Flow_92 {
        __XCoord = (272,102);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 271;
        __TestID = "";
        __Exec = SimpleTest1_Flow;
    }
    __StartNode = SimpleTest2_Flow_116;
    __PortConnections {
        SimpleTest2_Flow_116 __Port[0] = Pass_10MHz_139;
        SimpleTest1_Flow_92 __Port[0] = SimpleTest2_Flow_116;
    }
    __Background {
        __String = "Tests without Loadboard";
        __Data = (0,0,235,75,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Tests needing Loadboard";
        __Data = (0,0,431,75,0,0,24,0,0,6,0,0,1,0,0,0);
    }
}
__Bin Pass_10MHz {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_1MHz {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Cpm {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Dpm {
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
__SubFlow PWTFlow_OnInitFlow {
    __Node PWTFlow_OnInitFlow_0_11 {
        __XCoord = (28,615);
        __InputPosition = 0;
        __TestID = "31";
        __PortSelect = "0";
    }
    __Node PWTFlow_OnInitFlow_0_12 {
        __XCoord = (167,615);
        __InputPosition = 0;
        __TestID = "6";
        __PortSelect = "0";
    }
    __TestGroup ConnectPins {
        __XCoord = (84,64);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = ConnectPins;
}
__SubFlow CalFlow {
    __TestGroup FocusCalibrationTest {
        __XCoord = (68,70);
        __Port[0] {
            __PortPosition = 71;
        }
        __Port[1] {
            __PortPosition = 98;
        }
        __InputPosition = 0;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_2MHz"; __Type = INTEGER; }
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_2MHz"; __Type = INTEGER; }
        }
        __TestID = "4000000";
        __Exec = __Test {
            __Entry[0] = Seq1;
            __Entry[1] = pwt_levels1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = FocusCalibrationTest;
}
__BinMap PWTDemo_BM {
    __Bin Pass_10MHz = 1;
    __Bin Pass_1MHz = 2;
    __Bin Fail_Cpm = 3;
    __Bin Fail_Dpm = 4;
    __Bin Fail_Auto = 5;
    __Bin Fail_Mux = 6;
    __Bin Fail_Clk = 7;
    __Bin ParamFail = 8;
    __Bin evResetBin = 0;
    __Bin Fail_SecA = 10;
    __Bin Fail_SecB = 11;
    __Bin Fail_CTest_SimpleTest1 = 12;
    __Bin Fail_CTest_SimpleTest2 = 13;
    __Bin evDefaultBin = 0;
}
__TestProg PHXConcurrentTest {
    __ParamCheck = 1;
        __OperatorVariable[0] = ForceFail;
        __OperatorVariable[1] = DisplayTMBefore;
        __OperatorVariable[2] = DisplayTMAfter;
        __OperatorVariable[3] = EnableFuncCTest;
        __OperatorVariable[4] = DisplayPropBefore;
        __OperatorVariable[5] = DisplayPropAfter;
        __OperatorVariable[6] = DisplayWaitDebug;
        __AdapterBoard = EvenOddShorted__SecA_SlotN_0__SecB_SlotNplus1_0;
        __Flow = PWTFlow;
        __BinMap = PWTDemo_BM;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 5;
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x80001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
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
__SubFlow PWTFlow_OnPowerDown {
    __TestGroup DisConnectPins {
        __XCoord = (72,53);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "3000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = DisConnectPins;
}
__WaveformCapture MyCapture {
  __Stop "100";
  __Resolution "5nS";
  __Pins "AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}
__WaveformCapture MyCapture_SecA {
  __Stop "100";
  __Resolution "5nS";
  __Pins "SecA_pins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}
__WaveformCapture MyCapture_SecB {
  __Stop "100";
  __Resolution "5nS";
  __Pins "SecB_pins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}
__Bin Fail_SecA {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_SecB {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__OperatorVariable DisplayTMBefore {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DisplayTMAfter {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__SubFlow SimpleTest1_Flow {
    __TestGroup SimpleTest1 {
        __XCoord = (73,270);
        __Port[0] {
            __PortPosition = 86;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __Exec = __Test {
            __Mask[0] = SecA_Mask1;
            __Mask[1] = SecB_Mask1;
            __Entry[0] = pwt_levels1;
            __Entry[1] = Seq1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_Th1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "AllPins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'Th1'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __Node Fail_Auto_143 {
        __XCoord = (70,423);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_Auto;
    }
    __TestGroup SecA_SimpleTest1 {
        __XCoord = (395,79);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 259;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "5000000";
        __Exec = __Test {
            __Mask[0] = SecA_Mask1;
            __Entry[0] = SecA_pwt_levels1;
            __Entry[1] = SecA_Seq1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecA_Th1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecA_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecA_Th1'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup SecB_SimpleTest1 {
        __XCoord = (568,83);
        __Port[0] {
            __PortPosition = 82;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 288;
        __SpecPairs {
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "6000000";
        __Exec = __Test {
            __Mask[0] = SecB_Mask1;
            __Entry[0] = SecB_pwt_levels1;
            __Entry[1] = SecB_Seq1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecB_Th1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecB_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecB_Th1'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __Node Fail_SecA_146 {
        __XCoord = (393,232);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_SecA;
    }
    __Node Fail_SecB_147 {
        __XCoord = (567,234);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_SecB;
    }
    __ConcurrentTestGroup CTest_SimpleTest1_Serial {
        __XCoord = (407,375);
        __Port[0] {
            __PortPosition = 91;
        }
        __Port[1] {
            __PortPosition = 182;
        }
        __InputPosition = 273;
        __SpecPairs {
            SecA_time_specs = __Expression { __Type = INTEGER; }
            SecB_time_specs = __Expression { __Type = INTEGER; }
        }
        __TestID[0] = "11000000";
        __TestID[1] = "12000000";
        __TestID[2] = "21000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest1;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest1;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest1.Test_FuncTest_SecA_Th1 0;
                __Phase = SecB_SimpleTest1.Test_FuncTest_SecB_Th1 0;
            }
        }
    }
    __Node FlowNode_151 {
        __XCoord = (796,239);
        __InputPosition = 271;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node FlowNode_99 {
        __XCoord = (209,279);
        __Port[0] {
            __PortPosition = 101;
        }
        __Port[1] {
            __PortPosition = 72;
        }
        __InputPosition = 273;
        __TestID = "";
        __PortSelect = "if (EnableFuncCTest, 0, 1)";
    }
    __ConcurrentTestGroup CTest_SimpleTest1_Mixed {
        __XCoord = (579,376);
        __Port[0] {
            __PortPosition = 91;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 271;
        __TestID[0] = "7000000";
        __TestID[1] = "3000000";
        __TestID[2] = "4000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest1;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest1;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest1.Test_FuncTest_SecA_Th1 0;
                __Phase = SecB_SimpleTest1.Test_FuncTest_SecB_Th1 0;
            }
        }
    }
    __Node Fail_CTest_SimpleTest1_110 {
        __XCoord = (578,520);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest1;
    }
    __Node Fail_CTest_SimpleTest1_106 {
        __XCoord = (403,519);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest1;
    }
    __StartNode = SimpleTest1;
    __PortConnections {
        SimpleTest1 __Port[0] = FlowNode_99;
        SimpleTest1 __Port[1] = Fail_Auto_143;
        SecA_SimpleTest1 __Port[0] = SecB_SimpleTest1;
        SecA_SimpleTest1 __Port[1] = Fail_SecA_146;
        SecB_SimpleTest1 __Port[0] = FlowNode_151;
        SecB_SimpleTest1 __Port[1] = Fail_SecB_147;
        CTest_SimpleTest1_Serial __Port[0] = CTest_SimpleTest1_Mixed;
        CTest_SimpleTest1_Serial __Port[1] = Fail_CTest_SimpleTest1_106;
        FlowNode_99 __Port[0] = CTest_SimpleTest1_Serial;
        FlowNode_99 __Port[1] = SecA_SimpleTest1;
        CTest_SimpleTest1_Mixed __Port[0] = FlowNode_151;
        CTest_SimpleTest1_Mixed __Port[1] = Fail_CTest_SimpleTest1_110;
    }
    __Background {
        __String = "Tests with all pins as bi-directional pins";
        __Data = (0,0,19,21,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Non Concurrent Tests";
        __Data = (0,0,445,52,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Concurrent Tests";
        __Data = (0,0,471,332,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Serial Order";
        __Data = (0,0,404,354,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Mixed Order";
        __Data = (0,0,573,354,0,0,24,0,0,6,0,0,1,0,0,0);
    }
}
__SubFlow SimpleTest2_Flow {
    __Node FlowNode_152 {
        __XCoord = (1250,204);
        __InputPosition = 239;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __TestGroup SimpleTest2 {
        __XCoord = (81,225);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 0;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "22000000";
        __Exec = __Test {
            __Mask[0] = SecA_Mask1;
            __Mask[1] = SecB_Mask1;
            __Entry[0] = pwt_levels1;
            __Entry[1] = Seq2;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_Th2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "AllPins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'Th2'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup SecA_SimpleTest2 {
        __XCoord = (387,85);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 229;
        __SpecPairs {
            SecA_time_specs = __Expression { __String = "SecA_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "23000000";
        __Exec = __Test {
            __Mask[0] = SecA_Mask1;
            __Entry[0] = SecA_pwt_levels1;
            __Entry[1] = SecA_Seq2;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecA_Th2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecA_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecA_Th2'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup SecB_SimpleTest2 {
        __XCoord = (520,83);
        __Port[0] {
            __PortPosition = 93;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 269;
        __SpecPairs {
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "24000000";
        __Exec = __Test {
            __Mask[0] = SecB_Mask1;
            __Entry[0] = SecB_pwt_levels1;
            __Entry[1] = SecB_Seq2;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecB_Th2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecB_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecB_Th2'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __ConcurrentTestGroup CTest_SimpleTest2_Serial {
        __XCoord = (390,360);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 307;
        __SpecPairs {
            SecA_time_specs = __Expression { __Type = INTEGER; }
            SecB_time_specs = __Expression { __Type = INTEGER; }
        }
        __TestID[0] = "25000000";
        __TestID[1] = "26000000";
        __TestID[2] = "27000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest2;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest2;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 1;
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 3;
                __Phase = SecB_SimpleTest2.Test_FuncTest_SecB_Th2 1;
                __Phase = SecB_SimpleTest2.Test_FuncTest_SecB_Th2 3;
            }
        }
    }
    __Node Fail_SecA_159 {
        __XCoord = (387,232);
        __InputPosition = 45;
        __TestID = "";
        __Exec = Fail_SecA;
    }
    __Node Fail_SecB_160 {
        __XCoord = (519,229);
        __InputPosition = 49;
        __TestID = "";
        __Exec = Fail_SecB;
    }
    __Node Fail_Auto_161 {
        __XCoord = (80,371);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_Auto;
    }
    __Node FlowNode_100 {
        __XCoord = (209,237);
        __Port[0] {
            __PortPosition = 49;
        }
        __Port[1] {
            __PortPosition = 127;
        }
        __InputPosition = 270;
        __TestID = "";
        __PortSelect = "if (EnableFuncCTest, 1, 0)";
    }
    __ConcurrentTestGroup CTest_SimpleTest2_Mixed {
        __XCoord = (573,363);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 270;
        __TestID[0] = "8000000";
        __TestID[1] = "1000000";
        __TestID[2] = "2000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest2;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest2;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 1;
                __Phase = SecB_SimpleTest2.Test_FuncTest_SecB_Th2 1;
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 3;
                __Phase = SecB_SimpleTest2.Test_FuncTest_SecB_Th2 3;
            }
        }
    }
    __Node Fail_CTest_SimpleTest2_118 {
        __XCoord = (572,517);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest2;
    }
    __Node Fail_CTest_SimpleTest2_114 {
        __XCoord = (389,513);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest2;
    }
    __TestGroup SecB_SimpleTest2_Dynamic {
        __XCoord = (835,94);
        __Port[0] {
            __PortPosition = 93;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 269;
        __SpecPairs {
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "9000000";
        __Exec = __Test {
            __Mask[0] = SecB_Mask1;
            __Entry[0] = SecB_pwt_levels1;
            __Entry[1] = SecB_Seq2;
            __Entry[2] = MySyncTable;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecB_Th2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecB_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecB_Th2'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[1] = {
                __Title = Check_SetVil;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'SetVil'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[2] = {
                __Title = Check_SetVih;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'SetVih'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[3] = {
                __Title = Check_SetupSearch;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'SetupSearch'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[4] = {
                __Title = Check_GetWaveset;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'GetWaveset'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[5] = {
                __Title = Check_GetActiveWavesets;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'GetActiveWavesets'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[6] = {
                __Title = Check_GetMarkerInfo_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'GetMarkerInfo_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[7] = {
                __Title = Check_GetMarkerInfo_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'GetMarkerInfo_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[8] = {
                __Title = Check_SetMarkerInfo_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'SetMarkerInfo_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[9] = {
                __Title = Check_SetMarkerInfo_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'SetMarkerInfo_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[10] = {
                __Title = Check_CaptureFailCycles;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'CaptureFailCycles'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[11] = {
                __Title = Check_CaptureAllCycles;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'CaptureAllCycles'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[12] = {
                __Title = Check_DefineParallelSend_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineParallelSend_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[13] = {
                __Title = Check_DefineParallelSend_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineParallelSend_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[14] = {
                __Title = Check_DefineParallelSend_3;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineParallelSend_3'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[15] = {
                __Title = Check_DefineSerialSend_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineSerialSend_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[16] = {
                __Title = Check_DefineSerialSend_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineSerialSend_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[17] = {
                __Title = Check_DefineSerialSend_3;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineSerialSend_3'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[18] = {
                __Title = Check_DefineParallelCapture_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineParallelCapture_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[19] = {
                __Title = Check_DefineParallelCapture_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineParallelCapture_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[20] = {
                __Title = Check_DefineSerialCapture_1;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineSerialCapture_1'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[21] = {
                __Title = Check_DefineSerialCapture_2;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'DefineSerialCapture_2'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
            __Block[22] = {
                __Title = Check_ConnectSyncRefTrigger;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = CheckDynamicPinValidation;
                    Param = __Expression { __String = "'ConnectSyncRefTrigger'"; }
                    Pins = __Expression { __String = "SecA_pins"; }
                }
            }
        }
    }
    __TestGroup SecB_SimpleTest2_Static {
        __XCoord = (658,91);
        __Port[0] {
            __PortPosition = 102;
        }
        __Port[1] {
            __PortPosition = 229;
        }
        __InputPosition = 273;
        __SpecPairs {
            SecB_time_specs = __Expression { __String = "SecB_time_specs.Fmt_10MHz"; __Type = INTEGER; }
        }
        __TestID = "10000000";
        __Exec = __Test {
            __Mask[0] = SecB_Mask1;
            __Entry[0] = SecB_pwt_levels1;
            __Entry[1] = SecB_Seq2_Error;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Test_FuncTest_SecB_Th2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    TestPins = __Expression { __String = "SecB_pins"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    TestPatterns = __Expression { __String = "'SecB_Th2_Error'"; }
                    MinorID = __Expression { __String = "0"; }
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __ConcurrentTestGroup CTest_SimpleTest2_Static {
        __XCoord = (787,363);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 179;
        }
        __InputPosition = 270;
        __SpecPairs {
            SecA_time_specs = __Expression { __Type = INTEGER; }
            SecB_time_specs = __Expression { __Type = INTEGER; }
        }
        __TestID[0] = "13000000";
        __TestID[1] = "14000000";
        __TestID[2] = "15000000";
        __TestID[3] = "16000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest2;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest2_Static;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 1;
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 3;
                __Phase = SecB_SimpleTest2_Static.Test_FuncTest_SecB_Th2 1;
                __Phase = SecB_SimpleTest2_Static.Test_FuncTest_SecB_Th2 3;
            }
        }
    }
    __Node Fail_CTest_SimpleTest2_117 {
        __XCoord = (785,516);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest2;
    }
    __ConcurrentTestGroup CTest_SimpleTest2_Dynamic {
        __XCoord = (963,366);
        __Port[0] {
            __PortPosition = 59;
        }
        __Port[1] {
            __PortPosition = 181;
        }
        __InputPosition = 270;
        __SpecPairs {
            SecA_time_specs = __Expression { __Type = INTEGER; }
            SecB_time_specs = __Expression { __Type = INTEGER; }
        }
        __TestID[0] = "17000000";
        __TestID[1] = "18000000";
        __TestID[2] = "19000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section SecA { 
                __TestGroup = SecA_SimpleTest2;
            } 
            __Section SecB { 
                __TestGroup = SecB_SimpleTest2_Dynamic;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 1;
                __Phase = SecB_SimpleTest2_Dynamic.Test_FuncTest_SecB_Th2 1;
                __Phase = SecB_SimpleTest2_Dynamic.Test_FuncTest_SecB_Th2 3;
                __Phase = SecB_SimpleTest2_Dynamic.Check_SetVil 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_SetVih 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_SetupSearch 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_GetWaveset 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_GetActiveWavesets 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_GetMarkerInfo_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_GetMarkerInfo_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_SetMarkerInfo_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_SetMarkerInfo_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_CaptureFailCycles 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_CaptureAllCycles 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineParallelSend_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineParallelSend_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineParallelSend_3 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineSerialSend_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineSerialSend_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineSerialSend_3 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineParallelCapture_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineParallelCapture_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineSerialCapture_1 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_DefineSerialCapture_2 0;
                __Phase = SecB_SimpleTest2_Dynamic.Check_ConnectSyncRefTrigger 0;
                __Phase = SecA_SimpleTest2.Test_FuncTest_SecA_Th2 3;
            }
        }
    }
    __Node Fail_CTest_SimpleTest2_112 {
        __XCoord = (961,519);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail_CTest_SimpleTest2;
    }
    __StartNode = SimpleTest2;
    __PortConnections {
        SimpleTest2 __Port[0] = FlowNode_100;
        SimpleTest2 __Port[1] = Fail_Auto_161;
        SecA_SimpleTest2 __Port[0] = SecB_SimpleTest2;
        SecA_SimpleTest2 __Port[1] = Fail_SecA_159;
        SecB_SimpleTest2 __Port[0] = SecB_SimpleTest2_Static;
        SecB_SimpleTest2 __Port[1] = Fail_SecB_160;
        CTest_SimpleTest2_Serial __Port[0] = CTest_SimpleTest2_Mixed;
        CTest_SimpleTest2_Serial __Port[1] = Fail_CTest_SimpleTest2_114;
        FlowNode_100 __Port[0] = SecA_SimpleTest2;
        FlowNode_100 __Port[1] = CTest_SimpleTest2_Serial;
        CTest_SimpleTest2_Mixed __Port[0] = CTest_SimpleTest2_Static;
        CTest_SimpleTest2_Mixed __Port[1] = Fail_CTest_SimpleTest2_118;
        SecB_SimpleTest2_Dynamic __Port[0] = FlowNode_152;
        SecB_SimpleTest2_Dynamic __Port[1] = Fail_SecB_160;
        SecB_SimpleTest2_Static __Port[0] = SecB_SimpleTest2_Dynamic;
        SecB_SimpleTest2_Static __Port[1] = Fail_SecB_160;
        CTest_SimpleTest2_Static __Port[0] = CTest_SimpleTest2_Dynamic;
        CTest_SimpleTest2_Static __Port[1] = Fail_CTest_SimpleTest2_117;
        CTest_SimpleTest2_Dynamic __Port[0] = FlowNode_152;
    }
    __Background {
        __String = "Tests with input, output and bi-directional pins";
        __Data = (0,0,29,19,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Concurrent Tests";
        __Data = (0,0,509,304,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Serial Order";
        __Data = (0,0,381,331,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Mixed Order";
        __Data = (0,0,566,334,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Non Concurrent Tests";
        __Data = (0,0,445,54,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Static Validation";
        __Data = (0,0,778,334,0,0,24,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Dynamic Validation";
        __Data = (0,0,954,337,0,0,24,0,0,6,0,0,1,0,0,0);
    }
}
__OperatorVariable EnableFuncCTest {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__Bin Fail_CTest_SimpleTest1 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_CTest_SimpleTest2 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__OperatorVariable DisplayPropBefore {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DisplayPropAfter {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DisplayWaitDebug {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__SyncTable MySyncTable {
    __SyncRow MySyncRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "P16"; }
        __DestinationPins = __Expression { __String = "VIS16B"; }
    }
}


